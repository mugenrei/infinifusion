# A talk in the Demon Haunt

`/Script/Project.GardenTalk`, a kind of `Actor`.

One demon that can be talked to: what it says and what it gives. The Blueprint is `BP_GardenTalk_C`. By which rules it gives something is in [the rules of the Demon Haunt](../rules/demon-haunt.md).

| Function | What it does |
| --- | --- |
| [`BuildGardenResultData`](#buildgardenresultdata) | Raises the demon's values after a talk. |
| [`BuildMessageData`](#buildmessagedata) | Takes over what the demon can say. |
| [`Debug_PickItemReward`](#debug_pickitemreward) | A help for the makers; always false in the retail game. |
| [`Initialize`](#initialize) | Reads the numbers it needs. |
| [`PickChatMessage`](#pickchatmessage) | Draws what it says today. It avoids what others say already. |
| [`PickItemMessage`](#pickitemmessage) | Draws what it says before it gives something. |
| [`PickItemReward`](#pickitemreward) | Draws the item it gives. |
| [`PickParameter`](#pickparameter) | Draws a stat and raises it. |
| [`PickPowerUpMessage`](#pickpowerupmessage) | Draws what it says before it grows stronger. |
| [`PickPowerUpReward`](#pickpowerupreward) | Draws whether a talk to grow stronger gives a skill instead of a stat. |
| [`PickSkillTekisei`](#pickskilltekisei) | Draws a skill potential and raises it by 1. |
| [`Respawn_SetChatMessage`](#respawn_setchatmessage) | Gives a demon that was away for a moment the same words again. |

### BuildGardenResultData

Raises the demon's values after a talk.

```lua
BuildGardenResultData(NkmIndex: integer, IsPowerUpMessage: boolean) -> GardenResultData: GardenResultData
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's number in the party |
| `IsPowerUpMessage` | boolean | true for a talk to grow stronger, false for the one of trust |

**Gives** what was raised

**Called by** 1 function of the game's Blueprints, in `BP_GardenTalk`.

*Read in its code. From the game's own Blueprints that use it.*

### BuildMessageData

Takes over what the demon can say.

```lua
BuildMessageData(DevilID: integer, UNQData: GardenUniqueDevilMsgData, SPTData: GardenSpeechTypeMsgData) -> boolean, UNQData: GardenUniqueDevilMsgData, SPTData: GardenSpeechTypeMsgData
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the demon |
| `UNQData` | [GardenUniqueDevilMsgData](../structs.md#gardenuniquedevilmsgdata) | its own words |
| `SPTData` | [GardenSpeechTypeMsgData](../structs.md#gardenspeechtypemsgdata) | the words of its way of speaking |

**Gives** false if the demon has neither

**Called by** 1 function of the game's Blueprints, in `BP_GardenTalk`.

*Read in its code. From the game's own Blueprints that use it.*

### Debug_PickItemReward

A help for the makers; always false in the retail game.

```lua
Debug_PickItemReward(DevilLevel: integer, RepeatCount: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `DevilLevel` | integer |  |
| `RepeatCount` | integer | how often |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_GardenTalk`.

*Read in its code.*

### Initialize

Reads the numbers it needs.

```lua
Initialize()
```

**Called by** 1 function of the game's Blueprints, in `BP_GardenTalk`.

*Read in its code. From the game's own Blueprints that use it.*

### PickChatMessage

Draws what it says today. It avoids what others say already.

```lua
PickChatMessage(UsedGardenMessages: list of GardenSPTData, CurrentGardenArea: integer, ValidPhases: list of integer) -> boolean, UsedGardenMessages: list of GardenSPTData, CurrentGardenArea: integer, ValidPhases: list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `UsedGardenMessages` | list of [GardenSPTData](../structs.md#gardensptdata) | what others say already |
| `CurrentGardenArea` | integer | the kind of haunt |
| `ValidPhases` | list of integer | the times of the story that fit |

**Gives** whether there was anything, and the list of what is taken

**Called by** 1 function of the game's Blueprints, in `BP_GardenTalk`.

*Read in its code. From the game's own Blueprints that use it.*

### PickItemMessage

Draws what it says before it gives something.

```lua
PickItemMessage(ChosenItemMessage: GardenMsgData, ChosenItemMessageIndex: integer) -> boolean, ChosenItemMessage: GardenMsgData, ChosenItemMessageIndex: integer
```

| Takes | Type | |
| --- | --- | --- |
| `ChosenItemMessage` | [GardenMsgData](../structs.md#gardenmsgdata) | filled with the message |
| `ChosenItemMessageIndex` | integer | filled with its number |

**Gives** whether there was anything, the message and its number

**Called by** 1 function of the game's Blueprints, in `BP_GardenTalk`.

*Read in its code. From the game's own Blueprints that use it.*

### PickItemReward

Draws the item it gives.

```lua
PickItemReward(DevilLevel: integer, ChosenItemID: integer, ChosenItemNum: integer) -> boolean, ChosenItemID: integer, ChosenItemNum: integer
```

| Takes | Type | |
| --- | --- | --- |
| `DevilLevel` | integer | the demon's level |
| `ChosenItemID` | integer | filled with the item |
| `ChosenItemNum` | integer | filled with how many |

**Gives** whether there was one, the item and how many

**Called by** 1 function of the game's Blueprints, in `BP_GardenTalk`.

*Read in its code. From the game's own Blueprints that use it.*

### PickParameter

Draws a stat and raises it.

```lua
PickParameter(NkmIndex: integer, IsPowerUpMessage: boolean) -> ChosenParameterType: E_ABILITY_TYPE, ParameterName: text, Amount: integer, OldParameterValue: integer, NewParameterValue: integer
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's number in the party |
| `IsPowerUpMessage` | boolean | true for a talk to grow stronger, false for the one of trust |

**Gives** which stat, its name, by how much, before and after

**Called by** no Blueprint of the game.

*Read in its code.*

### PickPowerUpMessage

Draws what it says before it grows stronger.

```lua
PickPowerUpMessage(ChosenPowerMessage: GardenMsgData, ChosenPowerMessageIndex: integer) -> boolean, ChosenPowerMessage: GardenMsgData, ChosenPowerMessageIndex: integer
```

| Takes | Type | |
| --- | --- | --- |
| `ChosenPowerMessage` | [GardenMsgData](../structs.md#gardenmsgdata) | filled with the message |
| `ChosenPowerMessageIndex` | integer | filled with its number |

**Gives** whether there was anything, the message and its number

**Called by** 1 function of the game's Blueprints, in `BP_GardenTalk`.

*Read in its code. From the game's own Blueprints that use it.*

### PickPowerUpReward

Draws whether a talk to grow stronger gives a skill instead of a stat.

```lua
PickPowerUpReward(NkmIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's number in the party |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### PickSkillTekisei

Draws a skill potential and raises it by 1.

```lua
PickSkillTekisei(NkmIndex: integer) -> boolean, ChosenSkillTekiseiType: E_SKILL_TEKISEI_CATEGORY, SkillTekiseiName: text, Amount: integer, OldSkillTekiseiValue: integer, NewSkillTekiseiValue: integer
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's number in the party |

**Gives** whether one could rise, which, its name, by how much, before and after

**Called by** no Blueprint of the game.

*Read in its code.*

### Respawn_SetChatMessage

Gives a demon that was away for a moment the same words again.

```lua
Respawn_SetChatMessage(UsedGardenMessages: list of GardenSPTData, CurrentGardenArea: integer, ValidPhases: list of integer) -> boolean, UsedGardenMessages: list of GardenSPTData, CurrentGardenArea: integer, ValidPhases: list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `UsedGardenMessages` | list of [GardenSPTData](../structs.md#gardensptdata) | what others say already |
| `CurrentGardenArea` | integer | the kind of haunt |
| `ValidPhases` | list of integer | the times of the story that fit |

**Gives** boolean, `UsedGardenMessages` (list of [GardenSPTData](../structs.md#gardensptdata)), `CurrentGardenArea` (integer), `ValidPhases` (list of integer)

**Called by** 1 function of the game's Blueprints, in `BP_GardenTalk`.

*Read in its code. From the game's own Blueprints that use it.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `m_SpotType` | integer | what the demon does at its place |  |
| `m_DevilID` | integer | the demon you talk to | `BP_GardenTalk` |
| `m_UsedChatIndex` | integer | which chat was drawn | `BP_GardenDevil`, `BP_GardenTalk` |
| `m_ChosenChatMsgData` | [GardenChatMsgData](../structs.md#gardenchatmsgdata) | that chat | `BP_GardenDevil`, `BP_GardenTalk` |
| `m_TrustMsgData` | [GardenMsgData](../structs.md#gardenmsgdata) | its talk of trust | `BP_GardenTalk` |
| `m_PowerUpMsgData` | list of [GardenMsgData](../structs.md#gardenmsgdata) | its talks of growing stronger |  |
| `m_ItemMsgData` | list of [GardenMsgData](../structs.md#gardenmsgdata) | its talks with a gift |  |
| `m_TributeMsgData` | [GardenTributeMsgData](../structs.md#gardentributemsgdata) | what it says to a gift of yours | `BP_GardenTalk` |
| `m_ChatMsgData` | list of [GardenChatMsgData](../structs.md#gardenchatmsgdata) | its chats | `BP_GardenTalk` |
| `m_GardenSPTData` | [GardenSPTData](../structs.md#gardensptdata) | how it speaks, and which of those texts was drawn | `BP_GardenTalk` |
| `m_PowerUpDebugMsgData` | list of [GardenMsgData](../structs.md#gardenmsgdata) | the same for the makers' test menu | `BP_GardenTalk` |
| `m_ItemDebugMsgData` | list of [GardenMsgData](../structs.md#gardenmsgdata) | the same for the makers' test menu | `BP_GardenTalk` |
