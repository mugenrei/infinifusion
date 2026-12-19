#include "runtime/switch/build_descriptor.hpp"
#include "object_access.hpp"

#include "platform/services.hpp"
#include "unreal/property_layout.hpp"
#include "unreal/engine_text.hpp"

extern "C" {
#include <switch/kernel/svc.h>
}

#include <algorithm>
#include <array>
#include <cstring>
#include <limits>
#include <stdexcept>
#include <vector>

namespace infinifusion::runtime::switch_runtime {

namespace {
using RegistryHeader = build::Objects::RegistryHeader;
using ObjectHeader = build::Objects::ObjectHeader;
using ObjectItem = build::Objects::ObjectItem;

bool add(std::uint64_t left, std::uint64_t right, std::uint64_t& result) noexcept {
    if (right > std::numeric_limits<std::uint64_t>::max() - left)
        return false;
    result = left + right;
    return result < build::Objects::kMaxUserAddress;
}

void set_error(char* destination, std::size_t capacity, const char* value) noexcept {
    if (!capacity)
        return;
    std::size_t i{};
    if (value)
        for (; i + 1 < capacity && value[i]; ++i)
            destination[i] = value[i];
    destination[i] = '\0';
}

bool readable(std::uint64_t address, std::uint64_t size, const char** error) noexcept {
    std::uint64_t end{};
    if (!address || !size || address >= build::Objects::kMaxUserAddress || !add(address, size, end)) {
        if (error)
            *error = "invalid or overflowing target range";
        return false;
    }
    while (address < end) {

        MemoryInfo info{};
        std::uint32_t page_info{};
        if (svcQueryMemory(&info, &page_info, address)) {
            if (error)
                *error = "svcQueryMemory failed";
            return false;
        }
        std::uint64_t region_end{};
        if (!(info.perm & Perm_R) || !info.size || info.addr > address ||
            !add(info.addr, info.size, region_end) || region_end <= address) {
            if (error)
                *error = "target range is not readable";
            return false;
        }
        address = std::min(end, region_end);
    }
    return true;
}

bool copy_target(std::uint64_t address, void* output, std::size_t size, const char** error) noexcept {
    if (!output || !readable(address, size, error))
        return false;
    const auto* source = reinterpret_cast<const volatile std::uint8_t*>(address);
    auto* destination = static_cast<std::uint8_t*>(output);
    for (std::size_t i = 0; i < size; ++i)
        destination[i] = source[i];
    return true;
}

template <class T> bool read_target(std::uint64_t address, T& value, const char** error) noexcept {
    return copy_target(address, &value, sizeof(value), error);
}

bool decode_name(std::uint64_t base, std::int32_t name_index, std::uint32_t number, std::string& output,
                 const char** error) {
    if (name_index < 0) {
        if (error)
            *error = "negative FName comparison index";
        return false;
    }
    std::uint64_t blocks_address{}, block_slot{};
    std::uint32_t current_block{}, cursor{};
    if (!add(base, build::Objects::kNameBlocksOffset, blocks_address) ||
        !add(base, build::Objects::kCurrentBlockOffset, block_slot) ||
        !read_target(block_slot, current_block, error) ||
        !add(base, build::Objects::kCurrentByteCursorOffset, block_slot) ||
        !read_target(block_slot, cursor, error))
        return false;
    if (current_block >= build::Objects::kNameBlockLimit || cursor > build::Objects::kNameBlockBytes) {
        if (error)
            *error = "name pool current block/cursor is out of bounds";
        return false;
    }
    const auto index = static_cast<std::uint32_t>(name_index);
    const auto block_index = index >> build::Objects::name_block_shift;
    const auto entry_offset = static_cast<std::uint64_t>(index & build::Objects::name_entry_mask) *
                              build::Objects::name_entry_stride;
    if (block_index > current_block || block_index >= build::Objects::kNameBlockLimit ||
        entry_offset > build::Objects::kNameBlockBytes - build::Objects::name_entry_stride ||
        (block_index == current_block && entry_offset >= cursor)) {
        if (error)
            *error = "FName index exceeds the current name pool";
        return false;
    }
    std::uint64_t slot_address{}, block{};
    if (!add(blocks_address, static_cast<std::uint64_t>(block_index) * 8, slot_address) ||
        !read_target(slot_address, block, error) || !block) {
        if (error && !*error)
            *error = "FName block pointer unavailable";
        return false;
    }
    std::uint64_t entry{};
    if (!add(block, entry_offset, entry)) {
        if (error)
            *error = "FName entry address overflow";
        return false;
    }
    std::uint16_t header{};
    if (!read_target(entry, header, error))
        return false;
    const std::uint32_t length = header >> build::Objects::name_length_shift;
    if (!length || length > 1023) {
        if (error)
            *error = "FName entry length is invalid";
        return false;
    }
    const bool wide = (header & build::Objects::name_wide_mask) != 0;
    const std::uint64_t data_bytes = static_cast<std::uint64_t>(length) * (wide ? 2 : 1);
    std::uint64_t entry_end{};
    if (entry_offset + build::Objects::name_entry_stride + data_bytes > build::Objects::kNameBlockBytes ||
        (block_index == current_block &&
         entry_offset + build::Objects::name_entry_stride + data_bytes > cursor) ||
        !add(entry, build::Objects::name_entry_stride, entry_end)) {
        if (error)
            *error = "FName text exceeds captured pool bounds";
        return false;
    }
    std::array<std::uint8_t, 2046> bytes{};
    if (!copy_target(entry_end, bytes.data(), static_cast<std::size_t>(data_bytes), error))
        return false;

    try {
        if (wide) {
            std::u16string text(length, u'\0');
            std::memcpy(text.data(), bytes.data(), static_cast<std::size_t>(data_bytes));
            output = unreal::utf16_to_utf8(text);
        } else {
            const std::string_view text(reinterpret_cast<const char*>(bytes.data()), length);
            (void)unreal::utf8_to_utf16(text);
            output.assign(text);
        }
        if (output.find('\0') != std::string::npos) {
            if (error)
                *error = "invalid NUL in FName";
            return false;
        }
    } catch (const std::invalid_argument&) {
        if (error)
            *error = "invalid Unicode in FName";
        return false;
    }
    if (number) {
        output.push_back('_');
        char digits[10];
        unsigned count{};
        auto suffix = number - 1;
        do {
            digits[count++] = static_cast<char>('0' + suffix % 10);
            suffix /= 10;
        } while (suffix);
        while (count)
            output.push_back(digits[--count]);
    }
    return true;
}

bool certified_game_thread(std::uint64_t base, const char** error) noexcept {
    std::uint64_t initialized_address{}, thread_address{}, thread_id{};
    std::uint8_t initialized{};
    std::uint32_t game_thread{};
    if (!add(base, build::Objects::kGameThreadInitializedOffset, initialized_address) ||
        !add(base, build::Objects::kGameThreadIdOffset, thread_address) ||
        !read_target(initialized_address, initialized, error) ||
        !read_target(thread_address, game_thread, error))
        return false;
    if (initialized != 1 || !game_thread || svcGetThreadId(&thread_id, CUR_THREAD_HANDLE) ||
        thread_id != game_thread) {
        if (error)
            *error = "current thread does not match initialized SMTVV game thread";
        return false;
    }
    return true;
}

}

ObjectAccess::ObjectAccess(std::uint64_t main_base, bool script_bodies) noexcept
    : main_base_(main_base), script_bodies_(script_bodies) {}

std::optional<unreal::ObjectRegistryView> ObjectAccess::registry() {
    const char* error = nullptr;
    RegistryHeader header{};
    std::uint64_t registry_address{};
    if (!main_base_ || !add(main_base_, build::Objects::kObjectArrayOffset, registry_address) ||
        !read_target(registry_address, header, &error) || !header.chunks || header.num_elements < 0 ||
        header.max_elements < header.num_elements || header.num_chunks <= 0 ||
        header.max_chunks < header.num_chunks ||
        static_cast<std::uint64_t>(header.num_elements) >
            static_cast<std::uint64_t>(header.num_chunks) * build::Objects::kObjectsPerChunk) {
        set_error(last_error_, sizeof(last_error_), error ? error : "object registry unavailable");
        return std::nullopt;
    }
    unreal::ObjectRegistryView view;
    view.header = {reinterpret_cast<void**>(header.chunks), header.max_elements, header.num_elements,
                   header.max_chunks, header.num_chunks};
    const auto chunks = static_cast<std::size_t>(header.num_chunks);
    if (chunks > std::numeric_limits<std::size_t>::max() / sizeof(void*)) {
        set_error(last_error_, sizeof(last_error_), "object registry chunk storage unavailable");
        return std::nullopt;
    }
    view.chunks.resize(chunks);

    if (!copy_target(header.chunks, view.chunks.data(), chunks * sizeof(void*), &error)) {
        set_error(last_error_, sizeof(last_error_),
                  error ? error : "object registry chunk storage unavailable");
        return std::nullopt;
    }
    return view;
}
std::optional<unreal::ObjectRecord> ObjectAccess::object(void* address) {
    const char* error = nullptr;
    ObjectHeader header{};
    if (!read_target(reinterpret_cast<std::uint64_t>(address), header, &error)) {
        set_error(last_error_, sizeof(last_error_), error);
        return std::nullopt;
    }
    return unreal::ObjectRecord{header.flags,
                                header.index,
                                reinterpret_cast<void*>(header.klass),
                                {header.name_index, header.name_number},
                                reinterpret_cast<void*>(header.outer)};
}
std::optional<unreal::ObjectSlot> ObjectAccess::slot(const unreal::ObjectRegistryView& view,
                                                     std::int32_t index) {
    if (index < 0 || index >= view.header.num_elements)
        return std::nullopt;
    const auto chunk_index = static_cast<std::size_t>(index / build::Objects::kObjectsPerChunk);
    if (chunk_index >= view.chunks.size() || !view.chunks[chunk_index])
        return std::nullopt;
    const char* error = nullptr;
    RegistryHeader current{};
    std::uint64_t registry_address{}, chunk_address{}, item_address{}, chunk{};
    if (!add(main_base_, build::Objects::kObjectArrayOffset, registry_address) ||
        !read_target(registry_address, current, &error) ||
        current.chunks != reinterpret_cast<std::uint64_t>(view.header.objects) ||
        index >= current.num_elements || current.num_chunks <= 0 ||
        chunk_index >= static_cast<std::size_t>(current.num_chunks) ||
        !add(current.chunks, chunk_index * sizeof(void*), chunk_address) ||
        !read_target(chunk_address, chunk, &error) ||
        chunk != reinterpret_cast<std::uint64_t>(view.chunks[chunk_index]))
        return std::nullopt;
    ObjectItem value{};
    if (!add(chunk, (index % build::Objects::kObjectsPerChunk) * build::Objects::kObjectItemSize,
             item_address) ||
        !read_target(item_address, value, &error)) {
        set_error(last_error_, sizeof(last_error_), error);
        return std::nullopt;
    }
    return unreal::ObjectSlot{reinterpret_cast<void*>(value.object), value.internal_flags, value.serial};
}
std::size_t ObjectAccess::copy_slots(const unreal::ObjectRegistryView& view, std::int32_t first,
                                     std::span<unreal::ObjectSlot> out) {
    if (out.empty() || first < 0 || first >= view.header.num_elements)
        return 0;
    const auto position = static_cast<std::uint32_t>(first);
    const auto chunk_index = static_cast<std::size_t>(position / build::Objects::kObjectsPerChunk);
    if (chunk_index >= view.chunks.size() || !view.chunks[chunk_index])
        return 0;
    const auto within = static_cast<std::size_t>(position % build::Objects::kObjectsPerChunk);
    const auto count =
        std::min({out.size(), static_cast<std::size_t>(build::Objects::kObjectsPerChunk) - within,
                  static_cast<std::size_t>(view.header.num_elements - first)});

    const char* error = nullptr;
    RegistryHeader current{};
    std::uint64_t registry_address{}, chunk_address{}, run_address{}, chunk{};
    if (!add(main_base_, build::Objects::kObjectArrayOffset, registry_address) ||
        !read_target(registry_address, current, &error) ||
        current.chunks != reinterpret_cast<std::uint64_t>(view.header.objects) || current.num_elements < 0 ||
        static_cast<std::uint64_t>(first) + count > static_cast<std::uint64_t>(current.num_elements) ||
        current.num_chunks <= 0 || chunk_index >= static_cast<std::size_t>(current.num_chunks) ||
        !add(current.chunks, chunk_index * sizeof(void*), chunk_address) ||
        !read_target(chunk_address, chunk, &error) ||
        chunk != reinterpret_cast<std::uint64_t>(view.chunks[chunk_index]))
        return 0;
    std::vector<ObjectItem> items(count);

    if (!add(chunk, within * build::Objects::kObjectItemSize, run_address) ||
        !copy_target(run_address, items.data(), count * sizeof(ObjectItem), &error)) {
        set_error(last_error_, sizeof(last_error_), error);
        return 0;
    }
    for (std::size_t i = 0; i < count; ++i)
        out[i] = {reinterpret_cast<void*>(items[i].object), items[i].internal_flags, items[i].serial};
    return count;
}
std::string ObjectAccess::resolve_name(const unreal::Name& value) {
    const char* error = nullptr;
    std::string output;
    if (!decode_name(main_base_, value.comparison_index, value.number, output, &error)) {
        set_error(last_error_, sizeof(last_error_), error);
        return {};
    }
    return output;
}

const unreal::ReflectionLayout& ObjectAccess::reflection_layout() const noexcept {
    return build::Objects::reflection;
}
bool ObjectAccess::read_memory(const void* source, std::span<std::byte> bytes) const noexcept {
    return platform::safe_copy(source, bytes.data(), bytes.size());
}
unreal::PropertyMetadata ObjectAccess::property(void* field) {
    unreal::PropertyMetadata result;
    result.address = field;
    std::array<std::uint8_t, build::Objects::property_header.extent> bytes{};
    if (!read_memory(field, std::as_writable_bytes(std::span(bytes))))
        return result;
    const auto header = unreal::decode_property_header(bytes, reflection_layout().property);
    if (!header)
        return result;
    unreal::Name type_name{};
    if (header->field_class && read_memory(reinterpret_cast<const void*>(header->field_class),
                                           std::as_writable_bytes(std::span(&type_name, 1))))
        result.type = name(type_name);
    result.name = name({header->name_index, header->name_number});
    result.array_dim = header->array_dim;
    result.element_size = header->element_size;
    result.flags = header->flags;
    result.offset = header->offset;
    return result;
}
bool ObjectAccess::class_default_layout_certified() const {

    constexpr const auto& code = build::Objects::cdo_schema_bytes;
    if (!main_base_ ||
        main_base_ > std::numeric_limits<std::uint64_t>::max() - build::Objects::cdo_schema_rva)
        return false;
    std::array<std::uint8_t, code.size()> live{};
    return read_memory(reinterpret_cast<const void*>(main_base_ + build::Objects::cdo_schema_rva),
                       std::as_writable_bytes(std::span(live))) &&
           live == code;
}

bool ObjectAccess::game_thread() noexcept {
    const char* error = nullptr;
    const bool valid = main_base_ && certified_game_thread(main_base_, &error);
    set_error(last_error_, sizeof(last_error_), error);
    return valid;
}

bool ObjectAccess::mmi_postload_certified(const void* object) const noexcept {
    if (!main_base_ ||
        main_base_ > std::numeric_limits<std::uint64_t>::max() - build::Objects::kDefaultPostLoadOffset)
        return false;
    const auto vtable = platform::safe_read<void*>(object);
    return vtable &&
           platform::safe_read_at<std::uintptr_t>(*vtable, build::Objects::postload_slot).value_or(0) ==
               main_base_ + build::Objects::kDefaultPostLoadOffset;
}

bool ObjectAccess::read(std::uint64_t address, std::span<std::byte> output) noexcept {
    set_error(last_error_, sizeof(last_error_), "");
    const char* error = nullptr;
    if (output.empty()) {
        set_error(last_error_, sizeof(last_error_), "empty read span");
        return false;
    }
    const bool result = copy_target(address, output.data(), output.size(), &error);
    if (!result)
        set_error(last_error_, sizeof(last_error_), error ? error : "read failed");
    return result;
}

const char* ObjectAccess::last_error() const noexcept {
    return last_error_;
}

}
