# Demons that stand on the map once

`smtvv.unique_symbol_data`, the game's `BPL_UniqueSymbolData`.

| Function | What it does |
| --- | --- |
| [`GetUniqueSymbolData`](#getuniquesymboldata) | Gives a demon that stands on the map once: its battle, its event flag. |
| [`GetUniqueSymbolDataList`](#getuniquesymboldatalist) | Lists all of them. |

### GetUniqueSymbolData

Gives a demon that stands on the map once: its battle, its event flag.

```lua
smtvv.unique_symbol_data.GetUniqueSymbolData(uniqueSymbolID: integer) -> UniqueSymbolData
```

| Takes | Type | |
| --- | --- | --- |
| `uniqueSymbolID` | integer | its number |

**Gives** [UniqueSymbolData](structs.md#uniquesymboldata)

In the game: `GetUniqueSymbolData(1)` gave `{m_ChainEncountRate = 0, m_ChainEncount_NotEntry = true, m_EncountID = 0, m_EndFlag = 0, …` on the map and in a battle

**Called by** 3 functions of the game's Blueprints, in `BP_EncountAreaBase`, `BP_EncountAreaSpawner`, `MapSymbolBaseCompornent`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetUniqueSymbolDataList

Lists all of them.

```lua
smtvv.unique_symbol_data.GetUniqueSymbolDataList() -> list of UniqueSymbolData
```

**Gives** list of [UniqueSymbolData](structs.md#uniquesymboldata)

In the game: `GetUniqueSymbolDataList()` gave `{{m_ChainEncountRate = 0, m_ChainEncount_NotEntry = false, m_EncountID = 0, m_EndFlag = 0, …` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `WB_MapDebug_DeadEncountView`, `BP_MapGimmickTrigger`.

*From the game's own Blueprints that use it. Seen in the running game.*
