# The demon that stands for a battle

`smtvv.map_encount`, the game's `BPL_MapEncount`, a Blueprint the game loads when it needs it.

A Blueprint.

| Function | What it does |
| --- | --- |
| [`GetSymbolId`](#getsymbolid) | Tells which of a battle's enemies stands on the map for it, and lists all of them. |
| [`GetSymbolId_Event`](#getsymbolid_event) | Tells which enemy stands on the map for a battle of the story, and lists all of them. |

### GetSymbolId

Tells which of a battle's enemies stands on the map for it, and lists all of them.

```lua
smtvv.map_encount.GetSymbolId(in encount_id: integer, Index: integer) -> EnemyIdList: list of integer, out SymbolId: integer, symbolindex1: integer
```

| Takes | Type | |
| --- | --- | --- |
| `in encount_id` | integer | the battle's number |
| `Index` | integer | which one, from 0 |

**Gives** `EnemyIdList` (list of integer), `out SymbolId` (integer), `symbolindex1` (integer)

In the game: `GetSymbolId(1, 1)` gave `{318, 69, 345}, 69, 1` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BPL_MapCommon`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetSymbolId_Event

Tells which enemy stands on the map for a battle of the story, and lists all of them.

```lua
smtvv.map_encount.GetSymbolId_Event(in encount_id: integer) -> EnemyIdList: list of integer, out SymbolId: integer, symbolindex1: integer
```

| Takes | Type | |
| --- | --- | --- |
| `in encount_id` | integer | the battle's number |

**Gives** `EnemyIdList` (list of integer), `out SymbolId` (integer), `symbolindex1` (integer)

In the game: `GetSymbolId_Event(1)` gave `{465}, 465, 0` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BPL_MapCommon`.

*From the game's own Blueprints that use it. Seen in the running game.*
