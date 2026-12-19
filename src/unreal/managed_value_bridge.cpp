#include "unreal/managed_value_bridge.hpp"

#include "platform/services.hpp"
#include "unreal/engine_text.hpp"
#include "unreal/property_import.hpp"
#include "unreal/property_numeric.hpp"
#include "unreal/property_chain.hpp"
#include "unreal/reflected_name.hpp"
#include "unreal/object_discovery.hpp"
#include "unreal/tbcr_source.hpp"

#include <algorithm>
#include <array>
#include <cstring>
#include <limits>
#include <stdexcept>
#include <unordered_set>
#include <utility>

namespace infinifusion::unreal {
namespace {

template <class T> std::optional<T> read(const void* address) noexcept {
    return platform::safe_read<T>(address);
}
template <class T> std::optional<T> read_at(const void* base, std::ptrdiff_t offset) noexcept {
    return platform::safe_read_at<T>(base, offset);
}

bool reset_string(StringHeader& text) noexcept {
    const std::int32_t empty{};
    if (!platform::write_bytes_safely(&text.num, reinterpret_cast<const std::uint8_t*>(&empty),
                                      sizeof(empty)))
        return false;
    if (!text.data)
        return true;
    constexpr char16_t nul{};
    return platform::write_bytes_safely(text.data, reinterpret_cast<const std::uint8_t*>(&nul), sizeof(nul));
}

std::string diagnostic_text(const ImportDiagnostic& diagnostic) {
    if (diagnostic.unreadable)
        return "<unreadable engine diagnostic>";
    std::size_t length{};
    while (length < diagnostic.first.size() && diagnostic.first[length])
        ++length;
    return utf16_to_utf8(std::u16string_view(diagnostic.first.data(), length));
}

}

struct ManagedValueBridge::Parameter {
    void* field{};
    void* vtable{};
    PropertyMetadata info;
    ValueLifecycle lifecycle;
    std::uint8_t bool_byte{}, bool_mask{};
    bool initialized{};
};

struct ManagedValueBridge::State {
    ManagedValueBridge* bridge{};
    void* structure{};
    void* memory{};
    std::size_t size{}, stride{};
    std::uint32_t alignment{};
    std::int32_t count{1};
    EngineAllocator::Certificate allocator{};
    ValueLifecycle lifecycle{};
    bool initialized{}, unknown{}, property{}, parameters{}, disposed{};
    void* property_vtable{};
    std::uint64_t property_flags{};
    std::int32_t property_width{}, property_dim{};
    std::vector<Parameter> fields;
};

ManagedValueBridge::Scratch::Scratch(std::unique_ptr<State> state) noexcept : state_(std::move(state)) {}
ManagedValueBridge::Scratch::Scratch() noexcept = default;
ManagedValueBridge::Scratch::Scratch(Scratch&&) noexcept = default;
ManagedValueBridge::Scratch& ManagedValueBridge::Scratch::operator=(Scratch&& other) noexcept {
    if (this != &other) {
        if (state_)
            state_->bridge->dispose(*state_);
        state_ = std::move(other.state_);
    }
    return *this;
}
ManagedValueBridge::Scratch::~Scratch() noexcept {
    if (state_)
        state_->bridge->dispose(*state_);
}
void* ManagedValueBridge::Scratch::data() const noexcept {
    return state_ ? state_->memory : nullptr;
}
void* ManagedValueBridge::Scratch::structure() const noexcept {
    return state_ ? state_->structure : nullptr;
}
bool ManagedValueBridge::Scratch::uncertain() const noexcept {
    return state_ && state_->unknown;
}
void ManagedValueBridge::Scratch::quarantine() noexcept {
    if (state_)
        state_->unknown = true;
}
void ManagedValueBridge::Scratch::release() noexcept {
    if (!state_)
        return;
    auto& owned = state_->bridge->owned_;
    owned.erase(std::remove(owned.begin(), owned.end(), state_.get()), owned.end());
    state_->memory = nullptr;
    state_.reset();
}
void ManagedValueBridge::Scratch::cleanup() {
    if (state_ && !state_->bridge->dispose(*state_))
        ManagedValueBridge::fail("managed scratch cleanup outcome unknown");
    state_.reset();
}

ManagedValueBridge::ManagedValueBridge(ReflectionBindings& bindings, ValueOperations& operations,
                                       EngineAllocator& allocator, Log log)
    : bindings_(bindings), operations_(operations), allocator_(allocator), log_(std::move(log)) {}

ManagedValueBridge::~ManagedValueBridge() noexcept {
    try {
        release_export_buffer();
    } catch (...) {
    }
}

[[noreturn]] void ManagedValueBridge::fail(const char* message) {
    throw std::runtime_error(message);
}

void ManagedValueBridge::log_line(std::string_view level, std::string_view message) const noexcept {
    if (!log_)
        return;
    try {
        log_(level, message);
    } catch (...) {
    }
}

std::uint64_t ManagedValueBridge::elapsed(std::chrono::steady_clock::time_point from) noexcept {
    return static_cast<std::uint64_t>(
        std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now() - from)
            .count());
}

PropertyMetadata ManagedValueBridge::property(void* field) const {
    if (!field)
        fail("managed reflected property unavailable");
    auto info = bindings_.property(field);
    if (info.address != field || info.name.empty() || info.type.empty() || info.array_dim <= 0 ||
        info.element_size <= 0 || info.offset < 0)
        fail("managed reflected property metadata invalid");
    return info;
}

ValueLifecycle ManagedValueBridge::lifecycle(void* structure) const {
    const auto value = operations_.structure_lifecycle(structure);
    if (!value || !value->initialize || !value->destroy || value->size == 0 || value->alignment == 0 ||
        (value->alignment & (value->alignment - 1)))
        fail("managed RowStruct size/alignment/lifecycle unsupported");
    return *value;
}

ValueLifecycle ManagedValueBridge::property_lifecycle(void* property_field) const {
    const auto info = property(property_field);
    if (static_cast<std::uint64_t>(info.element_size) >
        std::numeric_limits<std::size_t>::max() / static_cast<std::uint64_t>(info.array_dim))
        fail("managed property lifecycle/layout unavailable");
    const auto value = operations_.property_lifecycle(property_field);
    if (!value || !value->initialize || !value->destroy || value->size == 0 || value->alignment == 0 ||
        (value->alignment & (value->alignment - 1)) ||
        value->size != static_cast<std::size_t>(info.element_size) * static_cast<std::size_t>(info.array_dim))
        fail("managed property lifecycle/layout unavailable");
    return *value;
}

void ManagedValueBridge::quarantine_export() noexcept {
    export_buffer_ = {};
    export_quarantined_ = true;
    ++unknown_events_;
}

bool ManagedValueBridge::reset_export(StringHeader& text) noexcept {
    return reset_string(text);
}

void ManagedValueBridge::prepare_export_buffer() {
    if (export_quarantined_)
        fail("managed export buffer ownership quarantined");
    if (export_buffer_.data) {
        if (!allocator_.unchanged(export_allocator_) || export_buffer_.max <= 0 ||
            !platform::is_writable_range(export_buffer_.data,
                                         static_cast<std::size_t>(export_buffer_.max) * sizeof(char16_t))) {
            quarantine_export();
            fail("managed export buffer allocator/range changed");
        }
    } else {
        if (!allocator_.certify(export_allocator_)) {
            quarantine_export();
            fail("managed export buffer allocator unavailable");
        }
        void* allocated{};
        if (!allocator_.resize(export_allocator_, nullptr, 256 * sizeof(char16_t), &allocated) ||
            !allocated || !allocator_.unchanged(export_allocator_) ||
            reinterpret_cast<std::uintptr_t>(allocated) % alignof(char16_t) ||
            !platform::is_writable_range(allocated, 256 * sizeof(char16_t))) {
            quarantine_export();
            fail("managed export buffer allocation outcome unknown");
        }
        export_buffer_ = {static_cast<char16_t*>(allocated), 0, 256};
    }
    if (!reset_export(export_buffer_)) {
        quarantine_export();
        fail("managed export buffer reset outcome unknown");
    }
}

std::u16string ManagedValueBridge::input(std::string_view text) const {
    if (text.find('\0') != std::string_view::npos)
        fail("managed import input contains NUL");
    std::u16string wide;
    try {
        wide = utf8_to_utf16(text);
    } catch (const std::invalid_argument&) {
        fail("managed import invalid UTF-8");
    }
    if (!text.empty() && wide.empty())
        fail("managed import invalid UTF-8");
    return wide;
}

std::string ManagedValueBridge::text_from_engine(std::u16string_view text) const {
    try {
        return utf16_to_utf8(text);
    } catch (const std::invalid_argument&) {
        fail("managed engine text invalid UTF-16");
    }
}

void ManagedValueBridge::quarantine(void* destination) noexcept {
    const auto address = reinterpret_cast<std::uintptr_t>(destination);
    for (auto* state : owned_) {
        const auto begin = reinterpret_cast<std::uintptr_t>(state->memory);
        if (address >= begin && address - begin < state->size)
            state->unknown = true;
    }
    ++unknown_events_;
}

bool ManagedValueBridge::dispose(State& state) noexcept {
    if (state.disposed)
        return !state.unknown;
    state.disposed = true;
    const auto at = std::find(owned_.begin(), owned_.end(), &state);
    if (at != owned_.end())
        owned_.erase(at);
    if (!state.memory) {
        if (state.unknown)
            ++unknown_events_;
        return !state.unknown;
    }
    if (state.parameters) {
        std::string why = "quarantined before cleanup";
        if (!state.unknown) {
            try {
                if (!allocator_.unchanged(state.allocator) ||
                    !platform::is_writable_range(state.memory, state.size) ||
                    reinterpret_cast<std::uintptr_t>(state.memory) % state.alignment)
                    fail("managed parameter storage certificate changed");
                for (const auto& field : state.fields)
                    validate_parameter(field);
                for (auto it = state.fields.rbegin(); it != state.fields.rend(); ++it) {
                    if (!it->initialized || (it->info.flags & 0x1000000000ull))
                        continue;
                    validate_parameter(*it);
                    if (!operations_.destroy_property(it->lifecycle.destroy, it->field,
                                                      static_cast<std::uint8_t*>(state.memory) +
                                                          it->info.offset))
                        fail("managed parameter destruction outcome unknown");
                    it->initialized = false;
                }
                void* freed{};
                if (!allocator_.unchanged(state.allocator) ||
                    !allocator_.resize(state.allocator, state.memory, 0, &freed) || freed)
                    fail("managed parameter free outcome unknown");
            } catch (const std::exception& error) {
                why = error.what();
                state.unknown = true;
            } catch (...) {
                why = "unknown exception";
                state.unknown = true;
            }
        }
        if (state.unknown) {
            ++unknown_events_;
            log_line("ERROR", "managed parameter frame quarantined (" + why + "): no cleanup retry");
        }
        state.memory = nullptr;
        return !state.unknown;
    }
    if (!state.unknown) {
        try {
            const auto live =
                state.property ? property_lifecycle(state.structure) : lifecycle(state.structure);
            const auto info = state.property ? property(state.structure) : PropertyMetadata{};
            if (live.destroy != state.lifecycle.destroy || live.size != state.stride ||
                live.alignment != state.alignment || !allocator_.unchanged(state.allocator) ||
                (state.property &&
                 (info.flags != state.property_flags || info.element_size != state.property_width ||
                  info.array_dim != state.property_dim ||
                  read<void*>(state.structure).value_or(nullptr) != state.property_vtable)))
                state.unknown = true;
            else if (state.initialized) {
                const auto flags = state.property ? property(state.structure).flags : 0;
                const bool destroyed =
                    state.property ? ((flags & 0x1000000000ull) ||
                                      operations_.destroy_property(state.lifecycle.destroy, state.structure,
                                                                   state.memory))
                                   : operations_.destroy_structure(state.lifecycle.destroy, state.structure,
                                                                   state.memory, state.count);
                if (!destroyed)
                    state.unknown = true;
            }
            if (!state.unknown) {
                void* result{};
                if (!allocator_.resize(state.allocator, state.memory, 0, &result) || result)
                    state.unknown = true;
            }
        } catch (...) {
            state.unknown = true;
        }
    }
    if (state.unknown) {
        ++unknown_events_;
        log_line("ERROR",
                 "managed scratch quarantined: engine ownership/lifecycle outcome unknown; no cleanup retry");
    }
    state.memory = nullptr;
    return !state.unknown;
}

void ManagedValueBridge::validate_parameter(const Parameter& field) const {
    const auto current = property(field.field);
    if (current.name != field.info.name || current.type != field.info.type ||
        current.offset != field.info.offset || current.flags != field.info.flags ||
        current.element_size != field.info.element_size || current.array_dim != field.info.array_dim ||
        read<void*>(field.field).value_or(nullptr) != field.vtable)
        fail("managed parameter schema changed");
    const auto live = property_lifecycle(field.field);
    if (live.initialize != field.lifecycle.initialize || live.destroy != field.lifecycle.destroy ||
        live.size != field.lifecycle.size || live.alignment != field.lifecycle.alignment)
        fail("managed parameter lifecycle changed");
    const auto& layout = bindings_.reflection_layout();
    if (field.bool_mask &&
        (read_at<std::uint8_t>(field.field, layout.bool_byte).value_or(255) != field.bool_byte ||
         read_at<std::uint8_t>(field.field, layout.bool_mask).value_or(0) != field.bool_mask))
        fail("managed parameter boolean layout changed");
}

ManagedValueBridge::Scratch ManagedValueBridge::scratch_array(void* structure, std::int32_t count) {
    if (count < 0)
        fail("managed array count invalid");
    const auto live = lifecycle(structure);
    auto state = std::make_unique<State>();
    state->bridge = this;
    state->structure = structure;
    state->stride = live.size;
    state->alignment = live.alignment;
    state->count = count;
    state->lifecycle = live;
    if (static_cast<std::size_t>(count) > std::numeric_limits<std::size_t>::max() / live.size)
        fail("managed array byte size overflow");
    state->size = live.size * static_cast<std::size_t>(count);
    if (state->size > static_cast<std::size_t>(std::numeric_limits<std::int32_t>::max()))
        fail("managed array exceeds native lifecycle byte capacity");
    if (!allocator_.certify(state->allocator))
        fail("managed scratch allocator certificate mismatch");
    owned_.push_back(state.get());
    Scratch result(std::move(state));
    auto& current = *result.state_;
    if (!count)
        return result;
    if (!allocator_.resize(current.allocator, nullptr, current.size, &current.memory, live.alignment) ||
        !current.memory) {
        current.unknown = true;
        fail("managed scratch allocation outcome unknown");
    }
    if (reinterpret_cast<std::uintptr_t>(current.memory) % live.alignment ||
        !platform::is_writable_range(current.memory, current.size))
        fail("managed scratch allocation range/alignment mismatch");
    if (!operations_.initialize_structure(live.initialize, structure, current.memory, count)) {
        current.unknown = true;
        fail("managed scratch initialization outcome unknown");
    }
    current.initialized = true;
    return result;
}

ManagedValueBridge::Scratch ManagedValueBridge::scratch(void* structure, const void* source) {
    auto result = scratch_array(structure, 1);
    if (source)
        copy(structure, result.data(), source);
    return result;
}

ManagedValueBridge::Scratch ManagedValueBridge::scratch_property(void* property_field, const void* source) {
    const auto live = property_lifecycle(property_field);
    auto state = std::make_unique<State>();
    state->bridge = this;
    state->structure = property_field;
    state->stride = live.size;
    state->size = live.size;
    state->alignment = live.alignment;
    state->lifecycle = live;
    state->property = true;
    const auto info = property(property_field);
    state->property_flags = info.flags;
    state->property_width = info.element_size;
    state->property_dim = info.array_dim;
    state->property_vtable = read<void*>(property_field).value_or(nullptr);
    if (!allocator_.certify(state->allocator))
        fail("managed property allocator certificate mismatch");
    owned_.push_back(state.get());
    Scratch result(std::move(state));
    auto& current = *result.state_;
    if (!allocator_.resize(current.allocator, nullptr, current.size, &current.memory, live.alignment) ||
        !current.memory) {
        current.unknown = true;
        fail("managed property allocation outcome unknown");
    }
    if (reinterpret_cast<std::uintptr_t>(current.memory) % live.alignment ||
        !platform::is_writable_range(current.memory, current.size))
        fail("managed property allocation range/alignment unavailable");
    const auto flags = property(property_field).flags;
    if (flags & 0x200ull)
        std::memset(current.memory, 0, current.size);
    else if (!operations_.initialize_property(live.initialize, property_field, current.memory)) {
        current.unknown = true;
        fail("managed property initialization outcome unknown");
    }
    current.initialized = true;
    if (source)
        copy_property(property_field, current.memory, source);
    return result;
}

void ManagedValueBridge::copy_property(void* property_field, void* destination, const void* source) {
    const auto live = property_lifecycle(property_field);
    if (!destination || !source || !platform::is_writable_range(destination, live.size) ||
        !platform::is_readable_range(source, live.size))
        fail("managed property copy range unavailable");
    if (destination == source)
        return;
    const auto info = property(property_field);
    if (info.flags & 0x40000000ull)
        std::memcpy(destination, source, live.size);
    else if (!operations_.copy_property(property_field, destination, source, info.array_dim)) {
        quarantine(destination);
        fail("managed property copy outcome unknown");
    }
}

bool ManagedValueBridge::identical_property(void* property_field, const void* first, const void* second,
                                            bool single_element) {
    const auto live = property_lifecycle(property_field);
    const auto info = property(property_field);
    const auto width = single_element ? static_cast<std::size_t>(info.element_size) : live.size;
    if (!first || !second || !platform::is_readable_range(first, width) ||
        !platform::is_readable_range(second, width))
        fail("managed property comparison range/dispatch unavailable");
    for (int i = 0; i < (single_element ? 1 : info.array_dim); ++i) {
        bool same{};
        if (!operations_.identical_property(
                property_field, static_cast<const std::uint8_t*>(first) + i * info.element_size,
                static_cast<const std::uint8_t*>(second) + i * info.element_size, same))
            fail("managed property comparison outcome unknown");
        if (!same)
            return false;
    }
    return true;
}

std::string ManagedValueBridge::export_property(void* property_field, const void* source, void* owner,
                                                bool single_element) {
    const auto layout_started = std::chrono::steady_clock::now();
    const auto live = property_lifecycle(property_field);
    const auto info = property(property_field);
    if (!source || !platform::is_readable_range(
                       source, single_element ? static_cast<std::size_t>(info.element_size) : live.size))
        fail("managed property export range/dispatch unavailable");
    if (export_active_)
        fail("managed export buffer synchronous reentry unavailable");
    if (export_quarantined_)
        fail("managed export buffer ownership quarantined");
    export_active_ = true;
    struct ExportGuard {
        bool& active;
        ~ExportGuard() { active = false; }
    } guard{export_active_};
    export_timings_.layout_us += elapsed(layout_started);
    std::string result;
    const auto count = single_element ? 1 : info.array_dim;
    if (count > 1)
        result = '(';
    for (int i = 0; i < count; ++i) {
        const auto buffer_started = std::chrono::steady_clock::now();
        prepare_export_buffer();
        export_timings_.buffer_us += elapsed(buffer_started);
        auto text = export_buffer_;
        export_buffer_ = {};
        const auto native_started = std::chrono::steady_clock::now();
        if (!operations_.export_property(property_field, text,
                                         static_cast<const std::uint8_t*>(source) + i * info.element_size,
                                         owner)) {
            quarantine_export();
            fail("managed property export allocation outcome unknown");
        }
        export_timings_.native_us += elapsed(native_started);
        const auto copy_started = std::chrono::steady_clock::now();
        try {
            if (text.num < 0 || text.max < text.num || ((text.max > 0) != bool(text.data)) ||
                !allocator_.unchanged(export_allocator_) ||
                (text.data && (reinterpret_cast<std::uintptr_t>(text.data) % alignof(char16_t) ||
                               !platform::is_writable_range(text.data, static_cast<std::size_t>(text.max) *
                                                                           sizeof(char16_t)))))
                fail("managed export string header/allocator invalid; quarantined");
            std::u16string copied;
            if (!text.num && text.data && read<char16_t>(text.data).value_or(u'x') != u'\0')
                fail("managed empty export buffer unterminated");
            if (text.num) {
                copied.resize(static_cast<std::size_t>(text.num));
                if (!platform::safe_copy(text.data, copied.data(), copied.size() * sizeof(char16_t)) ||
                    copied.back() != u'\0')
                    fail("managed export string unreadable or unterminated");
                copied.pop_back();
            }
            const auto utf8 = text_from_engine(copied);
            if ((!copied.empty() && utf8.empty()) || utf8.find('\0') != std::string::npos)
                fail("managed export string encoding invalid");
            if (i)
                result += ',';
            result += utf8;
            export_buffer_ = text;
            export_timings_.copy_us += elapsed(copy_started);
        } catch (...) {
            quarantine_export();
            throw;
        }
    }
    if (count > 1)
        result += ')';
    return result;
}

void ManagedValueBridge::release_export_buffer() {
    if (export_active_)
        fail("managed export buffer release during export");
    if (export_quarantined_)
        return;
    if (!export_buffer_.data)
        return;
    EngineAllocator::Certificate fresh{};
    void* freed{};
    auto* memory = export_buffer_.data;
    export_buffer_ = {};
    if (!allocator_.unchanged(export_allocator_) || !allocator_.certify(fresh) ||
        !allocator_.unchanged(fresh) || !allocator_.resize(fresh, memory, 0, &freed) || freed) {
        quarantine_export();
        fail("managed export buffer free outcome unknown");
    }
}

std::uint64_t ManagedValueBridge::unknown_events() const noexcept {
    return unknown_events_;
}
ManagedValueBridge::ExportTimings ManagedValueBridge::export_timings() const noexcept {
    return export_timings_;
}
void ManagedValueBridge::reset_export_timings() noexcept {
    export_timings_ = {};
}
std::size_t ManagedValueBridge::struct_stride(void* structure) const {
    return lifecycle(structure).size;
}

ManagedValueBridge::ParameterFrame ManagedValueBridge::parameter_frame(std::size_t size,
                                                                       std::span<void* const> fields) {
    if (size > std::numeric_limits<std::uint16_t>::max() || (!size && !fields.empty()))
        fail("managed parameter frame exceeds native UFunction ParmsSize representation");
    auto state = std::make_unique<State>();
    state->bridge = this;
    state->parameters = true;
    state->size = size;
    state->alignment = 1;
    const auto& layout = bindings_.reflection_layout();
    for (auto* field : fields) {
        const auto info = property(field);
        const auto live = property_lifecycle(field);
        if (!(info.flags & 0x80ull) || info.offset < 0 || static_cast<std::size_t>(info.offset) > size ||
            live.size > size - static_cast<std::size_t>(info.offset) ||
            static_cast<std::size_t>(info.offset) % live.alignment)
            fail("managed parameter offset/size/alignment invalid");
        Parameter parameter;
        parameter.field = field;
        parameter.info = info;
        parameter.vtable = read<void*>(field).value_or(nullptr);
        parameter.lifecycle = live;
        if (info.type == "BoolProperty" && info.array_dim == 1 && info.element_size == 1 &&
            (info.flags & 0x200ull) && (info.flags & 0x1000000000ull)) {
            parameter.bool_byte = read_at<std::uint8_t>(field, layout.bool_byte).value_or(255);
            parameter.bool_mask = read_at<std::uint8_t>(field, layout.bool_mask).value_or(0);
            if (parameter.bool_byte || !parameter.bool_mask)
                fail("managed parameter boolean layout unsupported");
        }
        for (const auto& prior : state->fields) {
            if (prior.field == field)
                fail("duplicate managed parameter property");
            const auto start = static_cast<std::size_t>(info.offset);
            const auto other = static_cast<std::size_t>(prior.info.offset);
            if (start < other + prior.lifecycle.size && other < start + live.size &&
                !(parameter.bool_mask && prior.bool_mask && start == other &&
                  !(parameter.bool_mask & prior.bool_mask)))
                fail("overlapping managed parameter properties");
        }
        state->alignment = std::max(state->alignment, live.alignment);
        state->fields.push_back(std::move(parameter));
    }
    if (!allocator_.certify(state->allocator))
        fail("managed parameter allocator unavailable");
    owned_.push_back(state.get());
    ParameterFrame frame(std::move(state));
    auto& current = *frame.state_;
    if (!size)
        return frame;
    if (!allocator_.resize(current.allocator, nullptr, size, &current.memory, current.alignment) ||
        !current.memory) {
        current.unknown = true;
        fail("managed parameter allocation outcome unknown");
    }
    if (!allocator_.unchanged(current.allocator) ||
        reinterpret_cast<std::uintptr_t>(current.memory) % current.alignment ||
        !platform::is_writable_range(current.memory, size)) {
        current.unknown = true;
        fail("managed parameter allocation certificate changed");
    }
    std::memset(current.memory, 0, size);
    for (auto& field : current.fields) {
        try {
            validate_parameter(field);
        } catch (...) {
            current.unknown = true;
            throw;
        }
        if (!(field.info.flags & 0x200ull) &&
            !operations_.initialize_property(field.lifecycle.initialize, field.field,
                                             static_cast<std::uint8_t*>(current.memory) +
                                                 field.info.offset)) {
            current.unknown = true;
            fail("managed parameter initialization outcome unknown");
        }
        field.initialized = true;
    }
    return frame;
}

void ManagedValueBridge::retire_array(void* structure, void* memory, std::int32_t count,
                                      const EngineAllocator::Certificate& certificate) {
    const auto live = lifecycle(structure);
    if (count < 0 || !allocator_.unchanged(certificate) ||
        static_cast<std::size_t>(count) > std::numeric_limits<std::size_t>::max() / live.size ||
        (count &&
         (!memory || !platform::is_writable_range(memory, live.size * static_cast<std::size_t>(count))))) {
        ++unknown_events_;
        fail("managed old array cleanup guard changed; quarantined");
    }
    if (!memory)
        return;
    if (count && !operations_.destroy_structure(live.destroy, structure, memory, count)) {
        ++unknown_events_;
        fail("managed old array destruction outcome unknown; quarantined");
    }
    void* returned{};
    if (!allocator_.resize(certificate, memory, 0, &returned) || returned) {
        ++unknown_events_;
        fail("managed old array free outcome unknown; quarantined");
    }
}

void ManagedValueBridge::copy(void* structure, void* destination, const void* source) {
    const auto live = lifecycle(structure);
    if (!destination || !source || !platform::is_writable_range(destination, live.size) ||
        !platform::is_readable_range(source, live.size))
        fail("managed copy range unavailable");
    if (destination == source)
        return;
    if (!operations_.copy_structure(structure, destination, source)) {
        quarantine(destination);
        fail("managed copy outcome unknown");
    }
}

Name ManagedValueBridge::make_name(std::string_view text) {
    auto wide = input(text);
    if (wide.empty())
        fail("managed row key is empty");
    Name name{};
    if (!operations_.make_name(wide.c_str(), wide.size(), name))
        fail("managed name construction outcome unknown");
    if (name.comparison_index <= 0)
        fail("managed row key resolved to None or invalid name");
    return name;
}

bool ManagedValueBridge::identical(void* structure, const void* first, const void* second) {
    const auto live = lifecycle(structure);
    if (!first || !second || !platform::is_readable_range(first, live.size) ||
        !platform::is_readable_range(second, live.size))
        fail("managed row comparison range unavailable");
    bool result{};
    if (!operations_.identical_structure(structure, first, second, result))
        fail("managed row comparison outcome unknown");
    return result;
}

void* ManagedValueBridge::field(void* structure, std::string_view requested) {
    void* selected{};
    if (!visit_property_names(structure, bindings_.reflection_layout().fields,
                              [&](void* candidate, const Name& name) {
                                  if (reflected_name_equal(bindings_.name(name), requested)) {
                                      selected = candidate;
                                      return false;
                                  }
                                  return true;
                              }))
        fail("managed reflected property chain unreadable or cyclic");
    return selected;
}

void ManagedValueBridge::import(void* property_field, std::string_view text, void* destination, void* owner,
                                bool single_element) {
    ImportCallbacks callbacks;
    const auto& layout = bindings_.reflection_layout();
    callbacks.describe = [&](std::uintptr_t token) {
        auto* current = reinterpret_cast<void*>(token);
        const auto info = property(current);
        if (info.array_dim <= 0 || info.element_size <= 0)
            fail("managed import reflected layout invalid");
        ImportSchema schema;
        schema.fixed_count =
            single_element && current == property_field ? 1 : static_cast<std::size_t>(info.array_dim);
        if (info.type == "StructProperty")
            schema.kind = ImportKind::Struct;
        else if (info.type == "ArrayProperty")
            schema.kind = ImportKind::Array;
        else if (info.type == "SetProperty")
            schema.kind = ImportKind::Set;
        else if (info.type == "MapProperty")
            schema.kind = ImportKind::Map;
        if (schema.kind == ImportKind::Array || schema.kind == ImportKind::Set)
            schema.inner = reinterpret_cast<std::uintptr_t>(
                read_at<void*>(current, layout.property_inner).value_or(nullptr));
        else if (schema.kind == ImportKind::Map) {
            schema.key = reinterpret_cast<std::uintptr_t>(
                read_at<void*>(current, layout.property_inner).value_or(nullptr));
            schema.value = reinterpret_cast<std::uintptr_t>(
                read_at<void*>(current, layout.property_second).value_or(nullptr));
        }
        return schema;
    };
    callbacks.member = [&](std::uintptr_t token, std::string_view name) {
        auto* structure =
            read_at<void*>(reinterpret_cast<void*>(token), layout.property_inner).value_or(nullptr);
        return reinterpret_cast<std::uintptr_t>(structure ? field(structure, name) : nullptr);
    };
    callbacks.scalar_validation = [&](std::uintptr_t token, std::string_view leaf) {
        auto* current = reinterpret_cast<void*>(token);
        const auto info = property(current);
        if (info.type == "EnumProperty") {
            if (leaf.empty() || leaf.front() != '"') {
                auto* underlying = read_at<void*>(current, layout.property_inner).value_or(nullptr);
                validate_property_numeric(property(underlying).type, leaf);
            }
        } else if (info.type != "ByteProperty" || leaf.empty() || leaf.front() != '"' ||
                   !read_at<void*>(current, layout.property_inner).value_or(nullptr)) {
            validate_property_numeric(info.type, leaf);
        }
        if (info.type == "ObjectProperty" || info.type == "ClassProperty") {
            void* resolved{};
            if (info.element_size != static_cast<std::int32_t>(sizeof(resolved)))
                fail("hard reference layout invalid");
            import_one(current, leaf, &resolved, owner);
        }
    };
    const auto prepared =
        prepare_property_import(reinterpret_cast<std::uintptr_t>(property_field), text, callbacks);
    const auto root = property(property_field);
    const auto stride = root.element_size;
    if (stride <= 0 || !destination ||
        !platform::is_writable_range(destination, static_cast<std::size_t>(stride) * prepared.size()))
        fail("managed import destination range unavailable");
    for (std::size_t i = 0; i < prepared.size(); ++i)
        import_one(property_field, prepared[i], static_cast<std::uint8_t*>(destination) + i * stride, owner);
}

void ManagedValueBridge::import_one(void* property_field, std::string_view text, void* destination,
                                    void* owner) {
    auto wide = input(text);
    const auto info = property(property_field);
    if (!destination || info.element_size <= 0 ||
        !platform::is_writable_range(destination, static_cast<std::size_t>(info.element_size)))
        fail("managed import property dispatch/range unavailable");
    ImportDiagnostic diagnostic{};
    const char16_t* cursor{};
    const auto import_started = std::chrono::steady_clock::now();
    const bool imported =
        operations_.import_property(property_field, wide.c_str(), destination, owner, diagnostic, cursor);
    export_timings_.import_us += elapsed(import_started);
    if (!imported) {
        quarantine(destination);
        fail("managed import outcome unknown");
    }
    if (diagnostic.messages) {
        std::string message = "managed import rejected: ";
        message += diagnostic_text(diagnostic);
        if (diagnostic.truncated)
            message += " [diagnostic truncated]";
        throw std::runtime_error(message);
    }
    const auto begin = reinterpret_cast<std::uintptr_t>(wide.c_str());
    const auto end = begin + wide.size() * sizeof(char16_t);
    const auto at = reinterpret_cast<std::uintptr_t>(cursor);
    if (!cursor || at < begin || at > end || (at - begin) % sizeof(char16_t))
        fail("managed import returned invalid/failure cursor");
    while (*cursor && engine_text_whitespace(*cursor))
        ++cursor;
    if (*cursor)
        fail("managed import did not consume complete value");
    if ((info.type == "ObjectProperty" || info.type == "ClassProperty") &&
        !read<void*>(destination).value_or(nullptr) && text != "None" && text != "\"None\"")
        fail("managed hard reference did not resolve");
}

bool ManagedValueBridge::matches_expected(void* structure, const void* source,
                                          const std::map<std::string, std::string>& expected, void* owner) {
    if (expected.empty())
        return true;
    if (!source)
        return false;
    auto staged = scratch(structure, source);
    const auto size = struct_stride(structure);
    for (const auto& [name, text] : expected) {
        auto* selected = field(structure, name);
        const auto info = selected ? property(selected) : PropertyMetadata{};
        if (!selected || info.offset < 0 || static_cast<std::size_t>(info.offset) >= size ||
            info.array_dim <= 0 || info.element_size <= 0 ||
            static_cast<std::uint64_t>(info.element_size) * static_cast<std::uint64_t>(info.array_dim) >
                size - static_cast<std::size_t>(info.offset))
            throw std::runtime_error("expected field layout unavailable: " + name);
        import(selected, text, static_cast<std::uint8_t*>(staged.data()) + info.offset, owner);
    }
    const bool matches = identical(structure, staged.data(), source);
    staged.cleanup();
    return matches;
}

void* ManagedValueBridge::table_row_structure(void* table) const {
    const auto offset = bindings_.reflection_layout().table_row_struct;
    if (offset < 0)
        fail("managed table row-structure offset unavailable");
    const auto structure = read_at<void*>(table, offset);
    if (!structure || !*structure)
        fail("managed table row structure unavailable");
    return *structure;
}

bool ManagedValueBridge::is_data_table(void* table) const {
    const auto& layout = bindings_.reflection_layout();
    if (!table || layout.object_class < 0 ||
        layout.fields.super > static_cast<std::size_t>(std::numeric_limits<std::ptrdiff_t>::max()))
        return false;
    auto current = read_at<void*>(table, layout.object_class);
    if (!current || !*current)
        return false;
    std::unordered_set<void*> seen;
    while (*current) {
        if (!seen.insert(*current).second)
            return false;
        if (object_path(bindings_, *current) == "/Script/Engine.DataTable")
            return true;
        current = read_at<void*>(*current, static_cast<std::ptrdiff_t>(layout.fields.super));
        if (!current)
            return false;
    }
    return false;
}

void ManagedValueBridge::validate_table(void* table) const {
    if (!is_data_table(table))
        fail("managed table class ancestry mismatch");
    (void)lifecycle(table_row_structure(table));
    if (!operations_.validate_table(table))
        fail("managed table operation dispatch mismatch");
}

void ManagedValueBridge::add_row(void* table, Name key, const void* source) {
    validate_table(table);
    auto* structure = table_row_structure(table);
    const auto live = lifecycle(structure);
    const auto staged = std::find_if(owned_.begin(), owned_.end(), [&](const State* state) {
        return state->memory == source && state->structure == structure && state->initialized &&
               !state->unknown;
    });
    if (!source || staged == owned_.end() || !platform::is_readable_range(source, live.size))
        fail("managed AddRow requires a compatible owned scratch row");
    if (!operations_.add_row(table, key, source))
        fail("managed AddRow mutation outcome unknown");
}

void ManagedValueBridge::remove_row(void* table, Name key) {
    validate_table(table);
    if (!operations_.remove_row(table, key))
        fail("managed RemoveRow mutation outcome unknown");
}

}
