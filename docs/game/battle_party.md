# Fighters, by their data

`smtvv.battle_party`, the game's `BPL_BattleParty`.

Answers about a fighter in a battle from their data (`BtlParty`, which `BattlePartySystem` keeps).

| Function | What it does |
| --- | --- |
| [`BattleCommandSetAttack`](#battlecommandsetattack) | Makes the command "attack that target". |
| [`BattleCommandSetSkill`](#battlecommandsetskill) | Makes the command "use this skill on that target". |
| [`BattlePartyAttributeHit`](#battlepartyattributehit) | Tells whether a fighter's shield or skill blocks, drains or repels an element right now. |
| [`BattlePartyCanCounter`](#battlepartycancounter) | Tells whether a fighter can strike back at another one. |
| [`BattlePartyGetAidCounter`](#battlepartygetaidcounter) | Tells one of a fighter's counters: how many steps a stat is raised, how long a shield stays, … |
| [`BattlePartyGetAidCounterMaxValue`](#battlepartygetaidcountermaxvalue) | Tells the highest value a counter can have. |
| [`BattlePartyGetAidCounterMinValue`](#battlepartygetaidcounterminvalue) | Tells the lowest value a counter can have. |
| [`BattlePartyGetSkillCost`](#battlepartygetskillcost) | Tells the MP a skill costs a fighter, with what is changed for the moment. |
| [`BattlePartyGetSkillList`](#battlepartygetskilllist) | Lists the skills a fighter has in the battle. |
| [`BattlePartyGetTekiseiValue`](#battlepartygettekiseivalue) | Tells a fighter's potential. |
| [`BattlePartyIsHero`](#battlepartyishero) | Tells whether a fighter is the Nahobino or one of their other forms: they have no `NkmIndex`. |
| [`BattlePartyIsItemUseableItemList`](#battlepartyisitemuseableitemlist) | Tells whether the item menu offers an item for a fighter. |
| [`BattlePartyNkmParamSwitch`](#battlepartynkmparamswitch) | Gives a demon's data back with the party's numbers in it. |
| [`BattlePartySetAutoEruptAidCounter`](#battlepartysetautoeruptaidcounter) | Gives a fighter's data back with the counters its automatic skills start with. |
| [`BattlePartySetNowCommand`](#battlepartysetnowcommand) | Gives a fighter's data back with a command in it. |
| [`BattlePartyStockIsExistDeadAny`](#battlepartystockisexistdeadany) | Tells whether somebody among the fighters in the stock has fallen. |

### BattleCommandSetAttack

Makes the command "attack that target".

```lua
smtvv.battle_party.BattleCommandSetAttack(src: BtlParty, targetIndex: integer) -> BtlCommand
```

| Takes | Type | |
| --- | --- | --- |
| `src` | [BtlParty](structs.md#btlparty) | the description so far |
| `targetIndex` | integer | the target's place |

**Gives** [BtlCommand](structs.md#btlcommand)

**Called by** 1 function of the game's Blueprints, in `BattleCommand`.

*From the game's own Blueprints that use it.*

### BattleCommandSetSkill

Makes the command "use this skill on that target".

```lua
smtvv.battle_party.BattleCommandSetSkill(src: BtlParty, SkillId: integer, targetIndex: integer) -> BtlCommand
```

| Takes | Type | |
| --- | --- | --- |
| `src` | [BtlParty](structs.md#btlparty) | the description so far |
| `SkillId` | integer | the skill's number |
| `targetIndex` | integer | the target's place |

**Gives** [BtlCommand](structs.md#btlcommand)

**Called by** 1 function of the game's Blueprints, in `BattleCommand`.

*From the game's own Blueprints that use it.*

### BattlePartyAttributeHit

Tells whether a fighter's shield or skill blocks, drains or repels an element right now.

```lua
smtvv.battle_party.BattlePartyAttributeHit(src: BtlParty, attr: E_ATTRIBUTE_TYPE) -> ret: E_BTL_REFLECT_RES_TYPE, isBarrierHit: boolean
```

| Takes | Type | |
| --- | --- | --- |
| `src` | [BtlParty](structs.md#btlparty) | the description so far |
| `attr` | [E_ATTRIBUTE_TYPE](enums.md#e_attribute_type) |  |

**Gives** what happens to the attack, and whether a shield does it

**Called by** 1 function of the game's Blueprints, in `BPL_BattleDebug`.

*Read in its code. From the game's own Blueprints that use it.*

### BattlePartyCanCounter

Tells whether a fighter can strike back at another one.

```lua
smtvv.battle_party.BattlePartyCanCounter(src: BtlParty, dst: BtlParty) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `src` | [BtlParty](structs.md#btlparty) | who would strike back |
| `dst` | [BtlParty](structs.md#btlparty) | who attacked |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BattleCharAction`.

*Read in its code. From the game's own Blueprints that use it.*

### BattlePartyGetAidCounter

Tells one of a fighter's counters: how many steps a stat is raised, how long a shield stays, …

```lua
smtvv.battle_party.BattlePartyGetAidCounter(src: BtlParty, Type: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `src` | [BtlParty](structs.md#btlparty) | the description so far |
| `Type` | integer | the counter's number |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### BattlePartyGetAidCounterMaxValue

Tells the highest value a counter can have.

```lua
smtvv.battle_party.BattlePartyGetAidCounterMaxValue(Type: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `Type` | integer | the counter's number, up to 147 |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### BattlePartyGetAidCounterMinValue

Tells the lowest value a counter can have.

```lua
smtvv.battle_party.BattlePartyGetAidCounterMinValue(Type: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `Type` | integer | the counter's number, up to 147 |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### BattlePartyGetSkillCost

Tells the MP a skill costs a fighter, with what is changed for the moment.

```lua
smtvv.battle_party.BattlePartyGetSkillCost(src: BtlParty, SkillId: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `src` | [BtlParty](structs.md#btlparty) | the description so far |
| `SkillId` | integer | the skill's number |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### BattlePartyGetSkillList

Lists the skills a fighter has in the battle.

```lua
smtvv.battle_party.BattlePartyGetSkillList(src: BtlParty) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `src` | [BtlParty](structs.md#btlparty) | the description so far |

**Gives** list of integer

**Called by** no Blueprint of the game.

*Read in its code.*

### BattlePartyGetTekiseiValue

Tells a fighter's potential.

```lua
smtvv.battle_party.BattlePartyGetTekiseiValue(src: BtlParty, categ: E_SKILL_TEKISEI_CATEGORY) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `src` | [BtlParty](structs.md#btlparty) | the description so far |
| `categ` | [E_SKILL_TEKISEI_CATEGORY](enums.md#e_skill_tekisei_category) |  |

**Gives** -9 to 9; -9 also for `"E_SKILL_TEKISEI_CATEGORY_INVALID"`

**Called by** no Blueprint of the game.

*Read in its code.*

### BattlePartyIsHero

Tells whether a fighter is the Nahobino or one of their other forms: they have no `NkmIndex`.

```lua
smtvv.battle_party.BattlePartyIsHero(Actor: BtlParty) -> boolean, Actor: BtlParty
```

| Takes | Type | |
| --- | --- | --- |
| `Actor` | [BtlParty](structs.md#btlparty) |  |

**Gives** boolean, `Actor` ([BtlParty](structs.md#btlparty))

**Called by** no Blueprint of the game.

*Read in its code.*

### BattlePartyIsItemUseableItemList

Tells whether the item menu offers an item for a fighter.

```lua
smtvv.battle_party.BattlePartyIsItemUseableItemList(Actor: BtlParty, ItemId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Actor` | [BtlParty](structs.md#btlparty) |  |
| `ItemId` | integer | the item's number |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BattleCommand`.

*Read in its code. From the game's own Blueprints that use it.*

### BattlePartyNkmParamSwitch

Gives a demon's data back with the party's numbers in it.

```lua
smtvv.battle_party.BattlePartyNkmParamSwitch(pNkmData: BtlParty, IsNahobino: boolean) -> BtlParty
```

| Takes | Type | |
| --- | --- | --- |
| `pNkmData` | [BtlParty](structs.md#btlparty) |  |
| `IsNahobino` | boolean |  |

**Gives** [BtlParty](structs.md#btlparty)

> [!WARNING]
> It changes a copy, not the fighter.

**Called by** no Blueprint of the game.

*Read in its code.*

### BattlePartySetAutoEruptAidCounter

Gives a fighter's data back with the counters its automatic skills start with.

```lua
smtvv.battle_party.BattlePartySetAutoEruptAidCounter(src: BtlParty) -> BtlParty
```

| Takes | Type | |
| --- | --- | --- |
| `src` | [BtlParty](structs.md#btlparty) | the description so far |

**Gives** [BtlParty](structs.md#btlparty)

> [!WARNING]
> It changes a copy, not the fighter.

**Called by** no Blueprint of the game.

*Read in its code.*

### BattlePartySetNowCommand

Gives a fighter's data back with a command in it.

```lua
smtvv.battle_party.BattlePartySetNowCommand(src: BtlParty, Cmd: BtlCommand) -> BtlParty
```

| Takes | Type | |
| --- | --- | --- |
| `src` | [BtlParty](structs.md#btlparty) | the description so far |
| `Cmd` | [BtlCommand](structs.md#btlcommand) | what the fighter should do, from `BattleCommandSetSkill` or `BattleCommandSetAttack` |

**Gives** [BtlParty](structs.md#btlparty)

> [!WARNING]
> It changes a copy, not the fighter.

**Called by** no Blueprint of the game.

*Read in its code.*

### BattlePartyStockIsExistDeadAny

Tells whether somebody among the fighters in the stock has fallen.

```lua
smtvv.battle_party.BattlePartyStockIsExistDeadAny(partyArray: list of BtlParty) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `partyArray` | list of [BtlParty](structs.md#btlparty) | the fighters to choose from, as `GetSideIsInFieldPartyData` gives them |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*
