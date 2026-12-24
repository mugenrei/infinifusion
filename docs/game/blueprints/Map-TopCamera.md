# Blueprints: Map / TopCamera

How to call or watch them is under [the game's classes](../classes.md).

### BP_MapTopCamera_C

The view from above that opens on the map. It also has the functions of [`MapTopCamera`](../classes/MapTopCamera.md).

`/Game/Blueprints/Map/TopCamera/BP_MapTopCamera.BP_MapTopCamera_C`, a kind of `MapTopCamera`.

```lua
Start()
ProcessInput(DeltaSeconds: number)
Deactivate()
ProcessInput_Height(DeltaSeconds: number)
ProcessInput_Horizontal(DeltaSeconds: number)
ProcessInput_Target(DeltaSeconds: number)
GetHorizontalSpeed() -> Speed: number
GetDefaultHeight() -> Height: number
GetHorizontalDistanceLimit() -> Limit: number
IsNorthUp() -> IsNorthUp: boolean
GetBlendTime() -> Seconds: number
GetBlendExp() -> BlendExp: number
Init Camera Param()
ApplyTransitionDebugParam()
GetDefaultFOVY() -> Height: number
OpenButtonHelp()
ProcessInputInconHelp()
UpdateButtonHelp(IconShowing: boolean)
ProcessInput_ActorHorizontal(DeltaSeconds: number, ForceUpdate: boolean)
TryTrace(PrevLocation: Vector, NextLocation: Vector) -> OutNext: Vector, CanMove: boolean
SetLOD()
SetFoliageLOD()
ResetLOD()
ResetFoliageLOD()
GetHeightDistanceMin() -> Height: number
GetStartHeight() -> Height: number
GetHorizontalDistanceModifier() -> Modifier: number
GetConsoleVariables()
ApplyConsoleVariables()
ResetConsoleVariables()
ApplyConsoleVariables_debug()
FieldVisibilityOnStart()
FieldVisibilityOnFinish()
```
