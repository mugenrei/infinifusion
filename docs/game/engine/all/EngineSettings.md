# EngineSettings

Every function of Unreal's module `EngineSettings` in the game, with what it takes and gives. `--` marks those the game's own Blueprints use.

## GameMapsSettings

A kind of [`Object`](CoreUObject.md#object). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/EngineSettings/UGameMapsSettings?application_version=4.27).

```lua
GetGameMapsSettings() -> GameMapsSettings
GetSkipAssigningGamepadToPlayer1() -> boolean
SetSkipAssigningGamepadToPlayer1(bSkipFirstPlayer: boolean)
```
