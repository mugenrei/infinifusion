# One panel of a demon

`/Script/Project.CharaPanelBase`, a kind of `Actor`.

A single panel with a face, HP, MP, ailments and signs, as the battle, the menu, the World of Shadows and the Leyline Founts show it. The Blueprint is `BP_CharaPanel_C`. The windows around it are [`BattleCharaPanelCtrlBase`](BattleCharaPanelCtrlBase.md), [`CampCharaPanelCtrlBase`](CampCharaPanelCtrlBase.md) and [`UniteCharaPanelCtrlBase`](UniteCharaPanelCtrlBase.md).

A panel only shows numbers. To change somebody's HP, use [`smtvv.party_data`](../party_data.md).

The numbers of `SetParameter` and `GetParameter`: 0 HP, 1 MP, 2 level, 3 the most HP, 4 the most MP, 5 the demon (-1 for an empty panel), 7 the ailment. `GetParameter` also has 6 and 8: HP and MP, never above the most.

| Function | What it does |
| --- | --- |
| [`BIECalcGaugeAlpha`](#biecalcgaugealpha) | The Blueprint works out the blinking. |
| [`BIEPAnimeIsPanelFadeIn`](#biepanimeispanelfadein) | The Blueprint answers whether the panel is coming in. |
| [`BIEPAnimeIsPanelFadeOut`](#biepanimeispanelfadeout) | The Blueprint answers whether it is going away. |
| [`BIEPAnimeSetEmptyPanelFadeIn`](#biepanimesetemptypanelfadein) | The Blueprint lets an empty panel come in. |
| [`BIEPAnimeSetPanelFadeOut`](#biepanimesetpanelfadeout) | The Blueprint lets the panel go away. |
| [`BIEPAnimeSetSummonPanelFadeIn`](#biepanimesetsummonpanelfadein) | The Blueprint lets the panel of a summoned demon come in. |
| [`BIEResetSupportIcon`](#bieresetsupporticon) | The Blueprint takes a sign away. |
| [`BIESetActorMovePosition`](#biesetactormoveposition) | The Blueprint puts the panel where it moved to. |
| [`BIESetRecoveryAnimation`](#biesetrecoveryanimation) | The Blueprint shows the light of a healing. |
| [`BIESetSupportIcon`](#biesetsupporticon) | The Blueprint shows a sign. |
| [`CalcActorMoveProc`](#calcactormoveproc) | Moves the panel one step, to the left or back. |
| [`CalcAdjustParam`](#calcadjustparam) | Moves a bar one step. |
| [`CalcParameter`](#calcparameter) | Sets a number of the panel and shows it. |
| [`DeleteCharaPanel`](#deletecharapanel) | Empties the panel's lists when it goes away. |
| [`ForceFinishedAdjustParam`](#forcefinishedadjustparam) | Ends the counting of a bar at once. |
| [`GetActorMoveMode`](#getactormovemode) | Tells how the panel moves. |
| [`GetActorMovePosition`](#getactormoveposition) | Gives how far it has moved. |
| [`GetAdjustParam`](#getadjustparam) | Gives what a moving bar shows now. |
| [`GetAdjustParamType`](#getadjustparamtype) | Tells whether a bar goes down. |
| [`GetBadstatusParameter`](#getbadstatusparameter) | Gives the ailment the panel shows. |
| [`GetGaugeAlpha`](#getgaugealpha) | Gives how strongly a bar blinks now. |
| [`GetGaugeRatio`](#getgaugeratio) | Divides two numbers, for a bar. |
| [`GetNumberCountAnimationPosition`](#getnumbercountanimationposition) | Gives where that number is on the panel. |
| [`GetParameter`](#getparameter) | Gives a number of the panel. |
| [`GetParameterText`](#getparametertext) | Gives a text of the panel. |
| [`IsAdjustParam`](#isadjustparam) | Tells whether a bar is moving. |
| [`IsPanelRecoveryAnimation`](#ispanelrecoveryanimation) | Tells whether it is shown. |
| [`LoadCharaPanelIcon`](#loadcharapanelicon) | Loads the picture of a face. |
| [`ResetActorMoveMode`](#resetactormovemode) | Ends that. |
| [`ResetBadstatusParameter`](#resetbadstatusparameter) | Takes the noted ailment away. |
| [`ResetSupportParameter`](#resetsupportparameter) | Takes a sign away. |
| [`SetActorMoveMode`](#setactormovemode) | Starts to move the panel. |
| [`SetBadstatusParameter`](#setbadstatusparameter) | Notes an ailment for the panel. |
| [`SetGaugeAlphaAnimation`](#setgaugealphaanimation) | Lets a bar blink or not. |
| [`SetNextPAnimeStack`](#setnextpanimestack) | Starts the next one of the queue. |
| [`SetPAnimeStack`](#setpanimestack) | Queues an animation of the panel, three at most. |
| [`SetParameter`](#setparameter) | Sets a number of the panel. |
| [`SetParameterText`](#setparametertext) | Writes a text of the panel. |
| [`SetSupportParameter`](#setsupportparameter) | Notes a sign for a raised or lowered value, a charge or a shield. |
| [`StartNumberCountAnimation`](#startnumbercountanimation) | Shows a number that jumps from the panel: healing or damage. |
| [`StartPanelRecoveryAnimation`](#startpanelrecoveryanimation) | Shows the light of a healing. |
| [`StopPanelRecoveryAnimation`](#stoppanelrecoveryanimation) | Ends that. |

### BIECalcGaugeAlpha

The Blueprint works out the blinking.

```lua
BIECalcGaugeAlpha()
```

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIEPAnimeIsPanelFadeIn

The Blueprint answers whether the panel is coming in.

```lua
BIEPAnimeIsPanelFadeIn()
```

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIEPAnimeIsPanelFadeOut

The Blueprint answers whether it is going away.

```lua
BIEPAnimeIsPanelFadeOut()
```

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIEPAnimeSetEmptyPanelFadeIn

The Blueprint lets an empty panel come in.

```lua
BIEPAnimeSetEmptyPanelFadeIn()
```

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIEPAnimeSetPanelFadeOut

The Blueprint lets the panel go away.

```lua
BIEPAnimeSetPanelFadeOut()
```

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIEPAnimeSetSummonPanelFadeIn

The Blueprint lets the panel of a summoned demon come in.

```lua
BIEPAnimeSetSummonPanelFadeIn()
```

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIEResetSupportIcon

The Blueprint takes a sign away.

```lua
BIEResetSupportIcon(argSupportType: E_CHARAPANEL_SUPPORTICON_TYPE)
```

| Takes | Type | |
| --- | --- | --- |
| `argSupportType` | [E_CHARAPANEL_SUPPORTICON_TYPE](../enums.md#e_charapanel_supporticon_type) | the sign |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIESetActorMovePosition

The Blueprint puts the panel where it moved to.

```lua
BIESetActorMovePosition()
```

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIESetRecoveryAnimation

The Blueprint shows the light of a healing.

```lua
BIESetRecoveryAnimation()
```

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIESetSupportIcon

The Blueprint shows a sign.

```lua
BIESetSupportIcon(argSupportType: E_CHARAPANEL_SUPPORTICON_TYPE)
```

| Takes | Type | |
| --- | --- | --- |
| `argSupportType` | [E_CHARAPANEL_SUPPORTICON_TYPE](../enums.md#e_charapanel_supporticon_type) | the sign |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### CalcActorMoveProc

Moves the panel one step, to the left or back.

```lua
CalcActorMoveProc(InDelta: number) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InDelta` | number | seconds since the last picture |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### CalcAdjustParam

Moves a bar one step.

```lua
CalcAdjustParam(Type: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `Type` | integer | 0 for HP, 1 for MP |

**Gives** integer

**Called by** 2 functions of the game's Blueprints, in `BP_CharaPanel`.

*Read in its code. From the game's own Blueprints that use it.*

### CalcParameter

Sets a number of the panel and shows it.

```lua
CalcParameter(Type: integer, param0: integer, Param1: integer, Param2: integer, execution: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `Type` | integer | which number |
| `param0` | integer | the number |
| `Param1` | integer | the most it can be |
| `Param2` | integer | over how many pictures the bar moves there |
| `execution` | boolean | true to show it at once |

**Called by** 1 function of the game's Blueprints, in `BP_CharaPanel`.

*From the game's own Blueprints that use it.*

### DeleteCharaPanel

Empties the panel's lists when it goes away.

```lua
DeleteCharaPanel() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CharaPanel`.

*Read in its code. From the game's own Blueprints that use it.*

### ForceFinishedAdjustParam

Ends the counting of a bar at once.

```lua
ForceFinishedAdjustParam(Type: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `Type` | integer | 0 for HP, 1 for MP |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_CharaPanel`.

*Read in its code. From the game's own Blueprints that use it.*

### GetActorMoveMode

Tells how the panel moves.

```lua
GetActorMoveMode() -> integer
```

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### GetActorMovePosition

Gives how far it has moved.

```lua
GetActorMovePosition(InPosMode: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InPosMode` | integer | 0 for sideways, 1 for up and down |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_CharaPanel`.

*Read in its code. From the game's own Blueprints that use it.*

### GetAdjustParam

Gives what a moving bar shows now.

```lua
GetAdjustParam(Type: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `Type` | integer | 0 for HP, 1 for MP, 2 for MP but never above the most |

**Gives** integer

**Called by** 3 functions of the game's Blueprints, in `BP_CharaPanel`.

*Read in its code. From the game's own Blueprints that use it.*

### GetAdjustParamType

Tells whether a bar goes down.

```lua
GetAdjustParamType(Type: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `Type` | integer | 0 for HP, 1 for MP |

**Gives** 1 for down

**Called by** 2 functions of the game's Blueprints, in `BP_CharaPanel`.

*Read in its code. From the game's own Blueprints that use it.*

### GetBadstatusParameter

Gives the ailment the panel shows.

```lua
GetBadstatusParameter(InPosition: integer) -> E_BAD_STATUS
```

| Takes | Type | |
| --- | --- | --- |
| `InPosition` | integer | which of its places |

**Gives** [E_BAD_STATUS](../enums.md#e_bad_status)

**Called by** 1 function of the game's Blueprints, in `BP_CharaPanel`.

*Read in its code. From the game's own Blueprints that use it.*

### GetGaugeAlpha

Gives how strongly a bar blinks now.

```lua
GetGaugeAlpha(InType: integer) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `InType` | integer | which bar, 0 to 3 |

**Gives** number

**Called by** 1 function of the game's Blueprints, in `BP_CharaPanel`.

*Read in its code. From the game's own Blueprints that use it.*

### GetGaugeRatio

Divides two numbers, for a bar.

```lua
GetGaugeRatio(param0: integer, Param1: integer) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `param0` | integer | what there is |
| `Param1` | integer | the most |

**Gives** 0 to 1

**Called by** 3 functions of the game's Blueprints, in `BP_CharaPanel`.

*Read in its code. From the game's own Blueprints that use it.*

### GetNumberCountAnimationPosition

Gives where that number is on the panel.

```lua
GetNumberCountAnimationPosition(InMode: integer, InMove: integer, InType: integer) -> Vector2D
```

| Takes | Type | |
| --- | --- | --- |
| `InMode` | integer | which number |
| `InMove` | integer | how far it has jumped |
| `InType` | integer | how it is laid out |

**Gives** [Vector2D](../engine/values.md#vector2d)

**Called by** 1 function of the game's Blueprints, in `BP_CharaPanel`.

*Read in its code. From the game's own Blueprints that use it.*

### GetParameter

Gives a number of the panel.

```lua
GetParameter(Type: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `Type` | integer | which number |

**Gives** integer

**Called by** 10 functions of the game's Blueprints, among them `BP_BattleCharaPanelCtrl`, `BP_CampCharaPanelCtrl`, `BP_CharaPanel`, `BP_HealCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetParameterText

Gives a text of the panel.

```lua
GetParameterText(Type: integer) -> text
```

| Takes | Type | |
| --- | --- | --- |
| `Type` | integer | 0 for the name, 1 for the second text |

**Gives** text

**Called by** no Blueprint of the game.

*Read in its code.*

### IsAdjustParam

Tells whether a bar is moving.

```lua
IsAdjustParam(Type: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Type` | integer | 0 for HP, 1 for MP |

**Gives** boolean

**Called by** 2 functions of the game's Blueprints, in `BP_CharaPanel`.

*Read in its code. From the game's own Blueprints that use it.*

### IsPanelRecoveryAnimation

Tells whether it is shown.

```lua
IsPanelRecoveryAnimation() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### LoadCharaPanelIcon

Loads the picture of a face.

```lua
LoadCharaPanelIcon(InCharaId: integer) -> Object
```

| Takes | Type | |
| --- | --- | --- |
| `InCharaId` | integer | the demon |

**Gives** the picture from `/Game/Design/UI/CharaIcon/Textures/`

**Called by** 3 functions of the game's Blueprints, in `WB_ResultTop`, `BP_CharaPanel`.

*Read in its code. From the game's own Blueprints that use it.*

### ResetActorMoveMode

Ends that.

```lua
ResetActorMoveMode() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CharaPanel`.

*Read in its code. From the game's own Blueprints that use it.*

### ResetBadstatusParameter

Takes the noted ailment away.

```lua
ResetBadstatusParameter(Type: E_BAD_STATUS) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `Type` | [E_BAD_STATUS](../enums.md#e_bad_status) | not used: whichever is there goes |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_CharaPanel`.

*Read in its code. From the game's own Blueprints that use it.*

### ResetSupportParameter

Takes a sign away.

```lua
ResetSupportParameter(Type: E_CHARAPANEL_SUPPORTICON_TYPE) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `Type` | [E_CHARAPANEL_SUPPORTICON_TYPE](../enums.md#e_charapanel_supporticon_type) | the sign |

**Gives** its place

**Called by** 1 function of the game's Blueprints, in `BP_CharaPanel`.

*Read in its code. From the game's own Blueprints that use it.*

### SetActorMoveMode

Starts to move the panel.

```lua
SetActorMoveMode(InMode: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InMode` | integer | how |

**Gives** boolean

**Called by** 3 functions of the game's Blueprints, in `BP_CharaPanel`, `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetBadstatusParameter

Notes an ailment for the panel.

```lua
SetBadstatusParameter(Type: E_BAD_STATUS) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `Type` | [E_BAD_STATUS](../enums.md#e_bad_status) | the ailment |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_CharaPanel`.

*Read in its code. From the game's own Blueprints that use it.*

### SetGaugeAlphaAnimation

Lets a bar blink or not.

```lua
SetGaugeAlphaAnimation(InType: integer, inFlag: boolean) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InType` | integer | 0 for HP, 1 for MP |
| `inFlag` | boolean | true to blink |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CharaPanel`.

*Read in its code. From the game's own Blueprints that use it.*

### SetNextPAnimeStack

Starts the next one of the queue.

```lua
SetNextPAnimeStack() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CharaPanel`.

*From the game's own Blueprints that use it.*

### SetPAnimeStack

Queues an animation of the panel, three at most.

```lua
SetPAnimeStack(InType: integer, InStartTime: number) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InType` | integer | which |
| `InStartTime` | number | seconds to wait first |

**Gives** boolean

**Called by** 3 functions of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetParameter

Sets a number of the panel.

```lua
SetParameter(Type: integer, param0: integer, Param1: integer, Param2: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `Type` | integer | which number |
| `param0` | integer | the number |
| `Param1` | integer | not used |
| `Param2` | integer | for HP and MP: over how many pictures the bar moves there |

**Called by** 11 functions of the game's Blueprints, among them `BP_BattleCharaPanelCtrl`, `BP_CampCharaPanelCtrl`, `BP_CharaPanel`, `BP_HealCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetParameterText

Writes a text of the panel.

```lua
SetParameterText(Type: integer, Text: text)
```

| Takes | Type | |
| --- | --- | --- |
| `Type` | integer | 0 for the name, 1 for the second text |
| `Text` | text | the text |

**Called by** 1 function of the game's Blueprints, in `BP_CharaPanel`.

*From the game's own Blueprints that use it.*

### SetSupportParameter

Notes a sign for a raised or lowered value, a charge or a shield.

```lua
SetSupportParameter(Type: E_CHARAPANEL_SUPPORTICON_TYPE) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `Type` | [E_CHARAPANEL_SUPPORTICON_TYPE](../enums.md#e_charapanel_supporticon_type) | the sign |

**Gives** its place: 1 defence, 2 attack, 3 charge, 4 shield, 5 surviving, 6 taunt, 0 the rest

**Called by** 1 function of the game's Blueprints, in `BP_CharaPanel`.

*Read in its code. From the game's own Blueprints that use it.*

### StartNumberCountAnimation

Shows a number that jumps from the panel: healing or damage.

```lua
StartNumberCountAnimation(InPosMode: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InPosMode` | integer | where it appears |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CharaPanel`.

*Read in its code. From the game's own Blueprints that use it.*

### StartPanelRecoveryAnimation

Shows the light of a healing.

```lua
StartPanelRecoveryAnimation(InStartTime: number) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InStartTime` | number | seconds to wait first |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CharaPanel`.

*Read in its code. From the game's own Blueprints that use it.*

### StopPanelRecoveryAnimation

Ends that.

```lua
StopPanelRecoveryAnimation() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CharaPanel`.

*Read in its code. From the game's own Blueprints that use it.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `m_CharaPanelData` | [CharaPanelBaseData](../structs.md#charapanelbasedata) | what the panel shows |  |
| `pmsPanelIcon` | Texture | the picture of its button |  |
