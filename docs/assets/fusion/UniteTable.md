# UniteTable

All the rules of fusion live here: which race fuses with which, the special recipes, the accident chances. The part you can change by name is the list of **special fusion recipes**. That's how my Zanni and Morrigan mods get their recipes.

UniteTable is one of the game's binary tables (TBCR), so you patch it with `"asset_type": "tbcr"`. See [Binary tables (TBCR)](concepts/tbcr-records.md) for how those patches work in general.

Asset: `/Game/Blueprints/Gamedata/BinTable/Unite/UniteTable.UniteTable`  
Alias: `unite`  
Table you can write by name: `special_fusion` (12 bytes per record)

## special_fusion

The base game has 62 special recipes. A recipe is some demons (2 to 4) that fuse into one result. Each record is:

| Field | Type | What it does | Values |
| --- | --- | --- | --- |
| `sort_id` | u16 | The order of the recipe | The base recipes are 0 to 61, one each, in order. Use `{"$id": "<label>"}` to get a free one (62 and up) |
| `ingredients` | u16, 1 to 4 values | The demons that go in | Demon IDs, see [Demon IDs](ids/demons.md). Slots you leave off the end become 0 (empty) |
| `result_id` | u16 | The demon that comes out | A demon ID |

Ingredients and result are the numbers of demon records in `NKMBaseTable`, the same number as `entry.index` for `nkm_base`. In the base data every recipe has 2, 3 or 4 ingredients, filled from the first slot.

### Picking a record

To change a recipe, use `entry.index`. It counts from 0, and in the base data the index is the same as `sort_id`. To add a recipe, leave `entry` out. The edit is added at the end, and **an added record must write all three fields**.

### Real recipes

From the base game (index, ingredients, result):

| `sort_id` | `ingredients` | `result_id` |
| --- | --- | --- |
| 0 | Chernobog (182), Isis (193), Anubis (120) | Khonsu (7) |
| 11 | Pixie (59), Angel (259) | High Pixie (56) |
| 28 | Raphael (245), Throne (254) | Gabriel (243) |
| 52 | Lilith (391), Agrat (392), Eisheth (394), Naamah (393) | Samael (118) |

And the two recipes my mods add:

| Mod | `ingredients` | `result_id` |
| --- | --- | --- |
| Zanni | Pixie (59), Mandrake (45) | Zani (1003) |
| Morrigan | Cleopatra (295), Succubus (65), Lilim (67) | Morrigan (1000) |

The ingredient order doesn't have to be sorted. Mine aren't.

### Example

Add a recipe, the way the Zanni mod does it:

```json
{
  "schema_version": 1,
  "asset_type": "tbcr",
  "asset": "unite",
  "edits": [
    {
      "id": "zanni-special-recipe",
      "table": "special_fusion",
      "writes": [
        { "property": "sort_id", "value": { "$id": "recipe" } },
        { "property": "ingredients", "value": [59, 45] },
        { "property": "result_id", "value": 1003 }
      ]
    }
  ]
}
```

`$id` picks a free `sort_id` so your recipe doesn't collide with another mod's. See [New entries with $id](concepts/new-entries.md). You can write a plain number too. If two mods add the same one, the log names both.

Change a base recipe. This makes High Pixie come from Pixie and Silky instead of Pixie and Angel (index 11):

```json
{
  "schema_version": 1,
  "asset_type": "tbcr",
  "asset": "unite",
  "edits": [
    {
      "id": "high-pixie-recipe",
      "table": "special_fusion",
      "entry": { "index": 11 },
      "writes": [
        { "property": "ingredients", "value": [59, 53] }
      ]
    }
  ]
}
```

That replaces the Pixie + Angel recipe. It doesn't add one. If you want both, add a new record instead. The slots you leave off (the third and fourth) become empty.

A recipe is only half of a new demon. The demon needs its own record in the other tables too. See [Adding a whole new demon](cases/new-demon.md).

## The other tables in the asset

UniteTable holds 12 tables. Only `special_fusion` has field names, so the rest are only reachable by byte offset (see [Tables without names](concepts/tbcr-records.md#tables-without-names)). This is what I know about them. The record counts and sizes come from the original asset. The meaning comes from the game's own struct names, and I haven't checked each layout against the game, so treat it as a map and not a spec:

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

See also: [Binary tables (TBCR)](concepts/tbcr-records.md), [New entries with $id](concepts/new-entries.md), [Adding a whole new demon](cases/new-demon.md), [Demon IDs](ids/demons.md).
