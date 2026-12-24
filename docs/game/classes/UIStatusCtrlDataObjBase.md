# What the status window shows

`/Script/Project.UIStatusCtrlDataObjBase`, a kind of `Object`.

The status window can be opened from the menu, a battle, a fusion or the Compendium. Each hands it an object of this class with the demons one can turn to and the numbers of the one shown. The Blueprints `UIStatusCtrlDataObjBtl_C`, `UIStatusCtrlDataObjCamp_C` and others fill in what differs.

The right side of the window has pages: skills, and in a battle the effects on somebody. A place there counts from the top of the whole list; `Offset` is the first one shown, and 13 are visible.

| Function | What it does |
| --- | --- |
| [`AddCurrent`](#addcurrent) | Shows the next one. |
| [`CalcNearlyIndex_Right`](#calcnearlyindex_right) | Gives the nearest line the cursor can stand on. |
| [`CalcNextIndex`](#calcnextindex) | Works out where the cursor goes. It steps over headings. |
| [`CalcNextOffset`](#calcnextoffset) | Works out how far the list has to scroll for it. |
| [`ChangeNewOld`](#changenewold) | The Blueprint changes between the numbers now and those in the Compendium. |
| [`ClearParentSkill`](#clearparentskill) | Empties that list. |
| [`ClearParentSkillCursorData`](#clearparentskillcursordata) | Forgets the cursor of that list. |
| [`ExistLearningNextSkill`](#existlearningnextskill) | Tells whether it learns one now. |
| [`GetAdditionalCost`](#getadditionalcost) | The Blueprint gives what is paid on top. |
| [`GetCharaReference`](#getcharareference) | Gives the figure of a demon in the world. |
| [`GetConditionTurnCount`](#getconditionturncount) | Tells how many turns an effect lasts, by its text. |
| [`GetCostDifference`](#getcostdifference) | The Blueprint gives how much the price of a fusion changed. |
| [`GetCurrent`](#getcurrent) | Gives which demon of the row is shown, from 0. |
| [`GetCurrentTextID`](#getcurrenttextid) | The Blueprint gives the help for the line under the cursor. |
| [`GetDevilID`](#getdevilid) | Gives a demon of the row. |
| [`GetDevilIDFromIndex`](#getdevilidfromindex) | Gives the demon at a number of the row. |
| [`GetFaceIconID`](#getfaceiconid) | Gives the picture of a demon's face; -1 if there is nobody. |
| [`GetFaceIconOrder`](#getfaceiconorder) | Tells which part of a fusion the shown one is. |
| [`GetFirstForcusableIndex`](#getfirstforcusableindex) | Gives the first line the cursor can stand on. |
| [`GetLeftData`](#getleftdata) | Gives the left side: name, level, HP, MP and the values. |
| [`GetListMax`](#getlistmax) | Counts the row. |
| [`GetModelSpawnTransform`](#getmodelspawntransform) | Gives where the figure stands in the window. |
| [`GetNextSkillLv`](#getnextskilllv) | Gives the level at which the demon learns its next skill. |
| [`GetPageType`](#getpagetype) | Tells which page is shown. |
| [`GetParentSkill`](#getparentskill) | Gives a skill the fusion can hand on. |
| [`GetParentSkillMax`](#getparentskillmax) | Counts them. |
| [`GetRightSlotMax`](#getrightslotmax) | Counts the lines of the right side. |
| [`GetShowFlag`](#getshowflag) | Gives which parts of the window are shown. |
| [`GetUISlotDataParent`](#getuislotdataparent) | Gives what a line of them shows. |
| [`GetUISlotDataRight`](#getuislotdataright) | Gives what a line of the right side shows. |
| [`GetUpParam`](#getupparam) | Gives what a level up added. |
| [`IsAlreadySpawnedMode`](#isalreadyspawnedmode) | Tells whether the figure stands there already. |
| [`IsCursorIndex`](#iscursorindex) | Tells whether the cursor is on a line. |
| [`IsDevilUnknown`](#isdevilunknown) | The Blueprint answers whether a demon must stay unknown. |
| [`IsDyingMotion`](#isdyingmotion) | The Blueprint answers whether it is shown weak: with a quarter of its HP or less. |
| [`IsEmptyStatusData`](#isemptystatusdata) | Tells whether it is empty. |
| [`IsExistFocusanbeSlot_Right`](#isexistfocusanbeslot_right) | Tells whether there is such a line between two. |
| [`IsFocusableSlot_Right`](#isfocusableslot_right) | Tells whether the cursor can stand on a line. |
| [`IsParentCursorIndex`](#isparentcursorindex) | Tells whether the cursor is on a line of them. |
| [`IsSelectableSrc_ForCtrl`](#isselectablesrc_forctrl) | The Blueprint answers whether a skill can be moved. |
| [`IsSwitchableKamui_ForCtrl`](#isswitchablekamui_forctrl) | The Blueprint answers whether a passive skill of the protagonist can be turned on or off. |
| [`IsUtsusemiStatusData`](#isutsusemistatusdata) | Tells whether an Essence is shown. |
| [`JumpBeforePage`](#jumpbeforepage) | The Blueprint goes to the page before. |
| [`JumpFirstPage`](#jumpfirstpage) | The Blueprint goes to the first page. |
| [`JumpNextPage`](#jumpnextpage) | The Blueprint goes to the next page. |
| [`MakeSatanMagatsuhiSkillList`](#makesatanmagatsuhiskilllist) | Lists the Magatsuhi skills of Satan with the one it took from you. |
| [`PrepareBibleData`](#preparebibledata) | Reads the numbers of a demon as it is in the Compendium. |
| [`PrepareDevilBaseData`](#preparedevilbasedata) | Reads the numbers of a demon as the game made it. |
| [`PrepareEnemyData`](#prepareenemydata) | Reads the numbers of an enemy. |
| [`PrepareNkmData`](#preparenkmdata) | Reads the numbers of a demon in the party. |
| [`PreparePlayerData`](#prepareplayerdata) | Reads the protagonist's numbers. |
| [`ResetSkipList`](#resetskiplist) | Works out again which lines are headings. |
| [`ScrollBarRate_Condition`](#scrollbarrate_condition) | Gives where the bar is, for the effects. |
| [`ScrollBarRate_Parent`](#scrollbarrate_parent) | Gives where the bar is, for the skills a fusion can hand on. |
| [`ScrollBarRate_Skill`](#scrollbarrate_skill) | Gives where the bar is, for the skills. |
| [`SetCurrent`](#setcurrent) | Shows another one. |
| [`SetEmptyStatusData`](#setemptystatusdata) | Shows an empty window. |
| [`SubCurrent`](#subcurrent) | Shows the one before. |
| [`SwapSkillData`](#swapskilldata) | The Blueprint exchanges two skills. |
| [`SwitchKamui_ForCtrl`](#switchkamui_forctrl) | The Blueprint turns it on or off. |
| [`UpdateCurrent`](#updatecurrent) | Reads the numbers of one of the row. |
| [`UpdateDropAndCondCursor`](#updatedropandcondcursor) | Puts the cursor on another line of the drops or the effects. |
| [`UpdateSkillCursor`](#updateskillcursor) | Puts the cursor on another skill. |
| [`UseCharaChangeUI`](#usecharachangeui) | Tells whether one can turn to another demon. |
| [`UseFluctuation`](#usefluctuation) | Tells whether raised and lowered values are shown. |
| [`UseLevelUpParts`](#uselevelupparts) | The Blueprint answers whether the parts for a level up are shown. |
| [`UseLvUpGimmerParts`](#uselvupgimmerparts) | The Blueprint answers whether they glitter. |

### AddCurrent

Shows the next one.

```lua
AddCurrent()
```

**Called by** 2 functions of the game's Blueprints, in `BP_StatusUICtrl`.

*From the game's own Blueprints that use it.*

### CalcNearlyIndex_Right

Gives the nearest line the cursor can stand on.

```lua
CalcNearlyIndex_Right(idealIndex: integer, Offset: integer, pageType: E_UI_STATUS_PAGE_TYPE) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `idealIndex` | integer | the line |
| `Offset` | integer | the first line shown |
| `pageType` | [E_UI_STATUS_PAGE_TYPE](../enums.md#e_ui_status_page_type) | the page |

**Gives** integer

**Called by** 2 functions of the game's Blueprints, in `BP_StatusUICtrl`, `BP_LvUpEvent`.

*Read in its code. From the game's own Blueprints that use it.*

### CalcNextIndex

Works out where the cursor goes. It steps over headings.

```lua
CalcNextIndex(oldDataIndex: integer, moveValue: integer, enableLoop: boolean, pageType: E_UI_STATUS_PAGE_TYPE) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `oldDataIndex` | integer | where it is |
| `moveValue` | integer | how far |
| `enableLoop` | boolean | true to go around at the ends |
| `pageType` | [E_UI_STATUS_PAGE_TYPE](../enums.md#e_ui_status_page_type) | the page |

**Gives** integer

**Called by** 5 functions of the game's Blueprints, in `BP_StatusUICtrl`, `BP_LvUpEvent`.

*Read in its code. From the game's own Blueprints that use it.*

### CalcNextOffset

Works out how far the list has to scroll for it.

```lua
CalcNextOffset(oldOffset: integer, nextDataIndex: integer, pageType: E_UI_STATUS_PAGE_TYPE) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `oldOffset` | integer | how far it is scrolled |
| `nextDataIndex` | integer | where the cursor goes |
| `pageType` | [E_UI_STATUS_PAGE_TYPE](../enums.md#e_ui_status_page_type) | the page |

**Gives** integer

**Called by** 3 functions of the game's Blueprints, in `BP_StatusUICtrl`, `BP_LvUpEvent`.

*Read in its code. From the game's own Blueprints that use it.*

### ChangeNewOld

The Blueprint changes between the numbers now and those in the Compendium.

```lua
ChangeNewOld() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_StatusUICtrl`.

*Only from its name and types: a guess.*

### ClearParentSkill

Empties that list.

```lua
ClearParentSkill()
```

**Called by** 1 function of the game's Blueprints, in `BP_StatusUICtrl`.

*From the game's own Blueprints that use it.*

### ClearParentSkillCursorData

Forgets the cursor of that list.

```lua
ClearParentSkillCursorData()
```

**Called by** 2 functions of the game's Blueprints, in `BP_StatusUICtrl`.

*From the game's own Blueprints that use it.*

### ExistLearningNextSkill

Tells whether it learns one now.

```lua
ExistLearningNextSkill() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `WB_CharaStatus`.

*From the game's own Blueprints that use it.*

### GetAdditionalCost

The Blueprint gives what is paid on top.

```lua
GetAdditionalCost() -> integer
```

**Gives** integer

**Called by** 4 functions of the game's Blueprints, in `BP_StatusUICtrl`.

*Only from its name and types: a guess.*

### GetCharaReference

Gives the figure of a demon in the world.

```lua
GetCharaReference(relativePosition: integer) -> Actor
```

| Takes | Type | |
| --- | --- | --- |
| `relativePosition` | integer | how far from the one shown: 0 for itself, 1 for the next, -1 for the one before |

**Gives** Actor

**Called by** no Blueprint of the game.

*Read in its code.*

### GetConditionTurnCount

Tells how many turns an effect lasts, by its text.

```lua
GetConditionTurnCount(textNum: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `textNum` | integer | the text |

**Gives** turns; -1 if it does not say

**Called by** 1 function of the game's Blueprints, in `BP_StatusUICtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetCostDifference

The Blueprint gives how much the price of a fusion changed.

```lua
GetCostDifference() -> integer
```

**Gives** integer

**Called by** 2 functions of the game's Blueprints, in `BP_StatusUICtrl`.

*Only from its name and types: a guess.*

### GetCurrent

Gives which demon of the row is shown, from 0.

```lua
GetCurrent() -> integer
```

**Gives** integer

**Called by** 9 functions of the game's Blueprints, in `BP_CharaChanger_Result3`, `BP_BattleCharaPanelCtrl`, `BP_CampCharaPanelCtrl`, `BP_HealCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetCurrentTextID

The Blueprint gives the help for the line under the cursor.

```lua
GetCurrentTextID() -> textType: E_UI_STATUS_LIST_ITEM_TYPE, textID: integer, IsOpen: boolean
```

**Gives** the kind of text, its number and whether the window is open

**Called by** 3 functions of the game's Blueprints, in `BP_StatusUICtrl`, `BP_LvUpEvent`.

*Only from its name and types: a guess.*

### GetDevilID

Gives a demon of the row.

```lua
GetDevilID(relativePosition: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `relativePosition` | integer | how far from the one shown: 0 for itself, 1 for the next, -1 for the one before |

**Gives** integer

**Called by** 23 functions of the game's Blueprints, among them `BP_CharaChanger_2DBase`, `BP_CharaChanger_Battle2`, `BP_StatusUICtrl`, `UIStatusCtrlDataObjBtl`.

*From the game's own Blueprints that use it.*

### GetDevilIDFromIndex

Gives the demon at a number of the row.

```lua
GetDevilIDFromIndex(Index: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `Index` | integer | its number in the row |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `UIStatusCtrlDataObjBtl`.

*From the game's own Blueprints that use it.*

### GetFaceIconID

Gives the picture of a demon's face; -1 if there is nobody.

```lua
GetFaceIconID(relativePosition: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `relativePosition` | integer | how far from the one shown: 0 for itself, 1 for the next, -1 for the one before |

**Gives** integer

**Called by** 6 functions of the game's Blueprints, in `BP_StatusUICtrl`, `WB_CharaStatus`.

*Read in its code. From the game's own Blueprints that use it.*

### GetFaceIconOrder

Tells which part of a fusion the shown one is.

```lua
GetFaceIconOrder() -> E_UI_STATUS_FUSION_ORDER
```

**Gives** [E_UI_STATUS_FUSION_ORDER](../enums.md#e_ui_status_fusion_order)

**Called by** 1 function of the game's Blueprints, in `WB_CharaStatus`.

*Read in its code.*

### GetFirstForcusableIndex

Gives the first line the cursor can stand on.

```lua
GetFirstForcusableIndex() -> integer
```

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_StatusUICtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetLeftData

Gives the left side: name, level, HP, MP and the values.

```lua
GetLeftData() -> UIStatusDataLeft
```

**Gives** [UIStatusDataLeft](../structs.md#uistatusdataleft)

**Called by** 20 functions of the game's Blueprints, in `UIStatusCtrlDataObjBtl`, `WB_CharaStatus`, `BP_LvUpEvent`.

*From the game's own Blueprints that use it.*

### GetListMax

Counts the row.

```lua
GetListMax() -> integer
```

**Gives** integer

**Called by** 4 functions of the game's Blueprints, in `BP_CharaChanger_Result3`, `UIStatusCtrlDataObjBtl`, `WB_CharaStatus`.

*From the game's own Blueprints that use it.*

### GetModelSpawnTransform

Gives where the figure stands in the window.

```lua
GetModelSpawnTransform() -> Transform
```

**Gives** [Transform](../engine/values.md#transform)

**Called by** 1 function of the game's Blueprints, in `UIStatusCtrlDataObjBtl`.

*From the game's own Blueprints that use it.*

### GetNextSkillLv

Gives the level at which the demon learns its next skill.

```lua
GetNextSkillLv() -> integer
```

**Gives** integer

**Called by** 6 functions of the game's Blueprints, in `WB_CharaStatus`.

*Read in its code. From the game's own Blueprints that use it.*

### GetPageType

Tells which page is shown.

```lua
GetPageType() -> E_UI_STATUS_PAGE_TYPE
```

**Gives** [E_UI_STATUS_PAGE_TYPE](../enums.md#e_ui_status_page_type)

**Called by** 12 functions of the game's Blueprints, in `BP_StatusUICtrl`, `WB_CharaStatus`.

*Read in its code. From the game's own Blueprints that use it.*

### GetParentSkill

Gives a skill the fusion can hand on.

```lua
GetParentSkill(Index: integer) -> UIStatusSlotItemData
```

| Takes | Type | |
| --- | --- | --- |
| `Index` | integer | which |

**Gives** [UIStatusSlotItemData](../structs.md#uistatusslotitemdata)

**Called by** no Blueprint of the game.

*Read in its code.*

### GetParentSkillMax

Counts them.

```lua
GetParentSkillMax() -> integer
```

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `WB_CharaStatus`.

*From the game's own Blueprints that use it.*

### GetRightSlotMax

Counts the lines of the right side.

```lua
GetRightSlotMax(pageType: E_UI_STATUS_PAGE_TYPE) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `pageType` | [E_UI_STATUS_PAGE_TYPE](../enums.md#e_ui_status_page_type) | the page |

**Gives** integer

**Called by** 8 functions of the game's Blueprints, in `BP_StatusUICtrl`, `WB_CharaStatus`, `BP_LvUpEvent`.

*Read in its code. From the game's own Blueprints that use it.*

### GetShowFlag

Gives which parts of the window are shown.

```lua
GetShowFlag() -> integer
```

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_StatusUICtrl`.

*From the game's own Blueprints that use it.*

### GetUISlotDataParent

Gives what a line of them shows.

```lua
GetUISlotDataParent(Offset: integer, IndexOnUI: integer) -> UIStatusSlotItemData
```

| Takes | Type | |
| --- | --- | --- |
| `Offset` | integer | the first line shown |
| `IndexOnUI` | integer | the place on the screen |

**Gives** [UIStatusSlotItemData](../structs.md#uistatusslotitemdata)

**Called by** 1 function of the game's Blueprints, in `WB_CharaStatus`.

*Read in its code. From the game's own Blueprints that use it.*

### GetUISlotDataRight

Gives what a line of the right side shows.

```lua
GetUISlotDataRight(totalIndex: integer, pageType: E_UI_STATUS_PAGE_TYPE) -> UIStatusSlotItemData
```

| Takes | Type | |
| --- | --- | --- |
| `totalIndex` | integer | the line |
| `pageType` | [E_UI_STATUS_PAGE_TYPE](../enums.md#e_ui_status_page_type) | the page |

**Gives** [UIStatusSlotItemData](../structs.md#uistatusslotitemdata)

**Called by** 10 functions of the game's Blueprints, in `WB_CharaStatus`.

*Read in its code.*

### GetUpParam

Gives what a level up added.

```lua
GetUpParam() -> UIStatusDataUpParam
```

**Gives** [UIStatusDataUpParam](../structs.md#uistatusdataupparam)

**Called by** 17 functions of the game's Blueprints, in `WB_CharaStatus`.

*From the game's own Blueprints that use it.*

### IsAlreadySpawnedMode

Tells whether the figure stands there already.

```lua
IsAlreadySpawnedMode() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### IsCursorIndex

Tells whether the cursor is on a line.

```lua
IsCursorIndex(pageType: E_UI_STATUS_PAGE_TYPE, Offset: integer, Index: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `pageType` | [E_UI_STATUS_PAGE_TYPE](../enums.md#e_ui_status_page_type) | the page |
| `Offset` | integer | the first line shown |
| `Index` | integer | the place on the screen |

**Gives** boolean

**Called by** 5 functions of the game's Blueprints, in `WB_CharaStatus`.

*Read in its code. From the game's own Blueprints that use it.*

### IsDevilUnknown

The Blueprint answers whether a demon must stay unknown.

```lua
IsDevilUnknown(relativePosition: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `relativePosition` | integer | how far from the one shown: 0 for itself, 1 for the next, -1 for the one before |

**Gives** boolean

**Called by** 6 functions of the game's Blueprints, in `BP_StatusUICtrl`, `WB_CharaStatus`.

*Only from its name and types: a guess.*

### IsDyingMotion

The Blueprint answers whether it is shown weak: with a quarter of its HP or less.

```lua
IsDyingMotion() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CharaChanger_Battle2`.

*Only from its name and types: a guess.*

### IsEmptyStatusData

Tells whether it is empty.

```lua
IsEmptyStatusData() -> boolean
```

**Gives** boolean

**Called by** 2 functions of the game's Blueprints, in `WB_CharaStatus`.

*Read in its code. From the game's own Blueprints that use it.*

### IsExistFocusanbeSlot_Right

Tells whether there is such a line between two.

```lua
IsExistFocusanbeSlot_Right(betA: integer, betB: integer, pageType: E_UI_STATUS_PAGE_TYPE) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `betA` | integer | one line |
| `betB` | integer | the other line |
| `pageType` | [E_UI_STATUS_PAGE_TYPE](../enums.md#e_ui_status_page_type) | the page |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### IsFocusableSlot_Right

Tells whether the cursor can stand on a line.

```lua
IsFocusableSlot_Right(totalIndex: integer, pageType: E_UI_STATUS_PAGE_TYPE) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `totalIndex` | integer | the line |
| `pageType` | [E_UI_STATUS_PAGE_TYPE](../enums.md#e_ui_status_page_type) | the page |

**Gives** boolean

**Called by** 6 functions of the game's Blueprints, in `BP_StatusUICtrl`, `BP_LvUpEvent`.

*Read in its code. From the game's own Blueprints that use it.*

### IsParentCursorIndex

Tells whether the cursor is on a line of them.

```lua
IsParentCursorIndex(Offset: integer, Index: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Offset` | integer | the first line shown |
| `Index` | integer | the place on the screen |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `WB_CharaStatus`.

*Read in its code. From the game's own Blueprints that use it.*

### IsSelectableSrc_ForCtrl

The Blueprint answers whether a skill can be moved.

```lua
IsSelectableSrc_ForCtrl(totalIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `totalIndex` | integer | the line |

**Gives** boolean

**Called by** 3 functions of the game's Blueprints, in `BP_StatusUICtrl`.

*Only from its name and types: a guess.*

### IsSwitchableKamui_ForCtrl

The Blueprint answers whether a passive skill of the protagonist can be turned on or off.

```lua
IsSwitchableKamui_ForCtrl(totalIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `totalIndex` | integer | the line |

**Gives** boolean

**Called by** 2 functions of the game's Blueprints, in `BP_StatusUICtrl`.

*Only from its name and types: a guess.*

### IsUtsusemiStatusData

Tells whether an Essence is shown.

```lua
IsUtsusemiStatusData() -> boolean
```

**Gives** boolean

**Called by** 2 functions of the game's Blueprints, in `WB_CharaStatus`.

*Read in its code. From the game's own Blueprints that use it.*

### JumpBeforePage

The Blueprint goes to the page before.

```lua
JumpBeforePage()
```

**Called by** 1 function of the game's Blueprints, in `BP_StatusUICtrl`.

*Only from its name and types: a guess.*

### JumpFirstPage

The Blueprint goes to the first page.

```lua
JumpFirstPage()
```

**Called by** 1 function of the game's Blueprints, in `BP_StatusUICtrl`.

*Only from its name and types: a guess.*

### JumpNextPage

The Blueprint goes to the next page.

```lua
JumpNextPage()
```

**Called by** 1 function of the game's Blueprints, in `BP_StatusUICtrl`.

*Only from its name and types: a guess.*

### MakeSatanMagatsuhiSkillList

Lists the Magatsuhi skills of Satan with the one it took from you.

```lua
MakeSatanMagatsuhiSkillList(stealSkillId: integer) -> magaSkills: list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `stealSkillId` | integer | the one it took |

**Gives** `magaSkills` (list of integer)

**Called by** 1 function of the game's Blueprints, in `UIStatusCtrlDataObjBtl`.

*Read in its code. From the game's own Blueprints that use it.*

### PrepareBibleData

Reads the numbers of a demon as it is in the Compendium.

```lua
PrepareBibleData(DevilID: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the demon |

**Called by** no Blueprint of the game.

*Read in its code.*

### PrepareDevilBaseData

Reads the numbers of a demon as the game made it.

```lua
PrepareDevilBaseData(DevilID: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the demon |

**Called by** no Blueprint of the game.

*Read in its code.*

### PrepareEnemyData

Reads the numbers of an enemy.

```lua
PrepareEnemyData(DevilID: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the demon |

**Called by** no Blueprint of the game.

*Read in its code.*

### PrepareNkmData

Reads the numbers of a demon in the party.

```lua
PrepareNkmData(NkmIndex: integer, upLv: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | its number in the party; -1 for the protagonist |
| `upLv` | integer | how many levels it just gained |

**Called by** no Blueprint of the game.

*Read in its code.*

### PreparePlayerData

Reads the protagonist's numbers.

```lua
PreparePlayerData()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### ResetSkipList

Works out again which lines are headings.

```lua
ResetSkipList(pageType: E_UI_STATUS_PAGE_TYPE)
```

| Takes | Type | |
| --- | --- | --- |
| `pageType` | [E_UI_STATUS_PAGE_TYPE](../enums.md#e_ui_status_page_type) | the page |

**Called by** 3 functions of the game's Blueprints, in `BP_StatusUICtrl`, `BP_LvUpEvent`.

*Read in its code. From the game's own Blueprints that use it.*

### ScrollBarRate_Condition

Gives where the bar is, for the effects.

```lua
ScrollBarRate_Condition(Offset: integer) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `Offset` | integer | the first line shown |

**Gives** 0 to 1

**Called by** 1 function of the game's Blueprints, in `WB_CharaStatus`.

*Read in its code. From the game's own Blueprints that use it.*

### ScrollBarRate_Parent

Gives where the bar is, for the skills a fusion can hand on.

```lua
ScrollBarRate_Parent(Offset: integer) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `Offset` | integer | the first line shown |

**Gives** 0 to 1

**Called by** 1 function of the game's Blueprints, in `WB_CharaStatus`.

*Read in its code. From the game's own Blueprints that use it.*

### ScrollBarRate_Skill

Gives where the bar is, for the skills.

```lua
ScrollBarRate_Skill(Offset: integer) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `Offset` | integer | the first line shown |

**Gives** 0 to 1

**Called by** 1 function of the game's Blueprints, in `WB_CharaStatus`.

*Read in its code. From the game's own Blueprints that use it.*

### SetCurrent

Shows another one.

```lua
SetCurrent(newCurrent: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `newCurrent` | integer | its number in the row |

**Called by** 9 functions of the game's Blueprints, in `UIStatusCtrlDataObjBtl`, `BP_CampCharaPanelCtrl`, `BP_UniteCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### SetEmptyStatusData

Shows an empty window.

```lua
SetEmptyStatusData()
```

**Called by** 4 functions of the game's Blueprints, in `UIStatusCtrlDataObjBtl`, `BP_UniteCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### SubCurrent

Shows the one before.

```lua
SubCurrent()
```

**Called by** 5 functions of the game's Blueprints, in `BP_StatusUICtrl`, `UIStatusCtrlDataObjBtl`.

*From the game's own Blueprints that use it.*

### SwapSkillData

The Blueprint exchanges two skills.

```lua
SwapSkillData(targetIndex_1: integer, targetIndex_2: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `targetIndex_1` | integer | the first line |
| `targetIndex_2` | integer | the second line |

**Called by** 1 function of the game's Blueprints, in `BP_StatusUICtrl`.

*Only from its name and types: a guess.*

### SwitchKamui_ForCtrl

The Blueprint turns it on or off.

```lua
SwitchKamui_ForCtrl(targetIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `targetIndex` | integer | the line |

**Called by** 1 function of the game's Blueprints, in `BP_StatusUICtrl`.

*Only from its name and types: a guess.*

### UpdateCurrent

Reads the numbers of one of the row.

```lua
UpdateCurrent(Index: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `Index` | integer | its number in the row |

**Called by** no Blueprint of the game.

*Read in its code.*

### UpdateDropAndCondCursor

Puts the cursor on another line of the drops or the effects.

```lua
UpdateDropAndCondCursor(newTotalIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `newTotalIndex` | integer | the line |

**Gives** whether anything changed

**Called by** 1 function of the game's Blueprints, in `BP_StatusUICtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### UpdateSkillCursor

Puts the cursor on another skill.

```lua
UpdateSkillCursor(Index_New: integer, Index_Hold: integer) -> IsChanged: boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Index_New` | integer | the line |
| `Index_Hold` | integer | the line of the skill that is being moved |

**Gives** whether anything changed

**Called by** 10 functions of the game's Blueprints, in `BP_StatusUICtrl`, `BP_LvUpEvent`.

*Read in its code.*

### UseCharaChangeUI

Tells whether one can turn to another demon.

```lua
UseCharaChangeUI() -> boolean
```

**Gives** boolean

**Called by** 2 functions of the game's Blueprints, in `WB_CharaStatus`.

*Read in its code.*

### UseFluctuation

Tells whether raised and lowered values are shown.

```lua
UseFluctuation() -> boolean
```

**Gives** boolean

**Called by** 2 functions of the game's Blueprints, in `WB_CharaStatus`.

*Read in its code.*

### UseLevelUpParts

The Blueprint answers whether the parts for a level up are shown.

```lua
UseLevelUpParts() -> boolean
```

**Gives** boolean

**Called by** 7 functions of the game's Blueprints, in `WB_CharaStatus`.

*Only from its name and types: a guess.*

### UseLvUpGimmerParts

The Blueprint answers whether they glitter.

```lua
UseLvUpGimmerParts() -> boolean
```

**Gives** boolean

**Called by** 5 functions of the game's Blueprints, in `WB_CharaStatus`.

*Only from its name and types: a guess.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `m_Current` | integer | who the status screen shows | `UIStatusCtrlDataObjBtl` |
| `m_CharaRefList` | list of Actor | all it goes through | `UIStatusCtrlDataObjBtl` |
