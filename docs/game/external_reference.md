# The battle that runs now

`smtvv.external_reference`, the game's `BPL_ExternalReference`, a Blueprint the game loads when it needs it.

A Blueprint. The mod's way to somebody's values is `smtvv.unit.get`.

| Function | What it does |
| --- | --- |
| [`BPL_BattleCameraDestroy`](#bpl_battlecameradestroy) | Ends the battle's camera. |
| [`BPL_BattleDestroy`](#bpl_battledestroy) | Ends the battle's objects. |
| [`BPL_GetBattleApplyResultData`](#bpl_getbattleapplyresultdata) | Tells how the battle ended and how many followed at once. Items, Macca and experience stay empty; `BtlApllyResultData` says where they are. |
| [`BPL_GetBattleFinishedState`](#bpl_getbattlefinishedstate) | Tells how the battle ended, and which save was chosen when it was lost. |
| [`BPL_GetBattleMapOutChara`](#bpl_getbattlemapoutchara) | Lists the figures that leave the battle for the map. |
| [`BPL_GetBIBattleMain`](#bpl_getbibattlemain) | Gives the battle that runs, a `BattleMain`, and whether there is one. |
| [`BPL_IsBattleExcuting`](#bpl_isbattleexcuting) | Tells whether a battle runs. |
| [`BPL_IsBattleFinished`](#bpl_isbattlefinished) | Tells whether the battle is over. |

### BPL_BattleCameraDestroy

Ends the battle's camera.

```lua
smtvv.external_reference.BPL_BattleCameraDestroy()
```

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### BPL_BattleDestroy

Ends the battle's objects.

```lua
smtvv.external_reference.BPL_BattleDestroy()
```

> [!WARNING]
> This does not win or lose a battle, it takes it away.

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### BPL_GetBattleApplyResultData

Tells how the battle ended and how many followed at once. Items, Macca and experience stay empty; `BtlApllyResultData` says where they are.

```lua
smtvv.external_reference.BPL_GetBattleApplyResultData() -> retValue: BtlApllyResultData
```

**Gives** `retValue` ([BtlApllyResultData](structs.md#btlapllyresultdata))

In the game: `BPL_GetBattleApplyResultData()` gave `{m_BtlEndType = "E_BTL_END_NONE", m_ChainEncountNum = 0, m_GetItemData = {}, m_IsBattleData = false, …` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `EncountActor_New`.

*From the game's own Blueprints that use it. Seen in the running game.*

### BPL_GetBattleFinishedState

Tells how the battle ended, and which save was chosen when it was lost.

```lua
smtvv.external_reference.BPL_GetBattleFinishedState() -> retValue: E_BTL_FINISHED_STATE, saveSlot: integer
```

**Gives** `retValue` ([E_BTL_FINISHED_STATE](enums.md#e_btl_finished_state)), `saveSlot` (integer)

In the game: `BPL_GetBattleFinishedState()` gave `"E_BTL_FINISHED_STATE_NORMAL", -1` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `EncountActor_New`.

*From the game's own Blueprints that use it. Seen in the running game.*

### BPL_GetBattleMapOutChara

Lists the figures that leave the battle for the map.

```lua
smtvv.external_reference.BPL_GetBattleMapOutChara() -> retValue: map of E_BTL_CHAR_TYPE to BPI_CharaBaseAccessor_C
```

**Gives** `retValue` (map of [E_BTL_CHAR_TYPE](enums.md#e_btl_char_type) to BPI_CharaBaseAccessor_C)

In the game: `BPL_GetBattleMapOutChara()` gave `{}` on the map; `BPL_GetBattleMapOutChara()` gave `{{"E_BTL_CHAR_EMPTY", nil}}` in a battle

**Called by** 1 function of the game's Blueprints, in `EncountActor_New`.

*From the game's own Blueprints that use it. Seen in the running game.*

### BPL_GetBIBattleMain

Gives the battle that runs, a `BattleMain`, and whether there is one.

```lua
smtvv.external_reference.BPL_GetBIBattleMain() -> retValue: BPI_BattleMain_C, success: boolean
```

**Gives** `retValue` (BPI_BattleMain_C), `success` (boolean)

```lua
local battle, there = smtvv.external_reference.BPL_GetBIBattleMain()
```

**Called by** 24 functions of the game's Blueprints, among them `BPL_ExternalReference`, `BattlePerformanceSpeedCtrl`, `BattlePostProcessCtrl`, `BtlAI_Base`.

*From the game's own Blueprints that use it. Seen in the running game.*

### BPL_IsBattleExcuting

Tells whether a battle runs.

```lua
smtvv.external_reference.BPL_IsBattleExcuting() -> retValue: boolean
```

**Gives** `retValue` (boolean)

In the game: `BPL_IsBattleExcuting()` gave `false` on the map; `BPL_IsBattleExcuting()` gave `true` in a battle

**Called by** 3 functions of the game's Blueprints, in `BP_DebugMenuUI`, `BPL_BattleDebug`, `C_MakeBattleActor`.

*From the game's own Blueprints that use it. Seen in the running game.*

### BPL_IsBattleFinished

Tells whether the battle is over.

```lua
smtvv.external_reference.BPL_IsBattleFinished() -> retValue: boolean
```

**Gives** `retValue` (boolean)

In the game: `BPL_IsBattleFinished()` gave `false` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `EncountActor_New`.

*From the game's own Blueprints that use it. Seen in the running game.*
