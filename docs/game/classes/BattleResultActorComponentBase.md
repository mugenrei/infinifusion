# The results of a battle

`/Script/Project.BattleResultActorComponentBase`, a kind of `ActorComponent`.

The part `BattleResult` of the battle keeps what was won and gives it to the party. The amounts themselves come from `GetExpMakkaItem` of [`BattleCalcBase`](BattleCalcBase.md).

```lua
local battle = unreal.class("/Game/Blueprints/Battle/FrameWork/Actors/BattleMain.BattleMain_C")

-- Twice the experience and three times the Macca, in every battle.
battle.BP_StepFuncSetReady.on("pre", function(call)
    local results = unreal.object.get(call.self, "BattleResult")
    unreal.object.call(results, "SetExpRate", 2)
    unreal.object.call(results, "SetMakkaRate", 3)
end)
```

| Function | What it does |
| --- | --- |
| [`BattleDataApllyPartyData`](#battledataapllypartydata) | Gives everybody's HP, MP and ailments after the battle back to the party. |
| [`BattleDataApllyPartyOne`](#battledataapllypartyone) | Gives the HP, MP and ailments of one fighter back to the party. Somebody who fell comes back with none left. |
| [`ClearResultData`](#clearresultdata) | Empties the amounts. |
| [`SetExpRate`](#setexprate) | Multiplies the experience of this battle. Each battle starts with 1. |
| [`SetMakkaRate`](#setmakkarate) | Multiplies the Macca of this battle. Each battle starts with 1. |
| [`SetPlayerPartyIndex`](#setplayerpartyindex) | Notes which of the four places each of the party's demons has after the battle. |
| [`SetResultData`](#setresultdata) | Takes over the amounts of the battle, times the two rates. |

### BattleDataApllyPartyData

Gives everybody's HP, MP and ailments after the battle back to the party.

```lua
BattleDataApllyPartyData(partyArray: list of BtlParty) -> partyArray: list of BtlParty
```

| Takes | Type | |
| --- | --- | --- |
| `partyArray` | list of [BtlParty](../structs.md#btlparty) | the fighters |

**Gives** `partyArray` (list of [BtlParty](../structs.md#btlparty))

**Called by** 1 function of the game's Blueprints, in `BattleResult`.

*From the game's own Blueprints that use it.*

### BattleDataApllyPartyOne

Gives the HP, MP and ailments of one fighter back to the party. Somebody who fell comes back with none left.

```lua
BattleDataApllyPartyOne() -> src: BtlParty
```

**Gives** `src` ([BtlParty](../structs.md#btlparty))

**Called by** no Blueprint of the game.

*Read in its code.*

### ClearResultData

Empties the amounts.

```lua
ClearResultData() -> BtlResultData, src: BtlResultData
```

**Gives** [BtlResultData](../structs.md#btlresultdata), `src` ([BtlResultData](../structs.md#btlresultdata))

**Called by** 1 function of the game's Blueprints, in `BattleResult`.

*Read in its code. From the game's own Blueprints that use it.*

### SetExpRate

Multiplies the experience of this battle. Each battle starts with 1.

```lua
SetExpRate(rate: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `rate` | integer | how many times as much; 0 and 1 change nothing |

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### SetMakkaRate

Multiplies the Macca of this battle. Each battle starts with 1.

```lua
SetMakkaRate(rate: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `rate` | integer | how many times as much; 0 and 1 change nothing |

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### SetPlayerPartyIndex

Notes which of the four places each of the party's demons has after the battle.

```lua
SetPlayerPartyIndex(partyArray: list of BtlParty, panelorder: list of integer) -> boolean, partyArray: list of BtlParty, panelorder: list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyArray` | list of [BtlParty](../structs.md#btlparty) | the fighters |
| `panelorder` | list of integer | the order of the party's panels |

**Gives** boolean, `partyArray` (list of [BtlParty](../structs.md#btlparty)), `panelorder` (list of integer)

**Called by** 1 function of the game's Blueprints, in `BattleResult`.

*Read in its code. From the game's own Blueprints that use it.*

### SetResultData

Takes over the amounts of the battle, times the two rates.

```lua
SetResultData(oldResultData: BtlResultData)
```

| Takes | Type | |
| --- | --- | --- |
| `oldResultData` | [BtlResultData](../structs.md#btlresultdata) | experience, Macca and items |

**Called by** 1 function of the game's Blueprints, in `BattleResult`.

*Read in its code. From the game's own Blueprints that use it.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `m_NewReslutData` | [ResultData](../structs.md#resultdata) | what the battle brought | `BattleResult` |
| `m_EXPRate` | integer | how many times the experience and the Macca count; 1 in the game |  |
| `m_MakkaRate` | integer | how many times the experience and the Macca count; 1 in the game |  |
