# A track of a scene that calls functions of actors

`/Script/Project.MovieSceneActorEventTrack`, a kind of `MovieSceneNameableTrack`.

Unreal's own event track, changed by the makers.


## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `bFireEventsWhenForwards` | boolean | whether it calls them while the scene runs forwards and backwards |  |
| `bFireEventsWhenBackwards` | boolean | whether it calls them while the scene runs forwards and backwards |  |
| `EventPosition` | [EFireActorEventsAtPosition](../enums.md#efireactoreventsatposition) | whether it calls them as the frame begins, as it ends, or after actors appeared |  |
| `EventReceivers` | list of [MovieSceneObjectBindingID](../engine/values.md#moviesceneobjectbindingid) | the actors |  |
| `Sections` | list of MovieSceneSection | the calls, by time |  |
