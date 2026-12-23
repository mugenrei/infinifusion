# UniteTable

The rules of fusion. The part you can change by name is the list of **special fusions**. It is a
[binary table](../../concepts/tbcr-records.md), so the service is `smtvv.tbcr`.

`"asset": "unite"`, `"table": "special_fusion"` (the full path is `/Game/Blueprints/Gamedata/BinTable/Unite/UniteTable`)

## Add a recipe

```json
{ "smtvv.tbcr": [
    { "asset": "unite", "table": "special_fusion", "id": "my-recipe",
      "set": { "sort_id": { "$id": "recipe" }, "ingredients": [59, 158], "result_id": 1042 } } ] }
```

A new record has an `id`, which is a name of your own, and no `entry`. It writes all three fields:

| Field | What it is |
| --- | --- |
| `sort_id` | The recipe's number in the list. No two recipes may have the same, so let [`$id`](../../concepts/new-entries.md) find a free one |
| `ingredients` | 2 to 4 [demon IDs](../../ids/demons.md) |
| `result_id` | The demon ID that comes out |

## Change a recipe

`entry` is the recipe's position. The game has 62, numbered 0 to 61. [Special fusion IDs](../../ids/special-fusions.md) has them all.

High Pixie from Pixie and Silky instead of Pixie and Angel:

```json
{ "smtvv.tbcr": [
    { "asset": "unite", "table": "special_fusion", "entry": 11,
      "expect": { "result_id": 56 },
      "set": { "ingredients": [59, 53] } } ] }
```

This replaces the old recipe. If you want both, add a new one.

The places you leave off the end become empty, so a recipe of four can become one of two.

## The other tables in the asset

UniteTable holds 12 tables. Only `special_fusion` has field names, so the rest can only be changed [by bytes](../../concepts/tbcr-records.md#tables-without-names). This is what I know about them. The record counts and sizes come from the original asset. The meaning comes from the game's own struct names, and I haven't checked each layout against the game, so treat it as a map and not a spec:

| Table | Records x bytes | What it is |
| --- | --- | --- |
| 0 | 1 x 8 | General fusion settings (`unitePlus`, accident demon, accident level range) |
| 1 | 609 x 4 | The normal fusion chart: group, group, resulting group |
| 2 | 30 x 4 | Spirit (elemental) fusion, "born" table: group, group, spirit |
| 3 | 124 x 4 | Spirit fusion: group, spirit, rank |
| 4 | 62 x 12 | **Special recipes, the `special_fusion` table** |
| 5 | 2 x 16 | Accident chances by moon phase (normal moon, full moon, three new-moon values, then the chance of a miss result and of an accident result) |
| 6 | 3 x 4 | Demon IDs for accidents: Hare of Inaba (381), Kinmamon (385), Amabie (387) |
| 7 | 21 x 4 | Accident table: added level and a rate |
| 8 | 32 x 4 | Numbers for the fusion bible (Compendium) |
| 9 | 5 x 4 | More fusion bible numbers |
| 10 | 19 x 4 | Skill inheritance affinity values: a class value and a rate |
| 11 | 3 x 4 | DLC demon list, three demon IDs: Dagda (4), Konohana Sakuya (32), Marici (207) |

Table 4 is the only one where I verified the layout: 62 records of 12 bytes, `sort_id` 0 to 61 in order, and the same fields as the three above.
