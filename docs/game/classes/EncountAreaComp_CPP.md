# Where in an area demons appear

`/Script/Project.EncountAreaComp_CPP`, a kind of `ActorComponent`.

The part of an area that looks for free places. [Who appears](../rules/map-demons.md).

| Function | What it does |
| --- | --- |
| [`CalcSpawnPointList_Box`](#calcspawnpointlist_box) | Lists places in a box. |
| [`CalcSpawnPointList_Spline`](#calcspawnpointlist_spline) | Lists places along a line. |
| [`CheckSpaceWhenSpawning`](#checkspacewhenspawning) | Tells whether a place is free. |
| [`ConvertDevilLevel`](#convertdevillevel) | Gives the level a demon has on the map, by the kind of game. |
| [`GetSpaceWhenSpawning`](#getspacewhenspawning) | Gives how much room it leaves. |
| [`SetNeedData`](#setneeddata) | Tells it how much room it must leave. |

### CalcSpawnPointList_Box

Lists places in a box.

```lua
CalcSpawnPointList_Box(BoxSize: Vector, Space: number, addPointActors: list of Actor, addPointOnly: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `BoxSize` | [Vector](../engine/values.md#vector) | how large it is |
| `Space` | number | how far apart the places are |
| `addPointActors` | list of Actor | actors that stand on further places |
| `addPointOnly` | boolean | true for only those |

**Called by** 1 function of the game's Blueprints, in `BP_EncountAreaBase`.

*Read in its code. From the game's own Blueprints that use it.*

### CalcSpawnPointList_Spline

Lists places along a line.

```lua
CalcSpawnPointList_Spline(splineComp: SplineComponent, spawnKeyList: list of integer, Space: number)
```

| Takes | Type | |
| --- | --- | --- |
| `splineComp` | SplineComponent | the line |
| `spawnKeyList` | list of integer | which of its points |
| `Space` | number | how far apart the places are |

**Called by** 1 function of the game's Blueprints, in `BP_EncountAreaBase`.

*From the game's own Blueprints that use it.*

### CheckSpaceWhenSpawning

Tells whether a place is free.

```lua
CheckSpaceWhenSpawning(spawnPos: Vector) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `spawnPos` | [Vector](../engine/values.md#vector) | the place |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_EncountAreaBase`.

*From the game's own Blueprints that use it.*

### ConvertDevilLevel

Gives the level a demon has on the map, by the kind of game.

```lua
ConvertDevilLevel(PrevLevel: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `PrevLevel` | integer | its own level |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_EncountAreaBase`.

*Read in its code. From the game's own Blueprints that use it.*

### GetSpaceWhenSpawning

Gives how much room it leaves.

```lua
GetSpaceWhenSpawning() -> number
```

**Gives** number

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### SetNeedData

Tells it how much room it must leave.

```lua
SetNeedData(SpaceWhenSpawning: number)
```

| Takes | Type | |
| --- | --- | --- |
| `SpaceWhenSpawning` | number | the room |

**Called by** 1 function of the game's Blueprints, in `BP_EncountAreaBase`.

*Read in its code. From the game's own Blueprints that use it.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `m_SpawnPointList` | list of [Transform](../engine/values.md#transform) | where demons can appear | `BP_EncountAreaBase` |
| `m_SpawnPointList_Prio` | list of [Transform](../engine/values.md#transform) | those that come first | `BP_EncountAreaBase` |
