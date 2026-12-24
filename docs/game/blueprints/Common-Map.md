# Blueprints: Common / Map

How to call or watch them is under [the game's classes](../classes.md).

### MapSubLevelManager_C

Loads, shows and unloads the pieces a map is made of.

`/Game/Blueprints/Common/Map/Sublevel/MapSubLevelManager.MapSubLevelManager_C`, a kind of `ActorComponent`.

```lua
UnResidentLevelUnLoad(MapID: integer)
UnResidentView(MapId: integer)
UnResidentLevelLoad(MapID: integer, AreaID: integer, LoadAfterView: boolean)
AreaResidentLevelUnLoad(MapID: integer, AreaID: integer)
AreaResidentView(MapId: integer, AreaID: integer)
AreaResidentLevelLoad(MapID: integer, AreaID: integer, LoadAfterView: boolean)
MapStartStreaming()
MapSublevelLoad()
AllDelete(NextMap: integer, NextArea: integer)
SystemResidentHide(MapId: integer, Type: E_MAP_SYSTEMRESIDENT_ID)
systemResident_StreamOnlyLoad(MapID: integer, Type: E_MAP_SYSTEMRESIDENT_ID)
SystemResident_StreamOnlyUnLoad(MapId: integer, type: E_MAP_SYSTEMRESIDENT_ID)
SystemResidentLevelUnLoad(MapID: integer, Type: E_MAP_SYSTEMRESIDENT_ID)
SystemResidentView(MapId: integer, Type: E_MAP_SYSTEMRESIDENT_ID)
SystemResidentLevelLoad(MapId: integer, Type: E_MAP_SYSTEMRESIDENT_ID, LoadAfterView: boolean)
NextMapDelete()
NextMapNotLevelDelete(NextMapID: integer, NextAreaID: integer)
ShowNextMap()
NextMapBackGroundLoad(MapId: integer, AreaId: integer)
S5_levelDelete()
S5_OpenLevel(BeforMapID: integer, BeforAreaID: integer, NextMapID: integer, NextAreaID: integer)
LevelChange(UnLoad: PrimaryAssetId, Load: PrimaryAssetId)
CallAfterAreaLoad()
CallBeforeAreaLoad(NextAreaID: integer)
ChangeAreaLevel(MapId: integer, CurrentAreaId: integer, NewAreaId: integer, StreamLevel: boolean)
UnloadAreaLevel()
LoadAreaLevel(NewMapId: integer, NewAreaId: integer, StreamLevel: boolean)
LoadMapLevel()
PreloadMapLevel(MapId: integer, AreaId: integer)
GardenLevelUninitialize(MapID: integer)
GardenLevelInitialize()
GardenLevelUnload(MapID: integer)
GardenLevelView(MapId: integer, WarpPoint: integer)
GardenLevelLoad(MapId: integer, WarpPoint: integer, LoadAfterView: boolean)
IsResidentLoadEnd() -> End: boolean
IsAreaResidentLoad(MapId: integer, AreaId: integer) -> Finish: boolean
SearchList(MapId: integer, AreaID: integer, index: integer) -> Output: LoadOnlyResident_ST, IsHit: boolean, l_index1: integer
SearchList_Bridge(MapId: integer, AreaID: integer, LoadList: list of LoadOnlyResident_ST) -> LoadList: list of LoadOnlyResident_ST, Output: LoadOnlyResident_ST
IsSystemResidentLoadEnd(MapID: integer, type: E_MAP_SYSTEMRESIDENT_ID) -> End: boolean
IsSystemViewEnd(MapId: integer, NewParam: E_MAP_SYSTEMRESIDENT_ID) -> end: boolean
SetLoadnListEnd(MapId: integer, AreaID: integer, index: integer) -> Output: LoadOnlyResident_ST
IsSystemOnlyLoadEnd() -> End: boolean
GetSubLevelList(MapID: integer, AreaId: integer) -> LevelList: list of PrimaryAssetId
GetSystemLevel(MapId: integer) -> SystemLevel: PrimaryAssetId
```
