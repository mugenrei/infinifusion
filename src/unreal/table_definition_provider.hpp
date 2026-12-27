#pragma once

#include <memory>

namespace infinifusion::unreal {

class EngineAllocator;
class PublicationContext;
class ReflectionBindings;
class ValueOperations;

class TableDefinitions {
    struct Impl;

public:
    TableDefinitions(ReflectionBindings&, ValueOperations&, EngineAllocator&, PublicationContext&);
    ~TableDefinitions();
    TableDefinitions(const TableDefinitions&) = delete;
    TableDefinitions& operator=(const TableDefinitions&) = delete;

    void observe(void* object) noexcept;

    void observe_waiting() noexcept;

private:
    std::unique_ptr<Impl> impl_;
};

}
