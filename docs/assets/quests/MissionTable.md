# MissionTable

The game's quests: what each asks for, what it pays, the flags it sets. It is a [binary table](../../concepts/tbcr-records.md), so the service is `smtvv.tbcr`.

`"asset": "mission"`, `"table": "missions"` (the full path is `/Game/Blueprints/Gamedata/BinTable/Mission/MissionTable`)

"No Stone Unturned" asks for three Life Stones instead of five, and pays 1,000 Macca too:

```json
{ "smtvv.tbcr": [
    { "asset": "mission", "table": "missions", "entry": 6,
      "expect": { "conditions.1.count": 5 },
      "set": { "conditions.1.count": 3, "reward_macca": 1000 } } ] }
```

For a quest of your own use [`smtvv.mission_data`](../../EVENT-SERVICES.md#smtvvmission_data): it finds a free place and writes the texts too.

## Fields

A record has 372 bytes. The entry is the quest's number ([the list](../../ids/missions.md)). A flag is a number of
[the list of flags](../../ids/flags.md), 0 for none.

| Field | Offset | Type | Meaning |
| --- | ---: | --- | --- |
| `id` | 0 | u16 | The quest's number, the same as its place in the table |
| `sort_id` | 2 | u16 | Its place in the log |
| `options` | 4 | u8 | The sum of: 1 the log hides the reward, 2 it hides what is asked for, 4 it is a timed quest, 8 the count goes on beyond what is asked for |
| `major_type` | 5 | [E_MISSION_MAJOR_TYPE](../../game/enums.md#e_mission_major_type) | Story quest or side quest |
| `type` | 6 | [E_MISSION_TYPE](../../game/enums.md#e_mission_type) | Hunt, delivery, ...; of a delivery the game takes the items when it is reported |
| `repeat_type` | 7 | [E_MISSION_REPEAT_TYPE](../../game/enums.md#e_mission_repeat_type) | Whether it can be done again |
| `rewards.1` to `.4`: `.item_id`, `.count` | 8, 12, 16, 20 | u16, u16 | The items it pays. The game's quests use only the first |
| `reward_macca` | 24 | i32 | Macca |
| `reward_exp` | 28 | i32 | Experience for the party |
| `conditions.1` to `.4`: `.type`, `.id`, `.count`, `.event_flag` | 32, 48, 64, 80 | [E_MISSION_COND_TYPE](../../game/enums.md#e_mission_cond_type), i32, i32, i32 | What it asks for: the kind, which demon, item or flag, how many, and the flag that is set while this one is fulfilled |
| `completion_flags` | 96 | 3 x i32 | Flags that are set when it is completed |
| `cleared_flags` | 108 | 3 x i32 | Flags that are taken away then. No quest of the game uses it |
| `conditions_flag` | 120 | i32 | The flag that is set while all conditions are fulfilled |
| `entry_flag` | 124 | i32 | The flag that is set when it is taken on |
| `required_missions` | 128 | 3 x u16 | Quests that have to be completed before |
| `required_level` | 134 | u16 | The hero's level it needs. No quest of the game uses it |
| `required_flag` | 136 | i32 | The flag it needs |
| `required_flag_old_route`, `required_flag_new_route` | 140, 144 | i32 | The same in the Canon of Creation, and in the Canon of Vengeance |
| `time_limit` | 148 | i32 | A timed quest: how many phases of the moon it lasts |
| `time_limit_flag` | 152 | i32 | The flag that is set while its time runs |
| `location_names` | 156 | 3 x i32 | The names of places its `help` text shows as `<program 1>` to `<program 3>` |
| `map_icons.1` to `.16`: `.type`, `.map`, `.area`, `.data` | 168, every 12 | [E_MINIMAP_POI_TYPE](../../game/enums.md#e_minimap_poi_type), u16, u16, i32 | Its marks on the map |
| `report_map`, `report_area` | 360, 364 | i32 | Where it is reported |
| `recommended_level` | 368 | i32 | The level the game recommends |

- **The game reads it once**, when it starts. A change to it while the game runs is there after a restart.
- **The texts** are in the script message asset `/Game/Blueprints/Gamedata/BinTable/Mission/MissionInfo`, with labels such as
  `mis_info_0006_name`: `name`, `client`, `reward`, `explain` and `help`. `reward` shows only when a quest pays more than one
  kind of thing, or nothing; a single item or Macca alone the game says by itself.
- A count that a text or the talk of the quest names does not change with the record, unless the text has a sign for it
  such as `<mission_cond_data 6 0>`; the texts of most quests have.
- The table has 224 records. More of them do not make more quests: the game finds a quest's texts by their place.

Each place was found in the running game: the records it gives for all 224 quests agree with the bytes, and a record filled
with numbers that name their own place came back with each in its field. What the flags and the time limit do is the game's name
for the field and its use in its own quests.
