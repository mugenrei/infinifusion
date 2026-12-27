# Data tables

A data table is a list of rows. Each row has a name, and all rows have the same fields. Cameras, Demon Haunt settings
and the links from demons to their models are in tables like this. FModel shows them as `DataTable`.

```json
{ "unreal.data_table": [
    { "asset": "/Game/Blueprints/Map/Garden/Tables/GardenDevilParamTable",
      "row": "0225_ネコショウグン",
      "set": { "DevilScale": 1 } } ] }
```

- `asset` is the table's path.
- `row` is the row's name, as FModel shows it.
- `set` has the fields to change. All the others keep their value.

If the table has no row with that name, a **new** one is made. That is useful when you want it, and a surprise when the
name has a typo. The log lists new rows as `added rows: ...`.

## Four things you can do

**Change a row**, only if it is what you think it is:

```json
{ "unreal.data_table": [
    { "asset": "/Game/Blueprints/Map/Garden/Tables/GardenDevilParamTable",
      "row": "0225_ネコショウグン",
      "expect": { "DevilID": 225 },
      "set": { "DevilScale": 1 } } ] }
```

**Make a new row as a copy** of another. `set` changes what is different:

```json
{ "unreal.data_table": [
    { "asset": "/Game/Blueprints/Camp/Status/StatusCameraSetUpTable",
      "row": "Dev1042_C",
      "from": "Dev027_C",
      "set": { "DevilID": 1042 } } ] }
```

`from` can also find the row by what is in it: `"from": { "where": { "DevilID": 27 } }`.

**Make a new row from nothing.** Leave out `from`, and fields you don't set get the table's default values.

**Remove a row**:

```json
{ "unreal.data_table": [
    { "asset": "/Game/Blueprints/Camp/Status/StatusCameraSetUpTable",
      "row": "Dev1042_C",
      "remove": true } ] }
```

## Values

| The field is | Write |
| --- | --- |
| A number, true or false | `95`, `0.98`, `true` |
| A name or an enum value | `"NoCollision"`, `"E_STAND"` |
| Text | `"Mash"`, or [one per language](languages.md) |
| A link to an asset | Its full path: `"/Game/Path/Thing.Thing"`, and `null` for none |
| A struct, such as a position | `{ "X": 1, "Y": 2, "Z": 3 }`. Leave out what should stay. |
| A list | `[1, 2, 3]`, always the whole list |

Every kind of value: [the reference](../REFERENCE.md#values).

## Field names

A table made in the Blueprint editor has fields with a long tail, like
`MsgAsset_2_BE129CF040410E30C604E1A9FAB1549C`. Write only the part before it: `MsgAsset`. The long name works too.

## When it shows

The change goes in each time the game loads the table. Some tables are loaded every time you open a screen, others once
when the game starts. See [when a change shows](manifest.md#when-a-change-shows).

All fields and rules: [unreal.data_table](../DATATABLE-SERVICES.md).
