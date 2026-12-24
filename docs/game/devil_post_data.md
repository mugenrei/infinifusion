# Room for demons, for the makers

`smtvv.devil_post_data`, the game's `BPL_DevilPostData`.

The makers wrote how much room a demon needs into files with these. The retail game has no such files; see [`devil_asset_table`](devil_asset_table.md).

| Function | What it does |
| --- | --- |
| [`DevilPostDataInitialize`](#devilpostdatainitialize) | Always gives true in the retail game. |
| [`DevilPostDataLoadToArray`](#devilpostdataloadtoarray) | Always gives an empty list in the retail game. |
| [`DevilPostDataSaveArray`](#devilpostdatasavearray) | A help for the makers. It writes nothing in the retail game. |

### DevilPostDataInitialize

Always gives true in the retail game.

```lua
smtvv.devil_post_data.DevilPostDataInitialize() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### DevilPostDataLoadToArray

Always gives an empty list in the retail game.

```lua
smtvv.devil_post_data.DevilPostDataLoadToArray() -> list of string
```

**Gives** list of string

**Called by** no Blueprint of the game.

*Read in its code.*

### DevilPostDataSaveArray

A help for the makers. It writes nothing in the retail game.

```lua
smtvv.devil_post_data.DevilPostDataSaveArray(Data: list of string) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Data` | list of string | the lines |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*
