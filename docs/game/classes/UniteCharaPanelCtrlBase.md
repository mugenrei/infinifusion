# The windows of the World of Shadows

`/Script/Project.UniteCharaPanelCtrlBase`, a kind of `Actor`.

Everything in the World of Shadows that lists demons: the party, the Compendium, Dyad, Reverse, Special and Essence Fusion. The Blueprint `BP_UniteCharaPanelCtrl_C` draws them; this class makes the lists and keeps cursors and scrolling. What a fusion gives and costs comes from [`smtvv.unite`](../unite.md).

Each list has its cursor (the place on the screen) and its offset (the number of the first one shown). A number in the whole list is the two together. The Compendium, Reverse and Special Fusion and the Essences show 16 at once; the second demon of a Dyad Fusion shows three.

| Function | What it does |
| --- | --- |
| [`AddPartyListFlag`](#addpartylistflag) | Marks a place of the list with one more property. |
| [`ApplyCharaPanelCursorCtrl`](#applycharapanelcursorctrl) | Takes over a cursor and offset that were set from outside. |
| [`BackUpForSortPartyData`](#backupforsortpartydata) | Remembers the demon under the cursor before sorting. |
| [`BIESetFadeOutPanelAnimation`](#biesetfadeoutpanelanimation) | The Blueprint lets a panel fade out. |
| [`BIESetInitializePanelAnimation`](#biesetinitializepanelanimation) | The Blueprint lets a panel appear. |
| [`BIESetUniteCharaPanelUnselectablePanelOff`](#biesetunitecharapanelunselectablepaneloff) | The Blueprint lights a panel again. |
| [`BIESetUniteCharaPanelUnselectablePanelOn`](#biesetunitecharapanelunselectablepanelon) | The Blueprint darkens a panel. |
| [`CalcDevilBookCost`](#calcdevilbookcost) | Works out the price at a place of the Compendium. |
| [`CalcDevilBookCursorPositionByDataIndex`](#calcdevilbookcursorpositionbydataindex) | Puts the cursor of the Compendium on a demon and scrolls there. |
| [`CalcDevilBookPanelParam`](#calcdevilbookpanelparam) | Gives what the panel at a place of the Compendium shows. |
| [`CalcDevilBookPanelParamByDevilId`](#calcdevilbookpanelparambydevilid) | Gives what the panel of a demon of the Compendium shows. |
| [`CalcFResultDevilExpByCursorOffset`](#calcfresultdevilexpbycursoroffset) | Works out the experience the result of a pair gets. |
| [`CalcFusionCombineAnimationPos`](#calcfusioncombineanimationpos) | Gives a point between two. |
| [`CalcScrollBarClickedByDevilBook`](#calcscrollbarclickedbydevilbook) | Works out how far a click on the bar of the Compendium scrolls. |
| [`CalcScrollBarClickedByParty`](#calcscrollbarclickedbyparty) | Works out how far a click on the bar of the summon window scrolls. |
| [`CalcScrollBarClickedBySearchFusion`](#calcscrollbarclickedbysearchfusion) | Works out how far a click on the bar of Reverse Fusion scrolls. |
| [`CalcScrollBarClickedBySpecialFusion`](#calcscrollbarclickedbyspecialfusion) | Works out how far a click on the bar of Special Fusion scrolls. |
| [`CalcScrollBarClickedByUtsusemi`](#calcscrollbarclickedbyutsusemi) | Works out how far a click on the bar of the Essences scrolls. |
| [`CalcSearchFusionCursorPositionByDataIndex`](#calcsearchfusioncursorpositionbydataindex) | Puts the cursor of Reverse Fusion on a demon and scrolls there. |
| [`CalcSpecialFusionCursorPositionByDataIndex`](#calcspecialfusioncursorpositionbydataindex) | Puts the cursor of Special Fusion on a demon and scrolls there. |
| [`CalcSpecialFusionResultExpByIndex`](#calcspecialfusionresultexpbyindex) | Works out the experience the result at a place gets. |
| [`CalcSpecialFusionSecondResultExp`](#calcspecialfusionsecondresultexp) | Works out the experience the result of the chosen one gets. |
| [`CalcUtsusemiFusionCursorPositionByDataIndex`](#calcutsusemifusioncursorpositionbydataindex) | Puts the cursor of the Essences on one of them and scrolls there. |
| [`CanBeDeletedAsSrc`](#canbedeletedassrc) | Tells whether the demon at a place can be sent away. |
| [`CanBeSelectedAsDst`](#canbeselectedasdst) | Tells whether the demon at a place can be chosen second for an exchange. |
| [`CanBeSelectedAsFusionFirst`](#canbeselectedasfusionfirst) | Tells what forbids to choose a demon first. |
| [`CanBeSelectedAsFusionSecond`](#canbeselectedasfusionsecond) | Tells what forbids to fuse with the one under the cursor. |
| [`CanBeSelectedAsSearchFusion`](#canbeselectedassearchfusion) | Tells what forbids to choose it. |
| [`CanBeSelectedAsSpecialFusionSecond`](#canbeselectedasspecialfusionsecond) | Tells what forbids the chosen Special Fusion. |
| [`CanBeSelectedAsSrc`](#canbeselectedassrc) | Tells whether the demon at a place can be chosen first for an exchange. |
| [`CanBeSelectedAsStatusTarget`](#canbeselectedasstatustarget) | Tells whether a place has somebody to show in the status window. |
| [`CanBeSelectedAsUtsusemi`](#canbeselectedasutsusemi) | Tells whether the Essence at a place can be used: you have it. |
| [`CanBeSelectedAsUtsusemiDevil`](#canbeselectedasutsusemidevil) | Tells whether you have the Essence of a demon. |
| [`CanBeSelectedAsUtsusemiNkmIndex`](#canbeselectedasutsuseminkmindex) | Tells whether the demon at a place can take the Essence. |
| [`ChangeSelectedPanel`](#changeselectedpanel) | Exchanges two places: demons go into the fight, out of it, or swap. |
| [`CheckCombineNumFromSearchFusionList`](#checkcombinenumfromsearchfusionlist) | Counts the pairs that make a demon. |
| [`CheckDevilBookSummonError`](#checkdevilbooksummonerror) | Tells what forbids to summon a demon from the Compendium. |
| [`CreateDevilBookEntryList`](#createdevilbookentrylist) | Lists the demons of the Compendium. |
| [`CreateDevilBookRewriteList`](#createdevilbookrewritelist) | Lists the demons of your party that differ from the Compendium, to be written into it. |
| [`CreateFusionResultEntryList`](#createfusionresultentrylist) | Lists every demon the first one can be fused with, and what comes out. |
| [`CreateSearchExFusionList`](#createsearchexfusionlist) | Works out Reverse Compendium Fusion: every demon that can be made with the Compendium. |
| [`CreateSearchExFusionListAsync`](#createsearchexfusionlistasync) | The same in the background, because it takes long. |
| [`CreateSearchFusionCombinationList`](#createsearchfusioncombinationlist) | Lists the pairs that make the chosen demon. |
| [`CreateSearchFusionList`](#createsearchfusionlist) | Lists every demon Reverse Fusion can make. |
| [`CreateSpecialFusionList`](#createspecialfusionlist) | Lists the Special Fusions. |
| [`CreateStockSortList`](#createstocksortlist) | Makes the list of the stock that sorting works on. |
| [`CreateUtsusemiEntryList`](#createutsusemientrylist) | Makes the list of the Essences you have. |
| [`CreateUtsusemiSkillBuffer`](#createutsusemiskillbuffer) | Collects the skills of the Essences for that, a few each frame. |
| [`DeleteCharaPanel`](#deletecharapanel) | Sends the demon at a place away for good. |
| [`DeletePanelList`](#deletepanellist) | Takes all panels away. |
| [`DelPartyListFlag`](#delpartylistflag) | Takes a property of a place away. |
| [`EntryDevilBook`](#entrydevilbook) | Writes a demon of your party into the Compendium as it is now. |
| [`EntryDevilBookAll`](#entrydevilbookall) | Writes all of them. |
| [`EntryNkmList`](#entrynkmlist) | Sets which demon stands at a place of the party's list. |
| [`EntryPartyList`](#entrypartylist) | Sets what one place of the list is, and nothing else. |
| [`GetBattleIndexByStockIndex`](#getbattleindexbystockindex) | Gives the place among the four who fight of the demon at a place. |
| [`GetDevilBookCost`](#getdevilbookcost) | Gives the price at a place of the Compendium. |
| [`GetDevilBookCostFontColor`](#getdevilbookcostfontcolor) | Tells how the price is written. |
| [`GetDevilBookCount`](#getdevilbookcount) | Counts the demons of the Compendium's list. |
| [`GetDevilBookCursorPosition`](#getdevilbookcursorposition) | Gives where the cursor of the Compendium is on the screen. |
| [`GetDevilBookDevilIdByIndex`](#getdevilbookdevilidbyindex) | Gives the demon at a place of the Compendium as it is scrolled now. |
| [`GetDevilBookMaxDisplayCount`](#getdevilbookmaxdisplaycount) | Gives how many demons of the Compendium are visible, at most 16. |
| [`GetDevilBookMoveCategoryCursorPositionIndex`](#getdevilbookmovecategorycursorpositionindex) | Keeps the cursor on the same demon when the page changes. |
| [`GetDevilBookMoveCursorOffsetPositionIndex`](#getdevilbookmovecursoroffsetpositionindex) | Scrolls the Compendium with the mouse wheel. |
| [`GetDevilBookMoveCursorOffsetPositionIndexByScroll`](#getdevilbookmovecursoroffsetpositionindexbyscroll) | Scrolls the Compendium with its bar. |
| [`GetDevilBookMoveCursorPositionIndex`](#getdevilbookmovecursorpositionindex) | Moves the cursor of the Compendium and scrolls if needed. |
| [`GetDevilBookOffsetCursorPosition`](#getdevilbookoffsetcursorposition) | Gives how far the Compendium is scrolled. |
| [`GetDevilBookType`](#getdevilbooktype) | Tells which page of the Compendium is shown. |
| [`GetDevilIdByIndex`](#getdevilidbyindex) | Gives which kind of demon is at a place. |
| [`GetDevilIdOfFusionFirst`](#getdevilidoffusionfirst) | Gives the first demon that was chosen. |
| [`GetDevilIdOfFusionResult`](#getdevilidoffusionresult) | Gives what they become. |
| [`GetDevilIdOfFusionResultCost`](#getdevilidoffusionresultcost) | Gives what that costs. |
| [`GetDevilIdOfFusionSecond`](#getdevilidoffusionsecond) | Gives the second demon that was chosen. |
| [`GetFFirstDevilIdByCursorOffset`](#getffirstdevilidbycursoroffset) | Gives the first demon of a pair. |
| [`GetFFirstDevilInfoByCursorOffset`](#getffirstdevilinfobycursoroffset) | Gives the first demon of a pair with its price and where it comes from. |
| [`GetFFirstNkmIndexByCursorOffset`](#getffirstnkmindexbycursoroffset) | Gives the first demon of a pair: its number in the party, or -1. |
| [`GetFResultDevilIdByCursorOffset`](#getfresultdevilidbycursoroffset) | Gives what a pair becomes. |
| [`GetFResultDevilInfoByCursorOffset`](#getfresultdevilinfobycursoroffset) | Gives what a pair becomes with its price, experience, level, HP and MP, and whether it can be made. |
| [`GetFSecondDevilIdByCursorOffset`](#getfseconddevilidbycursoroffset) | Gives the second demon of a pair. |
| [`GetFSecondDevilInfoByCursorOffset`](#getfseconddevilinfobycursoroffset) | Gives the second demon of a pair with its price and where it comes from. |
| [`GetFSecondDisplayCursorPosition`](#getfseconddisplaycursorposition) | Gives the panel the cursor is on: 3 to 5. |
| [`GetFSecondMoveCharaCursor`](#getfsecondmovecharacursor) | Moves the cursor of that list. |
| [`GetFSecondMoveOffsetCursor`](#getfsecondmoveoffsetcursor) | Scrolls that list; it goes around at the ends. |
| [`GetFSecondNkmIndexByCursorOffset`](#getfsecondnkmindexbycursoroffset) | Gives the second demon of a pair: its number in the party, or -1. |
| [`GetFusionCombineAnimationMoveDistance`](#getfusioncombineanimationmovedistance) | Gives over how many panels it slides. |
| [`GetFusionCombineAnimationMoveType`](#getfusioncombineanimationmovetype) | Tells the direction: 1 for upwards. |
| [`GetFusionCombineAnimationRate`](#getfusioncombineanimationrate) | Gives how much of it is done, 0 to 1. |
| [`GetFusionCombineAnimationTimeMax`](#getfusioncombineanimationtimemax) | Gives how long it takes: 0.27 seconds. |
| [`GetFusionCombineDispIDList`](#getfusioncombinedispidlist) | Lists the pairs the slide shows. |
| [`GetFusionCount`](#getfusioncount) | Counts what the first demon can be fused with. |
| [`GetFusionCursorOffset`](#getfusioncursoroffset) | Gives how far that list is scrolled. |
| [`GetFusionCursorPosition`](#getfusioncursorposition) | Gives where the cursor of that list is on the screen, 0 to 2. |
| [`GetFusionMaxDisplayCount`](#getfusionmaxdisplaycount) | Gives how many of that list are visible, at most 3. |
| [`GetFusionPanelPositionByIndex`](#getfusionpanelpositionbyindex) | Works out where a panel of a fusion is on the screen. |
| [`GetMaxStockNumber`](#getmaxstocknumber) | The same as `GetStockDispNumber`. |
| [`GetMoveCursorPositionIndex`](#getmovecursorpositionindex) | Moves the cursor of the party and scrolls if needed. |
| [`GetMoveOffsetCursorPositionIndex`](#getmoveoffsetcursorpositionindex) | Scrolls the summon window with the mouse wheel. |
| [`GetMoveOffsetCursorPositionIndexByScrollBar`](#getmoveoffsetcursorpositionindexbyscrollbar) | Scrolls the summon window with its bar. |
| [`GetMovePanelAnimation`](#getmovepanelanimation) | Moves a sliding panel on by one frame. |
| [`GetMovePanelPosition`](#getmovepanelposition) | Gives where a sliding panel is. |
| [`GetNkmIndexOfFusionFirst`](#getnkmindexoffusionfirst) | Gives the first demon that was chosen: its number in the party. |
| [`GetNkmIndexOfUseTargetList`](#getnkmindexofusetargetlist) | Gives the demon at a place of the window as it is scrolled now. |
| [`GetNkmIndexOfUseTargetListInOffset`](#getnkmindexofusetargetlistinoffset) | Gives the demon at a place of the window. |
| [`GetNkmParamForResultPanel`](#getnkmparamforresultpanel) | Gives what the panel of a result shows. |
| [`GetPanelPositionByIndex`](#getpanelpositionbyindex) | Works out where a panel is on the screen. |
| [`GetPartyCursorWithInDrawRange`](#getpartycursorwithindrawrange) | Turns a place in the whole list into the place on the screen. |
| [`GetPartyListDstOffsetIndex`](#getpartylistdstoffsetindex) | Gives how far the window is scrolled while the second demon of an exchange is chosen. |
| [`GetPartyListOffsetIndex`](#getpartylistoffsetindex) | Gives how far the party is scrolled. |
| [`GetPartyMaxDisplayCount`](#getpartymaxdisplaycount) | Gives how many of the stock are visible as the window is scrolled now, at most 12. |
| [`GetResultDevilCostFontColor`](#getresultdevilcostfontcolor) | Tells how the price is written. |
| [`GetResultDevilHpMpFontColor`](#getresultdevilhpmpfontcolor) | Tells how its HP and MP are written. |
| [`GetResultDevilLevelFontColor`](#getresultdevillevelfontcolor) | Tells how the level of a result is written: the usual way or as a warning. |
| [`GetReturnDataFromStatusUI`](#getreturndatafromstatusui) | Works out where the cursor belongs after the status window was turned to another demon. |
| [`GetRewriteType`](#getrewritetype) | Tells which of them is shown. |
| [`GetSearchFusionDevilCount`](#getsearchfusiondevilcount) | Counts what Reverse Fusion can make. |
| [`GetSearchFusionDevilCursorPosition`](#getsearchfusiondevilcursorposition) | Gives where the cursor of Reverse Fusion is on the screen. |
| [`GetSearchFusionDevilIdByIndex`](#getsearchfusiondevilidbyindex) | Gives the demon at a place of Reverse Fusion as it is scrolled now. |
| [`GetSearchFusionDevilMaxDisplayCount`](#getsearchfusiondevilmaxdisplaycount) | Gives how many of them are visible, at most 16. |
| [`GetSearchFusionDevilMoveCursorPositionIndex`](#getsearchfusiondevilmovecursorpositionindex) | Moves the cursor of Reverse Fusion and scrolls if needed. |
| [`GetSearchFusionDevilOffsetCursorPosition`](#getsearchfusiondeviloffsetcursorposition) | Gives how far Reverse Fusion is scrolled. |
| [`GetSearchFusionMoveCursorOffsetPositionIndex`](#getsearchfusionmovecursoroffsetpositionindex) | Scrolls Reverse Fusion with the mouse wheel. |
| [`GetSearchFusionMoveCursorOffsetPositionIndexByScroll`](#getsearchfusionmovecursoroffsetpositionindexbyscroll) | Scrolls Reverse Fusion with its bar. |
| [`GetSpecialFusionDevilByIndex`](#getspecialfusiondevilbyindex) | Gives the same with its price and level. |
| [`GetSpecialFusionDevilCount`](#getspecialfusiondevilcount) | Counts the Special Fusions. |
| [`GetSpecialFusionDevilCursorPosition`](#getspecialfusiondevilcursorposition) | Gives where the cursor of Special Fusion is on the screen. |
| [`GetSpecialFusionDevilIdByIndex`](#getspecialfusiondevilidbyindex) | Gives the demon at a place of Special Fusion as it is scrolled now. |
| [`GetSpecialFusionDevilMaxDisplayCount`](#getspecialfusiondevilmaxdisplaycount) | Gives how many Special Fusions are visible, at most 16. |
| [`GetSpecialFusionDevilMoveCursorPositionIndex`](#getspecialfusiondevilmovecursorpositionindex) | Moves the cursor of Special Fusion and scrolls if needed. |
| [`GetSpecialFusionDevilOffsetCursorPosition`](#getspecialfusiondeviloffsetcursorposition) | Gives how far Special Fusion is scrolled. |
| [`GetSpecialFusionDevilSecondCursorPosition`](#getspecialfusiondevilsecondcursorposition) | Gives where the cursor is within the chosen Special Fusion. |
| [`GetSpecialFusionMoveCursorOffsetPositionIndex`](#getspecialfusionmovecursoroffsetpositionindex) | Scrolls Special Fusion with the mouse wheel. |
| [`GetSpecialFusionMoveCursorOffsetPositionIndexByScroll`](#getspecialfusionmovecursoroffsetpositionindexbyscroll) | Scrolls Special Fusion with its bar. |
| [`GetSpecialFusionResultDevil`](#getspecialfusionresultdevil) | Gives what it makes. |
| [`GetSpecialFusionSecondDevilByIndex`](#getspecialfusionseconddevilbyindex) | Gives the demon at a place of the chosen Special Fusion. |
| [`GetSpecialFusionSecondMoveCursorPositionIndex`](#getspecialfusionsecondmovecursorpositionindex) | Moves the cursor within the chosen Special Fusion. |
| [`GetSpecialFusionSourceDevil`](#getspecialfusionsourcedevil) | Gives one of the demons it needs, and whether you have it. |
| [`GetSpecialFusionSourceNum`](#getspecialfusionsourcenum) | Counts the demons the chosen Special Fusion needs. |
| [`GetStockDispNumber`](#getstockdispnumber) | Gives how many places the stock has in the window: its size, or the number of demons if that is more. |
| [`GetStockIndexByAddOffset`](#getstockindexbyaddoffset) | Adds the offset to a place of the stock; the four who fight keep theirs. |
| [`GetStockIndexByBattleIndex`](#getstockindexbybattleindex) | Gives the place in the stock of a demon that fights. |
| [`GetStockNumber`](#getstocknumber) | Counts the demons of the stock that can be shown. |
| [`GetTutorialMessageId`](#gettutorialmessageid) | Gives the number of a tutorial's text. |
| [`GetUseSearchType`](#getusesearchtype) | Tells what Reverse Fusion may use. |
| [`GetUtsusemiCount`](#getutsusemicount) | Counts the Essences of the list. |
| [`GetUtsusemiCursorPosition`](#getutsusemicursorposition) | Gives where the cursor of the Essences is on the screen. |
| [`GetUtsusemiDevilIdByIndex`](#getutsusemidevilidbyindex) | Gives the demon an Essence is of. |
| [`GetUtsusemiMaxDisplayCount`](#getutsusemimaxdisplaycount) | Gives how many Essences are visible, at most 16. |
| [`GetUtsusemiMoveCursorOffsetPositionIndex`](#getutsusemimovecursoroffsetpositionindex) | Scrolls the Essences with the mouse wheel. |
| [`GetUtsusemiMoveCursorOffsetPositionIndexByScroll`](#getutsusemimovecursoroffsetpositionindexbyscroll) | Scrolls the Essences with the bar. |
| [`GetUtsusemiMoveCursorPositionIndex`](#getutsusemimovecursorpositionindex) | Moves the cursor of the Essences and scrolls if needed. |
| [`GetUtsusemiNewIconByIndex`](#getutsuseminewiconbyindex) | Tells whether the Essence is still marked as new. |
| [`GetUtsusemiOffsetCursorPosition`](#getutsusemioffsetcursorposition) | Gives how far the Essences are scrolled. |
| [`InitializeCharaPanelCursor`](#initializecharapanelcursor) | Puts the cursor and the scrolling of a window back to the start. |
| [`InitializeEntryPartyList`](#initializeentrypartylist) | Fills the list from the party and the stock when a window opens. |
| [`InitializeUtsusemiSkillBuffer`](#initializeutsusemiskillbuffer) | Empties what was collected. |
| [`IsCharaPanelAnimation`](#ischarapanelanimation) | Tells whether the panels still appear. |
| [`IsDead`](#isdead) | Tells whether the demon at a place has fallen. |
| [`IsDevilBookExistIndexInDevilBook`](#isdevilbookexistindexindevilbook) | Tells whether the demon at a place is in the Compendium. |
| [`IsExistUtsusemiInShop`](#isexistutsusemiinshop) | Tells whether the shop sells the Essence. |
| [`IsFusionCombineAnimation`](#isfusioncombineanimation) | Tells whether it slides. |
| [`IsFusionExistDevilIdInDevilBook`](#isfusionexistdevilidindevilbook) | Tells whether a demon is in the Compendium. |
| [`IsFusionExistDevilIdInParty`](#isfusionexistdevilidinparty) | Tells whether a demon is in your party. |
| [`IsGuestParty`](#isguestparty) | Tells whether the demon at a place is a guest of the story. |
| [`IsIndexPanelSummoned`](#isindexpanelsummoned) | Tells whether the demon at a place is one of the four who fight. |
| [`IsMovePanelAnimation`](#ismovepanelanimation) | Tells whether a panel slides. |
| [`IsPartyCursorWithInDrawRange`](#ispartycursorwithindrawrange) | Tells whether a place is visible. |
| [`IsSearchExFusionCompleteSearch`](#issearchexfusioncompletesearch) | Tells whether that is done. |
| [`IsSearchExFusionNowSearching`](#issearchexfusionnowsearching) | Tells whether that is under way. |
| [`IsSearchFusionCombinationListCompleteSearch`](#issearchfusioncombinationlistcompletesearch) | Tells whether that is done. |
| [`IsSearchFusionCombinationListNowSearching`](#issearchfusioncombinationlistnowsearching) | Tells whether that is under way. |
| [`IsSummonAnimation`](#issummonanimation) | Tells whether the display of a summon runs. |
| [`IsValidDevilBookPartyMakkaDiffColor`](#isvaliddevilbookpartymakkadiffcolor) | Always false. |
| [`IsValidInputCtrl`](#isvalidinputctrl) | Always true. |
| [`MoveDevilBookType`](#movedevilbooktype) | Goes to the next page of the Compendium. |
| [`MoveRewriteType`](#moverewritetype) | Goes to the next of them. |
| [`RebuildStatusCharaList_Browse`](#rebuildstatuscharalist_browse) | Gives it the Compendium. |
| [`RebuildStatusCharaList_FusionSecond`](#rebuildstatuscharalist_fusionsecond) | Gives it the pairs and their results. |
| [`RebuildStatusCharaList_Party`](#rebuildstatuscharalist_party) | Gives the status window the party to turn the pages of. |
| [`RebuildStatusCharaList_Rewrite`](#rebuildstatuscharalist_rewrite) | Gives it the demons to write into the Compendium. |
| [`RebuildStatusCharaList_SearchFirst`](#rebuildstatuscharalist_searchfirst) | Gives it what Reverse Fusion can make. |
| [`RebuildStatusCharaList_SpecialFirst`](#rebuildstatuscharalist_specialfirst) | Gives it the Special Fusions. |
| [`RebuildStatusCharaList_SpecialFusionSecond`](#rebuildstatuscharalist_specialfusionsecond) | Gives it the demons of the chosen Special Fusion. |
| [`RebuildStatusCharaList_Utsusemi`](#rebuildstatuscharalist_utsusemi) | Gives it the Essences. |
| [`ResetCharaMovingCursor`](#resetcharamovingcursor) | Notes that the cursor of a window stopped. |
| [`ResetCursorParam`](#resetcursorparam) | Puts all of them back. |
| [`ResetUnselectablePanelByUtsusemi`](#resetunselectablepanelbyutsusemi) | Lights them again, but not those already used. |
| [`SetCharaMovingCursor`](#setcharamovingcursor) | The same as `SetMovingCursor`, for the lists. |
| [`SetDevilBookCost`](#setdevilbookcost) | Sets the price shown at a place. It changes nothing about what is paid. |
| [`SetDevilBookCursorPosition`](#setdevilbookcursorposition) | Sets where the cursor of the Compendium is on the screen. |
| [`SetDevilBookCursorPositionIndex`](#setdevilbookcursorpositionindex) | Puts the cursor of the Compendium somewhere. |
| [`SetDevilBookOffsetCursorPosition`](#setdevilbookoffsetcursorposition) | Sets how far the Compendium is scrolled. |
| [`SetDevilBookType`](#setdevilbooktype) | Changes between the pages of the Compendium. |
| [`SetFusionCursorOffset`](#setfusioncursoroffset) | Sets how far. |
| [`SetFusionCursorPosition`](#setfusioncursorposition) | Sets where it is. |
| [`SetFusionFirst`](#setfusionfirst) | Chooses the first demon of a Dyad Fusion. |
| [`SetFusionSecond`](#setfusionsecond) | Chooses the second demon: the one under the cursor. |
| [`SetMovePanelPosition`](#setmovepanelposition) | Sets from where to where a panel slides in an exchange. |
| [`SetMovePanelSpeed`](#setmovepanelspeed) | Sets how fast panels slide. |
| [`SetOffsetAndIndex`](#setoffsetandindex) | Puts the cursor of a window where the status window ended. |
| [`SetPartyCursorParameter`](#setpartycursorparameter) | Puts the cursor of the summon window somewhere. |
| [`SetPartyInitializeCursorPositionIndex`](#setpartyinitializecursorpositionindex) | Finds the panel of one of those who fight. |
| [`SetPartyListDstOffsetIndex`](#setpartylistdstoffsetindex) | Sets how far the window is scrolled while the second demon of an exchange is chosen. |
| [`SetPartyListOffsetIndex`](#setpartylistoffsetindex) | Scrolls the window. |
| [`SetPartyPanelPositionBySelectNkmId`](#setpartypanelpositionbyselectnkmid) | Finds the remembered demon after sorting. |
| [`SetRewriteType`](#setrewritetype) | Changes between the pages of writing into the Compendium. |
| [`SetSearchFusionCursorPositionIndex`](#setsearchfusioncursorpositionindex) | Puts the cursor of Reverse Fusion somewhere. |
| [`SetSearchFusionDevilCursorPosition`](#setsearchfusiondevilcursorposition) | Sets where the cursor of Reverse Fusion is on the screen. |
| [`SetSearchFusionDevilId`](#setsearchfusiondevilid) | Chooses the demon to make. |
| [`SetSearchFusionDevilOffsetCursorPosition`](#setsearchfusiondeviloffsetcursorposition) | Sets how far Reverse Fusion is scrolled. |
| [`SetSpecialFusionCursorPositionIndex`](#setspecialfusioncursorpositionindex) | Puts the cursor of Special Fusion somewhere. |
| [`SetSpecialFusionDevilCursorPosition`](#setspecialfusiondevilcursorposition) | Sets where the cursor of Special Fusion is on the screen. |
| [`SetSpecialFusionDevilId`](#setspecialfusiondevilid) | Chooses a Special Fusion. |
| [`SetSpecialFusionDevilOffsetCursorPosition`](#setspecialfusiondeviloffsetcursorposition) | Sets how far Special Fusion is scrolled. |
| [`SetSpecialFusionDevilSecondCursorPosition`](#setspecialfusiondevilsecondcursorposition) | Sets where the cursor is within the chosen Special Fusion. |
| [`SetStockInitializeCursorPositionIndex`](#setstockinitializecursorpositionindex) | Finds the panel of a demon of the stock and scrolls there. |
| [`SetStockSortToParty`](#setstocksorttoparty) | Gives the stock the order of the sorted list. The save keeps it. |
| [`SetUniteCtrlPtr`](#setunitectrlptr) | Connects the windows with the World of Shadows. |
| [`SetUnselectablePanelByUtsusemi`](#setunselectablepanelbyutsusemi) | Darkens all Essences but one. |
| [`SetUseSearchType`](#setusesearchtype) | Sets what Reverse Fusion may use. |
| [`SetUtsusemiCursorPosition`](#setutsusemicursorposition) | Sets where the cursor of the Essences is on the screen. |
| [`SetUtsusemiCursorPositionIndex`](#setutsusemicursorpositionindex) | Puts the cursor of the Essences somewhere. |
| [`SetUtsusemiNewIconByIndex`](#setutsuseminewiconbyindex) | Takes the mark away. |
| [`SetUtsusemiNewIconByOffsetIndex`](#setutsuseminewiconbyoffsetindex) | Takes the mark away. |
| [`SetUtsusemiOffsetCursorPosition`](#setutsusemioffsetcursorposition) | Sets how far the Essences are scrolled. |
| [`SortDevilBook`](#sortdevilbook) | Sorts the Compendium. |
| [`SortFusionFirstDevil`](#sortfusionfirstdevil) | Sorts the party for a fusion. |
| [`SortFusionSearchDevil`](#sortfusionsearchdevil) | Sorts the results of Reverse Fusion. |
| [`SortFusionSearchSecondDevil`](#sortfusionsearchseconddevil) | Sorts the pairs that give the chosen result. |
| [`SortFusionSecondDevil`](#sortfusionseconddevil) | Sorts what the first demon can be fused with. |
| [`SortFusionSpDevil`](#sortfusionspdevil) | Sorts Special Fusion. |
| [`SortFusionUtsusemi`](#sortfusionutsusemi) | Sorts the Essences for Essence Fusion. |
| [`SortUtsusemiSkillBuffer`](#sortutsusemiskillbuffer) | Sorts what was collected, a few each frame. |
| [`StartCharaPanelAnimation`](#startcharapanelanimation) | Lets the panels appear one after another. |
| [`StartCharaPanelFadeOutAnimation`](#startcharapanelfadeoutanimation) | Lets the panels fade out. |
| [`StartFusionCombineAnimation`](#startfusioncombineanimation) | Starts to slide the list of pairs. |
| [`StartMovePanelAnimation`](#startmovepanelanimation) | Lets a panel slide. |
| [`StartSummonAnimation`](#startsummonanimation) | Lets the display of a summon begin. |
| [`StopCharaPanelAnimation`](#stopcharapanelanimation) | Ends that. |
| [`StopFusionCombineAnimation`](#stopfusioncombineanimation) | Ends that. |
| [`StopMovePanelAnimation`](#stopmovepanelanimation) | Stops a sliding panel. |
| [`StopSummonAnimation`](#stopsummonanimation) | Ends the display of a summon. |
| [`UpDateDevilBookEntry`](#updatedevilbookentry) | Works out for the visible demons what they cost and whether you have them. |
| [`UpdateDevilBookEntryList`](#updatedevilbookentrylist) | The same for the whole list, after something changed. |

### AddPartyListFlag

Marks a place of the list with one more property.

```lua
AddPartyListFlag(InIndex: integer, InType: E_UNITECHARAPANELFLAG, InCursorOffset: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |
| `InType` | [E_UNITECHARAPANELFLAG](../enums.md#e_unitecharapanelflag) | the property |
| `InCursorOffset` | integer | added to the place |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### ApplyCharaPanelCursorCtrl

Takes over a cursor and offset that were set from outside.

```lua
ApplyCharaPanelCursorCtrl(InType: E_UNITECHARAPANEL_MENUTYPE) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InType` | [E_UNITECHARAPANEL_MENUTYPE](../enums.md#e_unitecharapanel_menutype) | which window |

**Gives** boolean

**Called by** 2 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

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

**Called by** 2 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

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

### BIESetUniteCharaPanelUnselectablePanelOff

The Blueprint lights a panel again.

```lua
BIESetUniteCharaPanelUnselectablePanelOff(InIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIESetUniteCharaPanelUnselectablePanelOn

The Blueprint darkens a panel.

```lua
BIESetUniteCharaPanelUnselectablePanelOn(InIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### CalcDevilBookCost

Works out the price at a place of the Compendium.

```lua
CalcDevilBookCost(InIndex: integer, InMode: integer, InType: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |
| `InMode` | integer | 0 for the Compendium, anything else for writing into it |
| `InType` | integer | the page |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### CalcDevilBookCursorPositionByDataIndex

Puts the cursor of the Compendium on a demon and scrolls there.

```lua
CalcDevilBookCursorPositionByDataIndex(InDataIndex: integer) -> OutCursorOffset: integer, OutCursorPosition: integer
```

| Takes | Type | |
| --- | --- | --- |
| `InDataIndex` | integer | its place in the whole list |

**Gives** `OutCursorOffset` (integer), `OutCursorPosition` (integer)

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CalcDevilBookPanelParam

Gives what the panel at a place of the Compendium shows.

```lua
CalcDevilBookPanelParam(InIndex: integer, InMode: integer, InType: integer) -> UniteCharaPanelParamData
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |
| `InMode` | integer | 0 for the Compendium, anything else for writing into it |
| `InType` | integer | the page |

**Gives** [UniteCharaPanelParamData](../structs.md#unitecharapanelparamdata)

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CalcDevilBookPanelParamByDevilId

Gives what the panel of a demon of the Compendium shows.

```lua
CalcDevilBookPanelParamByDevilId(InDevilId: integer) -> UniteCharaPanelParamData
```

| Takes | Type | |
| --- | --- | --- |
| `InDevilId` | integer | the demon |

**Gives** [UniteCharaPanelParamData](../structs.md#unitecharapanelparamdata)

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CalcFResultDevilExpByCursorOffset

Works out the experience the result of a pair gets.

```lua
CalcFResultDevilExpByCursorOffset(InCursorOffset: integer, InIndex: integer, InType: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InCursorOffset` | integer | the number of the first one shown |
| `InIndex` | integer | the place |
| `InType` | integer | 0 while a pair is chosen, another number once it is |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### CalcFusionCombineAnimationPos

Gives a point between two.

```lua
CalcFusionCombineAnimationPos(InStartPos: Vector2D, InEndPos: Vector2D, InRate: number) -> Vector2D
```

| Takes | Type | |
| --- | --- | --- |
| `InStartPos` | [Vector2D](../engine/values.md#vector2d) | from |
| `InEndPos` | [Vector2D](../engine/values.md#vector2d) | to |
| `InRate` | number | how far, 0 to 1 |

**Gives** [Vector2D](../engine/values.md#vector2d)

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CalcScrollBarClickedByDevilBook

Works out how far a click on the bar of the Compendium scrolls.

```lua
CalcScrollBarClickedByDevilBook(InRate: number, InOffsetType: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InRate` | number | where on the bar, 0 to 1 |
| `InOffsetType` | integer | not used |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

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

**Called by** 2 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CalcScrollBarClickedBySearchFusion

Works out how far a click on the bar of Reverse Fusion scrolls.

```lua
CalcScrollBarClickedBySearchFusion(InRate: number, InOffsetType: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InRate` | number | where on the bar, 0 to 1 |
| `InOffsetType` | integer | not used |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CalcScrollBarClickedBySpecialFusion

Works out how far a click on the bar of Special Fusion scrolls.

```lua
CalcScrollBarClickedBySpecialFusion(InRate: number, InOffsetType: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InRate` | number | where on the bar, 0 to 1 |
| `InOffsetType` | integer | not used |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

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

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CalcSearchFusionCursorPositionByDataIndex

Puts the cursor of Reverse Fusion on a demon and scrolls there.

```lua
CalcSearchFusionCursorPositionByDataIndex(InDataIndex: integer) -> OutCursorOffset: integer, OutCursorPosition: integer
```

| Takes | Type | |
| --- | --- | --- |
| `InDataIndex` | integer | its place in the whole list |

**Gives** `OutCursorOffset` (integer), `OutCursorPosition` (integer)

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CalcSpecialFusionCursorPositionByDataIndex

Puts the cursor of Special Fusion on a demon and scrolls there.

```lua
CalcSpecialFusionCursorPositionByDataIndex(InDataIndex: integer) -> OutCursorOffset: integer, OutCursorPosition: integer
```

| Takes | Type | |
| --- | --- | --- |
| `InDataIndex` | integer | its place in the whole list |

**Gives** `OutCursorOffset` (integer), `OutCursorPosition` (integer)

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CalcSpecialFusionResultExpByIndex

Works out the experience the result at a place gets.

```lua
CalcSpecialFusionResultExpByIndex(InIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### CalcSpecialFusionSecondResultExp

Works out the experience the result of the chosen one gets.

```lua
CalcSpecialFusionSecondResultExp() -> integer
```

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### CalcUtsusemiFusionCursorPositionByDataIndex

Puts the cursor of the Essences on one of them and scrolls there.

```lua
CalcUtsusemiFusionCursorPositionByDataIndex(InDataIndex: integer) -> OutCursorOffset: integer, OutCursorPosition: integer
```

| Takes | Type | |
| --- | --- | --- |
| `InDataIndex` | integer | its place in the whole list |

**Gives** `OutCursorOffset` (integer), `OutCursorPosition` (integer)

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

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

**Called by** 2 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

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

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CanBeSelectedAsFusionFirst

Tells what forbids to choose a demon first.

```lua
CanBeSelectedAsFusionFirst(InSrcIndex: integer, bInUseDevilBook: boolean) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InSrcIndex` | integer | its place |
| `bInUseDevilBook` | boolean | true if the second one may come from the Compendium |

**Gives** 0 for nothing

**Called by** 2 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CanBeSelectedAsFusionSecond

Tells what forbids to fuse with the one under the cursor.

```lua
CanBeSelectedAsFusionSecond() -> integer
```

**Gives** 0 for nothing

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CanBeSelectedAsSearchFusion

Tells what forbids to choose it.

```lua
CanBeSelectedAsSearchFusion(InSrcIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InSrcIndex` | integer | its place on the screen |

**Gives** 0 for nothing

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CanBeSelectedAsSpecialFusionSecond

Tells what forbids the chosen Special Fusion.

```lua
CanBeSelectedAsSpecialFusionSecond() -> E_UNITECHARAPANEL_ERRORTYPE
```

**Gives** [E_UNITECHARAPANEL_ERRORTYPE](../enums.md#e_unitecharapanel_errortype)

**Called by** 3 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CanBeSelectedAsSrc

Tells whether the demon at a place can be chosen first for an exchange.

```lua
CanBeSelectedAsSrc(InSrcIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InSrcIndex` | integer | the first place |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CanBeSelectedAsStatusTarget

Tells whether a place has somebody to show in the status window.

```lua
CanBeSelectedAsStatusTarget(InSrcIndex: integer, InOffsetCursor: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InSrcIndex` | integer | the first place |
| `InOffsetCursor` | integer | added to a place of the stock |

**Gives** boolean

**Called by** 6 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CanBeSelectedAsUtsusemi

Tells whether the Essence at a place can be used: you have it.

```lua
CanBeSelectedAsUtsusemi(InIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |

**Gives** boolean

**Called by** 2 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CanBeSelectedAsUtsusemiDevil

Tells whether you have the Essence of a demon.

```lua
CanBeSelectedAsUtsusemiDevil(InDevilId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InDevilId` | integer | the demon |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### CanBeSelectedAsUtsusemiNkmIndex

Tells whether the demon at a place can take the Essence.

```lua
CanBeSelectedAsUtsusemiNkmIndex(InSrcIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InSrcIndex` | integer | the place |

**Gives** boolean

**Called by** 2 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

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

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CheckCombineNumFromSearchFusionList

Counts the pairs that make a demon.

```lua
CheckCombineNumFromSearchFusionList(InDevilId: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InDevilId` | integer | the demon |

**Gives** integer

**Called by** 2 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CheckDevilBookSummonError

Tells what forbids to summon a demon from the Compendium.

```lua
CheckDevilBookSummonError(InDevilId: integer, InCost: integer) -> E_UNITECHARAPANEL_ERRORTYPE
```

| Takes | Type | |
| --- | --- | --- |
| `InDevilId` | integer | the demon |
| `InCost` | integer | what it costs |

**Gives** `"E_UNITEPANEL_ERROR_NONE"` nothing, `"..._HAVE"` you have it, `"..._MONEY"` not enough Macca, `"..._STOCK"` no free place, `"..._SCENARIO"` the story forbids it

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CreateDevilBookEntryList

Lists the demons of the Compendium.

```lua
CreateDevilBookEntryList() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CreateDevilBookRewriteList

Lists the demons of your party that differ from the Compendium, to be written into it.

```lua
CreateDevilBookRewriteList() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CreateFusionResultEntryList

Lists every demon the first one can be fused with, and what comes out.

```lua
CreateFusionResultEntryList() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CreateSearchExFusionList

Works out Reverse Compendium Fusion: every demon that can be made with the Compendium.

```lua
CreateSearchExFusionList(bInReSearch: boolean) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `bInReSearch` | boolean | true to do it again |

**Gives** false if it was done or is under way

**Called by** no Blueprint of the game.

*Read in its code.*

### CreateSearchExFusionListAsync

The same in the background, because it takes long.

```lua
CreateSearchExFusionListAsync(bInReSearch: boolean) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `bInReSearch` | boolean | true to do it again |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CreateSearchFusionCombinationList

Lists the pairs that make the chosen demon.

```lua
CreateSearchFusionCombinationList() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CreateSearchFusionList

Lists every demon Reverse Fusion can make.

```lua
CreateSearchFusionList() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CreateSpecialFusionList

Lists the Special Fusions.

```lua
CreateSpecialFusionList() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CreateStockSortList

Makes the list of the stock that sorting works on.

```lua
CreateStockSortList() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CreateUtsusemiEntryList

Makes the list of the Essences you have.

```lua
CreateUtsusemiEntryList() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CreateUtsusemiSkillBuffer

Collects the skills of the Essences for that, a few each frame.

```lua
CreateUtsusemiSkillBuffer() -> boolean
```

**Gives** true when it is done

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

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

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### DeletePanelList

Takes all panels away.

```lua
DeletePanelList() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### DelPartyListFlag

Takes a property of a place away.

```lua
DelPartyListFlag(InIndex: integer, InType: E_UNITECHARAPANELFLAG, InCursorOffset: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |
| `InType` | [E_UNITECHARAPANELFLAG](../enums.md#e_unitecharapanelflag) | the property |
| `InCursorOffset` | integer | added to the place |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### EntryDevilBook

Writes a demon of your party into the Compendium as it is now.

```lua
EntryDevilBook(InDevilId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InDevilId` | integer | the demon |

**Gives** false if it is not in your party

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### EntryDevilBookAll

Writes all of them.

```lua
EntryDevilBookAll() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### EntryNkmList

Sets which demon stands at a place of the party's list.

```lua
EntryNkmList(InIndex: integer, InNkmIndex: integer, InCursorOffset: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |
| `InNkmIndex` | integer | the demon's number in the party; 254 for the protagonist, 255 for nobody |
| `InCursorOffset` | integer | added to the place |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### EntryPartyList

Sets what one place of the list is, and nothing else.

```lua
EntryPartyList(InIndex: integer, InType: E_UNITECHARAPANELFLAG, InCursorOffset: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |
| `InType` | [E_UNITECHARAPANELFLAG](../enums.md#e_unitecharapanelflag) | what it is: the protagonist, a demon that fights, a free place … |
| `InCursorOffset` | integer | added to the place |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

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

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetDevilBookCost

Gives the price at a place of the Compendium.

```lua
GetDevilBookCost(InIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |

**Gives** integer

**Called by** 5 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetDevilBookCostFontColor

Tells how the price is written.

```lua
GetDevilBookCostFontColor(InCost: integer, InPartyMakka: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InCost` | integer | the price |
| `InPartyMakka` | integer | the Macca you have |

**Gives** 2 if you cannot pay it, else 0

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetDevilBookCount

Counts the demons of the Compendium's list.

```lua
GetDevilBookCount() -> integer
```

**Gives** integer

**Called by** 8 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetDevilBookCursorPosition

Gives where the cursor of the Compendium is on the screen.

```lua
GetDevilBookCursorPosition() -> integer
```

**Gives** integer

**Called by** 6 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetDevilBookDevilIdByIndex

Gives the demon at a place of the Compendium as it is scrolled now.

```lua
GetDevilBookDevilIdByIndex(InIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |

**Gives** integer

**Called by** 5 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetDevilBookMaxDisplayCount

Gives how many demons of the Compendium are visible, at most 16.

```lua
GetDevilBookMaxDisplayCount() -> integer
```

**Gives** integer

**Called by** 2 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetDevilBookMoveCategoryCursorPositionIndex

Keeps the cursor on the same demon when the page changes.

```lua
GetDevilBookMoveCategoryCursorPositionIndex(InDevilId: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InDevilId` | integer | the demon |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetDevilBookMoveCursorOffsetPositionIndex

Scrolls the Compendium with the mouse wheel.

```lua
GetDevilBookMoveCursorOffsetPositionIndex(InIndex: integer, InMoveIndex: integer, InScrollLock: boolean) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | where the cursor is |
| `InMoveIndex` | integer | how far |
| `InScrollLock` | boolean | true to stop at the end |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetDevilBookMoveCursorOffsetPositionIndexByScroll

Scrolls the Compendium with its bar.

```lua
GetDevilBookMoveCursorOffsetPositionIndexByScroll(InIndex: integer, InMoveIndex: integer, InScrollLock: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | where the cursor is |
| `InMoveIndex` | integer | how far |
| `InScrollLock` | integer | 1 to stop at the end |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetDevilBookMoveCursorPositionIndex

Moves the cursor of the Compendium and scrolls if needed.

```lua
GetDevilBookMoveCursorPositionIndex(InIndex: integer, InMoveIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | where it is |
| `InMoveIndex` | integer | the direction |

**Gives** integer

**Called by** 3 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetDevilBookOffsetCursorPosition

Gives how far the Compendium is scrolled.

```lua
GetDevilBookOffsetCursorPosition() -> integer
```

**Gives** integer

**Called by** 9 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetDevilBookType

Tells which page of the Compendium is shown.

```lua
GetDevilBookType() -> integer
```

**Gives** integer

**Called by** 6 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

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

**Called by** 2 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetDevilIdOfFusionFirst

Gives the first demon that was chosen.

```lua
GetDevilIdOfFusionFirst() -> integer
```

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetDevilIdOfFusionResult

Gives what they become.

```lua
GetDevilIdOfFusionResult() -> integer
```

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetDevilIdOfFusionResultCost

Gives what that costs.

```lua
GetDevilIdOfFusionResultCost() -> integer
```

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetDevilIdOfFusionSecond

Gives the second demon that was chosen.

```lua
GetDevilIdOfFusionSecond() -> integer
```

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetFFirstDevilIdByCursorOffset

Gives the first demon of a pair.

```lua
GetFFirstDevilIdByCursorOffset(InCursorOffset: integer, InIndex: integer, InType: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InCursorOffset` | integer | the number of the first one shown |
| `InIndex` | integer | the place |
| `InType` | integer | 0 while a pair is chosen, another number once it is |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### GetFFirstDevilInfoByCursorOffset

Gives the first demon of a pair with its price and where it comes from.

```lua
GetFFirstDevilInfoByCursorOffset(InCursorOffset: integer, InIndex: integer, InType: integer) -> OutDevilId: integer, OutNkmIndex: integer, OutCost: integer, OutType: E_UNITECHARAPANEL_DEVILDATATYPE
```

| Takes | Type | |
| --- | --- | --- |
| `InCursorOffset` | integer | the number of the first one shown |
| `InIndex` | integer | the place |
| `InType` | integer | 0 while a pair is chosen, another number once it is |

**Gives** `OutDevilId` (integer), `OutNkmIndex` (integer), `OutCost` (integer), `OutType` ([E_UNITECHARAPANEL_DEVILDATATYPE](../enums.md#e_unitecharapanel_devildatatype))

**Called by** 2 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetFFirstNkmIndexByCursorOffset

Gives the first demon of a pair: its number in the party, or -1.

```lua
GetFFirstNkmIndexByCursorOffset(InCursorOffset: integer, InIndex: integer, InType: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InCursorOffset` | integer | the number of the first one shown |
| `InIndex` | integer | the place |
| `InType` | integer | 0 while a pair is chosen, another number once it is |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### GetFResultDevilIdByCursorOffset

Gives what a pair becomes.

```lua
GetFResultDevilIdByCursorOffset(InCursorOffset: integer, InIndex: integer, InType: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InCursorOffset` | integer | the number of the first one shown |
| `InIndex` | integer | the place |
| `InType` | integer | 0 while a pair is chosen, another number once it is |

**Gives** integer

**Called by** 3 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetFResultDevilInfoByCursorOffset

Gives what a pair becomes with its price, experience, level, HP and MP, and whether it can be made.

```lua
GetFResultDevilInfoByCursorOffset(InCursorOffset: integer, InIndex: integer, InType: integer, bInCheckCanSelect: boolean) -> OutDevilId: integer, OutCost: integer, OutExp: integer, OutLv: integer, OutHp: integer, OutMp: integer, OutCanSelect: integer
```

| Takes | Type | |
| --- | --- | --- |
| `InCursorOffset` | integer | the number of the first one shown |
| `InIndex` | integer | the place |
| `InType` | integer | 0 while a pair is chosen, another number once it is |
| `bInCheckCanSelect` | boolean | true to check that |

**Gives** `OutDevilId` (integer), `OutCost` (integer), `OutExp` (integer), `OutLv` (integer), `OutHp` (integer), `OutMp` (integer), `OutCanSelect` (integer)

**Called by** 2 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetFSecondDevilIdByCursorOffset

Gives the second demon of a pair.

```lua
GetFSecondDevilIdByCursorOffset(InCursorOffset: integer, InIndex: integer, InType: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InCursorOffset` | integer | the number of the first one shown |
| `InIndex` | integer | the place |
| `InType` | integer | 0 while a pair is chosen, another number once it is |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### GetFSecondDevilInfoByCursorOffset

Gives the second demon of a pair with its price and where it comes from.

```lua
GetFSecondDevilInfoByCursorOffset(InCursorOffset: integer, InIndex: integer, InType: integer) -> OutDevilId: integer, OutNkmIndex: integer, OutCost: integer, OutType: E_UNITECHARAPANEL_DEVILDATATYPE
```

| Takes | Type | |
| --- | --- | --- |
| `InCursorOffset` | integer | the number of the first one shown |
| `InIndex` | integer | the place |
| `InType` | integer | 0 while a pair is chosen, another number once it is |

**Gives** `OutDevilId` (integer), `OutNkmIndex` (integer), `OutCost` (integer), `OutType` ([E_UNITECHARAPANEL_DEVILDATATYPE](../enums.md#e_unitecharapanel_devildatatype))

**Called by** 2 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetFSecondDisplayCursorPosition

Gives the panel the cursor is on: 3 to 5.

```lua
GetFSecondDisplayCursorPosition() -> integer
```

**Gives** integer

**Called by** 7 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetFSecondMoveCharaCursor

Moves the cursor of that list.

```lua
GetFSecondMoveCharaCursor(InMove: integer, bInCursorLoop: boolean) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InMove` | integer | how far |
| `bInCursorLoop` | boolean | true to go around at the ends |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetFSecondMoveOffsetCursor

Scrolls that list; it goes around at the ends.

```lua
GetFSecondMoveOffsetCursor(InMove: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InMove` | integer | how far |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetFSecondNkmIndexByCursorOffset

Gives the second demon of a pair: its number in the party, or -1.

```lua
GetFSecondNkmIndexByCursorOffset(InCursorOffset: integer, InIndex: integer, InType: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InCursorOffset` | integer | the number of the first one shown |
| `InIndex` | integer | the place |
| `InType` | integer | 0 while a pair is chosen, another number once it is |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### GetFusionCombineAnimationMoveDistance

Gives over how many panels it slides.

```lua
GetFusionCombineAnimationMoveDistance() -> integer
```

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### GetFusionCombineAnimationMoveType

Tells the direction: 1 for upwards.

```lua
GetFusionCombineAnimationMoveType() -> integer
```

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetFusionCombineAnimationRate

Gives how much of it is done, 0 to 1.

```lua
GetFusionCombineAnimationRate() -> number
```

**Gives** number

**Called by** no Blueprint of the game.

*Read in its code.*

### GetFusionCombineAnimationTimeMax

Gives how long it takes: 0.27 seconds.

```lua
GetFusionCombineAnimationTimeMax() -> number
```

**Gives** number

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetFusionCombineDispIDList

Lists the pairs the slide shows.

```lua
GetFusionCombineDispIDList() -> list of FusionCombineDispID
```

**Gives** list of [FusionCombineDispID](../structs.md#fusioncombinedispid)

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetFusionCount

Counts what the first demon can be fused with.

```lua
GetFusionCount() -> integer
```

**Gives** integer

**Called by** 5 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetFusionCursorOffset

Gives how far that list is scrolled.

```lua
GetFusionCursorOffset() -> integer
```

**Gives** integer

**Called by** 7 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetFusionCursorPosition

Gives where the cursor of that list is on the screen, 0 to 2.

```lua
GetFusionCursorPosition() -> integer
```

**Gives** integer

**Called by** 5 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetFusionMaxDisplayCount

Gives how many of that list are visible, at most 3.

```lua
GetFusionMaxDisplayCount() -> integer
```

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### GetFusionPanelPositionByIndex

Works out where a panel of a fusion is on the screen.

```lua
GetFusionPanelPositionByIndex(InIndex: integer, InVec2D: Vector2D, InCheckType: integer) -> Vector2D
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |
| `InVec2D` | [Vector2D](../engine/values.md#vector2d) | where the first one is |
| `InCheckType` | integer | 0 or another number for the two layouts |

**Gives** [Vector2D](../engine/values.md#vector2d)

**Called by** no Blueprint of the game.

*Read in its code.*

### GetMaxStockNumber

The same as `GetStockDispNumber`.

```lua
GetMaxStockNumber() -> integer
```

**Gives** integer

**Called by** 3 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetMoveCursorPositionIndex

Moves the cursor of the party and scrolls if needed.

```lua
GetMoveCursorPositionIndex(InIndex: integer, InMoveIndex: integer, InOffsetType: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | where it is |
| `InMoveIndex` | integer | the direction |
| `InOffsetType` | integer | 0 for the first demon of an exchange, 1 for the second |

**Gives** integer

**Called by** 2 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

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

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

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

**Called by** 2 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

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

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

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

### GetNkmIndexOfFusionFirst

Gives the first demon that was chosen: its number in the party.

```lua
GetNkmIndexOfFusionFirst() -> integer
```

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### GetNkmIndexOfUseTargetList

Gives the demon at a place of the window as it is scrolled now.

```lua
GetNkmIndexOfUseTargetList(InIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |

**Gives** the demon's number in the party, 254 for the protagonist, 255 for nobody

**Called by** 15 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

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

**Called by** 2 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetNkmParamForResultPanel

Gives what the panel of a result shows.

```lua
GetNkmParamForResultPanel(InDevilId: integer) -> UniteCharaPanelParamData
```

| Takes | Type | |
| --- | --- | --- |
| `InDevilId` | integer | the demon |

**Gives** [UniteCharaPanelParamData](../structs.md#unitecharapanelparamdata)

**Called by** 3 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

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

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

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

**Called by** 3 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetPartyListDstOffsetIndex

Gives how far the window is scrolled while the second demon of an exchange is chosen.

```lua
GetPartyListDstOffsetIndex() -> integer
```

**Gives** integer

**Called by** 11 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetPartyListOffsetIndex

Gives how far the party is scrolled.

```lua
GetPartyListOffsetIndex() -> integer
```

**Gives** integer

**Called by** 19 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetPartyMaxDisplayCount

Gives how many of the stock are visible as the window is scrolled now, at most 12.

```lua
GetPartyMaxDisplayCount() -> integer
```

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetResultDevilCostFontColor

Tells how the price is written.

```lua
GetResultDevilCostFontColor(InCost: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InCost` | integer | the price |

**Gives** 2 if you cannot pay it

**Called by** 3 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetResultDevilHpMpFontColor

Tells how its HP and MP are written.

```lua
GetResultDevilHpMpFontColor(InDevilId: integer, InLv: integer, InHp: integer, InMp: integer) -> OutHpColorType: integer, OutMpColorType: integer
```

| Takes | Type | |
| --- | --- | --- |
| `InDevilId` | integer | the demon |
| `InLv` | integer | its level |
| `InHp` | integer | its HP |
| `InMp` | integer | its MP |

**Gives** `OutHpColorType` (integer), `OutMpColorType` (integer)

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetResultDevilLevelFontColor

Tells how the level of a result is written: the usual way or as a warning.

```lua
GetResultDevilLevelFontColor(InDevilId: integer, InLv: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InDevilId` | integer | the demon |
| `InLv` | integer | its level |

**Gives** integer

**Called by** 2 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetReturnDataFromStatusUI

Works out where the cursor belongs after the status window was turned to another demon.

```lua
GetReturnDataFromStatusUI(StatusUIDataObj: UIStatusCtrlDataObjUnite, beforeCursorPos: integer, beforeOffset: integer) -> retCursorPos: integer, retOffset: integer
```

| Takes | Type | |
| --- | --- | --- |
| `StatusUIDataObj` | UIStatusCtrlDataObjUnite | the status window's data |
| `beforeCursorPos` | integer | where the cursor was |
| `beforeOffset` | integer | the number of the first one shown |

**Gives** the new cursor and offset

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetRewriteType

Tells which of them is shown.

```lua
GetRewriteType() -> integer
```

**Gives** integer

**Called by** 6 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetSearchFusionDevilCount

Counts what Reverse Fusion can make.

```lua
GetSearchFusionDevilCount() -> integer
```

**Gives** integer

**Called by** 8 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetSearchFusionDevilCursorPosition

Gives where the cursor of Reverse Fusion is on the screen.

```lua
GetSearchFusionDevilCursorPosition() -> integer
```

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetSearchFusionDevilIdByIndex

Gives the demon at a place of Reverse Fusion as it is scrolled now.

```lua
GetSearchFusionDevilIdByIndex(InIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |

**Gives** integer

**Called by** 2 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetSearchFusionDevilMaxDisplayCount

Gives how many of them are visible, at most 16.

```lua
GetSearchFusionDevilMaxDisplayCount() -> integer
```

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetSearchFusionDevilMoveCursorPositionIndex

Moves the cursor of Reverse Fusion and scrolls if needed.

```lua
GetSearchFusionDevilMoveCursorPositionIndex(InIndex: integer, InMoveIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | where it is |
| `InMoveIndex` | integer | the direction |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetSearchFusionDevilOffsetCursorPosition

Gives how far Reverse Fusion is scrolled.

```lua
GetSearchFusionDevilOffsetCursorPosition() -> integer
```

**Gives** integer

**Called by** 5 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetSearchFusionMoveCursorOffsetPositionIndex

Scrolls Reverse Fusion with the mouse wheel.

```lua
GetSearchFusionMoveCursorOffsetPositionIndex(InIndex: integer, InMoveIndex: integer, InScrollLock: boolean) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | where the cursor is |
| `InMoveIndex` | integer | how far |
| `InScrollLock` | boolean | true to stop at the end |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetSearchFusionMoveCursorOffsetPositionIndexByScroll

Scrolls Reverse Fusion with its bar.

```lua
GetSearchFusionMoveCursorOffsetPositionIndexByScroll(InIndex: integer, InMoveIndex: integer, InScrollLock: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | where the cursor is |
| `InMoveIndex` | integer | how far |
| `InScrollLock` | integer | 1 to stop at the end |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetSpecialFusionDevilByIndex

Gives the same with its price and level.

```lua
GetSpecialFusionDevilByIndex(InIndex: integer) -> SpecialFusionResultDevil
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |

**Gives** [SpecialFusionResultDevil](../structs.md#specialfusionresultdevil)

**Called by** 3 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetSpecialFusionDevilCount

Counts the Special Fusions.

```lua
GetSpecialFusionDevilCount() -> integer
```

**Gives** integer

**Called by** 6 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetSpecialFusionDevilCursorPosition

Gives where the cursor of Special Fusion is on the screen.

```lua
GetSpecialFusionDevilCursorPosition() -> integer
```

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetSpecialFusionDevilIdByIndex

Gives the demon at a place of Special Fusion as it is scrolled now.

```lua
GetSpecialFusionDevilIdByIndex(InIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetSpecialFusionDevilMaxDisplayCount

Gives how many Special Fusions are visible, at most 16.

```lua
GetSpecialFusionDevilMaxDisplayCount() -> integer
```

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetSpecialFusionDevilMoveCursorPositionIndex

Moves the cursor of Special Fusion and scrolls if needed.

```lua
GetSpecialFusionDevilMoveCursorPositionIndex(InIndex: integer, InMoveIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | where it is |
| `InMoveIndex` | integer | the direction |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetSpecialFusionDevilOffsetCursorPosition

Gives how far Special Fusion is scrolled.

```lua
GetSpecialFusionDevilOffsetCursorPosition() -> integer
```

**Gives** integer

**Called by** 5 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetSpecialFusionDevilSecondCursorPosition

Gives where the cursor is within the chosen Special Fusion.

```lua
GetSpecialFusionDevilSecondCursorPosition() -> integer
```

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetSpecialFusionMoveCursorOffsetPositionIndex

Scrolls Special Fusion with the mouse wheel.

```lua
GetSpecialFusionMoveCursorOffsetPositionIndex(InIndex: integer, InMoveIndex: integer, InScrollLock: boolean) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | where the cursor is |
| `InMoveIndex` | integer | how far |
| `InScrollLock` | boolean | true to stop at the end |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetSpecialFusionMoveCursorOffsetPositionIndexByScroll

Scrolls Special Fusion with its bar.

```lua
GetSpecialFusionMoveCursorOffsetPositionIndexByScroll(InIndex: integer, InMoveIndex: integer, InScrollLock: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | where the cursor is |
| `InMoveIndex` | integer | how far |
| `InScrollLock` | integer | 1 to stop at the end |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetSpecialFusionResultDevil

Gives what it makes.

```lua
GetSpecialFusionResultDevil() -> SpecialFusionResultDevil
```

**Gives** [SpecialFusionResultDevil](../structs.md#specialfusionresultdevil)

**Called by** 2 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetSpecialFusionSecondDevilByIndex

Gives the demon at a place of the chosen Special Fusion.

```lua
GetSpecialFusionSecondDevilByIndex(InIndex: integer) -> OutDevilId: integer, OutNkmIndex: integer, OutDevilType: E_UNITECHARAPANEL_DEVILDATATYPE
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | 0 to 3 for what it needs, 4 for what it makes |

**Gives** `OutDevilId` (integer), `OutNkmIndex` (integer), `OutDevilType` ([E_UNITECHARAPANEL_DEVILDATATYPE](../enums.md#e_unitecharapanel_devildatatype))

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetSpecialFusionSecondMoveCursorPositionIndex

Moves the cursor within the chosen Special Fusion.

```lua
GetSpecialFusionSecondMoveCursorPositionIndex(InIndex: integer, InMoveIndex: integer, bInCursorLoop: boolean) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | where it is |
| `InMoveIndex` | integer | the direction |
| `bInCursorLoop` | boolean | true to go around at the ends |

**Gives** integer

**Called by** 3 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetSpecialFusionSourceDevil

Gives one of the demons it needs, and whether you have it.

```lua
GetSpecialFusionSourceDevil(InSourceIndex: integer) -> SpecialFusionSourceDevil
```

| Takes | Type | |
| --- | --- | --- |
| `InSourceIndex` | integer | which, from 0 |

**Gives** [SpecialFusionSourceDevil](../structs.md#specialfusionsourcedevil)

**Called by** 2 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetSpecialFusionSourceNum

Counts the demons the chosen Special Fusion needs.

```lua
GetSpecialFusionSourceNum() -> integer
```

**Gives** integer

**Called by** 2 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetStockDispNumber

Gives how many places the stock has in the window: its size, or the number of demons if that is more.

```lua
GetStockDispNumber() -> integer
```

**Gives** integer

**Called by** 6 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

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

**Called by** 4 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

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

**Called by** 2 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code.*

### GetStockNumber

Counts the demons of the stock that can be shown.

```lua
GetStockNumber() -> integer
```

**Gives** integer

**Called by** 3 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetTutorialMessageId

Gives the number of a tutorial's text.

```lua
GetTutorialMessageId(InMessageNo: E_TUTORIAL_WINDOW_MESSAGE_TYPE, InType: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InMessageNo` | [E_TUTORIAL_WINDOW_MESSAGE_TYPE](../enums.md#e_tutorial_window_message_type) | the tutorial |
| `InType` | integer | 0 for the title, 1 for the text |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetUseSearchType

Tells what Reverse Fusion may use.

```lua
GetUseSearchType() -> E_UNITECHARAPANEL_SEARCH
```

**Gives** [E_UNITECHARAPANEL_SEARCH](../enums.md#e_unitecharapanel_search)

**Called by** 5 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetUtsusemiCount

Counts the Essences of the list.

```lua
GetUtsusemiCount() -> integer
```

**Gives** integer

**Called by** 6 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetUtsusemiCursorPosition

Gives where the cursor of the Essences is on the screen.

```lua
GetUtsusemiCursorPosition() -> integer
```

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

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

**Called by** 2 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetUtsusemiMaxDisplayCount

Gives how many Essences are visible, at most 16.

```lua
GetUtsusemiMaxDisplayCount() -> integer
```

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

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

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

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

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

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

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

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

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetUtsusemiOffsetCursorPosition

Gives how far the Essences are scrolled.

```lua
GetUtsusemiOffsetCursorPosition() -> integer
```

**Gives** integer

**Called by** 5 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### InitializeCharaPanelCursor

Puts the cursor and the scrolling of a window back to the start.

```lua
InitializeCharaPanelCursor(InType: E_UNITECHARAPANEL_MENUTYPE) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InType` | [E_UNITECHARAPANEL_MENUTYPE](../enums.md#e_unitecharapanel_menutype) | which window |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### InitializeEntryPartyList

Fills the list from the party and the stock when a window opens.

```lua
InitializeEntryPartyList() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### InitializeUtsusemiSkillBuffer

Empties what was collected.

```lua
InitializeUtsusemiSkillBuffer() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### IsCharaPanelAnimation

Tells whether the panels still appear.

```lua
IsCharaPanelAnimation() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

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

**Called by** 2 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### IsDevilBookExistIndexInDevilBook

Tells whether the demon at a place is in the Compendium.

```lua
IsDevilBookExistIndexInDevilBook(InIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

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

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### IsFusionCombineAnimation

Tells whether it slides.

```lua
IsFusionCombineAnimation() -> boolean
```

**Gives** boolean

**Called by** 5 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### IsFusionExistDevilIdInDevilBook

Tells whether a demon is in the Compendium.

```lua
IsFusionExistDevilIdInDevilBook(InDevilId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InDevilId` | integer | the demon |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### IsFusionExistDevilIdInParty

Tells whether a demon is in your party.

```lua
IsFusionExistDevilIdInParty(InDevilId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InDevilId` | integer | the demon |

**Gives** boolean

**Called by** 2 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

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

**Called by** no Blueprint of the game.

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

**Called by** 2 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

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

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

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

**Called by** 5 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### IsSearchExFusionCompleteSearch

Tells whether that is done.

```lua
IsSearchExFusionCompleteSearch() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### IsSearchExFusionNowSearching

Tells whether that is under way.

```lua
IsSearchExFusionNowSearching() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### IsSearchFusionCombinationListCompleteSearch

Tells whether that is done.

```lua
IsSearchFusionCombinationListCompleteSearch() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### IsSearchFusionCombinationListNowSearching

Tells whether that is under way.

```lua
IsSearchFusionCombinationListNowSearching() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### IsSummonAnimation

Tells whether the display of a summon runs.

```lua
IsSummonAnimation() -> boolean
```

**Gives** boolean

**Called by** 4 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### IsValidDevilBookPartyMakkaDiffColor

Always false.

```lua
IsValidDevilBookPartyMakkaDiffColor() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### IsValidInputCtrl

Always true.

```lua
IsValidInputCtrl(InGStatus: E_UNITECHARAPANELCTRL_GSTATUS) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InGStatus` | [E_UNITECHARAPANELCTRL_GSTATUS](../enums.md#e_unitecharapanelctrl_gstatus) | not used |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### MoveDevilBookType

Goes to the next page of the Compendium.

```lua
MoveDevilBookType(InMoveIndex: integer, bInCursorLoop: boolean) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InMoveIndex` | integer | above 0 for the next, below 0 for the one before |
| `bInCursorLoop` | boolean | true to go around at the ends |

**Gives** integer

**Called by** 2 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### MoveRewriteType

Goes to the next of them.

```lua
MoveRewriteType(InMoveIndex: integer, bInCursorLoop: boolean) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InMoveIndex` | integer | above 0 for the next, below 0 for the one before |
| `bInCursorLoop` | boolean | true to go around at the ends |

**Gives** integer

**Called by** 2 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### RebuildStatusCharaList_Browse

Gives it the Compendium.

```lua
RebuildStatusCharaList_Browse(StatusUIDataObj: UIStatusCtrlDataObjUnite)
```

| Takes | Type | |
| --- | --- | --- |
| `StatusUIDataObj` | UIStatusCtrlDataObjUnite | the status window's data |

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### RebuildStatusCharaList_FusionSecond

Gives it the pairs and their results.

```lua
RebuildStatusCharaList_FusionSecond(StatusUIDataObj: UIStatusCtrlDataObjUnite, Type: E_UI_STATUS_CTRL_TYPE)
```

| Takes | Type | |
| --- | --- | --- |
| `StatusUIDataObj` | UIStatusCtrlDataObjUnite | the status window's data |
| `Type` | [E_UI_STATUS_CTRL_TYPE](../enums.md#e_ui_status_ctrl_type) | which window it is opened from |

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### RebuildStatusCharaList_Party

Gives the status window the party to turn the pages of.

```lua
RebuildStatusCharaList_Party(StatusUIDataObj: UIStatusCtrlDataObjUnite, Type: E_UI_STATUS_CTRL_TYPE, useParty: boolean, useStock: boolean, cursorPos: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `StatusUIDataObj` | UIStatusCtrlDataObjUnite | the status window's data |
| `Type` | [E_UI_STATUS_CTRL_TYPE](../enums.md#e_ui_status_ctrl_type) | which window it is opened from |
| `useParty` | boolean | true with the four who fight |
| `useStock` | boolean | true with the stock |
| `cursorPos` | integer | who is shown first |

**Called by** 6 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### RebuildStatusCharaList_Rewrite

Gives it the demons to write into the Compendium.

```lua
RebuildStatusCharaList_Rewrite(StatusUIDataObj: UIStatusCtrlDataObjUnite)
```

| Takes | Type | |
| --- | --- | --- |
| `StatusUIDataObj` | UIStatusCtrlDataObjUnite | the status window's data |

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### RebuildStatusCharaList_SearchFirst

Gives it what Reverse Fusion can make.

```lua
RebuildStatusCharaList_SearchFirst(StatusUIDataObj: UIStatusCtrlDataObjUnite)
```

| Takes | Type | |
| --- | --- | --- |
| `StatusUIDataObj` | UIStatusCtrlDataObjUnite | the status window's data |

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### RebuildStatusCharaList_SpecialFirst

Gives it the Special Fusions.

```lua
RebuildStatusCharaList_SpecialFirst(StatusUIDataObj: UIStatusCtrlDataObjUnite)
```

| Takes | Type | |
| --- | --- | --- |
| `StatusUIDataObj` | UIStatusCtrlDataObjUnite | the status window's data |

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### RebuildStatusCharaList_SpecialFusionSecond

Gives it the demons of the chosen Special Fusion.

```lua
RebuildStatusCharaList_SpecialFusionSecond(StatusUIDataObj: UIStatusCtrlDataObjUnite)
```

| Takes | Type | |
| --- | --- | --- |
| `StatusUIDataObj` | UIStatusCtrlDataObjUnite | the status window's data |

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### RebuildStatusCharaList_Utsusemi

Gives it the Essences.

```lua
RebuildStatusCharaList_Utsusemi(StatusUIDataObj: UIStatusCtrlDataObjUnite)
```

| Takes | Type | |
| --- | --- | --- |
| `StatusUIDataObj` | UIStatusCtrlDataObjUnite | the status window's data |

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### ResetCharaMovingCursor

Notes that the cursor of a window stopped.

```lua
ResetCharaMovingCursor(InType: E_UNITECHARAPANEL_MENUTYPE) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InType` | [E_UNITECHARAPANEL_MENUTYPE](../enums.md#e_unitecharapanel_menutype) | which window |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### ResetCursorParam

Puts all of them back.

```lua
ResetCursorParam()
```

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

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

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetCharaMovingCursor

The same as `SetMovingCursor`, for the lists.

```lua
SetCharaMovingCursor(InType: E_UNITECHARAPANEL_MENUTYPE) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InType` | [E_UNITECHARAPANEL_MENUTYPE](../enums.md#e_unitecharapanel_menutype) | 0 for the party, 1 for the analysed demons, 2 for the Essences |

**Gives** boolean

**Called by** 7 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetDevilBookCost

Sets the price shown at a place. It changes nothing about what is paid.

```lua
SetDevilBookCost(InIndex: integer, InCost: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |
| `InCost` | integer | Macca |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### SetDevilBookCursorPosition

Sets where the cursor of the Compendium is on the screen.

```lua
SetDevilBookCursorPosition(InIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place on the screen |

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetDevilBookCursorPositionIndex

Puts the cursor of the Compendium somewhere.

```lua
SetDevilBookCursorPositionIndex(InCursorPosition: integer, InCursorOffset: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InCursorPosition` | integer | the place on the screen |
| `InCursorOffset` | integer | the number of the first one shown |

**Gives** integer

**Called by** 2 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetDevilBookOffsetCursorPosition

Sets how far the Compendium is scrolled.

```lua
SetDevilBookOffsetCursorPosition(InIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the number of the first one shown |

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetDevilBookType

Changes between the pages of the Compendium.

```lua
SetDevilBookType(InType: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InType` | integer | the page |

**Gives** boolean

**Called by** 2 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetFusionCursorOffset

Sets how far.

```lua
SetFusionCursorOffset(InIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the number of the first one shown |

**Gives** boolean

**Called by** 3 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetFusionCursorPosition

Sets where it is.

```lua
SetFusionCursorPosition(InIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place on the screen, 0 to 2 |

**Gives** boolean

**Called by** 3 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetFusionFirst

Chooses the first demon of a Dyad Fusion.

```lua
SetFusionFirst(InIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | its place |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetFusionSecond

Chooses the second demon: the one under the cursor.

```lua
SetFusionSecond() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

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

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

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

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetOffsetAndIndex

Puts the cursor of a window where the status window ended.

```lua
SetOffsetAndIndex(Mode: E_UI_STATUS_CTRL_TYPE, inCursorPos: integer, InOffset: integer, swapDstMode: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `Mode` | [E_UI_STATUS_CTRL_TYPE](../enums.md#e_ui_status_ctrl_type) | which window |
| `inCursorPos` | integer | the place on the screen |
| `InOffset` | integer | the number of the first one shown |
| `swapDstMode` | boolean | true while the second demon of an exchange is chosen |

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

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

**Called by** 6 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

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

**Called by** no Blueprint of the game.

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

**Called by** 4 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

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

**Called by** 6 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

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

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetRewriteType

Changes between the pages of writing into the Compendium.

```lua
SetRewriteType(InType: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InType` | integer | the page |

**Gives** boolean

**Called by** 2 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetSearchFusionCursorPositionIndex

Puts the cursor of Reverse Fusion somewhere.

```lua
SetSearchFusionCursorPositionIndex(InCursorPosition: integer, InCursorOffset: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InCursorPosition` | integer | the place on the screen |
| `InCursorOffset` | integer | the number of the first one shown |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetSearchFusionDevilCursorPosition

Sets where the cursor of Reverse Fusion is on the screen.

```lua
SetSearchFusionDevilCursorPosition(InIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place on the screen |

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetSearchFusionDevilId

Chooses the demon to make.

```lua
SetSearchFusionDevilId(InIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | its place on the screen |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetSearchFusionDevilOffsetCursorPosition

Sets how far Reverse Fusion is scrolled.

```lua
SetSearchFusionDevilOffsetCursorPosition(InIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the number of the first one shown |

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetSpecialFusionCursorPositionIndex

Puts the cursor of Special Fusion somewhere.

```lua
SetSpecialFusionCursorPositionIndex(InCursorPosition: integer, InCursorOffset: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InCursorPosition` | integer | the place on the screen |
| `InCursorOffset` | integer | the number of the first one shown |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetSpecialFusionDevilCursorPosition

Sets where the cursor of Special Fusion is on the screen.

```lua
SetSpecialFusionDevilCursorPosition(InIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place on the screen |

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetSpecialFusionDevilId

Chooses a Special Fusion.

```lua
SetSpecialFusionDevilId(InIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | its place on the screen |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### SetSpecialFusionDevilOffsetCursorPosition

Sets how far Special Fusion is scrolled.

```lua
SetSpecialFusionDevilOffsetCursorPosition(InIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the number of the first one shown |

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetSpecialFusionDevilSecondCursorPosition

Sets where the cursor is within the chosen Special Fusion.

```lua
SetSpecialFusionDevilSecondCursorPosition(InIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place |

**Called by** 2 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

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

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetStockSortToParty

Gives the stock the order of the sorted list. The save keeps it.

```lua
SetStockSortToParty() -> boolean
```

**Gives** boolean

**Called by** 2 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetUniteCtrlPtr

Connects the windows with the World of Shadows.

```lua
SetUniteCtrlPtr(pUniteCtrl: UniteCtrl)
```

| Takes | Type | |
| --- | --- | --- |
| `pUniteCtrl` | UniteCtrl | the [`UniteCtrl`](UniteCtrl.md) |

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetUnselectablePanelByUtsusemi

Darkens all Essences but one.

```lua
SetUnselectablePanelByUtsusemi(InIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the one that stays |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetUseSearchType

Sets what Reverse Fusion may use.

```lua
SetUseSearchType(InSearchType: E_UNITECHARAPANEL_SEARCH)
```

| Takes | Type | |
| --- | --- | --- |
| `InSearchType` | [E_UNITECHARAPANEL_SEARCH](../enums.md#e_unitecharapanel_search) | `"E_SEARCH_PARTY"` your demons, `"E_SEARCH_DEVILBOOK"` the Compendium too, `"E_SEARCH_PARTYSELECT"` a Dyad Fusion with one chosen demon |

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### SetUtsusemiCursorPosition

Sets where the cursor of the Essences is on the screen.

```lua
SetUtsusemiCursorPosition(InIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place on the screen |

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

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

**Called by** 2 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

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

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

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

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### SetUtsusemiOffsetCursorPosition

Sets how far the Essences are scrolled.

```lua
SetUtsusemiOffsetCursorPosition(InIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the number of the first one shown |

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SortDevilBook

Sorts the Compendium.

```lua
SortDevilBook(InSortMenuPos: integer, bInAscending: boolean, InSelectPos: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InSortMenuPos` | integer | the line of the sorting window |
| `bInAscending` | boolean | true for upwards |
| `InSelectPos` | integer | the number of the demon under the cursor |

**Gives** where that demon is then

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SortFusionFirstDevil

Sorts the party for a fusion.

```lua
SortFusionFirstDevil(InSortMenuPos: integer, bInAscending: boolean, InSelectPos: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InSortMenuPos` | integer | the line of the sorting window |
| `bInAscending` | boolean | true for upwards |
| `InSelectPos` | integer | the number of the demon under the cursor |

**Gives** where that demon is then

**Called by** 2 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SortFusionSearchDevil

Sorts the results of Reverse Fusion.

```lua
SortFusionSearchDevil(InSortMenuPos: integer, bInAscending: boolean, InSelectPos: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InSortMenuPos` | integer | the line of the sorting window |
| `bInAscending` | boolean | true for upwards |
| `InSelectPos` | integer | the number under the cursor |

**Gives** where that one is then

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SortFusionSearchSecondDevil

Sorts the pairs that give the chosen result.

```lua
SortFusionSearchSecondDevil(InSortMenuPos: integer, bInAscending: boolean, InSelectPos: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InSortMenuPos` | integer | the line of the sorting window |
| `bInAscending` | boolean | true for upwards |
| `InSelectPos` | integer | the number under the cursor |

**Gives** where that one is then

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SortFusionSecondDevil

Sorts what the first demon can be fused with.

```lua
SortFusionSecondDevil(InSortMenuPos: integer, bInAscending: boolean, InSelectPos: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InSortMenuPos` | integer | the line of the sorting window |
| `bInAscending` | boolean | true for upwards |
| `InSelectPos` | integer | the number under the cursor |

**Gives** where that one is then

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SortFusionSpDevil

Sorts Special Fusion.

```lua
SortFusionSpDevil(InSortMenuPos: integer, bInAscending: boolean, InSelectPos: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InSortMenuPos` | integer | the line of the sorting window |
| `bInAscending` | boolean | true for upwards |
| `InSelectPos` | integer | the number under the cursor |

**Gives** where that one is then

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SortFusionUtsusemi

Sorts the Essences for Essence Fusion.

```lua
SortFusionUtsusemi(InSortMenuPos: integer, bInAscending: boolean, InSelectPos: integer, InSkillId: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InSortMenuPos` | integer | the line of the sorting window |
| `bInAscending` | boolean | true for upwards |
| `InSelectPos` | integer | the number under the cursor |
| `InSkillId` | integer | a skill to sort by |

**Gives** where that one is then

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SortUtsusemiSkillBuffer

Sorts what was collected, a few each frame.

```lua
SortUtsusemiSkillBuffer() -> boolean
```

**Gives** true when it is done

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### StartCharaPanelAnimation

Lets the panels appear one after another.

```lua
StartCharaPanelAnimation(InMovePanelNum: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InMovePanelNum` | integer |  |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### StartCharaPanelFadeOutAnimation

Lets the panels fade out.

```lua
StartCharaPanelFadeOutAnimation() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### StartFusionCombineAnimation

Starts to slide the list of pairs.

```lua
StartFusionCombineAnimation(InWaitTime: number, bCursorUp: boolean, InStartCursorOffset: integer, InEndCursorOffset: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InWaitTime` | number | seconds to wait first |
| `bCursorUp` | boolean | true for upwards |
| `InStartCursorOffset` | integer | the first one shown before |
| `InEndCursorOffset` | integer | the first one shown after |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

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

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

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

**Called by** 3 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code.*

### StopCharaPanelAnimation

Ends that.

```lua
StopCharaPanelAnimation() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### StopFusionCombineAnimation

Ends that.

```lua
StopFusionCombineAnimation() -> boolean
```

**Gives** boolean

**Called by** 2 functions of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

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

### UpDateDevilBookEntry

Works out for the visible demons what they cost and whether you have them.

```lua
UpDateDevilBookEntry() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### UpdateDevilBookEntryList

The same for the whole list, after something changed.

```lua
UpdateDevilBookEntryList() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*
