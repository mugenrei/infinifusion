# A list of commands

`/Script/Project.BtlCommandWidgetBase`, a kind of `UIWidgetBase`.

It has what these have too: [`UIWidgetBase`](UIWidgetBase.md).

What the battle's lists of commands have in common, on the PC: a line with its button, which can be held down, and its small animations. The Blueprint fills in who is choosing and what the lines are.

| Function | What it does |
| --- | --- |
| [`AddAnimationTask`](#addanimationtask) | Adds an animation to those that run. |
| [`AddAnimTable`](#addanimtable) | Adds a movement: what changes, from where to where, in which time. |
| [`AddHoldTime`](#addholdtime) | Counts how long it is held. |
| [`CalcHoldBarSize`](#calcholdbarsize) | Works out how long the bar is. |
| [`ClearAnimTable`](#clearanimtable) | Forgets all movements. |
| [`ClearHold`](#clearhold) | Forgets it. |
| [`CreateAnimCtrl`](#createanimctrl) | Makes what runs the animations. |
| [`DeleteAnimCtrl`](#deleteanimctrl) | Lets it go. |
| [`EndAnimation`](#endanimation) | Ends an animation. |
| [`GetAnimationTask`](#getanimationtask) | Gives how far an animation is. |
| [`GetAnimTableData`](#getanimtabledata) | Gives a movement. |
| [`GetIsHold`](#getishold) | Tells whether a button is held down. |
| [`GetPartyData_NkmIndex`](#getpartydata_nkmindex) | Gives who is choosing: the number in the party. |
| [`GetPartyData_PartyIndex`](#getpartydata_partyindex) | Gives who is choosing: the number in the battle. |
| [`GetSetAnimDataTableTypes`](#getsetanimdatatabletypes) | Tells which movements an animation has. |
| [`Init_BP`](#init_bp) | The Blueprint makes the list ready. |
| [`Input`](#input) | Looks which command the player pressed. |
| [`InputCheckOne`](#inputcheckone) | Looks whether one line was pressed. |
| [`IsPlayUIAnimation`](#isplayuianimation) | Tells whether an animation runs. |
| [`PlayAnimation_Clear`](#playanimation_clear) | The Blueprint puts everything back to rest. |
| [`PlayAnimation_UnitFormBlinking`](#playanimation_unitformblinking) | The Blueprint lets the line for the party's order blink. |
| [`PlayUIAnimation`](#playuianimation) | Moves all animations on. |
| [`StartAnimation`](#startanimation) | The Blueprint starts an animation. |
| [`UpDataHoldBarUI`](#updataholdbarui) | The Blueprint draws how long it is held. |

### AddAnimationTask

Adds an animation to those that run.

```lua
AddAnimationTask(animType: E_BTL_COMM_ANIM_TYPE, isReverse: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `animType` | [E_BTL_COMM_ANIM_TYPE](../enums.md#e_btl_comm_anim_type) | the animation |
| `isReverse` | boolean | true to run it backwards |

**Called by** no Blueprint of the game.

*Read in its code.*

### AddAnimTable

Adds a movement: what changes, from where to where, in which time.

```lua
AddAnimTable(animTableData: UIAnimationTableData)
```

| Takes | Type | |
| --- | --- | --- |
| `animTableData` | [UIAnimationTableData](../structs.md#uianimationtabledata) | the movement |

**Called by** no Blueprint of the game.

*Read in its code.*

### AddHoldTime

Counts how long it is held.

```lua
AddHoldTime(addTime: number)
```

| Takes | Type | |
| --- | --- | --- |
| `addTime` | number | seconds to add |

**Called by** no Blueprint of the game.

*Read in its code.*

### CalcHoldBarSize

Works out how long the bar is.

```lua
CalcHoldBarSize(barSize: Vector2D, Time: number, maxTime: number) -> Vector2D
```

| Takes | Type | |
| --- | --- | --- |
| `barSize` | [Vector2D](../engine/values.md#vector2d) | the full bar |
| `Time` | number | seconds it is held |
| `maxTime` | number | seconds it must be held |

**Gives** [Vector2D](../engine/values.md#vector2d)

**Called by** no Blueprint of the game.

*Read in its code.*

### ClearAnimTable

Forgets all movements.

```lua
ClearAnimTable(animTableData: UIAnimationTableData)
```

| Takes | Type | |
| --- | --- | --- |
| `animTableData` | [UIAnimationTableData](../structs.md#uianimationtabledata) | the movement |

**Called by** no Blueprint of the game.

*Read in its code.*

### ClearHold

Forgets it.

```lua
ClearHold()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### CreateAnimCtrl

Makes what runs the animations.

```lua
CreateAnimCtrl()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### DeleteAnimCtrl

Lets it go.

```lua
DeleteAnimCtrl()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### EndAnimation

Ends an animation.

```lua
EndAnimation(animType: E_BTL_COMM_ANIM_TYPE)
```

| Takes | Type | |
| --- | --- | --- |
| `animType` | [E_BTL_COMM_ANIM_TYPE](../enums.md#e_btl_comm_anim_type) | the animation |

**Called by** no Blueprint of the game.

*Read in its code.*

### GetAnimationTask

Gives how far an animation is.

```lua
GetAnimationTask(animType: E_BTL_COMM_ANIM_TYPE) -> UIAnimationTaskData
```

| Takes | Type | |
| --- | --- | --- |
| `animType` | [E_BTL_COMM_ANIM_TYPE](../enums.md#e_btl_comm_anim_type) | the animation |

**Gives** [UIAnimationTaskData](../structs.md#uianimationtaskdata)

**Called by** no Blueprint of the game.

*Read in its code.*

### GetAnimTableData

Gives a movement.

```lua
GetAnimTableData(tableType: E_BTL_COMM_ANIM_TABLE) -> UIAnimationTableData
```

| Takes | Type | |
| --- | --- | --- |
| `tableType` | [E_BTL_COMM_ANIM_TABLE](../enums.md#e_btl_comm_anim_table) | which |

**Gives** [UIAnimationTableData](../structs.md#uianimationtabledata)

**Called by** no Blueprint of the game.

*Read in its code.*

### GetIsHold

Tells whether a button is held down.

```lua
GetIsHold() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### GetPartyData_NkmIndex

Gives who is choosing: the number in the party.

```lua
GetPartyData_NkmIndex() -> integer
```

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### GetPartyData_PartyIndex

Gives who is choosing: the number in the battle.

```lua
GetPartyData_PartyIndex() -> integer
```

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### GetSetAnimDataTableTypes

Tells which movements an animation has.

```lua
GetSetAnimDataTableTypes(Type: E_BTL_COMM_ANIM_TYPE) -> tblTypes: list of E_BTL_COMM_ANIM_TABLE, isLoop: boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Type` | [E_BTL_COMM_ANIM_TYPE](../enums.md#e_btl_comm_anim_type) | the animation |

**Gives** the movements, and whether they repeat

**Called by** no Blueprint of the game.

*Read in its code.*

### Init_BP

The Blueprint makes the list ready.

```lua
Init_BP()
```

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### Input

Looks which command the player pressed.

```lua
Input() -> boolean, isInput: boolean, inputCommand: E_BTL_UI_COMMAND
```

**Gives** whether the list can be used, whether something was pressed, and what

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### InputCheckOne

Looks whether one line was pressed.

```lua
InputCheckOne(commandData: BtlCommandUIData) -> boolean, isInput: boolean, inputCommand: E_BTL_UI_COMMAND
```

| Takes | Type | |
| --- | --- | --- |
| `commandData` | [BtlCommandUIData](../structs.md#btlcommanduidata) | the line and its button |

**Gives** whether the line can be used, whether it was pressed, and its command

**Called by** no Blueprint of the game.

*Read in its code.*

### IsPlayUIAnimation

Tells whether an animation runs.

```lua
IsPlayUIAnimation(animType: E_BTL_COMM_ANIM_TYPE) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `animType` | [E_BTL_COMM_ANIM_TYPE](../enums.md#e_btl_comm_anim_type) | the animation |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### PlayAnimation_Clear

The Blueprint puts everything back to rest.

```lua
PlayAnimation_Clear()
```

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### PlayAnimation_UnitFormBlinking

The Blueprint lets the line for the party's order blink.

```lua
PlayAnimation_UnitFormBlinking()
```

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### PlayUIAnimation

Moves all animations on.

```lua
PlayUIAnimation(DeltaTime: number) -> boolean, isPlayEnd: boolean
```

| Takes | Type | |
| --- | --- | --- |
| `DeltaTime` | number | seconds since the last picture |

**Gives** whether anything runs, and whether all have ended

**Called by** no Blueprint of the game.

*Read in its code.*

### StartAnimation

The Blueprint starts an animation.

```lua
StartAnimation(animType: E_BTL_COMM_ANIM_TYPE, isReverse: boolean, isCheckPlaySame: boolean) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `animType` | [E_BTL_COMM_ANIM_TYPE](../enums.md#e_btl_comm_anim_type) | the animation |
| `isReverse` | boolean | true to run it backwards |
| `isCheckPlaySame` | boolean | true to do nothing if it runs already |

**Gives** boolean

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### UpDataHoldBarUI

The Blueprint draws how long it is held.

```lua
UpDataHoldBarUI(commandType: E_BTL_UI_COMMAND, Time: number, maxTime: number) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `commandType` | [E_BTL_UI_COMMAND](../enums.md#e_btl_ui_command) | the command |
| `Time` | number | seconds it is held |
| `maxTime` | number | seconds it must be held |

**Gives** boolean

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `m_PartyData` | [BtlParty](../structs.md#btlparty) | the fighter whose commands these are, a copy |  |
| `const_HoldOnTime` | number | how long a button has to be held, in seconds |  |
| `m_IsHold` | boolean | whether one is held |  |
| `m_HoldTime` | number | for how long |  |
| `m_HoldActionType` | [E_ACTION_MAPPING_TYPE](../enums.md#e_action_mapping_type) | which one |  |
| `m_HoldCommandType` | [E_BTL_UI_COMMAND](../enums.md#e_btl_ui_command) | the command it stands for |  |
| `m_AnimTaskArray` | list of [UIAnimationTaskData](../structs.md#uianimationtaskdata) | the movements of the window: those that run, their data, and what plays them |  |
| `m_AnimTableDataArray` | list of [UIAnimationTableData](../structs.md#uianimationtabledata) | the movements of the window: those that run, their data, and what plays them |  |
| `m_pAnimCtrl` | UIAnimtionCtrl | the movements of the window: those that run, their data, and what plays them |  |
