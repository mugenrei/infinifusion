# unreal.object

`unreal.object` changes properties of an Unreal object: an object the game has
loaded, a class's default object, or a component template in a Blueprint class.
A definition waits for its object to exist (it is applied on the frame after the
object loads, and before a component is made from a template), keeps the first value it replaced,
writes the new one through the ordinary ownership rules, and puts the old value
back when it is withdrawn. The same service runs on Windows and Switch. Its
fields are listed in the [reference](REFERENCE.md#unrealobject).

## The example in each form

The model scale of one demon's Blueprint component template:

```json
{ "unreal.object": [
    { "object": "/Game/Blueprints/Character/Devil/Dev225/Dev225.Dev225_C.CharaParam_GEN_VARIABLE",
      "class": "/Script/Project.CharaParamComponent",
      "persistent": true, "restore": false,
      "set": { "m_NkmScale": 0.2 } } ] }
```

```lua
unreal.object { object = "/Game/Blueprints/Character/Devil/Dev225/Dev225.Dev225_C.CharaParam_GEN_VARIABLE",
                class = "/Script/Project.CharaParamComponent",
                persistent = true, restore = false,
                set = { m_NkmScale = 0.2 } }
```

```cpp
mod.define("unreal.object",
    sdk::object({{"object", "/Game/Blueprints/Character/Devil/Dev225/Dev225.Dev225_C.CharaParam_GEN_VARIABLE"},
                 {"class", "/Script/Project.CharaParamComponent"},
                 {"persistent", true}, {"restore", false},
                 {"set", sdk::object({{"m_NkmScale", 0.2}})}}));
```

## Selecting the object

| Description | Selects |
| --- | --- |
| `object` only | The object at that exact path |
| `object` and `defaults: true` | The default object of the class at `object` |
| `object` and `component: "<name>"` | The effective template of component `<name>` in the Blueprint class at `object`, inherited overrides included |

`class` is the class of the selected object (for a component, the component's
class), not the class named in the path; if it differs, nothing is changed. A
selection never creates an object: the class must already be loaded by the
game. The path is the exact object path, never expanded from a package path.

## Property paths and values

`set` maps property paths to values. A path names a property by its own or its
authored name ([Names](REFERENCE.md#names)); `.` goes into a struct and `[n]`
picks an existing array element: `m_NkmScale`, `Position.X`, `Slots[2]`.

- Bools, integers, floats and enums are written by the framework: the number's
  size is checked against the property, NaN and infinity are refused. An enum
  takes its value name with or without the enum prefix, or its number. A
  Blueprint enum's display name is not taken yet; write the enumerator name
  (`NewEnumerator3`).
- Everything else (strings, names, text, object references, structs, arrays,
  sets, maps, fixed-size arrays) is a [value](REFERENCE.md#values) that Unreal
  imports and checks with its own reflection.
- Text that differs by language is not available here; it is for data tables
  and messages.
- A change owns the property its path names. `BodyInstance.MassScale` and
  `BodyInstance.LinearDamping` stand together, in one mod or in two; undoing one
  puts back that member only. `BodyInstance` contains both, so it conflicts with
  either, and priority decides.
- Unreal writes a decimal inside a struct, list or map to six places, so
  `0.0000001` there arrives as `0`. Top-level numbers are exact, and members you
  do not change keep their exact value.

## persistent and restore

- By default a definition writes its value once. If the game changes the value
  afterwards, the definition reports `Drifted` and leaves the game's value; it
  checks again when it is touched (a new version, a withdrawal, the object
  loading again). `persistent: true` keeps writing the mod's value back.
- By default a withdrawn definition puts back the value it replaced.
  `restore: false` leaves the current value.
- When the object's lifetime cannot be tracked (some indexed paths, objects
  without a serial number), a definition must be `persistent` with
  `restore: false`, or it is refused with `LifetimeUnverifiable`.

## Limits

- Changing a class default or component template changes what objects created
  afterwards start with. Objects that already exist are not rewritten.
- Restoring puts back the value the definition replaced; it is not an undo of
  everything that happened since.
