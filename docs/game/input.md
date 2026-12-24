# Keyboards

`smtvv.input`, the game's `BPL_Input`.

| Function | What it does |
| --- | --- |
| [`CheckConnect_PsGamepad`](#checkconnect_psgamepad) | Tells whether a controller of a PlayStation is there. |
| [`ConvertButton_ForGamepad`](#convertbutton_forgamepad) | Gives a key back as it is in the retail game. |
| [`GetKeyboardLanguage`](#getkeyboardlanguage) | Tells the language of the player's keyboard, such as `"E_English"`. |
| [`GetKeyName_KeyboardLanguage`](#getkeyname_keyboardlanguage) | Gives what is written on a key of the player's keyboard. |

### CheckConnect_PsGamepad

Tells whether a controller of a PlayStation is there.

```lua
smtvv.input.CheckConnect_PsGamepad(isLog: boolean) -> boolean, outLog: string
```

| Takes | Type | |
| --- | --- | --- |
| `isLog` | boolean | true also gives a text for the makers |

**Gives** boolean, `outLog` (string)

In the game: `CheckConnect_PsGamepad(false)` gave `false, ""` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_KeyConfigDebug_PsGamepadTest`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### ConvertButton_ForGamepad

Gives a key back as it is in the retail game.

```lua
smtvv.input.ConvertButton_ForGamepad(prevKey: Key) -> Key
```

| Takes | Type | |
| --- | --- | --- |
| `prevKey` | [Key](engine/values.md#key) | the key |

**Gives** [Key](engine/values.md#key)

**Called by** no Blueprint of the game.

*Read in its code.*

### GetKeyboardLanguage

Tells the language of the player's keyboard, such as `"E_English"`.

```lua
smtvv.input.GetKeyboardLanguage() -> E_KeyboardLanguage
```

**Gives** [E_KeyboardLanguage](enums.md#e_keyboardlanguage)

In the game: `GetKeyboardLanguage()` gave `"E_English"` on the map and in a battle

**Called by** 10 functions of the game's Blueprints, among them `WB_CharaStatus`, `BP_BtnHelpCtrl2`, `BP_CommonWindowCtrl`, `WB_CategoryWindow`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetKeyName_KeyboardLanguage

Gives what is written on a key of the player's keyboard.

```lua
smtvv.input.GetKeyName_KeyboardLanguage(Key: Key) -> string
```

| Takes | Type | |
| --- | --- | --- |
| `Key` | [Key](engine/values.md#key) | the key |

**Gives** string

**Called by** 1 function of the game's Blueprints, in `WB_KeyboardIcon`.

*Read in its code. From the game's own Blueprints that use it.*
