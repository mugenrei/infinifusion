# More small questions

`smtvv.battle_util_lib`, the game's `BPL_BattleUtilLib`.

| Function | What it does |
| --- | --- |
| [`ClearBstCountAll`](#clearbstcountall) | A help for the makers; it does nothing in the retail game. |
| [`GetBadStatus`](#getbadstatus) | Tells which ailment counts when somebody has several. |
| [`GetMagatsuhiGauge`](#getmagatsuhigauge) | Tells how full the Magatsuhi gauge is, 0 to 100. |
| [`IsBossRushChallengeMode`](#isbossrushchallengemode) | Tells whether this is a battle in the virtual trainer's Challenge Mode. The enemies' choices ask for it. |
| [`MakeBstArray`](#makebstarray) | Turns ailments into a list of them. |
| [`SetMagatsuhiDevils`](#setmagatsuhidevils) | Draws which enemies of an ordinary battle are Magatsuhi demons: [the chances](rules/battle.md#magatsuhi-demons). |

### ClearBstCountAll

A help for the makers; it does nothing in the retail game.

```lua
smtvv.battle_util_lib.ClearBstCountAll()
```

**Called by** 1 function of the game's Blueprints, in `BP_BattleDebugResetBadStatusCount`.

*Read in its code.*

### GetBadStatus

Tells which ailment counts when somebody has several.

```lua
smtvv.battle_util_lib.GetBadStatus(inBst: integer) -> E_BAD_STATUS
```

| Takes | Type | |
| --- | --- | --- |
| `inBst` | integer | the ailments, one bit for each |

**Gives** [E_BAD_STATUS](enums.md#e_bad_status)

In the game: `GetBadStatus(1)` gave `"E_BAD_STATUS_NONE"` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BattleSkillActionBase`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetMagatsuhiGauge

Tells how full the Magatsuhi gauge is, 0 to 100.

```lua
smtvv.battle_util_lib.GetMagatsuhiGauge() -> integer
```

**Gives** integer

In the game: `GetMagatsuhiGauge()` gave `100` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### IsBossRushChallengeMode

Tells whether this is a battle in the virtual trainer's Challenge Mode. The enemies' choices ask for it.

```lua
smtvv.battle_util_lib.IsBossRushChallengeMode() -> boolean
```

**Gives** boolean

In the game: `IsBossRushChallengeMode()` gave `false` on the map and in a battle

**Called by** 58 functions of the game's Blueprints, among them `BtlAI_e006`, `BtlAI_e007`, `BtlAI_e008`, `BtlAI_e019`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### MakeBstArray

Turns ailments into a list of them.

```lua
smtvv.battle_util_lib.MakeBstArray(inBst: integer) -> list of E_BAD_STATUS
```

| Takes | Type | |
| --- | --- | --- |
| `inBst` | integer | the ailments, one bit for each |

**Gives** list of [E_BAD_STATUS](enums.md#e_bad_status)

**Called by** 2 functions of the game's Blueprints, in `BattleActionTaskFactory`, `BattleMain`.

*Read in its code. From the game's own Blueprints that use it.*

### SetMagatsuhiDevils

Draws which enemies of an ordinary battle are Magatsuhi demons: [the chances](rules/battle.md#magatsuhi-demons).

```lua
smtvv.battle_util_lib.SetMagatsuhiDevils(DescData: BtlDescData, UseData: integer) -> DescData: BtlDescData
```

| Takes | Type | |
| --- | --- | --- |
| `DescData` | [BtlDescData](structs.md#btldescdata) | the battle's description |
| `UseData` | integer | 0 in all of the game's calls |

**Gives** `DescData` ([BtlDescData](structs.md#btldescdata))

**Called by** 2 functions of the game's Blueprints, in `BattleMain`, `EncountActor_New`.

*Read in its code. From the game's own Blueprints that use it.*
