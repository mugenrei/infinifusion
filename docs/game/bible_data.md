# The Demon Compendium

`smtvv.bible_data`, the game's `BPL_BibleData`.

The demons the player has entered, each as it was then: level, skills, attributes. Buying a demon back uses it.

| Function | What it does |
| --- | --- |
| [`CheckBibleEntry`](#checkbibleentry) | Tells whether a demon is in the Compendium. |
| [`CompareNkmAndBible`](#comparenkmandbible) | Tells whether a demon of the party is just as in the Compendium. |
| [`EntryBible_ByNkmIndex`](#entrybible_bynkmindex) | Enters a demon of the party as it is now. |
| [`EntryBibleAll`](#entrybibleall) | Enters every demon of the party as it is now. |
| [`EntryBibleFirst_ByNkmIndex`](#entrybiblefirst_bynkmindex) | Enters a demon of the party if it is not in the Compendium. |
| [`GetBibleData`](#getbibledata) | Gives a copy of how a demon is in the Compendium. |
| [`GetBibleDataDirect`](#getbibledatadirect) | Gives how a demon is in the Compendium. |
| [`GetBibleEntryNum`](#getbibleentrynum) | Tells how many demons the Compendium has. |
| [`GetBibleMax`](#getbiblemax) | Always 1201: one more than the highest number of a demon. |
| [`InitBible`](#initbible) | Sets a demon's entry back to how the game made it. |
| [`InitBibleAll`](#initbibleall) | Empties the Compendium. |
| [`IsAbleBibleEntry`](#isablebibleentry) | Tells whether a kind of demon can be in the Compendium. |
| [`SetBibleData`](#setbibledata) | Changes how a demon is in the Compendium. |
| [`SetBibleEntryFlag`](#setbibleentryflag) | Sets whether a demon counts as entered. |

### CheckBibleEntry

Tells whether a demon is in the Compendium.

```lua
smtvv.bible_data.CheckBibleEntry(DevilID: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |

**Gives** boolean

```lua
if smtvv.bible_data.CheckBibleEntry(31) then end
```

In the game: `CheckBibleEntry(31)` gave `true` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_UniteCtrl`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### CompareNkmAndBible

Tells whether a demon of the party is just as in the Compendium.

```lua
smtvv.bible_data.CompareNkmAndBible(NkmIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |

**Gives** boolean

In the game: `CompareNkmAndBible(17)` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### EntryBible_ByNkmIndex

Enters a demon of the party as it is now.

```lua
smtvv.bible_data.EntryBible_ByNkmIndex(NkmIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |

**Called by** 1 function of the game's Blueprints, in `BP_UniteCtrl`.

*From the game's own Blueprints that use it.*

### EntryBibleAll

Enters every demon of the party as it is now.

```lua
smtvv.bible_data.EntryBibleAll()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### EntryBibleFirst_ByNkmIndex

Enters a demon of the party if it is not in the Compendium.

```lua
smtvv.bible_data.EntryBibleFirst_ByNkmIndex(NkmIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |

**Gives** whether it was new

**Called by** 33 functions of the game's Blueprints, among them `BP_TalkCtrl`, `MM_M016_E0885`, `MM_M016_E0885_Direct`, `MM_M060_E0763`.

*Read in its code. From the game's own Blueprints that use it.*

### GetBibleData

Gives a copy of how a demon is in the Compendium.

```lua
smtvv.bible_data.GetBibleData(DevilID: integer) -> BibleData
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |

**Gives** [BibleData](structs.md#bibledata)

In the game: `GetBibleData(31)` gave `{m_BtlEntryCnt = 33, m_BuildParam = {m_Agi = 0, m_HPMax = 0, m_Luc = 0, m_MPMax = 0, m_Mgi = 0, m_Str = 0, …` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetBibleDataDirect

Gives how a demon is in the Compendium.

```lua
smtvv.bible_data.GetBibleDataDirect(DevilID: integer) -> BibleData
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |

**Gives** [BibleData](structs.md#bibledata)

In the game: `GetBibleDataDirect(31)` gave `{m_BtlEntryCnt = 33, m_BuildParam = {m_Agi = 0, m_HPMax = 0, m_Luc = 0, m_MPMax = 0, m_Mgi = 0, m_Str = 0, …` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetBibleEntryNum

Tells how many demons the Compendium has.

```lua
smtvv.bible_data.GetBibleEntryNum() -> integer
```

**Gives** integer

In the game: `GetBibleEntryNum()` gave `199` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `MapCommonCtrl`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetBibleMax

Always 1201: one more than the highest number of a demon.

```lua
smtvv.bible_data.GetBibleMax() -> integer
```

**Gives** integer

In the game: `GetBibleMax()` gave `1201` on the map and in a battle

**Called by** 3 functions of the game's Blueprints, in `BPL_TalkDebug`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### InitBible

Sets a demon's entry back to how the game made it.

```lua
smtvv.bible_data.InitBible(DevilID: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |

**Called by** no Blueprint of the game.

*Read in its code.*

### InitBibleAll

Empties the Compendium.

```lua
smtvv.bible_data.InitBibleAll()
```

> [!WARNING]
> Every entry is gone from the save the player makes next.

**Called by** no Blueprint of the game.

*Read in its code.*

### IsAbleBibleEntry

Tells whether a kind of demon can be in the Compendium.

```lua
smtvv.bible_data.IsAbleBibleEntry(DevilID: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |

**Gives** boolean

In the game: `IsAbleBibleEntry(31)` gave `true` on the map and in a battle

**Called by** 5 functions of the game's Blueprints, in `BP_DebugParty_AddNkmNameChangeObj`, `BP_DebugMotionTestResultSpawner`, `BP_ResultDebug_FromDevilIdNameChangeObj`, `BP_ResultDebug_ToDevilIdNameChangeObj`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### SetBibleData

Changes how a demon is in the Compendium.

```lua
smtvv.bible_data.SetBibleData(DevilID: integer, Data: BibleData)
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |
| `Data` | [BibleData](structs.md#bibledata) | the new entry, in the form `GetBibleData` gives it |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetBibleEntryFlag

Sets whether a demon counts as entered.

```lua
smtvv.bible_data.SetBibleEntryFlag(DevilID: integer, IsEntry: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |
| `IsEntry` | boolean | true for entered |

**Called by** 1 function of the game's Blueprints, in `BP_UniteCtrl`.

*Read in its code. From the game's own Blueprints that use it.*
