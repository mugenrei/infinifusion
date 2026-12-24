# A fighter's ailments

`/Script/Project.BPI_PTBadStatusInterface`, a kind of `Interface`.



| Function | What it does |
| --- | --- |
| [`BI_AddBadStatusRecCounter`](#bi_addbadstatusreccounter) | Counts, for each ailment given, that a fighter had it once more. |
| [`BI_CheckBadStatus`](#bi_checkbadstatus) | Tells whether a fighter has an ailment. `"E_BAD_STATUS_DEAD"` asks whether they have fallen. |
| [`BI_CheckBadStatusAny`](#bi_checkbadstatusany) | Tells whether a fighter has any ailment, or has fallen. |
| [`BI_ClearBstCountAll`](#bi_clearbstcountall) | Sets everybody's counters of ailments to 0. |
| [`BI_GetBadStatus`](#bi_getbadstatus) | Tells all of a fighter's ailments as one number, with a bit for each. |
| [`BI_GetBadStatusDamage`](#bi_getbadstatusdamage) | Tells the HP an ailment costs a fighter now. |

### BI_AddBadStatusRecCounter

Counts, for each ailment given, that a fighter had it once more.

```lua
BI_AddBadStatusRecCounter(partyIndex: integer, status: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `status` | integer | the ailments, a bit for each |

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_CheckBadStatus

Tells whether a fighter has an ailment. `"E_BAD_STATUS_DEAD"` asks whether they have fallen.

```lua
BI_CheckBadStatus(partyIndex: integer, status: E_BAD_STATUS) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `status` | [E_BAD_STATUS](../enums.md#e_bad_status) | the ailment |

**Gives** boolean

**Called by** 4 functions of the game's Blueprints, in `BattleCharAction`.

*Read in its code. Seen in the running game.*

### BI_CheckBadStatusAny

Tells whether a fighter has any ailment, or has fallen.

```lua
BI_CheckBadStatusAny(partyIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### BI_ClearBstCountAll

Sets everybody's counters of ailments to 0.

```lua
BI_ClearBstCountAll()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_GetBadStatus

Tells all of a fighter's ailments as one number, with a bit for each.

```lua
BI_GetBadStatus(partyIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BattleSkillActionBase`.

**See** [`BI_CheckBadStatus`](#bi_checkbadstatus)

*Read in its code. Seen in the running game.*

### BI_GetBadStatusDamage

Tells the HP an ailment costs a fighter now.

```lua
BI_GetBadStatusDamage(partyIndex: integer, status: E_BAD_STATUS) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `status` | [E_BAD_STATUS](../enums.md#e_bad_status) | the ailment |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BattleCharAction`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*
