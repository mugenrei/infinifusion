# Where the fighters stand

`/Script/Project.BattlePlaceInFieldComponent`, a kind of `BattleActorComponentBase`.

Finds room for the fighters on the battle's field. It works in the background, step by step; the actors `PlayerPlaceInField_C` and `NkmPlaceInFieldActor_C` use it.

| Function | What it does |
| --- | --- |
| [`MakeNewPlaceWork`](#makenewplacework) | Begins to look for places on a field of a set shape. No Blueprint of the game calls it. |
| [`MakeNewPlaceWorkFree`](#makenewplaceworkfree) | Begins to look for places on a field of any shape. |
| [`MakeRePlaceWorkFree`](#makereplaceworkfree) | Begins again for fighters who stand there already. |

### MakeNewPlaceWork

Begins to look for places on a field of a set shape. No Blueprint of the game calls it.

```lua
MakeNewPlaceWork(Type: E_BTL_FIELD_TYPE, unitArray: list of BattleUnitPlaceOne)
```

| Takes | Type | |
| --- | --- | --- |
| `Type` | [E_BTL_FIELD_TYPE](../enums.md#e_btl_field_type) |  |
| `unitArray` | list of [BattleUnitPlaceOne](../structs.md#battleunitplaceone) | the fighters and their size |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### MakeNewPlaceWorkFree

Begins to look for places on a field of any shape.

```lua
MakeNewPlaceWorkFree(rimitX: integer, rimitY: integer, unitArray: list of BattleUnitPlaceOne)
```

| Takes | Type | |
| --- | --- | --- |
| `rimitX` | integer | the most columns to look at |
| `rimitY` | integer | the most rows to look at |
| `unitArray` | list of [BattleUnitPlaceOne](../structs.md#battleunitplaceone) | the fighters and their size |

**Called by** 2 functions of the game's Blueprints, in `PlayerPlaceInField`, `NkmPlaceInFieldActor`.

*From the game's own Blueprints that use it.*

### MakeRePlaceWorkFree

Begins again for fighters who stand there already.

```lua
MakeRePlaceWorkFree(rimitX: integer, rimitY: integer, unitArray: list of BattleUnitPlaceOne)
```

| Takes | Type | |
| --- | --- | --- |
| `rimitX` | integer | the most columns to look at |
| `rimitY` | integer | the most rows to look at |
| `unitArray` | list of [BattleUnitPlaceOne](../structs.md#battleunitplaceone) | the fighters and their size |

**Called by** 1 function of the game's Blueprints, in `PlayerPlaceInField`.

*From the game's own Blueprints that use it.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `OnEventDispather` | function | called when somebody has been put on the field | `NkmPlaceInFieldActor`, `PlayerPlaceInField` |
| `OnReplaceFinished` | function | called when demons have changed places | `PlayerPlaceInField` |
| `m_IsSuccess` | boolean | whether there was room |  |
| `m_IsFinished` | boolean | whether the search for a place is done |  |
| `m_Result` | list of integer | which square is taken by whom | `NkmPlaceInFieldActor`, `PlayerPlaceInField` |
| `m_IsReplace` | boolean | whether it is about demons that change places |  |
