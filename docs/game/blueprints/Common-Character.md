# Blueprints: Common / Character

How to call or watch them is under [the game's classes](../classes.md).

### BPI_PlayerManager_C

Answered by `PlayerManager`, `ProjectGameInstance`.

`/Game/Blueprints/Common/Character/BPI_PlayerManager.BPI_PlayerManager_C`, a kind of `Interface`.

```lua
BPI_SetGamePlayer(In: list of Pawn)
BPI_GetGamePlayer() -> list: list of Pawn
BPI_SetDeactiveLocation(PlayerType: E_PLAYER_MANAGER_TYPE, Location: Transform)
BPI_GetDeactiveLocation(PlayerType: E_PLAYER_MANAGER_TYPE) -> Location: Transform
BPI_SetActive(PlayerType: E_PLAYER_MANAGER_TYPE, Active: boolean)
BPI_GetActive(PlayerType: E_PLAYER_MANAGER_TYPE) -> IsActive: boolean
BPI_GetContlrolActivePawn() -> Pawn: PlayerBase_C, Type: E_PLAYER_MANAGER_TYPE
BPI_SetContlrolActivePawn(Pawn: PlayerBase_C, Type: E_PLAYER_MANAGER_TYPE)
```

### PlayerManager_C

Which figure the player steers now, and exchanging it.

`/Game/Blueprints/Common/Character/PlayerManager.PlayerManager_C`, a kind of `ActorComponent`.

```lua
PlayerLoad()
SetStartPlayer()
DetachEventTrigger()
AttachEventTrigger()
MoveEventTrigger(Transform: Transform, Sweep: boolean)
GetEventTrigger() -> EventTrigger: BP_PlayerPawnEventTrigger_C
IsEventTriggerAttached() -> IsAttached: boolean
DetachLookTrigger()
AttachLookTrigger()
DisableEventTrigger()
EnableEventTrigger()
GetEventTriggerSize() -> Radius: number, HalfHeight: number
```
