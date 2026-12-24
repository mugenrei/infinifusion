# GodParameterDataTable

The Miracles: their price, their place in the menu and what must be learned first. It is a
[binary table](../../concepts/tbcr-records.md), so the service is `smtvv.tbcr`.

`"asset": "god_parameter_data"`, `"table": "god_parameters"` (the full path is
`/Game/Blueprints/Gamedata/BinTable/GodParameter/Table/GodParameterDataTable`)

It has 146 records, and `entry` is the [Miracle's ID](../../ids/miracles.md).

Knowledge of Tools for 50 Glory instead of 150:

```json
{ "smtvv.tbcr": [
    { "asset": "god_parameter_data", "table": "god_parameters", "entry": 1, "expect": { "required_point": 150 }, "set": { "required_point": 50 } } ] }
```

## Fields

The names in brackets are those of the game's own struct, [`GodParameterData`](../../game/structs.md#godparameterdata), which a script gets from [`smtvv.god_parameter`](../../game/god_parameter.md).

| Field | Offset | Type | Meaning |
| --- | ---: | --- | --- |
| `id` | 0 | u16 | The Miracle's id: its record position (`m_Id`) |
| `sort_id` | 2 | u16 | Menu order within its category; 0 hides the Miracle (`m_SortId`) |
| `premise_god_skill` | 4 | u16 | The Miracle that must be learned first, 0 for none (`m_PremiseGodSkill`) |
| `type` | 6 | enum `E_GODPARAMETER_TYPE` (u8) | Menu category: `E_GODPARAMETER_TYPE_HADOU`, `_HUKUIN`, `_KAKUSEI` (Awakening), `_BANSYOU`; `_NONE` only on the dummy record 0 (`m_Type`) |
| `required_level` | 7 | u8 | 0, 1 and 10 to 70 in the base game. I don't know what is checked against it (`m_RequiredLevel`) |
| `premise_event_flag` | 8 | i32 | The [event flag](../../ids/flags.md) that must be set for the Miracle to show, 0 for none; 801 is a Godborn game (`m_PrimiseEventFlag`) |
| `required_point` | 12 | u16 | Glory cost (`m_RequiredPoint`) |
| `enable_skill_off` | 14 | bool | `true` if the player can switch it off (`m_EnableSkillOFF`) |
| `skill_id` | 15 | u8 | 0 in every Miracle of the game (`m_SkillId`) |
| `user_data` | 16 | i32 | The number its effect uses, such as a percent. Only the game's own Miracles read it (`m_UserData`) |

The record is covered whole. `type` takes the value's name, with or without
`E_GODPARAMETER_TYPE::`, or its number; `enable_skill_off` takes `true` or
`false`.

## New Miracles

The game has the IDs 0 to 145. A Miracle's ID is its record position, so a new Miracle is
an appended record whose `id` field is the position it gets: the next after the
loaded table and the records of mods before it:

```json
{ "smtvv.tbcr": [
    { "asset": "god_parameter_data", "table": "god_parameters", "id": "miracle-146",
      "set": { "id": 146, "sort_id": 137, "premise_god_skill": 0, "type": "E_GODPARAMETER_TYPE_KAKUSEI",
               "required_level": 1, "premise_event_flag": 0, "required_point": 100,
               "enable_skill_off": false, "skill_id": 0, "user_data": 0 } } ] }
```

The menu groups Miracles by `type` and sorts each category by `sort_id`; the
player's sort menu can reverse it.

The Miracle count is a capacity constant: when the game loads the table,
Infinifusion sets the count compiled into the game's code to the table's record
count, so the menu, learning, the Miracle counters and the save cover the new ids.
The game keeps at most 255 Miracles (ids 0-254): some of its loops count with one
byte, and its learned storage has 256 entries on both platforms. A larger table
is logged and the count stays as it was.

The game finds a Miracle's name and help by message position, not by label. Add
one entry per new Miracle to
`/Game/Blueprints/Gamedata/BinTable/GodParameter/Message/GodParameterName` and
`.../GodParameterHelpMessage` with `smtvv.script_message`. New labels are added
in label order, so name them to sort by id, for example `GP_NAME_146` and
`GP_HM_146` (the game's own are `GP_NAME_000` to `GP_NAME_145`).

Appended records follow mod order. If two mods add Miracles, the second mod's
ids start after the first mod's. A new Miracle does nothing by itself; pair it
with code that asks whether it is learned, such as a `smtvv.unit_cap` callback.
A whole one, with its name, help and effect, is in the guide
[A new Miracle](../../cases/new-miracle.md).
