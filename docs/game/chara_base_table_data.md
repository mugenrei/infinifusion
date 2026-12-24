# Effects of ailments and falling

`smtvv.chara_base_table_data`, the game's `BPL_CharaBaseTableData`, a Blueprint the game loads when it needs it.

The tables of which effect, sound and colour a figure gets. A Blueprint.

| Function | What it does |
| --- | --- |
| [`BPL_GetBadStatusDecalSettings`](#bpl_getbadstatusdecalsettings) | Lists the marks an ailment leaves on the ground. |
| [`BPL_GetBadStatusNecessaries`](#bpl_getbadstatusnecessaries) | Tells which values of a figure's materials an ailment changes. |
| [`BPL_GetBadStatusParticleSetting`](#bpl_getbadstatusparticlesetting) | Gives the effect of an ailment for one moment. |
| [`BPL_GetBadStatusParticleSettings`](#bpl_getbadstatusparticlesettings) | Lists the effects of an ailment on a figure. |
| [`BPL_GetCharaAttachParticle`](#bpl_getcharaattachparticle) | Gives an effect that stays on a figure, by its name in the table. |
| [`BPL_GetDeadActionMaterial`](#bpl_getdeadactionmaterial) | Gives how the materials change in a way to fall. |
| [`BPL_GetDeadActionParticle`](#bpl_getdeadactionparticle) | Gives the effects and the sound of a way to fall. |
| [`BPL_GetDevilPerformanceData`](#bpl_getdevilperformancedata) | Gives the effects and sounds of something a demon does, such as appearing. |
| [`GetCharaBaseTableDataInstance`](#getcharabasetabledatainstance) | Gives the object that holds these tables. |

### BPL_GetBadStatusDecalSettings

Lists the marks an ailment leaves on the ground.

```lua
smtvv.chara_base_table_data.BPL_GetBadStatusDecalSettings(Kind: E_BAD_STATUS) -> DecalSettings: list of BadStatusDecal_T
```

| Takes | Type | |
| --- | --- | --- |
| `Kind` | [E_BAD_STATUS](enums.md#e_bad_status) | the ailment |

**Gives** `DecalSettings` (list of [BadStatusDecal_T](structs.md#badstatusdecal_t))

**Called by** 1 function of the game's Blueprints, in `CharaBadStatusBase`.

*From the game's own Blueprints that use it.*

### BPL_GetBadStatusNecessaries

Tells which values of a figure's materials an ailment changes.

```lua
smtvv.chara_base_table_data.BPL_GetBadStatusNecessaries(BadStatus: E_BAD_STATUS) -> Necessaries: BadStatusNecessaries_T
```

| Takes | Type | |
| --- | --- | --- |
| `BadStatus` | [E_BAD_STATUS](enums.md#e_bad_status) | the ailment |

**Gives** `Necessaries` ([BadStatusNecessaries_T](structs.md#badstatusnecessaries_t))

In the game: `BPL_GetBadStatusNecessaries("E_BAD_STATUS_DEAD")` gave `{BadStatus = "E_BAD_STATUS_DEAD", ScalarParamNames = {}, memo = ""}` on the map and in a battle

**Called by** 5 functions of the game's Blueprints, in `CharaBadStatusBase`, `CharaBase`, `DevilPerformanceComponent`, `DevilTentaclePerformanceComponent`.

*From the game's own Blueprints that use it. Seen in the running game.*

### BPL_GetBadStatusParticleSetting

Gives the effect of an ailment for one moment.

```lua
smtvv.chara_base_table_data.BPL_GetBadStatusParticleSetting(Kind: E_BAD_STATUS, Timing: E_CHARA_BAD_STATUS_APPEAR) -> ParticleSettings: BadStatusParticles_T
```

| Takes | Type | |
| --- | --- | --- |
| `Kind` | [E_BAD_STATUS](enums.md#e_bad_status) | the ailment |
| `Timing` | [E_CHARA_BAD_STATUS_APPEAR](enums.md#e_chara_bad_status_appear) | when: as it comes, while it lasts, as it goes |

**Gives** `ParticleSettings` ([BadStatusParticles_T](structs.md#badstatusparticles_t))

**Called by** 3 functions of the game's Blueprints, in `BattleSkillActionBase`, `BattleActionTaskFactory`.

*From the game's own Blueprints that use it.*

### BPL_GetBadStatusParticleSettings

Lists the effects of an ailment on a figure.

```lua
smtvv.chara_base_table_data.BPL_GetBadStatusParticleSettings(Kind: E_BAD_STATUS) -> ParticleSettings: list of BadStatusParticles_T
```

| Takes | Type | |
| --- | --- | --- |
| `Kind` | [E_BAD_STATUS](enums.md#e_bad_status) | the ailment |

**Gives** `ParticleSettings` (list of [BadStatusParticles_T](structs.md#badstatusparticles_t))

**Called by** 3 functions of the game's Blueprints, in `CharaBadStatusBase`, `Dev627_ChildBase`, `BPL_CharaBaseTableData`.

*From the game's own Blueprints that use it.*

### BPL_GetCharaAttachParticle

Gives an effect that stays on a figure, by its name in the table.

```lua
smtvv.chara_base_table_data.BPL_GetCharaAttachParticle(name: name) -> IsFound: boolean, Particle Sys: ParticleSystem
```

| Takes | Type | |
| --- | --- | --- |
| `name` | name | the name |

**Gives** `IsFound` (boolean), `Particle Sys` (ParticleSystem)

**Called by** 1 function of the game's Blueprints, in `CharaBase`.

*From the game's own Blueprints that use it.*

### BPL_GetDeadActionMaterial

Gives how the materials change in a way to fall.

```lua
smtvv.chara_base_table_data.BPL_GetDeadActionMaterial(DeadEffect: E_BTL_DEAD_EFFECT) -> ProgressCurve: CurveFloat, ParamAppplier: MaterialParameterApplier, IsValid: boolean
```

| Takes | Type | |
| --- | --- | --- |
| `DeadEffect` | [E_BTL_DEAD_EFFECT](enums.md#e_btl_dead_effect) | the way |

**Gives** `ProgressCurve` (CurveFloat), `ParamAppplier` (MaterialParameterApplier), `IsValid` (boolean)

**Called by** 1 function of the game's Blueprints, in `DevilPerformanceComponent`.

*From the game's own Blueprints that use it.*

### BPL_GetDeadActionParticle

Gives the effects and the sound of a way to fall.

```lua
smtvv.chara_base_table_data.BPL_GetDeadActionParticle(DeadEffect: E_BTL_DEAD_EFFECT) -> Particle: list of ParticleSystem, SE: SoundAtomCue, IsValid: boolean, SocketName: name
```

| Takes | Type | |
| --- | --- | --- |
| `DeadEffect` | [E_BTL_DEAD_EFFECT](enums.md#e_btl_dead_effect) | the way |

**Gives** `Particle` (list of ParticleSystem), `SE` (SoundAtomCue), `IsValid` (boolean), `SocketName` (name)

**Called by** 1 function of the game's Blueprints, in `DevilPerformanceComponent`.

*From the game's own Blueprints that use it.*

### BPL_GetDevilPerformanceData

Gives the effects and sounds of something a demon does, such as appearing.

```lua
smtvv.chara_base_table_data.BPL_GetDevilPerformanceData(PerformanceType: E_DEVIL_PERFORMANCE_TYPE) -> IsValid: boolean, Particle: list of ParticleSystem, SE: SoundAtomCue, SE_InstantEvent: SoundAtomCue, ParticleSocketName: name, Spawn Decal Material: MaterialInstance, Spawn Decal Size: Vector, Spawn Decal Material Anim Setting: list of MaterialAnimSetting_T, Spawn Decal Socket Name: name, SpawnDecalCastOnlyStaticMesh: boolean, Spawn Mesh Material Anim Setting: MaterialAnimSetting_T, MotionID: E_CHARA_MOTION_ID, MaterialParamApplier: MaterialParameterApplier
```

| Takes | Type | |
| --- | --- | --- |
| `PerformanceType` | [E_DEVIL_PERFORMANCE_TYPE](enums.md#e_devil_performance_type) | what it does |

**Gives** `IsValid` (boolean), `Particle` (list of ParticleSystem), `SE` (SoundAtomCue), `SE_InstantEvent` (SoundAtomCue), `ParticleSocketName` (name), `Spawn Decal Material` (MaterialInstance), `Spawn Decal Size` ([Vector](engine/values.md#vector)), `Spawn Decal Material Anim Setting` (list of [MaterialAnimSetting_T](structs.md#materialanimsetting_t)), `Spawn Decal Socket Name` (name), `SpawnDecalCastOnlyStaticMesh` (boolean), `Spawn Mesh Material Anim Setting` ([MaterialAnimSetting_T](structs.md#materialanimsetting_t)), `MotionID` ([E_CHARA_MOTION_ID](enums.md#e_chara_motion_id)), `MaterialParamApplier` (MaterialParameterApplier)

**Called by** 1 function of the game's Blueprints, in `DevilPerformanceComponent`.

*From the game's own Blueprints that use it.*

### GetCharaBaseTableDataInstance

Gives the object that holds these tables.

```lua
smtvv.chara_base_table_data.GetCharaBaseTableDataInstance() -> instance: BPI_CharaBaseTableInstanceAccessor_C, IsValid: boolean
```

**Gives** `instance` (BPI_CharaBaseTableInstanceAccessor_C), `IsValid` (boolean)

**Called by** 7 functions of the game's Blueprints, in `BPL_CharaBaseTableData`.

*From the game's own Blueprints that use it. Seen in the running game.*
