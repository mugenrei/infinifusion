# The menu's lists of demons

`/Script/Project.CampCharaPanelCtrlBase`, a kind of `Actor`.

The menu's windows that list demons or Essences: the party, the choice of a target for a skill or an item, the Essences, and the demons you analysed. The Blueprint `BP_CampCharaPanelCtrl_C` draws them; this class keeps the lists, the cursor and the scrolling.

Places 0 to 3 of the party window are the four who fight; from 4 on comes the stock, up to 30 demons, 12 visible at once. The lists of Essences and of analysed demons show 16 at once, in rows of four.

| Function | What it does |
| --- | --- |
| [`AddPartyListFlag`](#addpartylistflag) | Marks a place of the list with one more property. |
| [`BackUpForSortAnalyzeData`](#backupforsortanalyzedata) | Remembers the demon under the cursor before sorting. |
| [`BackUpForSortPartyData`](#backupforsortpartydata) | Remembers the demon under the cursor before sorting. |
| [`BackUpForSortUtsusemiData`](#backupforsortutsusemidata) | Remembers the Essence under the cursor before sorting. |
| [`BIEResetCampCharaPanelReserveHPMPParam`](#bieresetcampcharapanelreservehpmpparam) | The Blueprint takes that away. |
| [`BIESetCampCharaPanelAllRecoveryEffect`](#biesetcampcharapanelallrecoveryeffect) | The Blueprint shows the healing of the whole party. |
| [`BIESetCampCharaPanelCalcHPMPParam`](#biesetcampcharapanelcalchpmpparam) | The Blueprint lets HP and MP run to new values. |
| [`BIESetCampCharaPanelMaxHPMPParam`](#biesetcampcharapanelmaxhpmpparam) | The Blueprint shows a demon's HP and MP. |
| [`BIESetCampCharaPanelReserveHPMPParam`](#biesetcampcharapanelreservehpmpparam) | The Blueprint shows what HP and MP would be. |
| [`BIESetCampCharaPanelUnselectablePanelOff`](#biesetcampcharapanelunselectablepaneloff) | The Blueprint lights a panel again. |
| [`BIESetCampCharaPanelUnselectablePanelOn`](#biesetcampcharapanelunselectablepanelon) | The Blueprint darkens a panel. |
| [`BIESetFadeOutPanelAnimation`](#biesetfadeoutpanelanimation) | The Blueprint lets a panel fade out. |
| [`BIESetInitializePanelAnimation`](#biesetinitializepanelanimation) | The Blueprint lets a panel appear. |
| [`BIESetNewIconFrame`](#biesetnewiconframe) | The Blueprint shows the marks "new" of this frame. |
| [`BIESetRecoveryAnimation`](#biesetrecoveryanimation) | The Blueprint shows the healing on a panel. |
| [`BIESetRecoveryAnimationTime`](#biesetrecoveryanimationtime) | The same, after a while. |
| [`BIESetRecoveryVNumberHPMP`](#biesetrecoveryvnumberhpmp) | The Blueprint shows the numbers of a healing. |
| [`CalcScrollBarClickedByAnalyze`](#calcscrollbarclickedbyanalyze) | Works out how far a click on the bar scrolls. |
| [`CalcScrollBarClickedByParty`](#calcscrollbarclickedbyparty) | Works out how far a click on the bar of the summon window scrolls. |
| [`CalcScrollBarClickedByUtsusemi`](#calcscrollbarclickedbyutsusemi) | Works out how far a click on the bar of the Essences scrolls. |
| [`CalcUseItemMaxNumber`](#calcuseitemmaxnumber) | Works out how many of an item one target can take at once. |
| [`CalcUseMessageTagParam`](#calcusemessagetagparam) | Works out what that message names: the demon, the stat or potential, and how much. |
| [`CanBeDeletedAsSrc`](#canbedeletedassrc) | Tells whether the demon at a place can be sent away. |
| [`CanBeSelectedAsDst`](#canbeselectedasdst) | Tells whether the demon at a place can be chosen second for an exchange. |
| [`CanBeSelectedAsSrc`](#canbeselectedassrc) | Tells whether the demon at a place can be chosen first for an exchange. |
| [`CanBeSelectedAsStatusTarget`](#canbeselectedasstatustarget) | The same for a place of the summon window. |
| [`CanBeSelectedTarget`](#canbeselectedtarget) | Tells whether the chosen skill or item can be used on a place. |
| [`CanBeUseSelectedItem`](#canbeuseselecteditem) | Tells whether an item can be used now: you have it and somebody needs it. |
| [`CanBeUseSelectedSkill`](#canbeuseselectedskill) | Tells whether a skill can be used now: the user can pay it and somebody needs it. |
| [`ChangeSelectedPanel`](#changeselectedpanel) | Exchanges two places: demons go into the fight, out of it, or swap. |
| [`ChangeSortAscending`](#changesortascending) | Turns the order around. |
| [`CreateAnalyzeEntryList`](#createanalyzeentrylist) | Makes the list of the demons you analysed. |
| [`CreateStockSortList`](#createstocksortlist) | Makes the list of the stock that sorting works on. |
| [`CreateUseItemTargetList`](#createuseitemtargetlist) | Works out for each place whether an item can be used on it. |
| [`CreateUseSkillTargetList`](#createuseskilltargetlist) | Works out for each place whether a skill can be used on it. |
| [`CreateUtsusemiEntryList`](#createutsusemientrylist) | Makes the list of the Essences you have. |
| [`CreateUtsusemiSkillBuffer`](#createutsusemiskillbuffer) | Collects the skills of the Essences for that, a few each frame. |
| [`DeleteCharaPanel`](#deletecharapanel) | Sends the demon at a place away for good. |
| [`DeletePanelList`](#deletepanellist) | Takes all panels away. |
| [`DelPartyListFlag`](#delpartylistflag) | Takes a property of a place away. |
| [`DidUseInUtsusemi`](#diduseinutsusemi) | Tells whether the Essence was used before. |
| [`EntryNkmList`](#entrynkmlist) | Sets which demon stands at a place of the list. |
| [`EntryPartyList`](#entrypartylist) | Sets what one place of the list is, and nothing else. |
| [`GetAddGodParameterPoint`](#getaddgodparameterpoint) | Gives how much Glory the last item gave. |
| [`GetAnalyzeCount`](#getanalyzecount) | Counts the demons of the list. |
| [`GetAnalyzeCursorPosition`](#getanalyzecursorposition) | Gives where the cursor is on the screen. |
| [`GetAnalyzeDevilIdByIndex`](#getanalyzedevilidbyindex) | Gives which demon it is. |
| [`GetAnalyzeMaxDisplayCount`](#getanalyzemaxdisplaycount) | Gives how many of them are visible, at most 16. |
| [`GetAnalyzeMoveCursorOffsetPositionIndex`](#getanalyzemovecursoroffsetpositionindex) | Scrolls the list with the mouse wheel. |
| [`GetAnalyzeMoveCursorOffsetPositionIndexByScrollBar`](#getanalyzemovecursoroffsetpositionindexbyscrollbar) | Scrolls the list with its bar. |
| [`GetAnalyzeMoveCursorPositionIndex`](#getanalyzemovecursorpositionindex) | Moves the cursor and scrolls if needed. |
| [`GetAnalyzeNewIconByIndex`](#getanalyzenewiconbyindex) | Tells whether it is still marked as new. |
| [`GetAnalyzeOffsetCursorPosition`](#getanalyzeoffsetcursorposition) | Gives how far the list is scrolled. |
| [`GetBattleIndexByStockIndex`](#getbattleindexbystockindex) | Gives the place among the four who fight of the demon at a place. |
| [`GetCharaMovingCursor`](#getcharamovingcursor) | Tells whether the cursor of a list moves. |
| [`GetCursorIndexByUseTargetList`](#getcursorindexbyusetargetlist) | Finds the next place the chosen skill or item can be used on. |
| [`GetDevilIdByIndex`](#getdevilidbyindex) | Gives which kind of demon is at a place. |
| [`GetEnemyType`](#getenemytype) | Tells which of the two lists is shown. |
| [`GetISAbilityNameType`](#getisabilitynametype) | Gives the stat the message is about. |
| [`GetISNkmIndex`](#getisnkmindex) | Gives the demon the message is about: its number in the party. |
| [`GetISSkillTekiseiGategory`](#getisskilltekiseigategory) | Gives the potential the message is about. |
| [`GetISValueParam`](#getisvalueparam) | Gives an amount of the message. |
| [`GetItemNumber`](#getitemnumber) | Gives how many are chosen. |
| [`GetItemNumberPosition`](#getitemnumberposition) | Gives how many are chosen, less one. |
| [`GetMaxNumberOfItem`](#getmaxnumberofitem) | Gives what `CalcUseItemMaxNumber` found. |
| [`GetMaxStockNumber`](#getmaxstocknumber) | The same as `GetStockDispNumber`. |
| [`GetMoveCursorPositionIndex`](#getmovecursorpositionindex) | Moves the cursor of the party window and scrolls if needed. |
| [`GetMoveOffsetCursorPositionIndex`](#getmoveoffsetcursorpositionindex) | Scrolls the summon window with the mouse wheel. |
| [`GetMoveOffsetCursorPositionIndexByScrollBar`](#getmoveoffsetcursorpositionindexbyscrollbar) | Scrolls the summon window with its bar. |
| [`GetMovePanelAnimation`](#getmovepanelanimation) | Moves a sliding panel on by one frame. |
| [`GetMovePanelPosition`](#getmovepanelposition) | Gives where a sliding panel is. |
| [`GetNewIconFrameRate`](#getnewiconframerate) | Gives the frame the blinking marks "new" are at. |
| [`GetNkmIndexOfUseTargetList`](#getnkmindexofusetargetlist) | Gives the demon at a place of the window as it is scrolled now. |
| [`GetNkmIndexOfUseTargetListInOffset`](#getnkmindexofusetargetlistinoffset) | Gives the demon at a place of the window. |
| [`GetPanelIndexByNkmIndex`](#getpanelindexbynkmindex) | Gives the place of a demon. |
| [`GetPanelPositionByIndex`](#getpanelpositionbyindex) | Works out where a panel is on the screen. |
| [`GetPartyCursorWithInDrawRange`](#getpartycursorwithindrawrange) | Turns a place in the whole list into the place on the screen. |
| [`GetPartyListDstOffsetIndex`](#getpartylistdstoffsetindex) | Gives how far the window is scrolled while the second demon of an exchange is chosen. |
| [`GetPartyListOffsetIndex`](#getpartylistoffsetindex) | Gives how far the party window is scrolled. |
| [`GetPartyMaxDisplayCount`](#getpartymaxdisplaycount) | Gives how many of the stock are visible as the window is scrolled now, at most 12. |
| [`GetRecoveryAllSEFlag`](#getrecoveryallseflag) | Tells whether the last skill or item healed the whole party, for its sound. |
| [`GetSkillCostByNkmIndex`](#getskillcostbynkmindex) | Gives the MP a skill costs a demon, with everything that makes it cheaper. |
| [`GetSortAscending`](#getsortascending) | Tells whether lists are sorted upwards. |
| [`GetSortCursorOffset`](#getsortcursoroffset) | Gives how far that window is scrolled. |
| [`GetSortType`](#getsorttype) | Gives by what a list is sorted. |
| [`GetStockDispNumber`](#getstockdispnumber) | Gives how many places the stock has in the window: its size, or the number of demons if that is more. |
| [`GetStockIndexByAddOffset`](#getstockindexbyaddoffset) | Adds the offset to a place of the stock; the four who fight keep theirs. |
| [`GetStockIndexByBattleIndex`](#getstockindexbybattleindex) | Gives the place in the stock of a demon that fights. |
| [`GetStockIndexByNkmIndex`](#getstockindexbynkmindex) | Gives the place of a demon among those that are there. |
| [`GetStockNumber`](#getstocknumber) | Counts the demons of the stock that can be shown. |
| [`GetSummonTargetInStock`](#getsummontargetinstock) | Finds the first demon of the stock that can be summoned, and scrolls there. |
| [`GetTargetListOffsetIndex`](#gettargetlistoffsetindex) | Gives how far the window is scrolled while a target is chosen. |
| [`GetUseItemMessage`](#getuseitemmessage) | Gives the number of the message for what an item did. |
| [`GetUseMessageTagParam`](#getusemessagetagparam) | The same, and keeps the amount for the next message. |
| [`GetUtsusemiCount`](#getutsusemicount) | Counts the Essences of the list. |
| [`GetUtsusemiCursorPosition`](#getutsusemicursorposition) | Gives where the cursor of the Essences is on the screen. |
| [`GetUtsusemiDevilIdByIndex`](#getutsusemidevilidbyindex) | Gives the demon an Essence is of. |
| [`GetUtsusemiItemHelpMessageIdByIndex`](#getutsusemiitemhelpmessageidbyindex) | Gives the item an Essence is. |
| [`GetUtsusemiMaxDisplayCount`](#getutsusemimaxdisplaycount) | Gives how many Essences are visible, at most 16. |
| [`GetUtsusemiMoveCursorOffsetPositionIndex`](#getutsusemimovecursoroffsetpositionindex) | Scrolls the Essences with the mouse wheel. |
| [`GetUtsusemiMoveCursorOffsetPositionIndexByScroll`](#getutsusemimovecursoroffsetpositionindexbyscroll) | Scrolls the Essences with the bar. |
| [`GetUtsusemiMoveCursorPositionIndex`](#getutsusemimovecursorpositionindex) | Moves the cursor of the Essences and scrolls if needed. |
| [`GetUtsusemiNewIconByIndex`](#getutsuseminewiconbyindex) | Tells whether the Essence is still marked as new. |
| [`GetUtsusemiOffsetCursorPosition`](#getutsusemioffsetcursorposition) | Gives how far the Essences are scrolled. |
| [`InitializeCharaPanelCursor`](#initializecharapanelcursor) | Puts a cursor and its scrolling back to the start. |
| [`InitializeEntryPartyList`](#initializeentrypartylist) | Fills the list from the party and the stock when a window opens. |
| [`InitializeSortCursor`](#initializesortcursor) | Puts the cursor of that window somewhere. |
| [`InitializeUtsusemiSkillBuffer`](#initializeutsusemiskillbuffer) | Empties what was collected. |
| [`IsAnalyzeExistIndexInParty`](#isanalyzeexistindexinparty) | Tells whether one of them is in your party. |
| [`IsCharaPanelAnimation`](#ischarapanelanimation) | Tells whether the panels still appear. |
| [`IsDead`](#isdead) | Tells whether the demon at a place has fallen. |
| [`IsExistUtsusemiInShop`](#isexistutsusemiinshop) | Tells whether the shop sells the Essence. |
| [`IsGuestParty`](#isguestparty) | Tells whether the demon at a place is a guest of the story. |
| [`IsIndexPanelSummoned`](#isindexpanelsummoned) | Tells whether the demon at a place is one of the four who fight. |
| [`IsMovePanelAnimation`](#ismovepanelanimation) | Tells whether a panel slides. |
| [`IsMultipleUseItem`](#ismultipleuseitem) | Tells whether several of an item can be used at once, such as an incense or a sutra. |
| [`IsNewIconOfAllAnalyzesOff`](#isnewiconofallanalyzesoff) | Tells whether no analysed demon is marked as new. |
| [`IsNewIconOfAllUtsusemiOff`](#isnewiconofallutsusemioff) | Tells whether no Essence is marked as new. |
| [`IsPartyCursorWithInDrawRange`](#ispartycursorwithindrawrange) | Tells whether a place is visible. |
| [`IsSummonAnimation`](#issummonanimation) | Tells whether the display of a summon runs. |
| [`MoveEnemyType`](#moveenemytype) | Goes to the next of the two lists. |
| [`MoveItemNumberPosition`](#moveitemnumberposition) | Changes how many are used. |
| [`MoveOffsetSortType`](#moveoffsetsorttype) | Scrolls that window. Only the one of the Essences is long enough. |
| [`MoveSortType`](#movesorttype) | Moves the cursor in the window that asks how to sort. |
| [`RebuildStatusCharaList`](#rebuildstatuscharalist) | Gives the status window the party to turn the pages of. |
| [`RebuildStatusCharaList_Analyze`](#rebuildstatuscharalist_analyze) | Gives it the analysed demons. |
| [`RebuildStatusCharaList_Utsusemi`](#rebuildstatuscharalist_utsusemi) | Gives it the Essences. |
| [`ResetCharaMovingCursor`](#resetcharamovingcursor) | Notes that the button was let go. |
| [`ResetMovingCursor`](#resetmovingcursor) | Notes that it stopped. |
| [`ResetReserveHPMPParam`](#resetreservehpmpparam) | Takes that preview away from all panels. |
| [`ResetUnselectablePanel`](#resetunselectablepanel) | Lights all panels again. |
| [`ResetUnselectablePanelByUtsusemi`](#resetunselectablepanelbyutsusemi) | Lights them again, but not those already used. |
| [`SetAnalyzeCursorPositionIndex`](#setanalyzecursorpositionindex) | Puts the cursor of the analysed demons somewhere. |
| [`SetAnalyzeInitializeCursorPositionIndex`](#setanalyzeinitializecursorpositionindex) | Puts the cursor on a demon and scrolls there. |
| [`SetAnalyzeNewIconByIndex`](#setanalyzenewiconbyindex) | Takes the mark away. |
| [`SetAnalyzeNewIconByOffsetIndex`](#setanalyzenewiconbyoffsetindex) | Takes the mark away. |
| [`SetAnalyzePanelPositionBySelectAnalyzeId`](#setanalyzepanelpositionbyselectanalyzeid) | Finds the remembered demon after sorting. |
| [`SetCharaMovingCursor`](#setcharamovingcursor) | The same as `SetMovingCursor`, for the lists. |
| [`SetEnemyType`](#setenemytype) | Changes between the two lists of analysed demons. |
| [`SetEnemyTypeCursor`](#setenemytypecursor) | Goes to one of the two lists. |
| [`SetExtractSortUtsusemiList`](#setextractsortutsusemilist) | Sorts the Essences by one of the finer orders, such as a skill. |
| [`SetItemCalcOnPanelAll`](#setitemcalconpanelall) | The same for all panels. |
| [`SetItemCalcOnPanelByIndex`](#setitemcalconpanelbyindex) | Shows on a panel what its HP and MP would be after an item. |
| [`SetItemNumberPosition`](#setitemnumberposition) | Puts the choice of how many back to one. |
| [`SetMovePanelPosition`](#setmovepanelposition) | Sets from where to where a panel slides in an exchange. |
| [`SetMovePanelSpeed`](#setmovepanelspeed) | Sets how fast panels slide. |
| [`SetMovingCursor`](#setmovingcursor) | Notes that the cursor of the sorting window moves, so that a held button repeats. |
| [`SetPartyCursorParameter`](#setpartycursorparameter) | Puts the cursor of the summon window somewhere. |
| [`SetPartyInitializeCursorPositionIndex`](#setpartyinitializecursorpositionindex) | Finds the panel of one of those who fight. |
| [`SetPartyListDstOffsetIndex`](#setpartylistdstoffsetindex) | Sets how far the window is scrolled while the second demon of an exchange is chosen. |
| [`SetPartyListOffsetIndex`](#setpartylistoffsetindex) | Scrolls the window. |
| [`SetPartyPanelPositionBySelectNkmId`](#setpartypanelpositionbyselectnkmid) | Finds the remembered demon after sorting. |
| [`SetSkillCalcOnPanelAll`](#setskillcalconpanelall) | The same for all panels. |
| [`SetSkillCalcOnPanelByIndex`](#setskillcalconpanelbyindex) | Shows on a panel what its HP and MP would be after a skill. |
| [`SetSortAnalyzeList`](#setsortanalyzelist) | Sorts the list. |
| [`SetSortAscending`](#setsortascending) | Sets whether lists are sorted upwards. |
| [`SetSortStockList`](#setsortstocklist) | Sorts that list. |
| [`SetSortType`](#setsorttype) | Sets by what a list is sorted. |
| [`SetSortUtsusemiList`](#setsortutsusemilist) | Sorts the Essences. |
| [`SetStockInitializeCursorPositionIndex`](#setstockinitializecursorpositionindex) | Finds the panel of a demon of the stock and scrolls there. |
| [`SetStockSortToParty`](#setstocksorttoparty) | Gives the stock the order of the sorted list. The save keeps it. |
| [`SetTargetListOffsetIndex`](#settargetlistoffsetindex) | Scrolls the window while a target is chosen. |
| [`SetUnselectablePanelByUtsusemi`](#setunselectablepanelbyutsusemi) | Darkens all Essences but one. |
| [`SetUnselectableTargetPanelOn`](#setunselectabletargetpanelon) | Darkens all panels but one. |
| [`SetUseItemTargetListPanel`](#setuseitemtargetlistpanel) | Darkens the panels an item cannot be used on. |
| [`SetUseSkillTargetListPanel`](#setuseskilltargetlistpanel) | Darkens the panels a skill cannot be used on. |
| [`SetUtsusemiCursorPositionIndex`](#setutsusemicursorpositionindex) | Puts the cursor of the Essences somewhere. |
| [`SetUtsusemiInitializeCursorPositionIndex`](#setutsusemiinitializecursorpositionindex) | Puts the cursor on an Essence and scrolls there. |
| [`SetUtsusemiNewIconByIndex`](#setutsuseminewiconbyindex) | Takes the mark away. |
| [`SetUtsusemiNewIconByOffsetIndex`](#setutsuseminewiconbyoffsetindex) | Takes the mark away. |
| [`SetUtsusemiPanelPositionBySelectUtsusemiId`](#setutsusemipanelpositionbyselectutsusemiid) | Finds the remembered Essence after sorting. |
| [`SortUtsusemiSkillBuffer`](#sortutsusemiskillbuffer) | Sorts what was collected, a few each frame. |
| [`StartCharaPanelAnimation`](#startcharapanelanimation) | Lets the panels appear one after another. |
| [`StartCharaPanelFadeOutAnimation`](#startcharapanelfadeoutanimation) | Lets the panels fade out. |
| [`StartMovePanelAnimation`](#startmovepanelanimation) | Lets a panel slide. |
| [`StartSummonAnimation`](#startsummonanimation) | Lets the display of a summon begin. |
| [`StopCharaPanelAnimation`](#stopcharapanelanimation) | Ends that. |
| [`StopMovePanelAnimation`](#stopmovepanelanimation) | Stops a sliding panel. |
| [`StopSummonAnimation`](#stopsummonanimation) | Ends the display of a summon. |
| [`UpDateAnalyzeExistInParty`](#updateanalyzeexistinparty) | Works out which of them are in your party. |
| [`UseItem`](#useitem) | Uses an item from the menu. |
| [`UseSkill`](#useskill) | Uses a healing skill from the menu: the MP are paid, and each target gets its HP or loses its ailment. |

### AddPartyListFlag

Marks a place of the list with one more property.

```lua
AddPartyListFlag(InIndex: integer, InType: E_CAMPCHARAPANELFLAG, InCursorOffset: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |
| `InType` | [E_CAMPCHARAPANELFLAG](../enums.md#e_campcharapanelflag) | the property |
| `InCursorOffset` | integer | added to the place |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### BackUpForSortAnalyzeData

Remembers the demon under the cursor before sorting.

```lua
BackUpForSortAnalyzeData() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### BackUpForSortPartyData

Remembers the demon under the cursor before sorting.

```lua
BackUpForSortPartyData(InIndex: integer, InOffset: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |
| `InOffset` | integer | how far the window is scrolled |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### BackUpForSortUtsusemiData

Remembers the Essence under the cursor before sorting.

```lua
BackUpForSortUtsusemiData() -> boolean
```

**Gives** boolean

**Called by** 2 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### BIEResetCampCharaPanelReserveHPMPParam

The Blueprint takes that away.

```lua
BIEResetCampCharaPanelReserveHPMPParam(InIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIESetCampCharaPanelAllRecoveryEffect

The Blueprint shows the healing of the whole party.

```lua
BIESetCampCharaPanelAllRecoveryEffect(InStartTime: number)
```

| Takes | Type | |
| --- | --- | --- |
| `InStartTime` | number | seconds to wait |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIESetCampCharaPanelCalcHPMPParam

The Blueprint lets HP and MP run to new values.

```lua
BIESetCampCharaPanelCalcHPMPParam(InIndex: integer, InHp: integer, InMp: integer, InFrame: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |
| `InHp` | integer | the HP |
| `InMp` | integer | the MP |
| `InFrame` | integer | how many frames it takes |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIESetCampCharaPanelMaxHPMPParam

The Blueprint shows a demon's HP and MP.

```lua
BIESetCampCharaPanelMaxHPMPParam(InIndex: integer, InNkmIndex: integer, InNowType: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |
| `InNkmIndex` | integer | the demon's place in the party's data, 0 to 29 |
| `InNowType` | integer | which values |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIESetCampCharaPanelReserveHPMPParam

The Blueprint shows what HP and MP would be.

```lua
BIESetCampCharaPanelReserveHPMPParam(InIndex: integer, InHp: integer, InMp: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |
| `InHp` | integer | the HP |
| `InMp` | integer | the MP |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIESetCampCharaPanelUnselectablePanelOff

The Blueprint lights a panel again.

```lua
BIESetCampCharaPanelUnselectablePanelOff(InIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIESetCampCharaPanelUnselectablePanelOn

The Blueprint darkens a panel.

```lua
BIESetCampCharaPanelUnselectablePanelOn(InIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIESetFadeOutPanelAnimation

The Blueprint lets a panel fade out.

```lua
BIESetFadeOutPanelAnimation(InIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIESetInitializePanelAnimation

The Blueprint lets a panel appear.

```lua
BIESetInitializePanelAnimation(InIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIESetNewIconFrame

The Blueprint shows the marks "new" of this frame.

```lua
BIESetNewIconFrame()
```

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIESetRecoveryAnimation

The Blueprint shows the healing on a panel.

```lua
BIESetRecoveryAnimation(InIndex: integer, InParam: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |
| `InParam` | integer | what kind |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIESetRecoveryAnimationTime

The same, after a while.

```lua
BIESetRecoveryAnimationTime(InIndex: integer, InStartTime: number, InParam: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |
| `InStartTime` | number | seconds to wait |
| `InParam` | integer | what kind |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIESetRecoveryVNumberHPMP

The Blueprint shows the numbers of a healing.

```lua
BIESetRecoveryVNumberHPMP(InIndex: integer, InStartTime: number, InValueHp: integer, InValueMp: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |
| `InStartTime` | number | seconds to wait |
| `InValueHp` | integer | the HP |
| `InValueMp` | integer | the MP |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### CalcScrollBarClickedByAnalyze

Works out how far a click on the bar scrolls.

```lua
CalcScrollBarClickedByAnalyze(InRate: number, InOffsetType: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InRate` | number | where on the bar, 0 to 1 |
| `InOffsetType` | integer | not used |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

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

**Called by** 5 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CalcScrollBarClickedByUtsusemi

Works out how far a click on the bar of the Essences scrolls.

```lua
CalcScrollBarClickedByUtsusemi(InRate: number, InOffsetType: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InRate` | number | where on the bar, 0 to 1 |
| `InOffsetType` | integer | not used |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CalcUseItemMaxNumber

Works out how many of an item one target can take at once.

```lua
CalcUseItemMaxNumber(InUseItemId: integer, InIndex: integer, InSingleUsed: boolean) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InUseItemId` | integer | the item |
| `InIndex` | integer | the place |
| `InSingleUsed` | boolean | true for an item that is used on one target |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CalcUseMessageTagParam

Works out what that message names: the demon, the stat or potential, and how much.

```lua
CalcUseMessageTagParam(InUseMessageType: integer, InUseId: integer, InIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InUseMessageType` | integer | the message |
| `InUseId` | integer | the item |
| `InIndex` | integer | the place |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CanBeDeletedAsSrc

Tells whether the demon at a place can be sent away.

```lua
CanBeDeletedAsSrc(InSrcIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InSrcIndex` | integer | the first place |

**Gives** 0 or more if it can, less if not

**Called by** 2 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CanBeSelectedAsDst

Tells whether the demon at a place can be chosen second for an exchange.

```lua
CanBeSelectedAsDst(InSrcIndex: integer, InSrcType: integer, InDstIndex: integer, InSrcCursorOffset: integer, InDstCursorOffset: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InSrcIndex` | integer | the first place |
| `InSrcType` | integer | what is there |
| `InDstIndex` | integer | the second place |
| `InSrcCursorOffset` | integer | how far the window was scrolled for the first |
| `InDstCursorOffset` | integer | how far it is scrolled for the second |

**Gives** 0 or more if it can, less if not

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### CanBeSelectedAsSrc

Tells whether the demon at a place can be chosen first for an exchange.

```lua
CanBeSelectedAsSrc(InSrcIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InSrcIndex` | integer | the first place |

**Gives** 0 or more if it can, less if not

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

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

**Called by** 4 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CanBeSelectedTarget

Tells whether the chosen skill or item can be used on a place.

```lua
CanBeSelectedTarget(InIndex: integer, InAllTarget: boolean) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |
| `InAllTarget` | boolean | true if it is for the whole party |

**Gives** boolean

**Called by** 8 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

**See** [`CreateUseSkillTargetList`](#createuseskilltargetlist), [`CreateUseItemTargetList`](#createuseitemtargetlist)

*From the game's own Blueprints that use it.*

### CanBeUseSelectedItem

Tells whether an item can be used now: you have it and somebody needs it.

```lua
CanBeUseSelectedItem(InItemId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InItemId` | integer | the item |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CanBeUseSelectedSkill

Tells whether a skill can be used now: the user can pay it and somebody needs it.

```lua
CanBeUseSelectedSkill(InUseSkillId: integer, InUseNkmIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InUseSkillId` | integer | the skill |
| `InUseNkmIndex` | integer | who uses it: the demon's number in the party, 254 for the protagonist |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### ChangeSelectedPanel

Exchanges two places: demons go into the fight, out of it, or swap.

```lua
ChangeSelectedPanel(InSrcIndex: integer, InSrcType: integer, InDstIndex: integer, InDstType: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InSrcIndex` | integer | the first place |
| `InSrcType` | integer | what is there |
| `InDstIndex` | integer | the second place |
| `InDstType` | integer | what is there |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### ChangeSortAscending

Turns the order around.

```lua
ChangeSortAscending() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### CreateAnalyzeEntryList

Makes the list of the demons you analysed.

```lua
CreateAnalyzeEntryList(InMode: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InMode` | integer | which demons |

**Gives** boolean

**Called by** 2 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CreateStockSortList

Makes the list of the stock that sorting works on.

```lua
CreateStockSortList() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CreateUseItemTargetList

Works out for each place whether an item can be used on it.

```lua
CreateUseItemTargetList(InUseItemId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InUseItemId` | integer | the item |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CreateUseSkillTargetList

Works out for each place whether a skill can be used on it.

```lua
CreateUseSkillTargetList(InUseSkillId: integer, InUseNkmIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InUseSkillId` | integer | the skill |
| `InUseNkmIndex` | integer | who uses it |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CreateUtsusemiEntryList

Makes the list of the Essences you have.

```lua
CreateUtsusemiEntryList() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CreateUtsusemiSkillBuffer

Collects the skills of the Essences for that, a few each frame.

```lua
CreateUtsusemiSkillBuffer() -> boolean
```

**Gives** true when it is done

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### DeleteCharaPanel

Sends the demon at a place away for good.

```lua
DeleteCharaPanel(InSrcIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InSrcIndex` | integer | the place |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### DeletePanelList

Takes all panels away.

```lua
DeletePanelList() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### DelPartyListFlag

Takes a property of a place away.

```lua
DelPartyListFlag(InIndex: integer, InType: E_CAMPCHARAPANELFLAG, InCursorOffset: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |
| `InType` | [E_CAMPCHARAPANELFLAG](../enums.md#e_campcharapanelflag) | the property |
| `InCursorOffset` | integer | added to the place |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### DidUseInUtsusemi

Tells whether the Essence was used before.

```lua
DidUseInUtsusemi(InIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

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

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### EntryPartyList

Sets what one place of the list is, and nothing else.

```lua
EntryPartyList(InIndex: integer, InType: E_CAMPCHARAPANELFLAG, InCursorOffset: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |
| `InType` | [E_CAMPCHARAPANELFLAG](../enums.md#e_campcharapanelflag) | what it is: the protagonist, a demon that fights, a free place … |
| `InCursorOffset` | integer | added to the place |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetAddGodParameterPoint

Gives how much Glory the last item gave.

```lua
GetAddGodParameterPoint() -> integer
```

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetAnalyzeCount

Counts the demons of the list.

```lua
GetAnalyzeCount() -> integer
```

**Gives** integer

**Called by** 9 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetAnalyzeCursorPosition

Gives where the cursor is on the screen.

```lua
GetAnalyzeCursorPosition() -> integer
```

**Gives** integer

**Called by** 3 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### GetAnalyzeDevilIdByIndex

Gives which demon it is.

```lua
GetAnalyzeDevilIdByIndex(InIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |

**Gives** integer

**Called by** 6 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetAnalyzeMaxDisplayCount

Gives how many of them are visible, at most 16.

```lua
GetAnalyzeMaxDisplayCount() -> integer
```

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### GetAnalyzeMoveCursorOffsetPositionIndex

Scrolls the list with the mouse wheel.

```lua
GetAnalyzeMoveCursorOffsetPositionIndex(InIndex: integer, InMoveIndex: integer, InScrollLock: boolean) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | where the cursor is |
| `InMoveIndex` | integer | how far |
| `InScrollLock` | boolean | true to stop at the end |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetAnalyzeMoveCursorOffsetPositionIndexByScrollBar

Scrolls the list with its bar.

```lua
GetAnalyzeMoveCursorOffsetPositionIndexByScrollBar(InIndex: integer, InMoveIndex: integer, InScrollLock: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | where the cursor is |
| `InMoveIndex` | integer | how far |
| `InScrollLock` | integer | 1 to stop at the end |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetAnalyzeMoveCursorPositionIndex

Moves the cursor and scrolls if needed.

```lua
GetAnalyzeMoveCursorPositionIndex(InIndex: integer, InMoveIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | where it is |
| `InMoveIndex` | integer | the direction |

**Gives** integer

**Called by** 2 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### GetAnalyzeNewIconByIndex

Tells whether it is still marked as new.

```lua
GetAnalyzeNewIconByIndex(InIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetAnalyzeOffsetCursorPosition

Gives how far the list is scrolled.

```lua
GetAnalyzeOffsetCursorPosition() -> integer
```

**Gives** integer

**Called by** 4 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetBattleIndexByStockIndex

Gives the place among the four who fight of the demon at a place.

```lua
GetBattleIndexByStockIndex(InIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetCharaMovingCursor

Tells whether the cursor of a list moves.

```lua
GetCharaMovingCursor(InType: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InType` | integer | 0 for the party, 1 for the analysed demons, 2 for the Essences |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetCursorIndexByUseTargetList

Finds the next place the chosen skill or item can be used on.

```lua
GetCursorIndexByUseTargetList(InStartIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InStartIndex` | integer | where to begin |

**Gives** integer

**Called by** 4 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetDevilIdByIndex

Gives which kind of demon is at a place.

```lua
GetDevilIdByIndex(InIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |

**Gives** integer

**Called by** 2 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetEnemyType

Tells which of the two lists is shown.

```lua
GetEnemyType() -> integer
```

**Gives** integer

**Called by** 4 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetISAbilityNameType

Gives the stat the message is about.

```lua
GetISAbilityNameType() -> E_ABILITYNAME_TYPE
```

**Gives** [E_ABILITYNAME_TYPE](../enums.md#e_abilityname_type)

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetISNkmIndex

Gives the demon the message is about: its number in the party.

```lua
GetISNkmIndex() -> integer
```

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### GetISSkillTekiseiGategory

Gives the potential the message is about.

```lua
GetISSkillTekiseiGategory() -> E_SKILL_TEKISEI_CATEGORY
```

**Gives** [E_SKILL_TEKISEI_CATEGORY](../enums.md#e_skill_tekisei_category)

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetISValueParam

Gives an amount of the message.

```lua
GetISValueParam(InValueIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InValueIndex` | integer | which: 0, 2 or 3 |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetItemNumber

Gives how many are chosen.

```lua
GetItemNumber() -> integer
```

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetItemNumberPosition

Gives how many are chosen, less one.

```lua
GetItemNumberPosition() -> integer
```

**Gives** integer

**Called by** 2 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetMaxNumberOfItem

Gives what `CalcUseItemMaxNumber` found.

```lua
GetMaxNumberOfItem() -> integer
```

**Gives** integer

**Called by** 2 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetMaxStockNumber

The same as `GetStockDispNumber`.

```lua
GetMaxStockNumber() -> integer
```

**Gives** integer

**Called by** 2 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetMoveCursorPositionIndex

Moves the cursor of the party window and scrolls if needed.

```lua
GetMoveCursorPositionIndex(InIndex: integer, InMoveIndex: integer, InOffsetType: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | where it is |
| `InMoveIndex` | integer | the direction |
| `InOffsetType` | integer | 0 for the first demon of an exchange, 1 for the second |

**Gives** integer

**Called by** 5 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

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

**Called by** 2 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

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

**Called by** 5 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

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

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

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

### GetNewIconFrameRate

Gives the frame the blinking marks "new" are at.

```lua
GetNewIconFrameRate() -> integer
```

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetNkmIndexOfUseTargetList

Gives the demon at a place of the window as it is scrolled now.

```lua
GetNkmIndexOfUseTargetList(InIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |

**Gives** the demon's number in the party, 254 for the protagonist, 255 for nobody

**Called by** 10 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetNkmIndexOfUseTargetListInOffset

Gives the demon at a place of the window.

```lua
GetNkmIndexOfUseTargetListInOffset(InIndex: integer, InCursorOffset: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |
| `InCursorOffset` | integer | the number of the first demon of the stock that is shown |

**Gives** the demon's number in the party, 254 for the protagonist, 255 for nobody

**Called by** 4 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetPanelIndexByNkmIndex

Gives the place of a demon.

```lua
GetPanelIndexByNkmIndex(InNkmIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InNkmIndex` | integer | the demon's number in the party |

**Gives** integer

**Called by** 4 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetPanelPositionByIndex

Works out where a panel is on the screen.

```lua
GetPanelPositionByIndex(InIndex: integer, InVec2D: Vector2D, InCheckType: integer) -> Vector2D
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |
| `InVec2D` | [Vector2D](../engine/values.md#vector2d) | where the first one is |
| `InCheckType` | integer | which window |

**Gives** [Vector2D](../engine/values.md#vector2d)

**Called by** 3 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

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

**Called by** 6 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetPartyListDstOffsetIndex

Gives how far the window is scrolled while the second demon of an exchange is chosen.

```lua
GetPartyListDstOffsetIndex() -> integer
```

**Gives** integer

**Called by** 12 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetPartyListOffsetIndex

Gives how far the party window is scrolled.

```lua
GetPartyListOffsetIndex() -> integer
```

**Gives** integer

**Called by** 23 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### GetPartyMaxDisplayCount

Gives how many of the stock are visible as the window is scrolled now, at most 12.

```lua
GetPartyMaxDisplayCount() -> integer
```

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetRecoveryAllSEFlag

Tells whether the last skill or item healed the whole party, for its sound.

```lua
GetRecoveryAllSEFlag() -> boolean
```

**Gives** boolean

**Called by** 3 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetSkillCostByNkmIndex

Gives the MP a skill costs a demon, with everything that makes it cheaper.

```lua
GetSkillCostByNkmIndex(InUseSkillId: integer, InUseNkmIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InUseSkillId` | integer | the skill |
| `InUseNkmIndex` | integer | the demon's number in the party, 254 for the protagonist |

**Gives** integer

**Called by** 2 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetSortAscending

Tells whether lists are sorted upwards.

```lua
GetSortAscending() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### GetSortCursorOffset

Gives how far that window is scrolled.

```lua
GetSortCursorOffset() -> integer
```

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetSortType

Gives by what a list is sorted.

```lua
GetSortType(InPanelType: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InPanelType` | integer | 0 for the party, 1 for the analysed demons, 2 for the Essences |

**Gives** integer

**Called by** 8 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetStockDispNumber

Gives how many places the stock has in the window: its size, or the number of demons if that is more.

```lua
GetStockDispNumber() -> integer
```

**Gives** integer

**Called by** 17 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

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

**Called by** 5 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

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

**Called by** 2 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code.*

### GetStockIndexByNkmIndex

Gives the place of a demon among those that are there.

```lua
GetStockIndexByNkmIndex(InNkmIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InNkmIndex` | integer | the demon's number in the party |

**Gives** the place, or -1

**Called by** no Blueprint of the game.

*Read in its code.*

### GetStockNumber

Counts the demons of the stock that can be shown.

```lua
GetStockNumber() -> integer
```

**Gives** integer

**Called by** 2 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetSummonTargetInStock

Finds the first demon of the stock that can be summoned, and scrolls there.

```lua
GetSummonTargetInStock(InIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | who would leave |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### GetTargetListOffsetIndex

Gives how far the window is scrolled while a target is chosen.

```lua
GetTargetListOffsetIndex() -> integer
```

**Gives** integer

**Called by** 4 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### GetUseItemMessage

Gives the number of the message for what an item did.

```lua
GetUseItemMessage(InUseItemId: integer, InIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InUseItemId` | integer | the item |
| `InIndex` | integer | the place |

**Gives** integer

**Called by** 2 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### GetUseMessageTagParam

The same, and keeps the amount for the next message.

```lua
GetUseMessageTagParam(InUseMessageType: integer, InUseId: integer, InIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InUseMessageType` | integer | the message |
| `InUseId` | integer | the item |
| `InIndex` | integer | the place |

**Gives** boolean

**Called by** 2 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetUtsusemiCount

Counts the Essences of the list.

```lua
GetUtsusemiCount() -> integer
```

**Gives** integer

**Called by** 8 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetUtsusemiCursorPosition

Gives where the cursor of the Essences is on the screen.

```lua
GetUtsusemiCursorPosition() -> integer
```

**Gives** integer

**Called by** 2 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetUtsusemiDevilIdByIndex

Gives the demon an Essence is of.

```lua
GetUtsusemiDevilIdByIndex(InIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |

**Gives** integer

**Called by** 3 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetUtsusemiItemHelpMessageIdByIndex

Gives the item an Essence is.

```lua
GetUtsusemiItemHelpMessageIdByIndex(InIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### GetUtsusemiMaxDisplayCount

Gives how many Essences are visible, at most 16.

```lua
GetUtsusemiMaxDisplayCount() -> integer
```

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetUtsusemiMoveCursorOffsetPositionIndex

Scrolls the Essences with the mouse wheel.

```lua
GetUtsusemiMoveCursorOffsetPositionIndex(InIndex: integer, InMoveIndex: integer, InScrollLock: boolean) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | where the cursor is |
| `InMoveIndex` | integer | how far |
| `InScrollLock` | boolean | true to stop at the end |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetUtsusemiMoveCursorOffsetPositionIndexByScroll

Scrolls the Essences with the bar.

```lua
GetUtsusemiMoveCursorOffsetPositionIndexByScroll(InIndex: integer, InMoveIndex: integer, InScrollLock: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | where the cursor is |
| `InMoveIndex` | integer | how far |
| `InScrollLock` | integer | 1 to stop at the end |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetUtsusemiMoveCursorPositionIndex

Moves the cursor of the Essences and scrolls if needed.

```lua
GetUtsusemiMoveCursorPositionIndex(InIndex: integer, InMoveIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | where it is |
| `InMoveIndex` | integer | the direction |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetUtsusemiNewIconByIndex

Tells whether the Essence is still marked as new.

```lua
GetUtsusemiNewIconByIndex(InIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetUtsusemiOffsetCursorPosition

Gives how far the Essences are scrolled.

```lua
GetUtsusemiOffsetCursorPosition() -> integer
```

**Gives** integer

**Called by** 3 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### InitializeCharaPanelCursor

Puts a cursor and its scrolling back to the start.

```lua
InitializeCharaPanelCursor(InType: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InType` | integer | 0 for the party |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### InitializeEntryPartyList

Fills the list from the party and the stock when a window opens.

```lua
InitializeEntryPartyList() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### InitializeSortCursor

Puts the cursor of that window somewhere.

```lua
InitializeSortCursor(InType: integer, InCursorPosition: integer, InCursorOffset: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InType` | integer | 0 for the party, 1 for the analysed demons, 2 for the Essences |
| `InCursorPosition` | integer | the line on the screen |
| `InCursorOffset` | integer | the number of the first line shown |

**Gives** boolean

**Called by** 7 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### InitializeUtsusemiSkillBuffer

Empties what was collected.

```lua
InitializeUtsusemiSkillBuffer() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### IsAnalyzeExistIndexInParty

Tells whether one of them is in your party.

```lua
IsAnalyzeExistIndexInParty(InIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### IsCharaPanelAnimation

Tells whether the panels still appear.

```lua
IsCharaPanelAnimation() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### IsDead

Tells whether the demon at a place has fallen.

```lua
IsDead(InIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### IsExistUtsusemiInShop

Tells whether the shop sells the Essence.

```lua
IsExistUtsusemiInShop(InIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### IsGuestParty

Tells whether the demon at a place is a guest of the story.

```lua
IsGuestParty(InIndex: integer, InOffsetCursor: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |
| `InOffsetCursor` | integer | added to a place of the stock |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### IsIndexPanelSummoned

Tells whether the demon at a place is one of the four who fight.

```lua
IsIndexPanelSummoned(InIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |

**Gives** boolean

**Called by** 2 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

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

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### IsMultipleUseItem

Tells whether several of an item can be used at once, such as an incense or a sutra.

```lua
IsMultipleUseItem(InUseItemId: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InUseItemId` | integer | the item |

**Gives** integer

**Called by** 2 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### IsNewIconOfAllAnalyzesOff

Tells whether no analysed demon is marked as new.

```lua
IsNewIconOfAllAnalyzesOff() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### IsNewIconOfAllUtsusemiOff

Tells whether no Essence is marked as new.

```lua
IsNewIconOfAllUtsusemiOff() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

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

**Called by** 8 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### IsSummonAnimation

Tells whether the display of a summon runs.

```lua
IsSummonAnimation() -> boolean
```

**Gives** boolean

**Called by** 4 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### MoveEnemyType

Goes to the next of the two lists.

```lua
MoveEnemyType(InMoveIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InMoveIndex` | integer | how far |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### MoveItemNumberPosition

Changes how many are used.

```lua
MoveItemNumberPosition(InMoveIndex: integer, InForceLoopEnd: boolean) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InMoveIndex` | integer | how many more, negative for less |
| `InForceLoopEnd` | boolean | true to stop at the ends instead of going around |

**Gives** integer

**Called by** 2 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### MoveOffsetSortType

Scrolls that window. Only the one of the Essences is long enough.

```lua
MoveOffsetSortType(InPanelType: integer, InMoveOffsetSortType: integer, InScrollLock: boolean) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InPanelType` | integer | 2 |
| `InMoveOffsetSortType` | integer | how far |
| `InScrollLock` | boolean | true to stop at the end |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### MoveSortType

Moves the cursor in the window that asks how to sort.

```lua
MoveSortType(InPanelType: integer, InMoveSortType: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InPanelType` | integer | 0 for the party, 1 for the analysed demons, 2 for the Essences |
| `InMoveSortType` | integer | how far |

**Gives** integer

**Called by** 3 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### RebuildStatusCharaList

Gives the status window the party to turn the pages of.

```lua
RebuildStatusCharaList(StatusUIDataObj: UIStatusCtrlDataObjCampParty)
```

| Takes | Type | |
| --- | --- | --- |
| `StatusUIDataObj` | UIStatusCtrlDataObjCampParty | the status window's data |

**Called by** 6 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### RebuildStatusCharaList_Analyze

Gives it the analysed demons.

```lua
RebuildStatusCharaList_Analyze(StatusUIDataObj: UIStatusCtrlDataObjCampParty)
```

| Takes | Type | |
| --- | --- | --- |
| `StatusUIDataObj` | UIStatusCtrlDataObjCampParty | the status window's data |

**Called by** 2 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### RebuildStatusCharaList_Utsusemi

Gives it the Essences.

```lua
RebuildStatusCharaList_Utsusemi(StatusUIDataObj: UIStatusCtrlDataObjCampParty)
```

| Takes | Type | |
| --- | --- | --- |
| `StatusUIDataObj` | UIStatusCtrlDataObjCampParty | the status window's data |

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### ResetCharaMovingCursor

Notes that the button was let go.

```lua
ResetCharaMovingCursor(InType: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InType` | integer | 0 for the summon window, 1 for the status window |

**Gives** boolean

**Called by** 2 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

**See** [`SetCharaMovingCursor`](#setcharamovingcursor)

*From the game's own Blueprints that use it.*

### ResetMovingCursor

Notes that it stopped.

```lua
ResetMovingCursor(InType: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InType` | integer | not used |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### ResetReserveHPMPParam

Takes that preview away from all panels.

```lua
ResetReserveHPMPParam() -> boolean
```

**Gives** boolean

**Called by** 7 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### ResetUnselectablePanel

Lights all panels again.

```lua
ResetUnselectablePanel() -> boolean
```

**Gives** boolean

**Called by** 7 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### ResetUnselectablePanelByUtsusemi

Lights them again, but not those already used.

```lua
ResetUnselectablePanelByUtsusemi(InIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the one that stayed |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetAnalyzeCursorPositionIndex

Puts the cursor of the analysed demons somewhere.

```lua
SetAnalyzeCursorPositionIndex(InCursorPosition: integer, InCursorOffset: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InCursorPosition` | integer | the place on the screen |
| `InCursorOffset` | integer | the number of the first one shown |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetAnalyzeInitializeCursorPositionIndex

Puts the cursor on a demon and scrolls there.

```lua
SetAnalyzeInitializeCursorPositionIndex(InIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | its place in the whole list |

**Gives** the place on the screen

**Called by** 2 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetAnalyzeNewIconByIndex

Takes the mark away.

```lua
SetAnalyzeNewIconByIndex(InIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |

**Gives** boolean

**Called by** 2 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### SetAnalyzeNewIconByOffsetIndex

Takes the mark away.

```lua
SetAnalyzeNewIconByOffsetIndex(InEnemyType: integer, InOffsetIndex: integer, InIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InEnemyType` | integer | not used |
| `InOffsetIndex` | integer | the number of the first one shown |
| `InIndex` | integer | the place |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetAnalyzePanelPositionBySelectAnalyzeId

Finds the remembered demon after sorting.

```lua
SetAnalyzePanelPositionBySelectAnalyzeId() -> integer
```

**Gives** its place, or -1

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetCharaMovingCursor

The same as `SetMovingCursor`, for the lists.

```lua
SetCharaMovingCursor(InType: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InType` | integer | 0 for the party, 1 for the analysed demons, 2 for the Essences |

**Gives** boolean

**Called by** 9 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetEnemyType

Changes between the two lists of analysed demons.

```lua
SetEnemyType(InEnemyType: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InEnemyType` | integer | 0 or 1 |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### SetEnemyTypeCursor

Goes to one of the two lists.

```lua
SetEnemyTypeCursor(InIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | 0 or 1 |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetExtractSortUtsusemiList

Sorts the Essences by one of the finer orders, such as a skill.

```lua
SetExtractSortUtsusemiList(InSortType: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InSortType` | integer | by what |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetItemCalcOnPanelAll

The same for all panels.

```lua
SetItemCalcOnPanelAll(InUseItemId: integer, InUseItemNumber: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InUseItemId` | integer | the item |
| `InUseItemNumber` | integer | how many at once |

**Gives** boolean

**Called by** 4 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

**See** [`SetItemCalcOnPanelByIndex`](#setitemcalconpanelbyindex)

*Read in its code. From the game's own Blueprints that use it.*

### SetItemCalcOnPanelByIndex

Shows on a panel what its HP and MP would be after an item.

```lua
SetItemCalcOnPanelByIndex(InUseItemId: integer, InIndex: integer, InUseItemNumber: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InUseItemId` | integer | the item |
| `InIndex` | integer | the place |
| `InUseItemNumber` | integer | how many at once |

**Gives** boolean

**Called by** 5 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetItemNumberPosition

Puts the choice of how many back to one.

```lua
SetItemNumberPosition() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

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

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code.*

### SetMovePanelSpeed

Sets how fast panels slide.

```lua
SetMovePanelSpeed(InCategory: integer, InMoveSpeed: number) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InCategory` | integer | 0 for the first panel of an exchange, 1 for the second |
| `InMoveSpeed` | number | the speed |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetMovingCursor

Notes that the cursor of the sorting window moves, so that a held button repeats.

```lua
SetMovingCursor(InType: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InType` | integer | not used |

**Gives** boolean

**Called by** 3 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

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

**Called by** 5 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetPartyInitializeCursorPositionIndex

Finds the panel of one of those who fight.

```lua
SetPartyInitializeCursorPositionIndex(InIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | which of them, counted without the free places |

**Gives** integer

**Called by** 4 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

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

**Called by** 5 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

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

**Called by** 9 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetPartyPanelPositionBySelectNkmId

Finds the remembered demon after sorting.

```lua
SetPartyPanelPositionBySelectNkmId(InType: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InType` | integer | not used |

**Gives** its place, or -1

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetSkillCalcOnPanelAll

The same for all panels.

```lua
SetSkillCalcOnPanelAll(InUseSkillId: integer, InUseNkmIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InUseSkillId` | integer | the skill |
| `InUseNkmIndex` | integer | who uses it |

**Gives** boolean

**Called by** 3 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

**See** [`SetSkillCalcOnPanelByIndex`](#setskillcalconpanelbyindex)

*Read in its code. From the game's own Blueprints that use it.*

### SetSkillCalcOnPanelByIndex

Shows on a panel what its HP and MP would be after a skill.

```lua
SetSkillCalcOnPanelByIndex(InUseSkillId: integer, InUseNkmIndex: integer, InIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InUseSkillId` | integer | the skill |
| `InUseNkmIndex` | integer | who uses it |
| `InIndex` | integer | the place |

**Gives** boolean

**Called by** 4 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetSortAnalyzeList

Sorts the list.

```lua
SetSortAnalyzeList(InSortType: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InSortType` | integer | by what |

**Gives** boolean

**Called by** 2 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetSortAscending

Sets whether lists are sorted upwards.

```lua
SetSortAscending(InAscending: boolean) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InAscending` | boolean | true for upwards |

**Gives** boolean

**Called by** 7 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetSortStockList

Sorts that list.

```lua
SetSortStockList(InSortType: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InSortType` | integer | by what |

**Gives** boolean

**Called by** 2 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### SetSortType

Sets by what a list is sorted.

```lua
SetSortType(InPanelType: integer, InSortType: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InPanelType` | integer | 0 for the party, 1 for the analysed demons, 2 for the Essences |
| `InSortType` | integer | by what |

**Gives** boolean

**Called by** 14 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetSortUtsusemiList

Sorts the Essences.

```lua
SetSortUtsusemiList(InSortType: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InSortType` | integer | by what |

**Gives** boolean

**Called by** 2 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetStockInitializeCursorPositionIndex

Finds the panel of a demon of the stock and scrolls there.

```lua
SetStockInitializeCursorPositionIndex(InIndex: integer, InType: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | which of the stock |
| `InType` | integer | 0 for the first demon of an exchange, 1 for the second |

**Gives** integer

**Called by** 5 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetStockSortToParty

Gives the stock the order of the sorted list. The save keeps it.

```lua
SetStockSortToParty() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetTargetListOffsetIndex

Scrolls the window while a target is chosen.

```lua
SetTargetListOffsetIndex(InOffsetIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InOffsetIndex` | integer | the number of the first demon of the stock to show |

**Gives** boolean

**Called by** 3 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### SetUnselectablePanelByUtsusemi

Darkens all Essences but one.

```lua
SetUnselectablePanelByUtsusemi(InIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the one that stays |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetUnselectableTargetPanelOn

Darkens all panels but one.

```lua
SetUnselectableTargetPanelOn(InIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place that stays |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetUseItemTargetListPanel

Darkens the panels an item cannot be used on.

```lua
SetUseItemTargetListPanel(InUseItemId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InUseItemId` | integer | the item |

**Gives** boolean

**Called by** 6 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### SetUseSkillTargetListPanel

Darkens the panels a skill cannot be used on.

```lua
SetUseSkillTargetListPanel(InUseSkillId: integer, InUseNkmIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InUseSkillId` | integer | the skill |
| `InUseNkmIndex` | integer | who uses it |

**Gives** boolean

**Called by** 3 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetUtsusemiCursorPositionIndex

Puts the cursor of the Essences somewhere.

```lua
SetUtsusemiCursorPositionIndex(InCursorPosition: integer, InCursorOffset: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InCursorPosition` | integer | the place on the screen |
| `InCursorOffset` | integer | the number of the first one shown |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetUtsusemiInitializeCursorPositionIndex

Puts the cursor on an Essence and scrolls there.

```lua
SetUtsusemiInitializeCursorPositionIndex(InIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | its place in the whole list |

**Gives** the place on the screen

**Called by** 2 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetUtsusemiNewIconByIndex

Takes the mark away.

```lua
SetUtsusemiNewIconByIndex(InIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |

**Gives** boolean

**Called by** 2 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetUtsusemiNewIconByOffsetIndex

Takes the mark away.

```lua
SetUtsusemiNewIconByOffsetIndex(InOffsetIndex: integer, InIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InOffsetIndex` | integer | the number of the first one shown |
| `InIndex` | integer | the place |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### SetUtsusemiPanelPositionBySelectUtsusemiId

Finds the remembered Essence after sorting.

```lua
SetUtsusemiPanelPositionBySelectUtsusemiId() -> integer
```

**Gives** its place, or -1

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SortUtsusemiSkillBuffer

Sorts what was collected, a few each frame.

```lua
SortUtsusemiSkillBuffer() -> boolean
```

**Gives** true when it is done

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### StartCharaPanelAnimation

Lets the panels appear one after another.

```lua
StartCharaPanelAnimation() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### StartCharaPanelFadeOutAnimation

Lets the panels fade out.

```lua
StartCharaPanelFadeOutAnimation() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### StartMovePanelAnimation

Lets a panel slide.

```lua
StartMovePanelAnimation(InCategory: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InCategory` | integer | 0 or 1, one of the two panels |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code.*

### StartSummonAnimation

Lets the display of a summon begin.

```lua
StartSummonAnimation(InWaitTime: number) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InWaitTime` | number | how long it waits first |

**Gives** boolean

**Called by** 3 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code.*

### StopCharaPanelAnimation

Ends that.

```lua
StopCharaPanelAnimation() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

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

### UpDateAnalyzeExistInParty

Works out which of them are in your party.

```lua
UpDateAnalyzeExistInParty() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### UseItem

Uses an item from the menu.

```lua
UseItem(InUseItemId: integer, InIndex: integer, InSingleUsed: boolean, InUseItemNumber: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InUseItemId` | integer | the item |
| `InIndex` | integer | the place of the target |
| `InSingleUsed` | boolean | true for one target, false for the whole party |
| `InUseItemNumber` | integer | how many at once |

**Gives** true if it did something

**Called by** 2 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### UseSkill

Uses a healing skill from the menu: the MP are paid, and each target gets its HP or loses its ailment.

```lua
UseSkill(InUseSkillId: integer, InUseNkmIndex: integer, InTargetIndex: integer, InSingleUsed: boolean) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InUseSkillId` | integer | the skill |
| `InUseNkmIndex` | integer | who uses it: the demon's number in the party, 254 for the protagonist |
| `InTargetIndex` | integer | the place of the target |
| `InSingleUsed` | boolean | true for one target, false for the whole party |

**Gives** true if it did something

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*
