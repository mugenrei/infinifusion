#pragma once

#include "core/result.hpp"
#include "core/shared.hpp"

#include <array>
#include <cstdint>
#include <span>
#include <string>
#include <variant>
#include <vector>

namespace infinifusion::core {

enum class ValueKind : std::uint8_t {
    Boolean = 0,
    SignedInteger = 1,
    UnsignedInteger = 2,
    Float = 3,
    String = 4,
    EnumSymbol = 5,
    Bytes = 7,
    Json = 8,
};

std::string_view to_string(ValueKind kind) noexcept;

struct EnumSymbolValue {
    std::string enum_type;
    std::string symbol;
    bool operator==(const EnumSymbolValue&) const = default;
};

class Value {
public:
    Value() : data_(false) {}

    static Value boolean(bool value) { return Value(Data(std::in_place_index<0>, value)); }
    static Value signed_integer(std::int64_t value) { return Value(Data(std::in_place_index<1>, value)); }
    static Value unsigned_integer(std::uint64_t value) { return Value(Data(std::in_place_index<2>, value)); }
    static Value floating(double value) { return Value(Data(std::in_place_index<3>, value)); }
    static Value string(std::string value) { return Value(Data(std::in_place_index<4>, std::move(value))); }
    static Value enum_symbol(std::string enum_type, std::string symbol) {
        return Value(Data(std::in_place_index<5>, EnumSymbolValue{std::move(enum_type), std::move(symbol)}));
    }

    static Value bytes(std::vector<std::uint8_t> value) {
        return Value(Data(std::in_place_index<6>, std::move(value)));
    }
    [[nodiscard]] const std::vector<std::uint8_t>& as_bytes() const { return std::get<6>(data_); }

    static Value json(std::string value) {
        return Value(Data(std::in_place_index<7>, JsonText{std::move(value)}));
    }
    [[nodiscard]] const std::string& as_json() const { return std::get<7>(data_).text; }

    [[nodiscard]] ValueKind kind() const noexcept {
        return data_.index() >= 6 ? static_cast<ValueKind>(data_.index() + 1)
                                  : static_cast<ValueKind>(data_.index());
    }
    [[nodiscard]] bool as_bool() const { return std::get<0>(data_); }
    [[nodiscard]] std::int64_t as_signed() const { return std::get<1>(data_); }
    [[nodiscard]] std::uint64_t as_unsigned() const { return std::get<2>(data_); }
    [[nodiscard]] double as_float() const { return std::get<3>(data_); }
    [[nodiscard]] const std::string& as_string() const { return std::get<4>(data_); }
    [[nodiscard]] const EnumSymbolValue& as_enum() const { return *std::get<5>(data_); }

    bool operator==(const Value& other) const noexcept;

    [[nodiscard]] std::string debug_string() const;

private:
    struct JsonText {
        std::string text;
        bool operator==(const JsonText&) const = default;
    };
    using Data = std::variant<bool, std::int64_t, std::uint64_t, double, std::string, Shared<EnumSymbolValue>,
                              std::vector<std::uint8_t>, JsonText>;
    explicit Value(Data data) : data_(std::move(data)) {}
    Data data_;
};

enum class ScalarKind : std::uint8_t {
    Bool = 0,
    SignedInt = 1,
    UnsignedInt = 2,
    Float = 3,
    Enum = 4,
};

struct EnumEntry {
    std::string name;
    std::int64_t value = 0;
    std::string authored{};
    bool operator==(const EnumEntry&) const = default;
};

struct EnumNames {
    std::string type;
    std::vector<EnumEntry> entries;
    bool operator==(const EnumNames&) const = default;
};

struct FieldType {
    ScalarKind kind = ScalarKind::SignedInt;
    std::uint8_t size = 4;

    std::uint8_t bool_field_mask = 0xFF;
    std::uint8_t bool_true_bits = 0x01;

    bool enum_signed = false;
    bool enum_numeric_allowed = false;
    Shared<EnumNames> enumeration;
    const EnumNames& names() const {
        static const EnumNames none;
        return enumeration ? *enumeration : none;
    }
    bool operator==(const FieldType&) const = default;
};

struct EncodedValue {
    std::vector<std::uint8_t> bytes;
    std::vector<std::uint8_t> mask;
};

std::string whole_number(unsigned bits, bool is_signed);

Result<EncodedValue> encode_value(const Value& value, const FieldType& type);

Result<Value> decode_value(std::span<const std::uint8_t> bytes, const FieldType& type);

}
