# The data of the status window at a fusion

`/Script/Project.UIStatusCtrlDataObjUnite`, a kind of `UIStatusCtrlDataObjBase`.

It has what these have too: [`UIStatusCtrlDataObjBase`](UIStatusCtrlDataObjBase.md).

What the window shows of the new demon and of those that go in. It builds on [`UIStatusCtrlDataObjBase`](UIStatusCtrlDataObjBase.md).

| Function | What it does |
| --- | --- |
| [`ClearStatusList`](#clearstatuslist) | Forgets those. |
| [`GetCtrlType`](#getctrltype) | Tells what the window is used for. |
| [`GetReturnCursorPosition`](#getreturncursorposition) | Gives where the cursor was, when the player comes back. |
| [`InitInhelitTestData`](#initinhelittestdata) | The makers' test of the window. |
| [`InitInheritResult`](#initinheritresult) | Shows the new demon with the chosen skills. |
| [`InitResistancesInheritData`](#initresistancesinheritdata) | Shows the resistances an Essence Fusion gives. |
| [`InitSkillInherit`](#initskillinherit) | Makes the choice of skills ready. |
| [`IsUtsusemiInherit`](#isutsusemiinherit) | Tells whether it is an Essence Fusion. |
| [`SetElemStatusLinkList`](#setelemstatuslinklist) | Adds a demon to those shown side by side. |
| [`SetSimpleData_Fusion`](#setsimpledata_fusion) | Takes over a demon. |
| [`SetUniteCtrl`](#setunitectrl) | Connects it with the fusion. |
| [`SetUtsusemiStatusFromDevilID`](#setutsusemistatusfromdevilid) | Shows the demon whose Essence is used. |
| [`UpdateSkillInherit`](#updateskillinherit) | Shows the skill under the cursor. |

### ClearStatusList

Forgets those.

```lua
ClearStatusList()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### GetCtrlType

Tells what the window is used for.

```lua
GetCtrlType() -> E_UI_STATUS_CTRL_TYPE
```

**Gives** [E_UI_STATUS_CTRL_TYPE](../enums.md#e_ui_status_ctrl_type)

**Called by** 2 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetReturnCursorPosition

Gives where the cursor was, when the player comes back.

```lua
GetReturnCursorPosition(beforeOffset: integer) -> retOffset: integer, retCursorPos: integer
```

| Takes | Type | |
| --- | --- | --- |
| `beforeOffset` | integer | the first line shown then |

**Gives** the first line and the cursor

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### InitInhelitTestData

The makers' test of the window.

```lua
InitInhelitTestData(parentSkillNum: integer, DevilID: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `parentSkillNum` | integer | how many skills to choose from |
| `DevilID` | integer | the demon |

**Called by** no Blueprint of the game.

*Read in its code.*

### InitInheritResult

Shows the new demon with the chosen skills.

```lua
InitInheritResult()
```

**Called by** 1 function of the game's Blueprints, in `BP_StatusUICtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### InitResistancesInheritData

Shows the resistances an Essence Fusion gives.

```lua
InitResistancesInheritData()
```

**Called by** 1 function of the game's Blueprints, in `BP_StatusUICtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### InitSkillInherit

Makes the choice of skills ready.

```lua
InitSkillInherit(returnFromResult: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `returnFromResult` | boolean | true if the player comes back from the result |

**Called by** 1 function of the game's Blueprints, in `BP_StatusUICtrl`.

*From the game's own Blueprints that use it.*

### IsUtsusemiInherit

Tells whether it is an Essence Fusion.

```lua
IsUtsusemiInherit() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_StatusUICtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetElemStatusLinkList

Adds a demon to those shown side by side.

```lua
SetElemStatusLinkList(UIindex: integer, Type: E_UI_STATUS_UNITE_SOURCE, DataIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `UIindex` | integer | its place |
| `Type` | [E_UI_STATUS_UNITE_SOURCE](../enums.md#e_ui_status_unite_source) | which list it is from |
| `DataIndex` | integer | its line there |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetSimpleData_Fusion

Takes over a demon.

```lua
SetSimpleData_Fusion(Type: E_UI_STATUS_UNITE_SOURCE, DataIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `Type` | [E_UI_STATUS_UNITE_SOURCE](../enums.md#e_ui_status_unite_source) | which list it is from |
| `DataIndex` | integer | its line there |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetUniteCtrl

Connects it with the fusion.

```lua
SetUniteCtrl(UniteCtrlActor: UniteCtrl)
```

| Takes | Type | |
| --- | --- | --- |
| `UniteCtrlActor` | UniteCtrl | the fusion |

**Called by** 1 function of the game's Blueprints, in `BP_UniteCtrl`.

*From the game's own Blueprints that use it.*

### SetUtsusemiStatusFromDevilID

Shows the demon whose Essence is used.

```lua
SetUtsusemiStatusFromDevilID(DevilID: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the demon |

**Called by** no Blueprint of the game.

*Read in its code.*

### UpdateSkillInherit

Shows the skill under the cursor.

```lua
UpdateSkillInherit(parentCursor: integer, ChildCursorIndex: integer) -> Moved: boolean
```

| Takes | Type | |
| --- | --- | --- |
| `parentCursor` | integer | the line of the skills to choose from |
| `ChildCursorIndex` | integer | the line of the new demon's skills |

**Gives** whether the cursor moved

**Called by** 3 functions of the game's Blueprints, in `BP_StatusUICtrl`.

*Read in its code. From the game's own Blueprints that use it.*
