# Demon navigators and what they find

`smtvv.navi_devil_data`, the game's `BPL_NaviDevilData`.

The tables of the demon navigators and of the hidden places they lead to.

| Function | What it does |
| --- | --- |
| [`ConvertNaviDevilGimmickActors`](#convertnavidevilgimmickactors) | Sorts the hidden places of a map by their kind. |
| [`GetNaviDevilData`](#getnavidevildata) | Gives the data of a demon navigator. |
| [`GetNaviDevilData_FromDevilID`](#getnavidevildata_fromdevilid) | Gives the data of the demon navigator of a kind of demon. All 0 when it is none. |
| [`GetNaviDevilData_FromEnum`](#getnavidevildata_fromenum) | Gives the data of a demon navigator: its kind of demon, the kind of places it finds, the event flag it needs, its extra chance of items. |
| [`GetNaviDevilDataMax`](#getnavidevildatamax) | Tells how many demon navigators the table has, with an empty one at 0: 26. |
| [`GetNaviDevilGimmickData`](#getnavidevilgimmickdata) | Gives the data of a hidden place: what is found there, and which battle may wait. |
| [`GetNaviDevilGimmickData_FromID`](#getnavidevilgimmickdata_fromid) | Gives the data of a hidden place on a map, and its row in the table. |
| [`GetNaviDevilGimmickDataMax`](#getnavidevilgimmickdatamax) | Tells how many hidden places the table has: 2,087. |
| [`GetNaviDevilGimmickUniqueSaveID`](#getnavidevilgimmickuniquesaveid) | Tells the number under which the save remembers a hidden place, or -1 when it comes back. |

### ConvertNaviDevilGimmickActors

Sorts the hidden places of a map by their kind.

```lua
smtvv.navi_devil_data.ConvertNaviDevilGimmickActors(pActorList: list of Actor, categoryList: list of integer) -> Out: list of NaviDevilGimmickActors
```

| Takes | Type | |
| --- | --- | --- |
| `pActorList` | list of Actor | the places |
| `categoryList` | list of integer | the kind of each |

**Gives** `Out` (list of [NaviDevilGimmickActors](structs.md#navidevilgimmickactors))

**Called by** 1 function of the game's Blueprints, in `BP_NaviDevilCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetNaviDevilData

Gives the data of a demon navigator.

```lua
smtvv.navi_devil_data.GetNaviDevilData(Index: integer) -> NaviDevilData
```

| Takes | Type | |
| --- | --- | --- |
| `Index` | integer | its number, 1 to 25 |

**Gives** [NaviDevilData](structs.md#navidevildata)

In the game: `GetNaviDevilData(1)` gave `{m_AddItemRate = 10, m_DevilID = 59, m_ExcavateType = 2, m_OpenFlag = 553}` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_MapDebug_OpenNaviNPC`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetNaviDevilData_FromDevilID

Gives the data of the demon navigator of a kind of demon. All 0 when it is none.

```lua
smtvv.navi_devil_data.GetNaviDevilData_FromDevilID(DevilID: integer) -> NaviDevilData
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |

**Gives** [NaviDevilData](structs.md#navidevildata)

In the game: `GetNaviDevilData_FromDevilID(31)` gave `{m_AddItemRate = 0, m_DevilID = 0, m_ExcavateType = 0, m_OpenFlag = 0}` on the map and in a battle

**Called by** 4 functions of the game's Blueprints, in `BP_MapDebugManualWarpActor`, `BP_NaviDevilGimmick_IgnorePause`, `BP_EventNaviDevil`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetNaviDevilData_FromEnum

Gives the data of a demon navigator: its kind of demon, the kind of places it finds, the event flag it needs, its extra chance of items.

```lua
smtvv.navi_devil_data.GetNaviDevilData_FromEnum(devilEnum: E_NAVI_DEVIL) -> NaviDevilData
```

| Takes | Type | |
| --- | --- | --- |
| `devilEnum` | [E_NAVI_DEVIL](enums.md#e_navi_devil) | which one, such as `"E_NAVI_DEVIL_DEV059_PIXIE"` |

**Gives** [NaviDevilData](structs.md#navidevildata)

In the game: `GetNaviDevilData_FromEnum("E_NAVI_DEVIL_DEV059_PIXIE")` gave `{m_AddItemRate = 10, m_DevilID = 59, m_ExcavateType = 2, m_OpenFlag = 553}` on the map and in a battle

**Called by** 34 functions of the game's Blueprints, among them `BP_EventNaviDevil023_Ithunn`, `BP_EventNaviDevil035_FionnMaccumhaill`, `BP_EventNaviDevil038_Amanozako`, `BP_EventNaviDevil044_Agathion`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetNaviDevilDataMax

Tells how many demon navigators the table has, with an empty one at 0: 26.

```lua
smtvv.navi_devil_data.GetNaviDevilDataMax() -> integer
```

**Gives** integer

In the game: `GetNaviDevilDataMax()` gave `26` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_MapDebug_OpenNaviNPC`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetNaviDevilGimmickData

Gives the data of a hidden place: what is found there, and which battle may wait.

```lua
smtvv.navi_devil_data.GetNaviDevilGimmickData(Index: integer) -> NaviDevilGimmickData
```

| Takes | Type | |
| --- | --- | --- |
| `Index` | integer | the place's row in the table, from 0 |

**Gives** [NaviDevilGimmickData](structs.md#navidevilgimmickdata)

In the game: `GetNaviDevilGimmickData(1)` gave `{m_ChainEncountPackIndex = 402, m_ChainEncountRate = 25, m_EncountOnFlag = 0, m_EncountPackIndex = 402, …` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `WB_MapDebug_NaviUniqueSaveView`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetNaviDevilGimmickData_FromID

Gives the data of a hidden place on a map, and its row in the table.

```lua
smtvv.navi_devil_data.GetNaviDevilGimmickData_FromID(mapId: integer, Index: integer, excavateType: integer, nowNavi: integer) -> NaviDevilGimmickData, tableIndex: integer
```

| Takes | Type | |
| --- | --- | --- |
| `mapId` | integer | the map's number, such as 60 (Minato) or 61 |
| `Index` | integer | the place's number on that map |
| `excavateType` | integer | the kind of place |
| `nowNavi` | integer | the demon navigator that is there |

**Gives** [NaviDevilGimmickData](structs.md#navidevilgimmickdata), `tableIndex` (integer)

In the game: `GetNaviDevilGimmickData_FromID(60, 1, 1, 1)` gave `{m_ChainEncountPackIndex = 701, m_ChainEncountRate = 25, m_EncountOnFlag = 0, m_EncountPackIndex = 701, …` on the map and in a battle

**Called by** 3 functions of the game's Blueprints, in `BP_MapDebugManualWarpActor`, `BP_NaviDevilGimmick_IgnorePause`, `BP_EventNaviDevil`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetNaviDevilGimmickDataMax

Tells how many hidden places the table has: 2,087.

```lua
smtvv.navi_devil_data.GetNaviDevilGimmickDataMax() -> integer
```

**Gives** integer

In the game: `GetNaviDevilGimmickDataMax()` gave `2087` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `WB_MapDebug_NaviUniqueSaveView`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetNaviDevilGimmickUniqueSaveID

Tells the number under which the save remembers a hidden place, or -1 when it comes back.

```lua
smtvv.navi_devil_data.GetNaviDevilGimmickUniqueSaveID(tableIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `tableIndex` | integer | the place's row in the table, from 0 |

**Gives** integer

In the game: `GetNaviDevilGimmickUniqueSaveID(1)` gave `-1` on the map and in a battle

**Called by** 4 functions of the game's Blueprints, in `WB_MapDebug_NaviUniqueSaveView`, `BP_MapDebugManualWarpActor`, `BP_NaviDevilGimmick_IgnorePause`, `BP_EventNaviDevil`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*
