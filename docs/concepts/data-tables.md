# Data tables

A data table is a list of rows, each with a name and the same set of fields.
Most of SMT V's tweakable data outside the binary tables lives in these:
cameras, Demon Haunt settings, asset links. In FModel they show up as
`DataTable` assets.

```json
{
  "schema_version": 1,
  "asset_type": "data_table",
  "table": "/Game/Blueprints/Map/Garden/Tables/GardenDevilParamTable.GardenDevilParamTable",
  "row_struct": "/Script/Project.GardenDevilInfo_Truncated",
  "rows": [
    { "row": "0225_ネコショウグン", "fields": { "DevilScale": 1 } }
  ]
}
```

- `table`: the table's full path.
- `row_struct`: optional, but I always add it. If the table ever uses a different
  struct, the patch is refused instead of writing into the wrong layout.
- `rows`: one entry per row you touch.

## A row

- `row`: the row name, exactly as FModel shows it.
- `fields`: the fields you set. Fields you leave out keep their value.
- `from`: optional. Start the row as a copy of another row, then apply `fields`.
  Good for a new row that's mostly like an existing one.

If the row exists, it's updated. If it doesn't, it's added, and the log lists
`added rows: ...`. Check that list. A typo in a row name shows up there as a new
row you didn't mean to add.

To delete a row:

```json
{ "row": "OldRow", "op": "remove" }
```

## Field values

- Numbers and true/false are plain JSON.
- Structs are objects: `{ "X": 1, "Y": 2, "Z": 3 }`. Always give the whole struct.
  A key like `pos.Z` isn't allowed in tables.
- Links to other assets: `{ "$type": "soft_object", "value": "/Game/...Path.Name" }`,
  or `null` to clear.
- Text: `{ "$type": "text", "value": "..." }`, or per language, see [Languages](concepts/languages.md).

All the `$type` forms are listed in
[MOD-FORMAT.md](https://github.com/mugenrei/infinifusion/blob/master/MOD-FORMAT.md#values).

## Field names with long tails

Tables made in the Blueprint editor have field names like
`MsgAsset_2_BE129CF040410E30C604E1A9FAB1549C`. The tail is part of the name.
Copy the whole thing.
