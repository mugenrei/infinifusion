# The demons' figures

`smtvv.devil_asset_table`, the game's `BPL_DevilAssetTable`, a Blueprint the game loads when it needs it.

Which Blueprint is a demon's figure, and how much room it needs in battle. A Blueprint.

| Function | What it does |
| --- | --- |
| [`FindAssetData`](#findassetdata) | Gives a demon's row in the table. |
| [`GetDevilAssetClassData`](#getdevilassetclassdata) | Tells the class of a demon's figure on the map and in battle. |
| [`GetDevilAssetTableInstance`](#getdevilassettableinstance) | Gives the object that holds the table. |
| [`GetDevilPostData`](#getdevilpostdata) | Tells how much room a demon needs in battle: the squares it takes, and how tall it is. |

### FindAssetData

Gives a demon's row in the table.

```lua
smtvv.devil_asset_table.FindAssetData(EnemyID: integer) -> AssetData: DevilAssetTable_Raw
```

| Takes | Type | |
| --- | --- | --- |
| `EnemyID` | integer | the kind of demon, by its number |

**Gives** `AssetData` ([DevilAssetTable_Raw](structs.md#devilassettable_raw))

**Called by** 2 functions of the game's Blueprints, in `BPL_DevilAssetTable`.

*From the game's own Blueprints that use it.*

### GetDevilAssetClassData

Tells the class of a demon's figure on the map and in battle.

```lua
smtvv.devil_asset_table.GetDevilAssetClassData(EnemyID: integer) -> ClassAssetID: class of CustomPawn, PlayerBaseAssetID: class of CustomPawn
```

| Takes | Type | |
| --- | --- | --- |
| `EnemyID` | integer | the kind of demon, by its number |

**Gives** the class of the figure, and for the player's forms the one they walk with

```lua
local figure = smtvv.devil_asset_table.GetDevilAssetClassData(31)
```

In the game: `GetDevilAssetClassData(31)` gave `"/Game/Blueprints/Character/Devil/Dev501/Dev501.Dev501_C", nil` on the map and in a battle

**Called by** 43 functions of the game's Blueprints, among them `EnemyPlaceInField`, `BattleActionTask`, `BP_TalkCtrl`, `BP_CharaChanger_2DBase`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetDevilAssetTableInstance

Gives the object that holds the table.

```lua
smtvv.devil_asset_table.GetDevilAssetTableInstance() -> Instance: BPI_DevilAssetTableInstanceAccessor_C, isValid: boolean
```

**Gives** `Instance` (BPI_DevilAssetTableInstanceAccessor_C), `isValid` (boolean)

**Called by** 4 functions of the game's Blueprints, in `PlayerPlaceInField`, `BPL_DevilAssetTable`, `BPL_DevilDMAssetTable`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetDevilPostData

Tells how much room a demon needs in battle: the squares it takes, and how tall it is.

```lua
smtvv.devil_asset_table.GetDevilPostData(EnemyID: integer) -> PostData: ST_DevilPostData
```

| Takes | Type | |
| --- | --- | --- |
| `EnemyID` | integer | the kind of demon, by its number |

**Gives** `PostData` ([ST_DevilPostData](structs.md#st_devilpostdata))

In the game: `GetDevilPostData(31)` gave `{HorizontalMax = 6, PostChip = {0, 0, 0, 0, 0, 0, 184, 184, 184, 0, 0, 184, 184, 184, 0, 0, 184, 184, 184, 0, …` on the map and in a battle

**Called by** 3 functions of the game's Blueprints, in `BattleSkillActionBase`, `NkmPlaceInFieldActor`.

*From the game's own Blueprints that use it. Seen in the running game.*
