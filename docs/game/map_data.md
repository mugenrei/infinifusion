# The map and what was found on it

`smtvv.map_data`, the game's `BPL_MapData`.

Where the player is and what the save remembers of the maps: chests, Miman, relics, Abscesses, Leyline Founts, rails, the demons defeated for good. Each kind of thing has numbers of its own, which the matching data library gives (`takara_data`, `miman_data`, `relic_data`, …).

| Function | What it does |
| --- | --- |
| [`AddAogamiDebrisGetCounter`](#addaogamidebrisgetcounter) | Counts one more time the player used an Aogami husk. |
| [`AddMapSymbolParamIndex`](#addmapsymbolparamindex) | Remembers which row of the behaviour table a kind of demon uses on the map. |
| [`AddNaviDevilGimmickCheckCounter`](#addnavidevilgimmickcheckcounter) | Counts one more thing a demon navigator found. |
| [`AddRelicGetCounter`](#addrelicgetcounter) | Counts one more time the player took relics. |
| [`AddWaitingMapInfo`](#addwaitingmapinfo) | Adds a note to those that wait to be shown at the edge of the screen. |
| [`CheckAogamiDebrisFlag`](#checkaogamidebrisflag) | Tells whether an Aogami husk is empty until its time is over. |
| [`CheckAogamiDebrisGetIcon`](#checkaogamidebrisgeticon) | Tells whether the map marks an Aogami husk as used. |
| [`CheckCoasterOpenFlag`](#checkcoasteropenflag) | Tells whether a rail is open at one of its ends. |
| [`CheckCoasterOpenFlag_ByMinimapID`](#checkcoasteropenflag_byminimapid) | Tells whether a rail is open, by the number its end has on the minimap. |
| [`CheckMapSymbolDeadFlag`](#checkmapsymboldeadflag) | Tells whether a demon that stands on the map only once was defeated. |
| [`CheckMimanFlag`](#checkmimanflag) | Tells whether a Miman was found. |
| [`CheckMimanPositionFlag`](#checkmimanpositionflag) | Tells whether the map shows a group of Miman that somebody told the player about. |
| [`CheckMimanPositionFlagAll`](#checkmimanpositionflagall) | Lists for each group of Miman whether the map shows them. |
| [`CheckNaviDevilGimmickExist`](#checknavidevilgimmickexist) | Tells whether a place a demon navigator can find something at is there now. |
| [`CheckNaviDevilGimmickUniqueSaveID`](#checknavidevilgimmickuniquesaveid) | Tells whether something a demon navigator finds only once was found. |
| [`CheckRelicFlag`](#checkrelicflag) | Tells whether a relic place is empty until its time is over. |
| [`CheckRelicGetIcon`](#checkrelicgeticon) | Tells whether the map marks a relic place as used. |
| [`CheckRelicOnceFlag`](#checkreliconceflag) | Tells whether a relic place was ever used. |
| [`CheckRyuketsuOpen`](#checkryuketsuopen) | Tells whether a Leyline Fount is open to warp to. |
| [`CheckShinseiFlag`](#checkshinseiflag) | Tells whether an Amalgam (shinsei) was used up. |
| [`ClearMapSymbolActors`](#clearmapsymbolactors) | Empties the list of the demons on the map. |
| [`ClearMapSymbolParamIndex`](#clearmapsymbolparamindex) | Forgets the rows it remembered, so they are looked up again. |
| [`ClearTimeAttackEncountAreaKillFlag`](#cleartimeattackencountareakillflag) | Forgets who was beaten in a timed battle. |
| [`ClearWaitingMapInfo`](#clearwaitingmapinfo) | Takes all notes that wait. |
| [`CurrentLevelIsCustom`](#currentleveliscustom) | Tells whether the current level is not one of the game's own. |
| [`GetAllMagatsukaState`](#getallmagatsukastate) | Lists the state of every Abscess. |
| [`GetAllTakaraBreakFlag`](#getalltakarabreakflag) | Gives the marks of all broken chests: one number holds eight of them. |
| [`GetAllTakaraFlag`](#getalltakaraflag) | Gives the marks of all opened chests: one number holds eight of them. |
| [`GetAogamiDebrisGetCounter`](#getaogamidebrisgetcounter) | Tells how often the player used an Aogami husk. |
| [`GetAogamiDebrisTimer`](#getaogamidebristimer) | Tells how long an Aogami husk still needs until it can be used again. |
| [`GetAreaID`](#getareaid) | Tells the area of the map the player is in. |
| [`GetBridgeNextAreaID`](#getbridgenextareaid) | Tells the area that follows after a level that only leads from one to the next. |
| [`GetBridgeNextMapID`](#getbridgenextmapid) | Tells the map that follows after a level that only leads from one to the next; 0 when there is none. |
| [`GetCoasterMinimapID_FromSaveID`](#getcoasterminimapid_fromsaveid) | Tells the number a rail's end has on the minimap: twice the rail's, one more for its end. |
| [`GetCoasterSaveID_FromMinimapID`](#getcoastersaveid_fromminimapid) | Tells the rail's number behind the number its end has on the minimap. |
| [`GetCurrentNaviDevil`](#getcurrentnavidevil) | Tells which demon is the player's demon navigator now. |
| [`GetCurrentNaviDevilID`](#getcurrentnavidevilid) | Tells which kind of demon guides the player on the map now, or 0. |
| [`GetDebugMenuPath_ChangeMimanNum`](#getdebugmenupath_changemimannum) | Gives the name of a line in the makers' debug menu. |
| [`GetLastRyuketsuTableIndex`](#getlastryuketsutableindex) | Tells the Leyline Fount the player used last, where a Traport leads. |
| [`GetMagatsukaBrokenNum`](#getmagatsukabrokennum) | Counts the Abscesses that were destroyed, without 81 to 83. |
| [`GetMagatsukaState`](#getmagatsukastate) | Tells whether an Abscess still stands (`ACT`) or was destroyed (`STOP`). |
| [`GetMapData`](#getmapdata) | Gives everything the save remembers of the maps, as one table. |
| [`GetMapID`](#getmapid) | Tells the map the player is on, such as 60 or 61. |
| [`GetMapSymbolActors`](#getmapsymbolactors) | Lists the demons that walk on the map around the player. |
| [`GetMapSymbolParamIndex`](#getmapsymbolparamindex) | Tells which row of the behaviour table a kind of demon uses on the map, or -1 while it was not looked up. |
| [`GetMapSymbolSpawners`](#getmapsymbolspawners) | Lists the places on the map that let demons appear. |
| [`GetMimanFoundNum`](#getmimanfoundnum) | Counts the Miman that were found. |
| [`GetMimanFoundNum_FromMap`](#getmimanfoundnum_frommap) | Counts the Miman that were found on a map. |
| [`GetMinimapLandmark`](#getminimaplandmark) | Gives the marker the player set on the map: its map, area and place. |
| [`GetMinimapMaskOpenFlag`](#getminimapmaskopenflag) | Tells whether a covered part of the minimap was uncovered. |
| [`GetNaviDevilEnum_FromDevilID`](#getnavidevilenum_fromdevilid) | Tells the demon navigator's name of a kind of demon, or `"E_NAVI_DEVIL_NONE"`. |
| [`GetNaviDevilGimmickCheckCounter`](#getnavidevilgimmickcheckcounter) | Tells how often a demon navigator found something. |
| [`GetNaviDevilID_FromEnum`](#getnavidevilid_fromenum) | Tells the kind of demon behind a demon navigator's name. |
| [`GetNearbySymbolAfterBattle`](#getnearbysymbolafterbattle) | Tells whether a battle with a demon that appeared next to the player just ended. |
| [`GetNearbySymbolCounter`](#getnearbysymbolcounter) | Tells how long the player has been waiting for a demon to appear next to them. |
| [`GetOtherCoasterMinimapID`](#getothercoasterminimapid) | Tells the minimap number of a rail's other end. |
| [`GetRelicGetCounter`](#getrelicgetcounter) | Tells how often the player took relics. |
| [`GetRelicSaveMax`](#getrelicsavemax) | Tells how many relic places there is room for in the save: 1,024. |
| [`GetRelicTimer`](#getrelictimer) | Tells how long a relic place still needs until it is full again. |
| [`GetRyuketsuMinimapIconHideFlag`](#getryuketsuminimapiconhideflag) | Tells whether the warp window hides the other icons of the map. |
| [`GetShinseiGetNum`](#getshinseigetnum) | Counts the Amalgams that were used up. |
| [`GetTakaraBreakFlag`](#gettakarabreakflag) | Tells whether a chest was broken open. |
| [`GetTakaraFlag`](#gettakaraflag) | Tells whether a chest was opened. |
| [`GetTakaraFlagMax`](#gettakaraflagmax) | Tells how many chests there is room for in the save: 1,024. |
| [`GetTimeAttackEncountAreaKillFlags`](#gettimeattackencountareakillflags) | Lists which demons of an area were beaten in the running timed battle. |
| [`GetTimeAttackEncountAreaRandomSeed`](#gettimeattackencountarearandomseed) | Tells the number an area draws its demons with during a timed battle, so that they stay the same. |
| [`GetTopCameraHeight`](#gettopcameraheight) | Tells how high the camera of the "look from above" view is. |
| [`GetWaitingMapInfo`](#getwaitingmapinfo) | Lists the notes that wait to be shown at the edge of the screen on the map. |
| [`InitMapData`](#initmapdata) | Sets everything the save remembers of the maps to the start of a new game. The game does it as it starts. |
| [`InitNaviDevilGimmickUniqueSaveID`](#initnavidevilgimmickuniquesaveid) | Forgets everything a demon navigator finds only once. |
| [`RegisterMapSymbolActors`](#registermapsymbolactors) | Adds a demon to the list of those on the map. Every one does it as it appears. |
| [`RegisterMapSymbolSpawner`](#registermapsymbolspawner) | Adds a place to the list of those that let demons appear. |
| [`RemoveWaitingMapInfo`](#removewaitingmapinfo) | Takes a note from those that wait. |
| [`ResetAogamiDebrisGetCounter`](#resetaogamidebrisgetcounter) | Sets the count of Aogami husks used to 0. |
| [`ResetMinimapLandmark`](#resetminimaplandmark) | Takes the player's marker from the map. |
| [`ResetNaviDevilGimmickCheckCounter`](#resetnavidevilgimmickcheckcounter) | Sets the count of things a demon navigator found to 0. |
| [`ResetRelicGetCounter`](#resetrelicgetcounter) | Sets the count of relics taken to 0. |
| [`ResetRotatorCount`](#resetrotatorcount) | Turns the rotating rooms of the temple back. A Traport does it. |
| [`Ryuketsu_AutoOpenAndClose`](#ryuketsu_autoopenandclose) | Opens and closes the Leyline Founts that a flag of the story opens or closes. |
| [`SaveMapData_CPP`](#savemapdata_cpp) | Puts the player's position into the data that is about to be saved. |
| [`SetAllMapData`](#setallmapdata) | Replaces everything the save remembers of the maps. |
| [`SetAogamiDebrisFlag`](#setaogamidebrisflag) | Notes whether an Aogami husk is empty. |
| [`SetAogamiDebrisFlagAll`](#setaogamidebrisflagall) | Notes for all Aogami husks whether they are empty. |
| [`SetAogamiDebrisGetIcon`](#setaogamidebrisgeticon) | Sets whether the map marks an Aogami husk as used. |
| [`SetAogamiDebrisGetIconUpdate`](#setaogamidebrisgeticonupdate) | Notes that an Aogami husk's mark on the map has to be drawn again. |
| [`SetAogamiDebrisTimer`](#setaogamidebristimer) | Sets how long an Aogami husk still needs until it can be used again. |
| [`SetAogamiDebrisTimerAllZero`](#setaogamidebristimerallzero) | Lets every Aogami husk be used again at once. |
| [`SetAreaID`](#setareaid) | Notes which area of the map the player is in. |
| [`SetBridgeNextAreaID`](#setbridgenextareaid) | Notes the area that follows after a level that only leads from one to the next. |
| [`SetBridgeNextMapID`](#setbridgenextmapid) | Notes the map that follows after a level that only leads from one to the next. |
| [`SetCoasterOpenFlag`](#setcoasteropenflag) | Opens or closes a rail at one of its ends. |
| [`SetCoasterOpenFlagAll`](#setcoasteropenflagall) | Opens or closes every rail. |
| [`SetCurrentLevelCustom`](#setcurrentlevelcustom) | Notes that the current level is not one of the game's own. |
| [`SetCurrentNaviDevil`](#setcurrentnavidevil) | Notes which demon guides the player on the map. |
| [`SetLastRyuketsuTableIndex`](#setlastryuketsutableindex) | Notes the Leyline Fount the player used last, where a Traport leads. |
| [`SetMagatsukaState`](#setmagatsukastate) | Notes whether an Abscess still stands or was destroyed. |
| [`SetMapID`](#setmapid) | Notes which map the player is on. |
| [`SetMapSymbolDeadFlag`](#setmapsymboldeadflag) | Notes whether a demon that stands on the map only once was defeated. False brings it back. |
| [`SetMapSymbolDeadFlagAll`](#setmapsymboldeadflagall) | Notes for all demons that stand on the map only once whether they were defeated. |
| [`SetMimanFlag`](#setmimanflag) | Notes whether a Miman was found. |
| [`SetMimanFlagAll`](#setmimanflagall) | Notes for every Miman whether it was found. |
| [`SetMimanPositionFlag`](#setmimanpositionflag) | Shows or hides a group of Miman on the map. |
| [`SetMinimapLandmark`](#setminimaplandmark) | Sets the player's marker on the map. |
| [`SetMinimapMaskOpenFlag`](#setminimapmaskopenflag) | Uncovers or covers a part of the minimap. |
| [`SetMinimapMaskOpenFlagAll`](#setminimapmaskopenflagall) | Uncovers or covers the whole minimap. |
| [`SetNaviDevilGimmickExist`](#setnavidevilgimmickexist) | Sets whether a place a demon navigator can find something at is there. |
| [`SetNaviDevilGimmickExistAll`](#setnavidevilgimmickexistall) | Sets for all places a demon navigator can find something at whether they are there. |
| [`SetNaviDevilGimmickUniqueSaveID`](#setnavidevilgimmickuniquesaveid) | Notes whether something a demon navigator finds only once was found. |
| [`SetNearbySymbolAfterBattle`](#setnearbysymbolafterbattle) | Notes whether a battle with a demon that appeared next to the player just ended. |
| [`SetNearbySymbolCounter`](#setnearbysymbolcounter) | Sets how long the player has been waiting for a demon to appear next to them. |
| [`SetPlayerPosForSave`](#setplayerposforsave) | Notes the position the player has when the save is loaded. |
| [`SetRelicFlag`](#setrelicflag) | Notes whether a relic place is empty. |
| [`SetRelicFlagAll`](#setrelicflagall) | Notes for all relic places whether they are empty. |
| [`SetRelicGetIcon`](#setrelicgeticon) | Sets whether the map marks a relic place as used. |
| [`SetRelicGetIconUpdate`](#setrelicgeticonupdate) | Notes that a relic place's mark on the map has to be drawn again. |
| [`SetRelicOnceFlag`](#setreliconceflag) | Notes whether a relic place was ever used. |
| [`SetRelicOnceFlagAll`](#setreliconceflagall) | Notes for all relic places whether they were ever used. |
| [`SetRelicTableIndex`](#setrelictableindex) | Notes which row of the relic table a place in the save belongs to. |
| [`SetRelicTimer`](#setrelictimer) | Sets how long a relic place still needs until it is full again. |
| [`SetRelicTimerAllZero`](#setrelictimerallzero) | Lets every relic place be full again at once. |
| [`SetRyuketsuMinimapIconHideFlag`](#setryuketsuminimapiconhideflag) | Hides or shows the other icons of the map in the warp window. |
| [`SetRyuketsuOpen`](#setryuketsuopen) | Opens or closes a Leyline Fount for warping. |
| [`SetRyuketsuOpenAll`](#setryuketsuopenall) | Opens or closes every Leyline Fount. |
| [`SetRyuketsuSaveAccess`](#setryuketsusaveaccess) | Notes that the player saves at a Leyline Fount, and where they stand. |
| [`SetShinseiFlag`](#setshinseiflag) | Notes whether an Amalgam was used up. |
| [`SetShinseiFlagAll`](#setshinseiflagall) | Notes for all Amalgams whether they were used up. |
| [`SetTakaraBreakFlag`](#settakarabreakflag) | Notes whether a chest was broken open. |
| [`SetTakaraFlag`](#settakaraflag) | Notes whether a chest was opened. False makes it give its things again. |
| [`SetTimeAttackEncountAreaKillFlag`](#settimeattackencountareakillflag) | Notes that a demon of an area was beaten in the running timed battle. |
| [`SetTimeAttackEncountAreaRandomSeed`](#settimeattackencountarearandomseed) | Sets the number an area draws its demons with during a timed battle. |
| [`SetTopCameraHeight`](#settopcameraheight) | Sets how high the camera of the "look from above" view is. |
| [`SetWaitingMapInfo`](#setwaitingmapinfo) | Replaces the notes that wait to be shown at the edge of the screen. |
| [`UnregisterMapSymbolActors`](#unregistermapsymbolactors) | Takes a demon from the list of those on the map. |
| [`UnregisterMapSymbolSpawner`](#unregistermapsymbolspawner) | Takes a place from the list of those that let demons appear. |
| [`UpdateAogamiDebrisTimer`](#updateaogamidebristimer) | Lets time pass for the Aogami husks. The game does it every frame. |
| [`UpdateRelicTimer`](#updaterelictimer) | Lets time pass for the relic places. The game does it every frame. |

### AddAogamiDebrisGetCounter

Counts one more time the player used an Aogami husk.

```lua
smtvv.map_data.AddAogamiDebrisGetCounter()
```

**Called by** 1 function of the game's Blueprints, in `BP_AogamiDebris`.

*From the game's own Blueprints that use it.*

### AddMapSymbolParamIndex

Remembers which row of the behaviour table a kind of demon uses on the map.

```lua
smtvv.map_data.AddMapSymbolParamIndex(DevilID: integer, Index: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |
| `Index` | integer | the row |

**Called by** 1 function of the game's Blueprints, in `BPL_MapSymbolMover`.

*Read in its code. From the game's own Blueprints that use it.*

### AddNaviDevilGimmickCheckCounter

Counts one more thing a demon navigator found.

```lua
smtvv.map_data.AddNaviDevilGimmickCheckCounter()
```

**Called by** 1 function of the game's Blueprints, in `BP_EventNaviDevil`.

*Read in its code. From the game's own Blueprints that use it.*

### AddRelicGetCounter

Counts one more time the player took relics.

```lua
smtvv.map_data.AddRelicGetCounter()
```

**Called by** 1 function of the game's Blueprints, in `MEC_MapRelic`.

*From the game's own Blueprints that use it.*

### AddWaitingMapInfo

Adds a note to those that wait to be shown at the edge of the screen.

```lua
smtvv.map_data.AddWaitingMapInfo(Info: MapInfoData)
```

| Takes | Type | |
| --- | --- | --- |
| `Info` | [MapInfoData](structs.md#mapinfodata) |  |

**Called by** 1 function of the game's Blueprints, in `BP_MapInfoWinCtrl`.

**See** [`smtvv.map_info_win_ctrl.OpenMapInfo`](map_info_win_ctrl.md#openmapinfo)

*Read in its code. From the game's own Blueprints that use it.*

### CheckAogamiDebrisFlag

Tells whether an Aogami husk is empty until its time is over.

```lua
smtvv.map_data.CheckAogamiDebrisFlag(tableIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `tableIndex` | integer | the husk's number (`aogami_debris_data`) |

**Gives** boolean

In the game: `CheckAogamiDebrisFlag(1)` gave `false` on the map and in a battle

**Called by** 5 functions of the game's Blueprints, among them `BP_MapDebug_AogamiDebrisTimerSoon`, `WB_MapDebug_AogamiDebrisTimerViewList`, `BP_MapDebugManualWarpActor`, `WB_ManualWarp_AogamiDebris`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### CheckAogamiDebrisGetIcon

Tells whether the map marks an Aogami husk as used.

```lua
smtvv.map_data.CheckAogamiDebrisGetIcon(tableIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `tableIndex` | integer | the husk's number (`aogami_debris_data`) |

**Gives** boolean

In the game: `CheckAogamiDebrisGetIcon(1)` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### CheckCoasterOpenFlag

Tells whether a rail is open at one of its ends.

```lua
smtvv.map_data.CheckCoasterOpenFlag(ID: integer, startGimmick: boolean) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the rail's number in the save (`coaster_data`) |
| `startGimmick` | boolean | true for its start, false for its end |

**Gives** boolean

In the game: `CheckCoasterOpenFlag(60, false)` gave `false` on the map and in a battle

**Called by** 4 functions of the game's Blueprints, in `WB_ManualWarp_Coaster`, `BP_CoasterGimmick`, `BP_CoasterSpline`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### CheckCoasterOpenFlag_ByMinimapID

Tells whether a rail is open, by the number its end has on the minimap.

```lua
smtvv.map_data.CheckCoasterOpenFlag_ByMinimapID(minimapID: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `minimapID` | integer | the number the minimap's data has for it |

**Gives** boolean

In the game: `CheckCoasterOpenFlag_ByMinimapID(60)` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### CheckMapSymbolDeadFlag

Tells whether a demon that stands on the map only once was defeated.

```lua
smtvv.map_data.CheckMapSymbolDeadFlag(ID: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the encounter's number in the save, from 1 |

**Gives** boolean

In the game: `CheckMapSymbolDeadFlag(60)` gave `false` on the map and in a battle

**Called by** 24 functions of the game's Blueprints, among them `WB_MapDebug_DeadEncountView`, `MM_M061_EM1791`, `MM_M060_EM1320`, `MM_M060_EM1410`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### CheckMimanFlag

Tells whether a Miman was found.

```lua
smtvv.map_data.CheckMimanFlag(ID: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the Miman's number in the save (`miman_data`), up to 255 |

**Gives** boolean

In the game: `CheckMimanFlag(60)` gave `false` on the map and in a battle

**Called by** 3 functions of the game's Blueprints, in `BP_MapDebug_MimanFoundNum`, `WB_ManualWarp_Miman`, `BP_EventMiman`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### CheckMimanPositionFlag

Tells whether the map shows a group of Miman that somebody told the player about.

```lua
smtvv.map_data.CheckMimanPositionFlag(category: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `category` | integer | the group's number, 0 to 127 |

**Gives** boolean

In the game: `CheckMimanPositionFlag(1)` gave `false` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `BP_MapDebug_MimanPositionView`, `BP_EventMiman`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### CheckMimanPositionFlagAll

Lists for each group of Miman whether the map shows them.

```lua
smtvv.map_data.CheckMimanPositionFlagAll() -> list of boolean
```

**Gives** list of boolean

In the game: `CheckMimanPositionFlagAll()` gave `{false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, …` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `BP_MapDebug_MimanPositionCloseAll`, `BP_MapDebug_MimanPositionOpenAll`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### CheckNaviDevilGimmickExist

Tells whether a place a demon navigator can find something at is there now.

```lua
smtvv.map_data.CheckNaviDevilGimmickExist(ID: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the place's number |

**Gives** boolean

In the game: `CheckNaviDevilGimmickExist(60)` gave `false` on the map and in a battle

**Called by** 3 functions of the game's Blueprints, in `WB_ManualWarp_NaviGimmick`, `WB_ManualWarp_NaviGimmick2`, `BP_NaviDevilCtrl`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### CheckNaviDevilGimmickUniqueSaveID

Tells whether something a demon navigator finds only once was found.

```lua
smtvv.map_data.CheckNaviDevilGimmickUniqueSaveID(SaveId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `SaveId` | integer | the number the place has in the save |

**Gives** boolean

In the game: `CheckNaviDevilGimmickUniqueSaveID(0)` gave `false` on the map and in a battle

**Called by** 3 functions of the game's Blueprints, in `WB_MapDebug_NaviUniqueSaveView`, `WB_ManualWarp_NaviGimmickUnique`, `BP_NaviDevilGimmick_IgnorePause`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### CheckRelicFlag

Tells whether a relic place is empty until its time is over.

```lua
smtvv.map_data.CheckRelicFlag(ID: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the place's number in the save (`relic_data`), up to 1,023 |

**Gives** boolean

In the game: `CheckRelicFlag(60)` gave `false` on the map and in a battle

**Called by** 4 functions of the game's Blueprints, in `BP_MapDebug_RelicTimerSoon`, `WB_MapDebug_RelicTimerViewList`, `WB_ManualWarp_Relic`, `BP_MapRelic`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### CheckRelicGetIcon

Tells whether the map marks a relic place as used.

```lua
smtvv.map_data.CheckRelicGetIcon(SaveId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `SaveId` | integer | the number the place has in the save |

**Gives** boolean

In the game: `CheckRelicGetIcon(0)` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### CheckRelicOnceFlag

Tells whether a relic place was ever used.

```lua
smtvv.map_data.CheckRelicOnceFlag(ID: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the place's number in the save |

**Gives** boolean

In the game: `CheckRelicOnceFlag(60)` gave `false` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `WB_ManualWarp_Relic`, `MEC_MapRelic`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### CheckRyuketsuOpen

Tells whether a Leyline Fount is open to warp to.

```lua
smtvv.map_data.CheckRyuketsuOpen(ID: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the Fount's number (`ryuketsu_data`) |

**Gives** boolean

In the game: `CheckRyuketsuOpen(60)` gave `false` on the map and in a battle

**Called by** 5 functions of the game's Blueprints, in `WB_ManualWarp_Ryuketsu`, `MEC_Ryuketsu`, `WB_Ryuketsu`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### CheckShinseiFlag

Tells whether an Amalgam (shinsei) was used up.

```lua
smtvv.map_data.CheckShinseiFlag(ID: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the place's number in the save (`shinsei_data`), up to 255 |

**Gives** boolean

In the game: `CheckShinseiFlag(60)` gave `false` on the map and in a battle

**Called by** 3 functions of the game's Blueprints, in `BP_MapDebug_ShinseiNum`, `WB_ManualWarp_Shinsei`, `BP_MapShinsei`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### ClearMapSymbolActors

Empties the list of the demons on the map.

```lua
smtvv.map_data.ClearMapSymbolActors()
```

> [!WARNING]
> The demons stay; only the list is empty.

**Called by** no Blueprint of the game.

*Read in its code.*

### ClearMapSymbolParamIndex

Forgets the rows it remembered, so they are looked up again.

```lua
smtvv.map_data.ClearMapSymbolParamIndex()
```

**Called by** 1 function of the game's Blueprints, in `MapCommonCtrl`.

*From the game's own Blueprints that use it.*

### ClearTimeAttackEncountAreaKillFlag

Forgets who was beaten in a timed battle.

```lua
smtvv.map_data.ClearTimeAttackEncountAreaKillFlag()
```

**Called by** 2 functions of the game's Blueprints, in `BPL_MapSymbolMover`.

*Read in its code. From the game's own Blueprints that use it.*

### ClearWaitingMapInfo

Takes all notes that wait.

```lua
smtvv.map_data.ClearWaitingMapInfo()
```

**Called by** 2 functions of the game's Blueprints, in `MapCommonCtrl`, `BP_MapInfoWinCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CurrentLevelIsCustom

Tells whether the current level is not one of the game's own.

```lua
smtvv.map_data.CurrentLevelIsCustom() -> boolean
```

**Gives** boolean

In the game: `CurrentLevelIsCustom()` gave `false` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `MapCommonCtrl`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetAllMagatsukaState

Lists the state of every Abscess.

```lua
smtvv.map_data.GetAllMagatsukaState() -> list of E_MAGATSUKA_STATE
```

**Gives** list of [E_MAGATSUKA_STATE](enums.md#e_magatsuka_state)

In the game: `GetAllMagatsukaState()` gave `{"E_MAGATSUKA_STATE_ACT", "E_MAGATSUKA_STATE_ACT", "E_MAGATSUKA_STATE_ACT", "E_MAGATSUKA_STATE_ACT", …` on the map and in a battle

**Called by** 3 functions of the game's Blueprints, in `BP_MapDebug_KillDBase`, `BP_MapDebug_ResetDBase`, `BP_MapDebugManualWarpActor`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetAllTakaraBreakFlag

Gives the marks of all broken chests: one number holds eight of them.

```lua
smtvv.map_data.GetAllTakaraBreakFlag(ID: integer) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | not used |

**Gives** list of integer

In the game: `GetAllTakaraBreakFlag(60)` gave `{0, 0, 0, 32, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, …` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetAllTakaraFlag

Gives the marks of all opened chests: one number holds eight of them.

```lua
smtvv.map_data.GetAllTakaraFlag(ID: integer) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | not used |

**Gives** list of integer

In the game: `GetAllTakaraFlag(60)` gave `{0, 0, 0, 32, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, …` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetAogamiDebrisGetCounter

Tells how often the player used an Aogami husk.

```lua
smtvv.map_data.GetAogamiDebrisGetCounter() -> integer
```

**Gives** integer

In the game: `GetAogamiDebrisGetCounter()` gave `0` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `WB_AchievementCounterLog`, `BP_AogamiDebris`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetAogamiDebrisTimer

Tells how long an Aogami husk still needs until it can be used again.

```lua
smtvv.map_data.GetAogamiDebrisTimer(tableIndex: integer) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `tableIndex` | integer | the husk's number (`aogami_debris_data`) |

**Gives** the seconds left

In the game: `GetAogamiDebrisTimer(1)` gave `0` on the map and in a battle

**Called by** 3 functions of the game's Blueprints, in `WB_MapDebug_AogamiDebrisTimerViewList`, `WB_ManualWarp_AogamiDebris`, `BP_AogamiDebris`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetAreaID

Tells the area of the map the player is in.

```lua
smtvv.map_data.GetAreaID() -> integer
```

**Gives** integer

In the game: `GetAreaID()` gave `0` on the map and in a battle

**Called by** 111 functions of the game's Blueprints, among them `BPL_MapLevelCtrl`, `MapSubLevelManager`, `BPL_MapDebug`, `BP_MapDebug_WarpRyuketsu`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetBridgeNextAreaID

Tells the area that follows after a level that only leads from one to the next.

```lua
smtvv.map_data.GetBridgeNextAreaID() -> integer
```

**Gives** integer

In the game: `GetBridgeNextAreaID()` gave `0` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `ProjectGameMode`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetBridgeNextMapID

Tells the map that follows after a level that only leads from one to the next; 0 when there is none.

```lua
smtvv.map_data.GetBridgeNextMapID() -> integer
```

**Gives** integer

In the game: `GetBridgeNextMapID()` gave `0` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `ProjectGameMode`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetCoasterMinimapID_FromSaveID

Tells the number a rail's end has on the minimap: twice the rail's, one more for its end.

```lua
smtvv.map_data.GetCoasterMinimapID_FromSaveID(SaveId: integer, startGimmick: boolean) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `SaveId` | integer | the number the place has in the save |
| `startGimmick` | boolean | true for its start, false for its end |

**Gives** integer

In the game: `GetCoasterMinimapID_FromSaveID(0, false)` gave `1` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_CoasterGimmick`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetCoasterSaveID_FromMinimapID

Tells the rail's number behind the number its end has on the minimap.

```lua
smtvv.map_data.GetCoasterSaveID_FromMinimapID(minimapID: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `minimapID` | integer | the number the minimap's data has for it |

**Gives** integer

In the game: `GetCoasterSaveID_FromMinimapID(60)` gave `30` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetCurrentNaviDevil

Tells which demon is the player's demon navigator now.

```lua
smtvv.map_data.GetCurrentNaviDevil() -> E_NAVI_DEVIL
```

**Gives** such as `"E_NAVI_DEVIL_DEV059_PIXIE"`, or `"E_NAVI_DEVIL_NONE"`

In the game: `GetCurrentNaviDevil()` gave `"E_NAVI_DEVIL_NONE"` on the map and in a battle

**Called by** 65 functions of the game's Blueprints, among them `BP_MapDebug_NaviActorChange`, `MM_M060_EM0140`, `MM_M062_EM0050`, `MM_M062_EM0120_Direct`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetCurrentNaviDevilID

Tells which kind of demon guides the player on the map now, or 0.

```lua
smtvv.map_data.GetCurrentNaviDevilID() -> integer
```

**Gives** integer

In the game: `GetCurrentNaviDevilID()` gave `0` on the map and in a battle

**Called by** 7 functions of the game's Blueprints, among them `BP_MapDebugManualWarpActor`, `MM_M060_EM1601`, `MM_M060_EM1601_Hit`, `BP_GardenFreeCameraManager`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetDebugMenuPath_ChangeMimanNum

Gives the name of a line in the makers' debug menu.

```lua
smtvv.map_data.GetDebugMenuPath_ChangeMimanNum() -> name
```

**Gives** name

In the game: `GetDebugMenuPath_ChangeMimanNum()` gave `"MapDebug/Miman/ChangeMimanNum"` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BPL_MapDebug`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetLastRyuketsuTableIndex

Tells the Leyline Fount the player used last, where a Traport leads.

```lua
smtvv.map_data.GetLastRyuketsuTableIndex() -> integer
```

**Gives** integer

In the game: `GetLastRyuketsuTableIndex()` gave `12` on the map and in a battle

**Called by** 7 functions of the game's Blueprints, among them `BPL_MapLevelCtrl`, `ProjectGameMode`, `BP_Traport`, `BP_GardenManager`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetMagatsukaBrokenNum

Counts the Abscesses that were destroyed, without 81 to 83.

```lua
smtvv.map_data.GetMagatsukaBrokenNum() -> integer
```

**Gives** integer

In the game: `GetMagatsukaBrokenNum()` gave `0` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `WB_AchievementCounterLog`, `MapDaathEnemyBase`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetMagatsukaState

Tells whether an Abscess still stands (`ACT`) or was destroyed (`STOP`).

```lua
smtvv.map_data.GetMagatsukaState(ID: integer) -> E_MAGATSUKA_STATE
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the Abscess's number |

**Gives** [E_MAGATSUKA_STATE](enums.md#e_magatsuka_state)

In the game: `GetMagatsukaState(60)` gave `"E_MAGATSUKA_STATE_ACT"` on the map and in a battle

**Called by** 3 functions of the game's Blueprints, in `WB_ManualWarp_Magatsuka`, `MapDaathEnemyBase`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetMapData

Gives everything the save remembers of the maps, as one table.

```lua
smtvv.map_data.GetMapData() -> MapData
```

**Gives** [MapData](structs.md#mapdata)

> [!WARNING]
> It is large, and a copy.

In the game: `GetMapData()` gave `{m_AccessingRyuketsuSave = false, m_AogamiDebrisFlag = {0, 0, 0, 0, 0, 0, 0, 0}, …` in a battle

**Called by** 5 functions of the game's Blueprints, among them `ProjectGameInstance`, `MapCommonCtrl`, `BPL_CheckAfterLoad`, `Gimic_Chest_Base`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetMapID

Tells the map the player is on, such as 60 or 61.

```lua
smtvv.map_data.GetMapID() -> integer
```

**Gives** integer

```lua
infinifusion.log(smtvv.map_data.GetMapID(), smtvv.map_data.GetAreaID())
```

In the game: `GetMapID()` gave `61` on the map and in a battle

**Called by** 183 functions of the game's Blueprints, among them `BeginRenzokuEncount`, `BP_TalkCtrl`, `BP_CampCotrol_2`, `PlayerBase`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetMapSymbolActors

Lists the demons that walk on the map around the player.

```lua
smtvv.map_data.GetMapSymbolActors() -> list of Actor
```

**Gives** their objects; `unreal.object` reads and calls them

```lua
infinifusion.log(#smtvv.map_data.GetMapSymbolActors())
```

In the game: `GetMapSymbolActors()` gave `{}` in a battle

**Called by** 19 functions of the game's Blueprints, among them `BP_ChainEncountRangeDebug`, `BP_MapDebug_ImmediateSymbol`, `BP_MapDebug_SymbolEyeView`, `WB_MapDebug_OneSymbolView`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetMapSymbolParamIndex

Tells which row of the behaviour table a kind of demon uses on the map, or -1 while it was not looked up.

```lua
smtvv.map_data.GetMapSymbolParamIndex(DevilID: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |

**Gives** integer

In the game: `GetMapSymbolParamIndex(31)` gave `-1` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `BPL_MapSymbolMover`, `BP_MapSymbolCollision`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetMapSymbolSpawners

Lists the places on the map that let demons appear.

```lua
smtvv.map_data.GetMapSymbolSpawners() -> list of Actor
```

**Gives** list of Actor

In the game: `GetMapSymbolSpawners()` gave `{}` in a battle

**Called by** 2 functions of the game's Blueprints, in `BP_EncountAreaBase`, `MapSymbolBaseCompornent`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetMimanFoundNum

Counts the Miman that were found.

```lua
smtvv.map_data.GetMimanFoundNum() -> integer
```

**Gives** integer

> [!WARNING]
> It started at 1 on a save without any.

In the game: `GetMimanFoundNum()` gave `1` on the map and in a battle

**Called by** 6 functions of the game's Blueprints, among them `BP_MapDebug_MimanFoundNum`, `WB_AchievementCounterLog`, `BP_EventMiman`, `WB_TutorialWindow2`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetMimanFoundNum_FromMap

Counts the Miman that were found on a map.

```lua
smtvv.map_data.GetMimanFoundNum_FromMap(mapId: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `mapId` | integer | the map's number, such as 60 (Minato) or 61 |

**Gives** integer

In the game: `GetMimanFoundNum_FromMap(60)` gave `0` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_EventMiman_Answer`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetMinimapLandmark

Gives the marker the player set on the map: its map, area and place.

```lua
smtvv.map_data.GetMinimapLandmark() -> MinimapLandmark
```

**Gives** [MinimapLandmark](structs.md#minimaplandmark)

In the game: `GetMinimapLandmark()` gave `{m_LandmarkAreaId = 0, m_LandmarkLocationX = 0, m_LandmarkLocationY = 0, m_LandmarkMapId = 0}` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `WB_Minimap`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetMinimapMaskOpenFlag

Tells whether a covered part of the minimap was uncovered.

```lua
smtvv.map_data.GetMinimapMaskOpenFlag(minimapMaskID: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `minimapMaskID` | integer | the number of the covered part, 0 to 511 |

**Gives** boolean

In the game: `GetMinimapMaskOpenFlag(1)` gave `false` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `MapDaathEnemyBase`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetNaviDevilEnum_FromDevilID

Tells the demon navigator's name of a kind of demon, or `"E_NAVI_DEVIL_NONE"`.

```lua
smtvv.map_data.GetNaviDevilEnum_FromDevilID(DevilID: integer) -> E_NAVI_DEVIL
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |

**Gives** [E_NAVI_DEVIL](enums.md#e_navi_devil)

In the game: `GetNaviDevilEnum_FromDevilID(31)` gave `"E_NAVI_DEVIL_NONE"` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetNaviDevilGimmickCheckCounter

Tells how often a demon navigator found something.

```lua
smtvv.map_data.GetNaviDevilGimmickCheckCounter() -> integer
```

**Gives** integer

In the game: `GetNaviDevilGimmickCheckCounter()` gave `0` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `WB_AchievementCounterLog`, `BP_EventNaviDevil`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetNaviDevilID_FromEnum

Tells the kind of demon behind a demon navigator's name.

```lua
smtvv.map_data.GetNaviDevilID_FromEnum(naviDevil: E_NAVI_DEVIL) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `naviDevil` | [E_NAVI_DEVIL](enums.md#e_navi_devil) |  |

**Gives** integer

In the game: `GetNaviDevilID_FromEnum("E_NAVI_DEVIL_DEV059_PIXIE")` gave `59` on the map and in a battle

**Called by** 24 functions of the game's Blueprints, among them `BP_EventNaviDevil023_Ithunn`, `BP_EventNaviDevil035_FionnMaccumhaill`, `BP_EventNaviDevil038_Amanozako`, `BP_EventNaviDevil044_Agathion`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetNearbySymbolAfterBattle

Tells whether a battle with a demon that appeared next to the player just ended.

```lua
smtvv.map_data.GetNearbySymbolAfterBattle(pGameInst: ProjectGameInstanceBase) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `pGameInst` | ProjectGameInstanceBase | the game instance |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_EncountGimmick_SpawnNearby`.

*Read in its code. From the game's own Blueprints that use it.*

### GetNearbySymbolCounter

Tells how long the player has been waiting for a demon to appear next to them.

```lua
smtvv.map_data.GetNearbySymbolCounter(pGameInst: ProjectGameInstanceBase) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `pGameInst` | ProjectGameInstanceBase | the game instance |

**Gives** number

**Called by** 1 function of the game's Blueprints, in `BP_EncountGimmick_SpawnNearby`.

*Read in its code. From the game's own Blueprints that use it.*

### GetOtherCoasterMinimapID

Tells the minimap number of a rail's other end.

```lua
smtvv.map_data.GetOtherCoasterMinimapID(minimapID: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `minimapID` | integer | the number the minimap's data has for it |

**Gives** integer

In the game: `GetOtherCoasterMinimapID(60)` gave `61` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetRelicGetCounter

Tells how often the player took relics.

```lua
smtvv.map_data.GetRelicGetCounter() -> integer
```

**Gives** integer

In the game: `GetRelicGetCounter()` gave `0` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `WB_AchievementCounterLog`, `BP_MapRelic`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetRelicSaveMax

Tells how many relic places there is room for in the save: 1,024.

```lua
smtvv.map_data.GetRelicSaveMax() -> integer
```

**Gives** integer

In the game: `GetRelicSaveMax()` gave `1024` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_MapDebug_RelicTimerSoon`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetRelicTimer

Tells how long a relic place still needs until it is full again.

```lua
smtvv.map_data.GetRelicTimer(ID: integer) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the place's number in the save |

**Gives** the seconds left

In the game: `GetRelicTimer(60)` gave `0` on the map and in a battle

**Called by** 3 functions of the game's Blueprints, in `WB_MapDebug_RelicTimerViewList`, `WB_ManualWarp_Relic`, `BP_MapRelic`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetRyuketsuMinimapIconHideFlag

Tells whether the warp window hides the other icons of the map.

```lua
smtvv.map_data.GetRyuketsuMinimapIconHideFlag() -> boolean
```

**Gives** boolean

In the game: `GetRyuketsuMinimapIconHideFlag()` gave `false` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `WB_Ryuketsu`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetShinseiGetNum

Counts the Amalgams that were used up.

```lua
smtvv.map_data.GetShinseiGetNum() -> integer
```

**Gives** integer

In the game: `GetShinseiGetNum()` gave `0` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `WB_AchievementCounterLog`, `BP_MapShinsei`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetTakaraBreakFlag

Tells whether a chest was broken open.

```lua
smtvv.map_data.GetTakaraBreakFlag(ID: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the chest's number in the save |

**Gives** boolean

In the game: `GetTakaraBreakFlag(60)` gave `false` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `WB_MapDebug_TakaraViewList`, `Gimic_Chest_Base`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetTakaraFlag

Tells whether a chest was opened.

```lua
smtvv.map_data.GetTakaraFlag(ID: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the chest's number in the save (`takara_data.GetTakaraDataId`), up to 1,023 |

**Gives** boolean

In the game: `GetTakaraFlag(60)` gave `false` on the map and in a battle

**Called by** 6 functions of the game's Blueprints, among them `WB_MapDebug_TakaraViewList`, `WB_ManualWarp_Takara`, `MapCommonCtrl`, `BP_FindItem`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetTakaraFlagMax

Tells how many chests there is room for in the save: 1,024.

```lua
smtvv.map_data.GetTakaraFlagMax() -> integer
```

**Gives** integer

In the game: `GetTakaraFlagMax()` gave `1024` on the map and in a battle

**Called by** 4 functions of the game's Blueprints, in `BP_MapDebug_RebornTakara`, `WB_MapDebug_TakaraViewList`, `BP_MapDebugManualWarpActor`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetTimeAttackEncountAreaKillFlags

Lists which demons of an area were beaten in the running timed battle.

```lua
smtvv.map_data.GetTimeAttackEncountAreaKillFlags(SaveId: integer) -> list of boolean
```

| Takes | Type | |
| --- | --- | --- |
| `SaveId` | integer | the number the place has in the save |

**Gives** list of boolean

In the game: `GetTimeAttackEncountAreaKillFlags(0)` gave `{false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, …` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_EncountAreaBase`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetTimeAttackEncountAreaRandomSeed

Tells the number an area draws its demons with during a timed battle, so that they stay the same.

```lua
smtvv.map_data.GetTimeAttackEncountAreaRandomSeed(SaveId: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `SaveId` | integer | the number the place has in the save |

**Gives** integer

In the game: `GetTimeAttackEncountAreaRandomSeed(0)` gave `0` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_EncountAreaBase`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetTopCameraHeight

Tells how high the camera of the "look from above" view is.

```lua
smtvv.map_data.GetTopCameraHeight() -> number
```

**Gives** number

In the game: `GetTopCameraHeight()` gave `14000` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_MapTopCamera`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetWaitingMapInfo

Lists the notes that wait to be shown at the edge of the screen on the map.

```lua
smtvv.map_data.GetWaitingMapInfo() -> list of MapInfoData
```

**Gives** list of [MapInfoData](structs.md#mapinfodata)

In the game: `GetWaitingMapInfo()` gave `{}` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_MapInfoWinCtrl`.

*From the game's own Blueprints that use it. Seen in the running game.*

### InitMapData

Sets everything the save remembers of the maps to the start of a new game. The game does it as it starts.

```lua
smtvv.map_data.InitMapData()
```

**Called by** 1 function of the game's Blueprints, in `ProjectGameInstance`.

*From the game's own Blueprints that use it.*

### InitNaviDevilGimmickUniqueSaveID

Forgets everything a demon navigator finds only once.

```lua
smtvv.map_data.InitNaviDevilGimmickUniqueSaveID()
```

**Called by** 2 functions of the game's Blueprints, in `BP_MapDebug_NaviDevilGimmickAll`, `BP_MapDebug_NaviUniqueSaveClear`.

*Read in its code. From the game's own Blueprints that use it.*

### RegisterMapSymbolActors

Adds a demon to the list of those on the map. Every one does it as it appears.

```lua
smtvv.map_data.RegisterMapSymbolActors(pActor: Actor)
```

| Takes | Type | |
| --- | --- | --- |
| `pActor` | Actor |  |

**Called by** 1 function of the game's Blueprints, in `MapSymbolBaseCompornent`.

*Read in its code. From the game's own Blueprints that use it.*

### RegisterMapSymbolSpawner

Adds a place to the list of those that let demons appear.

```lua
smtvv.map_data.RegisterMapSymbolSpawner(pActor: Actor)
```

| Takes | Type | |
| --- | --- | --- |
| `pActor` | Actor |  |

**Called by** 1 function of the game's Blueprints, in `BP_EncountAreaSpawner`.

*Read in its code. From the game's own Blueprints that use it.*

### RemoveWaitingMapInfo

Takes a note from those that wait.

```lua
smtvv.map_data.RemoveWaitingMapInfo(Index: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Index` | integer | its place in the list, from 0 |

**Gives** whether there was one

**Called by** 1 function of the game's Blueprints, in `BP_MapInfoWinCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### ResetAogamiDebrisGetCounter

Sets the count of Aogami husks used to 0.

```lua
smtvv.map_data.ResetAogamiDebrisGetCounter()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### ResetMinimapLandmark

Takes the player's marker from the map.

```lua
smtvv.map_data.ResetMinimapLandmark()
```

**Called by** 1 function of the game's Blueprints, in `WB_Minimap`.

*Read in its code. From the game's own Blueprints that use it.*

### ResetNaviDevilGimmickCheckCounter

Sets the count of things a demon navigator found to 0.

```lua
smtvv.map_data.ResetNaviDevilGimmickCheckCounter()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### ResetRelicGetCounter

Sets the count of relics taken to 0.

```lua
smtvv.map_data.ResetRelicGetCounter()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### ResetRotatorCount

Turns the rotating rooms of the temple back. A Traport does it.

```lua
smtvv.map_data.ResetRotatorCount()
```

**Called by** 1 function of the game's Blueprints, in `BP_Traport`.

*Read in its code. From the game's own Blueprints that use it.*

### Ryuketsu_AutoOpenAndClose

Opens and closes the Leyline Founts that a flag of the story opens or closes.

```lua
smtvv.map_data.Ryuketsu_AutoOpenAndClose()
```

**Called by** 2 functions of the game's Blueprints, in `MapCommonCtrl`, `WB_Ryuketsu`.

*Read in its code. From the game's own Blueprints that use it.*

### SaveMapData_CPP

Puts the player's position into the data that is about to be saved.

```lua
smtvv.map_data.SaveMapData_CPP()
```

**Called by** 4 functions of the game's Blueprints, in `BPL_MapCommon`, `BP_DebugSysSaveLoad`, `SysMenu_SaveCtrl`, `BP_SaveLoadCtrl_2`.

*Read in its code. From the game's own Blueprints that use it.*

### SetAllMapData

Replaces everything the save remembers of the maps.

```lua
smtvv.map_data.SetAllMapData(Data: MapData)
```

| Takes | Type | |
| --- | --- | --- |
| `Data` | [MapData](structs.md#mapdata) | a whole table as `GetMapData` gives it |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetAogamiDebrisFlag

Notes whether an Aogami husk is empty.

```lua
smtvv.map_data.SetAogamiDebrisFlag(tableIndex: integer, flag: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `tableIndex` | integer | the husk's number (`aogami_debris_data`) |
| `flag` | boolean | true for empty |

**Called by** 1 function of the game's Blueprints, in `BP_AogamiDebris`.

*Read in its code. From the game's own Blueprints that use it.*

### SetAogamiDebrisFlagAll

Notes for all Aogami husks whether they are empty.

```lua
smtvv.map_data.SetAogamiDebrisFlagAll(flag: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `flag` | boolean | true for empty |

**Called by** 1 function of the game's Blueprints, in `BP_MapDebug_RebornAogamiDebris`.

*Read in its code. From the game's own Blueprints that use it.*

### SetAogamiDebrisGetIcon

Sets whether the map marks an Aogami husk as used.

```lua
smtvv.map_data.SetAogamiDebrisGetIcon(tableIndex: integer, flag: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `tableIndex` | integer | the husk's number (`aogami_debris_data`) |
| `flag` | boolean | true marks it |

**Called by** 1 function of the game's Blueprints, in `BP_AogamiDebris`.

*From the game's own Blueprints that use it.*

### SetAogamiDebrisGetIconUpdate

Notes that an Aogami husk's mark on the map has to be drawn again.

```lua
smtvv.map_data.SetAogamiDebrisGetIconUpdate(tableIndex: integer, flag: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `tableIndex` | integer | the husk's number (`aogami_debris_data`) |
| `flag` | boolean | true for drawn again |

**Called by** 1 function of the game's Blueprints, in `BP_AogamiDebris`.

*From the game's own Blueprints that use it.*

### SetAogamiDebrisTimer

Sets how long an Aogami husk still needs until it can be used again.

```lua
smtvv.map_data.SetAogamiDebrisTimer(tableIndex: integer, Timer: number)
```

| Takes | Type | |
| --- | --- | --- |
| `tableIndex` | integer | the husk's number (`aogami_debris_data`) |
| `Timer` | number | the seconds until it is there again |

**Called by** 2 functions of the game's Blueprints, in `BP_MapDebug_AogamiDebrisTimerSoon`, `BP_AogamiDebris`.

*Read in its code. From the game's own Blueprints that use it.*

### SetAogamiDebrisTimerAllZero

Lets every Aogami husk be used again at once.

```lua
smtvv.map_data.SetAogamiDebrisTimerAllZero()
```

**Called by** 1 function of the game's Blueprints, in `BP_MapDebug_RebornAogamiDebris`.

*Read in its code. From the game's own Blueprints that use it.*

### SetAreaID

Notes which area of the map the player is in.

```lua
smtvv.map_data.SetAreaID(area_id: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `area_id` | integer | the area's number |

> [!WARNING]
> It does not take the player there.

**Called by** 39 functions of the game's Blueprints, among them `BPL_MapCommon`, `BP_LevelBoot_BackCall`, `ProjectGameInstance`, `MapCommonCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetBridgeNextAreaID

Notes the area that follows after a level that only leads from one to the next.

```lua
smtvv.map_data.SetBridgeNextAreaID(area_id: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `area_id` | integer | the area's number |

**Called by** 3 functions of the game's Blueprints, in `ProjectGameMode`, `MapCommonCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetBridgeNextMapID

Notes the map that follows after a level that only leads from one to the next.

```lua
smtvv.map_data.SetBridgeNextMapID(map_id: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `map_id` | integer | the map's number |

**Called by** 3 functions of the game's Blueprints, in `ProjectGameMode`, `MapCommonCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetCoasterOpenFlag

Opens or closes a rail at one of its ends.

```lua
smtvv.map_data.SetCoasterOpenFlag(ID: integer, startGimmick: boolean, flag: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the rail's number in the save (`coaster_data`) |
| `startGimmick` | boolean | true for its start, false for its end |
| `flag` | boolean | true opens it |

**Called by** 1 function of the game's Blueprints, in `BP_CoasterSpline`.

*Read in its code. From the game's own Blueprints that use it.*

### SetCoasterOpenFlagAll

Opens or closes every rail.

```lua
smtvv.map_data.SetCoasterOpenFlagAll(flag: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `flag` | boolean | true opens them |

**Called by** 2 functions of the game's Blueprints, in `BP_MapDebug_CoasterAllClose`, `BP_MapDebug_CoasterAllOpen`.

*Read in its code. From the game's own Blueprints that use it.*

### SetCurrentLevelCustom

Notes that the current level is not one of the game's own.

```lua
smtvv.map_data.SetCurrentLevelCustom(Enable: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `Enable` | boolean |  |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetCurrentNaviDevil

Notes which demon guides the player on the map.

```lua
smtvv.map_data.SetCurrentNaviDevil(naviDevil: E_NAVI_DEVIL)
```

| Takes | Type | |
| --- | --- | --- |
| `naviDevil` | [E_NAVI_DEVIL](enums.md#e_navi_devil) |  |

> [!WARNING]
> It only notes it; `BP_NaviDevilCtrl` also makes the demon appear.

**Called by** 2 functions of the game's Blueprints, in `BP_MapDebug_NaviActorChange`, `BP_NaviDevilCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetLastRyuketsuTableIndex

Notes the Leyline Fount the player used last, where a Traport leads.

```lua
smtvv.map_data.SetLastRyuketsuTableIndex(tableIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `tableIndex` | integer | the Fount's number (`ryuketsu_data`) |

**Called by** 15 functions of the game's Blueprints, among them `BP_MapDebug_Garden`, `MM_M060_E0767`, `MM_M060_E3004`, `MM_M062_EM0120_Direct`.

*Read in its code. From the game's own Blueprints that use it.*

### SetMagatsukaState

Notes whether an Abscess still stands or was destroyed.

```lua
smtvv.map_data.SetMagatsukaState(ID: integer, State: E_MAGATSUKA_STATE)
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the Abscess's number |
| `State` | [E_MAGATSUKA_STATE](enums.md#e_magatsuka_state) |  |

**Called by** 7 functions of the game's Blueprints, among them `BP_MapDebug_KillDBase`, `BP_MapDebug_ResetDBase`, `MM_M016_E0890_Direct`, `MM_M094_E3341_Direct`.

*Read in its code. From the game's own Blueprints that use it.*

### SetMapID

Notes which map the player is on.

```lua
smtvv.map_data.SetMapID(map_id: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `map_id` | integer | the map's number |

> [!WARNING]
> It does not take the player there; `smtvv.map_common` does.

**Called by** 167 functions of the game's Blueprints, among them `BPL_MapCommon`, `BP_LevelBoot_BackCall`, `ProjectGameInstance`, `LV_TitleBoot`.

*Read in its code. From the game's own Blueprints that use it.*

### SetMapSymbolDeadFlag

Notes whether a demon that stands on the map only once was defeated. False brings it back.

```lua
smtvv.map_data.SetMapSymbolDeadFlag(ID: integer, sw: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the encounter's number in the save, from 1 |
| `sw` | boolean | true for defeated |

**Called by** 6 functions of the game's Blueprints, in `WB_MapDebug_DeadEncountView`, `MM_M063_EM1210`, `BP_EncountAreaBase`, `BP_MapGimmickTrigger`.

*Read in its code. From the game's own Blueprints that use it.*

### SetMapSymbolDeadFlagAll

Notes for all demons that stand on the map only once whether they were defeated.

```lua
smtvv.map_data.SetMapSymbolDeadFlagAll(sw: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `sw` | boolean | true for defeated |

**Called by** 1 function of the game's Blueprints, in `BP_MapDebug_RebornDeadEncount`.

*Read in its code. From the game's own Blueprints that use it.*

### SetMimanFlag

Notes whether a Miman was found.

```lua
smtvv.map_data.SetMimanFlag(ID: integer, flag: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the Miman's number in the save |
| `flag` | boolean | true for found |

**Called by** 1 function of the game's Blueprints, in `BP_EventMiman`.

*From the game's own Blueprints that use it.*

### SetMimanFlagAll

Notes for every Miman whether it was found.

```lua
smtvv.map_data.SetMimanFlagAll(flag: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `flag` | boolean | true for found |

**Called by** 1 function of the game's Blueprints, in `BP_MapDebug_RebornMiman`.

*Read in its code. From the game's own Blueprints that use it.*

### SetMimanPositionFlag

Shows or hides a group of Miman on the map.

```lua
smtvv.map_data.SetMimanPositionFlag(category: integer, Open: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `category` | integer | the group's number, 0 to 127 |
| `Open` | boolean | true shows them |

**Called by** 5 functions of the game's Blueprints, among them `BP_MapDebug_MimanPositionCloseAll`, `BP_MapDebug_MimanPositionCloseOne`, `BP_MapDebug_MimanPositionOpenAll`, `BP_MapDebug_MimanPositionOpenOne`.

*Read in its code. From the game's own Blueprints that use it.*

### SetMinimapLandmark

Sets the player's marker on the map.

```lua
smtvv.map_data.SetMinimapLandmark(mapId: integer, AreaId: integer, LocationX: number, LocationY: number)
```

| Takes | Type | |
| --- | --- | --- |
| `mapId` | integer | the map's number, such as 60 (Minato) or 61 |
| `AreaId` | integer | the area's number on that map, from 0 |
| `LocationX` | number | the place on the map, sideways |
| `LocationY` | number | the place on the map, up and down |

**Called by** 1 function of the game's Blueprints, in `WB_Minimap`.

*Read in its code. From the game's own Blueprints that use it.*

### SetMinimapMaskOpenFlag

Uncovers or covers a part of the minimap.

```lua
smtvv.map_data.SetMinimapMaskOpenFlag(minimapMaskID: integer, flag: boolean) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `minimapMaskID` | integer | the number of the covered part, 0 to 511 |
| `flag` | boolean | true uncovers it |

**Gives** whether it could

**Called by** 3 functions of the game's Blueprints, in `BP_MapDebug_KillDBase`, `BP_MapDebug_ResetDBase`, `MapDaathEnemyBase`.

*Read in its code. From the game's own Blueprints that use it.*

### SetMinimapMaskOpenFlagAll

Uncovers or covers the whole minimap.

```lua
smtvv.map_data.SetMinimapMaskOpenFlagAll(flag: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `flag` | boolean | true uncovers it |

**Called by** 2 functions of the game's Blueprints, in `BP_MapDebug_KillDBase`, `BP_MapDebug_ResetDBase`.

*Read in its code. From the game's own Blueprints that use it.*

### SetNaviDevilGimmickExist

Sets whether a place a demon navigator can find something at is there.

```lua
smtvv.map_data.SetNaviDevilGimmickExist(ID: integer, exist: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the place's number |
| `exist` | boolean | true for there |

**Called by** 2 functions of the game's Blueprints, in `BP_NaviDevilGimmick_IgnorePause`, `BP_NaviDevilCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetNaviDevilGimmickExistAll

Sets for all places a demon navigator can find something at whether they are there.

```lua
smtvv.map_data.SetNaviDevilGimmickExistAll(exist: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `exist` | boolean | true for there |

**Called by** 1 function of the game's Blueprints, in `BP_MapDebug_NaviDevilGimmickAll`.

*Read in its code. From the game's own Blueprints that use it.*

### SetNaviDevilGimmickUniqueSaveID

Notes whether something a demon navigator finds only once was found.

```lua
smtvv.map_data.SetNaviDevilGimmickUniqueSaveID(SaveId: integer, flag: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `SaveId` | integer | the number the place has in the save |
| `flag` | boolean | true for found |

**Called by** 1 function of the game's Blueprints, in `BP_EventNaviDevil`.

*Read in its code. From the game's own Blueprints that use it.*

### SetNearbySymbolAfterBattle

Notes whether a battle with a demon that appeared next to the player just ended.

```lua
smtvv.map_data.SetNearbySymbolAfterBattle(pGameInst: ProjectGameInstanceBase, flag: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `pGameInst` | ProjectGameInstanceBase | the game instance |
| `flag` | boolean |  |

**Called by** 1 function of the game's Blueprints, in `BP_EncountGimmick_SpawnNearby`.

*Read in its code. From the game's own Blueprints that use it.*

### SetNearbySymbolCounter

Sets how long the player has been waiting for a demon to appear next to them.

```lua
smtvv.map_data.SetNearbySymbolCounter(pGameInst: ProjectGameInstanceBase, counter: number)
```

| Takes | Type | |
| --- | --- | --- |
| `pGameInst` | ProjectGameInstanceBase | the game instance |
| `counter` | number | the seconds |

**Called by** 1 function of the game's Blueprints, in `BP_EncountGimmick_SpawnNearby`.

*Read in its code. From the game's own Blueprints that use it.*

### SetPlayerPosForSave

Notes the position the player has when the save is loaded.

```lua
smtvv.map_data.SetPlayerPosForSave(PlayerPos: Transform)
```

| Takes | Type | |
| --- | --- | --- |
| `PlayerPos` | [Transform](engine/values.md#transform) |  |

**Called by** 2 functions of the game's Blueprints, in `MapCommonCtrl`, `BP_RyuketsuBase`.

*Read in its code. From the game's own Blueprints that use it.*

### SetRelicFlag

Notes whether a relic place is empty.

```lua
smtvv.map_data.SetRelicFlag(ID: integer, flag: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the place's number in the save |
| `flag` | boolean | true for empty |

**Called by** 1 function of the game's Blueprints, in `MEC_MapRelic`.

*Read in its code. From the game's own Blueprints that use it.*

### SetRelicFlagAll

Notes for all relic places whether they are empty.

```lua
smtvv.map_data.SetRelicFlagAll(flag: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `flag` | boolean | true for empty |

**Called by** 2 functions of the game's Blueprints, in `BP_MapDebug_RebornRelic`, `BP_MapDebug_RebornRelicFirst`.

*Read in its code. From the game's own Blueprints that use it.*

### SetRelicGetIcon

Sets whether the map marks a relic place as used.

```lua
smtvv.map_data.SetRelicGetIcon(SaveId: integer, flag: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `SaveId` | integer | the number the place has in the save |
| `flag` | boolean | true marks it |

**Called by** 1 function of the game's Blueprints, in `BP_MapRelic`.

*Read in its code. From the game's own Blueprints that use it.*

### SetRelicGetIconUpdate

Notes that a relic place's mark on the map has to be drawn again.

```lua
smtvv.map_data.SetRelicGetIconUpdate(SaveId: integer, flag: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `SaveId` | integer | the number the place has in the save |
| `flag` | boolean | true for drawn again |

**Called by** 1 function of the game's Blueprints, in `BP_MapRelic`.

*Read in its code. From the game's own Blueprints that use it.*

### SetRelicOnceFlag

Notes whether a relic place was ever used.

```lua
smtvv.map_data.SetRelicOnceFlag(ID: integer, flag: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the place's number in the save |
| `flag` | boolean | true for used |

**Called by** 1 function of the game's Blueprints, in `MEC_MapRelic`.

*Read in its code. From the game's own Blueprints that use it.*

### SetRelicOnceFlagAll

Notes for all relic places whether they were ever used.

```lua
smtvv.map_data.SetRelicOnceFlagAll(flag: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `flag` | boolean | true for used |

**Called by** 1 function of the game's Blueprints, in `BP_MapDebug_RebornRelicFirst`.

*Read in its code. From the game's own Blueprints that use it.*

### SetRelicTableIndex

Notes which row of the relic table a place in the save belongs to.

```lua
smtvv.map_data.SetRelicTableIndex(SaveId: integer, mapId: integer, Index: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `SaveId` | integer | the number the place has in the save |
| `mapId` | integer | the map's number, such as 60 (Minato) or 61 |
| `Index` | integer | the place's number on that map |

**Called by** 1 function of the game's Blueprints, in `MEC_MapRelic`.

*Read in its code. From the game's own Blueprints that use it.*

### SetRelicTimer

Sets how long a relic place still needs until it is full again.

```lua
smtvv.map_data.SetRelicTimer(ID: integer, Timer: number)
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the place's number in the save |
| `Timer` | number | the seconds until it is there again |

**Called by** 2 functions of the game's Blueprints, in `BP_MapDebug_RelicTimerSoon`, `MEC_MapRelic`.

*Read in its code. From the game's own Blueprints that use it.*

### SetRelicTimerAllZero

Lets every relic place be full again at once.

```lua
smtvv.map_data.SetRelicTimerAllZero()
```

**Called by** 2 functions of the game's Blueprints, in `BP_MapDebug_RebornRelic`, `BP_MapDebug_RebornRelicFirst`.

*Read in its code. From the game's own Blueprints that use it.*

### SetRyuketsuMinimapIconHideFlag

Hides or shows the other icons of the map in the warp window.

```lua
smtvv.map_data.SetRyuketsuMinimapIconHideFlag(IsHide: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `IsHide` | boolean | true hides them |

**Called by** 1 function of the game's Blueprints, in `WB_Ryuketsu`.

*Read in its code. From the game's own Blueprints that use it.*

### SetRyuketsuOpen

Opens or closes a Leyline Fount for warping.

```lua
smtvv.map_data.SetRyuketsuOpen(ID: integer, Open: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the Fount's number (`ryuketsu_data`) |
| `Open` | boolean | true opens it |

**Called by** 2 functions of the game's Blueprints, in `MEC_Ryuketsu`.

*From the game's own Blueprints that use it.*

### SetRyuketsuOpenAll

Opens or closes every Leyline Fount.

```lua
smtvv.map_data.SetRyuketsuOpenAll(Open: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `Open` | boolean | true opens them |

```lua
smtvv.map_data.SetRyuketsuOpenAll(true)
```

**Called by** 2 functions of the game's Blueprints, in `BP_MapDebug_CloseRyuketsu`, `BP_MapDebug_OpenRyuketsu`.

*Read in its code. From the game's own Blueprints that use it.*

### SetRyuketsuSaveAccess

Notes that the player saves at a Leyline Fount, and where they stand.

```lua
smtvv.map_data.SetRyuketsuSaveAccess(access: boolean, warpPos: Transform)
```

| Takes | Type | |
| --- | --- | --- |
| `access` | boolean | true while they do |
| `warpPos` | [Transform](engine/values.md#transform) |  |

**Called by** 1 function of the game's Blueprints, in `WB_Ryuketsu`.

*From the game's own Blueprints that use it.*

### SetShinseiFlag

Notes whether an Amalgam was used up.

```lua
smtvv.map_data.SetShinseiFlag(ID: integer, flag: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the place's number in the save |
| `flag` | boolean | true for used |

**Called by** 1 function of the game's Blueprints, in `BP_MapShinsei`.

*Read in its code. From the game's own Blueprints that use it.*

### SetShinseiFlagAll

Notes for all Amalgams whether they were used up.

```lua
smtvv.map_data.SetShinseiFlagAll(flag: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `flag` | boolean | true for used |

**Called by** 1 function of the game's Blueprints, in `BP_MapDebug_RebornShinsei`.

*Read in its code. From the game's own Blueprints that use it.*

### SetTakaraBreakFlag

Notes whether a chest was broken open.

```lua
smtvv.map_data.SetTakaraBreakFlag(ID: integer, flag: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the chest's number in the save |
| `flag` | boolean | true for broken |

**Called by** 2 functions of the game's Blueprints, in `Gimic_Chest_Base`.

*Read in its code. From the game's own Blueprints that use it.*

### SetTakaraFlag

Notes whether a chest was opened. False makes it give its things again.

```lua
smtvv.map_data.SetTakaraFlag(ID: integer, flag: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the chest's number in the save |
| `flag` | boolean | true for opened |

**Called by** 5 functions of the game's Blueprints, in `BP_MapDebug_RebornTakara`, `BP_FindItem`, `BP_Gimic_Chest_Piece`, `Gimic_Chest_Base`.

*Read in its code. From the game's own Blueprints that use it.*

### SetTimeAttackEncountAreaKillFlag

Notes that a demon of an area was beaten in the running timed battle.

```lua
smtvv.map_data.SetTimeAttackEncountAreaKillFlag(SaveId: integer, Index: integer, kill: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `SaveId` | integer | the number the place has in the save |
| `Index` | integer | the demon's place in the area, 0 to 31 |
| `kill` | boolean | true for beaten |

**Called by** 2 functions of the game's Blueprints, in `BP_EncountAreaBase`.

*Read in its code. From the game's own Blueprints that use it.*

### SetTimeAttackEncountAreaRandomSeed

Sets the number an area draws its demons with during a timed battle.

```lua
smtvv.map_data.SetTimeAttackEncountAreaRandomSeed(SaveId: integer, Seed: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `SaveId` | integer | the number the place has in the save |
| `Seed` | integer | any number |

**Called by** 1 function of the game's Blueprints, in `BP_EncountAreaBase`.

*Read in its code. From the game's own Blueprints that use it.*

### SetTopCameraHeight

Sets how high the camera of the "look from above" view is.

```lua
smtvv.map_data.SetTopCameraHeight(Height: number)
```

| Takes | Type | |
| --- | --- | --- |
| `Height` | number | the height in Unreal units (centimetres); 14,000 at first |

**Called by** 1 function of the game's Blueprints, in `BP_MapTopCamera`.

*Read in its code. From the game's own Blueprints that use it.*

### SetWaitingMapInfo

Replaces the notes that wait to be shown at the edge of the screen.

```lua
smtvv.map_data.SetWaitingMapInfo(Info: list of MapInfoData)
```

| Takes | Type | |
| --- | --- | --- |
| `Info` | list of [MapInfoData](structs.md#mapinfodata) |  |

**Called by** 1 function of the game's Blueprints, in `BP_MapInfoWinCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### UnregisterMapSymbolActors

Takes a demon from the list of those on the map.

```lua
smtvv.map_data.UnregisterMapSymbolActors(pActor: Actor)
```

| Takes | Type | |
| --- | --- | --- |
| `pActor` | Actor |  |

**Called by** 1 function of the game's Blueprints, in `MapSymbolBaseCompornent`.

*From the game's own Blueprints that use it.*

### UnregisterMapSymbolSpawner

Takes a place from the list of those that let demons appear.

```lua
smtvv.map_data.UnregisterMapSymbolSpawner(pActor: Actor)
```

| Takes | Type | |
| --- | --- | --- |
| `pActor` | Actor |  |

**Called by** 1 function of the game's Blueprints, in `BP_EncountAreaSpawner`.

*Read in its code. From the game's own Blueprints that use it.*

### UpdateAogamiDebrisTimer

Lets time pass for the Aogami husks. The game does it every frame.

```lua
smtvv.map_data.UpdateAogamiDebrisTimer(deltaSec: number, bMapPause: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `deltaSec` | number | how many seconds |
| `bMapPause` | boolean | true while the map stands still |

**Called by** 1 function of the game's Blueprints, in `ProjectGameMode`.

*Read in its code. From the game's own Blueprints that use it.*

### UpdateRelicTimer

Lets time pass for the relic places. The game does it every frame.

```lua
smtvv.map_data.UpdateRelicTimer(deltaSec: number, bMapPause: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `deltaSec` | number | how many seconds |
| `bMapPause` | boolean | true while the map stands still |

**Called by** 1 function of the game's Blueprints, in `ProjectGameMode`.

*Read in its code. From the game's own Blueprints that use it.*
