# Things in front of the camera become see-through

`/Script/Project.CameraDitherComponent`, a kind of `ActorComponent`.

Finds what stands between the camera and the player, and fades it. The Blueprint is `BP_CameraDitherComponent_C`.

| Function | What it does |
| --- | --- |
| [`CalculateHitLocation`](#calculatehitlocation) | Gives the place between camera and player it looks at. |
| [`FadeInMaskedMeshes`](#fadeinmaskedmeshes) | Brings back what is no longer in the way. |
| [`InitializeDitherState`](#initializeditherstate) | Takes over the player's option for it. |
| [`MaskExuldedFoliages`](#maskexuldedfoliages) | Fades the plants around the player. |
| [`MaskHitMeshes`](#maskhitmeshes) | Fades that. |
| [`ToggleDitherState`](#toggleditherstate) | The Blueprint switches it on or off. |
| [`TraceForMaskingObjects`](#traceformaskingobjects) | Finds what is in the way. |
| [`UnmaskMeshes`](#unmaskmeshes) | Brings back everything at once. |
| [`UpdateDitherFoliageActorList`](#updateditherfoliageactorlist) | Looks which plants there are. |

### CalculateHitLocation

Gives the place between camera and player it looks at.

```lua
CalculateHitLocation() -> HitLocation: Vector
```

**Gives** `HitLocation` ([Vector](../engine/values.md#vector))

**Called by** 2 functions of the game's Blueprints, in `BP_CameraDitherComponent`.

*Read in its code. From the game's own Blueprints that use it.*

### FadeInMaskedMeshes

Brings back what is no longer in the way.

```lua
FadeInMaskedMeshes(DeltaTime: number)
```

| Takes | Type | |
| --- | --- | --- |
| `DeltaTime` | number | seconds since the last picture |

**Called by** 1 function of the game's Blueprints, in `BP_CameraDitherComponent`.

*Read in its code. From the game's own Blueprints that use it.*

### InitializeDitherState

Takes over the player's option for it.

```lua
InitializeDitherState()
```

**Called by** 2 functions of the game's Blueprints, in `BPL_PlayerCamera`, `BP_CameraDitherComponent`.

*From the game's own Blueprints that use it.*

### MaskExuldedFoliages

Fades the plants around the player.

```lua
MaskExuldedFoliages()
```

**Called by** 1 function of the game's Blueprints, in `BP_CameraDitherComponent`.

*Read in its code. From the game's own Blueprints that use it.*

### MaskHitMeshes

Fades that.

```lua
MaskHitMeshes(HitResults: list of HitResult) -> HitResults: list of HitResult
```

| Takes | Type | |
| --- | --- | --- |
| `HitResults` | list of [HitResult](../engine/values.md#hitresult) | what was found |

**Gives** `HitResults` (list of [HitResult](../engine/values.md#hitresult))

**Called by** 1 function of the game's Blueprints, in `BP_CameraDitherComponent`.

*Read in its code. From the game's own Blueprints that use it.*

### ToggleDitherState

The Blueprint switches it on or off.

```lua
ToggleDitherState(NewDitherState: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `NewDitherState` | boolean | true for on |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### TraceForMaskingObjects

Finds what is in the way.

```lua
TraceForMaskingObjects() -> boolean, HitResults: list of HitResult
```

**Gives** whether anything is, and what

**Called by** 1 function of the game's Blueprints, in `BP_CameraDitherComponent`.

*Read in its code. From the game's own Blueprints that use it.*

### UnmaskMeshes

Brings back everything at once.

```lua
UnmaskMeshes()
```

**Called by** 1 function of the game's Blueprints, in `BP_CameraDitherComponent`.

*From the game's own Blueprints that use it.*

### UpdateDitherFoliageActorList

Looks which plants there are.

```lua
UpdateDitherFoliageActorList()
```

**Called by** 3 functions of the game's Blueprints, in `PlayerBase`, `Pla059`, `MapCommonCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `FoliageDitherDataClass` | class of FoliageDitherData | the class with the plants that never fade |  |
| `FoliageCompList` | list of FoliageInstancedStaticMeshComponent | the plants of the map |  |
| `MaskedMeshes` | list of [MaskedMeshStructure](../structs.md#maskedmeshstructure) | meshes between the camera and the player, whose material can fade | `BP_CameraDitherComponent` |
| `FadeMeshes` | list of [FadeInMeshStructure](../structs.md#fadeinmeshstructure) | those that are fading | `BP_CameraDitherComponent` |
| `CheckMasks` | list of [MaskedMeshStructure](../structs.md#maskedmeshstructure) | whether each of them is still in the way |  |
| `DitherChannel` | [ECollisionChannel](../engine/values.md#ecollisionchannel) | the kind of collision that counts as in the way |  |
| `FadeTime` | number | how long the fading takes, in seconds | `BP_CameraDitherComponent`, `BP_Console_CameraDither`, `BPL_CameraDither` |
| `CurveFloat` | CurveFloat | how it goes over that time |  |
| `m_CameraBoom` | SpringArmComponent | the player's camera arm, camera and collision | `BP_CameraDitherComponent` |
| `m_CameraComponent` | CameraComponent | the player's camera arm, camera and collision | `BP_CameraDitherComponent` |
| `m_CapsuleComponent` | CapsuleComponent | the player's camera arm, camera and collision | `BP_CameraDitherComponent` |
| `m_TraceHeightOffset` | number | how high above the player's feet the search ends, in centimetres | `BP_CameraDitherComponent`, `BP_Console_CameraDither`, `BPL_CameraDither` |
| `m_TraceHeight` | number | how high and wide it searches | `BP_CameraDitherComponent`, `BP_Console_CameraDither`, `BPL_CameraDither` |
| `m_TraceWidth` | number | how high and wide it searches | `BP_CameraDitherComponent`, `BP_Console_CameraDither`, `BPL_CameraDither` |
| `m_TraceChannel` | [ETraceTypeQuery](../engine/values.md#etracetypequery) | the kind of collision it searches for | `BP_CameraDitherComponent` |
| `m_TraceVisibility` | [EDrawDebugTrace](../engine/values.md#edrawdebugtrace) | whether the search is drawn, for tests | `BP_CameraDitherComponent`, `BP_Console_CameraDither`, `BPL_CameraDither` |
| `m_LineWidth` | number | how wide the hole is that lets the player be seen | `BP_CameraDitherComponent`, `BP_Console_CameraDither` |
| `m_FallOff` | number | how soft its edge is | `BP_CameraDitherComponent`, `BP_Console_CameraDither` |
| `m_StartTraceLoc` | [Vector](../engine/values.md#vector) | from where to where it searched last | `BP_CameraDitherComponent` |
| `m_EndTraceLoc` | [Vector](../engine/values.md#vector) | from where to where it searched last | `BP_CameraDitherComponent` |
| `m_TraceSize` | [Vector](../engine/values.md#vector) | the half size of the box it searches with | `BP_CameraDitherComponent` |
