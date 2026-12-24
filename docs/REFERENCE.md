# Mod reference

Infinifusion is one API with three forms: JSON files, Lua scripts and native
plugins. They name the same services, take the same descriptions and use the
same values; whoever has read one form can read the other two. This page is the
reference for all three. Each service has its own page for how the game applies
it: [unreal.object](OBJECT-SERVICES.md), [unreal.data_table](DATATABLE-SERVICES.md),
[smtvv.script_message](TEXT-SERVICES.md), [smtvv.tbcr](TBCR-SERVICES.md),
[smtvv.unit_cap](UNIT-CAP-SERVICES.md).

All three load in every build, Release included.

- [A mod](#a-mod)
- [One description, three forms](#one-description-three-forms)
- [Definition services](#definition-services)
- [Names](#names)
- [Values](#values)
- [New entries: `$id`](#new-entries-id)
- [Ownership and conflicts](#ownership-and-conflicts)
- [When a change reaches the game](#when-a-change-reaches-the-game)
- [Settings](#settings)
- [The log](#the-log)
- [Lua](#lua)
- [Native plugins](#native-plugins)
- [States and errors](#states-and-errors)

## A mod

A mod is one folder in the mods folder:

```text
Project/Content/Paks/~mods/Infinifusion/      (Switch: sd:/infinifusion/mods)
  camera-fov/
    mod.json        names the mod
    fov.json        definitions
    main.lua        optional: the mod's code
```

`mod.json` names the mod; its JSON files and its `main.lua` are parts of the
same mod, owned, ordered and disabled together:

```json
{ "id": "mugenrei.camera-fov", "name": "Table camera FOV example", "priority": 100 }
```

| Field | Required | Meaning |
| --- | --- | --- |
| `id` | yes | The mod's unique name, such as `author.mod`. Case does not matter. |
| `name` | no | Display name for the log. Default: the id. |
| `version` | no | Text, such as `"1.2.0"`, shown in the log. |
| `priority` | no | Whole number. When two mods change the same thing, the higher priority wins. Default `0`. |
| `enabled` | no | `false` keeps the mod out. Default `true`. |

Any other field is refused. Every other `.json` file at the top of the folder is
a definitions file, read in name order: an object keyed by service, each holding a
list of descriptions.

```json
{ "unreal.data_table": [ { ... }, { ... } ],
  "smtvv.script_message": [ { ... } ] }
```

A mod is used whole or not at all. A file that cannot be read, a description a
service refuses, or a Lua error leaves the whole mod out, and the log names the
file and the reason. The other mods load.

What only the game's own data can show is checked when the game loads the asset:
that a field exists, that a `from` row is there, that `expect` holds. A mistake
there leaves out that one row, label or record, of that mod only; everything else
in the asset is published, and the mod's log says what was left out and why.

A native plugin is a DLL (Windows; [not yet on the Switch](#build-and-install)) in the plugins folder, with
its own id; see [Native plugins](#native-plugins).

## One description, three forms

A definition is a service name and a description, a table of fields. The same
table is a JSON object in a mod file, a Lua table passed to the service, and JSON
text in the C API that the native SDK builds from C++ values. One parser checks
it for all three. This sets the camera's field of view, only while the row holds
the game's 65:

```json
{ "unreal.data_table": [
    { "asset": "/Game/Blueprints/Character/Base/PlayerCameraInitParamTbl",
      "row": "NewRow_", "expect": { "Camera_FOV": 65 }, "set": { "Camera_FOV": 95 } } ] }
```

```lua
unreal.data_table { asset = "/Game/Blueprints/Character/Base/PlayerCameraInitParamTbl",
                    row = "NewRow_", expect = { Camera_FOV = 65 }, set = { Camera_FOV = 95 } }
```

```cpp
mod.define("unreal.data_table",
    sdk::object({{"asset", "/Game/Blueprints/Character/Base/PlayerCameraInitParamTbl"},
                 {"row", "NewRow_"},
                 {"expect", sdk::object({{"Camera_FOV", 65}})},
                 {"set", sdk::object({{"Camera_FOV", 95}})}}));
```

Whole mods, step by step, are in the [guides](cases/README.md).

## Definition services

A definition is owned: it stays while its mod runs and is undone when the mod is
disabled or removed, or when a new version no longer defines it.

| Service | Changes |
| --- | --- |
| [`unreal.object`](#unrealobject) | Properties of an object, a class's defaults or a Blueprint component template |
| [`unreal.data_table`](#unrealdata_table) | Rows of a `DataTable` |
| [`unreal.console_variable`](#unrealconsole_variable) | The engine's and the game's console variables, such as `r.BloomQuality` |
| [`unreal.material`](#unrealmaterial) | Parameters of the materials a character or another actor shows |
| [`smtvv.script_message`](#smtvvscript_message) | Entries of a script message asset (game text) |
| [`smtvv.tbcr`](#smtvvtbcr) | Records of the game's TBCR binary tables |
| [`smtvv.unit_cap`](#smtvvunit_cap) | The HP and MP cap of party units |
| [`smtvv.event_script`](#smtvvevent_script) | What NPCs and scenes say and do |
| [`smtvv.mission_data`](#smtvvmission_data) | A quest of your own, in the log like the game's |
| [`smtvv.event_flag`](#smtvvevent_flag) | A flag of your own, which the save keeps |

### unreal.object

```json
{ "unreal.object": [
    { "object": "/Game/Blueprints/Character/Devil/Dev225/Dev225.Dev225_C.CharaParam_GEN_VARIABLE",
      "class": "/Script/Project.CharaParamComponent",
      "persistent": true, "restore": false,
      "set": { "m_NkmScale": 0.2 } } ] }
```

| Field | Required | Meaning |
| --- | --- | --- |
| `object` | yes | The exact object path. With `defaults` or `component`, the path of a class. |
| `defaults` | no | `true`: change the class's default object. |
| `component` | no | A component name: change that component's template in the Blueprint class, inherited overrides included. |
| `class` | no | The class the selected object must have, or nothing is changed. Recommended. |
| `set` | yes | Property paths and their values. `.` goes into a struct, `[n]` picks an existing array element: `Position.X`, `Slots[2]`. |
| `persistent` | no | `true`: if the game changes the value, write it back. Default `false`: a change by the game is reported as drift and left alone. |
| `restore` | no | Default `true`: when the definition is withdrawn, put the old value back. `false` leaves the value in place. |

Details: [OBJECT-SERVICES.md](OBJECT-SERVICES.md).

### unreal.data_table

```json
{ "unreal.data_table": [
    { "asset": "/Game/Blueprints/Character/Base/PlayerCameraInitParamTbl",
      "row": "NewRow_", "set": { "Camera_FOV": 95 } } ] }
```

| Field | Required | Meaning |
| --- | --- | --- |
| `asset` | yes | The data table. |
| `row` | yes | The row name, or `{"$id": "<label>"}` for a new numbered row ([`$id`](#new-entries-id)). |
| `row_struct` | no | The row struct the table must have, or nothing is changed. |
| `set` | no | Top-level fields of the row and their new values. |
| `expect` | no | Values the row must hold as the game loads it. If the row is missing or holds something else, the row is left as the game has it. |
| `from` | no | Another row, copied as loaded; then `set` applies. |
| `remove` | no | `true` removes the row. Takes no `from` or `set`. |
| `before` or `after` | no | The row this one goes beside, for tables whose order counts. Works for a new row and moves one that is there. |

Without `remove` or `from`, the row is changed if it exists and added, from the
struct's default values, if it does not. Use `expect` to change only a row that
exists. Details: [DATATABLE-SERVICES.md](DATATABLE-SERVICES.md).

### unreal.console_variable

```json
{ "unreal.console_variable": [
    { "name": "r.DefaultFeature.AntiAliasing", "value": 2, "persistent": true },
    { "name": "r.BloomQuality", "value": 0 } ] }
```

| Field | Required | Meaning |
| --- | --- | --- |
| `name` | yes | The variable's name, in any case. |
| `value` | yes | A number, or `true` or `false` for a variable that is on or off. |
| `persistent` | no | `true`: if the game changes the variable, set it again. Default `false`: a change by the game is reported as `Drifted` and left alone. |

- **The game sets some of them itself**, from its options and shortly after it starts
  (anti-aliasing and motion blur among them). Those need `persistent`, and the option in the
  game's menu then has no effect. The log and the definition's state say when it happens.
- **What cannot be set is refused**, and the message says what the variable reads: the game has
  no variable of that name, does not let it be changed (many engine variables are fixed at
  start-up, and cheat variables do not exist in this game's build), or holds whole numbers only.
- Give a variable, not a command: the game's console runs what it is given, so a command's name
  with a number would run that command.
- A variable that holds text cannot be set here: the engine gives no way to read it back.
- When the definition goes, the number the variable had before goes back. The engine then still
  ranks it as set by hand, so a weaker setting of the game may not change it until a restart.
- Each variable is checked ten times a second: under 0.1 ms each time on a PC, about 0.3 ms on the Switch.

```lua
unreal.console_variable { name = "r.BloomQuality", value = 0 }
```

```cpp
mod.define("unreal.console_variable", sdk::object({{"name", "r.BloomQuality"}, {"value", 0}}));
```

`unreal.console_variable.get("r.BloomQuality")` reads one in a Lua callback, and
`call.console_variable_get("r.BloomQuality")` in a native one; a name that does not exist reads 0.

### unreal.material

```lua
local glow, time = nil, 0
infinifusion.tick.on(function(frame) -- A red shine at his edges that swells and fades.
    local hero = smtvv.unit.get("E_PLAYER_NAHOBINO")
    if not hero.actor then return end
    time = time + frame.seconds
    local look = { object = hero.actor, persistent = true,
                   set = { LightFresnel_Effect = 2 + 2 * math.sin(time), LightFresnel_Color = { R = 1, G = 0, B = 0 } } }
    if glow then glow:replace(look) else glow = unreal.material(look) end
end)
```

| Field | Required | Meaning |
| --- | --- | --- |
| `object` | yes | The path of an actor in the world, such as a unit's `actor`. |
| `set` | yes | Parameter names, in any case, each with a number or a colour `{R, G, B, A}`. Of a colour, what you leave out stays as the material has it. |
| `persistent` | no | `true`: if the game changes the parameter, or gives the actor other materials, set it again. Default `false`: a change by the game is reported as `Drifted` and left alone. |
| `restore` | no | Default `true`: when the definition goes, each material gets back what the game gave it last. `false` leaves the value in place. |

- **Every material that has the parameter gets it**, in all the actor's meshes. The game's own effects
  go on, because the values go to the dynamic materials the actor already uses; a slot without one
  gets one of its own, so other actors with the same material do not change.
- **A name no material has is refused**, and the message lists the ones they have.
- **To animate**, `replace` the description each frame, as above. The log tells an outcome once, not each frame.
- **An actor lives as long as its map.** Ask for its path each time, as above. While there is no such actor the
  definition waits.
- What the actor shows is looked at ten times a second.
- Not there yet: one mesh or one slot of an actor, textures, another material in a slot, and a material's asset for everyone who uses it.

```cpp
mod.define("unreal.material", sdk::object({{"object", actor}, {"persistent", true},
                                           {"set", sdk::object({{"LightFresnel_Effect", 3}})}}));
```

A JSON file takes the same description, for an actor that has the same path every time its map loads.

`unreal.material.get(object)` answers in a callback with what the actor's materials hold now, whoever set it, and
`unreal.material.get(object, name)` with one parameter:

```lua
local seen
infinifusion.tick.on(function()
    local hero = smtvv.unit.get("E_PLAYER_NAHOBINO")
    if seen or not hero.actor then return end
    seen = true
    infinifusion.log("glow", unreal.material.get(hero.actor, "LightFresnel_Effect"))
    for _, each in ipairs(unreal.material.get(hero.actor)) do
        infinifusion.log(each.mesh, each.slot, each.material, each.set)
    end
end)
```

- Each material of the list has `mesh`, the path of the mesh, `slot`, its place in it from 0, `material`, its own path, and
  `set`, all its parameters with their values as a description takes them. This is the way to see what a character's
  materials can do.
- Asked for one name, the answer is what the first material in that list that has it holds, a number or a colour
  `{R, G, B, A}`. A name no material has, or an actor that is not there, is an error.
- Reading changes nothing the actor shows. One name takes 0.02 ms on a PC, so a script can ask each frame; the whole
  list takes 4.5 ms for the Nahobino, whose eleven materials have 2,075 values.
- In native code: `call.material_get(actor, "LightFresnel_Effect")` and `call.material_get(actor)`.

### smtvv.script_message

```json
{ "smtvv.script_message": [
    { "asset": "/Game/Blueprints/Gamedata/BinTable/Common/CharacterName",
      "label": "CHR_NAME_225_NEKOSHOGUN",
      "set": { "MessageTextPages": [ "Mugen" ] } } ] }
```

The fields are those of `unreal.data_table`, with `label` (the entry's
`MessageLabel`) in place of `row`, and no `row_struct`, `before` or `after`. Details:
[TEXT-SERVICES.md](TEXT-SERVICES.md).

### smtvv.tbcr

```json
{ "smtvv.tbcr": [
    { "asset": "nkm_base", "table": "base", "entry": 10, "set": { "level": 20 } },
    { "asset": "unite", "table": "special_fusion", "id": "my-recipe",
      "set": { "sort_id": { "$id": "recipe" }, "ingredients": [59, 45], "result_id": 1003 } } ] }
```

| Field | Required | Meaning |
| --- | --- | --- |
| `asset` | yes | The `MMIAsset`, or a table name: `nkm_base`, `skill_data`, `battle_calc`, `talk_base`, `devil_ui_graphics`, `unite`, `god_parameter_data`, `mission`, `event_flag`. |
| `table` | yes | The table's name (`base`, `special_fusion`, ...) or its position in the asset. |
| `entry` | one of the two | An existing record, by position, or `{"$id": "<label>"}`. |
| `id` | one of the two | A new record appended to the table: your name for it, unique in the mod. |
| `set` | `set` or `raw` | Named fields and their values. |
| `raw` | `set` or `raw` | A list of `{"offset": n, "type": "u16", "value": ...}` writes, for bytes without a name. |
| `record_size` | for `raw` | The record size in bytes. Given with a named table, it must match. |
| `expect` | no | Named fields an existing record must hold as the game loads it, or the record is left as the game has it. |

Named tables and fields, raw types and the rules for appending:
[TBCR-SERVICES.md](TBCR-SERVICES.md).

### smtvv.unit_cap

```json
{ "smtvv.unit_cap": [ { "stat": "hp", "name": "limit-break", "amount": 9000 } ] }
```

| Field | Required | Meaning |
| --- | --- | --- |
| `stat` | yes | `hp` or `mp`. |
| `name` | no | Your name for the contribution. The same stat and name from two mods are one contribution, decided by priority; different names add up. Default: the stat. |
| `amount` | one of the two | Whole number added to the cap of 999. Negative lowers it. |
| `percent` | one of the two | Whole percent the cap grows by, after the amounts. |

A cap that depends on the game (a learned Miracle, a skill) is logic: a
`smtvv.unit_cap` callback in Lua or native code. Details:
[UNIT-CAP-SERVICES.md](UNIT-CAP-SERVICES.md).

### smtvv.event_script

```lua
smtvv.event_script {
    asset = "/Game/Blueprints/Event/Script/esNPC_m061/esNPC_m061_07a",
    messages = "/Game/Blueprints/Gamedata/BinTable/Event/EventMessage/npc_m061",
    before = "NewRow_0",
    commands = {
        { command = "MESSAGE", speaker = 45, text = "Do you like flowers?" },
        { command = "SELECT", choices = { { text = "Yes" }, { text = "No", to = "NewRow_0" } } },
        { command = "ITEM_ADD2", item = 1 },
    },
}
```

| Field | Required | Meaning |
| --- | --- | --- |
| `asset` | yes | The script table. |
| `messages` | for `text` | The script message asset its lines come from. |
| `before` or `after` | no | The row of the table the commands go beside. Default: the end. |
| `commands` | yes | The commands in order, each with its name in `command`, its own fields and, if a `to` leads there, a `label`. |

The commands and their fields: [EVENT-SERVICES.md](EVENT-SERVICES.md).

### smtvv.mission_data

```json
{ "smtvv.mission_data": [ { "name": "my_mod_flowers", "title": "Flowers for Pixie", "client": 59,
                            "items": [ { "item": 4, "count": 2 } ], "macca": 300 } ] }
```

| Field | Required | Meaning |
| --- | --- | --- |
| `name` | yes | Your name for the quest. Scripts use it, and its flags begin with it. |
| `title` | yes | The quest's name in the log. |
| `client`, `description`, `help` | no | Its other texts. `client` may be a demon's number. |
| `items` | no | What it asks for: one to four, each with `item` and `count`. |
| `rewards`, `macca`, `exp` | no | What it pays: one to four items, Macca, experience. |
| `level`, `map` | no | The recommended level; the map where it is reported. |

The commands `MISSION_ENTRY` and `MISSION_REPORT` of an event script start and complete it. Details:
[EVENT-SERVICES.md](EVENT-SERVICES.md#smtvvmission_data).

### smtvv.event_flag

```json
{ "smtvv.event_flag": [ { "name": "my_mod_greeted" } ] }
```

| Field | Required | Meaning |
| --- | --- | --- |
| `name` | yes | The flag's name, up to 31 plain characters, new to the game and to other mods. |

The game's scripts and `smtvv.event_flag.CheckEventFlag(name)` then know it. Details:
[EVENT-SERVICES.md](EVENT-SERVICES.md#smtvvevent_flag).

## Names

Field names inside `set` and `expect` are the engine's and the game's own:
`m_NkmScale`, `Camera_FOV_12_706467AF40ACBCF117A47CBACC9E162F`. The framework also
takes the forms a person writes:

- **A Blueprint struct field by its authored name.** The editor stores a field
  added to a Blueprint struct as `<name>_<number>_<32-digit GUID>`; the name the
  author typed is the part before it (`Camera_FOV`), as Unreal's own
  `GetAuthoredNameForField` gives it. Either works everywhere a field is named:
  data tables, messages, object paths, nested struct members, `expect`. The
  editor keeps authored names unique within a struct; if two fields still
  shared one, the definition is refused and names both.
- **Case.** Field and row names are Unreal names: `camera_fov` is `Camera_FOV`.
  Two spellings of one field are the same field for ownership and conflicts.
- **An enum value with or without its prefix**: `E_SKILL_HIT_STAMP_TYPE_SLASH` or
  `E_SKILL_HIT_STAMP_TYPE::E_SKILL_HIT_STAMP_TYPE_SLASH`, or its number. An enum
  made in Unreal's editor calls its values `NewEnumerator0`, `NewEnumerator1`,
  ... and keeps the names its author typed beside them: `E_NAHOBINO` is
  `NewEnumerator4` of `E_PLAYER_MANAGER_TYPE`. Either works everywhere, and
  what a mod reads has the author's name. If two values share one, both keep
  the name Unreal gave them.
- **An asset by its package path**: `/Game/X/Y` means `/Game/X/Y.Y` in `asset`
  and `row_struct`. `unreal.object` takes the exact object path, since an
  object inside a package (a class, a component template, a default object) has
  a name of its own.
- **The original asset, never a localized copy.** The game loads
  `/Game/L10N/<language>/...` in place of the original by itself; a path under
  `/Game/L10N/` is refused.
- **Capitals do not matter** in an asset's path, a class, a row, a label or a field, as
  everywhere in the engine: `/game/x/y` and `/Game/X/Y` are one asset, and two mods that
  write it differently still meet in the same row.

## Values

One value model for every service: plain JSON values. What the field is decides what a
value means, so a string is a name, a path, an enum value or text by itself. Text that
differs per language, and text the game already has, need a `$type`.

| JSON | Fills |
| --- | --- |
| `true`, `false` | A bool |
| A whole number: `20`, `-3` | An integer, a float, or an enum by number. The size is checked against the real field. |
| A number with `.` or `e`: `1.75` | A float |
| A string | A string, a name, an enum value ([Names](#names)), game text (without a translation key), or an object, class or asset by its path |
| An object: `{"X": 1, "Y": 2}` | A struct, by field names. What you leave out keeps its value; in a function's argument it is empty. |
| A list: `[1, 2, 3]` | An array, a set, or a fixed-size array (exactly its size) |
| A list of pairs: `[["key1", 10], ["key2", 20]]` | A map |
| `null` | No object, class or asset; no name; no key |

Some structs of the engine are written as text: a date `"2026.12.22-18.30.00"` (to the second:
the engine's text has no smaller part), a time span
`"+00000001.02:03:04.500000000"` (days, hours, minutes, seconds; always this many digits), a
GUID as 32 hexadecimal digits, a key `"Gamepad_DPad_Up"`, an asset's path. A sequence's frame
range (`MovieScene.PlaybackRange`) can be read but not written: the engine cannot say
whether it read the whole text.

| `$type` | Form |
| --- | --- |
| `text` | `{"$type": "text", "value": "Mugen"}`: game text with no translation key. The value can be a map of languages ([below](#text-and-languages)). |
| `localized_text` | `{"$type": "localized_text", "namespace": "...", "key": "...", "source": "..."}`: text the game already has, by its key |
| `object`, `class`, `soft_object`, `soft_class`, `name`, `string`, `enum`, `struct`, `array`, `set`, `map` | `{"$type": "object", "value": "/Game/Path/Asset.Asset"}`: the same as the plain value, for a reader who wants to see the kind |

Lua tables and the native builder mirror JSON exactly:

| JSON | Lua | C++ (`namespace sdk = infinifusion::sdk`) |
| --- | --- | --- |
| `{"X": 1, "Y": 2.5}` | `{ X = 1, Y = 2.5 }` | `sdk::object({{"X", 1}, {"Y", 2.5}})` |
| `[59, 45]` | `{ 59, 45 }` | `sdk::list({59, 45})` |
| `{"$type": "text", "value": "Mugen"}` | `{ ["$type"] = "text", value = "Mugen" }` | `sdk::object({{"$type", "text"}, {"value", "Mugen"}})` |
| `null` | `infinifusion.null` | `nullptr` |
| `{}` (no fields) | not available: an empty Lua table is an empty list `[]` | `sdk::object({})` |

A Lua float stays a float (`1.0`), an integer stays an integer; the same holds
for `double` and integer types in C++. NaN and infinity are refused.

### Text and languages

The game picks the language on its own. Text a mod writes can still differ by
language: a `text` value takes one string, or a map from the game's language code
to a string.

```json
{ "asset": "/Game/Blueprints/Gamedata/BinTable/Common/CharacterName",
  "label": "NotUsed_CHR_NAME_1042",
  "set": { "MessageTextPages": [
    { "$type": "text", "value": { "ja": "ミラ", "default": "Mira" } } ] } }
```

When the asset loads, Infinifusion asks the game for its current language (`en`,
`ja`, `ko`, `zh-Hans`, ...) and writes that language's string. A longer code
falls back to a shorter one: `zh-Hans-CN`, then `zh-Hans`, then `zh`. Without a
match it writes `default`; without `default` it leaves the game's text and logs
it once. Languages work in data tables and messages, not in `unreal.object`.

A mod that ships `.pak` files names the original asset and puts the original and
its localized copies in the pak (`Blueprints/.../DevilMsg_Mira` and
`L10N/en/Blueprints/.../DevilMsg_Mira`). At start-up Infinifusion makes the game
look in the `L10N/<language>` folders for every asset a JSON mod names; a package
the game had loaded before that keeps the copy it loaded.

## New entries: `$id`

Some game data is numbered: talk types, special-fusion order, demon IDs. Two mods
that each pick "the next free number" collide. Write `{"$id": "<label>"}` where
the number goes instead. The label is a name you choose, and it belongs to your
mod, so two mods may both use `"talk"`. Where the entry is created, the label
creates a new entry and the framework picks its number; everywhere else in the
same mod it stands for that number. Here a new demon, Mira, gets a conversation row
of her own and her demon record points at it:

```json
{ "unreal.data_table": [
    { "asset": "/Game/Blueprints/Event/Common/DevilMsgTable",
      "row": { "$id": "talk" },
      "set": { "MsgAsset": { "$type": "soft_object",
                             "value": "/Game/Blueprints/Gamedata/BinTable/Devil/DevilMsg_Mira.DevilMsg_Mira" } } } ],
  "smtvv.tbcr": [
    { "asset": "nkm_base", "table": "base", "entry": 1042,
      "set": { "talk_type": { "$id": "talk" }, "replacement_talk_type": 10 } } ] }
```

- A label must be used at least once where its entry is created, or the mod is
  left out ("is only referred to; nothing in this mod creates it"). In Lua the definition
  that creates it comes before the ones that refer to it; the order of JSON files does not matter.
- `{"$id": "demon", "prefer": 1003}` where the entry is created asks for that
  number if it is free; if not, another free one is used.
- The number is one the base game leaves free and no other mod holds, within the
  field's real range. For `talk_type` and `special_fusion_order` it is the lowest,
  and depends on which mods were there first.
- A save keeps demon IDs, quests and flags, so a `demon_id`, a `mission_id` or an `event_flag` is chosen from the mod's id and the
  label: another installation gives the same number, whatever was installed first.
  The exception is a number another mod already holds there; then the next free
  one is used, and a save moved between the two shows the wrong demon, quest or flag. Renaming
  the mod's id or the label also changes the number for new installations.
- The numbers are kept in `infinifusion-ids.json` beside `infinifusion.ini` (Switch:
  `sd:/infinifusion/infinifusion-ids.json`), for that mod and label, even after
  the mod is removed. Native plugins share it. Keep that file. If it cannot be read, it is moved aside as
  `infinifusion-ids.json.corrupt` and the log says so.
- `$id` works in data table `row` names and as the value of a row's field, in TBCR
  `entry` and as the value of a TBCR field; not in message labels or fields, nor inside a
  struct or list of a row.
- When the game loads the asset, a created entry is checked again: the row must
  still have no message asset, the demon record must still be the unused
  placeholder, a recipe's order and a flag's name and number must not be in the loaded table. If not, that
  entry alone is refused and the log says why.
- An explicit number still works. If two mods add the same entry by number, the
  log names both and suggests `$id`.

| Space | Created at | Referred to by | Free in the base game |
| --- | --- | --- | --- |
| `talk_type` | `DevilMsgTable` row name | NKM `talk_type`, `replacement_talk_type`; `GardenDevilSpeechTypeMsgTable` row | 4, 17, 18, 20, 21, 23-31, 96 |
| `special_fusion_order` | `unite` `special_fusion` `sort_id` of a new record | - | 62-65535 |
| `event_flag` | `smtvv.event_flag`, which needs no `$id`: the flag's name is the label | fields that take a flag's number, such as a Miracle's `premise_event_flag` | 1702-4095 |
| `mission_id` | `smtvv.mission_data`, which needs no `$id`: the quest's name is the label | the `mission` of an event script's `MISSION_ENTRY` and `MISSION_REPORT`; `required_missions` of a quest's record | 118, 149, 158, 168, 182, 195, 199, 207, 213, 215-217, 220, 223 |
| `demon_id` | `nkm_base` `base` `entry` | NKM `id`, `description_demon_id`, `enemy` entry; `devil_ui_graphics` entry; fusion `ingredients`, `result_id` | 265 unused placeholders, such as 1003-1100 |

A new talk type gives the demon its own fusion and level-up lines only. The Demon
Haunt has no lines for it and uses the demon's `replacement_talk_type`, as every
base demon with its own talk type does; set it to a shared tone (6, Ijin, or 10,
Lady) or the Demon Haunt shows "No message to display".

Miracles have no `$id` space: the game finds a Miracle by its record position, so
a new Miracle's `id` is its position ([New Miracles](assets/miracles/GodParameterDataTable.md#new-miracles)).

## Ownership and conflicts

Mods are ordered by `priority`, then by folder name, then by id. When two mods
change the same thing, one wins, even if both ask for the same value: the higher
priority, and on equal priority the folder name that sorts later. The other is
`Shadowed` in the log, `won by <mod id>`, with `(same value)` when the winner asks
for exactly what it asks for: then the game holds its value either way. If the
winner goes away, the next in line takes over.

"The same thing" is a row or entry itself (that it exists, is created from
another or is removed), one top-level field of one row or entry (tables, messages),
one property of an object by its path (`BodyInstance.MassScale` and
`BodyInstance.LinearDamping` are two things; `BodyInstance` contains both), the
bytes a TBCR write covers, one appended TBCR record, or one unit cap
contribution.

## When a change reaches the game

Four facts are separate, and the log reports each: the framework admitted the
definition; it was published to the loaded asset or object; it was read back;
and the game shows it.

- A data table, message or TBCR definition is written into the asset each time
  the game loads it, before the game reads it. An asset already loaded keeps its
  content until it loads again; some load only at start-up and need a restart. The
  log names the assets of a new definition that the game loaded before it.
  The language of text is chosen each time the asset loads.
- An `unreal.object` definition is written once the object exists. A class
  default or component template change affects objects created afterwards.
- An open menu or a spawned character keeps the values it already copied:
  reopen the menu or load another area.
- Withdrawing a definition removes it from later loads and restores object
  values (unless `restore` is false); it does not rebuild data the game already
  built.

With `HotReload`, saving any of a mod's files applies it while the game runs, once
two reads in a row see the same content. A new mod folder starts the same way.

- A changed JSON file is defined again. One that is refused changes nothing: the
  mod keeps its previous version.
- A changed `main.lua` runs again from the top, as a new start of the mod: its
  callbacks end, what it defined is withdrawn and restored, its variables are
  gone. One that is not Lua changes nothing; one that stops with an error leaves
  the mod out until the next save. What the old script *did* (a function of the
  game it called) stays done.
- A change of `id`, `name` or `priority` starts the mod again too.

## Settings

`infinifusion.ini` beside `winmm.dll` (Switch: `sd:/infinifusion/infinifusion.ini`):

```ini
[Mods]
Enabled=true
ModsDirectory=../../Content/Paks/~mods/Infinifusion
PollIntervalMs=1000
HotReload=true
ReloadKey=F6

[API]
Enabled=true
PluginsDirectory=infinifusion_plugins
NativePlugins=*

[Logging]
DebugMode=false
```

| Key | Meaning |
| --- | --- |
| `[Mods] Enabled` | Load JSON and Lua mods. |
| `ModsDirectory` | The folder with one subfolder per mod. A relative path starts at the INI's folder. Switch default: `sd:/infinifusion/mods`. |
| `PollIntervalMs` | How often mod files are checked for changes. |
| `HotReload` | Reload when a mod file changes. |
| `ReloadKey` | Windows: the key that forces a reload, while the game window is in front: `F1`-`F24`, `Insert`, `Home`, `End`, `PageUp`, `PageDown`, `Pause`, or a virtual-key code. On Switch, write any new text into `sd:/infinifusion/reload.request`. |
| `[API] Enabled` | Development and Debug builds: `false` turns the API off, mods and plugins included. Release ignores it. |
| `PluginsDirectory` | The plugins folder. Default `infinifusion_plugins` beside `winmm.dll`; Switch `sd:/infinifusion/plugins`. |
| `NativePlugins` | `*` (the default) loads every plugin in the folder. File names separated by `;` load only those; empty loads none. |
| `CallbackBudgetUs` | Microseconds the framework's queued work may take each frame; the rest waits for the next frame. Definitions go first, whole sets at a time, and what a mod asks after them waits for them; an asset that loads finds all of them, however long they take. Default 1500. |
| `[Logging] DebugMode` | More detail: publication details and timing. It turns on no research features. |

## The log

`infinifusion.log`, and `infinifusion.previous.log` for the run before: on Windows beside
`winmm.dll`, on the Switch in `sd:/infinifusion`. Each line starts with the
time (on the Switch the seconds since its first line) and a level. A line from a mod or a plugin has the level `API`, then the id
of whoever wrote it, and `error:` after it for an error (times left out here):

```text
[API] mugenrei.camera-fov: started (version 1.0.0): 1 JSON definitions
[API] mugenrei.camera-fov: JSON state=Applied error=None pending=0 rejected=0
[API] mugenrei.camera-fov: fov.json: unreal.data_table[0]: state=Applied error=None
[API] mugenrei.camera-fov: fov.json: unreal.data_table[0]: set.Camera_FOV: state=Applied error=None
[API] example.length: length.json: unreal.data_table[0]: state=Shadowed error=None won by mugenrei.camera-fov (same value)
[API] example.length: length.json: unreal.data_table[0]: set.Camera_Length: state=Applied error=None
[API] example.broken: error: left out: fov.json: unreal.data_table[0]: unknown field "rows"; unreal.data_table takes asset, row_struct, row, from, set, expect, remove
[API] example.newer: error: kept its previous version: fov.json: unreal.data_table[0]: row is required
```

The `JSON` line is the whole set: the first failure, else the first change still
waiting, else `Applied` when any change took effect (`AlreadyEffective` when all
of them already had their values), else `Shadowed`. Then one line for each change
whose state changed: the file, the service and the definition's position, the
part of the description (`set.<name>`, `expect.<name>`, `raw[<n>]`; none for the
row, entry or record itself), and its state. Above, both mods change the camera
row, so the row itself is won by the first; each one's field is its own. A line
comes again only when what it says changes: another mod takes the value, a
different mod wins it, or it is yours again.

`Applied` for a table, message or TBCR definition means it is registered; the
asset gets it on its next load. If the asset cannot take a row, entry or record
then (an `expect` that does not match, a field the struct does not have, a `from`
it does not hold), its changes turn `Rejected` with the reason, and the rest of the
asset is published. They stay so until the asset loads again and takes them:

```text
[API] example.typo: fov.json: unreal.data_table[0]: set.Camera_FOVV: state=Rejected error=ExpectationFailed row NewRow_ refused: PlayerCameraInitParam: there is no Camera_FOVV (did you mean Camera_FOV?)
```

A value the game does not let the framework put back, when a mod stops or no
longer sets it, is an error line of that mod: `could not be undone; the game still
has the mod's value`. The framework tries again on each pass.

The states and errors are listed under [States and errors](#states-and-errors).

## Lua

Lua 5.4 is embedded; players install nothing. A mod's `main.lua` says what the mod changes
and what it reacts to:

```lua
-- A change: a definition, the same as in JSON.
unreal.data_table { asset = "/Game/Blueprints/Character/Base/PlayerCameraInitParamTbl",
                    row = "NewRow_", set = { Camera_FOV = 95 } }

-- A reaction: a function that runs at a moment of the game.
smtvv.unit_cap.on(function(cap)
    cap.hp_percent = cap.hp_percent + cap.passive_hp_percent
end)
```

- `main.lua` runs once, from top to bottom, after the mod's JSON definitions are admitted, and
  returns nothing. What stays are its definitions and the functions it gave to `on`.
- It runs on a background thread. The functions it gave to `on` run on the game thread, and
  only once `main.lua` has finished; the game never waits for it.
- An error in `main.lua` stops the mod and withdraws everything it defined, its JSON included;
  the log says why. An error in a function given to `on` ends only that run
  ([callbacks](#callbacks)).
- The mod's id, name and priority are in `mod.json`.

### Definitions

Each definition service is a function of its namespace: `unreal.object`,
`unreal.data_table`, `unreal.console_variable`, `unreal.material`, `smtvv.script_message`, `smtvv.tbcr`,
`smtvv.unit_cap`. It takes the description, defines it at once and returns a handle:

```lua
local fov = unreal.data_table { asset = "/Game/Blueprints/Character/Base/PlayerCameraInitParamTbl",
                                row = "NewRow_", set = { Camera_FOV = 95 } }
fov:replace { asset = "/Game/Blueprints/Character/Base/PlayerCameraInitParamTbl",
              row = "NewRow_", set = { Camera_FOV = 100 } }
fov:remove()
```

| Call | What it does |
| --- | --- |
| `service { ... }` | Defines the description. A refused one is a Lua error at the call, with its line: `main.lua:3: unreal.data_table: row is required`. |
| `handle:replace { ... }` | Gives the definition a new description of the same service. A refused one is a Lua error and the old one stays. |
| `handle:state()` | What became of it, as of the last frame: its [state](#states-and-errors), then the list of its changes. |
| `handle:remove()` | Withdraws it; what it changed is restored. The handle cannot be used again. |

A definition stays until it is removed or the mod stops, whether or not the
script keeps its handle. Definitions can be made, replaced and removed inside a callback too.

```lua
local state, changes = fov:state()      -- "Applied", "WaitingForTarget", "Shadowed", ...
for _, change in ipairs(changes) do     -- path "set.Camera_FOV", state, and error and message if it has them
    infinifusion.log(change.path, change.state, change.message)
end
```

`Applied` and `AlreadyEffective` both mean the game has the value, for a table, message or TBCR
definition [from the next load of its asset](#when-a-change-reaches-the-game); `Shadowed` that
another mod won.
When the game changes a value after the mod, the definition is `Drifted` and leaves it alone, also
after a `replace`. A mod that wants its value back every time defines it with `persistent = true`.

### Callbacks

`on` belongs to the thing it watches. It returns a handle; `handle:remove()` stops later runs.

| You write | Your function runs | Its argument has |
| --- | --- | --- |
| `infinifusion.tick.on(fn)` | Once per frame, while the game is ready | `seconds`, how long the frame is |
| `smtvv.party_data.UpdateNkmParam.on("post", fn)` | After each call of that function of [the game's libraries](#the-games-function-libraries); with `"pre"`, before it | The call's parameters by name, `self` (the object it runs on) and, after the call, `ReturnValue` |
| `unreal.class("/Game/Path/Asset.Asset_C").Function.on("pre", fn)` | The same, for a function of any class | the same |
| `smtvv.unit_cap.on(fn)` | Each time the game finalizes a party unit's stats | [the unit's caps](UNIT-CAP-SERVICES.md#callbacks) |
| `smtvv.stat_item_limit.on(fn)` | Each time the game adds, previews or uses an HP or MP stat item | [the item's limits](UNIT-CAP-SERVICES.md#stat-item-limits) |
| `unreal.data_table.on(fn)`, `smtvv.script_message.on(fn)`, `smtvv.tbcr.on(fn)` | In the frame after that service's definitions went into an asset the game loaded, or could not | `asset`, its path, and `error`, why not all of them went in, or nil |

```lua
local learning = smtvv.god_parameter.GodParameterSkillLearning.on("post", function(call)
    infinifusion.log("Miracle", call.argSkillID, "learned:", call.ReturnValue)
end)
learning:remove() -- No later runs.
```

- **Reading and changing.** A value is read and assigned by its name. An assignment is checked
  at once: a value that does not fit is an error at that line. An input can be changed only
  before the call, the result only after it.
- **Structs and lists** are tables. Change one where it is, `call.Position.X = 10` or
  `table.insert(call.Names, "x")`, and what you changed is written back when your function
  returns. An assigned struct names only the fields to change; a list is always given whole.
- **All or nothing.** The changes reach the game when your function returns without an error.
  After an error the call keeps its values, the log has the line, and your function runs again the
  next time.
- **Order.** Mods run in ascending priority and each sees what the ones before it set, so the
  mod with the highest priority has the last word.
- **Time.** Add up a tick's `seconds` for anything that moves, so it runs as fast at 30 frames a
  second as at 60. It goes on while the game is paused; `unreal.gameplay_statics.GetWorldDeltaSeconds()`
  does not.
- The argument is good only while your function runs. Keep what you read from it, not the
  argument.
- A name that does not exist is an error that says what there is: every name where they are few, else
  the nearest, `smtvv.item_data has no function ItemGett (did you mean ItemGet or ItemGetNum?)`.
- A function that does not exist is not an error at `on`, because the game may not have loaded it yet.
  The mod's log says so in the first frame: `error: cannot watch smtvv.party_data.UpdateParty:
  smtvv.party_data has no function UpdateParty`, or `will watch ... once it loads`. Which calls a
  hook sees is under [function hooks](#function-hooks).
- The game waits for your function. When one takes more than 8 ms in a frame the mod's log says so,
  `slow: callback at infinifusion.tick held the game for 30 ms in one frame`, at most once in ten seconds.

### Calling the game

Inside a callback a mod can ask the game and act on it, and has the answer at once:

```lua
infinifusion.tick.on(function()
    local level = smtvv.party_data.GetPlayerLevel("E_PLAYER_NAHOBINO")
    local eased = unreal.math.FInterpTo(0, 10, 0.1, 2)
end)
```

| You write | What it does |
| --- | --- |
| `smtvv.<library>.<Function>(...)` | Calls a function of one of [the game's libraries](#the-games-function-libraries) |
| `unreal.<library>.<Function>(...)` | Calls a function of one of [Unreal's libraries](#unreals-function-libraries) |
| `unreal.class(path).<Function>(...)` | Calls a static function of any class |
| `unreal.object.call(path, "Function", ...)` | Calls a function of a live object |
| `unreal.object.get(path, "Property")` | Reads a property; `"Font.Size"` and `"EscapeKeys[0]"` reach into structs and lists |
| `unreal.object.find { class = , path = , defaults = }` | The paths of the loaded objects of a class (its subclasses too) and with this text in their path; `defaults = true` includes class defaults. Each field can be left out. |

- **Arguments** are given in the function's order, every one of them; `nil` where there is no
  object. **Results** come back in order: what the function returns, then its out parameters.
- **[Values](#values)** are what a definition takes: an enum value is its name, an object its path, a
  struct a table. What you read you can give back. No object is `nil`, so such a field of a struct
  is not there; in a list, where `nil` would lose the place, it is `infinifusion.null`.
- **A wrong call** is a Lua error and does not run. It says what the function takes:
  `missing B: Add_IntInt(A: integer, B: integer) -> integer`. An error that ends with
  `(the function ran)` came after it. Nothing is ever tried again by itself; `pcall` lets the script
  go on.
- **The world.** A function that asks for a world (a parameter with `WorldContext` in its name) gets
  the one being played; it is not one of the arguments.
- **Paths** name what is there at that moment. A class default is `/Script/UMG.Default__Image`, a
  component a Blueprint adds is `/Game/.../Dev225.Dev225_C:CharaParam_GEN_VARIABLE`.
- **`find` is slow.** It looks at every loaded object, about 20 ms on a PC: call it once and
  keep the paths, not every frame. For the actors of the world being played,
  `unreal.gameplay_statics.GetAllActorsOfClass(class)` takes 0.4 ms. A class
  from an asset that is not loaded has no objects; a native class that does not exist is an error.
- **A class from an asset is loaded by the call** if the game does not have it: `smtvv.shop` far from
  the shop, or `unreal.class("/Game/Path/Asset.Asset_C")`. That takes some milliseconds, once, until the
  game cleans up. `on` waits until the game itself loads it.
- A call costs 0.01 to 0.02 ms on a PC and 0.2 to 0.5 ms on the Switch. A frame has 16 ms for everything, so ask once and keep
  the answer for the frame when a callback runs many times in one.
- Outside a callback these are an error: the game can only be asked on its own thread.

#### The game's function libraries

The game's own functions are in 183 libraries: `BPL_PartyData`, `BPL_ItemData`,
`BPL_EventFlag` and so on. `smtvv.<library>` names one, in the snake case of the other
`smtvv` names and without `BPL_`: `smtvv.party_data` is `/Script/Project.BPL_PartyData`,
`smtvv.camp` is the Blueprint `BPL_Camp`.

```lua
smtvv.party_data.UpdateNkmParam.on("post", function(call)
    local level = smtvv.party_data.GetPlayerLevel("E_PLAYER_NAHOBINO")
end)
```

What each of them does, takes and gives is in [the game's functions](game/README.md); an editor
shows it while you write with [the completion files](https://github.com/mugenrei/infinifusion/blob/master/plugins/lua-completion/README.md).

The functions keep the game's names. 131 of the libraries are always there. The other 52 are
Blueprints: the game keeps one only while something needs it, and a call loads it if need be. The
libraries of the game's debug menus have no name here; `unreal.class(path)` takes their class path.

#### Unreal's function libraries

Unreal's own libraries, and those of its plugins in the game, have names under `unreal`: the class's
name in snake case without `Kismet`, `Blueprint`, `Function` and `Library`. `unreal.math` is
`/Script/Engine.KismetMathLibrary`, `unreal.gameplay_statics` is `/Script/Engine.GameplayStatics`.
All 61 are always there.

```lua
infinifusion.tick.on(function()
    local player = unreal.gameplay_statics.GetPlayerPawn(0)
    if player then infinifusion.log(unreal.object.call(player, "K2_GetActorLocation")) end
end)
```

[Unreal in this game](game/engine/README.md) has the list and says what the functions do.

- The functions of the libraries for lists, maps and sets (`Array_Add`, `Map_Find`, ...) take a value of
  any type, and only a Blueprint can tell them which: a call is refused. So are
  `SetStructurePropertyByName` and `SetCollisionProfileNameProperty` of `unreal.system` and
  `GetDataTableRowFromName` of `unreal.data_table_library`. A script has its own tables, and
  `unreal.object` sets a property.
- A function that waits, such as `Delay` or `LoadStreamLevel`, starts and returns at once: a script goes on
  without waiting. Give `{}` as its `LatentInfo`, and count time with `infinifusion.tick.on`.

#### A unit of the party

`smtvv.unit.get(who)` answers with a unit as it is now, on the map and in battle. `who` is a player,
`"E_PLAYER_NAHOBINO"`, `"E_PLAYER_BOY"` or `"E_PLAYER_AOGAMI"`, or a demon by its `NkmIndex`, the
number the functions of `smtvv.party_data` take.

```lua
infinifusion.tick.on(function()
    local hero = smtvv.unit.get("E_PLAYER_NAHOBINO")
    if hero.in_battle and hero.hp < hero.max_hp / 4 then infinifusion.log("in danger") end
end)
```

```cpp
mod.on("infinifusion.tick", [&](sdk::Context& game) {
    const auto hero = game.unit_get("E_PLAYER_NAHOBINO");
    if (hero["in_battle"].as<bool>() && hero["hp"].as<int>() < hero["max_hp"].as<int>() / 4)
        mod.log("in danger");
});
```

| Field | What it is |
| --- | --- |
| `hp`, `max_hp`, `mp`, `max_mp` | The numbers of now. While a battle runs they are the battle's: `smtvv.party_data` keeps the ones from before it until it ends. |
| `in_battle` | Whether the unit fights in the battle that runs. A demon that waits in the stock, or fell and went back there, does not; of the players only the Nahobino ever does. |
| `actor` | The path of the actor that shows the unit, for `unreal.object`: a fighter's in battle, the player's own on the map. `nil` when none does. |

The answer is `nil` for a number without a demon, and an error for any other name. **Enemies are not there yet**:
their numbers come from the battle's own objects ([battle](game/classes.md#battle)). It is only read:
to change a unit, call the game's functions. One question takes 0.02 ms on a PC and about 0.5 ms on the
Switch, so a script can ask each frame; ask once in it.

### infinifusion

| You write | What it does |
| --- | --- |
| `infinifusion.log(...)` | Writes the values on one line under the mod's id, tables as JSON |
| `infinifusion.supports(name)` | Whether this build has a service on this platform, by its name under [Capabilities](#capabilities): `infinifusion.supports("smtvv.stat_item_limit")`. Works in `main.lua` too. |
| `infinifusion.null` | No object, no name, no key, where `nil` cannot be: in a description and in a list |

### What Lua can use

The `base`, `table`, `string`, `math` and `utf8` libraries, including `pcall`.
Not `io`, `os`, `debug`, `package`, `require`, coroutines, `load`, `loadfile`,
`dofile`, `collectgarbage`, `print` or `warn`; use `infinifusion.log`. Metatables
work; one with a `__gc` finalizer is refused. Each mod has its own Lua state.
There is no limit on script size, memory or run time, so an endless loop hangs
the mod, or the game when it is in a callback. Lua mods are code the player chose; this is
not a security sandbox.

## Native plugins

A native plugin is C++ (or C) that uses the same services with the same names and values.
`infinifusion/sdk.hpp`, in the source's `include/`, gives
C++20 mods Lua's shape; under it is the C API in `infinifusion/api.h`. A plugin never gets engine
pointers: every input is copied when it calls, and every result is copied into memory it owns.

```cpp
#include "infinifusion/sdk.hpp"
namespace sdk = infinifusion::sdk;

static void start(sdk::Mod& mod) {   // Runs once, as main.lua does.
    mod.define("unreal.console_variable",
               sdk::object({{"name", "r.MotionBlurQuality"}, {"value", 0}, {"persistent", true}}));

    mod.on("smtvv.god_parameter.GodParameterSkillLearning", "post", [&mod](sdk::Context& call) {
        if (!call["ReturnValue"].as<bool>())
            return;
        const auto id = call["argSkillID"].as<int>();
        const auto known = call.call("smtvv.god_parameter.IsLearningGodParameterSkill", id);
        mod.log("Miracle " + std::to_string(id) + " learned: " + known["ReturnValue"].json());
    });
}

extern "C" IF_EXPORT uint32_t IF_CALL Infinifusion_PluginEntry(const IF_Api* api, IF_Plugin* plugin) {
    return sdk::plugin<start>(api, plugin, "yourname.my-plugin", "My plugin", 100); // ID, name, priority
}
```

| Lua | C++ |
| --- | --- |
| `local fov = unreal.data_table { ... }` | `auto fov = mod.define("unreal.data_table", sdk::object({...}));` |
| `fov:replace { ... }`, `fov:state()`, `fov:remove()` | `fov.replace(sdk::object({...}))`, `fov.state()`, `fov.remove()` |
| `infinifusion.tick.on(fn)` | `mod.on("infinifusion.tick", fn)`; `fn` takes an `sdk::Context&` |
| `smtvv.party_data.UpdateNkmParam.on("post", fn)` | `mod.on("smtvv.party_data.UpdateNkmParam", "post", fn)` |
| `callback:remove()` | `callback.remove()` |
| `call.hp_amount`, `call.hp_amount = 300` | `call["hp_amount"]`, `call.set("hp_amount", 300)` |
| `smtvv.item_data.ItemGet(84, 3)` | `call.call("smtvv.item_data.ItemGet", 84, 3)`, its outputs by name |
| `unreal.class("/Script/X.Y").Fn(1)` | `call.call("/Script/X.Y.Fn", 1)` |
| `unreal.object.get(path, "HP")`, `.call(path, "Fn", 1)` | `call.object_get(path, "HP")`, `call.object_call(path, "Fn", 1)` |
| `unreal.object.find { class = "/Script/X.Y" }` | `call.object_find({.class_path = "/Script/X.Y"})` |
| `unreal.console_variable.get(name)` | `call.console_variable_get(name)` |
| `unreal.material.get(actor, name)`, `unreal.material.get(actor)` | `call.material_get(actor, name)`, `call.material_get(actor)` |
| `smtvv.unit.get("E_PLAYER_NAHOBINO")`, `smtvv.unit.get(17)` | `call.unit_get("E_PLAYER_NAHOBINO")`, `call.unit_get(17)` |
| `frame.seconds` in a tick | `call["seconds"]` |
| `infinifusion.supports(name)`, `infinifusion.log(...)` | `mod.supports(name)`, `mod.log(text)` |

- **Values** are `sdk::Value`: a `bool`, number, text, `sdk::object({{"name", value}})`,
  `sdk::list({...})` or `nullptr`. A value read is asked for its type: `value["Unit"]["Level"].as<int>()`,
  `.as<double>()`, `.as<bool>()`, `.as<std::string>()`, `.items()` of a list, `.fields()` of an
  object, `.find("name")` where a field may be missing, `.is_null()`, `.json()`.
- **A failure is an `sdk::Error`** with the text Lua would show: a refused description, a call
  with wrong inputs, a value of another kind. One that leaves `start` stops the plugin and withdraws what it
  defined. One that leaves a callback is logged, and what that run set is discarded.
- **Threads.** `start` runs on a background thread, callbacks on the game's. An `sdk::Mod` and its
  handles can be used from both. An `sdk::Context` is for its callback only, so the game is read
  and called only there. Unlike Lua, two threads of a plugin can run at once: what `start` and a
  callback share is the plugin's to protect.
- A struct read from a call is a copy: change it with `call.set("Where", sdk::object({{"X", 1.5}}))`,
  which writes the fields given.
- The mod is there until the game exits, and so is everything a callback captured by reference
  from it.

### Build and install

A plugin is an ordinary x64 DLL. With Visual Studio 2022 and this `CMakeLists.txt` beside
its source (`infinifusion` is a copy of Infinifusion's source; only `include/` is used):

```cmake
cmake_minimum_required(VERSION 3.24)
project(my_plugin LANGUAGES CXX)
add_library(my-plugin SHARED my-plugin.cpp)
target_include_directories(my-plugin PRIVATE infinifusion/include)
target_compile_features(my-plugin PRIVATE cxx_std_20)
set_target_properties(my-plugin PROPERTIES MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
```

```powershell
cmake -S . -B build -G 'Visual Studio 17 2022' -A x64
cmake --build build --config Release
```

No import library is needed: everything goes through the
`IF_Api` table. **On the Switch, plugins are not ready**: the same source compiles there and Infinifusion
has the loader, but the SDK cannot make the `.nro` file it needs yet, and none has been loaded. Use Lua
there. To install a plugin, copy it into the
plugins folder; `NativePlugins` can narrow which ones load ([Settings](#settings)).
Plugins stay loaded until the game exits.

### Versioning

The API version is `major.minor`, stored as `major << 16 | minor` in
`IF_API_VERSION`; this is 2.0. It is not Infinifusion's own version, which is the year
and the number of the change (`2026.0198`). A minor version only adds entries at the end of
`IF_Api` and adds enum values, so a plugin built for an older minor of the same
major loads on a newer host. `IF_API_USABLE(api)` checks the table; `sdk::plugin`
does it for you.

### Under sdk::Mod

The rest of this chapter is the level below, for C, and for a plugin that keeps its own requests
and threads: a plugin gives `sdk::plugin` its own `initialize` and `poll` then. `initialize(api, owner)`
runs once and `poll(api, owner)` repeatedly afterwards, both on a background thread; never block in them.

`sdk::define(api, owner, set, {{service, description}, ...}, &request)` defines several descriptions
as one set (`api->define` with an `IF_DefinitionSet`, each a service name and its description as
JSON text):

- Defining the same set id again replaces the set whole: what the new version no longer defines is
  restored. `api->remove_set(owner, id, &request)` withdraws it; `api->disable_owner` withdraws
  everything the owner has.
- Every description is checked at once. If one is refused, nothing of the set is admitted, the call
  returns its error, and `sdk::refusal(api, owner, request)` gives the reason with its position:
  `definition 2: set is required`.
- `order` decides between the owner's own sets that change the same thing: the higher wins.
- Release the request when done with it; releasing undoes nothing. `sdk::DefinitionLog` writes a
  set's outcome to the log as the JSON client does.

### Requests

Most entries queue work and return an `IF_Request`. `IF_OK` means accepted, not
done.

```cpp
IF_Status status{sizeof(status)};
api->status(owner, request, IF_STATUS_SUMMARY, &status);   // or an operation index
api->release(owner, request);                               // frees the result only
```

The summary's state is the one the log's `JSON` line shows. An operation's
`path` is the part of its definition, as the log names it, and `definition` is
the position + 1 of the definition it came from.

`cancel` stops work that has not run yet. `sdk::state_name` and
`sdk::error_name` give readable names. Results of any size use a caller-owned
`IF_CopyBuffer`: call once with no buffer to learn the size, then again; a short
buffer returns `IF_LIMIT_EXCEEDED` and copies nothing. `sdk::copy_read` does
this loop.

### Runtime services

Values are the ones [above](#values), as JSON where they are not a bool, a number or a string.

| Entry | Purpose |
| --- | --- |
| `register_owner` | Another owner. A plugin already has one. |
| `define`, `remove_set`, `disable_owner` | [Definition sets](#under-sdkmod). |
| `status`, `release`, `cancel` | [Requests](#requests). |
| `read`, `copy_read` | Read one value once; `IF_Target` names it (`provider` `unreal.object` or `unreal.inspection`, `object_path`, `row` empty, `defaults` or `component:<name>`, `class_guard`). |
| `resume` | Accept a value the game changed, so a definition that reported drift applies again. |
| `object_search` | One page of loaded objects by path text and class, as JSON. A native class that does not exist is an error; a class from an asset that is not loaded has no objects. |
| `invoke` | Call a reflected game function once, with [values](#values) as JSON. A class from an asset is loaded if it is not there. |
| `table_state`, `tbcr_state` | The latest publication of a data table, message asset or TBCR asset. |
| `callback_register`, `callback_unregister`, `context_*` | [Game-thread callbacks](#game-thread-callbacks). |
| `capabilities` | The services this host offers, each with whether it is ready ([below](#capabilities)). |
| `metrics`, `backend_info` | Timing and counters; platform and game build. |
| `capture`, `copy_capture`, `reflection_dump` | Copies of live reflected data and reflection metadata, as JSON. Development builds only. |
| `log` | A line under the owner's id; level 1 info, 2 error. |

### Game-thread callbacks

A callback is called synchronously on the game thread at a callback point, and
inside it the plugin can read and change the game at once. `mod.on` registers one; under it is
`callback_register` with an `IF_CallbackSpec` (point, target, function, `user_data`), and the
context's values, reads and calls are `context_get`, `context_set`, `context_read`,
`context_search` and `context_invoke`.

| Point | Target | Called |
| --- | --- | --- |
| `infinifusion.tick` | none | Once per frame, after the frame's queued work, while the game is ready; `seconds` is how long the frame is |
| `unreal.function.pre` | a function path | Before each game-thread call of that function ([function hooks](#function-hooks)) |
| `unreal.function.post` | a function path | After each game-thread call, with its outputs |
| `unreal.data_table`, `smtvv.script_message`, `smtvv.tbcr` | none | In the frame after the framework put that service's definitions into an asset the game loaded, or could not: `asset` is its path, `error` why not all of them went in, or `null` |
| `smtvv.unit_cap` | none | Each time the game finalizes a party unit's stats ([unit caps](UNIT-CAP-SERVICES.md#callbacks)) |
| `smtvv.stat_item_limit` | none | Each time the game adds, previews or uses an HP or MP stat item ([stat item limits](UNIT-CAP-SERVICES.md#stat-item-limits)) |

- Registration takes effect at once. An unknown point is `IF_NOT_FOUND`; a
  target on a point that takes none, or none where one is needed, is
  `IF_INVALID_ARGUMENT`; a rule point the backend does not offer is refused.
- `callback_unregister` stops later calls; a call already running finishes, so
  keep `user_data` valid. `disable_owner` withdraws every callback of the owner
  first.
- Callbacks of one point run in ascending owner priority, then registration
  order: the highest-priority mod writes last.
- The `IF_Context` is valid only during the call. `context_get(context, name,
  ...)` copies a parameter by its reflected name; `ReturnValue` is the result and
  `self` the object. `context_set` checks the value at once and writes it when the callback
  returns `IF_OK`; later callbacks of the same call see it. `context_read`, `context_search` and
  `context_invoke` run before they return and give a settled request; a read of
  something not loaded is refused, not kept waiting.
- Returning anything but `IF_OK` is a failure: the writes are discarded, and the log says so,
  at most once in ten seconds for one callback. The callback stays: what it asked for may
  be there later. Reads and calls it made are not undone.
- The game waits for callbacks. When all runs of one callback in a frame take
  longer than 8 ms together, the log says so under the mod, at most once in ten seconds for one
  callback: `slow: callback at infinifusion.tick held the game for 30 ms in one frame; 330 frames
  over 8 ms since the last line`.

### Function hooks

`unreal.function.pre` and `unreal.function.post` run a callback around a
`UFunction` call. The target is the function's path:
`/Script/Project.BPL_GodParameter.GodParameterSkillLearning` (Unreal's own `:`
before the function name works too), or for one of
[the game's libraries](#the-games-function-libraries) `smtvv.god_parameter.GodParameterSkillLearning`.
Capability `unreal.function.on` says whether hooks work on this build.

- A plugin can register before the game is ready. The hook is installed on the
  first frame after registration, so calls in the same frame pass by unseen; a function not loaded yet is looked for again
  every second (the owner's log says once `will watch <target> once it loads`). A target that
  is not a function, or a function that a native class or library does not have, is an error in the
  owner's log: `cannot watch <target>: <reason>`.
- A class may name a function it inherits: the callback then runs only for objects of that
  class. A class that has its own version of a function (an override) is hooked by its own path.
- An event that a native class only names and Blueprints answer, such as `ReceiveTick` of
  `/Script/Engine.Actor`, has no code in that class and is refused there: name the Blueprint class that
  answers it, `unreal.class("/Game/...").ReceiveTick`.
- Mods that name one function in different ways still run in the order of their priority.
- For a native function the host replaces its `Func` pointer with its own thunk,
  and the script VM's `EX_CallMath` handler with a wrapper. For a Blueprint
  function it marks the function, and the callbacks run from a hook on Unreal's
  Blueprint body runner, installed at start-up for the exact game build. The
  original always runs once, between `pre` and `post`. A hook stays installed for
  the rest of the process; if a Blueprint class is loaded again, the new
  function is hooked when it is found.
- Only calls on the game thread run callbacks. A callback does not run for calls
  it makes itself, directly or through the game, and never for Infinifusion's own
  questions to the engine (it reads a text by calling `Conv_TextToString`).
- A hook sees every other call of the function: the game's, other mods' and your
  own from another callback. Check whose call it is (`self`, the parameters)
  before you change it; the game uses functions such as `Add_IntInt` for its own
  loops.
- Which calls are seen. A native function: every call through
  `UFunction::Invoke` (`ProcessEvent`, Blueprint calls of native functions) and
  Blueprint math-style calls of static native functions (`EX_CallMath`); C++ that
  calls the function's body directly is not seen. A Blueprint function: every
  call that runs its body, whoever makes it, including an event entering its
  `ExecuteUbergraph_*`. A network RPC runs without callbacks and is logged once
  per function; SMTVV is single-player.
- Parameters are read and written by name, as [values](#values). A struct written
  in part keeps its other fields.
  Inputs can be changed in `pre`; out parameters and the result (`ReturnValue`) in
  `post`. A changed input is for this call only: the caller keeps
  its own value, also of a list it passes by `const` reference. `self` is the path of the object the function runs
  on (for a static function, its class defaults).
- Hooked functions that call each other nest. When Blueprint code calls a
  native function, the hook evaluates its argument bytecode once, as Unreal does
  for a Blueprint function, and runs the original over those values. Wildcard
  parameters (`Array_Add` and other custom thunks) read as `IF_TYPE_MISMATCH`.
- Keep hook callbacks short: a function may be called many times a frame.

### Capabilities

`capabilities` returns one entry per service. `available` is true only when the
service is ready now. `supported` says whether this build has it on this platform and can be
asked before the game is ready: for `smtvv.unit_cap` and `smtvv.stat_item_limit` the answer
is certain then, for the others it is once the game is ready. Lua's `infinifusion.supports`
gives `supported`.

| ID | Service |
| --- | --- |
| `infinifusion.define` | `define`: definition sets and ownership |
| `unreal.object` | `unreal.object` definitions |
| `unreal.data_table` | `unreal.data_table` definitions |
| `unreal.console_variable` | `unreal.console_variable` definitions and reads |
| `unreal.material` | `unreal.material` definitions |
| `smtvv.script_message` | `smtvv.script_message` definitions |
| `smtvv.tbcr`, `smtvv.tbcr.append` | TBCR record changes and appended records |
| `smtvv.unit` | `smtvv.unit` reads ([a unit of the party](#a-unit-of-the-party)) |
| `smtvv.unit_cap` | Unit cap definitions and the `smtvv.unit_cap` callback point |
| `smtvv.event_flag`, `smtvv.event_script`, `smtvv.mission_data` | Flags, event scripts and quests of a mod |
| `smtvv.stat_item_limit` | The `smtvv.stat_item_limit` callback point |
| `unreal.object.get` | `read` of object values |
| `unreal.inspection` | Read-only class and property queries |
| `unreal.object.find` | `object_search` |
| `unreal.object.call` | `invoke` |
| `unreal.function.on` | Function hooks |
| `unreal.capture`, `unreal.reflection.dump` | `capture`, `reflection_dump` (Development builds) |
| `infinifusion.callbacks`, `infinifusion.tick` | Callbacks, and the tick point once the game is ready |

### Safety and limits

- A plugin is native code in the game process; the host cannot protect the game
  from a crash or a hang in it.
- If `initialize` or `poll` throws, the plugin's owner is disabled and its
  definitions withdrawn. A callback that throws counts as a failed call.
- There are no fixed limits on owners, definitions or requests. Counts and
  string lengths must fit in 32 bits.

## States and errors

States, as the log names them and `IF_Status.state` holds them:

| Value | Name | Meaning |
| --- | --- | --- |
| 0 | `Accepted` | Queued. |
| 1 | `WaitingForRuntime` | Waiting for the game to be ready. |
| 2 | `WaitingForTarget` | Waiting for the target to exist. |
| 3 | `Prepared` | Checked and ready to apply. |
| 4 | `Applied` | In effect. For tables, messages and TBCR: registered; the asset gets it on its next load. |
| 5 | `AlreadyEffective` | The value was there before the definition. |
| 6 | `Shadowed` | A mod with higher priority owns this. |
| 7 | `Rejected` | Refused; see the error and message. |
| 8 | `Drifted` | The game changed the value after it was set. |
| 9 | `Removing` | Being withdrawn. |
| 10 | `Removed` | Withdrawn. |
| 11 | `RestoreFailed` | The old value could not be put back. |
| 12 | `TargetExpired` | The target object was destroyed. |
| 13 | `Cancelled` | Cancelled. |
| 14 | `Faulted` | The framework hit an internal error and stopped making changes. |
| 15 | `OutcomeUnknown` | The result could not be determined. |
| 16 | `Completed` | A read, query or acknowledgement finished. |

Errors (`IF_<NAME>` in C; the log and a definition's state give the name, a Lua error its text):

| Value | Name | Meaning |
| --- | --- | --- |
| 0 | `None` (`IF_OK`) | Success. |
| 1 | `InvalidArgument` | A description or parameter is missing or malformed. |
| 2 | `DuplicateOwner` | An owner with this id is already registered. |
| 3 | `StaleToken` | The owner handle is no longer valid. |
| 4 | `UnknownOwner` | No such owner. |
| 5 | `StaleRevision` | Older than a revision already defined. |
| 6 | `RevisionConflict` | Different content with the same revision. |
| 7 | `TypeMismatch` | The value does not fit the field. |
| 8 | `OutOfRange` | The number does not fit the field. |
| 9 | `NotFinite` | NaN or infinity. |
| 10 | `UnknownEnumSymbol` | No enum value with that name. |
| 11 | `PathNotFound` | The field, row or object does not exist. |
| 12 | `AmbiguousPath` | The name matches more than one field. |
| 13 | `GuardMismatch` | The `class` or `row_struct` did not match. |
| 14 | `CapabilityUnavailable` | The service is not available on this build. |
| 15 | `ExpectationFailed` | The expected value did not match. |
| 16 | `LifetimeUnverifiable` | The target's lifetime cannot be tracked, so the change cannot be restored safely; use `persistent` with `restore: false`. |
| 17 | `LimitExceeded` | A caller's buffer is too small; nothing was copied. |
| 19 | `WriteFailed` | Writing the value failed. |
| 20 | `RestoreFailed` | Restoring the old value failed. |
| 21 | `ReadFailed` | Reading the value failed. |
| 22 | `TargetExpired` | The target was destroyed. |
| 23 | `GroupInvalid` | Invalid group of operations. |
| 24 | `GroupTooLarge` | Group of operations too large. |
| 25 | `Faulted` | The host is in a fault state. |
| 26 | `Cancelled` | The request was cancelled. |
| 27 | `NotFound` | No such request, result or callback point. |
| 28 | `ProviderUnknown` | Not a service name. |
| 29 | `ExternalChange` | The game changed the value. |
| 30 | `InvalidHandle` | The handle is closed or invalid. |
| 31 | `AbiMismatch` | The plugin and host API versions do not fit. |
| 32 | `NotReady` | Not ready yet; try again later. |
| 33 | `Internal` | Internal error, including an exception thrown by a callback. |

Code 18 is reserved and never returned.
