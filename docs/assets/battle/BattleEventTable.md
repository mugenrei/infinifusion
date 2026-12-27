# BattleEventTable

The scenes in the middle of a battle: when they come and what they play. It is a [binary table](../../concepts/tbcr-records.md), so the service is `smtvv.tbcr`.

`"asset": "battle_event"`, `"table": "scenes"` (the full path is `/Game/Blueprints/Gamedata/BinTable/Battle/Event/BattleEventTable`)

The game has 36 of them, `entry` 0 to 35. A script gets those of a battle from
[`BattleEventTableGetDataList`](../../game/battle_event_table.md).

The scene of entry 2 comes in battle 33 when the enemy is down to 40 percent of its HP. Here it comes at 60:

```json
{ "smtvv.tbcr": [
    { "asset": "battle_event", "table": "scenes", "entry": 2, "expect": { "event_battle_id": 33 }, "set": { "conditions.1.value": 60 } } ] }
```

The game reads this table once, when it starts, so a change counts from the next start.

## Fields

| Field | Type | What it does | In the game |
| --- | --- | --- | --- |
| `sub_level` | text, up to 31 characters | The level with the scene |  |
| `event_battle_id` | i32 | The battle it belongs to, by its number in [the story's battles](../../game/event_encount_data.md); 0 for all others | 0 to 206 |
| `type` | u8 | How it comes, by its number in [E_BTL_EVT_TYPE](../../game/enums.md#e_btl_evt_type): 1 without a break, 2 the screen fades | 0 to 1 |
| `end_type` | u8 | What follows, by its number in [E_BTL_EVT_RESULT](../../game/enums.md#e_btl_evt_result): 1 the battle goes on, 2 it ends | 0 to 2 |
| `moment` | u8 | At which point of the battle it is looked at, by its number in [E_BTL_EVT_POINT](../../game/enums.md#e_btl_evt_point): 0 the start, 1 somebody was hit, 2 your turn starts, 3 the enemies' turn starts, 4 the end, 5 game over, 6 your turn ends, 7 the enemies' turn ends | 0 to 6 |
| `conditions.1.type` to `.4.type` | u8 | What is asked, by its number in [E_BTL_EVT_COND](../../game/enums.md#e_btl_evt_cond): 1 and 2 a flag is set or not, 3 and 4 the Nahobino's or the enemy's HP are down to a percent, 5 and 6 from or before a turn, 11 a demon | 0 to 11 |
| `conditions.1.value` to `.4.value` | i32 | For HP the percent, for a demon its number, for a flag the flag's number, for turns how many | 0 to 534 |

The table also has `sub_level_id`, `next_event_battle_id`. All of the game's records have the same there, so I can't say what a change does.

All conditions of a scene must be true. A type of 0 asks nothing.
