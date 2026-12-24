# The look of the battle's picture

`/Script/Project.BattlePostProcessVolume`, a kind of `PostProcessVolume`.

Unreal's volume for effects on the whole picture, with a few functions so that a Blueprint can change the brightness. The game uses them for the quiz.

| Function | What it does |
| --- | --- |
| [`GetCurrentActiveExposureCompensation`](#getcurrentactiveexposurecompensation) | Tells the brightness at a place: that of the most important volume in use there. |
| [`GetExposureCompensation`](#getexposurecompensation) | Tells the volume's brightness, and whether it is in use. |
| [`RemoveBlendable`](#removeblendable) | Takes a material off the picture. |
| [`SetExposureCompensation`](#setexposurecompensation) | Sets how bright the picture is made. |

### GetCurrentActiveExposureCompensation

Tells the brightness at a place: that of the most important volume in use there.

```lua
GetCurrentActiveExposureCompensation(PostProcessVolumes: list of PostProcessVolume, ViewLocation: Vector) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `PostProcessVolumes` | list of PostProcessVolume | the volumes to look at |
| `ViewLocation` | [Vector](../engine/values.md#vector) | the place |

**Gives** number

**Called by** 1 function of the game's Blueprints, in `BattlePostProcessCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetExposureCompensation

Tells the volume's brightness, and whether it is in use.

```lua
GetExposureCompensation() -> OutIsOverride: boolean, OutExposureCompensation: number
```

**Gives** `OutIsOverride` (boolean), `OutExposureCompensation` (number)

**Called by** 1 function of the game's Blueprints, in `BattlePostProcessCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### RemoveBlendable

Takes a material off the picture.

```lua
RemoveBlendable(InBlendableObject: Interface)
```

| Takes | Type | |
| --- | --- | --- |
| `InBlendableObject` | Interface | the material |

**Called by** 1 function of the game's Blueprints, in `BattlePostProcessCtrl`.

*From the game's own Blueprints that use it.*

### SetExposureCompensation

Sets how bright the picture is made.

```lua
SetExposureCompensation(IsOverride: boolean, ExposureCompensation: number)
```

| Takes | Type | |
| --- | --- | --- |
| `IsOverride` | boolean | false gives the brightness back to the map |
| `ExposureCompensation` | number | the steps brighter, or darker below 0 |

**Called by** 2 functions of the game's Blueprints, in `BattlePostProcessCtrl`.

*Read in its code. From the game's own Blueprints that use it.*
