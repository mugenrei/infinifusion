#pragma once

#include <compare>
#include <concepts>
#include <memory>
#include <set>
#include <string>
#include <string_view>

namespace infinifusion::core {

template <class T> class Shared {
public:
    Shared() = default;
    Shared(T value) : value_(std::make_shared<const T>(std::move(value))) {}
    explicit operator bool() const { return value_ != nullptr; }
    const T& operator*() const { return *value_; }
    const T* operator->() const { return value_.get(); }
    bool operator==(const Shared& other) const {
        return value_ == other.value_ || (value_ && other.value_ && *value_ == *other.value_);
    }

private:
    std::shared_ptr<const T> value_;
};

class SharedText {
public:
    SharedText() = default;
    SharedText(std::string text) {
        if (!text.empty())
            text_ = std::move(text);
    }
    SharedText(std::string_view text) : SharedText(std::string(text)) {}
    SharedText(const char* text) : SharedText(std::string(text)) {}
    const std::string& str() const {
        static const std::string none;
        return text_ ? *text_ : none;
    }
    operator const std::string&() const { return str(); }
    operator std::string_view() const { return str(); }
    bool empty() const { return !text_; }
    bool operator==(const SharedText& other) const = default;
    template <class Other>
        requires std::convertible_to<const Other&, std::string_view>
    bool operator==(const Other& other) const {
        return std::string_view(str()) == std::string_view(other);
    }
    template <class Other>
        requires std::convertible_to<const Other&, std::string_view>
    std::strong_ordering operator<=>(const Other& other) const {
        return std::string_view(str()) <=> std::string_view(other);
    }
    friend std::string operator+(const SharedText& before, const std::string& after) {
        return before.str() + after;
    }
    friend std::string operator+(const std::string& before, const SharedText& after) {
        return before + after.str();
    }

private:
    Shared<std::string> text_;
};

class SharedTexts {
public:
    const SharedText& operator()(std::string_view text) {
        const auto found = texts_.find(text);
        return found != texts_.end() ? *found : *texts_.emplace(text).first;
    }

private:
    std::set<SharedText, std::less<>> texts_;
};

}
