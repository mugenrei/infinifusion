# Left from tests of saving

`smtvv.test_save_load`, the game's `BPL_TestSaveLoad`.

| Function | What it does |
| --- | --- |
| [`LoadGamePlatformUI`](#loadgameplatformui) | Always gives false in the retail game. |
| [`LoadTest`](#loadtest) | A help for the makers; it does nothing in the retail game. |
| [`SaveGamePlatformUI`](#savegameplatformui) | Always gives false in the retail game. |
| [`SaveTest`](#savetest) | Saves. A test of the makers. |

### LoadGamePlatformUI

Always gives false in the retail game.

```lua
smtvv.test_save_load.LoadGamePlatformUI() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### LoadTest

A help for the makers; it does nothing in the retail game.

```lua
smtvv.test_save_load.LoadTest(bAttemptToUseUI: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `bAttemptToUseUI` | boolean |  |

**Called by** no Blueprint of the game.

*Read in its code.*

### SaveGamePlatformUI

Always gives false in the retail game.

```lua
smtvv.test_save_load.SaveGamePlatformUI() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### SaveTest

Saves. A test of the makers.

```lua
smtvv.test_save_load.SaveTest(ListIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `ListIndex` | integer | the slot |

**Gives** boolean

> [!WARNING]
> Not tried. It may write over a save.

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*
