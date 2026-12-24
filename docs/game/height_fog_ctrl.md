# Fog and sunlight

`smtvv.height_fog_ctrl`, the game's `BPFL_HeightFogCtrl`, a Blueprint the game loads when it needs it.

Mixes and sets the fog and the sunlight of a map. A Blueprint. For a whole light at once see [`env_ctrl`](env_ctrl.md).

| Function | What it does |
| --- | --- |
| [`DirectionalLightParamStr`](#directionallightparamstr) | Writes a sunlight's values as text. A help for the makers. |
| [`HeightFogParamStr`](#heightfogparamstr) | Writes a fog's values as text. A help for the makers. |
| [`InterpDirectionalLightParameter`](#interpdirectionallightparameter) | Mixes two sunlights. |
| [`InterpHeightFogParameter`](#interpheightfogparameter) | Mixes two fogs. |
| [`OnBattleStart_HeightFogCtrl`](#onbattlestart_heightfogctrl) | Turns off the fogs of the map for a battle. |
| [`SetDirectionalLightParameterFromComponent`](#setdirectionallightparameterfromcomponent) | Reads the values out of a sunlight. |
| [`SetHeightFogFadeRate`](#setheightfogfaderate) | Sets how fast the fog changes from one place to the next: 1 is the usual, 1,000 at once. |
| [`SetHeightFogParameterFromComponent`](#setheightfogparameterfromcomponent) | Reads the values out of a fog. |

### DirectionalLightParamStr

Writes a sunlight's values as text. A help for the makers.

```lua
smtvv.height_fog_ctrl.DirectionalLightParamStr(InParam: ST_DirectionalLightParameter) -> InParam: ST_DirectionalLightParameter, OutStr: string
```

| Takes | Type | |
| --- | --- | --- |
| `InParam` | [ST_DirectionalLightParameter](structs.md#st_directionallightparameter) |  |

**Gives** `InParam` ([ST_DirectionalLightParameter](structs.md#st_directionallightparameter)), `OutStr` (string)

**Called by** 2 functions of the game's Blueprints, in `BP_FogCtrlHolder`, `BP_HeightFogCtrlBox`.

*From the game's own Blueprints that use it.*

### HeightFogParamStr

Writes a fog's values as text. A help for the makers.

```lua
smtvv.height_fog_ctrl.HeightFogParamStr(InParam: ST_HeightFogParameter) -> InParam: ST_HeightFogParameter, OutStr: string
```

| Takes | Type | |
| --- | --- | --- |
| `InParam` | [ST_HeightFogParameter](structs.md#st_heightfogparameter) |  |

**Gives** `InParam` ([ST_HeightFogParameter](structs.md#st_heightfogparameter)), `OutStr` (string)

**Called by** 2 functions of the game's Blueprints, in `BP_FogCtrlHolder`, `BP_HeightFogCtrlBox`.

*From the game's own Blueprints that use it.*

### InterpDirectionalLightParameter

Mixes two sunlights.

```lua
smtvv.height_fog_ctrl.InterpDirectionalLightParameter(Alpha: number, Src: ST_DirectionalLightParameter, Dst: ST_DirectionalLightParameter) -> Src: ST_DirectionalLightParameter, Dst: ST_DirectionalLightParameter, Result: ST_DirectionalLightParameter
```

| Takes | Type | |
| --- | --- | --- |
| `Alpha` | number | how much of the second, 0 to 1 |
| `Src` | [ST_DirectionalLightParameter](structs.md#st_directionallightparameter) | the first |
| `Dst` | [ST_DirectionalLightParameter](structs.md#st_directionallightparameter) | the second |

**Gives** `Src` ([ST_DirectionalLightParameter](structs.md#st_directionallightparameter)), `Dst` ([ST_DirectionalLightParameter](structs.md#st_directionallightparameter)), `Result` ([ST_DirectionalLightParameter](structs.md#st_directionallightparameter))

**Called by** 2 functions of the game's Blueprints, in `BP_HeightFogCtrlBox`, `BP_HeightFogCtrlSphere`.

*From the game's own Blueprints that use it.*

### InterpHeightFogParameter

Mixes two fogs.

```lua
smtvv.height_fog_ctrl.InterpHeightFogParameter(Alpha: number, Src: ST_HeightFogParameter, Dst: ST_HeightFogParameter) -> Src: ST_HeightFogParameter, Dst: ST_HeightFogParameter, Result: ST_HeightFogParameter
```

| Takes | Type | |
| --- | --- | --- |
| `Alpha` | number | how much of the second, 0 to 1 |
| `Src` | [ST_HeightFogParameter](structs.md#st_heightfogparameter) | the first |
| `Dst` | [ST_HeightFogParameter](structs.md#st_heightfogparameter) | the second |

**Gives** `Src` ([ST_HeightFogParameter](structs.md#st_heightfogparameter)), `Dst` ([ST_HeightFogParameter](structs.md#st_heightfogparameter)), `Result` ([ST_HeightFogParameter](structs.md#st_heightfogparameter))

**Called by** 2 functions of the game's Blueprints, in `BP_HeightFogCtrlBox`, `BP_HeightFogCtrlSphere`.

*From the game's own Blueprints that use it.*

### OnBattleStart_HeightFogCtrl

Turns off the fogs of the map for a battle.

```lua
smtvv.height_fog_ctrl.OnBattleStart_HeightFogCtrl()
```

**Called by** 1 function of the game's Blueprints, in `EncountActor_New`.

*From the game's own Blueprints that use it.*

### SetDirectionalLightParameterFromComponent

Reads the values out of a sunlight.

```lua
smtvv.height_fog_ctrl.SetDirectionalLightParameterFromComponent(Param: ST_DirectionalLightParameter, Component: DirectionalLightComponent) -> Param: ST_DirectionalLightParameter
```

| Takes | Type | |
| --- | --- | --- |
| `Param` | [ST_DirectionalLightParameter](structs.md#st_directionallightparameter) | the values so far |
| `Component` | DirectionalLightComponent | the light |

**Gives** `Param` ([ST_DirectionalLightParameter](structs.md#st_directionallightparameter))

**Called by** 2 functions of the game's Blueprints, in `BP_FogCtrlHolder`, `BP_HeightFogCtrlBox`.

*From the game's own Blueprints that use it.*

### SetHeightFogFadeRate

Sets how fast the fog changes from one place to the next: 1 is the usual, 1,000 at once.

```lua
smtvv.height_fog_ctrl.SetHeightFogFadeRate(InRate: number)
```

| Takes | Type | |
| --- | --- | --- |
| `InRate` | number | how fast |

**Called by** 3 functions of the game's Blueprints, in `MapSubLevelManager`, `MM_M064_EM2360`, `MapCommonCtrl`.

*From the game's own Blueprints that use it.*

### SetHeightFogParameterFromComponent

Reads the values out of a fog.

```lua
smtvv.height_fog_ctrl.SetHeightFogParameterFromComponent(Param: ST_HeightFogParameter, Component: ExponentialHeightFogComponent) -> Param: ST_HeightFogParameter
```

| Takes | Type | |
| --- | --- | --- |
| `Param` | [ST_HeightFogParameter](structs.md#st_heightfogparameter) | the values so far |
| `Component` | ExponentialHeightFogComponent | the fog |

**Gives** `Param` ([ST_HeightFogParameter](structs.md#st_heightfogparameter))

**Called by** 2 functions of the game's Blueprints, in `BP_FogCtrlHolder`, `BP_HeightFogCtrlBox`.

*From the game's own Blueprints that use it.*
