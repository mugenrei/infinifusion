# unreal.object

`unreal.object` changes properties of an Unreal object: an object the game has
loaded, a class's default object, or a component template in a Blueprint class.
A definition waits for its object to exist. An object that loads has the change
before the game uses it, or one frame later if a value names an asset that is not
loaded. An object the game makes while it runs has it a few frames later; its
components have what their templates say from the start. The definition keeps the first value it replaced,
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
authored name ([Names](REFERENCE.md#names)); `.` goes into a struct, `[n]`
picks an existing array element and `[key]` an entry of a map: `m_NkmScale`,
`Position.X`, `Slots[2]`, `VoiceMap[Attack]`.

- Bools, integers, floats and enums are written by the framework: the number's
  size is checked against the property, NaN and infinity are refused. An enum
  takes its value name with or without the enum prefix, the name its author
  typed in Unreal's editor, or its number ([Names](REFERENCE.md#names)).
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

## One entry of a map

A map is changed entry by entry: what you do not name stays, and two mods that
each add one both keep it. A demon that speaks with Jack Frost's voice (58), but
attacks with another sound:

```json
{ "unreal.object": [
    { "object": "/Game/Sound/DevilVoice/BP_DevilVoiceAssetMap.BP_DevilVoiceAssetMap_C", "defaults": true,
      "map": "DevilMap", "entry": 1004, "from": 58,
      "set": { "VoiceMap[Attack]": "/Game/Sound/CueSheet/Devil/Devil_vo/dev060_vo_nahobiho/dev060_vo_05" } } ] }
```

```lua
unreal.object { object = "/Game/Sound/DevilVoice/BP_DevilVoiceAssetMap.BP_DevilVoiceAssetMap_C", defaults = true,
                map = "DevilMap", entry = 1004, from = 58,
                set = { ["VoiceMap[Attack]"] = "/Game/Sound/CueSheet/Devil/Devil_vo/dev060_vo_nahobiho/dev060_vo_05" } }
```

```cpp
mod.define("unreal.object",
    sdk::object({{"object", "/Game/Sound/DevilVoice/BP_DevilVoiceAssetMap.BP_DevilVoiceAssetMap_C"},
                 {"defaults", true}, {"map", "DevilMap"}, {"entry", 1004}, {"from", 58},
                 {"set", sdk::object({{"VoiceMap[Attack]",
                                       "/Game/Sound/CueSheet/Devil/Devil_vo/dev060_vo_nahobiho/dev060_vo_05"}})}}));
```

| Description | Does |
| --- | --- |
| `entry` and `set` | Changes those parts of an entry that is there. Each is a change of its own. |
| `entry` and `from` | Adds the entry, or replaces it: a copy of `from` as the game has it, whatever mods changed there; then `set`. |
| `entry` and `remove: true` | Takes the entry out. |
| `set` with `"DevilMap[1004]": {...}` | Adds or replaces the entry with this value. What a struct leaves out starts empty. For a map of plain values this is the way: `"Prices[Potion]": 40`. |

- **The key** is what the map's key type takes: a number, a name, an enum value by its short name, a path.
  A key with `]`, or one that begins with `"`, is written in quotes inside the brackets: `Map["a]b"]`.
- **`set` on an entry that is not there is refused**, because most of it would be empty: give `from`, or the whole value.
- **When the definition goes, its entry goes back alone**: an added one is taken out, a changed or removed one is as the game had it.
- **The whole map contains its entries.** A definition that sets `DevilMap` itself conflicts with one that names an entry, and priority decides.
  Name entries whenever you can: a large map as one value also costs the Switch seconds, one entry of it milliseconds.
- A set (`TSet`) is still one value.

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

- A changed class default counts as if the class's file said so: child classes,
  component templates and objects placed in a map that do not set the value
  themselves have it too, and so has every object created afterwards. Objects
  that are already in the game when a definition comes or goes keep their values.
- Restoring puts back the value the definition replaced; it is not an undo of
  everything that happened since.
