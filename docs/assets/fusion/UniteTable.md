# UniteTable

The numbers of fusion. The part you can change by name is the list of **special fusions**. It is a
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

UniteTable holds 12 tables. Only `special_fusion`, table 4, has field names. The others are changed [by bytes](../../concepts/tbcr-records.md#tables-without-names):

| Table | Records x bytes | What it is |
| --- | --- | --- |
| 0, 5, 6, 7 | 1 x 8, 2 x 16, 3 x 4, 21 x 4 | Accidents: how often, which demon comes out |
| 8, 9 | 32 x 4, 5 x 4 | What a demon costs from the Compendium |
| 10 | 19 x 4 | How a potential counts when skills are handed on |
| 1, 2, 3 | 609 x 4, 30 x 4, 124 x 4 | Which race two races make, and fusions with the Elements. What two demons become is in another asset, `UniteCombineTable`, with the answer for every pair; I haven't checked whether the game asks these three as well |
| 11 | 3 x 4 | Dagda (4), Konohana Sakuya (32) and Marici (207), the demons of the add-ons |

What each number of tables 0 and 5 to 10 does, with its place in the record and an example, is in [the rules of fusion](../../game/rules/fusion.md#what-a-mod-can-do).
