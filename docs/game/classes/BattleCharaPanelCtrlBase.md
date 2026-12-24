# The party panels

`/Script/Project.BattleCharaPanelCtrlBase`, a kind of `Actor`.

The windows of the battle that list fighters: the summon window, the choice of an ally for a skill or an item, the status window. The Blueprint `BP_BattleCharaPanelCtrl_C` draws them; this class keeps the list and works out where the cursor goes.

One list serves all of them. Places 0 to 3 are the four who fight; from 4 on comes the stock, up to 30 demons. The summon window shows 12 of the stock at once in rows of four, the status window 10 in rows of five. The offset is the number of the first one shown, so that place 4 with an offset of 8 is the ninth demon of the stock. In the status window the enemies follow from place 16, six of them. Nothing here changes who fights or what they can do; that is done with [the fighters](BattlePartySystemComponentBase.md) and [the party](../party_data.md).

| Function | What it does |
| --- | --- |
| [`AddPartyListFlag`](#addpartylistflag) | Marks a place of the list with one more property. |
| [`BIEResetSupportIcon`](#bieresetsupporticon) | Takes such a sign away. |
| [`BIESetBattleCharaPanelFadeOutPanelAnimation`](#biesetbattlecharapanelfadeoutpanelanimation) | Lets one panel of the party disappear. |
| [`BIESetBattleCharaPanelUnselectablePanelOff`](#biesetbattlecharapanelunselectablepaneloff) | Lets a greyed panel look normal again. |
| [`BIESetBattleCharaPanelUnselectablePanelOn`](#biesetbattlecharapanelunselectablepanelon) | Greys a panel out. |
| [`BIESetBattleStatusOffsetCursorAnimation`](#biesetbattlestatusoffsetcursoranimation) | Lights or dims one part of the status window. |
| [`BIESetBattleStatusOffsetCursorInstanceFrameRate`](#biesetbattlestatusoffsetcursorinstanceframerate) | Stops the light of one part of the status window. |
| [`BIESetInitializeBattleCharaPanelAnimation`](#biesetinitializebattlecharapanelanimation) | Puts a panel of the party where it starts from. |
| [`BIESetInitializeBattleStatusPanelAnimation`](#biesetinitializebattlestatuspanelanimation) | Puts a panel of the status window where it starts from. |
| [`BIESetInitializeBattleSummonPanelAnimation`](#biesetinitializebattlesummonpanelanimation) | Puts a panel of the summon window where it starts from. |
| [`BIESetSupportIcon`](#biesetsupporticon) | Shows a sign for a raised or lowered stat. The Blueprint draws it. |
| [`CalcBattleStatusPosition`](#calcbattlestatusposition) | Puts the cursor of the status window on a fighter. |
| [`CalcDeadBadstatus`](#calcdeadbadstatus) | Tells whether a panel shows somebody who has fallen. |
| [`CalcMoveCursorStatusPositionIndex`](#calcmovecursorstatuspositionindex) | Notes which part of the status window the cursor is in, and lights that one. |
| [`CalcScrollBarClickedByParty`](#calcscrollbarclickedbyparty) | Works out how far a click on the bar of the summon window scrolls. |
| [`CalcScrollBarClickedByStatus`](#calcscrollbarclickedbystatus) | Works out how far a click on the bar of the status window scrolls. |
| [`CalcSupportSkill`](#calcsupportskill) | Works out the signs for raised and lowered stats beside a fighter. |
| [`CanBeSelectedAsCharaSelect`](#canbeselectedascharaselect) | Tells whether the ally at a place can be chosen for a skill or an item. |
| [`CanBeSelectedAsDst`](#canbeselectedasdst) | Tells what choosing a second place for an exchange would do. |
| [`CanBeSelectedAsSrc`](#canbeselectedassrc) | Tells whether the demon at a place can be chosen first for an exchange. |
| [`CanBeSelectedAsStatus`](#canbeselectedasstatus) | Tells whether the status of whoever is at a place can be shown. |
| [`CanBeSelectedAsStatusTarget`](#canbeselectedasstatustarget) | The same for a place of the summon window. |
| [`ChangeSelectedPanel`](#changeselectedpanel) | Exchanges two places of the list. |
| [`CreateBadstatusArray`](#createbadstatusarray) | Turns the ailments of a fighter into a list. |
| [`CreateBattleInPartyList`](#createbattleinpartylist) | Notes who fights when the summon window opens, to find the changes later. |
| [`CreateBattleNkmIndexList`](#createbattlenkmindexlist) | Makes the list of the demons for the windows. |
| [`DeletePanelList`](#deletepanellist) | Takes all panels away. |
| [`DelPartyListFlag`](#delpartylistflag) | Takes a property of a place away. |
| [`EntryBadStatusList`](#entrybadstatuslist) | Sets the ailments shown at a place of the list. |
| [`EntryNkmList`](#entrynkmlist) | Sets which demon stands at a place of the list. |
| [`EntryPartyList`](#entrypartylist) | Sets what one place of the list is, and nothing else. |
| [`GetBadstatusNumber`](#getbadstatusnumber) | Gives how many ailments `CreateBadstatusArray` listed last. |
| [`GetBattleEnemyIndexByIndexList`](#getbattleenemyindexbyindexlist) | Gives one entry of the status window's list of enemies. |
| [`GetBattleInPartyIndex`](#getbattleinpartyindex) | Gives one of the changes `UpdateBattleInPartyList` found. |
| [`GetBattleNkmIndexByNkmIndexList`](#getbattlenkmindexbynkmindexlist) | Gives one entry of the status window's lists of demons. |
| [`GetBattlePartyIndexType`](#getbattlepartyindextype) | Tells what a demon of the stock is in the status window. |
| [`GetBattleSStatusNkmIndex`](#getbattlesstatusnkmindex) | Gives the demon at a place of the status window as it is scrolled now. |
| [`GetBattleStatusEnemyPanelData`](#getbattlestatusenemypaneldata) | Gives what `UpdateEnemyPanelData` found for one enemy. |
| [`GetBattleStatusOffsetCursorPosition`](#getbattlestatusoffsetcursorposition) | Tells which part of the status window the cursor is in. |
| [`GetBattleStatusPanelNumber`](#getbattlestatuspanelnumber) | Counts the panels of one part of the status window. |
| [`GetBattleSummonNkmIndex`](#getbattlesummonnkmindex) | Gives the demon at a place of the summon window as it is scrolled now. |
| [`GetBattleSummonNkmIndexByOffset`](#getbattlesummonnkmindexbyoffset) | Gives the demon at a place of the summon window. |
| [`GetDeadTargetInStock`](#getdeadtargetinstock) | Finds the first demon of the stock that has fallen, and scrolls there. |
| [`GetMaxStockNumber`](#getmaxstocknumber) | The same as `GetStockDispNumber`. |
| [`GetMoveCursorPositionIndex`](#getmovecursorpositionindex) | Moves the cursor of the summon window and scrolls if needed. |
| [`GetMoveCursorStatusPositionIndex`](#getmovecursorstatuspositionindex) | Moves the cursor of the status window and scrolls if needed. |
| [`GetMoveOffsetCursorPositionIndex`](#getmoveoffsetcursorpositionindex) | Scrolls the summon window with the mouse wheel. |
| [`GetMoveOffsetCursorPositionIndexByScrollBar`](#getmoveoffsetcursorpositionindexbyscrollbar) | Scrolls the summon window with its bar. |
| [`GetMoveOffsetStatusPositionIndex`](#getmoveoffsetstatuspositionindex) | Scrolls the status window with the mouse wheel. |
| [`GetMoveOffsetStatusPositionIndexByScrollBar`](#getmoveoffsetstatuspositionindexbyscrollbar) | Scrolls the status window with its bar. |
| [`GetMovePanelAnimation`](#getmovepanelanimation) | Moves a sliding panel on by one frame. |
| [`GetMovePanelPosition`](#getmovepanelposition) | Gives where a sliding panel is. |
| [`GetPanelPositionByIndex`](#getpanelpositionbyindex) | Works out where a panel stands on the screen. |
| [`GetPartyCursorWithInDrawRange`](#getpartycursorwithindrawrange) | Turns a place in the whole list into the place on the screen. |
| [`GetPartyDispNumber`](#getpartydispnumber) | Gives how many places the window has with the four who fight. |
| [`GetPartyIndexFromPanelID`](#getpartyindexfrompanelid) | Tells who is at a panel of the screen. |
| [`GetPartyListDstOffsetIndex`](#getpartylistdstoffsetindex) | Gives how far the window is scrolled while the second demon of an exchange is chosen. |
| [`GetPartyListOffsetIndex`](#getpartylistoffsetindex) | Gives how far the window is scrolled. |
| [`GetPartyMaxDisplayCount`](#getpartymaxdisplaycount) | Gives how many of the stock are visible as the window is scrolled now, at most 12. |
| [`GetStockDispNumber`](#getstockdispnumber) | Gives how many places the stock has in the window: its size, or the number of demons if that is more. |
| [`GetStockIndexByAddOffset`](#getstockindexbyaddoffset) | Adds the offset to a place of the stock; the four who fight keep theirs. |
| [`GetStockIndexByBattleIndex`](#getstockindexbybattleindex) | Gives the place in the stock of a demon that fights. |
| [`GetStockNumber`](#getstocknumber) | Counts the demons of the stock that can be shown. |
| [`GetSummonTargetInBattle`](#getsummontargetinbattle) | Finds the first of the four places a demon can be summoned to. |
| [`GetSummonTargetInStock`](#getsummontargetinstock) | Finds the first demon of the stock that can be summoned, and scrolls there. |
| [`InitializeBattleStatusWork`](#initializebattlestatuswork) | Empties all lists of the windows. |
| [`InitializeCharaPanelCursor`](#initializecharapanelcursor) | Puts the cursor and the scrolling back to the start. |
| [`InitializeEntryPartyList`](#initializeentrypartylist) | Fills the list from the party and the stock when a window opens. |
| [`IsBattleCharaPanelAnimation`](#isbattlecharapanelanimation) | Tells whether they are appearing. |
| [`IsBattleInByNkmIndex`](#isbattleinbynkmindex) | Tells whether a demon fights. |
| [`IsBattleStatusPanelAnimation`](#isbattlestatuspanelanimation) | Tells whether they are appearing. |
| [`IsBattleSummonPanelAnimation`](#isbattlesummonpanelanimation) | Tells whether they are appearing. |
| [`IsEmptyPanel`](#isemptypanel) | Tells whether nobody can be chosen at a place. |
| [`IsMovePanelAnimation`](#ismovepanelanimation) | Tells whether a panel slides. |
| [`IsOnBadStatusByIndex`](#isonbadstatusbyindex) | Tells whether a place shows an ailment. |
| [`IsPartyCursorWithInDrawRange`](#ispartycursorwithindrawrange) | Tells whether a place is visible. |
| [`IsSummonAnimation`](#issummonanimation) | Tells whether the display of a summon runs. |
| [`RebuildStatusCharaList`](#rebuildstatuscharalist) | Hands the lists to the detailed status page, so that it can leaf through them. |
| [`ResetCharaMovingCursor`](#resetcharamovingcursor) | Notes that the button was let go. |
| [`SetBattleEnemyIndexList`](#setbattleenemyindexlist) | Sets one entry of the status window's list of enemies. |
| [`SetBattleNkmIndexList`](#setbattlenkmindexlist) | Sets one entry of the status window's lists of demons. |
| [`SetBattleStatusOffsetCursorPositionByIndex`](#setbattlestatusoffsetcursorpositionbyindex) | Notes which part of the status window the cursor is in. |
| [`SetCharaMovingCursor`](#setcharamovingcursor) | Notes that the cursor is moved by a held button. |
| [`SetDeadSummonFlag`](#setdeadsummonflag) | Sets whether the summon window is for reviving a demon of the stock. |
| [`SetEnemyStatusInitializeCursorPositionIndex`](#setenemystatusinitializecursorpositionindex) | The same for an enemy. |
| [`SetMovePanelPosition`](#setmovepanelposition) | Sets from where to where a panel slides in an exchange. |
| [`SetPartyCharaSelectInitializeCursorPositionIndex`](#setpartycharaselectinitializecursorpositionindex) | Finds where the cursor starts when an ally is chosen, for one of those who fight. |
| [`SetPartyCursorParameter`](#setpartycursorparameter) | Puts the cursor of the summon window somewhere. |
| [`SetPartyListDstOffsetIndex`](#setpartylistdstoffsetindex) | Sets how far the window is scrolled while the second demon of an exchange is chosen. |
| [`SetPartyListOffsetIndex`](#setpartylistoffsetindex) | Scrolls the window. |
| [`SetPartyStatusInitializeCursorPositionIndex`](#setpartystatusinitializecursorpositionindex) | Finds where the cursor starts in the status window for one of those who fight. |
| [`SetStockCharaSelectInitializeCursorPositionIndex`](#setstockcharaselectinitializecursorpositionindex) | The same for a demon of the stock; it scrolls there. |
| [`SetStockStatusInitializeCursorPositionIndex`](#setstockstatusinitializecursorpositionindex) | The same for a demon of the stock; it scrolls there. |
| [`SetSummonSelectedPanel`](#setsummonselectedpanel) | Gives the party what was chosen in the summon window: who goes into the stock, who comes, and the three places. |
| [`StartBattleCharaPanelAnimation`](#startbattlecharapanelanimation) | Lets the panels of the party appear. |
| [`StartBattleCharaPanelFadeOutAnimation`](#startbattlecharapanelfadeoutanimation) | Lets the panels of the party disappear. |
| [`StartBattleStatusPanelAnimation`](#startbattlestatuspanelanimation) | Lets the panels of the status window appear. |
| [`StartBattleSummonPanelAnimation`](#startbattlesummonpanelanimation) | Lets the panels of the summon window appear. |
| [`StartMovePanelAnimation`](#startmovepanelanimation) | Lets a panel slide. |
| [`StartStatusCharaPanelFadeOutAnimation`](#startstatuscharapanelfadeoutanimation) | Lets the panels of the status window disappear. |
| [`StartSummonAnimation`](#startsummonanimation) | Lets the display of a summon begin. |
| [`StartSummonCharaPanelFadeOutAnimation`](#startsummoncharapanelfadeoutanimation) | Lets the panels of the summon window disappear. |
| [`StopBattleCharaPanelAnimation`](#stopbattlecharapanelanimation) | Ends their appearing. |
| [`StopBattleStatusPanelAnimation`](#stopbattlestatuspanelanimation) | Ends their appearing. |
| [`StopBattleSummonPanelAnimation`](#stopbattlesummonpanelanimation) | Ends their appearing. |
| [`StopMovePanelAnimation`](#stopmovepanelanimation) | Stops a sliding panel. |
| [`StopSummonAnimation`](#stopsummonanimation) | Ends the display of a summon. |
| [`UpdateBattleInPartyList`](#updatebattleinpartylist) | Compares who fights with what was noted and lists the changes. |
| [`UpdateEnemyPanelData`](#updateenemypaneldata) | Works out what the panel of each enemy says about recruiting it: that you have one, that you can recruit it, or that you cannot. |

### AddPartyListFlag

Marks a place of the list with one more property.

```lua
AddPartyListFlag(InIndex: integer, InType: E_BATTLECHARAPANELFLAG, InCursorOffset: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |
| `InType` | [E_BATTLECHARAPANELFLAG](../enums.md#e_battlecharapanelflag) | the property |
| `InCursorOffset` | integer | added to the place |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### BIEResetSupportIcon

Takes such a sign away.

```lua
BIEResetSupportIcon(InSupportIndex: integer, InCount: E_BTL_CNT)
```

| Takes | Type | |
| --- | --- | --- |
| `InSupportIndex` | integer | which sign |
| `InCount` | [E_BTL_CNT](../enums.md#e_btl_cnt) | the counter it stands for |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIESetBattleCharaPanelFadeOutPanelAnimation

Lets one panel of the party disappear.

```lua
BIESetBattleCharaPanelFadeOutPanelAnimation(InIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the panel |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIESetBattleCharaPanelUnselectablePanelOff

Lets a greyed panel look normal again.

```lua
BIESetBattleCharaPanelUnselectablePanelOff(InIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the panel |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIESetBattleCharaPanelUnselectablePanelOn

Greys a panel out.

```lua
BIESetBattleCharaPanelUnselectablePanelOn(InIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the panel |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIESetBattleStatusOffsetCursorAnimation

Lights or dims one part of the status window.

```lua
BIESetBattleStatusOffsetCursorAnimation(InOffsetType: integer, InAnimationType: integer, InInstanceAnimationFrameOn: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `InOffsetType` | integer | 0 for those who fight, 1 for the stock, 2 for the enemies |
| `InAnimationType` | integer | which animation |
| `InInstanceAnimationFrameOn` | boolean | true to skip to its end |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIESetBattleStatusOffsetCursorInstanceFrameRate

Stops the light of one part of the status window.

```lua
BIESetBattleStatusOffsetCursorInstanceFrameRate(InOffsetType: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InOffsetType` | integer | 0 for those who fight, 1 for the stock, 2 for the enemies |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIESetInitializeBattleCharaPanelAnimation

Puts a panel of the party where it starts from.

```lua
BIESetInitializeBattleCharaPanelAnimation(InIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the panel |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIESetInitializeBattleStatusPanelAnimation

Puts a panel of the status window where it starts from.

```lua
BIESetInitializeBattleStatusPanelAnimation(InIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the panel |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIESetInitializeBattleSummonPanelAnimation

Puts a panel of the summon window where it starts from.

```lua
BIESetInitializeBattleSummonPanelAnimation(InIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the panel |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIESetSupportIcon

Shows a sign for a raised or lowered stat. The Blueprint draws it.

```lua
BIESetSupportIcon(InSupportIndex: integer, InCount: E_BTL_CNT, InValue: integer, InLoopCheck: boolean, InTurn: integer, InMagatsuhi: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `InSupportIndex` | integer | which sign |
| `InCount` | [E_BTL_CNT](../enums.md#e_btl_cnt) | the counter it stands for |
| `InValue` | integer | its value |
| `InLoopCheck` | boolean | whether it blinks |
| `InTurn` | integer | the turns left |
| `InMagatsuhi` | boolean | whether a Magatsuhi skill gave it |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### CalcBattleStatusPosition

Puts the cursor of the status window on a fighter.

```lua
CalcBattleStatusPosition(InPartyIndex: integer, InPartyData: BtlParty) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InPartyIndex` | integer | the fighter's place in the battle |
| `InPartyData` | [BtlParty](../structs.md#btlparty) | the fighter |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CalcDeadBadstatus

Tells whether a panel shows somebody who has fallen.

```lua
CalcDeadBadstatus(InNkmIndex: integer, InHp: integer, InBadStatus: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InNkmIndex` | integer | the demon's number in the party |
| `InHp` | integer | the HP |
| `InBadStatus` | integer | the ailments |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*Read in its code.*

### CalcMoveCursorStatusPositionIndex

Notes which part of the status window the cursor is in, and lights that one.

```lua
CalcMoveCursorStatusPositionIndex(InIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | where the cursor is |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CalcScrollBarClickedByParty

Works out how far a click on the bar of the summon window scrolls.

```lua
CalcScrollBarClickedByParty(InRate: number, InType: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InRate` | number | where on the bar, 0 to 1 |
| `InType` | integer | 0 for the first demon of an exchange, 1 for the second |

**Gives** integer

**Called by** 3 functions of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CalcScrollBarClickedByStatus

Works out how far a click on the bar of the status window scrolls.

```lua
CalcScrollBarClickedByStatus(InRate: number) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InRate` | number | where on the bar, 0 to 1 |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CalcSupportSkill

Works out the signs for raised and lowered stats beside a fighter.

```lua
CalcSupportSkill(InIndex: integer, InPartyData: BtlParty) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the panel |
| `InPartyData` | [BtlParty](../structs.md#btlparty) | the fighter |

**Gives** boolean

**Called by** 3 functions of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### CanBeSelectedAsCharaSelect

Tells whether the ally at a place can be chosen for a skill or an item.

```lua
CanBeSelectedAsCharaSelect(InSrcIndex: integer, InType: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InSrcIndex` | integer | the place |
| `InType` | integer | 1 to choose among the fallen, 0 and 2 among those who stand |

**Gives** 0 if not

**Called by** 3 functions of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CanBeSelectedAsDst

Tells what choosing a second place for an exchange would do.

```lua
CanBeSelectedAsDst(InSrcIndex: integer, InSrcType: integer, InDstIndex: integer, InSrcCursorOffset: integer, InDstCursorOffset: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InSrcIndex` | integer | the first place |
| `InSrcType` | integer | what was chosen there |
| `InDstIndex` | integer | the second place |
| `InSrcCursorOffset` | integer | how far the window was scrolled for the first |
| `InDstCursorOffset` | integer | how far it is scrolled for the second |

**Gives** 0 if nothing

**Called by** 2 functions of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CanBeSelectedAsSrc

Tells whether the demon at a place can be chosen first for an exchange.

```lua
CanBeSelectedAsSrc(InSrcIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InSrcIndex` | integer | the place |

**Gives** 0 if not

**Called by** 2 functions of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CanBeSelectedAsStatus

Tells whether the status of whoever is at a place can be shown.

```lua
CanBeSelectedAsStatus(InSrcIndex: integer, WithEnemy: boolean) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InSrcIndex` | integer | the place |
| `WithEnemy` | boolean | whether the window shows enemies too |

**Gives** 0 if not

**Called by** 6 functions of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CanBeSelectedAsStatusTarget

The same for a place of the summon window.

```lua
CanBeSelectedAsStatusTarget(InSrcIndex: integer, InOffsetCursor: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InSrcIndex` | integer | the place |
| `InOffsetCursor` | integer | the number of the first one shown |

**Gives** boolean

**Called by** 3 functions of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### ChangeSelectedPanel

Exchanges two places of the list.

```lua
ChangeSelectedPanel(InSrcIndex: integer, InSrcType: integer, InDstIndex: integer, InDstType: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InSrcIndex` | integer | the first |
| `InSrcType` | integer | what the first is |
| `InDstIndex` | integer | the second |
| `InDstType` | integer | what the second is |

**Gives** boolean

**Called by** 2 functions of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CreateBadstatusArray

Turns the ailments of a fighter into a list.

```lua
CreateBadstatusArray(inBadstatusIndex: integer) -> list of E_BAD_STATUS
```

| Takes | Type | |
| --- | --- | --- |
| `inBadstatusIndex` | integer | the ailments |

**Gives** list of [E_BAD_STATUS](../enums.md#e_bad_status)

**Called by** 1 function of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CreateBattleInPartyList

Notes who fights when the summon window opens, to find the changes later.

```lua
CreateBattleInPartyList() -> integer
```

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CreateBattleNkmIndexList

Makes the list of the demons for the windows.

```lua
CreateBattleNkmIndexList() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### DeletePanelList

Takes all panels away.

```lua
DeletePanelList() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### DelPartyListFlag

Takes a property of a place away.

```lua
DelPartyListFlag(InIndex: integer, InType: E_BATTLECHARAPANELFLAG, InCursorOffset: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |
| `InType` | [E_BATTLECHARAPANELFLAG](../enums.md#e_battlecharapanelflag) | the property |
| `InCursorOffset` | integer | added to the place |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### EntryBadStatusList

Sets the ailments shown at a place of the list.

```lua
EntryBadStatusList(InIndex: integer, InBadStatus: integer, InCursorOffset: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |
| `InBadStatus` | integer | the ailments |
| `InCursorOffset` | integer | added to the place |

**Gives** boolean

**Called by** 2 functions of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### EntryNkmList

Sets which demon stands at a place of the list.

```lua
EntryNkmList(InIndex: integer, InNkmIndex: integer, InCursorOffset: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |
| `InNkmIndex` | integer | the demon's number in the party; 254 for the protagonist, 255 for nobody |
| `InCursorOffset` | integer | added to the place |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### EntryPartyList

Sets what one place of the list is, and nothing else.

```lua
EntryPartyList(InIndex: integer, InType: E_BATTLECHARAPANELFLAG, InCursorOffset: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |
| `InType` | [E_BATTLECHARAPANELFLAG](../enums.md#e_battlecharapanelflag) | what it is: the protagonist, a demon that fights, a free place … |
| `InCursorOffset` | integer | added to the place |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetBadstatusNumber

Gives how many ailments `CreateBadstatusArray` listed last.

```lua
GetBadstatusNumber() -> integer
```

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetBattleEnemyIndexByIndexList

Gives one entry of the status window's list of enemies.

```lua
GetBattleEnemyIndexByIndexList(InType: integer, InIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InType` | integer | not used |
| `InIndex` | integer | the entry, 0 to 5 |

**Gives** the enemy's place in the battle, or -1

**Called by** 4 functions of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetBattleInPartyIndex

Gives one of the changes `UpdateBattleInPartyList` found.

```lua
GetBattleInPartyIndex(InType: integer, InIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InType` | integer | 0 for who, anything else for what happened: 1 or 0 for somebody who came, -1 for one who went |
| `InIndex` | integer | which change |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetBattleNkmIndexByNkmIndexList

Gives one entry of the status window's lists of demons.

```lua
GetBattleNkmIndexByNkmIndexList(InType: integer, InIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InType` | integer | 0 for those who fight, 1 for the stock |
| `InIndex` | integer | the entry |

**Gives** the demon's number in the party, 255 for nobody

**Called by** 6 functions of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetBattlePartyIndexType

Tells what a demon of the stock is in the status window.

```lua
GetBattlePartyIndexType(InNkmIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InNkmIndex` | integer | the demon's number in the party |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetBattleSStatusNkmIndex

Gives the demon at a place of the status window as it is scrolled now.

```lua
GetBattleSStatusNkmIndex(InIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |

**Gives** the demon's number in the party

**Called by** 1 function of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetBattleStatusEnemyPanelData

Gives what `UpdateEnemyPanelData` found for one enemy.

```lua
GetBattleStatusEnemyPanelData(InIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the entry, 0 to 5 |

**Gives** 0 for no enemy, 1 if one of its kind is with you, 2 if it can join; 3 and 4 if it cannot

**Called by** 1 function of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetBattleStatusOffsetCursorPosition

Tells which part of the status window the cursor is in.

```lua
GetBattleStatusOffsetCursorPosition() -> integer
```

**Gives** 0 for those who fight, 1 for the stock, 2 for the enemies

**Called by** 5 functions of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetBattleStatusPanelNumber

Counts the panels of one part of the status window.

```lua
GetBattleStatusPanelNumber(InType: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InType` | integer | 0 for those who fight, 1 for the stock, 2 for the enemies, 3 for the four and the stock together |

**Gives** integer

**Called by** 6 functions of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetBattleSummonNkmIndex

Gives the demon at a place of the summon window as it is scrolled now.

```lua
GetBattleSummonNkmIndex(InIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |

**Gives** the demon's number in the party

**Called by** 1 function of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetBattleSummonNkmIndexByOffset

Gives the demon at a place of the summon window.

```lua
GetBattleSummonNkmIndexByOffset(InIndex: integer, InCursorOffset: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |
| `InCursorOffset` | integer | the number of the first demon of the stock that is shown |

**Gives** the demon's number in the party

**Called by** 1 function of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetDeadTargetInStock

Finds the first demon of the stock that has fallen, and scrolls there.

```lua
GetDeadTargetInStock(InIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | not used |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetMaxStockNumber

The same as `GetStockDispNumber`.

```lua
GetMaxStockNumber() -> integer
```

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetMoveCursorPositionIndex

Moves the cursor of the summon window and scrolls if needed.

```lua
GetMoveCursorPositionIndex(InIndex: integer, InMoveIndex: integer, InOffsetType: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | where it is |
| `InMoveIndex` | integer | the direction or how far |
| `InOffsetType` | integer | 0 for the first demon of an exchange, 1 for the second |

**Gives** where it is then

**Called by** 3 functions of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetMoveCursorStatusPositionIndex

Moves the cursor of the status window and scrolls if needed.

```lua
GetMoveCursorStatusPositionIndex(InIndex: integer, InMoveIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | where it is |
| `InMoveIndex` | integer | the direction: 1 up, 2 down, 3 right, 4 left |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetMoveOffsetCursorPositionIndex

Scrolls the summon window with the mouse wheel.

```lua
GetMoveOffsetCursorPositionIndex(InIndex: integer, InMoveIndex: integer, InOffsetType: integer, InScrollLock: boolean) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | where the cursor is |
| `InMoveIndex` | integer | how far |
| `InOffsetType` | integer | 0 for the first demon of an exchange, 1 for the second |
| `InScrollLock` | boolean | true to stop at the end |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetMoveOffsetCursorPositionIndexByScrollBar

Scrolls the summon window with its bar.

```lua
GetMoveOffsetCursorPositionIndexByScrollBar(InIndex: integer, InOffsetIndex: integer, InMoveIndex: integer, InOffsetType: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | where the cursor is |
| `InOffsetIndex` | integer | how far it is scrolled |
| `InMoveIndex` | integer | how far |
| `InOffsetType` | integer | 0 for the first demon of an exchange, 1 for the second |

**Gives** integer

**Called by** 3 functions of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetMoveOffsetStatusPositionIndex

Scrolls the status window with the mouse wheel.

```lua
GetMoveOffsetStatusPositionIndex(InIndex: integer, InMoveIndex: integer, InScrollLock: boolean) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | where the cursor is |
| `InMoveIndex` | integer | how far |
| `InScrollLock` | boolean | true to stop at the end |

**Gives** integer

**Called by** 2 functions of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetMoveOffsetStatusPositionIndexByScrollBar

Scrolls the status window with its bar.

```lua
GetMoveOffsetStatusPositionIndexByScrollBar(InIndex: integer, InMoveIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | where the cursor is |
| `InMoveIndex` | integer | how far |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetMovePanelAnimation

Moves a sliding panel on by one frame.

```lua
GetMovePanelAnimation(InCategory: integer) -> Vector2D
```

| Takes | Type | |
| --- | --- | --- |
| `InCategory` | integer | 0 or 1, one of the two panels |

**Gives** where it is

**Called by** 1 function of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetMovePanelPosition

Gives where a sliding panel is.

```lua
GetMovePanelPosition(InCategory: integer) -> Vector2D
```

| Takes | Type | |
| --- | --- | --- |
| `InCategory` | integer | 0 or 1, one of the two panels |

**Gives** [Vector2D](../engine/values.md#vector2d)

**Called by** no Blueprint of the game.

*Read in its code.*

### GetPanelPositionByIndex

Works out where a panel stands on the screen.

```lua
GetPanelPositionByIndex(InIndex: integer, InVec2D: Vector2D, InCheckType: integer) -> Vector2D
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the panel |
| `InVec2D` | [Vector2D](../engine/values.md#vector2d) | where the first one stands |
| `InCheckType` | integer | which window |

**Gives** [Vector2D](../engine/values.md#vector2d)

**Called by** 1 function of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetPartyCursorWithInDrawRange

Turns a place in the whole list into the place on the screen.

```lua
GetPartyCursorWithInDrawRange(InIndex: integer, InCursorOffset: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place in the whole list |
| `InCursorOffset` | integer | the number of the first one shown |

**Gives** 0 if it is not visible

**Called by** 2 functions of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetPartyDispNumber

Gives how many places the window has with the four who fight.

```lua
GetPartyDispNumber() -> integer
```

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### GetPartyIndexFromPanelID

Tells who is at a panel of the screen.

```lua
GetPartyIndexFromPanelID(InIndex: integer, WithEnemy: boolean) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the panel |
| `WithEnemy` | boolean | whether the window shows enemies too |

**Gives** a demon's number in the party, an enemy's place in the battle, or -1

**Called by** no Blueprint of the game.

*Read in its code.*

### GetPartyListDstOffsetIndex

Gives how far the window is scrolled while the second demon of an exchange is chosen.

```lua
GetPartyListDstOffsetIndex() -> integer
```

**Gives** integer

**Called by** 13 functions of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetPartyListOffsetIndex

Gives how far the window is scrolled.

```lua
GetPartyListOffsetIndex() -> integer
```

**Gives** integer

**Called by** 20 functions of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetPartyMaxDisplayCount

Gives how many of the stock are visible as the window is scrolled now, at most 12.

```lua
GetPartyMaxDisplayCount() -> integer
```

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetStockDispNumber

Gives how many places the stock has in the window: its size, or the number of demons if that is more.

```lua
GetStockDispNumber() -> integer
```

**Gives** integer

**Called by** 8 functions of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetStockIndexByAddOffset

Adds the offset to a place of the stock; the four who fight keep theirs.

```lua
GetStockIndexByAddOffset(InIndex: integer, InCursorOffset: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |
| `InCursorOffset` | integer | the number of the first one shown |

**Gives** integer

**Called by** 4 functions of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetStockIndexByBattleIndex

Gives the place in the stock of a demon that fights.

```lua
GetStockIndexByBattleIndex(InIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place of the one who fights, 0 to 3 |

**Gives** the place, or -1

**Called by** no Blueprint of the game.

*Read in its code.*

### GetStockNumber

Counts the demons of the stock that can be shown.

```lua
GetStockNumber() -> integer
```

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetSummonTargetInBattle

Finds the first of the four places a demon can be summoned to.

```lua
GetSummonTargetInBattle(InIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | not used |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetSummonTargetInStock

Finds the first demon of the stock that can be summoned, and scrolls there.

```lua
GetSummonTargetInStock(InIndex: integer, IsDeadSummon: boolean) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | who would leave |
| `IsDeadSummon` | boolean | not used |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### InitializeBattleStatusWork

Empties all lists of the windows.

```lua
InitializeBattleStatusWork() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### InitializeCharaPanelCursor

Puts the cursor and the scrolling back to the start.

```lua
InitializeCharaPanelCursor() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### InitializeEntryPartyList

Fills the list from the party and the stock when a window opens.

```lua
InitializeEntryPartyList() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### IsBattleCharaPanelAnimation

Tells whether they are appearing.

```lua
IsBattleCharaPanelAnimation() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### IsBattleInByNkmIndex

Tells whether a demon fights.

```lua
IsBattleInByNkmIndex(InNkmIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InNkmIndex` | integer | the demon's number in the party |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### IsBattleStatusPanelAnimation

Tells whether they are appearing.

```lua
IsBattleStatusPanelAnimation() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### IsBattleSummonPanelAnimation

Tells whether they are appearing.

```lua
IsBattleSummonPanelAnimation() -> boolean
```

**Gives** boolean

**Called by** 4 functions of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### IsEmptyPanel

Tells whether nobody can be chosen at a place.

```lua
IsEmptyPanel(InIndex: integer, InCursorOffset: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |
| `InCursorOffset` | integer | added to a place of the stock |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### IsMovePanelAnimation

Tells whether a panel slides.

```lua
IsMovePanelAnimation(InCategory: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InCategory` | integer | 0 or 1, one of the two panels |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### IsOnBadStatusByIndex

Tells whether a place shows an ailment.

```lua
IsOnBadStatusByIndex(InIndex: integer, InBadStatus: E_BAD_STATUS) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |
| `InBadStatus` | [E_BAD_STATUS](../enums.md#e_bad_status) | the ailment |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### IsPartyCursorWithInDrawRange

Tells whether a place is visible.

```lua
IsPartyCursorWithInDrawRange(InIndex: integer, InCursorOffset: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place in the whole list |
| `InCursorOffset` | integer | the number of the first one shown |

**Gives** boolean

**Called by** 4 functions of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### IsSummonAnimation

Tells whether the display of a summon runs.

```lua
IsSummonAnimation() -> boolean
```

**Gives** boolean

**Called by** 3 functions of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### RebuildStatusCharaList

Hands the lists to the detailed status page, so that it can leaf through them.

```lua
RebuildStatusCharaList(StatusUIDataObj: UIStatusCtrlDataObjBtlBase, WithEnemy: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `StatusUIDataObj` | UIStatusCtrlDataObjBtlBase | the page's data |
| `WithEnemy` | boolean | whether to include the enemies |

**Called by** 6 functions of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### ResetCharaMovingCursor

Notes that the button was let go.

```lua
ResetCharaMovingCursor(InType: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InType` | integer | 0 for the summon window, 1 for the status window |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

**See** [`SetCharaMovingCursor`](#setcharamovingcursor)

*From the game's own Blueprints that use it.*

### SetBattleEnemyIndexList

Sets one entry of the status window's list of enemies.

```lua
SetBattleEnemyIndexList(InType: integer, InIndex: integer, InPartyIndex: integer, InDevilId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InType` | integer | not used |
| `InIndex` | integer | the entry, 0 to 5 |
| `InPartyIndex` | integer | the enemy's place in the battle, -1 for none |
| `InDevilId` | integer | which kind it is |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetBattleNkmIndexList

Sets one entry of the status window's lists of demons.

```lua
SetBattleNkmIndexList(InType: integer, InIndex: integer, InNkmIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InType` | integer | 0 for those who fight, 1 for the stock, 2 for what the demons of the stock are |
| `InIndex` | integer | the entry |
| `InNkmIndex` | integer | the demon's number in the party; 254 for the protagonist, 255 for nobody |

**Gives** boolean

**Called by** 2 functions of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetBattleStatusOffsetCursorPositionByIndex

Notes which part of the status window the cursor is in.

```lua
SetBattleStatusOffsetCursorPositionByIndex(InIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | where the cursor is |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*Only from its name and types: a guess.*

### SetCharaMovingCursor

Notes that the cursor is moved by a held button.

```lua
SetCharaMovingCursor(InType: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InType` | integer | 0 for the summon window, 1 for the status window |

**Gives** boolean

**Called by** 4 functions of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetDeadSummonFlag

Sets whether the summon window is for reviving a demon of the stock.

```lua
SetDeadSummonFlag(InDeadSummonOn: boolean) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InDeadSummonOn` | boolean | true or false |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetEnemyStatusInitializeCursorPositionIndex

The same for an enemy.

```lua
SetEnemyStatusInitializeCursorPositionIndex(InIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | which of the enemies |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetMovePanelPosition

Sets from where to where a panel slides in an exchange.

```lua
SetMovePanelPosition(InPos: Vector2D, InCategory: integer, InType: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InPos` | [Vector2D](../engine/values.md#vector2d) | a position on the screen |
| `InCategory` | integer | 0 or 1, one of the two panels |
| `InType` | integer | 0 for the start, anything else for the end |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### SetPartyCharaSelectInitializeCursorPositionIndex

Finds where the cursor starts when an ally is chosen, for one of those who fight.

```lua
SetPartyCharaSelectInitializeCursorPositionIndex(InIndex: integer, InType: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | which of them, counted without the free places |
| `InType` | integer | which window |

**Gives** integer

**Called by** 2 functions of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetPartyCursorParameter

Puts the cursor of the summon window somewhere.

```lua
SetPartyCursorParameter(InCursor: integer, InOffset: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InCursor` | integer | the place on the screen |
| `InOffset` | integer | the number of the first one shown |

**Gives** boolean

**Called by** 4 functions of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetPartyListDstOffsetIndex

Sets how far the window is scrolled while the second demon of an exchange is chosen.

```lua
SetPartyListDstOffsetIndex(InOffsetIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InOffsetIndex` | integer | the number of the first demon of the stock to show |

**Gives** boolean

**Called by** 4 functions of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetPartyListOffsetIndex

Scrolls the window.

```lua
SetPartyListOffsetIndex(InOffsetIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InOffsetIndex` | integer | the number of the first demon of the stock to show |

**Gives** boolean

**Called by** 4 functions of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetPartyStatusInitializeCursorPositionIndex

Finds where the cursor starts in the status window for one of those who fight.

```lua
SetPartyStatusInitializeCursorPositionIndex(InIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | which of them, counted without the free places |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetStockCharaSelectInitializeCursorPositionIndex

The same for a demon of the stock; it scrolls there.

```lua
SetStockCharaSelectInitializeCursorPositionIndex(InIndex: integer, InType: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | which of the stock |
| `InType` | integer | which window |

**Gives** integer

**Called by** 2 functions of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetStockStatusInitializeCursorPositionIndex

The same for a demon of the stock; it scrolls there.

```lua
SetStockStatusInitializeCursorPositionIndex(InIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | which of the stock |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetSummonSelectedPanel

Gives the party what was chosen in the summon window: who goes into the stock, who comes, and the three places.

```lua
SetSummonSelectedPanel() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### StartBattleCharaPanelAnimation

Lets the panels of the party appear.

```lua
StartBattleCharaPanelAnimation() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### StartBattleCharaPanelFadeOutAnimation

Lets the panels of the party disappear.

```lua
StartBattleCharaPanelFadeOutAnimation() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### StartBattleStatusPanelAnimation

Lets the panels of the status window appear.

```lua
StartBattleStatusPanelAnimation() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### StartBattleSummonPanelAnimation

Lets the panels of the summon window appear.

```lua
StartBattleSummonPanelAnimation() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### StartMovePanelAnimation

Lets a panel slide.

```lua
StartMovePanelAnimation(InCategory: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InCategory` | integer | 0 or 1, one of the two panels |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### StartStatusCharaPanelFadeOutAnimation

Lets the panels of the status window disappear.

```lua
StartStatusCharaPanelFadeOutAnimation() -> boolean
```

**Gives** boolean

**Called by** 2 functions of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### StartSummonAnimation

Lets the display of a summon begin.

```lua
StartSummonAnimation(InWaitTime: number) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InWaitTime` | number | how long it waits first |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### StartSummonCharaPanelFadeOutAnimation

Lets the panels of the summon window disappear.

```lua
StartSummonCharaPanelFadeOutAnimation() -> boolean
```

**Gives** boolean

**Called by** 6 functions of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### StopBattleCharaPanelAnimation

Ends their appearing.

```lua
StopBattleCharaPanelAnimation() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### StopBattleStatusPanelAnimation

Ends their appearing.

```lua
StopBattleStatusPanelAnimation() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### StopBattleSummonPanelAnimation

Ends their appearing.

```lua
StopBattleSummonPanelAnimation() -> boolean
```

**Gives** boolean

**Called by** 7 functions of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### StopMovePanelAnimation

Stops a sliding panel.

```lua
StopMovePanelAnimation(InCategory: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InCategory` | integer | 0 or 1, one of the two panels |

**Gives** boolean

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### StopSummonAnimation

Ends the display of a summon.

```lua
StopSummonAnimation() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### UpdateBattleInPartyList

Compares who fights with what was noted and lists the changes.

```lua
UpdateBattleInPartyList() -> integer
```

**Gives** how many

**Called by** 5 functions of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

**See** [`CreateBattleInPartyList`](#createbattleinpartylist)

*Read in its code. From the game's own Blueprints that use it.*

### UpdateEnemyPanelData

Works out what the panel of each enemy says about recruiting it: that you have one, that you can recruit it, or that you cannot.

```lua
UpdateEnemyPanelData() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*
