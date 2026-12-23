#pragma once

#include "unreal/function_dispatch.hpp"
#include "unreal/managed_value_bridge.hpp"
#include "unreal/object_reflection.hpp"
#include <functional>
#include <string>
#include <string_view>
#include <unordered_map>

namespace infinifusion::unreal {

class EngineLibraries final : private ObjectReflection {
public:
    EngineLibraries(ReflectionBindings&, ObjectDiscovery&, ValueOperations&, EngineAllocator&,
                    FunctionDispatcher&, ManagedValueBridge::Log log);

    core::Result<void*> find(const std::string& path);

    core::Result<void*> world();

    core::Result<double> console_variable(const std::string& name, bool whole);

    std::string shown_text(const void* text);

    static bool asking() noexcept;

    class Asking {
    public:
        Asking() noexcept;
        ~Asking();
        Asking(const Asking&) = delete;
        Asking& operator=(const Asking&) = delete;

    private:
        bool before_;
    };

private:

    void* still_there(const ObjectDiscovery::Resolved& found, std::string_view path);

    struct Function {
        std::string_view library, name, input_type, output_type;
        void* object{};
        void* function{};
        DispatchEntry entry{};
        std::size_t parameter_bytes{};
        void* input{};
        void* output{};
        std::ptrdiff_t input_offset{}, output_offset{};
    };
    void prepare(Function&);
    void call(Function&, const std::function<void(void* input)>& fill,
              const std::function<void(const void* output)>& take);

    FunctionDispatcher& dispatcher_;
    ManagedValueBridge bridge_;
    std::unordered_map<std::string, ObjectDiscovery::Resolved, PathHash, PathEqual> found_;
    std::size_t sweep_at_{256};
    Function find_{"/Script/Engine.KismetSystemLibrary", "Conv_SoftObjectReferenceToObject",
                   "SoftObjectProperty", "ObjectProperty"};

    Function subsystem_{"/Script/Engine.SubsystemBlueprintLibrary", "GetEngineSubsystem", "ClassProperty",
                        "ObjectProperty"};
    void* engine_{};
    Function real_variable_{"/Script/Engine.KismetSystemLibrary", "GetConsoleVariableFloatValue",
                            "StrProperty", "FloatProperty"};
    Function whole_variable_{"/Script/Engine.KismetSystemLibrary", "GetConsoleVariableIntValue",
                             "StrProperty", "IntProperty"};
    Function text_{"/Script/Engine.KismetTextLibrary", "Conv_TextToString", "TextProperty", "StrProperty"};
};

}
