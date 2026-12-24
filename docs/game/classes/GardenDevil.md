# A demon in the Demon Haunt

`/Script/Project.GardenDevil`, a kind of `Actor`.

The place where one demon stands.

| Function | What it does |
| --- | --- |
| [`CalcGardenCameraParam`](#calcgardencameraparam) | Works out how the camera looks at a demon of this height during the talk. |
| [`Despawn`](#despawn) | The Blueprint takes the demon away. |
| [`GetUsedChatMsg`](#getusedchatmsg) | The Blueprint gives what the demon says today. |
| [`SpawnDevil`](#spawndevil) | Does nothing in the retail game. |

### CalcGardenCameraParam

Works out how the camera looks at a demon of this height during the talk.

```lua
CalcGardenCameraParam(TargetHeight: number)
```

| Takes | Type | |
| --- | --- | --- |
| `TargetHeight` | number | how tall it is |

**Called by** 1 function of the game's Blueprints, in `BP_GardenDevil`.

*Read in its code. From the game's own Blueprints that use it.*

### Despawn

The Blueprint takes the demon away.

```lua
Despawn()
```

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### GetUsedChatMsg

The Blueprint gives what the demon says today.

```lua
GetUsedChatMsg() -> GardenRespawnChatInfo
```

**Gives** [GardenRespawnChatInfo](../structs.md#gardenrespawnchatinfo)

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### SpawnDevil

Does nothing in the retail game.

```lua
SpawnDevil()
```

**Called by** 1 function of the game's Blueprints, in `BP_GardenManager`.

*Read in its code.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `m_DevilID` | integer | the demon's number | `BP_GardenDevil`, `BP_GardenManager` |
| `m_IsInitialiationDone` | boolean | whether it is ready | `BP_GardenTalk` |
| `ParamFinal` | [GardenTalkCameraParam](../structs.md#gardentalkcameraparam) | the camera for a talk with it | `BP_GardenDevil` |
| `Params` | [GardenTalkCameraParam](../structs.md#gardentalkcameraparam) | the camera for a small, middle, large and very large demon |  |
| `ParamM` | [GardenTalkCameraParam](../structs.md#gardentalkcameraparam) | the camera for a small, middle, large and very large demon |  |
| `ParamL` | [GardenTalkCameraParam](../structs.md#gardentalkcameraparam) | the camera for a small, middle, large and very large demon |  |
| `ParamLL` | [GardenTalkCameraParam](../structs.md#gardentalkcameraparam) | the camera for a small, middle, large and very large demon |  |
