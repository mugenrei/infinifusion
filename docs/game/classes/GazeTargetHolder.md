# What the player's figure looks at

`/Script/Project.GazeTargetHolder`, a kind of `Object`.

A list of things worth a look. The figure turns its head to the nearest, unless one has priority.

| Function | What it does |
| --- | --- |
| [`AddPriorityGazeTarget`](#addprioritygazetarget) | Adds something that comes before all others. |
| [`FindGazeTargetFromPawn`](#findgazetargetfrompawn) | Finds what a figure looks at now. |
| [`RegisterGazeTarget`](#registergazetarget) | Adds something. |
| [`RemovePriorityGazeTarget`](#removeprioritygazetarget) | Takes that out. |
| [`UnregisterGazeTarget`](#unregistergazetarget) | Takes it out. |

### AddPriorityGazeTarget

Adds something that comes before all others.

```lua
AddPriorityGazeTarget(InTarget: SceneComponent)
```

| Takes | Type | |
| --- | --- | --- |
| `InTarget` | SceneComponent | what to look at |

**Called by** 116 functions of the game's Blueprints, among them `BP_TalkCtrl`, `BP_EventMissionBase`, `BP_EventMissionBase_HitAction`, `BP_EventScriptBase`.

*Read in its code. From the game's own Blueprints that use it.*

### FindGazeTargetFromPawn

Finds what a figure looks at now.

```lua
FindGazeTargetFromPawn(InPawn: CustomPawn, DistanceCoefficient: number) -> boolean, OutLocation: Vector
```

| Takes | Type | |
| --- | --- | --- |
| `InPawn` | CustomPawn | the figure |
| `DistanceCoefficient` | number | how much the distance counts against the direction |

**Gives** whether there is anything, and where

**Called by** 1 function of the game's Blueprints, in `PlayerBase`.

*Read in its code. From the game's own Blueprints that use it.*

### RegisterGazeTarget

Adds something.

```lua
RegisterGazeTarget(InTarget: Interface)
```

| Takes | Type | |
| --- | --- | --- |
| `InTarget` | Interface | what to look at |

**Called by** 299 functions of the game's Blueprints, among them `Npc631`, `BP_EventScriptBase`, `MM_M016_E0885`, `MM_M061_E0525`.

*Read in its code. From the game's own Blueprints that use it.*

### RemovePriorityGazeTarget

Takes that out.

```lua
RemovePriorityGazeTarget(InTarget: SceneComponent)
```

| Takes | Type | |
| --- | --- | --- |
| `InTarget` | SceneComponent | what to look at |

**Called by** 267 functions of the game's Blueprints, among them `BP_TalkCtrl`, `BP_EventMissionBase`, `BP_EventMissionBase_HitAction`, `BP_EventScriptBase`.

*Read in its code. From the game's own Blueprints that use it.*

### UnregisterGazeTarget

Takes it out.

```lua
UnregisterGazeTarget(InTarget: Interface)
```

| Takes | Type | |
| --- | --- | --- |
| `InTarget` | Interface | what to look at |

**Called by** 196 functions of the game's Blueprints, among them `CharaBaseLight`, `DevilBase`, `DevilBaseLight`, `Npc631`.

*Read in its code. From the game's own Blueprints that use it.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `GazeMaxDistance` | number | how far the player's head looks for something, in centimetres |  |
| `GazeWeight_TargetType` | number | how much counts what it is, how near it is and whether the camera sees it |  |
| `GazeWeight_Distance` | number | how much counts what it is, how near it is and whether the camera sees it |  |
| `GazeWeight_CameraDirection` | number | how much counts what it is, how near it is and whether the camera sees it |  |
| `GazeParams` | map of [EGazeTargetType](../enums.md#egazetargettype) to [GazeParameter](../structs.md#gazeparameter) | for each kind of thing how much it counts, up to where, and up to which angle |  |
| `GazeTargets` | list of Interface | what there is to look at now |  |
| `PriotiryGazeTargets` | list of SceneComponent | what comes before all others |  |
