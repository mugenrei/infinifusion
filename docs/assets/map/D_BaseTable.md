# D_BaseTable

The Abscesses: their battle, how far the red ground reaches, and the Miracles they open. It is a [binary table](../../concepts/tbcr-records.md), so the service is `smtvv.tbcr`.

`"asset": "d_base"`, `"table": "abscesses"` (the full path is `/Game/Blueprints/Gamedata/BinTable/Map/D_BaseTable`)

`entry` is the Abscess's number, 0 to 83.

Another battle in Abscess 1, and red ground of 100 metres:

```json
{ "smtvv.tbcr": [
    { "asset": "d_base", "table": "abscesses", "entry": 1, "set": { "battle_id": 71, "radius": 10000 } } ] }
```

The game reads this table once, when it starts, so a change counts from the next start.

## Fields

| Field | Type | What it does | In the game |
| --- | --- | --- | --- |
| `battle_id` | u16 | Its battle; 0 when it is one of the story | 0 to 2570 |
| `event_battle_id` | u16 | Its battle of the story; 0 none | 0 to 127 |
| `radius` | u16 | How far the red ground reaches, in centimetres | 8000 to 39000 |
| `type` | u16 | 1 in every Abscess | 1 in all |
| `miracles` | u8 x 12 | The Miracles it opens, by number | 0 to 145 |

The table also has `start_event_flag`, `end_event_flag`, `after_event_flag`. All of the game's records have the same there, so I can't say what a change does.

`battle_id` is an entry of [`encount_data` `battles`](../battle/EncountData.md#table-battles), `event_battle_id` one of [`event_encount_data`](../battle/EventEncountData.md), and `miracles` are
[Miracle IDs](../../ids/miracles.md).
