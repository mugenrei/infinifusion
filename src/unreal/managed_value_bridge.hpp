#pragma once

#include "unreal/engine_allocator.hpp"
#include "unreal/engine_bindings.hpp"
#include "unreal/value_operations.hpp"
#include "core/provider.hpp"
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <map>
#include <memory>
#include <span>
#include <string>
#include <string_view>
#include <unordered_set>
#include <vector>

namespace infinifusion::unreal {

class ManagedValueBridge {
    struct Parameter;
    struct State;

public:
    struct ExportTimings {
        std::uint64_t native_us{}, import_us{};
    };
    using Log = std::function<void(std::string_view level, std::string_view message)>;

    class Scratch {
        friend class ManagedValueBridge;
        std::unique_ptr<State> state_;
        explicit Scratch(std::unique_ptr<State> state) noexcept;

    public:
        Scratch() noexcept;
        Scratch(const Scratch&) = delete;
        Scratch& operator=(const Scratch&) = delete;
        Scratch(Scratch&&) noexcept;
        Scratch& operator=(Scratch&&) noexcept;
        ~Scratch() noexcept;
        void* data() const noexcept;
        void* structure() const noexcept;
        bool uncertain() const noexcept;
        void quarantine() noexcept;
        void release() noexcept;
        void cleanup();

        void abandon() noexcept;
    };
    using ParameterFrame = Scratch;

    ManagedValueBridge(ReflectionBindings&, ValueOperations&, EngineAllocator&, Log log = {});
    ~ManagedValueBridge() noexcept;
    ManagedValueBridge(const ManagedValueBridge&) = delete;
    ManagedValueBridge& operator=(const ManagedValueBridge&) = delete;

    void release_export_buffer();
    std::uint64_t unknown_events() const noexcept;
    ExportTimings export_timings() const noexcept;
    void reset_export_timings() noexcept;
    std::size_t struct_stride(void* structure) const;
    ParameterFrame parameter_frame(std::size_t size, std::span<void* const> fields);
    Scratch scratch(void* structure, const void* source = nullptr);
    Scratch scratch_property(void* property, const void* source = nullptr);
    void copy_property(void* property, void* destination, const void* source);

    void exchange_property(void* property, void* destination, Scratch& value);
    bool identical_property(void* property, const void* first, const void* second,
                            bool single_element = false);
    std::string export_property(void* property, const void* source, void* owner, bool single_element = false);
    Scratch scratch_array(void* structure, std::int32_t count);
    void retire_array(void* structure, void* memory, std::int32_t count,
                      const EngineAllocator::Certificate& certificate);
    void copy(void* structure, void* destination, const void* source);
    Name make_name(std::string_view text);
    bool identical(void* structure, const void* first, const void* second);

    bool own_text(void* structure) const;
    void* field(void* structure, std::string_view requested);

    void import(void* property, std::string_view text, void* destination, void* owner,
                bool single_element = false, std::string_view current = {});

    void* entry(void* map_property, void* map, core::PathSegment& key, void* owner, bool add = false);

    std::vector<Name> rows_holding(void* structure, const std::vector<Name>& order,
                                   const std::unordered_map<Name, void*, NameHash>& rows,
                                   const std::map<std::string, std::string>& values, void* owner);
    void put_entry(void* map_property, void* map, const core::PathSegment& key, const Scratch& value,
                   void* owner);

    struct Entry {
        const void* key{};
        void* value{};
    };
    std::vector<Entry> entries(void* map_property, const void* map);
    void* find_entry(void* map_property, const void* map, const void* key);
    void put_entry(void* map_property, void* map, const void* key, const void* value);
    void remove_entry(void* map_property, void* map, const void* key);
    void remove_entry(void* map_property, void* map, const core::PathSegment& key, void* owner);
    bool matches_expected(void* structure, const void* source,
                          const std::map<std::string, std::string>& expected, void* owner);
    void validate_table(void* table) const;

    void add_row(void* table, Name key, const Scratch& row);
    void remove_row(void* table, Name key);

private:
    [[noreturn]] static void fail(const char* message);
    void log_line(std::string_view level, std::string_view message) const noexcept;
    static std::uint64_t elapsed(std::chrono::steady_clock::time_point from) noexcept;
    PropertyMetadata property(void* field) const;
    ValueLifecycle lifecycle(void* structure) const;
    ValueLifecycle property_lifecycle(void* property) const;
    void prepare_export_buffer();
    void quarantine_export() noexcept;
    bool reset_export(StringHeader& text) noexcept;
    void quarantine(void* destination) noexcept;
    bool dispose(State&) noexcept;
    void validate_parameter(const Parameter&) const;
    void* table_row_structure(void* table) const;
    struct MapView;
    MapView map_view(void* map_property, const void* map);
    Scratch map_key(void* map_property, const core::PathSegment& key, void* owner);
    void import_one(void* property, std::string_view text, void* destination, void* owner);
    std::string text_from_engine(std::u16string_view text) const;
    std::u16string input(std::string_view text) const;

    ReflectionBindings& bindings_;
    ValueOperations& operations_;
    EngineAllocator& allocator_;
    Log log_;
    std::unordered_set<State*> owned_;
    std::uint64_t unknown_events_{};
    StringHeader export_buffer_{};
    EngineAllocator::Certificate export_allocator_{};
    bool export_quarantined_{}, export_active_{};
    ExportTimings export_timings_{};
};

}
