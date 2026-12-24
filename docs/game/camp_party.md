# Party members on a menu panel

`smtvv.camp_party`, the game's `BPL_CampParty`, a Blueprint the game loads when it needs it.

Collects what a panel of the menu shows about somebody. A Blueprint. For the values themselves [`party_data`](party_data.md) is the better way.

| Function | What it does |
| --- | --- |
| [`CheckCharBst`](#checkcharbst) | Tells whether somebody has an ailment. |
| [`CreateCharaPanelList`](#createcharapanellist) | Makes the data of all panels: the player and every demon. |
| [`CreateEmptyCharaPanelData`](#createemptycharapaneldata) | Makes the data of an empty panel. |
| [`CreateNkmPanleData`](#createnkmpanledata) | Makes the data of a demon's panel. |
| [`CreatePlayerPanelData`](#createplayerpaneldata) | Makes the data of the player's panel. |
| [`GetHpData`](#gethpdata) | Gives HP and full HP out of a panel's data. |
| [`GetIsEmpty`](#getisempty) | Tells whether a panel's data is of nobody. |
| [`GetIsParty`](#getisparty) | Tells whether a panel's data is of the battle party. |
| [`GetLevel_ToText`](#getlevel_totext) | Gives the level out of a panel's data, as text. |
| [`GetMpData`](#getmpdata) | Gives MP and full MP out of a panel's data. |
| [`GetName`](#getname) | Gives the name out of a panel's data. |
| [`GetNkmDevilId`](#getnkmdevilid) | Tells which kind of demon somebody in the party is. |
| [`GetNkmPanelData`](#getnkmpaneldata) | Tells a demon's name, level, HP, MP and state for a panel. |
| [`GetPlayerPanelData`](#getplayerpaneldata) | Tells the player's name, level, HP, MP and state for a panel. The name is a placeholder in Japanese in the retail game. |
| [`IsEntryBattle`](#isentrybattle) | Tells whether a demon is in the battle party. |

### CheckCharBst

Tells whether somebody has an ailment.

```lua
smtvv.camp_party.CheckCharBst(NkmIndex: integer, Bst: E_BAD_STATUS) -> ret: boolean
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, or below 0 for the player |
| `Bst` | [E_BAD_STATUS](enums.md#e_bad_status) | the ailment |

**Gives** `ret` (boolean)

In the game: `CheckCharBst(17, "E_BAD_STATUS_DEAD")` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### CreateCharaPanelList

Makes the data of all panels: the player and every demon.

```lua
smtvv.camp_party.CreateCharaPanelList() -> PanelData: list of CharaPanelData
```

**Gives** `PanelData` (list of [CharaPanelData](structs.md#charapaneldata))

In the game: `CreateCharaPanelList()` gave `{{m_BadStatus = 0, m_CostMp = 0, m_CureHp = 0, m_CureMp = 0, m_DevilID = 0, m_HP = 999, m_HPMax = 999, …` on the map and in a battle

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### CreateEmptyCharaPanelData

Makes the data of an empty panel.

```lua
smtvv.camp_party.CreateEmptyCharaPanelData(IsStock: boolean) -> CharaPanelData: CharaPanelData
```

| Takes | Type | |
| --- | --- | --- |
| `IsStock` | boolean | true for one in the stock |

**Gives** `CharaPanelData` ([CharaPanelData](structs.md#charapaneldata))

In the game: `CreateEmptyCharaPanelData(false)` gave `{m_BadStatus = 0, m_CostMp = 0, m_CureHp = 0, m_CureMp = 0, m_DevilID = 0, m_HP = 0, m_HPMax = 0, …` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `BPL_CampParty`.

*From the game's own Blueprints that use it. Seen in the running game.*

### CreateNkmPanleData

Makes the data of a demon's panel.

```lua
smtvv.camp_party.CreateNkmPanleData(NkmIndex: integer, IsStock: boolean) -> CharaPanelData: CharaPanelData
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |
| `IsStock` | boolean | true for one in the stock |

**Gives** `CharaPanelData` ([CharaPanelData](structs.md#charapaneldata))

In the game: `CreateNkmPanleData(17, false)` gave `{m_BadStatus = 0, m_CostMp = 0, m_CureHp = 0, m_CureMp = 0, m_DevilID = 31, m_HP = 266, m_HPMax = 266, …` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BPL_CampParty`.

*From the game's own Blueprints that use it. Seen in the running game.*

### CreatePlayerPanelData

Makes the data of the player's panel.

```lua
smtvv.camp_party.CreatePlayerPanelData(playerType: E_PLAYER_TYPE) -> CharaPanelData: CharaPanelData
```

| Takes | Type | |
| --- | --- | --- |
| `playerType` | [E_PLAYER_TYPE](enums.md#e_player_type) | the Nahobino, the human or Aogami |

**Gives** `CharaPanelData` ([CharaPanelData](structs.md#charapaneldata))

In the game: `CreatePlayerPanelData("E_PLAYER_BOY")` gave `{m_BadStatus = 0, m_CostMp = 0, m_CureHp = 0, m_CureMp = 0, m_DevilID = 0, m_HP = 45, m_HPMax = 45, …` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BPL_CampParty`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetHpData

Gives HP and full HP out of a panel's data.

```lua
smtvv.camp_party.GetHpData(Data: CharaPanelData) -> Hp: integer, HpMax: integer
```

| Takes | Type | |
| --- | --- | --- |
| `Data` | [CharaPanelData](structs.md#charapaneldata) | the table that is asked or changed |

**Gives** `Hp` (integer), `HpMax` (integer)

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### GetIsEmpty

Tells whether a panel's data is of nobody.

```lua
smtvv.camp_party.GetIsEmpty(CharaPanelData: CharaPanelData) -> IsEmpty: boolean
```

| Takes | Type | |
| --- | --- | --- |
| `CharaPanelData` | [CharaPanelData](structs.md#charapaneldata) |  |

**Gives** `IsEmpty` (boolean)

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### GetIsParty

Tells whether a panel's data is of the battle party.

```lua
smtvv.camp_party.GetIsParty(Data: CharaPanelData) -> IsParty: boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Data` | [CharaPanelData](structs.md#charapaneldata) | the table that is asked or changed |

**Gives** `IsParty` (boolean)

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### GetLevel_ToText

Gives the level out of a panel's data, as text.

```lua
smtvv.camp_party.GetLevel_ToText(Data: CharaPanelData) -> Level: text
```

| Takes | Type | |
| --- | --- | --- |
| `Data` | [CharaPanelData](structs.md#charapaneldata) | the table that is asked or changed |

**Gives** `Level` (text)

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### GetMpData

Gives MP and full MP out of a panel's data.

```lua
smtvv.camp_party.GetMpData(Data: CharaPanelData) -> Mp: integer, MpMax: integer
```

| Takes | Type | |
| --- | --- | --- |
| `Data` | [CharaPanelData](structs.md#charapaneldata) | the table that is asked or changed |

**Gives** `Mp` (integer), `MpMax` (integer)

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### GetName

Gives the name out of a panel's data.

```lua
smtvv.camp_party.GetName(Data: CharaPanelData) -> Name: text
```

| Takes | Type | |
| --- | --- | --- |
| `Data` | [CharaPanelData](structs.md#charapaneldata) | the table that is asked or changed |

**Gives** `Name` (text)

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### GetNkmDevilId

Tells which kind of demon somebody in the party is.

```lua
smtvv.camp_party.GetNkmDevilId(NkmIndex: integer) -> M ID: integer
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |

**Gives** `M ID` (integer)

In the game: `GetNkmDevilId(17)` gave `31` on the map and in a battle

**Called by** 17 functions of the game's Blueprints, among them `BPL_CampParty`, `BP_MapDebug_Garden_CheckDevilGardenParameters`, `BP_MapDebug_Garden_SetParty`, `BP_MapDebug_Garden_ToggleTalkFlags`.

**See** [`smtvv.party_data.GetNkmData`](party_data.md#getnkmdata)

*From the game's own Blueprints that use it. Seen in the running game.*

### GetNkmPanelData

Tells a demon's name, level, HP, MP and state for a panel.

```lua
smtvv.camp_party.GetNkmPanelData(nkmIndex: integer) -> Name: text, Return Value M Level: integer, Return Value M HP: integer, Return Value M Std Param M HPMax: integer, Return Value M MP: integer, Return Value M Std Param M MPMax: integer, Return Value M Bad Status: integer
```

| Takes | Type | |
| --- | --- | --- |
| `nkmIndex` | integer |  |

**Gives** `Name` (text), `Return Value M Level` (integer), `Return Value M HP` (integer), `Return Value M Std Param M HPMax` (integer), `Return Value M MP` (integer), `Return Value M Std Param M MPMax` (integer), `Return Value M Bad Status` (integer)

In the game: `GetNkmPanelData(17)` gave `"Artemis", 48, 266, 266, 224, 224, 0` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BPL_CampParty`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetPlayerPanelData

Tells the player's name, level, HP, MP and state for a panel. The name is a placeholder in Japanese in the retail game.

```lua
smtvv.camp_party.GetPlayerPanelData(playerType: E_PLAYER_TYPE) -> Name: text, Return Value M Level: integer, Return Value M HP: integer, Return Value M Natural Param M HPMax: integer, Return Value M MP: integer, Return Value M Natural Param M MPMax: integer, Return Value M Bad Status: integer, ParamPoint: integer
```

| Takes | Type | |
| --- | --- | --- |
| `playerType` | [E_PLAYER_TYPE](enums.md#e_player_type) | the Nahobino, the human or Aogami |

**Gives** `Name` (text), `Return Value M Level` (integer), `Return Value M HP` (integer), `Return Value M Natural Param M HPMax` (integer), `Return Value M MP` (integer), `Return Value M Natural Param M MPMax` (integer), `Return Value M Bad Status` (integer), `ParamPoint` (integer)

In the game: `GetPlayerPanelData("E_PLAYER_BOY")` gave `"主人公名少年", 150, 45, 45, 2, 2, 0, 0` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BPL_CampParty`.

*From the game's own Blueprints that use it. Seen in the running game.*

### IsEntryBattle

Tells whether a demon is in the battle party.

```lua
smtvv.camp_party.IsEntryBattle(NkmIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |

**Gives** boolean

In the game: `IsEntryBattle(17)` gave `false` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BPL_CampParty`.

*From the game's own Blueprints that use it. Seen in the running game.*
