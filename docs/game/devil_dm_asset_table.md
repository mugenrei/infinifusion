# Figures that break

`smtvv.devil_dm_asset_table`, the game's `BPL_DevilDMAssetTable`, a Blueprint the game loads when it needs it.

Some demons break into pieces when they fall. A Blueprint.

| Function | What it does |
| --- | --- |
| [`FindMDAsset`](#findmdasset) | Gives the mesh a demon breaks into. |
| [`GetDevilDMAssetID`](#getdevildmassetid) | Gives the mesh a demon breaks into, and whether it has one. |

### FindMDAsset

Gives the mesh a demon breaks into.

```lua
smtvv.devil_dm_asset_table.FindMDAsset(EnemyID: integer) -> AssetData: DestructibleMesh
```

| Takes | Type | |
| --- | --- | --- |
| `EnemyID` | integer | the kind of demon, by its number |

**Gives** `AssetData` (DestructibleMesh)

**Called by** 1 function of the game's Blueprints, in `BPL_DevilDMAssetTable`.

*From the game's own Blueprints that use it.*

### GetDevilDMAssetID

Gives the mesh a demon breaks into, and whether it has one.

```lua
smtvv.devil_dm_asset_table.GetDevilDMAssetID(DevilID: integer) -> DM: DestructibleMesh, isValid: boolean
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |

**Gives** `DM` (DestructibleMesh), `isValid` (boolean)

In the game: `GetDevilDMAssetID(31)` gave `"/Game/Blueprints/Character/Devil/Dev501/DM_dev501.DM_dev501", true` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `DevilPerformanceComponent`.

*From the game's own Blueprints that use it. Seen in the running game.*
