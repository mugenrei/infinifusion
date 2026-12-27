#pragma once

#include "unreal/engine_types.hpp"
#include <array>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <optional>
#include <stdexcept>
#include <string_view>

namespace infinifusion::unreal {

struct ValueLifecycle {
    void* initialize{};
    void* destroy{};
    std::size_t size{};
    std::uint32_t alignment{};
};

struct ImportDiagnostic {
    std::uint32_t messages{};
    bool unreadable{}, truncated{};
    std::array<char16_t, 1024> first{};
};
struct ValuePublicationSupport {
    bool table{}, message{};
};

struct NotLoaded : std::runtime_error {
    using std::runtime_error::runtime_error;
};

class ValueOperations {
public:
    virtual ~ValueOperations() = default;

    std::function<void(void* property, std::string_view reference)> before_reference;
    virtual ValuePublicationSupport publication_operations() noexcept = 0;
    virtual std::optional<ValueLifecycle> structure_lifecycle(void*) noexcept = 0;
    virtual std::optional<ValueLifecycle> property_lifecycle(void*) noexcept = 0;
    virtual bool initialize_structure(void* entry, void* type, void* value, std::int32_t count) noexcept = 0;
    virtual bool destroy_structure(void* entry, void* type, void* value, std::int32_t count) noexcept = 0;
    virtual bool initialize_property(void* entry, void* property, void* value) noexcept = 0;
    virtual bool destroy_property(void* entry, void* property, void* value) noexcept = 0;
    virtual bool copy_structure(void* type, void* destination, const void* source) noexcept = 0;
    virtual bool identical_structure(void* type, const void* first, const void* second,
                                     bool& result) noexcept = 0;
    virtual bool copy_property(void* property, void* destination, const void* source,
                               std::int32_t count) noexcept = 0;
    virtual bool identical_property(void* property, const void* first, const void* second,
                                    bool& result) noexcept = 0;
    virtual bool export_property(void* property, StringHeader& output, const void* source,
                                 void* owner) noexcept = 0;
    virtual bool import_property(void* property, const char16_t* input, void* destination, void* owner,
                                 ImportDiagnostic& diagnostic, const char16_t*& cursor) noexcept = 0;

    virtual bool make_name(const char16_t* input, std::size_t length, Name& output) noexcept = 0;
    virtual bool validate_table(void* table) noexcept = 0;
    virtual bool add_row(void* table, Name key, const void* initialized_source) noexcept = 0;
    virtual bool remove_row(void* table, Name key) noexcept = 0;

    virtual bool put_entry(void* , void* , const void* ,
                           const void* ) noexcept {
        return false;
    }
    virtual bool remove_entry(void* , void* , const void* ,
                              bool& ) noexcept {
        return false;
    }
};

}
