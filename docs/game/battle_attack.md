# What an attack is

`smtvv.battle_attack`, the game's `BPL_BattleAttack`.

Questions about an attack in a battle, before it happens. A mod can make one with `MakeUpBattleAttackData`.

| Function | What it does |
| --- | --- |
| [`BtlAttackCheckAttr`](#btlattackcheckattr) | Tells whether an attack has an element. |
| [`BtlAttackGetTekiseiValue`](#btlattackgettekiseivalue) | Tells the potential that counts for an attack, and which one it is. |
| [`BtlAttackIsHaveAtrAttr`](#btlattackishaveatrattr) | Tells whether an attack has an element, and remembers it as the one that counts. |
| [`BtlAttackIsMasicalAttack`](#btlattackismasicalattack) | Tells whether an attack deals damage with magic. |
| [`BtlAttackIsPhysicalAttack`](#btlattackisphysicalattack) | Tells whether an attack deals damage with strength or has the physical element. |
| [`BtlAttackIsRecome`](#btlattackisrecome) | Tells whether it is a skill that brings somebody back to life. |
| [`BtlAttackIsRecoverySkill`](#btlattackisrecoveryskill) | Tells whether it is a skill that heals. |
| [`BtlAttackIsSummon`](#btlattackissummon) | Tells whether it is a skill that calls somebody. |
| [`MakeUpBattleAttackData`](#makeupbattleattackdata) | Makes the description of an attack for somebody. |

### BtlAttackCheckAttr

Tells whether an attack has an element.

```lua
smtvv.battle_attack.BtlAttackCheckAttr(pData: BtlAttack, checkAttr: E_ATTRIBUTE_TYPE) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `pData` | [BtlAttack](structs.md#btlattack) | the attack |
| `checkAttr` | [E_ATTRIBUTE_TYPE](enums.md#e_attribute_type) | the element |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### BtlAttackGetTekiseiValue

Tells the potential that counts for an attack, and which one it is.

```lua
smtvv.battle_attack.BtlAttackGetTekiseiValue(Player: BtlParty, pData: BtlAttack, checkType: E_SKILL_TEKISEI_EFT_TYPE) -> retValue: integer, retCateg: E_SKILL_TEKISEI_CATEGORY
```

| Takes | Type | |
| --- | --- | --- |
| `Player` | [BtlParty](structs.md#btlparty) | who acts, a unit of the battle |
| `pData` | [BtlAttack](structs.md#btlattack) | the attack |
| `checkType` | [E_SKILL_TEKISEI_EFT_TYPE](enums.md#e_skill_tekisei_eft_type) | what for, such as the damage or the MP |

**Gives** `retValue` (integer), `retCateg` ([E_SKILL_TEKISEI_CATEGORY](enums.md#e_skill_tekisei_category))

**Called by** no Blueprint of the game.

*Read in its code.*

### BtlAttackIsHaveAtrAttr

Tells whether an attack has an element, and remembers it as the one that counts.

```lua
smtvv.battle_attack.BtlAttackIsHaveAtrAttr(pData: BtlAttack, inAttr: E_ATTRIBUTE_TYPE) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `pData` | [BtlAttack](structs.md#btlattack) | the attack |
| `inAttr` | [E_ATTRIBUTE_TYPE](enums.md#e_attribute_type) | the element |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### BtlAttackIsMasicalAttack

Tells whether an attack deals damage with magic.

```lua
smtvv.battle_attack.BtlAttackIsMasicalAttack(pData: BtlAttack) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `pData` | [BtlAttack](structs.md#btlattack) | the attack |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### BtlAttackIsPhysicalAttack

Tells whether an attack deals damage with strength or has the physical element.

```lua
smtvv.battle_attack.BtlAttackIsPhysicalAttack(pData: BtlAttack) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `pData` | [BtlAttack](structs.md#btlattack) | the attack |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### BtlAttackIsRecome

Tells whether it is a skill that brings somebody back to life.

```lua
smtvv.battle_attack.BtlAttackIsRecome(pData: BtlAttack) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `pData` | [BtlAttack](structs.md#btlattack) | the attack |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### BtlAttackIsRecoverySkill

Tells whether it is a skill that heals.

```lua
smtvv.battle_attack.BtlAttackIsRecoverySkill(pData: BtlAttack) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `pData` | [BtlAttack](structs.md#btlattack) | the attack |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### BtlAttackIsSummon

Tells whether it is a skill that calls somebody.

```lua
smtvv.battle_attack.BtlAttackIsSummon(pData: BtlAttack) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `pData` | [BtlAttack](structs.md#btlattack) | the attack |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### MakeUpBattleAttackData

Makes the description of an attack for somebody.

```lua
smtvv.battle_attack.MakeUpBattleAttackData(Player: BtlParty) -> BtlAttack
```

| Takes | Type | |
| --- | --- | --- |
| `Player` | [BtlParty](structs.md#btlparty) | who acts, a unit of the battle |

**Gives** [BtlAttack](structs.md#btlattack)

**Called by** 2 functions of the game's Blueprints, in `BattleCharAction`.

*From the game's own Blueprints that use it.*
