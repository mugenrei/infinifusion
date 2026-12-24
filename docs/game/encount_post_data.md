# Where enemies stand, for the makers

`smtvv.encount_post_data`, the game's `BPL_EncountPostData`.

The makers wrote the places of enemies into files with these. The retail game has no such files.

| Function | What it does |
| --- | --- |
| [`EncountPostDataInitialize`](#encountpostdatainitialize) | Always gives true in the retail game. |
| [`EncountPostDataLoadToArray`](#encountpostdataloadtoarray) | Always gives an empty list in the retail game. |
| [`EncountPostDataSaveArray`](#encountpostdatasavearray) | A help for the makers. It writes nothing in the retail game. |
| [`EventEncountPostDataInitialize`](#eventencountpostdatainitialize) | Always gives true in the retail game. |
| [`EventEncountPostDataLoadToArray`](#eventencountpostdataloadtoarray) | Always gives an empty list in the retail game. |
| [`EventEncountPostDataSaveArray`](#eventencountpostdatasavearray) | A help for the makers. It writes nothing in the retail game. |

### EncountPostDataInitialize

Always gives true in the retail game.

```lua
smtvv.encount_post_data.EncountPostDataInitialize() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### EncountPostDataLoadToArray

Always gives an empty list in the retail game.

```lua
smtvv.encount_post_data.EncountPostDataLoadToArray() -> list of string
```

**Gives** list of string

**Called by** no Blueprint of the game.

*Read in its code.*

### EncountPostDataSaveArray

A help for the makers. It writes nothing in the retail game.

```lua
smtvv.encount_post_data.EncountPostDataSaveArray(Data: list of string) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Data` | list of string | the lines |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### EventEncountPostDataInitialize

Always gives true in the retail game.

```lua
smtvv.encount_post_data.EventEncountPostDataInitialize() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### EventEncountPostDataLoadToArray

Always gives an empty list in the retail game.

```lua
smtvv.encount_post_data.EventEncountPostDataLoadToArray() -> list of string
```

**Gives** list of string

**Called by** no Blueprint of the game.

*Read in its code.*

### EventEncountPostDataSaveArray

A help for the makers. It writes nothing in the retail game.

```lua
smtvv.encount_post_data.EventEncountPostDataSaveArray(Data: list of string) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Data` | list of string | the lines |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*
