# Work beside the battle

`/Script/Project.BattleAsyncTaskWorkComponent`, a kind of `BattleActorComponentBase`.

Works out the marks of the skill menu while the battle goes on, on another thread.

| Function | What it does |
| --- | --- |
| [`MakeSettleCriticalWork`](#makesettlecriticalwork) | Begins to work out what the skill menu shows of a fighter's skills, as `async_lib.SettleCriticalFunc` does. |

### MakeSettleCriticalWork

Begins to work out what the skill menu shows of a fighter's skills, as `async_lib.SettleCriticalFunc` does.

```lua
MakeSettleCriticalWork(BattleMain: BattleMainWorkBase, Player: BtlParty, Enemy: list of BtlParty, partyAll: list of BtlParty)
```

| Takes | Type | |
| --- | --- | --- |
| `BattleMain` | BattleMainWorkBase | the battle |
| `Player` | [BtlParty](../structs.md#btlparty) | the fighter whose turn it is |
| `Enemy` | list of [BtlParty](../structs.md#btlparty) | the enemies |
| `partyAll` | list of [BtlParty](../structs.md#btlparty) | everybody on the player's side |

**Called by** 1 function of the game's Blueprints, in `BattleCharAction`.

*Read in its code. From the game's own Blueprints that use it.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `m_IsFinished` | boolean | whether the work is done | `BattleAsyncWork` |
| `m_Result` | list of [SkillCriticalValueOne](../structs.md#skillcriticalvalueone) | what came out of it: a row for each enemy, and one for all together | `BattleAsyncWork` |
