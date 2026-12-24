# How the hair swings

`/Script/Project.KawaiiHairParameter`, a kind of `Object`.

The numbers for the Nahobino's hair.

| Function | What it does |
| --- | --- |
| [`KawaiiHairAddForceToAllBundle`](#kawaiihairaddforcetoallbundle) | Pushes all strands. |
| [`KawaiiHairInterpTo`](#kawaiihairinterpto) | Brings the numbers closer to others, a little each time. |

### KawaiiHairAddForceToAllBundle

Pushes all strands.

```lua
KawaiiHairAddForceToAllBundle(Param: RuntimeKawaiiHairParameter, AddForce: Vector) -> RuntimeKawaiiHairParameter
```

| Takes | Type | |
| --- | --- | --- |
| `Param` | [RuntimeKawaiiHairParameter](../structs.md#runtimekawaiihairparameter) | the numbers |
| `AddForce` | [Vector](../engine/values.md#vector) | the push |

**Gives** [RuntimeKawaiiHairParameter](../structs.md#runtimekawaiihairparameter)

**Called by** 1 function of the game's Blueprints, in `Pla603`.

*Read in its code. From the game's own Blueprints that use it.*

### KawaiiHairInterpTo

Brings the numbers closer to others, a little each time.

```lua
KawaiiHairInterpTo(Current: RuntimeKawaiiHairParameter, target: KawaiiHairBundleParameter, DeltaTime: number, InterpSpeed: number) -> Current: RuntimeKawaiiHairParameter
```

| Takes | Type | |
| --- | --- | --- |
| `Current` | [RuntimeKawaiiHairParameter](../structs.md#runtimekawaiihairparameter) | the numbers now |
| `target` | [KawaiiHairBundleParameter](../structs.md#kawaiihairbundleparameter) | the numbers to reach |
| `DeltaTime` | number | seconds since the last picture |
| `InterpSpeed` | number | how fast |

**Gives** `Current` ([RuntimeKawaiiHairParameter](../structs.md#runtimekawaiihairparameter))

**Called by** 1 function of the game's Blueprints, in `Pla603`.

*Read in its code. From the game's own Blueprints that use it.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `MovementSpeedThreshold_WalkRun` | number | from which speed on it takes the values for running and for dashing, in centimetres a second |  |
| `MovementSpeedThreshold_RunDash` | number | from which speed on it takes the values for running and for dashing, in centimetres a second |  |
| `ParameterInterpSpeed` | number | how fast it goes from one set of values to another |  |
| `JumpRiseForce` | [Vector](../engine/values.md#vector) | what pushes the hair while the player rises and falls in a jump |  |
| `JumpFallForce` | [Vector](../engine/values.md#vector) | what pushes the hair while the player rises and falls in a jump |  |
| `JumpForce_Stand` | [Vector](../engine/values.md#vector) | the push as they jump, by how fast they were |  |
| `JumpForceDecaySpeed_Stand` | number | how fast it fades |  |
| `JumpForce_Run` | [Vector](../engine/values.md#vector) | the push as they jump, by how fast they were |  |
| `JumpForceDecaySpeed_Run` | number | how fast it fades |  |
| `JumpForce_Dash` | [Vector](../engine/values.md#vector) | the push as they jump, by how fast they were |  |
| `JumpForceDecaySpeed_Dash` | number | how fast it fades |  |
| `LandingForce_Stand` | [Vector](../engine/values.md#vector) | the push as they land |  |
| `LandingForceDecaySpeed_Stand` | number | how fast it fades |  |
| `LandingForce_Run` | [Vector](../engine/values.md#vector) | the push as they land |  |
| `LandingForceDecaySpeed_Run` | number | how fast it fades |  |
| `LandingForce_Dash` | [Vector](../engine/values.md#vector) | the push as they land |  |
| `LandingForceDecaySpeed_Dash` | number | how fast it fades |  |
| `AttackForce` | [Vector](../engine/values.md#vector) | the push of a strike and how fast it fades |  |
| `AttackForceDecaySpeed` | number | the push of a strike and how fast it fades |  |
| `SlidingForceBase` | [Vector](../engine/values.md#vector) | the push while they slide, how much it swings, and in how many seconds |  |
| `SlidingForceAmplitude` | [Vector](../engine/values.md#vector) | the push while they slide, how much it swings, and in how many seconds |  |
| `SlidingForcePeriod` | number | the push while they slide, how much it swings, and in how many seconds |  |
| `Damping` | number | how much of the hair's swing is lost |  |
| `WorldDampingRotation` | number | how little it follows when they turn |  |
| `Stiffness` | number | how strongly it goes back to its shape |  |
| `Radius` | number | how thick a strand is, in centimetres |  |
| `LimitAngle` | number | how far it can bend, in degrees; 0 as far as it likes |  |
| `PerActionParameters` | map of [EKawaiiHairActionType](../enums.md#ekawaiihairactiontype) to [KawaiiHairBundleParameter](../structs.md#kawaiihairbundleparameter) | the values for each kind of movement |  |
