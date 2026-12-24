# Blueprints: Map / Hit

An area of the map that does something. `MapEventHit_...` is the area, `MEC_...` what happens.

How to call or watch them is under [the game's classes](../classes.md).

### BPI_MapEventHit_C

Answered by `BP_MapDebug_EncountHitDisable`, `BP_MapDebug_HideMapUI`, `BP_MapDebug_HitDisable`, `BP_MapDebug_HitOFF`, `BP_MapDebug_HitView`, `BP_MapDebug_ViewFacility`, `BP_MapDebug_ViewMapEvent`, `BP_MapDebug_ViewTakara`, `MapEventHit_Core`.

`/Game/Blueprints/Map/Hit/Base/BPI_MapEventHit.BPI_MapEventHit_C`, a kind of `Interface`.

```lua
EventHitAction()
EventHitIN()
EventHitOUT()
DebugView(bool: boolean)
HiddenVolume(hidden: boolean)
EventHitActivate(Active: boolean)
```

### MapEventHit_Core_C

What all of them have in common, as a box and as a ball.

`/Game/Blueprints/Map/Hit/Base/MapEventHit_Core.MapEventHit_Core_C`, a kind of `MapActorCore_C`.

```lua
HitON()
HitOFF()
NextCallTask()
TaskManager()
StartTask()
ReShapeColor(Value: LinearColor)
FlagCh() -> OK: boolean
Hidden(NewHidden: boolean)
IsMyArea() -> IsMyArea: boolean
IsEventHitPaused() -> Paused: boolean
```

### MapEventHit_CoreSphere_C

What all of them have in common, as a box and as a ball.

`/Game/Blueprints/Map/Hit/Base/Sphere/MapEventHit_CoreSphere.MapEventHit_CoreSphere_C`, a kind of `MapEventHit_Core_C`.

```lua
Init()
```

### MapEventHit_Type_AAction_C

Shows a button and does it as the player presses it.

`/Game/Blueprints/Map/Hit/Base/Type/AAction/MapEventHit_Type_AAction.MapEventHit_Type_AAction_C`, a kind of `MapEventHit_Core_C`.

```lua
OnUnPause_AfterLoad()
RecalcOverlap()
ManualBeginOverlap()
UnlockAAction()
LockAAction()
HideAActionWidget()
ShowAActionWidget()
CallEventHitOut_()
Action()
SettingWallCheck(CheckPoint: SceneComponent, IgnoreActors: list of Actor) -> IgnoreActors: list of Actor
```

### MapEventHit_Type_INOUT_C

Does something as the player walks in and something as they walk out.

`/Game/Blueprints/Map/Hit/Base/Type/InOut/MapEventHit_Type_INOUT.MapEventHit_Type_INOUT_C`, a kind of `MapEventHit_Core_C`.

```lua
ManualEndOverlap()
OnUnPause_AfterLoad()
RecalcOverlap()
ManualBeginOverlap()
NextCallOutTask()
TaskManagerOut()
StartTaskOut()
```

### MapEventHit_Type_SHit_C

Does it once as the player walks in.

`/Game/Blueprints/Map/Hit/Base/Type/SHit/MapEventHit_Type_SHit.MapEventHit_Type_SHit_C`, a kind of `MapEventHit_Core_C`.

```lua
OnComponentBeginOverlap_Impl()
```

### MapEventHit_Type_Walk_C

Leads the player along a way by itself.

`/Game/Blueprints/Map/Hit/Base/Type/Walk/MapEventHit_Type_Walk.MapEventHit_Type_Walk_C`, a kind of `MapEventHit_Core_C`.

```lua
CallPlayWalkManual()
Play()
```

### MEC_MAP_MOVE_SHIT_Fall_C

Leads to another map as the player walks in, on map 64.

`/Game/Blueprints/Map/Hit/CustomHit/Template/AREACHANGE/MEC_MAP_MOVE_SHIT_Fall.MEC_MAP_MOVE_SHIT_Fall_C`, a kind of `MapEventHit_Type_SHit_C`.

```lua
OnEvtDis_MapUnpause()
OnEvtDis_MapPause()
```

### MEC_MAP_MOVE_AACTION_CheckPlayGo_C

Leads to another map, once the console has installed it.

`/Game/Blueprints/Map/Hit/CustomHit/Template/AREACHANGE/PlayGo/MEC_MAP_MOVE_AACTION_CheckPlayGo.MEC_MAP_MOVE_AACTION_CheckPlayGo_C`, a kind of `MEC_AACTION_C`.

```lua
EndMoved_1()
```

### BPI_NextEventStart_C

Answered by `BP_EventAreaActor`, `MEH_NextEventStart_Walk`.

`/Game/Blueprints/Map/Hit/Event/BPI_NextEventStart.BPI_NextEventStart_C`, a kind of `Interface`.

```lua
BPI_GetMapEventId() -> MapEventId: integer
BPI_GetHitBoxSize() -> Size: Vector
BPI_GetDebugMemo() -> Memo: text
BPI_CheckMissionEvent() -> MissionEvent: boolean
BPI_CheckMiman() -> Miman: boolean
BPI_CheckNaviDevil() -> NaviDevil: boolean
```

### MEH_NextEventStart_Walk_C

The same, with a scene at the end.

`/Game/Blueprints/Map/Hit/Event/MEH_NextEventStart_Walk.MEH_NextEventStart_Walk_C`, a kind of `MapEventHit_Type_Walk_C`.

```lua
OnReady()
InitCheck()
```

### MEC_AREA_CHANGE_C

Leads to another area of the map.

`/Game/Blueprints/Map/Hit/Task/AreaChange/MEC_AREA_CHANGE.MEC_AREA_CHANGE_C`, a kind of `MEC_BaseTask_C`.

```lua
FinishFadeOut()
```

### MEC_MapWarpEffect_C

The effect of a warp.

`/Game/Blueprints/Map/Hit/Task/Effect/MEC_MapWarpEffect.MEC_MapWarpEffect_C`, a kind of `MEC_BaseTask_C`.

```lua
OnDestroyed(DestroyedActor: Actor)
```

### MEC_BaseTask_C

What the things that happen have in common.

`/Game/Blueprints/Map/Hit/Task/base/MEC_BaseTask.MEC_BaseTask_C`, a kind of `SceneComponent`.

```lua
CallTask()
```
