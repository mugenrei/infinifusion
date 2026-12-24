# The list of skills

`/Script/Project.CampSkillCtrlBase`, a kind of `Actor`.

The window with skills: the menu's "Skills", the skills of a demon in the status window, of a fusion's result, of the Compendium, of an analysed enemy and of an Essence. The Blueprint is `BP_CampSkillCtrl_C`. It shows 8 at once.

A skill's place on the screen is 0 to 7; its number in the list is that plus how far the list is scrolled.

| Function | What it does |
| --- | --- |
| [`BackUpForSortSkillData`](#backupforsortskilldata) | Remembers the skill under the cursor before sorting. |
| [`BIEPanelSkillDarkMaskDispOff`](#biepanelskilldarkmaskdispoff) | The Blueprint lights a line. |
| [`BIEPanelSkillDarkMaskDispOn`](#biepanelskilldarkmaskdispon) | The Blueprint darkens a line. |
| [`BIEPanelSkillNoDataTextDispOff`](#biepanelskillnodatatextdispoff) | The Blueprint takes that away. |
| [`BIEPanelSkillNoDataTextDispOn`](#biepanelskillnodatatextdispon) | The Blueprint writes that there are no skills. |
| [`BIESetBlankPanel`](#biesetblankpanel) | The Blueprint draws an empty line. |
| [`BIESetInitializeCursorAnimation`](#biesetinitializecursoranimation) | The Blueprint puts the cursor's animation back. |
| [`BIESetInitializeListAnimation`](#biesetinitializelistanimation) | The Blueprint makes a line ready to come in. |
| [`BIESetMagatsuhiGaugeAnimation`](#biesetmagatsuhigaugeanimation) | The Blueprint shows the Magatsuhi gauge. |
| [`BIESetMagatsuhiPanel`](#biesetmagatsuhipanel) | The Blueprint draws a line with a Magatsuhi skill. |
| [`BIESetSkillCost`](#biesetskillcost) | The Blueprint writes what it costs. |
| [`BIESetSkillCursorAnimation`](#biesetskillcursoranimation) | The Blueprint shows or hides the cursor on a line. |
| [`BIESetSkillCursorAnimationByUseAnimeType`](#biesetskillcursoranimationbyuseanimetype) | The Blueprint shows the cursor while a skill is used. |
| [`BIESetSkillName`](#biesetskillname) | The Blueprint writes a skill's name. |
| [`BIESetSkillNameColor`](#biesetskillnamecolor) | The Blueprint colours it. |
| [`BIESetSkillPanel`](#biesetskillpanel) | The Blueprint draws a line with a skill. |
| [`BIESetSkillPanelFaceIconColor`](#biesetskillpanelfaceiconcolor) | The Blueprint colours the face of a line. |
| [`BIESetSkillSelectCursorAnimation`](#biesetskillselectcursoranimation) | The Blueprint shows that a line was chosen. |
| [`BIESetUniquePanel`](#biesetuniquepanel) | The Blueprint draws a line with a unique skill. |
| [`BIESetUseTypeWidget`](#biesetusetypewidget) | The Blueprint shows the kind of use. |
| [`BIESkillPanelDispOff`](#bieskillpaneldispoff) | The Blueprint hides a line. |
| [`BIESkillPanelDispOn`](#bieskillpaneldispon) | The Blueprint shows a line. |
| [`BIEStopListAnimationWidget`](#biestoplistanimationwidget) | The Blueprint ends the lines' animation. |
| [`CalcCanBeUseSkill`](#calccanbeuseskill) | Works out for 20 skills of the list whether they can be used. The window calls it once per picture, so a long list does not make the game wait. |
| [`CalcScrollBarClicked`](#calcscrollbarclicked) | Works out how far a click on the bar scrolls. |
| [`CanBeUsedSelectedSkill`](#canbeusedselectedskill) | Tells whether the skill under the cursor can be used now. |
| [`ChangeSortAscending`](#changesortascending) | Turns the direction around. |
| [`CreateAnalyzeMagatsuhiSkillList`](#createanalyzemagatsuhiskilllist) | Lists the Magatsuhi skills of an analysed enemy. |
| [`CreateAnalyzeSkillList`](#createanalyzeskilllist) | Lists the skills of an analysed enemy. |
| [`CreateDevilBookMagatsuhiSkillList`](#createdevilbookmagatsuhiskilllist) | Lists the Magatsuhi skills of a demon of the Compendium. |
| [`CreateDevilBookSkillList`](#createdevilbookskilllist) | Lists the skills of a demon of the Compendium. |
| [`CreateFusionResultMagatsuhiSkillList`](#createfusionresultmagatsuhiskilllist) | Lists the Magatsuhi skills of a fusion's result. |
| [`CreateFusionResultSkillList`](#createfusionresultskilllist) | Lists the skills of a fusion's result. |
| [`CreatePartyMagatsuhiSkillList`](#createpartymagatsuhiskilllist) | Lists the Magatsuhi skills of somebody in the party. |
| [`CreatePartySkillList`](#createpartyskilllist) | Lists the skills of somebody in the party. |
| [`CreateSkillList`](#createskilllist) | Lists the skills the party can use from the menu. |
| [`CreateUtsusemiSkillList`](#createutsusemiskilllist) | Lists the skills an Essence gives. |
| [`CreateUtsusemiSkillListForCampOnly`](#createutsusemiskilllistforcamponly) | The same for the menu. |
| [`DeleteSkillList`](#deleteskilllist) | Empties the list. |
| [`GetCanBeUseSkillNumber`](#getcanbeuseskillnumber) | Gives how many it does at once: 20. |
| [`GetCursorDispIndex`](#getcursordispindex) | Gives where the cursor is on the screen. |
| [`GetCursorListIndex`](#getcursorlistindex) | Gives its number in the list. |
| [`GetCursorNkmIndex`](#getcursornkmindex) | Gives whose skill it is: the number in the party. |
| [`GetCursorSkillId`](#getcursorskillid) | Gives the skill under the cursor. |
| [`GetMagatsuhiGaugeMode`](#getmagatsuhigaugemode) | Tells whether the gauge is shown as full. |
| [`GetReasonForCansel`](#getreasonforcansel) | Tells why the last one could not be used. |
| [`GetSkillDisplayNumber`](#getskilldisplaynumber) | Counts the visible ones. |
| [`GetSortAscending`](#getsortascending) | Tells the direction of sorting. |
| [`GetSortType`](#getsorttype) | Tells by what the list is sorted. |
| [`GetUseSkillCount`](#getuseskillcount) | Counts the skills in the list. |
| [`GetUtsusemiCursorDispIndex`](#getutsusemicursordispindex) | Gives where that cursor is on the screen. |
| [`GetUtsusemiCursorListIndex`](#getutsusemicursorlistindex) | Gives its number in the list. |
| [`GetUtsusemiCursorSkillId`](#getutsusemicursorskillid) | Gives the skill of the Essence under the cursor. |
| [`GetUtsusemiSkillCount`](#getutsusemiskillcount) | Counts the skills of the Essence. |
| [`InitializeMagatsuhiGauge`](#initializemagatsuhigauge) | Shows the Magatsuhi gauge: full from 100. |
| [`InitializeSkillListCursor`](#initializeskilllistcursor) | Puts the cursor and the scrolling back to the start. |
| [`IsListAnimation`](#islistanimation) | Tells whether they are coming in. |
| [`MoveCursor`](#movecursor) | Moves the cursor and scrolls if needed. |
| [`MoveCursorOffset`](#movecursoroffset) | Scrolls the list with the mouse wheel. |
| [`MoveSortType`](#movesorttype) | Goes to another way of sorting. |
| [`MoveUtsusemiCursor`](#moveutsusemicursor) | Moves that cursor. |
| [`ResetMovingCursor`](#resetmovingcursor) | Notes that it stopped. |
| [`ResetSortMovingCursor`](#resetsortmovingcursor) | Notes that it stopped. |
| [`RestartUtsusemiSkillList`](#restartutsusemiskilllist) | Lights a line of the Essence again after a question was answered. |
| [`SetAnalyzeDevilId`](#setanalyzedevilid) | Sets which enemy is shown. |
| [`SetAnalyzeSkillPanel`](#setanalyzeskillpanel) | Draws the skills of an analysed enemy. |
| [`SetDevilBookSkillPanel`](#setdevilbookskillpanel) | Draws the skills of a demon of the Compendium. |
| [`SetFusionResultSkillPanel`](#setfusionresultskillpanel) | Draws the skills of a fusion's result. |
| [`SetMovingCursor`](#setmovingcursor) | Notes that the cursor moves. |
| [`SetPartySkillPanel`](#setpartyskillpanel) | Draws the skills of somebody in the party. |
| [`SetSelectedDarkmaskOff`](#setselecteddarkmaskoff) | Lights them again. |
| [`SetSelectedDarkmaskOn`](#setselecteddarkmaskon) | Darkens every line but the chosen one. |
| [`SetSkillPanel`](#setskillpanel) | Draws the visible skills. |
| [`SetSkillPanelPositionBySelectSkill`](#setskillpanelpositionbyselectskill) | Puts the cursor on it again after sorting. |
| [`SetSortAscending`](#setsortascending) | Sets the direction of sorting. |
| [`SetSortMovingCursor`](#setsortmovingcursor) | Notes that the cursor of the sorting moves. |
| [`SetSortSkillList`](#setsortskilllist) | Sorts the list. |
| [`SetSortType`](#setsorttype) | Sets by what the list is sorted. |
| [`SetUtsusemiDevilId`](#setutsusemidevilid) | Sets whose Essence is shown. |
| [`SetUtsusemiSkillPanel`](#setutsusemiskillpanel) | Draws the skills of an Essence. |
| [`StartFadeOutListAnimation`](#startfadeoutlistanimation) | Lets the lines go away. |
| [`StartListAnimation`](#startlistanimation) | Lets the lines come in, one after the other. |
| [`StartUseSkillListAnimation`](#startuseskilllistanimation) | Lets the lines come back after a skill was used. |
| [`StopListAnimation`](#stoplistanimation) | Ends that. |
| [`UpdateSkillListAnimation`](#updateskilllistanimation) | Changes how the lines look. |

### BackUpForSortSkillData

Remembers the skill under the cursor before sorting.

```lua
BackUpForSortSkillData() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampSkillCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### BIEPanelSkillDarkMaskDispOff

The Blueprint lights a line.

```lua
BIEPanelSkillDarkMaskDispOff(InIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the line, 0 to 7 |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIEPanelSkillDarkMaskDispOn

The Blueprint darkens a line.

```lua
BIEPanelSkillDarkMaskDispOn(InIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the line, 0 to 7 |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIEPanelSkillNoDataTextDispOff

The Blueprint takes that away.

```lua
BIEPanelSkillNoDataTextDispOff()
```

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIEPanelSkillNoDataTextDispOn

The Blueprint writes that there are no skills.

```lua
BIEPanelSkillNoDataTextDispOn(InHelpMessage: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `InHelpMessage` | boolean | true to say it in the help line too |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIESetBlankPanel

The Blueprint draws an empty line.

```lua
BIESetBlankPanel(InIndex: integer, InBlankType: integer, InFaceIconId: integer, InUseSkill: integer, InDispOnFlag: boolean, InDispOnFaceIcon: boolean, InDispOnMagatsuhi: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the line, 0 to 7 |
| `InBlankType` | integer | which kind of empty |
| `InFaceIconId` | integer | whose face |
| `InUseSkill` | integer | whether it can be used |
| `InDispOnFlag` | boolean | true to show it |
| `InDispOnFaceIcon` | boolean | true with the face |
| `InDispOnMagatsuhi` | boolean | true for a Magatsuhi line |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIESetInitializeCursorAnimation

The Blueprint puts the cursor's animation back.

```lua
BIESetInitializeCursorAnimation(InIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the line, 0 to 7 |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIESetInitializeListAnimation

The Blueprint makes a line ready to come in.

```lua
BIESetInitializeListAnimation(InIndex: integer, InType: integer, InCursorOn: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the line, 0 to 7 |
| `InType` | integer | which look |
| `InCursorOn` | boolean | true with the cursor |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIESetMagatsuhiGaugeAnimation

The Blueprint shows the Magatsuhi gauge.

```lua
BIESetMagatsuhiGaugeAnimation(InMode: integer, InRatio: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InMode` | integer | 1 for full |
| `InRatio` | integer | how full, in percent |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIESetMagatsuhiPanel

The Blueprint draws a line with a Magatsuhi skill.

```lua
BIESetMagatsuhiPanel(InIndex: integer, InSkillId: integer, InFaceIconId: integer, InCost: integer, InUseSkill: integer, InTekiseiParam: integer, InUseType: integer, InDispOnFlag: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the line, 0 to 7 |
| `InSkillId` | integer | the skill |
| `InFaceIconId` | integer | whose face |
| `InCost` | integer | what it costs |
| `InUseSkill` | integer | whether it can be used |
| `InTekiseiParam` | integer | the potential |
| `InUseType` | integer | the kind of use |
| `InDispOnFlag` | boolean | true to show it |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIESetSkillCost

The Blueprint writes what it costs.

```lua
BIESetSkillCost(InIndex: integer, InSkillCost: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the line, 0 to 7 |
| `InSkillCost` | integer | MP |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIESetSkillCursorAnimation

The Blueprint shows or hides the cursor on a line.

```lua
BIESetSkillCursorAnimation(InIndex: integer, InType: integer, InAnimeType: integer, InCursorOn: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the line, 0 to 7 |
| `InType` | integer | which look |
| `InAnimeType` | integer | which animation |
| `InCursorOn` | boolean | true to show it |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIESetSkillCursorAnimationByUseAnimeType

The Blueprint shows the cursor while a skill is used.

```lua
BIESetSkillCursorAnimationByUseAnimeType(InIndex: integer, InType: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the line, 0 to 7 |
| `InType` | integer | which look |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIESetSkillName

The Blueprint writes a skill's name.

```lua
BIESetSkillName(InIndex: integer, InSkillId: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the line, 0 to 7 |
| `InSkillId` | integer | the skill |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIESetSkillNameColor

The Blueprint colours it.

```lua
BIESetSkillNameColor(InIndex: integer, InUseSkill: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the line, 0 to 7 |
| `InUseSkill` | integer | whether it can be used |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIESetSkillPanel

The Blueprint draws a line with a skill.

```lua
BIESetSkillPanel(InIndex: integer, InSkillId: integer, InFaceIconId: integer, InCost: integer, InUseSkill: integer, InTekiseiParam: integer, InUseType: integer, InDispOnFlag: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the line, 0 to 7 |
| `InSkillId` | integer | the skill |
| `InFaceIconId` | integer | whose face |
| `InCost` | integer | what it costs |
| `InUseSkill` | integer | whether it can be used |
| `InTekiseiParam` | integer | the potential |
| `InUseType` | integer | the kind of use |
| `InDispOnFlag` | boolean | true to show it |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIESetSkillPanelFaceIconColor

The Blueprint colours the face of a line.

```lua
BIESetSkillPanelFaceIconColor(InIndex: integer, InType: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the line, 0 to 7 |
| `InType` | integer | which colour |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIESetSkillSelectCursorAnimation

The Blueprint shows that a line was chosen.

```lua
BIESetSkillSelectCursorAnimation(InIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the line, 0 to 7 |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIESetUniquePanel

The Blueprint draws a line with a unique skill.

```lua
BIESetUniquePanel(InIndex: integer, InSkillId: integer, InFaceIconId: integer, InCost: integer, InUseSkill: integer, InTekiseiParam: integer, InUseType: integer, InDispOnFlag: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the line, 0 to 7 |
| `InSkillId` | integer | the skill |
| `InFaceIconId` | integer | whose face |
| `InCost` | integer | what it costs |
| `InUseSkill` | integer | whether it can be used |
| `InTekiseiParam` | integer | the potential |
| `InUseType` | integer | the kind of use |
| `InDispOnFlag` | boolean | true to show it |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIESetUseTypeWidget

The Blueprint shows the kind of use.

```lua
BIESetUseTypeWidget(InIndex: integer, InUseType: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the line, 0 to 7 |
| `InUseType` | integer | the kind of use |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIESkillPanelDispOff

The Blueprint hides a line.

```lua
BIESkillPanelDispOff(InIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the line, 0 to 7 |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIESkillPanelDispOn

The Blueprint shows a line.

```lua
BIESkillPanelDispOn(InIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the line, 0 to 7 |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIEStopListAnimationWidget

The Blueprint ends the lines' animation.

```lua
BIEStopListAnimationWidget()
```

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### CalcCanBeUseSkill

Works out for 20 skills of the list whether they can be used. The window calls it once per picture, so a long list does not make the game wait.

```lua
CalcCanBeUseSkill(InNumber: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InNumber` | integer | the first of the 20 |

**Gives** true once the list is done

**Called by** 1 function of the game's Blueprints, in `BP_CampSkillCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CalcScrollBarClicked

Works out how far a click on the bar scrolls.

```lua
CalcScrollBarClicked(InRate: number) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InRate` | number | where on the bar, 0 to 1 |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_CampSkillCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CanBeUsedSelectedSkill

Tells whether the skill under the cursor can be used now.

```lua
CanBeUsedSelectedSkill() -> integer
```

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_CampSkillCtrl`.

*From the game's own Blueprints that use it.*

### ChangeSortAscending

Turns the direction around.

```lua
ChangeSortAscending() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### CreateAnalyzeMagatsuhiSkillList

Lists the Magatsuhi skills of an analysed enemy.

```lua
CreateAnalyzeMagatsuhiSkillList(InDevilId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InDevilId` | integer | the demon |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampSkillCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CreateAnalyzeSkillList

Lists the skills of an analysed enemy.

```lua
CreateAnalyzeSkillList(InDevilId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InDevilId` | integer | the demon |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampSkillCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CreateDevilBookMagatsuhiSkillList

Lists the Magatsuhi skills of a demon of the Compendium.

```lua
CreateDevilBookMagatsuhiSkillList(InDevilId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InDevilId` | integer | the demon |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampSkillCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CreateDevilBookSkillList

Lists the skills of a demon of the Compendium.

```lua
CreateDevilBookSkillList(InDevilId: integer, InDevilBookType: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InDevilId` | integer | the demon |
| `InDevilBookType` | integer | 0 as the game made it, 1 as it was written in |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampSkillCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CreateFusionResultMagatsuhiSkillList

Lists the Magatsuhi skills of a fusion's result.

```lua
CreateFusionResultMagatsuhiSkillList(InDevilId: integer, bInUnknown: boolean) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InDevilId` | integer | the demon |
| `bInUnknown` | boolean | true to hide them |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampSkillCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CreateFusionResultSkillList

Lists the skills of a fusion's result.

```lua
CreateFusionResultSkillList(InDevilId: integer, bInUnknown: boolean) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InDevilId` | integer | the demon |
| `bInUnknown` | boolean | true to hide them, for a demon you have not made yet |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampSkillCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CreatePartyMagatsuhiSkillList

Lists the Magatsuhi skills of somebody in the party.

```lua
CreatePartyMagatsuhiSkillList(InNkmIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InNkmIndex` | integer | the demon's number in the party |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampSkillCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CreatePartySkillList

Lists the skills of somebody in the party.

```lua
CreatePartySkillList(InNkmIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InNkmIndex` | integer | the demon's number in the party |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampSkillCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CreateSkillList

Lists the skills the party can use from the menu.

```lua
CreateSkillList() -> boolean
```

**Gives** boolean

**Called by** 2 functions of the game's Blueprints, in `BP_CampSkillCtrl`.

*From the game's own Blueprints that use it.*

### CreateUtsusemiSkillList

Lists the skills an Essence gives.

```lua
CreateUtsusemiSkillList() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampSkillCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CreateUtsusemiSkillListForCampOnly

The same for the menu.

```lua
CreateUtsusemiSkillListForCampOnly() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampSkillCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### DeleteSkillList

Empties the list.

```lua
DeleteSkillList() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampSkillCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetCanBeUseSkillNumber

Gives how many it does at once: 20.

```lua
GetCanBeUseSkillNumber() -> integer
```

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_CampSkillCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetCursorDispIndex

Gives where the cursor is on the screen.

```lua
GetCursorDispIndex() -> integer
```

**Gives** integer

**Called by** 4 functions of the game's Blueprints, in `BP_CampSkillCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetCursorListIndex

Gives its number in the list.

```lua
GetCursorListIndex() -> integer
```

**Gives** integer

**Called by** 2 functions of the game's Blueprints, in `BP_CampSkillCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetCursorNkmIndex

Gives whose skill it is: the number in the party.

```lua
GetCursorNkmIndex() -> integer
```

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_CampSkillCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetCursorSkillId

Gives the skill under the cursor.

```lua
GetCursorSkillId() -> integer
```

**Gives** integer

**Called by** 2 functions of the game's Blueprints, in `BP_CampSkillCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetMagatsuhiGaugeMode

Tells whether the gauge is shown as full.

```lua
GetMagatsuhiGaugeMode() -> integer
```

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_CampSkillCtrl`.

*From the game's own Blueprints that use it.*

### GetReasonForCansel

Tells why the last one could not be used.

```lua
GetReasonForCansel() -> E_CAMPSKILLLIST_CANSELTYPE
```

**Gives** `"ESTMA"` and `"RIBERAMA"`: the effect of that skill is already there

**Called by** 3 functions of the game's Blueprints, in `BP_CampSkillCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetSkillDisplayNumber

Counts the visible ones.

```lua
GetSkillDisplayNumber() -> integer
```

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_CampSkillCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetSortAscending

Tells the direction of sorting.

```lua
GetSortAscending() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### GetSortType

Tells by what the list is sorted.

```lua
GetSortType() -> integer
```

**Gives** integer

**Called by** 2 functions of the game's Blueprints, in `BP_CampSkillCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetUseSkillCount

Counts the skills in the list.

```lua
GetUseSkillCount() -> integer
```

**Gives** integer

**Called by** 3 functions of the game's Blueprints, in `BP_CampSkillCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetUtsusemiCursorDispIndex

Gives where that cursor is on the screen.

```lua
GetUtsusemiCursorDispIndex() -> integer
```

**Gives** integer

**Called by** 2 functions of the game's Blueprints, in `BP_CampSkillCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetUtsusemiCursorListIndex

Gives its number in the list.

```lua
GetUtsusemiCursorListIndex() -> integer
```

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_CampSkillCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetUtsusemiCursorSkillId

Gives the skill of the Essence under the cursor.

```lua
GetUtsusemiCursorSkillId() -> integer
```

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_CampSkillCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetUtsusemiSkillCount

Counts the skills of the Essence.

```lua
GetUtsusemiSkillCount() -> integer
```

**Gives** integer

**Called by** 2 functions of the game's Blueprints, in `BP_CampSkillCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### InitializeMagatsuhiGauge

Shows the Magatsuhi gauge: full from 100.

```lua
InitializeMagatsuhiGauge() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampSkillCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### InitializeSkillListCursor

Puts the cursor and the scrolling back to the start.

```lua
InitializeSkillListCursor() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampSkillCtrl`.

*From the game's own Blueprints that use it.*

### IsListAnimation

Tells whether they are coming in.

```lua
IsListAnimation() -> boolean
```

**Gives** boolean

**Called by** 2 functions of the game's Blueprints, in `BP_CampSkillCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### MoveCursor

Moves the cursor and scrolls if needed.

```lua
MoveCursor(InMoveCursor: integer, InScrollStartOffset: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InMoveCursor` | integer | how far |
| `InScrollStartOffset` | integer | the line from which the list scrolls instead |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_CampSkillCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### MoveCursorOffset

Scrolls the list with the mouse wheel.

```lua
MoveCursorOffset(InMoveCursor: integer, InScrollStartOffset: integer, InScrollLock: boolean) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InMoveCursor` | integer | how far |
| `InScrollStartOffset` | integer | the line from which the list scrolls instead |
| `InScrollLock` | boolean | true to stop at the end |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_CampSkillCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### MoveSortType

Goes to another way of sorting.

```lua
MoveSortType(InMoveSortType: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InMoveSortType` | integer | how far |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_CampSkillCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### MoveUtsusemiCursor

Moves that cursor.

```lua
MoveUtsusemiCursor(InMoveCursor: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InMoveCursor` | integer | how far |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_CampSkillCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### ResetMovingCursor

Notes that it stopped.

```lua
ResetMovingCursor(InType: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InType` | integer | 0 for the list, 1 for an Essence |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampSkillCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### ResetSortMovingCursor

Notes that it stopped.

```lua
ResetSortMovingCursor() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampSkillCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### RestartUtsusemiSkillList

Lights a line of the Essence again after a question was answered.

```lua
RestartUtsusemiSkillList(InIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the line |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampSkillCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetAnalyzeDevilId

Sets which enemy is shown.

```lua
SetAnalyzeDevilId(InDevilId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InDevilId` | integer | the demon |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampSkillCtrl`.

*From the game's own Blueprints that use it.*

### SetAnalyzeSkillPanel

Draws the skills of an analysed enemy.

```lua
SetAnalyzeSkillPanel(InType: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InType` | integer | not used |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampSkillCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetDevilBookSkillPanel

Draws the skills of a demon of the Compendium.

```lua
SetDevilBookSkillPanel(InType: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InType` | integer | not used |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampSkillCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetFusionResultSkillPanel

Draws the skills of a fusion's result.

```lua
SetFusionResultSkillPanel(InType: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InType` | integer | not used |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampSkillCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetMovingCursor

Notes that the cursor moves.

```lua
SetMovingCursor(InType: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InType` | integer | 0 for the list, 1 for an Essence |

**Gives** boolean

**Called by** 2 functions of the game's Blueprints, in `BP_CampSkillCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetPartySkillPanel

Draws the skills of somebody in the party.

```lua
SetPartySkillPanel(InType: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InType` | integer | not used |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampSkillCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetSelectedDarkmaskOff

Lights them again.

```lua
SetSelectedDarkmaskOff(InCanselType: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InCanselType` | integer | another number than 0 if the choice was taken back |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampSkillCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetSelectedDarkmaskOn

Darkens every line but the chosen one.

```lua
SetSelectedDarkmaskOn() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampSkillCtrl`.

*From the game's own Blueprints that use it.*

### SetSkillPanel

Draws the visible skills.

```lua
SetSkillPanel(InType: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InType` | integer | 0 to draw, another number to keep the cursor's line lit |

**Gives** boolean

**Called by** 3 functions of the game's Blueprints, in `BP_CampSkillCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetSkillPanelPositionBySelectSkill

Puts the cursor on it again after sorting.

```lua
SetSkillPanelPositionBySelectSkill() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampSkillCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetSortAscending

Sets the direction of sorting.

```lua
SetSortAscending(InAscending: boolean) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InAscending` | boolean | true for upwards |

**Gives** boolean

**Called by** 2 functions of the game's Blueprints, in `BP_CampSkillCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetSortMovingCursor

Notes that the cursor of the sorting moves.

```lua
SetSortMovingCursor() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampSkillCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetSortSkillList

Sorts the list.

```lua
SetSortSkillList(InSortType: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InSortType` | integer | the line of the sorting window, 0 to 3 |

**Gives** boolean

**Called by** 2 functions of the game's Blueprints, in `BP_CampSkillCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetSortType

Sets by what the list is sorted.

```lua
SetSortType(InSortType: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InSortType` | integer | the line of the sorting window, 0 to 3 |

**Gives** boolean

**Called by** 4 functions of the game's Blueprints, in `BP_CampSkillCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetUtsusemiDevilId

Sets whose Essence is shown.

```lua
SetUtsusemiDevilId(InDevilId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InDevilId` | integer | the demon |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampSkillCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetUtsusemiSkillPanel

Draws the skills of an Essence.

```lua
SetUtsusemiSkillPanel(InType: integer, InCursorType: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InType` | integer | 1 with the cursor, 0 without |
| `InCursorType` | integer | how the cursor looks |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampSkillCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### StartFadeOutListAnimation

Lets the lines go away.

```lua
StartFadeOutListAnimation() -> boolean
```

**Gives** boolean

**Called by** 2 functions of the game's Blueprints, in `BP_CampSkillCtrl`.

*From the game's own Blueprints that use it.*

### StartListAnimation

Lets the lines come in, one after the other.

```lua
StartListAnimation(InCursorAnimation: boolean, InMode: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InCursorAnimation` | boolean | true with the cursor |
| `InMode` | integer | how |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampSkillCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### StartUseSkillListAnimation

Lets the lines come back after a skill was used.

```lua
StartUseSkillListAnimation(InCursorAnimation: boolean, InCursorLoop: boolean, InDarkMaskOn: boolean) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InCursorAnimation` | boolean | true with the cursor |
| `InCursorLoop` | boolean | true if the cursor keeps blinking |
| `InDarkMaskOn` | boolean | true to darken the others |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampSkillCtrl`.

*From the game's own Blueprints that use it.*

### StopListAnimation

Ends that.

```lua
StopListAnimation() -> boolean
```

**Gives** boolean

**Called by** 2 functions of the game's Blueprints, in `BP_CampSkillCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### UpdateSkillListAnimation

Changes how the lines look.

```lua
UpdateSkillListAnimation(InType: integer, InCursorOn: boolean, InMode: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InType` | integer | which |
| `InCursorOn` | boolean | true with the cursor |
| `InMode` | integer | how |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampSkillCtrl`.

*Read in its code. From the game's own Blueprints that use it.*
