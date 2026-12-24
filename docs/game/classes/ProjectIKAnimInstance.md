# Feet on uneven ground

`/Script/Project.ProjectIKAnimInstance`, a kind of `AnimInstance`.

Bends the player figure's legs so that both feet stand on the ground.

| Function | What it does |
| --- | --- |
| [`ResetFootIK`](#resetfootik) | Lets the legs go back. |
| [`TickFootIK`](#tickfootik) | Works that out. |
| [`UpdateParameters`](#updateparameters) | Tells how the figure moves now. |

### ResetFootIK

Lets the legs go back.

```lua
ResetFootIK()
```

**Called by** 1 function of the game's Blueprints, in `PlayerBase`.

*From the game's own Blueprints that use it.*

### TickFootIK

Works that out.

```lua
TickFootIK(DeltaSeconds: number)
```

| Takes | Type | |
| --- | --- | --- |
| `DeltaSeconds` | number | seconds since the last picture |

**Called by** 3 functions of the game's Blueprints, in `PlayerBase`, `Pla601_PostAnimBP`, `Pla603_PostAnimBP`.

*Read in its code. From the game's own Blueprints that use it.*

### UpdateParameters

Tells how the figure moves now.

```lua
UpdateParameters(bInMoveOnGround: boolean, InCurrentSpeed: number, InMaxSpeedRun: number, InMaxSpeedDash: number)
```

| Takes | Type | |
| --- | --- | --- |
| `bInMoveOnGround` | boolean | whether it is on the ground |
| `InCurrentSpeed` | number | how fast it is |
| `InMaxSpeedRun` | number | its highest speed when it runs |
| `InMaxSpeedDash` | number | its highest speed when it dashes |

**Called by** 1 function of the game's Blueprints, in `PlayerBase`.

*Read in its code. From the game's own Blueprints that use it.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `bEnableFootIK` | boolean | whether the feet are set on the ground | `LV_E0432`, `Pla601_PostAnimBP`, `Pla603_PostAnimBP`, `PlayerBase` |
| `RootJoint` | name | the names of the bones and points it uses. A figure with other names has to set these |  |
| `PelvisJoint` | name | the names of the bones and points it uses. A figure with other names has to set these |  |
| `LeftFootIkJoint` | name | the names of the bones and points it uses. A figure with other names has to set these |  |
| `LeftFootGroundJoint` | name | the names of the bones and points it uses. A figure with other names has to set these |  |
| `LeftHeelJoint` | name | the names of the bones and points it uses. A figure with other names has to set these | `PlayerBase` |
| `LeftToeJoint` | name | the names of the bones and points it uses. A figure with other names has to set these | `PlayerBase` |
| `RightFootIkJoint` | name | the names of the bones and points it uses. A figure with other names has to set these |  |
| `RightFootGroundJoint` | name | the names of the bones and points it uses. A figure with other names has to set these |  |
| `RightHeelJoint` | name | the names of the bones and points it uses. A figure with other names has to set these | `PlayerBase` |
| `RightToeJoint` | name | the names of the bones and points it uses. A figure with other names has to set these | `PlayerBase` |
| `GroundingCorrectDistance` | number | how near to the ground a foot is moved onto it, in centimetres |  |
| `GroundingCheckHeight` | number | how near counts as on it |  |
| `TraceRangeUp` | number | from how high to how low it looks for the ground |  |
| `TraceRangeDown` | number | from how high to how low it looks for the ground |  |
| `StepHeightLimitMax` | number | how high a foot can be set at most, on flat and on steep ground |  |
| `StepHeightLimitMin` | number | how high a foot can be set at most, on flat and on steep ground |  |
| `CompHeightInterpSpeed_Down_Grounding` | number | how fast the body follows down and up, with the feet on the ground and without |  |
| `CompHeightInterpSpeed_Down` | number | how fast the body follows down and up, with the feet on the ground and without |  |
| `CompHeightInterpSpeed_Up_Grounding` | number | how fast the body follows down and up, with the feet on the ground and without |  |
| `CompHeightInterpSpeed_Up` | number | how fast the body follows down and up, with the feet on the ground and without |  |
| `FootHeightInterpSpeed` | number | how fast a foot follows |  |
| `FootInterpSpeed` | number | how fast a foot follows |  |
| `AnkleRotationInterpSpeed_Up` | number | how fast an ankle turns with the ground |  |
| `AnkleRotationInterpSpeed_Down` | number | how fast an ankle turns with the ground |  |
| `PelvisOffset` | [Vector](../engine/values.md#vector) | how far the hips and feet are moved now | `ProjectPlayerCameraManager` |
| `LeftFootOffset` | [Vector](../engine/values.md#vector) | how far the hips and feet are moved now |  |
| `RightFootOffset` | [Vector](../engine/values.md#vector) | how far the hips and feet are moved now |  |
| `LeftAnkleRotationOffset` | [Rotator](../engine/values.md#rotator) | how far the ankles are turned now |  |
| `RightAnkleRotationOffset` | [Rotator](../engine/values.md#rotator) | how far the ankles are turned now |  |
| `OnFootGrounding` | function | called when a foot comes down | `PlayerBase` |
| `FootEffectReTriggerSlipDistance` | number | how far a foot must slip, and how long it must wait, before its dust comes again |  |
| `FootEffectReTriggerInterval` | number | how far a foot must slip, and how long it must wait, before its dust comes again |  |
| `bUpdatedFootIK` | boolean | whether it was worked out in this frame | `MapCommonCtrl` |
