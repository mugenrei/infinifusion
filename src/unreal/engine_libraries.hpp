#pragma once

#include "unreal/function_dispatch.hpp"
#include "unreal/managed_value_bridge.hpp"
#include "unreal/object_reflection.hpp"
#include <cstdint>
#include <functional>
#include <map>
#include <span>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>
#include <vector>

namespace infinifusion::unreal {

class EngineLibraries final : private ObjectReflection {
public:
    EngineLibraries(ReflectionBindings&, ObjectDiscovery&, ValueOperations&, EngineAllocator&,
                    FunctionDispatcher&, ManagedValueBridge::Log log);

    core::Result<void*> find(const std::string& path);

    core::Result<void*> load(const std::string& path);

    std::string no_function(void* klass, std::string_view library, std::string_view name);

    core::Result<void*> world();

    core::Result<double> console_variable(const std::string& name, bool whole);

    core::Result<std::vector<std::int64_t>> ask(void* object, std::string_view function,
                                                std::span<const std::int64_t> inputs,
                                                std::span<const std::string_view> fields = {});

    core::Result<std::string> ask_text(void* object, std::string_view function,
                                       std::span<const std::int64_t> inputs, std::string_view field = {});

    core::Result<std::vector<std::int64_t>> look(void* object, std::span<const std::string_view> paths,
                                                 std::span<const std::int32_t> at = {});
    core::Result<std::string> look_text(void* object, std::string_view path,
                                        std::span<const std::int32_t> at = {});

    core::Result<std::vector<core::EnumEntry>> enumeration(const std::string& path);

    core::Error put(void* object, std::string_view path, std::span<const std::int32_t> at,
                    std::span<const std::int64_t> values);

    core::Error set(void* object, std::string_view path, std::string_view text);

    core::Error set_shown(void* object, std::string_view path, std::string_view text);

    core::Result<std::int64_t> name(const std::string& text);
    std::string name(std::int64_t bits);

    core::Result<std::vector<std::int64_t>> names(void* object, std::string_view list,
                                                  std::string_view field);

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
    void* object_at(Function&, const std::string& path);
    void call(Function&, const std::function<void(void* input)>& fill,
              const std::function<void(const void* output)>& take);

    struct Way {
        struct List {
            std::ptrdiff_t offset{};
            std::int32_t stride{};
        };
        std::vector<List> lists;
        std::ptrdiff_t leaf{};
        std::int32_t size{};
        std::string_view text;
    };
    Way way(Observation&, void* structure, std::string_view path);

    std::vector<std::uint8_t*> follow(const Way&, void* base, std::span<const std::int32_t> at,
                                      bool& counted);
    void gather(const Way&, void* base, std::span<const std::int32_t> at, std::vector<std::int64_t>& out);
    std::string text_at(std::string_view type, const void* address);
    const Way& way_in(void* object, std::string_view path);
    void import_at(void* structure, void* data, std::string_view path, std::string_view text);

    struct Question {
        struct Slot {
            std::ptrdiff_t offset{};
            std::int32_t size{};
            std::int32_t entry{};
            std::string_view text;
        };
        ObjectDiscovery::Resolved klass, function;
        bool actor{};
        bool managed{};
        std::size_t parameter_bytes{};
        std::vector<void*> parameters;
        std::vector<Slot> inputs, outputs;
        void* structure{};
        std::ptrdiff_t returned{};
        std::map<std::string, Way, std::less<>> fields;
    };

    struct Known {
        ObjectDiscovery::Resolved klass;
        std::map<std::string, Way, std::less<>> ways;
    };
    Question& question(void* object, std::string_view function);

    void answer(void* object, std::string_view function, std::span<const std::int64_t> inputs, bool structure,
                const std::function<void(Question&, std::uint8_t* data)>& take);
    bool same(const ObjectDiscovery::Resolved& kept, const ObjectRegistryView& registry);
    static Question::Slot plain(const PropertyMetadata&, std::string_view function);
    std::vector<Question::Slot> slots(Observation&, void* field, const PropertyMetadata&,
                                      std::string_view function);
    void dispatch(const DispatchEntry&, void* object, void* function, std::string_view name, void* data,
                  const std::function<void()>& abandon);

    FunctionDispatcher& dispatcher_;
    ManagedValueBridge bridge_;
    std::map<std::pair<void*, std::string>, Question> questions_;
    std::unordered_map<void*, Known> known_ways_;
    std::unordered_map<std::string, ObjectDiscovery::Resolved, PathHash, PathEqual> found_;
    std::size_t sweep_at_{256};
    Function find_{"/Script/Engine.KismetSystemLibrary", "Conv_SoftObjectReferenceToObject",
                   "SoftObjectProperty", "ObjectProperty"};
    Function load_{"/Script/Engine.KismetSystemLibrary", "LoadAsset_Blocking", "SoftObjectProperty",
                   "ObjectProperty"};

    Function subsystem_{"/Script/Engine.SubsystemBlueprintLibrary", "GetEngineSubsystem", "ClassProperty",
                        "ObjectProperty"};
    void* engine_{};

    struct Kept {
        std::string_view name;
        void* klass{};
        std::int32_t offset{};
    } viewport_{"GameViewport"}, world_{"World"};
    void* kept(Observation&, void* object, Kept&);
    Function real_variable_{"/Script/Engine.KismetSystemLibrary", "GetConsoleVariableFloatValue",
                            "StrProperty", "FloatProperty"};
    Function whole_variable_{"/Script/Engine.KismetSystemLibrary", "GetConsoleVariableIntValue",
                             "StrProperty", "IntProperty"};
    Function text_{"/Script/Engine.KismetTextLibrary", "Conv_TextToString", "TextProperty", "StrProperty"};
};

}
