# unreal.data_table

Many game settings live in Unreal `UDataTable` assets: a table of named rows,
each row a struct. `unreal.data_table` changes rows: fields of a row, a new row,
a copy of a row under a new name, or a removed row. A definition is registered at
once and applied each time the game loads the table, just before the game
finishes loading it. The same service runs on Windows and Switch. Its fields are
listed in the [reference](REFERENCE.md#unrealdata_table).

## The example in each form

The camera's field of view, only while the row holds the game's 65:

```json
{ "unreal.data_table": [
    { "asset": "/Game/Blueprints/Character/Base/PlayerCameraInitParamTbl",
      "row": "NewRow_", "expect": { "Camera_FOV": 65 }, "set": { "Camera_FOV": 95 } } ] }
```

```lua
unreal.data_table { asset = "/Game/Blueprints/Character/Base/PlayerCameraInitParamTbl",
                    row = "NewRow_", expect = { Camera_FOV = 65 }, set = { Camera_FOV = 95 } }
```

```cpp
mod.define("unreal.data_table",
    sdk::object({{"asset", "/Game/Blueprints/Character/Base/PlayerCameraInitParamTbl"},
                 {"row", "NewRow_"},
                 {"expect", sdk::object({{"Camera_FOV", 65}})},
                 {"set", sdk::object({{"Camera_FOV", 95}})}}));
```

`Camera_FOV` is the authored name of the field
`Camera_FOV_12_706467AF40ACBCF117A47CBACC9E162F`; either works
([Names](REFERENCE.md#names)). One table, four kinds of change:

```json
{ "unreal.data_table": [
    { "asset": "/Game/MyMod/Parameters", "row_struct": "/Script/Project.MyRowStruct",
      "row": "New", "set": { "Cost": 20, "Position": { "X": 1, "Y": 2, "Z": 3 },
                             "Model": { "$type": "soft_object", "value": "/Game/MyMod/Model.Model" } } },
    { "asset": "/Game/MyMod/Parameters", "row": "Copy", "from": "Existing", "set": { "Cost": 5 } },
    { "asset": "/Game/MyMod/Parameters", "row": "Cheap", "expect": { "Cost": 80 }, "set": { "Cost": 50 } },
    { "asset": "/Game/MyMod/Parameters", "row": "Obsolete", "remove": true } ] }
```

- Without `remove` or `from`, the row is changed if the table has it, and added
  from the struct's default values if not.
- `from` copies another row as loaded from the asset, then applies `set`. The
  source row must exist.
- `expect` checks the row as loaded, before any change: the row must exist and
  hold those values, or it is left as the game has it.
- `remove` deletes the row and succeeds if it is already gone. It takes no `from`
  or `set`.

## Where a row goes

Most tables are asked for a row by its name, so its place does not matter. Some are
read in order: the commands of an event script, or a list a menu shows. A new row
goes to the end. `before` or `after` puts it beside another row, and moves a row that is there:

```lua
unreal.data_table { asset = "/Game/MyMod/Parameters", row = "Second", after = "First", set = { Cost = 5 } }
unreal.data_table { asset = "/Game/MyMod/Parameters", row = "Third", after = "Second", set = { Cost = 6 } }
```

- The row it names can be one of the table or another mod's. If it is not there, was
  refused or is removed, this row is refused too; one that is in the table keeps its place.
- Several rows at one place stand in the order of their names, whichever mod they are
  from. What goes `after` one of them stays with it.
- The rows that move are taken out and put back by the engine's own functions, with the
  values they had, and the order is read back.

## Values

Each field takes a value of the [value model](REFERENCE.md#values). The game
checks every value with its own reflection before anything is written: struct
members, number widths, and that every hard reference resolves. Unreal creates,
copies and destroys the row values; Infinifusion never builds managed strings,
text or containers by hand. A struct value names its members by their own or
their authored names; a fixed-size array needs exactly its declared element
count.

## Ownership

- Ownership is per row and per top-level field. Members inside one field (a
  struct, an array) belong to that field as one value.
- Row and field names that differ only in ASCII case, and a field's exact and
  authored names, are the same row or field.
- When two mods set the same field, the usual priority rules pick one, even if
  the values are equal (the other is `Shadowed`, without an error); removing the
  winner reveals the next
  ([Ownership and conflicts](REFERENCE.md#ownership-and-conflicts)).
- Row names are FNames: not `None`, and without `/ \ : . " ' [ ]` or control
  characters.

## Publication and results

When the game loads a table with definitions, Infinifusion:

1. Copies the original rows it will touch, and the `from` sources.
2. Imports and checks every value, guard and expectation. A row whose field or
   value the row struct does not take, or whose `expect` fails, is refused alone
   and logged; the other rows go on.
3. Only then writes the rows, using the engine's own add and remove row
   functions, and reads every row back to confirm.

`table_state(asset, &state)` (native) returns the latest publication of a table:

| `IF_TableState` field | Meaning |
| --- | --- |
| `state` | `IF_TABLE_APPLIED`, `IF_TABLE_REJECTED`, `IF_TABLE_OUTCOME_UNKNOWN` (or `IF_TABLE_WAITING`) |
| `error`, `message` | Why it was rejected, or what was published and which rows were refused |
| `application` | Increases with each publication |
| `updated_rows`, `added_rows`, `removed_rows`, `imported_fields` | Counts from that publication |

It returns `IF_NOT_FOUND` if the table has not been published since start. A
rejection before writing leaves the table exactly as loaded. If a failure happens
after writing started, the state is `IF_TABLE_OUTCOME_UNKNOWN` and that table
object is not touched again until a new copy of it is loaded.

## Limits

- The definition applies when the game loads the table. Tables already loaded,
  and data the game copied out of them, are not rebuilt on reload. Restart or
  load the table again.
- Withdrawing a definition removes it from later loads; it does not restore a
  table already in memory.
- Adding a row does not make every game system use it. Some systems only read
  rows they already know.
- Publication is not an atomic transaction. The engine's add-row function
  removes an existing row before adding its replacement.
- Only tables of class `UDataTable`, or subclasses that keep its loading
  behaviour, are supported.
