# Records

`smtvv.record`, the game's `BPL_Record`.

Counters such as the time played. The table with their names is not loaded in the retail game, so the texts are placeholders; the counters are in the save.

| Function | What it does |
| --- | --- |
| [`AddRecordCounter`](#addrecordcounter) | Counts up. |
| [`ChangeRecordMaxCounter`](#changerecordmaxcounter) | Sets a counter if the value is higher than it. |
| [`DestroyRecordDataTable`](#destroyrecorddatatable) | Lets the table of the counters go. |
| [`GetRecordCounter`](#getrecordcounter) | Tells a counter. |
| [`GetRecordData`](#getrecorddata) | Tells how a counter is shown. Empty without its table. |
| [`GetRecordDataMax`](#getrecorddatamax) | Tells how many counters the table has: 0 without it. |
| [`GetRecordName`](#getrecordname) | Gives a counter's name: a placeholder in the retail game. |
| [`GetRecordUnitName`](#getrecordunitname) | Gives a counter's unit: a placeholder in the retail game. |
| [`GetRecordValueText`](#getrecordvaluetext) | Gives a counter as text: a placeholder in the retail game. |
| [`MakeUpRecordDataTable`](#makeuprecorddatatable) | Loads the table of the counters. |
| [`SetRecordCounter`](#setrecordcounter) | Sets a counter. |

### AddRecordCounter

Counts up.

```lua
smtvv.record.AddRecordCounter(ID: E_RECORD_ID, Add: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | [E_RECORD_ID](enums.md#e_record_id) | which one |
| `Add` | integer | by how much |

**Called by** 1 function of the game's Blueprints, in `BP_TalkCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### ChangeRecordMaxCounter

Sets a counter if the value is higher than it.

```lua
smtvv.record.ChangeRecordMaxCounter(ID: E_RECORD_ID, Value: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | [E_RECORD_ID](enums.md#e_record_id) | which one |
| `Value` | integer | the value |

**Called by** no Blueprint of the game.

*Read in its code.*

### DestroyRecordDataTable

Lets the table of the counters go.

```lua
smtvv.record.DestroyRecordDataTable(pTable: RecordDataTable)
```

| Takes | Type | |
| --- | --- | --- |
| `pTable` | RecordDataTable | the table |

**Called by** no Blueprint of the game.

*Read in its code.*

### GetRecordCounter

Tells a counter.

```lua
smtvv.record.GetRecordCounter(ID: E_RECORD_ID) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | [E_RECORD_ID](enums.md#e_record_id) | which one, such as `"E_RECORD_PLAY_TIME"` |

**Gives** integer

In the game: `GetRecordCounter("E_RECORD_PLAY_TIME")` gave `0` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetRecordData

Tells how a counter is shown. Empty without its table.

```lua
smtvv.record.GetRecordData(ID: E_RECORD_ID) -> RecordData
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | [E_RECORD_ID](enums.md#e_record_id) | which one |

**Gives** [RecordData](structs.md#recorddata)

In the game: `GetRecordData("E_RECORD_PLAY_TIME")` gave `{m_DispType = "E_RECORD_DISP_NORMAL", m_IsDisp = false, m_SortId = 0}` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetRecordDataMax

Tells how many counters the table has: 0 without it.

```lua
smtvv.record.GetRecordDataMax() -> integer
```

**Gives** integer

In the game: `GetRecordDataMax()` gave `0` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetRecordName

Gives a counter's name: a placeholder in the retail game.

```lua
smtvv.record.GetRecordName(ID: E_RECORD_ID) -> text
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | [E_RECORD_ID](enums.md#e_record_id) | which one |

**Gives** text

In the game: `GetRecordName("E_RECORD_PLAY_TIME")` gave `"ダミー"` on the map and in a battle

**Called by** no Blueprint of the game.

*Seen in the running game.*

### GetRecordUnitName

Gives a counter's unit: a placeholder in the retail game.

```lua
smtvv.record.GetRecordUnitName(ID: E_RECORD_ID) -> text
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | [E_RECORD_ID](enums.md#e_record_id) | which one |

**Gives** text

In the game: `GetRecordUnitName("E_RECORD_PLAY_TIME")` gave `"ダミー"` on the map and in a battle

**Called by** no Blueprint of the game.

*Seen in the running game.*

### GetRecordValueText

Gives a counter as text: a placeholder in the retail game.

```lua
smtvv.record.GetRecordValueText(ID: E_RECORD_ID) -> text
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | [E_RECORD_ID](enums.md#e_record_id) | which one |

**Gives** text

In the game: `GetRecordValueText("E_RECORD_PLAY_TIME")` gave `"0ダミー"` on the map and in a battle

**Called by** no Blueprint of the game.

*Seen in the running game.*

### MakeUpRecordDataTable

Loads the table of the counters.

```lua
smtvv.record.MakeUpRecordDataTable(pAsset: MMIAsset, pRecordName: ScriptMessageAsset) -> RecordDataTable
```

| Takes | Type | |
| --- | --- | --- |
| `pAsset` | MMIAsset | the table |
| `pRecordName` | ScriptMessageAsset | the message file with their names |

**Gives** RecordDataTable

**Called by** no Blueprint of the game.

*Read in its code.*

### SetRecordCounter

Sets a counter.

```lua
smtvv.record.SetRecordCounter(ID: E_RECORD_ID, Value: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | [E_RECORD_ID](enums.md#e_record_id) | which one |
| `Value` | integer | the new value |

**Called by** no Blueprint of the game.

*Read in its code.*
