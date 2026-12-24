# Blueprints: Common / AssetTable

Which files belong to which figure.

How to call or watch them is under [the game's classes](../classes.md).

### BPI_CharaBaseTable_C

Answered by `ProjectGameInstance`.

`/Game/Blueprints/Common/AssetTable/BPI_CharaBaseTable.BPI_CharaBaseTable_C`, a kind of `Interface`.

```lua
BI_SetCharaTable(CharaTable: Object)
BI_GetCharaTable() -> instance: Object
```

### BPI_CharaBaseTableInstanceAccessor_C

Answered by `CharaBaseTableInstance`.

`/Game/Blueprints/Common/AssetTable/BPI_CharaBaseTableInstanceAccessor.BPI_CharaBaseTableInstanceAccessor_C`, a kind of `Interface`.

```lua
BI_GetBadStatusSecessariesData(Status: E_BAD_STATUS, OutRef: list of BadStatusNecessaries_T) -> OutRef: list of BadStatusNecessaries_T, Valid: boolean
BI_GetBadStatusParticleData(Status: E_BAD_STATUS, OutRef: list of BadStatusParticles_T) -> OutRef: list of BadStatusParticles_T, NoUse: boolean
BI_GetDeadActionParticleData(DeadEffect: E_BTL_DEAD_EFFECT, OutRef: DeadActionParticles_T) -> OutRef: DeadActionParticles_T, Valid: boolean
BI_GetDevilPerformanceData(Performance: E_DEVIL_PERFORMANCE_TYPE, OutRef: DevilPerformance_T) -> OutRef: DevilPerformance_T, Valid: boolean
BI_GetCharaAttachParticle() -> CharaAttachParticle: map of name to CharaAttachParticle_T
BI_GetBadStatusDecalData(Status: E_BAD_STATUS, OutRef: list of BadStatusDecal_T) -> OutRef: list of BadStatusDecal_T, NoUse: boolean
```

### BPI_DevilAssetTable_C

Answered by `ProjectGameInstance`.

`/Game/Blueprints/Common/AssetTable/BPI_DevilAssetTable.BPI_DevilAssetTable_C`, a kind of `Interface`.

```lua
BI_SetDevilAssetTable(CharaTable: Object)
BI_GetDevilAssetTable() -> instance: Object
```

### BPI_DevilAssetTableInstanceAccessor_C

Answered by `DevilAssetTableInstance`.

`/Game/Blueprints/Common/AssetTable/BPI_DevilAssetTableInstanceAccessor.BPI_DevilAssetTableInstanceAccessor_C`, a kind of `Interface`.

```lua
BI_GetDevilAsset(DevilAssetID: integer) -> AssetData: DevilAssetTable_Raw, IsValid: boolean
BI_GetDevilAssetMapValue() -> Value: list of DevilAssetTable_Raw
```

### CharaBaseTableInstance_C

The effects all figures share: ailments, death, appearing.

`/Game/Blueprints/Common/AssetTable/CharaBaseTableInstance.CharaBaseTableInstance_C`, a kind of `Actor`.

```lua
Load_BadStatusNecessaries()
Load_BadStatusParticle()
Load_CharaAttachParticle()
Load_DeadActionParticle()
Load_DevilPerformance()
Get_BadStatusNecessaries() -> BadStatusNecessaries: map of name to BadStatusNecessaries_T
Get_BadStatusParticle() -> BadStatusParticles: map of name to BadStatusParticles_T
Get_CharaAttachParticle() -> CharaAttachParticle: map of name to CharaAttachParticle_T
Get_DeadActionParticle() -> DeadActionParticle: map of name to DeadActionParticles_T
Get_DevilPerformance() -> DevilPerformance: map of name to DevilPerformance_T
Get_BadStatusNecessaries_List() -> List: map of E_BAD_STATUS to BadStatusNecessaries_Array
Get_BadStatusParticle_List() -> List: map of E_BAD_STATUS to BadStatusParticles_Array
Get_DeadActionParticle_List() -> List: map of E_BTL_DEAD_EFFECT to DeadActionParticles_T
Get_DevilPerformance_List() -> List: map of E_DEVIL_PERFORMANCE_TYPE to DevilPerformance_T
Get_BadStatusParticle_Data(Status: E_BAD_STATUS, OutRef: list of BadStatusParticles_T) -> OutRef: list of BadStatusParticles_T
Get_BadStatusNecessaries_Data(Status: E_BAD_STATUS, OutRef: list of BadStatusNecessaries_T) -> OutRef: list of BadStatusNecessaries_T, Valid: boolean
Get_DeadActionParticle_Data(DeadEffect: E_BTL_DEAD_EFFECT, DeadAction: DeadActionParticles_T) -> DeadAction: DeadActionParticles_T, Valid: boolean
Get_DevilPerformance_Data(NewParam: E_DEVIL_PERFORMANCE_TYPE, DevilPerformance: DevilPerformance_T) -> DevilPerformance: DevilPerformance_T, Valid: boolean
Load_BadStatusDecal()
Get_BadStatusDecal_List() -> List: map of E_BAD_STATUS to BadStatusDecal_Array
Get_BadStatusDecal_Data(Status: E_BAD_STATUS, OutRef: list of BadStatusDecal_T) -> OutRef: list of BadStatusDecal_T
```

### DevilAssetTableInstance_C

The figure of each demon.

`/Game/Blueprints/Common/AssetTable/DevilAssetTableInstance.DevilAssetTableInstance_C`, a kind of `Actor`.

```lua
Load_DevilAsset()
Get_DevilAssetRaw(DevilAssetID: integer) -> AssetData: DevilAssetTable_Raw, IsValid: boolean
```
