# Blueprints: Map / Tokyo

The large map of Tokyo, where the player walks as a small figure.

How to call or watch them is under [the game's classes](../classes.md).

### BP_TokyoMapUI_C

Its icons and names.

`/Game/Blueprints/Map/Tokyo/BP_TokyoMapUI.BP_TokyoMapUI_C`, a kind of `Actor`.

```lua
Start()
CreateUI()
DestroyUI()
ShowAllPlace()
Add IconTalk(ActorLocation: Vector, InactiveFlag: name, Owner: Actor)
DeleteIcon(Owner: Actor)
UpdateIcon()
SortIcon()
ShowAllTarget()
StartView(First: boolean)
EndView()
ShowPlaceNameByDataId(DataId: integer)
HidePlaceNameByDataId(DataId: integer)
Add IconMission(ActorLocation: Vector, MissionId: integer, Owner: Actor)
ShowButtonHelp(SkipAnimation: boolean)
UpdateButtonHelp()
```

### BP_TokyoMap_HaichiBase_C

Shows something there depending on a flag.

`/Game/Blueprints/Map/Tokyo/BP_TokyoMap_HaichiBase.BP_TokyoMap_HaichiBase_C`, a kind of `Actor`.

```lua
CheckFlag() -> OK: boolean
PrintLog(Info: string)
```

### BP_TokyoMap_Route_C

The line to where the story goes on.

`/Game/Blueprints/Map/Tokyo/BP_TokyoMap_Route.BP_TokyoMap_Route_C`, a kind of `Actor`.

```lua
CheckFlag() -> Check: boolean
CreateRoutePoint()
DeleteRoutePoint()
```

### MEH_LargeMapPlace_C

A place to enter, and the player's own room.

`/Game/Blueprints/Map/Tokyo/Hit/MEH_LargeMapPlace.MEH_LargeMapPlace_C`, a kind of `MEH_MapMove_A_C`.

```lua
Move()
ReturnScale()
SmallScale()
CustomEvent()
GetPlaceName() -> PlaceName: text
PrintLog(Info: string)
SetStFlag()
MyFlagCheck(isLog: boolean) -> IsOK: boolean
```

### MEH_LargeMapPlace_MyRoom_C

A place to enter, and the player's own room.

`/Game/Blueprints/Map/Tokyo/Hit/MEH_LargeMapPlace_MyRoom.MEH_LargeMapPlace_MyRoom_C`, a kind of `MEH_LargeMapPlace_C`.

```lua
ChangeMap(MapId: integer, AreaId: integer)
```

### TokyoCameraMovement_C

Its camera.

`/Game/Blueprints/Map/Tokyo/TokyoCameraMovement.TokyoCameraMovement_C`, a kind of `Actor`.

```lua
InitPosSet()
```

### TokyoMapPlayer_C

The player's figure there.

`/Game/Blueprints/Map/Tokyo/TokyoMapPlayer.TokyoMapPlayer_C`, a kind of `Character`.

```lua
AreaOut()
AreaIN()
OnMove(Force: boolean)
OnIdle(Force: boolean)
PlayAnim()
ChangeDash()
ChangeWalk()
```

### TokyoMapPlayerCameraManager_C

Its camera.

`/Game/Blueprints/Map/Tokyo/TokyoMapPlayerCameraManager.TokyoMapPlayerCameraManager_C`, a kind of `PlayerCameraManager`.

```lua
AddYawInput(Val: number)
AddPitchInput(Val: number)
GetForwardVector() -> Return Value: Vector
GetRightVector() -> Vector
```

### TokyoMapPlayerController_C

Its buttons. It also has the functions of [`PadController`](../classes/PadController.md).

`/Game/Blueprints/Map/Tokyo/TokyoMapPlayerController.TokyoMapPlayerController_C`, a kind of `PadController`.

```lua
CalcDash()
```
