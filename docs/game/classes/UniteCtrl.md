# A fusion as it is carried out

`/Script/Project.UniteCtrl`, a kind of `Actor`.

Holds the fusion the player chose: what goes in, what comes out, the skills handed on. The Blueprint is `BP_UniteCtrl_C`, which plays the scene. What can be fused and what it costs is worked out by [`smtvv.unite`](../unite.md); the windows with the lists are [`UniteCharaPanelCtrlBase`](UniteCharaPanelCtrlBase.md).

| Function | What it does |
| --- | --- |
| [`AddUnitePartyMember`](#addunitepartymember) | Carries it out: the demons that went in leave the party, the new one joins. |
| [`ApplyUtsusemiData`](#applyutsusemidata) | Carries it out. |
| [`ConvSkillInheritUIParam`](#convskillinherituiparam) | Gives how the window of handing on skills stands now. |
| [`DestroyUniteTable`](#destroyunitetable) | Lets the table go when it closes. |
| [`GetSkillInheritHelpSkill`](#getskillinherithelpskill) | Gives the skill under the cursor there. |
| [`GetUniteBonusParam`](#getunitebonusparam) | Gives what is added to its stats. |
| [`GetUniteCost`](#getunitecost) | Gives what it costs. |
| [`GetUniteExp`](#getuniteexp) | Gives the experience the new demon starts with. |
| [`GetUnitePossibleSkillList`](#getunitepossibleskilllist) | Lists the skills that can be handed on. |
| [`GetUniteResultDevilId`](#getuniteresultdevilid) | Gives the demon that comes out. |
| [`GetUniteSelectedSkillList`](#getuniteselectedskilllist) | Lists the skills the player chose. |
| [`GetUniteSourceDevilId`](#getunitesourcedevilid) | Gives a demon that goes in. |
| [`GetUtsusemiPossibleSkillList`](#getutsusemipossibleskilllist) | Lists the skills it can give. |
| [`GetUtsusemiResultNkmIndex`](#getutsusemiresultnkmindex) | Gives who gets it: the number in the party; -1 for the protagonist. |
| [`GetUtsusemiSelectedSkillList`](#getutsusemiselectedskilllist) | Lists the skills the player chose. |
| [`GetUtsusemiSourceDevilId`](#getutsusemisourcedevilid) | Gives whose Essence it is. |
| [`InitUniteSetupData`](#initunitesetupdata) | Forgets the fusion that was set up. |
| [`InitUtsusemiSetupData`](#initutsusemisetupdata) | Forgets the Essence Fusion that was set up. |
| [`IsAbleKeyPepeatSkillInheritScrollDown`](#isablekeypepeatskillinheritscrolldown) | Tells whether holding down goes on; it stops at the end. |
| [`IsAbleKeyPepeatSkillInheritScrollUp`](#isablekeypepeatskillinheritscrollup) | Tells whether holding up goes on; it stops at the end. |
| [`IsUniteAccident`](#isuniteaccident) | Tells whether an accident happens. |
| [`IsUtsusemiDefenceAishouMode`](#isutsusemidefenceaishoumode) | Tells whether it takes over resistances. |
| [`IsValidUtsusemi`](#isvalidutsusemi) | Tells whether one is set up. |
| [`MakeUpUniteTable`](#makeupunitetable) | Reads the table of the fusions when the World of Shadows opens. |
| [`SetDoubleUniteData`](#setdoubleunitedata) | Sets up a fusion of two demons and draws whether an accident happens. |
| [`SetSpecialUniteData`](#setspecialunitedata) | Sets up a Special Fusion. |
| [`SetUtsusemiData`](#setutsusemidata) | Sets up an Essence Fusion. |
| [`SkillInheritCancelButton`](#skillinheritcancelbutton) | The player pressed the button to go back there. |
| [`SkillInheritDecisionButton`](#skillinheritdecisionbutton) | The player pressed the button to choose there. |
| [`SkillInheritDragScrollBar`](#skillinheritdragscrollbar) | The mouse pulled the bar there. |
| [`SkillInheritEndButton`](#skillinheritendbutton) | The player pressed the button to finish there. |
| [`SkillInheritOnClickedSlot`](#skillinheritonclickedslot) | The mouse clicked a line there. |
| [`SkillInheritOnHoveredSlot`](#skillinheritonhoveredslot) | The mouse is on a line there. |
| [`SkillInheritScrollDown`](#skillinheritscrolldown) | The player pressed down there. |
| [`SkillInheritScrollPageDown`](#skillinheritscrollpagedown) | The player turned a page down there. |
| [`SkillInheritScrollPageUp`](#skillinheritscrollpageup) | The player turned a page up there. |
| [`SkillInheritScrollUp`](#skillinheritscrollup) | The player pressed up there. |
| [`SkillInheritWheelDown`](#skillinheritwheeldown) | The player turned the mouse wheel down there. |
| [`SkillInheritWheelUp`](#skillinheritwheelup) | The player turned the mouse wheel up there. |
| [`UpDateUniteFixNkmData`](#updateunitefixnkmdata) | Works out the new demon with the chosen skills. |

### AddUnitePartyMember

Carries it out: the demons that went in leave the party, the new one joins.

```lua
AddUnitePartyMember() -> integer, bEntryBible: boolean
```

**Gives** its number in the party, and whether the Compendium wrote it in

**Called by** 1 function of the game's Blueprints, in `BP_UniteCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### ApplyUtsusemiData

Carries it out.

```lua
ApplyUtsusemiData()
```

**Called by** 1 function of the game's Blueprints, in `BP_UniteCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### ConvSkillInheritUIParam

Gives how the window of handing on skills stands now.

```lua
ConvSkillInheritUIParam() -> OutParentTop: integer, OutParentCurrent: integer, OutChildTop: integer, OutChildCategory: integer, OutChildCurrent: integer
```

**Gives** the first line shown and the cursor of the skills to choose from, and the first line, the group and the cursor of the new demon's

**Called by** 2 functions of the game's Blueprints, in `BP_UniteCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### DestroyUniteTable

Lets the table go when it closes.

```lua
DestroyUniteTable()
```

**Called by** 1 function of the game's Blueprints, in `BP_UniteCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetSkillInheritHelpSkill

Gives the skill under the cursor there.

```lua
GetSkillInheritHelpSkill() -> integer
```

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### GetUniteBonusParam

Gives what is added to its stats.

```lua
GetUniteBonusParam() -> AbilData
```

**Gives** [AbilData](../structs.md#abildata)

**Called by** no Blueprint of the game.

*Read in its code.*

### GetUniteCost

Gives what it costs.

```lua
GetUniteCost() -> integer
```

**Gives** integer

**Called by** 5 functions of the game's Blueprints, in `BP_UniteCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetUniteExp

Gives the experience the new demon starts with.

```lua
GetUniteExp() -> integer
```

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### GetUnitePossibleSkillList

Lists the skills that can be handed on.

```lua
GetUnitePossibleSkillList() -> list of UniteSkillData
```

**Gives** list of [UniteSkillData](../structs.md#uniteskilldata)

**Called by** no Blueprint of the game.

*Read in its code.*

### GetUniteResultDevilId

Gives the demon that comes out.

```lua
GetUniteResultDevilId(bCheckAccident: boolean) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `bCheckAccident` | boolean | true for the one of the accident, if there is one |

**Gives** integer

**Called by** 4 functions of the game's Blueprints, in `BP_UniteCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetUniteSelectedSkillList

Lists the skills the player chose.

```lua
GetUniteSelectedSkillList() -> list of integer
```

**Gives** list of integer

**Called by** no Blueprint of the game.

*Read in its code.*

### GetUniteSourceDevilId

Gives a demon that goes in.

```lua
GetUniteSourceDevilId(InSourceNo: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InSourceNo` | integer | which, from 0 |

**Gives** integer

**Called by** 4 functions of the game's Blueprints, in `BP_UniteCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetUtsusemiPossibleSkillList

Lists the skills it can give.

```lua
GetUtsusemiPossibleSkillList() -> list of UniteSkillData
```

**Gives** list of [UniteSkillData](../structs.md#uniteskilldata)

**Called by** no Blueprint of the game.

*Read in its code.*

### GetUtsusemiResultNkmIndex

Gives who gets it: the number in the party; -1 for the protagonist.

```lua
GetUtsusemiResultNkmIndex() -> integer
```

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### GetUtsusemiSelectedSkillList

Lists the skills the player chose.

```lua
GetUtsusemiSelectedSkillList() -> list of integer
```

**Gives** list of integer

**Called by** no Blueprint of the game.

*Read in its code.*

### GetUtsusemiSourceDevilId

Gives whose Essence it is.

```lua
GetUtsusemiSourceDevilId() -> integer
```

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### InitUniteSetupData

Forgets the fusion that was set up.

```lua
InitUniteSetupData()
```

**Called by** 4 functions of the game's Blueprints, in `BP_UniteCtrl`.

*From the game's own Blueprints that use it.*

### InitUtsusemiSetupData

Forgets the Essence Fusion that was set up.

```lua
InitUtsusemiSetupData()
```

**Called by** 1 function of the game's Blueprints, in `BP_UniteCtrl`.

*From the game's own Blueprints that use it.*

### IsAbleKeyPepeatSkillInheritScrollDown

Tells whether holding down goes on; it stops at the end.

```lua
IsAbleKeyPepeatSkillInheritScrollDown() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_UniteCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### IsAbleKeyPepeatSkillInheritScrollUp

Tells whether holding up goes on; it stops at the end.

```lua
IsAbleKeyPepeatSkillInheritScrollUp() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_UniteCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### IsUniteAccident

Tells whether an accident happens.

```lua
IsUniteAccident() -> boolean
```

**Gives** boolean

**Called by** 3 functions of the game's Blueprints, in `BP_UniteCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### IsUtsusemiDefenceAishouMode

Tells whether it takes over resistances.

```lua
IsUtsusemiDefenceAishouMode() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_UniteCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### IsValidUtsusemi

Tells whether one is set up.

```lua
IsValidUtsusemi() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### MakeUpUniteTable

Reads the table of the fusions when the World of Shadows opens.

```lua
MakeUpUniteTable(pAsset: MMIAsset)
```

| Takes | Type | |
| --- | --- | --- |
| `pAsset` | MMIAsset | the table |

**Called by** 1 function of the game's Blueprints, in `BP_UniteCtrl`.

*From the game's own Blueprints that use it.*

### SetDoubleUniteData

Sets up a fusion of two demons and draws whether an accident happens.

```lua
SetDoubleUniteData(InResultDevil: integer, InSourceDevil1: integer, InSourceDevil2: integer, InCost: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InResultDevil` | integer | the demon that comes out |
| `InSourceDevil1` | integer | the first demon |
| `InSourceDevil2` | integer | the second demon |
| `InCost` | integer | Macca |

**Called by** 3 functions of the game's Blueprints, in `BP_UniteCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetSpecialUniteData

Sets up a Special Fusion.

```lua
SetSpecialUniteData(InResultDevil: integer, InSourceDevil1: integer, InSourceDevil2: integer, InSourceDevil3: integer, InSourceDevil4: integer, InCost: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InResultDevil` | integer | the demon that comes out |
| `InSourceDevil1` | integer | the first demon |
| `InSourceDevil2` | integer | the second demon |
| `InSourceDevil3` | integer | the third demon, or 0 |
| `InSourceDevil4` | integer | the fourth demon, or 0 |
| `InCost` | integer | Macca |

**Called by** 1 function of the game's Blueprints, in `BP_UniteCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetUtsusemiData

Sets up an Essence Fusion.

```lua
SetUtsusemiData(InSourceDevil: integer, InResultNkmIndex: integer, bInDefenceAishou: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `InSourceDevil` | integer | whose Essence it is |
| `InResultNkmIndex` | integer | who gets it: the number in the party; -1 for the protagonist |
| `bInDefenceAishou` | boolean | true to take over the resistances, false for skills |

**Called by** 1 function of the game's Blueprints, in `BP_UniteCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SkillInheritCancelButton

The player pressed the button to go back there.

```lua
SkillInheritCancelButton() -> E_SKILLINHERIT_RESULT
```

**Gives** [E_SKILLINHERIT_RESULT](../enums.md#e_skillinherit_result)

**Called by** 1 function of the game's Blueprints, in `BP_UniteCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SkillInheritDecisionButton

The player pressed the button to choose there.

```lua
SkillInheritDecisionButton() -> E_SKILLINHERIT_RESULT
```

**Gives** [E_SKILLINHERIT_RESULT](../enums.md#e_skillinherit_result)

**Called by** 1 function of the game's Blueprints, in `BP_UniteCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SkillInheritDragScrollBar

The mouse pulled the bar there.

```lua
SkillInheritDragScrollBar(isMain: boolean, newTopPos: integer) -> topMoved: boolean, cursorMoved: boolean, isCurrentList: boolean
```

| Takes | Type | |
| --- | --- | --- |
| `isMain` | boolean | true for the skills to choose from |
| `newTopPos` | integer | the first line shown then |

**Gives** `topMoved` (boolean), `cursorMoved` (boolean), `isCurrentList` (boolean)

**Called by** 1 function of the game's Blueprints, in `BP_UniteCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SkillInheritEndButton

The player pressed the button to finish there.

```lua
SkillInheritEndButton() -> E_SKILLINHERIT_RESULT
```

**Gives** `"E_SKILLINHERIT_RESULT_…"`: what happened

**Called by** 1 function of the game's Blueprints, in `BP_UniteCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SkillInheritOnClickedSlot

The mouse clicked a line there.

```lua
SkillInheritOnClickedSlot(isMain: boolean, Index: integer) -> moveResult: E_SKILLINHERIT_RESULT, decisionResult: E_SKILLINHERIT_RESULT
```

| Takes | Type | |
| --- | --- | --- |
| `isMain` | boolean | true for the skills to choose from |
| `Index` | integer | the line |

**Gives** what the move did and what the choice did

**Called by** 1 function of the game's Blueprints, in `BP_UniteCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SkillInheritOnHoveredSlot

The mouse is on a line there.

```lua
SkillInheritOnHoveredSlot(isMain: boolean, Index: integer) -> E_SKILLINHERIT_RESULT
```

| Takes | Type | |
| --- | --- | --- |
| `isMain` | boolean | true for the skills to choose from |
| `Index` | integer | the line |

**Gives** [E_SKILLINHERIT_RESULT](../enums.md#e_skillinherit_result)

**Called by** 1 function of the game's Blueprints, in `BP_UniteCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SkillInheritScrollDown

The player pressed down there.

```lua
SkillInheritScrollDown() -> E_SKILLINHERIT_RESULT
```

**Gives** [E_SKILLINHERIT_RESULT](../enums.md#e_skillinherit_result)

**Called by** 1 function of the game's Blueprints, in `BP_UniteCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SkillInheritScrollPageDown

The player turned a page down there.

```lua
SkillInheritScrollPageDown() -> E_SKILLINHERIT_RESULT
```

**Gives** [E_SKILLINHERIT_RESULT](../enums.md#e_skillinherit_result)

**Called by** 1 function of the game's Blueprints, in `BP_UniteCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SkillInheritScrollPageUp

The player turned a page up there.

```lua
SkillInheritScrollPageUp() -> E_SKILLINHERIT_RESULT
```

**Gives** [E_SKILLINHERIT_RESULT](../enums.md#e_skillinherit_result)

**Called by** 1 function of the game's Blueprints, in `BP_UniteCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SkillInheritScrollUp

The player pressed up there.

```lua
SkillInheritScrollUp() -> E_SKILLINHERIT_RESULT
```

**Gives** [E_SKILLINHERIT_RESULT](../enums.md#e_skillinherit_result)

**Called by** 1 function of the game's Blueprints, in `BP_UniteCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SkillInheritWheelDown

The player turned the mouse wheel down there.

```lua
SkillInheritWheelDown(mainHover: boolean, subHover: boolean, hoverPos: integer) -> topMoved: boolean, cursorMoved: boolean, isCurrentList: boolean
```

| Takes | Type | |
| --- | --- | --- |
| `mainHover` | boolean | true with the mouse on the skills to choose from |
| `subHover` | boolean | true with the mouse on the new demon's skills |
| `hoverPos` | integer | the line under it |

**Gives** `topMoved` (boolean), `cursorMoved` (boolean), `isCurrentList` (boolean)

**Called by** 1 function of the game's Blueprints, in `BP_UniteCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SkillInheritWheelUp

The player turned the mouse wheel up there.

```lua
SkillInheritWheelUp(mainHover: boolean, subHover: boolean, hoverPos: integer) -> topMoved: boolean, cursorMoved: boolean, isCurrentList: boolean
```

| Takes | Type | |
| --- | --- | --- |
| `mainHover` | boolean | true with the mouse on the skills to choose from |
| `subHover` | boolean | true with the mouse on the new demon's skills |
| `hoverPos` | integer | the line under it |

**Gives** `topMoved` (boolean), `cursorMoved` (boolean), `isCurrentList` (boolean)

**Called by** 1 function of the game's Blueprints, in `BP_UniteCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### UpDateUniteFixNkmData

Works out the new demon with the chosen skills.

```lua
UpDateUniteFixNkmData(bCheckAccident: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `bCheckAccident` | boolean | true for the one of the accident, if there is one |

**Called by** 1 function of the game's Blueprints, in `BP_UniteCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `m_pUniteTable` | UniteTable | the tables of fusion |  |
