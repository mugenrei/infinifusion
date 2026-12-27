# EventEncountData

The battles of the story, bosses above all. It is a [binary table](../../concepts/tbcr-records.md), so the service is `smtvv.tbcr`.

`"asset": "event_encount_data"`, `"table": "battles"` (the full path is `/Game/Blueprints/Gamedata/BinTable/Map/EventEncountData`)

`entry` is the battle's number, 1 to 252. A script reads the same record with
[`GetEvtEncountData`](../../game/event_encount_data.md#getevtencountdata).

The Pixie of battle 7 goes first, and you may flee from her:

```json
{ "smtvv.tbcr": [
    { "asset": "event_encount_data", "table": "battles", "entry": 7, "set": { "no_escape": 0, "first_turn": 1 } } ] }
```

The game reads this table once, when it starts, so a change counts from the next start.

## Fields

| Field | Type | What it does | In the game |
| --- | --- | --- | --- |
| `sub_level` | text, up to 31 characters | The level with its place, such as `Boss/LV_BattleBoss_Surt`; `0` for none |  |
| `id` | u8 | The battle's number | 0 to 252 |
| `next_battle_id` | u8 | The battle of the story that follows at once; 0 none | 0 to 250 |
| `type` | u8 | What kind it is, by its number in [E_EVT_ENCOUNT_TYPE](../../game/enums.md#e_evt_encount_type): 3 for a boss that needs a large field of its own | 0 to 3 |
| `battlefield_id` | u16 | The place it is fought at; 0 where the party stands | 0 to 58 |
| `no_escape` | u8 | 1 if nobody can flee | 0 to 1 |
| `enemy_not_auto_uplifting` | u8 | 1 for 16 battles. I don't know what it does | 0 to 1 |
| `music` | u8 | Its music, by number; 0 and 255 leave it to the game | 0 to 255 |
| `first_turn` | i32 | Who goes first: 1 the enemies, 2 your side, 3 as somebody touched somebody on the map, 0 drawn | 0 to 3 |
| `formation` | i32 | How everybody stands, as the row of the table `EventEncountPostDataTable`; 0 as usual | 0 to 242 |
| `shown_demon_id` | u16 | The demon you see before it | 59 to 948 |
| `ends_with_leader` | u16 | 1 if it ends when the leader falls | 0 to 1 |
| `enemies` | u16 x 8 | Up to 8 enemies, by their number; 0 none | 0 to 948 |
| `after_event_id` | i32 | The event that follows; 0 none | 0 to 15 |
| `demon_haunt_type` | u8 | How much it counts [in the Demon Haunt](../../game/rules/demon-haunt.md): 1 as a battle, 2 as a big one, 0 not at all | 0 to 2 |
| `is_virtual_trainer` | u8 | 1 if it belongs to the virtual trainer | 0 to 1 |
| `virtual_trainer_exp_rate` | u8 | How much of the experience the virtual trainer gives, in percent | 0 to 40 |
| `virtual_trainer_macca_rate` | u8 | How much of the Macca the virtual trainer gives, in percent | 0 to 25 |

The table also has `end_enemy_hp_rate`, `no_dead_effect`, `keep_models`, `enemy_hp_rate`, `skip_result`, `override_music`, `win_conditions.1.condition` to `.3.condition`, `win_conditions.1.value` to `.3.value`, `win_conditions.1.type` to `.3.type`. All of the game's records have the same there, so I can't say what a change does.

`enemies` are [demon IDs](../../ids/demons.md). A boss's own numbers are in [`nkm_base` `enemy`](../demons/NKMBaseTable.md#table-enemy), special rules such as
"falls with its leader" in [BossFlag](BossFlag.md), and scenes in the middle of the battle in [BattleEventTable](BattleEventTable.md).
