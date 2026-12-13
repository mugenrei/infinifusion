# DevilUIGraphicsTable

The picture and the list order of a demon: its portrait, its face number, and where it sits in sorted lists. A new demon needs a record here, or it has no portrait.

DevilUIGraphicsTable is one of the game's binary tables (TBCR), so you patch it with `"asset_type": "tbcr"`. See [Binary tables (TBCR)](concepts/tbcr-records.md) for how those patches work in general.

Asset: `/Game/Blueprints/Gamedata/BinTable/UIGraphcis/DevilUIGraphicsTable.DevilUIGraphicsTable` (yes, the folder is spelled `UIGraphcis`)  
Alias: `devil_ui_graphics`  
Table: `devils` (44 bytes per record)

## Picking a record

There is one record for every demon ID, 1201 in total (0 to 1200). `entry.index` is the demon ID. Zani is `"entry": { "index": 1003 }`. You can use `{"$id": "<label>"}` here too, see [New entries with $id](concepts/new-entries.md). Demon IDs are listed on [Demon IDs](ids/demons.md).

## Fields

| Field | Type | What it does | Values |
| --- | --- | --- | --- |
| `face_id` | i32 | Number of the face graphic of the demon | 0 to 499 in the base game. 0 is used by 393 records, almost all of them unused slots from 500 up, like 1000 and 1003. Most demons use their own ID. Variants share the face of the main demon: the Ishtar variants (455 to 461) all use 25, Aogami Type-1 to 7 all use 389. What a face number draws on screen: not confirmed |
| `portrait` | text, up to 31 characters | Name of the portrait texture | The name of a texture in `/Game/Design/UI/CharaIcon/Textures/`, like `dev059` for Pixie. Unused slots hold `0`. Printable ASCII only |
| `sort_id` | i32 | Order key of the demon in lists | In the base game it is always the demon ID, in all 1201 records |
| `name_sort_id` | i32 | Order key for sorting by name | In the base game every demon has a different number from 1 to 1201. The new-demon slots from 1000 up have 1029 up to 1201 |

About `portrait`:

- Base demons use `dev` and three digits (`dev001`, `dev059`). Variants of a demon reuse the main demon's picture. Saki Mitama and its copies all use `dev163`, and Lucifer's record uses `dev385`.
- My mods use `dev1003` and `dev1000`. A new demon's texture goes in your pak at `/Game/Design/UI/CharaIcon/Textures/<name>`, and the text here is that file name without the path. Making the texture is in my new demon guide.

About the sort numbers:

- `sort_id` and `name_sort_id` are order keys. I haven't checked which game screen uses which of them, so I won't say more than that. Leave them alone if you don't care where the demon lands.
- When the game loads the table, it replaces `name_sort_id` with the value from the language's own sort table if that has a row with the same `sort_id`. For the languages that have one, your `name_sort_id` may be overwritten. See [Languages](concepts/languages.md).

## Examples

The Zanni mod's portrait record, as it is in the mod:

```json
{
  "schema_version": 1,
  "asset_type": "tbcr",
  "asset": "devil_ui_graphics",
  "edits": [
    {
      "id": "zanni-ui-graphics",
      "table": "devils",
      "entry": { "index": 1003 },
      "writes": [
        { "property": "face_id", "value": 499 },
        { "property": "portrait", "value": "dev1003" },
        { "property": "name_sort_id", "value": 1029 }
      ]
    }
  ]
}
```

The Morrigan mod does the same for demon 1000, and also sets `sort_id`:

```json
{
  "schema_version": 1,
  "asset_type": "tbcr",
  "asset": "devil_ui_graphics",
  "edits": [
    {
      "id": "morrigan-ui-graphics",
      "table": "devils",
      "entry": { "index": 1000 },
      "writes": [
        { "property": "face_id", "value": 499 },
        { "property": "portrait", "value": "dev1000" },
        { "property": "sort_id", "value": 499 }
      ]
    }
  ]
}
```

Both of them use face 499. That's the last face number of the base game, and in the base data it belongs to an unused slot (demon 499, a level 1 placeholder). I haven't confirmed what the number draws, so check it in the game when you pick one.

Give an existing demon another portrait. This uses Pixie's record (59) and a texture called `dev059_alt` from your pak:

```json
{
  "schema_version": 1,
  "asset_type": "tbcr",
  "asset": "devil_ui_graphics",
  "edits": [
    {
      "id": "pixie-new-portrait",
      "table": "devils",
      "entry": { "index": 59 },
      "writes": [
        { "property": "portrait", "value": "dev059_alt" }
      ]
    }
  ]
}
```

A new demon needs more than this record, and the full walkthrough is in [Adding a whole new demon](cases/new-demon.md).

See also: [Binary tables (TBCR)](concepts/tbcr-records.md), [DevilAssetTable](assets/demons/DevilAssetTable.md), [Demon IDs](ids/demons.md).
