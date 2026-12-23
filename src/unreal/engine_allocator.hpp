#pragma once
#include <cstddef>
#include <cstdint>

namespace infinifusion::unreal {

struct AllocatorIdentity {
    void* allocator{};
    void* vtable{};
    void* function{};
    void* malloc_function{};
    void* free_function{};
    void* underlying{};
    void* underlying_vtable{};
    void* underlying_function{};
    void* underlying_malloc{};
    void* underlying_free{};
    friend bool operator==(const AllocatorIdentity&, const AllocatorIdentity&) = default;
};

class EngineAllocator {
public:
    using Certificate = AllocatorIdentity;
    virtual ~EngineAllocator() = default;
    virtual bool certify(Certificate&) noexcept = 0;
    virtual bool unchanged(const Certificate&) noexcept = 0;

    virtual bool resize(const Certificate&, void* owned, std::size_t bytes, void** result,
                        std::uint32_t alignment = 0) noexcept = 0;
};
}
