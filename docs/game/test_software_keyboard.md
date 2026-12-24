# Left from a test of the console's keyboard

`smtvv.test_software_keyboard`, the game's `BPL_TestSoftwareKeyboard`.

| Function | What it does |
| --- | --- |
| [`GetText`](#gettext) | Gives what was typed in the test. Empty here. |
| [`IsEndSoftwareKeyboardTest`](#isendsoftwarekeyboardtest) | Always gives true in the retail game. |
| [`SoftwareKeyboardTest`](#softwarekeyboardtest) | Opens the console's keyboard. A test of the makers. |

### GetText

Gives what was typed in the test. Empty here.

```lua
smtvv.test_software_keyboard.GetText() -> text
```

**Gives** text

In the game: `GetText()` gave `""` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### IsEndSoftwareKeyboardTest

Always gives true in the retail game.

```lua
smtvv.test_software_keyboard.IsEndSoftwareKeyboardTest() -> boolean
```

**Gives** boolean

In the game: `IsEndSoftwareKeyboardTest()` gave `true` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code.*

### SoftwareKeyboardTest

Opens the console's keyboard. A test of the makers.

```lua
smtvv.test_software_keyboard.SoftwareKeyboardTest()
```

**Called by** no Blueprint of the game.

*Read in its code.*
