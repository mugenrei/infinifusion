# Blueprints: Title / ActivityStart

How to call or watch them is under [the game's classes](../classes.md).

### BP_ActivityStartDataLoader_C

Loads the save one of the console's activities starts with. It also has the functions of [`SaveLoadBase`](../classes/SaveLoadBase.md).

`/Game/Blueprints/Title/ActivityStart/BP_ActivityStartDataLoader.BP_ActivityStartDataLoader_C`, a kind of `SaveLoadBase`.

```lua
private_DataLoad()
private_LoadHeader()
StartLoad()
IsComplete() -> IsEnd: boolean
IsSuccessed() -> IsEnd: boolean
```
