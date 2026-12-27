# NaviDevilData

The demon navigators and the hidden places they find. It is a [binary table](../../concepts/tbcr-records.md), so the service is `smtvv.tbcr`.

`"asset": "navi_devil_data"` (the full path is `/Game/Blueprints/Gamedata/BinTable/Map/NaviDevilData`)

| `table` | What a record is | `entry` |
| --- | --- | --- |
| `hidden_places` | A place where a navigator finds items, Macca or a battle | 0 to 2086. `map_id` and `place` say which it is |
| `navigators` | A demon that can be a navigator | 1 to 25; 0 is empty |

Pixie as a navigator finds things more often:

```json
{ "smtvv.tbcr": [
    { "asset": "navi_devil_data", "table": "navigators", "entry": 1, "expect": { "demon_id": 59 }, "set": { "item_chance_bonus": 50 } } ] }
```

The game reads this table once, when it starts, so a change counts from the next start. A script reads them with [`smtvv.navi_devil_data`](../../game/navi_devil_data.md).

## Table `navigators`

| Field | Type | What it does | In the game |
| --- | --- | --- | --- |
| `demon_id` | u16 | The navigator, by [demon ID](../../ids/demons.md) | 0 to 387 |
| `item_chance_bonus` | i16 | What it adds to the chance of items at a hidden place, in percent | -10 to 15 |
| `kind` | i32 | Which kind of hidden places it finds, 1 to 5 | 0 to 5 |
| `event_flag` | i32 | The event flag that is set when it joins you | 0 to 591 |

## Table `hidden_places`

| Field | Type | What it does | In the game |
| --- | --- | --- | --- |
| `map_id` | u16 | The map | 60 to 64 |
| `place` | u16 | Its number on that map | 1 to 200 |
| `kind` | i32 | The kind of place, 1 to 5; -1 every navigator finds it | -1 to 5 |
| `navigators` | u16 x 4 | Up to 4 navigators that are needed; none in every place | 0 in all |
| `item_chance` | i16 | The chance that there is something and no battle, in percent. The navigator's own is added | -200 to 200 |
| `pack_place` | i16 | The pack its battle comes from, by the place's number in [the packs](../../game/rules/map-demons.md) of its map | 50 to 999 |
| `next_battle_chance` | u8 | The base chance of [another battle at once](../../game/rules/battle.md#another-battle-at-once), in a hundred | 0 to 80 |
| `options` | u8 | Added together: 64 no other battle follows, 128 you have the first turn for sure | 0 to 192 |
| `next_battle_pack_place` | i16 | The pack the battles after it come from | 0 to 999 |
| `finds.1.count` to `.4.count` | u16 | How many, or how much Macca | 0 to 1490 |
| `finds.1.random_count` to `.4.random_count` | u16 | How much chance takes away or adds | 0 to 310 |
| `finds.1.share` to `.4.share` | u16 | Its share against the others | 0 to 100 |
| `finds.1.event_flag` to `.4.event_flag` | i32 | The event flag that is set when it is found | 0 in all |

The table also has `start_event_flag`, `end_event_flag`, `battle_event_flag`. All of the game's records have the same there, so I can't say what a change does.

What a `finds` gives has no name yet: the game keeps the item's number and its kind in one number of 16 bits, at offset 36 + 12 for each find, and I leave it as it is. Write it
[by bytes](../../concepts/tbcr-records.md#tables-without-names) as 8 × the item's number + the kind.
