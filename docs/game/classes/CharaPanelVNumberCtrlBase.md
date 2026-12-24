# The number that jumps over a fighter in the menu

`/Script/Project.CharaPanelVNumberCtrlBase`, a kind of `Actor`.

How much was healed, drawn digit by digit. The Blueprint is `BP_CharaPanelVNumberCtrl_C`.

| Function | What it does |
| --- | --- |
| [`BIESetInitializeVNumberAnimation`](#biesetinitializevnumberanimation) | The Blueprint draws a digit. |
| [`BIESetStartFadeOutVNumberAnimation`](#biesetstartfadeoutvnumberanimation) | The Blueprint lets a digit go away. |
| [`DeleteVNumberList`](#deletevnumberlist) | Forgets the digits. |
| [`GetCenterPosition`](#getcenterposition) | Gives where the number must stand to be in the middle. |
| [`GetSignPosition`](#getsignposition) | Gives where the sign stands. |
| [`GetVNumberMode`](#getvnumbermode) | Gives how it moves. |
| [`IsVNumberAnimation`](#isvnumberanimation) | Tells whether it moves. |
| [`SetVNumberMode`](#setvnumbermode) | Sets how it moves. |
| [`SetVNumberValue`](#setvnumbervalue) | Sets the number, up to 7 digits. |
| [`StartFadeOut`](#startfadeout) | Lets it go away. |
| [`StartVNumberAnimation`](#startvnumberanimation) | Lets it jump up. |
| [`StopVNumberAnimation`](#stopvnumberanimation) | Ends that. |

### BIESetInitializeVNumberAnimation

The Blueprint draws a digit.

```lua
BIESetInitializeVNumberAnimation(InIndex: integer, InDataType: integer, InNumber: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | which |
| `InDataType` | integer | digit or sign |
| `InNumber` | integer | the digit |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIESetStartFadeOutVNumberAnimation

The Blueprint lets a digit go away.

```lua
BIESetStartFadeOutVNumberAnimation(InIndex: integer, InDataType: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | which |
| `InDataType` | integer | digit or sign |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### DeleteVNumberList

Forgets the digits.

```lua
DeleteVNumberList() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CharaPanelVNumberCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetCenterPosition

Gives where the number must stand to be in the middle.

```lua
GetCenterPosition() -> Vector2D
```

**Gives** [Vector2D](../engine/values.md#vector2d)

**Called by** 1 function of the game's Blueprints, in `BP_CharaPanelVNumberCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetSignPosition

Gives where the sign stands.

```lua
GetSignPosition() -> Vector2D
```

**Gives** [Vector2D](../engine/values.md#vector2d)

**Called by** 1 function of the game's Blueprints, in `BP_CharaPanelVNumberCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetVNumberMode

Gives how it moves.

```lua
GetVNumberMode() -> integer
```

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_CharaPanelVNumberCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### IsVNumberAnimation

Tells whether it moves.

```lua
IsVNumberAnimation() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CharaPanelVNumberCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetVNumberMode

Sets how it moves.

```lua
SetVNumberMode(InMode: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InMode` | integer | which way |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CharaPanel`.

*Read in its code. From the game's own Blueprints that use it.*

### SetVNumberValue

Sets the number, up to 7 digits.

```lua
SetVNumberValue(InType: integer, InNumber: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InType` | integer | HP or MP |
| `InNumber` | integer | the number |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CharaPanel`.

*Read in its code. From the game's own Blueprints that use it.*

### StartFadeOut

Lets it go away.

```lua
StartFadeOut() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CharaPanelVNumberCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### StartVNumberAnimation

Lets it jump up.

```lua
StartVNumberAnimation(InStartTime: number) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InStartTime` | number | seconds to wait first |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CharaPanelVNumberCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### StopVNumberAnimation

Ends that.

```lua
StopVNumberAnimation() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CharaPanelVNumberCtrl`.

*Read in its code. From the game's own Blueprints that use it.*
