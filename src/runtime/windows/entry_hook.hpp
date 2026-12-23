#pragma once

#include "runtime/windows/build_descriptor.hpp"

#include <atomic>
#include <cstdint>
#include <vector>

namespace infinifusion::runtime::windows {

class EntryHooks {
public:
    explicit EntryHooks(std::uint8_t* image);
    ~EntryHooks();
    EntryHooks(const EntryHooks&) = delete;
    EntryHooks& operator=(const EntryHooks&) = delete;

    std::uint8_t* image() const noexcept { return image_; }

    template <class Function>
    bool install(const char* label, const build::EntryCode& code, Function* wrapper,
                 std::atomic<Function*>& original) {
        auto* memory = make_original(code);
        original.store(reinterpret_cast<Function*>(memory), std::memory_order_release);
        if (redirect(label, code, reinterpret_cast<void*>(wrapper), memory))
            return true;
        original.store(nullptr, std::memory_order_release);
        free_original(memory);
        return false;
    }

private:
    struct Failure {
        const char* stage{};
        unsigned long error{}, thread{};
    };
    struct Thread {
        void* handle{};
        unsigned long id{};
        bool stopped{};
    };
    class Stopped;

    void* make_original(const build::EntryCode& code) const noexcept;
    static void free_original(void*) noexcept;
    bool redirect(const char* label, const build::EntryCode& code, void* wrapper, void* original);

    std::uint8_t* image_;
    std::vector<Thread> threads_;
    Failure unlisted_;
};

}
