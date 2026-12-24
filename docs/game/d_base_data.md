# Abscesses and what they unlock

`smtvv.d_base_data`, the game's `BPL_DBaseData`.

| Function | What it does |
| --- | --- |
| [`CheckMagatsukaDead_FromGodParam`](#checkmagatsukadead_fromgodparam) | Tells whether an Abscess that unlocks a Miracle is gone. |
| [`GetDBaseData`](#getdbasedata) | Gives an Abscess: its battle, the event flag that ends it, the Miracles it unlocks. |
| [`GetMagatsukaID_FromGodParam`](#getmagatsukaid_fromgodparam) | Lists the Abscesses that unlock a Miracle. |

### CheckMagatsukaDead_FromGodParam

Tells whether an Abscess that unlocks a Miracle is gone.

```lua
smtvv.d_base_data.CheckMagatsukaDead_FromGodParam(godParamID: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `godParamID` | integer | the Miracle's number, as in [the list](../ids/miracles.md) |

**Gives** boolean

In the game: `CheckMagatsukaDead_FromGodParam(1)` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*Seen in the running game.*

### GetDBaseData

Gives an Abscess: its battle, the event flag that ends it, the Miracles it unlocks.

```lua
smtvv.d_base_data.GetDBaseData(ID: integer) -> MapDBaseData
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the Abscess's number |

**Gives** [MapDBaseData](structs.md#mapdbasedata)

In the game: `GetDBaseData(1)` gave `{m_AfterFlagName = 0, m_EncountID = 951, m_EncountType = 1, m_EndFlagName = 0, m_EventEncountID = 0, …` on the map and in a battle

**Called by** 7 functions of the game's Blueprints, among them `WB_ManualWarp_Magatsuka`, `MM_M016_E0890_Direct`, `MM_M094_E3341_Direct`, `MM_M094_E3401_Direct`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetMagatsukaID_FromGodParam

Lists the Abscesses that unlock a Miracle.

```lua
smtvv.d_base_data.GetMagatsukaID_FromGodParam(godParamID: integer) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `godParamID` | integer | the Miracle's number, as in [the list](../ids/miracles.md) |

**Gives** list of integer

In the game: `GetMagatsukaID_FromGodParam(1)` gave `{44, 73}` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*
