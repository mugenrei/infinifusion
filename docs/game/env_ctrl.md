# Light and air of the maps

`smtvv.env_ctrl`, the game's `BPL_EnvCtrl`, a Blueprint the game loads when it needs it.

Sets the light, the fog and the colours of Da'at from the game's tables. A light is a row of the table, in the order of [`DaathTypeList`](enums.md#daathtypelist): 0 the usual one, 1 to 3 red, 4 black, 5 white, 6 blue, 7 gold, 8 stopped time. A Blueprint.

| Function | What it does |
| --- | --- |
| [`BeginBattleEnvCtrl`](#beginbattleenvctrl) | Sets the world's materials to battle. |
| [`EndBattleEnvCtrl`](#endbattleenvctrl) | Sets the world's materials back from battle. |
| [`GetDaathEnvCtrl`](#getdaathenvctrl) | Gives one of the game's lights of Da'at by its name in the table. |
| [`GetDaathEnvCtrl_Index`](#getdaathenvctrl_index) | Gives one of the game's lights of Da'at: colours and strengths of sun, sky and fog. |
| [`GetMapBEffectParam_Index`](#getmapbeffectparam_index) | Gives the colours of dust, leaves and other effects for a light. |
| [`SetDaathEnvCtrl`](#setdaathenvctrl) | Sets the light of Da'at to one of the game's, by its name in the table. |
| [`SetDaathEnvCtrl_Base`](#setdaathenvctrl_base) | Sets the light of Da'at to values of your own, in the form `GetDaathEnvCtrl_Index` gives them. |
| [`SetDaathEnvCtrl_Start`](#setdaathenvctrl_start) | Sets the light of Da'at to one of the game's. |
| [`SetDushEnvCtrl_Base`](#setdushenvctrl_base) | Sets the dust in the air. |
| [`SetMagatsukaEnvCtrl_Base`](#setmagatsukaenvctrl_base) | Sets how strongly the picture changes near an Abscess. |
| [`SetMagatukaEnvCtrl_Base`](#setmagatukaenvctrl_base) | Sets the air around an Abscess. |
| [`SetSpecialEnvCtrl_Base`](#setspecialenvctrl_base) | Sets the air of a special place. |
| [`SetWarplEnvCtrl_Base`](#setwarplenvctrl_base) | Sets how strongly the picture changes while the player is moved to another place. |

### BeginBattleEnvCtrl

Sets the world's materials to battle.

```lua
smtvv.env_ctrl.BeginBattleEnvCtrl()
```

**Called by** 1 function of the game's Blueprints, in `EncountActor_New`.

*From the game's own Blueprints that use it.*

### EndBattleEnvCtrl

Sets the world's materials back from battle.

```lua
smtvv.env_ctrl.EndBattleEnvCtrl()
```

**Called by** 1 function of the game's Blueprints, in `EncountActor_New`.

*From the game's own Blueprints that use it.*

### GetDaathEnvCtrl

Gives one of the game's lights of Da'at by its name in the table.

```lua
smtvv.env_ctrl.GetDaathEnvCtrl(RowName: name) -> LightParam: ST_LightParam
```

| Takes | Type | |
| --- | --- | --- |
| `RowName` | name | the name |

**Gives** `LightParam` ([ST_LightParam](structs.md#st_lightparam))

In the game: `GetDaathEnvCtrl("test")` gave `{AtomFog_Color = {A = 1, B = 0.48515, G = 1, R = 0.2}, DL_Color = {A = 1, B = 0.533276, G = 0.760525, R = 1}, …` on the map and in a battle

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetDaathEnvCtrl_Index

Gives one of the game's lights of Da'at: colours and strengths of sun, sky and fog.

```lua
smtvv.env_ctrl.GetDaathEnvCtrl_Index(Index: integer) -> LightParam: ST_LightParam
```

| Takes | Type | |
| --- | --- | --- |
| `Index` | integer | the row |

**Gives** `LightParam` ([ST_LightParam](structs.md#st_lightparam))

In the game: `GetDaathEnvCtrl_Index(1)` gave `{AtomFog_Color = {A = 255, B = 0, G = 0, R = 1}, DL_Color = {A = 255, B = 0.244792, G = 0.370661, R = 1}, …` on the map and in a battle

**Called by** 4 functions of the game's Blueprints, in `BPL_MapCommon`, `MapCommonCtrl`, `BPL_EnvCtrl`, `BP_EnvChange`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetMapBEffectParam_Index

Gives the colours of dust, leaves and other effects for a light.

```lua
smtvv.env_ctrl.GetMapBEffectParam_Index(Index: integer) -> EffectParam: ST_MapB_EffectParam
```

| Takes | Type | |
| --- | --- | --- |
| `Index` | integer | the row |

**Gives** `EffectParam` ([ST_MapB_EffectParam](structs.md#st_mapb_effectparam))

In the game: `GetMapBEffectParam_Index(1)` gave `{EFF_Color = {A = 1, B = 1, G = 1, R = 1}, EFF_Dust_Color = {A = 1, B = 1, G = 1, R = 1}, …` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `BPL_MapCommon`, `BP_MapBEffectParamControl`.

*From the game's own Blueprints that use it. Seen in the running game.*

### SetDaathEnvCtrl

Sets the light of Da'at to one of the game's, by its name in the table.

```lua
smtvv.env_ctrl.SetDaathEnvCtrl(RowName: name)
```

| Takes | Type | |
| --- | --- | --- |
| `RowName` | name | the name |

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### SetDaathEnvCtrl_Base

Sets the light of Da'at to values of your own, in the form `GetDaathEnvCtrl_Index` gives them.

```lua
smtvv.env_ctrl.SetDaathEnvCtrl_Base(ST_LightParam: ST_LightParam)
```

| Takes | Type | |
| --- | --- | --- |
| `ST_LightParam` | [ST_LightParam](structs.md#st_lightparam) | the values |

```lua
local light = smtvv.env_ctrl.GetDaathEnvCtrl_Index(0)
light.DL_Color = {R = 1, G = 0.4, B = 0.4, A = 1}
smtvv.env_ctrl.SetDaathEnvCtrl_Base(light)
```

**Called by** 4 functions of the game's Blueprints, in `MapCommonCtrl`, `BPL_EnvCtrl`, `BP_EnvChange`.

*From the game's own Blueprints that use it.*

### SetDaathEnvCtrl_Start

Sets the light of Da'at to one of the game's.

```lua
smtvv.env_ctrl.SetDaathEnvCtrl_Start(NowDaathLightType: DaathTypeList)
```

| Takes | Type | |
| --- | --- | --- |
| `NowDaathLightType` | [DaathTypeList](enums.md#daathtypelist) | the row, such as `"Red1"`; see [`DaathTypeList`](enums.md#daathtypelist) |

**Called by** 5 functions of the game's Blueprints, among them `LV_m060_Persistent`, `LV_m061_Persistent`, `LV_m062_Persistent`, `LV_m063_Persistent`.

*From the game's own Blueprints that use it.*

### SetDushEnvCtrl_Base

Sets the dust in the air.

```lua
smtvv.env_ctrl.SetDushEnvCtrl_Base(Intensity: number, startOffset: number)
```

| Takes | Type | |
| --- | --- | --- |
| `Intensity` | number | how strong |
| `startOffset` | number | how far away it starts |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### SetMagatsukaEnvCtrl_Base

Sets how strongly the picture changes near an Abscess.

```lua
smtvv.env_ctrl.SetMagatsukaEnvCtrl_Base(weight: number)
```

| Takes | Type | |
| --- | --- | --- |
| `weight` | number | 0 to 1 |

**Called by** 4 functions of the game's Blueprints, in `EndOfBattle`, `EncountActor_New`, `BP_MagatsukaFoundEffect`.

*From the game's own Blueprints that use it.*

### SetMagatukaEnvCtrl_Base

Sets the air around an Abscess.

```lua
smtvv.env_ctrl.SetMagatukaEnvCtrl_Base(Intensity: number, startOffset: number, misc: LinearColor)
```

| Takes | Type | |
| --- | --- | --- |
| `Intensity` | number | how strong |
| `startOffset` | number | how far away it starts |
| `misc` | [LinearColor](engine/values.md#linearcolor) |  |

**Called by** 1 function of the game's Blueprints, in `MapCommonCtrl`.

*From the game's own Blueprints that use it.*

### SetSpecialEnvCtrl_Base

Sets the air of a special place.

```lua
smtvv.env_ctrl.SetSpecialEnvCtrl_Base(Intensity: number, startOffset: number, Misc: LinearColor)
```

| Takes | Type | |
| --- | --- | --- |
| `Intensity` | number | how strong |
| `startOffset` | number | how far away it starts |
| `Misc` | [LinearColor](engine/values.md#linearcolor) |  |

**Called by** 1 function of the game's Blueprints, in `MapCommonCtrl`.

*From the game's own Blueprints that use it.*

### SetWarplEnvCtrl_Base

Sets how strongly the picture changes while the player is moved to another place.

```lua
smtvv.env_ctrl.SetWarplEnvCtrl_Base(weight: number)
```

| Takes | Type | |
| --- | --- | --- |
| `weight` | number | 0 to 1 |

**Called by** 1 function of the game's Blueprints, in `BP_MapWarpEffect`.

*From the game's own Blueprints that use it.*
