# Typing the name

`/Script/Project.SingleKeyboardAsyncFunction`, a kind of `BlueprintAsyncActionBase`.

The window in which the player types their name at the start of a new game.

| Function | What it does |
| --- | --- |
| [`CallSingleKeyboard`](#callsinglekeyboard) | Opens the system's keyboard for it. |
| [`CheckFontUnsupportedCharacter`](#checkfontunsupportedcharacter) | Takes out the letters the game's fonts do not have. |
| [`CheckNameEntryText`](#checknameentrytext) | Takes out what cannot be in a name. |
| [`GetFamilyNameFirst`](#getfamilynamefirst) | Tells whether the family name comes first in this language. |
| [`GetNameEntryMaxLength`](#getnameentrymaxlength) | Tells how long a name can be: 4 letters where the family name comes first, else 8. |
| [`GetPlayerDataName`](#getplayerdataname) | Gives a name. |
| [`GetVirtualKeyboardIntervalTime`](#getvirtualkeyboardintervaltime) | Gives how long to wait before it can open again. |
| [`PlatformIsSupportedVirtualKeyboard`](#platformissupportedvirtualkeyboard) | Tells whether the system has a keyboard on the screen, such as the Steam Deck. |
| [`SetPlayerName`](#setplayername) | Takes a name over. |

### CallSingleKeyboard

Opens the system's keyboard for it.

```lua
CallSingleKeyboard(TextSet: SingleKeyboardTextSet, FontFamilyData: EnableCheckFontData, IsFirst: boolean) -> SingleKeyboardAsyncFunction
```

| Takes | Type | |
| --- | --- | --- |
| `TextSet` | [SingleKeyboardTextSet](../structs.md#singlekeyboardtextset) | the texts around it |
| `FontFamilyData` | [EnableCheckFontData](../structs.md#enablecheckfontdata) | the fonts to check |
| `IsFirst` | boolean | true for the first of the two names |

**Gives** SingleKeyboardAsyncFunction

**Called by** 1 function of the game's Blueprints, in `BP_NameEntry`.

*Read in its code. From the game's own Blueprints that use it.*

### CheckFontUnsupportedCharacter

Takes out the letters the game's fonts do not have.

```lua
CheckFontUnsupportedCharacter(InStr: string, FontFamilyData: EnableCheckFontData) -> string
```

| Takes | Type | |
| --- | --- | --- |
| `InStr` | string | the text |
| `FontFamilyData` | [EnableCheckFontData](../structs.md#enablecheckfontdata) | the fonts to check |

**Gives** what is left

**Called by** 1 function of the game's Blueprints, in `WB_NameEntry`.

*Read in its code. From the game's own Blueprints that use it.*

### CheckNameEntryText

Takes out what cannot be in a name.

```lua
CheckNameEntryText(InputStr: string, FontFamilyData: EnableCheckFontData) -> string
```

| Takes | Type | |
| --- | --- | --- |
| `InputStr` | string | the text |
| `FontFamilyData` | [EnableCheckFontData](../structs.md#enablecheckfontdata) | the fonts to check |

**Gives** what is left

**Called by** 1 function of the game's Blueprints, in `WB_NameEntry`.

*Read in its code. From the game's own Blueprints that use it.*

### GetFamilyNameFirst

Tells whether the family name comes first in this language.

```lua
GetFamilyNameFirst() -> boolean
```

**Gives** boolean

**Called by** 2 functions of the game's Blueprints, in `BP_NameEntry`, `WB_NameEntry`.

*Read in its code. From the game's own Blueprints that use it.*

### GetNameEntryMaxLength

Tells how long a name can be: 4 letters where the family name comes first, else 8.

```lua
GetNameEntryMaxLength() -> integer
```

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `WB_NameEntry`.

*Read in its code. From the game's own Blueprints that use it.*

### GetPlayerDataName

Gives a name.

```lua
GetPlayerDataName(bFirstInput: boolean) -> string
```

| Takes | Type | |
| --- | --- | --- |
| `bFirstInput` | boolean | true for the first of the two names |

**Gives** string

**Called by** 1 function of the game's Blueprints, in `WB_NameEntry`.

*Read in its code. From the game's own Blueprints that use it.*

### GetVirtualKeyboardIntervalTime

Gives how long to wait before it can open again.

```lua
GetVirtualKeyboardIntervalTime() -> number
```

**Gives** number

**Called by** 1 function of the game's Blueprints, in `BP_NameEntry`.

*From the game's own Blueprints that use it.*

### PlatformIsSupportedVirtualKeyboard

Tells whether the system has a keyboard on the screen, such as the Steam Deck.

```lua
PlatformIsSupportedVirtualKeyboard() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_NameEntry`.

*Read in its code. From the game's own Blueprints that use it.*

### SetPlayerName

Takes a name over.

```lua
SetPlayerName(Input: text, bFirstInput: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `Input` | text | the name |
| `bFirstInput` | boolean | true for the first of the two names |

**Called by** 1 function of the game's Blueprints, in `WB_NameEntry`.

*Read in its code. From the game's own Blueprints that use it.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `Completed` | function | called with the name that was written | `BP_NameEntry` |
