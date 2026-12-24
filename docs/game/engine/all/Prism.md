# Prism

Every function of Unreal's module `Prism` in the game, with what it takes and gives. `--` marks those the game's own Blueprints use.

## PrismFunctionLibrary

A kind of `BlueprintFunctionLibrary`. `unreal.prism`.

```lua
AddMessage(Key: string, Value: string)
PushMessage(EventId: string, EventName: string)
SetActive(bActive: boolean)
SetInFocus(bInFocus: boolean)
```
