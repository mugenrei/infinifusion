# Battles of the story and the virtual trainer

`smtvv.event_encount_data`, the game's `BPL_EventEncountData`.

The game has 253 battles of the story. The virtual trainer lets the player fight some of them again, in the standard mode or in Challenge Mode: there every enemy starts at level 100 and gains 100 more each time the player wins.

| Function | What it does |
| --- | --- |
| [`ClearBossRushChallengeMode`](#clearbossrushchallengemode) | Sets a battle's enemies back to level 100 in Challenge Mode. |
| [`ClearBossRushOneDataAll`](#clearbossrushonedataall) | Forgets everything that was won in the virtual trainer. The makers' menu uses it. |
| [`GetBossRushChallengeModeLevel`](#getbossrushchallengemodelevel) | Tells the level a battle's enemies have next in Challenge Mode: 100, 200 and so on up to 999. |
| [`GetEventEncountDataNum`](#geteventencountdatanum) | Tells how many battles of the story there are: 253. |
| [`GetEvtEncountData`](#getevtencountdata) | Gives a battle of the story: its place, its music, whether the player can flee, and what follows. |
| [`IsFirstClearBossRushOriginalMode`](#isfirstclearbossrushoriginalmode) | Tells whether a battle was won exactly once in the standard mode of the virtual trainer. A Godborn game counts its own wins. |
| [`IsUnlockBossRush`](#isunlockbossrush) | Tells whether the virtual trainer offers a battle. Always yes in the retail game. |

### ClearBossRushChallengeMode

Sets a battle's enemies back to level 100 in Challenge Mode.

```lua
smtvv.event_encount_data.ClearBossRushChallengeMode(eventEncountId: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `eventEncountId` | integer | the battle's number |

**Called by** 2 functions of the game's Blueprints, in `MM_M030_AddVirtualTrainer`, `MM_M030_EM2180`.

*Read in its code. From the game's own Blueprints that use it.*

### ClearBossRushOneDataAll

Forgets everything that was won in the virtual trainer. The makers' menu uses it.

```lua
smtvv.event_encount_data.ClearBossRushOneDataAll()
```

**Called by** 1 function of the game's Blueprints, in `BP_BattleDebugClearBossRushData`.

*Read in its code. From the game's own Blueprints that use it.*

### GetBossRushChallengeModeLevel

Tells the level a battle's enemies have next in Challenge Mode: 100, 200 and so on up to 999.

```lua
smtvv.event_encount_data.GetBossRushChallengeModeLevel(eventEncountId: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `eventEncountId` | integer | the battle's number |

**Gives** integer

In the game: `GetBossRushChallengeModeLevel(1)` gave `100` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `MM_M030_AddVirtualTrainer`, `MM_M030_EM2180`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetEventEncountDataNum

Tells how many battles of the story there are: 253.

```lua
smtvv.event_encount_data.GetEventEncountDataNum() -> integer
```

**Gives** integer

In the game: `GetEventEncountDataNum()` gave `253` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `WB_CallDebugBattle`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetEvtEncountData

Gives a battle of the story: its place, its music, whether the player can flee, and what follows.

```lua
smtvv.event_encount_data.GetEvtEncountData(encount_id: integer) -> EventEncountData
```

| Takes | Type | |
| --- | --- | --- |
| `encount_id` | integer | the battle's number |

**Gives** [EventEncountData](structs.md#eventencountdata)

In the game: `GetEvtEncountData(1)` gave `{InvalidEscape = 1, NoDeadEffect = 0, NoDestroyMdl = 0, m_AfterEventID = 0, m_BattleFieldID = 22, …` on the map and in a battle

**Called by** 19 functions of the game's Blueprints, among them `BattleField`, `BattleFieldCheckerBase`, `BPL_BattleBGM`, `BattleMain`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### IsFirstClearBossRushOriginalMode

Tells whether a battle was won exactly once in the standard mode of the virtual trainer. A Godborn game counts its own wins.

```lua
smtvv.event_encount_data.IsFirstClearBossRushOriginalMode(eventEncountId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `eventEncountId` | integer | the battle's number |

**Gives** boolean

In the game: `IsFirstClearBossRushOriginalMode(1)` gave `false` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `MM_M030_AddVirtualTrainer`, `MM_M030_EM2180`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### IsUnlockBossRush

Tells whether the virtual trainer offers a battle. Always yes in the retail game.

```lua
smtvv.event_encount_data.IsUnlockBossRush(eventEncountId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `eventEncountId` | integer | the battle's number |

**Gives** boolean

In the game: `IsUnlockBossRush(1)` gave `true` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*
