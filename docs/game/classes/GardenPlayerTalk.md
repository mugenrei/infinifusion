# The Nahobino's own talks

`/Script/Project.GardenPlayerTalk`, a kind of `ActorComponent`.

The talks on the bench of the Demon Haunt, with Aogami or Tsukuyomi. The Blueprint is `BP_Garden_PlayerTalk_C`.

| Function | What it does |
| --- | --- |
| [`BuildPlayerTalkData`](#buildplayertalkdata) | Looks which talks there are now, by what happened in the story. |
| [`EvaluatePlayerPowerUpAmount`](#evaluateplayerpowerupamount) | Gives how many points a talk gives: 3, or less if the stats cannot take more. |
| [`HasPlayOnceTalkQueued`](#hasplayoncetalkqueued) | Tells whether one waits that happens only once. |
| [`HasPowerUpTalkQueued`](#haspoweruptalkqueued) | Tells whether one waits that gives points to spend. |

### BuildPlayerTalkData

Looks which talks there are now, by what happened in the story.

```lua
BuildPlayerTalkData(GardenType: E_RYUKETSU_GARDEN_TYPE)
```

| Takes | Type | |
| --- | --- | --- |
| `GardenType` | [E_RYUKETSU_GARDEN_TYPE](../enums.md#e_ryuketsu_garden_type) | the kind of haunt |

**Called by** 1 function of the game's Blueprints, in `BP_Garden_PlayerTalk`.

*Read in its code. From the game's own Blueprints that use it.*

### EvaluatePlayerPowerUpAmount

Gives how many points a talk gives: 3, or less if the stats cannot take more.

```lua
EvaluatePlayerPowerUpAmount() -> integer
```

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_Garden_PlayerTalk`.

*Read in its code. From the game's own Blueprints that use it.*

### HasPlayOnceTalkQueued

Tells whether one waits that happens only once.

```lua
HasPlayOnceTalkQueued() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_Garden_PlayerTalk`.

*From the game's own Blueprints that use it.*

### HasPowerUpTalkQueued

Tells whether one waits that gives points to spend.

```lua
HasPowerUpTalkQueued() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_Garden_PlayerTalk`.

*From the game's own Blueprints that use it.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `RepeatableTalkList` | map of integer to [GardenPlayerTalkData](../structs.md#gardenplayertalkdata) | talks with Aogami that can come again | `BP_Garden_PlayerTalk` |
| `PlayOnceTalkList` | map of integer to [GardenPlayerTalkData](../structs.md#gardenplayertalkdata) | those that come once | `BP_Garden_PlayerTalk` |
| `PowerUpTalkList` | map of integer to [GardenPlayerTalkData](../structs.md#gardenplayertalkdata) | those in which the Nahobino grows stronger | `BP_Garden_PlayerTalk` |
| `ChosenRepeatableTalkIndex` | integer | which one was drawn; -1 none | `BP_Garden_PlayerTalk` |
