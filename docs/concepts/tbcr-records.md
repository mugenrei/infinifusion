# Binary tables (TBCR)

Demon stats, skills, fusion recipes and demon portraits aren't data tables. They're
Atlus binary tables packed inside an asset (FModel shows them as `MMIAsset`s with a
blob of bytes). Each one holds one or more tables of fixed-size records, and a
record is found by its position, counting from 0.

For the tables people edit most, Infinifusion knows the fields by name:

| `asset` | `table` | What's in it |
| --- | --- | --- |
| `nkm_base` | `base` | One record per demon ID: stats, skills, affinities, talk type |
| `nkm_base` | `enemy` | Enemy versions: stats, EXP, macca, drops |
| `skill_data` | `skills`, `skills_801` | Skills 1-400 and 801-950: power, MP cost, accuracy... |
| `devil_ui_graphics` | `devils` | Portrait, face ID, list sorting |
| `unite` | `special_fusion` | Special fusion recipes |

The full field lists are in
[MOD-FORMAT.md](https://github.com/mugenrei/infinifusion/blob/master/MOD-FORMAT.md#tbcr-records-binary-game-tables).

## Changing a record

```json
{
  "schema_version": 1,
  "asset_type": "tbcr",
  "asset": "skill_data",
  "edits": [
    {
      "id": "skill-1-cost",
      "table": "skills",
      "entry": { "index": 0 },
      "writes": [ { "property": "mp_cost", "value": 2 } ]
    }
  ]
}
```

- `id`: a name for the edit, unique in your mod. The log uses it.
- `entry.index`: which record. For `nkm_base` `base` and `devil_ui_graphics`, the
  index is the demon ID.
- `writes`: only these fields change.

Field names with dots are just names: `stats.magic`, `affinities.fire`,
`learned_skills.3.skill`. Array fields like `skills` take a list, and slots you
leave off the end become 0.

## Adding a record

Leave out `entry` and the edit adds a record at the end of the table. A new record
has to write every field. That's how special fusion recipes are added, see
[Adding a whole new demon](cases/new-demon.md).

## Tables without names

Any record of any TBCR asset can be written by byte offset if you know the layout
(godofknife's 010 Editor templates are great for this):

```json
{ "id": "skill-1-power", "table": 0, "record_size": 196, "entry": { "index": 0 },
  "writes": [ { "offset": 72, "type": "i32", "value": 150 } ] }
```

`asset` is then the full asset path. Types are `u8`, `i8`, `u16`, `i16`, `u32`,
`i32`, `f32` and `bytes`. Prefer named fields when they exist. They're checked
against the real field size, and much easier to read a month later.
