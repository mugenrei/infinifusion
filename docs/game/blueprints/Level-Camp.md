# Blueprints: Level / Camp

How to call or watch them is under [the game's classes](../classes.md).

### BPI_CampLevelMap_C

Answered by `Lv_CampRoom`.

`/Game/Level/Camp/BPI_CampLevelMap.BPI_CampLevelMap_C`, a kind of `Interface`.

```lua
GetPartySpawnTransform() -> Transform: Transform
GetPlayerSpawnTransform() -> Transform: Transform
GetCampTopCamera() -> Camera: CameraActor
GetPartyCamera() -> Camera: CameraActor
GetPartyPlayerSpawnTransform() -> Transform: Transform
GetAogamiRoomCamera() -> Camera: CameraActor
ChangeCampRoomEvnHidden(IsOn: boolean) -> ret: boolean
```

### Lv_CampSub_LevelControl_C

The place shown behind the player's menu.

`/Game/Level/Camp/Lv_CampSub_LevelControl.Lv_CampSub_LevelControl_C`, a kind of `LevelScriptActor`.

```lua
Evdis_EndMenu_イベント_0()
EndCamp2(InForceCloseCamp: boolean, InReturnTitle: boolean)
TestComment()
CampResetPillar()
CampReset()
CampSet()
ActPadEvt_Map_CampOpen_K2Node_ActionPadEvent_0(Key: Key)
GetFildData() -> PlayerTransform: Transform, PartySpawnTrns: Transform
```
