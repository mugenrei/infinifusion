# The marks of a fighter

`/Script/Project.BPI_PTFlagInterface`, a kind of `Interface`.



| Function | What it does |
| --- | --- |
| [`BI_AddBossFlag`](#bi_addbossflag) | Gives a fighter a boss's rule. |
| [`BI_AddFlag`](#bi_addflag) | Gives a fighter a mark. |
| [`BI_AddFlag2`](#bi_addflag2) | Gives a fighter a mark of the second kind. |
| [`BI_AddFlag2All`](#bi_addflag2all) | Gives everybody a mark of the second kind. |
| [`BI_AddFlag2SideAll`](#bi_addflag2sideall) | Gives everybody of a side a mark of the second kind. |
| [`BI_AddFlagAll`](#bi_addflagall) | Gives everybody a mark. |
| [`BI_AddFlagSideAll`](#bi_addflagsideall) | Gives everybody of a side a mark. |
| [`BI_CheckBossFlag`](#bi_checkbossflag) | Tells whether a boss has a rule of its own, such as "cannot be aimed at" or "does not fall at 0 HP". |
| [`BI_CheckFlag`](#bi_checkflag) | Tells whether a fighter has a mark, such as "the protagonist", "in the stock" or "guards". |
| [`BI_CheckFlag2`](#bi_checkflag2) | Tells whether a fighter has a mark of the second kind, such as "was hit" or "a guest". |
| [`BI_DelBossFlag`](#bi_delbossflag) | Takes a boss's rule from a fighter. |
| [`BI_DelFlag`](#bi_delflag) | Takes a mark from a fighter. |
| [`BI_DelFlag2`](#bi_delflag2) | Takes a mark of the second kind from a fighter. |
| [`BI_DelFlag2All`](#bi_delflag2all) | Takes a mark of the second kind from everybody. |
| [`BI_DelFlag2SideAll`](#bi_delflag2sideall) | Takes a mark of the second kind from everybody of a side. |
| [`BI_DelFlagAll`](#bi_delflagall) | Takes a mark from everybody. |
| [`BI_DelFlagSideAll`](#bi_delflagsideall) | Takes a mark from everybody of a side. |

### BI_AddBossFlag

Gives a fighter a boss's rule.

```lua
BI_AddBossFlag(partyIndex: integer, inFlag: E_BTL_BOSS_FLAG)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `inFlag` | [E_BTL_BOSS_FLAG](../enums.md#e_btl_boss_flag) | the rule |

**Called by** 1 function of the game's Blueprints, in `EB0090_BOSS_JOKA`.

*Read in its code.*

### BI_AddFlag

Gives a fighter a mark.

```lua
BI_AddFlag(partyIndex: integer, inFlag: E_BTL_PARTY_STAT)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `inFlag` | [E_BTL_PARTY_STAT](../enums.md#e_btl_party_stat) | the mark |

**Called by** 4 functions of the game's Blueprints, in `BattleSkillActionBase`, `BattleCharAction`.

*Read in its code.*

### BI_AddFlag2

Gives a fighter a mark of the second kind.

```lua
BI_AddFlag2(partyIndex: integer, inFlag: E_BTL_PARTY_STAT2)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `inFlag` | [E_BTL_PARTY_STAT2](../enums.md#e_btl_party_stat2) | the mark |

**Called by** 5 functions of the game's Blueprints, in `BattleAICommand`, `BattleCharAction`.

*Read in its code.*

### BI_AddFlag2All

Gives everybody a mark of the second kind.

```lua
BI_AddFlag2All(inFlag: E_BTL_PARTY_STAT2)
```

| Takes | Type | |
| --- | --- | --- |
| `inFlag` | [E_BTL_PARTY_STAT2](../enums.md#e_btl_party_stat2) | the mark |

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_AddFlag2SideAll

Gives everybody of a side a mark of the second kind.

```lua
BI_AddFlag2SideAll(side: E_BTL_SIDE, inFlag: E_BTL_PARTY_STAT2)
```

| Takes | Type | |
| --- | --- | --- |
| `side` | [E_BTL_SIDE](../enums.md#e_btl_side) | `"E_BTL_SIDE_PLAYER"` or `"E_BTL_SIDE_ENEMY"` |
| `inFlag` | [E_BTL_PARTY_STAT2](../enums.md#e_btl_party_stat2) | the mark |

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_AddFlagAll

Gives everybody a mark.

```lua
BI_AddFlagAll(inFlag: E_BTL_PARTY_STAT)
```

| Takes | Type | |
| --- | --- | --- |
| `inFlag` | [E_BTL_PARTY_STAT](../enums.md#e_btl_party_stat) | the mark |

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_AddFlagSideAll

Gives everybody of a side a mark.

```lua
BI_AddFlagSideAll(side: E_BTL_SIDE, inFlag: E_BTL_PARTY_STAT)
```

| Takes | Type | |
| --- | --- | --- |
| `side` | [E_BTL_SIDE](../enums.md#e_btl_side) | `"E_BTL_SIDE_PLAYER"` or `"E_BTL_SIDE_ENEMY"` |
| `inFlag` | [E_BTL_PARTY_STAT](../enums.md#e_btl_party_stat) | the mark |

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_CheckBossFlag

Tells whether a boss has a rule of its own, such as "cannot be aimed at" or "does not fall at 0 HP".

```lua
BI_CheckBossFlag(partyIndex: integer, inFlag: E_BTL_BOSS_FLAG) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `inFlag` | [E_BTL_BOSS_FLAG](../enums.md#e_btl_boss_flag) | the rule |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### BI_CheckFlag

Tells whether a fighter has a mark, such as "the protagonist", "in the stock" or "guards".

```lua
BI_CheckFlag(partyIndex: integer, inFlag: E_BTL_PARTY_STAT) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `inFlag` | [E_BTL_PARTY_STAT](../enums.md#e_btl_party_stat) | the mark |

**Gives** boolean

**Called by** 7 functions of the game's Blueprints, in `BattleSkillActionBase`, `BattleCamActorFactory`, `BattleCharAction`.

**See** [`BI_AddFlag`](#bi_addflag), [`BI_CheckFlag2`](#bi_checkflag2)

*Read in its code. Seen in the running game.*

### BI_CheckFlag2

Tells whether a fighter has a mark of the second kind, such as "was hit" or "a guest".

```lua
BI_CheckFlag2(partyIndex: integer, inFlag: E_BTL_PARTY_STAT2) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `inFlag` | [E_BTL_PARTY_STAT2](../enums.md#e_btl_party_stat2) | the mark |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BattleCharAction`.

**See** [`BI_AddFlag2`](#bi_addflag2), [`BI_CheckFlag`](#bi_checkflag)

*Read in its code. Seen in the running game.*

### BI_DelBossFlag

Takes a boss's rule from a fighter.

```lua
BI_DelBossFlag(partyIndex: integer, inFlag: E_BTL_BOSS_FLAG)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `inFlag` | [E_BTL_BOSS_FLAG](../enums.md#e_btl_boss_flag) | the rule |

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_DelFlag

Takes a mark from a fighter.

```lua
BI_DelFlag(partyIndex: integer, inFlag: E_BTL_PARTY_STAT)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `inFlag` | [E_BTL_PARTY_STAT](../enums.md#e_btl_party_stat) | the mark |

**Called by** 4 functions of the game's Blueprints, in `BattleCharAction`.

*Read in its code.*

### BI_DelFlag2

Takes a mark of the second kind from a fighter.

```lua
BI_DelFlag2(partyIndex: integer, inFlag: E_BTL_PARTY_STAT2)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `inFlag` | [E_BTL_PARTY_STAT2](../enums.md#e_btl_party_stat2) | the mark |

**Called by** 3 functions of the game's Blueprints, in `BattleCharAction`.

*From the game's own Blueprints that use it.*

### BI_DelFlag2All

Takes a mark of the second kind from everybody.

```lua
BI_DelFlag2All(inFlag: E_BTL_PARTY_STAT2)
```

| Takes | Type | |
| --- | --- | --- |
| `inFlag` | [E_BTL_PARTY_STAT2](../enums.md#e_btl_party_stat2) | the mark |

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_DelFlag2SideAll

Takes a mark of the second kind from everybody of a side.

```lua
BI_DelFlag2SideAll(side: E_BTL_SIDE, inFlag: E_BTL_PARTY_STAT2)
```

| Takes | Type | |
| --- | --- | --- |
| `side` | [E_BTL_SIDE](../enums.md#e_btl_side) | `"E_BTL_SIDE_PLAYER"` or `"E_BTL_SIDE_ENEMY"` |
| `inFlag` | [E_BTL_PARTY_STAT2](../enums.md#e_btl_party_stat2) | the mark |

**Called by** no Blueprint of the game.

*Read in its code.*

### BI_DelFlagAll

Takes a mark from everybody.

```lua
BI_DelFlagAll(inFlag: E_BTL_PARTY_STAT)
```

| Takes | Type | |
| --- | --- | --- |
| `inFlag` | [E_BTL_PARTY_STAT](../enums.md#e_btl_party_stat) | the mark |

**Called by** 1 function of the game's Blueprints, in `BattleCharAction`.

*Read in its code.*

### BI_DelFlagSideAll

Takes a mark from everybody of a side.

```lua
BI_DelFlagSideAll(side: E_BTL_SIDE, inFlag: E_BTL_PARTY_STAT)
```

| Takes | Type | |
| --- | --- | --- |
| `side` | [E_BTL_SIDE](../enums.md#e_btl_side) | `"E_BTL_SIDE_PLAYER"` or `"E_BTL_SIDE_ENEMY"` |
| `inFlag` | [E_BTL_PARTY_STAT](../enums.md#e_btl_party_stat) | the mark |

**Called by** no Blueprint of the game.

*Read in its code.*
