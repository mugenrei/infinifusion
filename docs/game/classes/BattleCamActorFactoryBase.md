# The battle's cameras

`/Script/Project.BattleCamActorFactoryBase`, a kind of `BattleActorComponentBase`.

Helpers of `BattleCamActorFactory_C`, which makes the cameras that travel through a skill.

| Function | What it does |
| --- | --- |
| [`CalcUnitSocketLocation_Native`](#calcunitsocketlocation_native) | Works out where a point of a fighter's skeleton is on the field. |
| [`IsRangeSkillCamera_Native`](#israngeskillcamera_native) | Tells by its name whether a camera is one for skills on several: names with `r_single` or `r_multi`, and all that do not begin with `sk_0`. |

### CalcUnitSocketLocation_Native

Works out where a point of a fighter's skeleton is on the field.

```lua
CalcUnitSocketLocation_Native(PartyTrans: Transform, LocalSocketLoc: Vector, RelativeLocZ: number) -> PartyTrans: Transform, LocalSocketLoc: Vector, OutRoot: Vector, OutSocketLoc: Vector
```

| Takes | Type | |
| --- | --- | --- |
| `PartyTrans` | [Transform](../engine/values.md#transform) | where the fighter stands |
| `LocalSocketLoc` | [Vector](../engine/values.md#vector) | the point, seen from the fighter |
| `RelativeLocZ` | number | how much higher |

**Gives** `PartyTrans` ([Transform](../engine/values.md#transform)), `LocalSocketLoc` ([Vector](../engine/values.md#vector)), `OutRoot` ([Vector](../engine/values.md#vector)), `OutSocketLoc` ([Vector](../engine/values.md#vector))

**Called by** 1 function of the game's Blueprints, in `BattleCamActorFactory`.

*Read in its code. From the game's own Blueprints that use it.*

### IsRangeSkillCamera_Native

Tells by its name whether a camera is one for skills on several: names with `r_single` or `r_multi`, and all that do not begin with `sk_0`.

```lua
IsRangeSkillCamera_Native(CameraName: string) -> boolean, CameraName: string
```

| Takes | Type | |
| --- | --- | --- |
| `CameraName` | string | the camera's name |

**Gives** boolean, `CameraName` (string)

**Called by** 1 function of the game's Blueprints, in `BattleCamActorFactory`.

*Read in its code. From the game's own Blueprints that use it.*
