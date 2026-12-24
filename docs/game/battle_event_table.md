# Scenes inside a battle

`smtvv.battle_event_table`, the game's `BPL_BattleEventTable`.

| Function | What it does |
| --- | --- |
| [`BattleEventTableGetDataList`](#battleeventtablegetdatalist) | Lists the scenes a battle can have: when each starts, on which conditions, and what follows. |

### BattleEventTableGetDataList

Lists the scenes a battle can have: when each starts, on which conditions, and what follows.

```lua
smtvv.battle_event_table.BattleEventTableGetDataList(battleNo: integer) -> list of BattleEventData
```

| Takes | Type | |
| --- | --- | --- |
| `battleNo` | integer | the battle's number |

**Gives** list of [BattleEventData](structs.md#battleeventdata)

**Called by** 1 function of the game's Blueprints, in `BattleEventSystem`.

*From the game's own Blueprints that use it.*
