# Blueprints: Mission

How to call or watch them is under [the game's classes](../classes.md).

### BP_MissionComplete_C

A quest that is done: its window and what the player gets.

`/Game/Blueprints/Mission/BP_MissionComplete.BP_MissionComplete_C`, a kind of `BP_MissionEventBase_C`.

```lua
Evt_EndResultCover()
Evt_EndResult()
CalcMissionCompleteDelete()
StartResult() -> Output_Get: BP_ResultMain_C
```

### BP_MissionEventBase_C

A quest that is done: its window and what the player gets.

`/Game/Blueprints/Mission/BP_MissionEventBase.BP_MissionEventBase_C`, a kind of `MissionEventBase`.

```lua
SetBtlResult(sw: boolean)
EndEvent()
EndResult()
```
