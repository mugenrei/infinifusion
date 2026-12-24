# How the Nahobino grows

`smtvv.char_grow`, the game's `BPL_CharGrow`.



| Function | What it does |
| --- | --- |
| [`GetPlayerGrowTableData`](#getplayergrowtabledata) | Gives the Nahobino's stats at level 1, the first row of the table they grow by. |
| [`GetPlayerRace`](#getplayerrace) | Gives the race the status screen shows for a player form, such as "Nahobino". |
| [`PlayerGrowDataIsDummy`](#playergrowdataisdummy) | Meant to tell whether a row of the growth table is unused; it always says no. |

### GetPlayerGrowTableData

Gives the Nahobino's stats at level 1, the first row of the table they grow by.

```lua
smtvv.char_grow.GetPlayerGrowTableData() -> PlayerGrowData
```

**Gives** [PlayerGrowData](structs.md#playergrowdata)

In the game: `GetPlayerGrowTableData()` gave `{m_Agi = 5, m_HPMax = 45, m_Luc = 4, m_MPMax = 2, m_Mgi = 3, m_Str = 5, m_Vit = 3}` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetPlayerRace

Gives the race the status screen shows for a player form, such as "Nahobino".

```lua
smtvv.char_grow.GetPlayerRace(playerType: E_PLAYER_TYPE) -> text
```

| Takes | Type | |
| --- | --- | --- |
| `playerType` | [E_PLAYER_TYPE](enums.md#e_player_type) | the Nahobino, the human or Aogami |

**Gives** text

In the game: `GetPlayerRace("E_PLAYER_BOY")` gave `"Nahobino"` on the map and in a battle

**Called by** 6 functions of the game's Blueprints, in `BP_StatusUICtrl`, `WB_CharaStatus`, `WB_ResultTop`, `WB_BtlTargetDevil_Info`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### PlayerGrowDataIsDummy

Meant to tell whether a row of the growth table is unused; it always says no.

```lua
smtvv.char_grow.PlayerGrowDataIsDummy(pData: PlayerGrowData) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `pData` | [PlayerGrowData](structs.md#playergrowdata) | from `GetPlayerGrowTableData` |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*
