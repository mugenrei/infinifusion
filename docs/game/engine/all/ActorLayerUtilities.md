# ActorLayerUtilities

Every function of Unreal's module `ActorLayerUtilities` in the game, with what it takes and gives. `--` marks those the game's own Blueprints use.

## LayersBlueprintLibrary

A kind of `BlueprintFunctionLibrary`. `unreal.layers`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Plugins/ActorLayerUtilities/ULayersBlueprintLibrary?application_version=4.27).

```lua
AddActorToLayer(InActor: Actor, Layer: ActorLayer)
GetActors(ActorLayer: ActorLayer) -> list of Actor
RemoveActorFromLayer(InActor: Actor, Layer: ActorLayer)
```

Values: [`ActorLayer`](../values.md#actorlayer).
