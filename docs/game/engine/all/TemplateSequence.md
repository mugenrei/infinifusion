# TemplateSequence

Every function of Unreal's module `TemplateSequence` in the game, with what it takes and gives. `--` marks those the game's own Blueprints use.

## TemplateSequenceActor

A kind of [`Actor`](Engine.md#actor). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Plugins/TemplateSequence/ATemplateSequenceActor?application_version=4.27).

```lua
GetSequence() -> TemplateSequence
GetSequencePlayer() -> TemplateSequencePlayer
LoadSequence() -> TemplateSequence
SetBinding(Actor: Actor, bOverridesDefault: boolean)
SetSequence(InSequence: TemplateSequence)
```

## TemplateSequencePlayer

A kind of [`MovieSceneSequencePlayer`](MovieScene.md#moviescenesequenceplayer). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Plugins/TemplateSequence/UTemplateSequencePlayer?application_version=4.27).

```lua
CreateTemplateSequencePlayer(TemplateSequence: TemplateSequence, Settings: MovieSceneSequencePlaybackSettings) -> TemplateSequencePlayer, OutActor: TemplateSequenceActor
```

Values: [`MovieSceneSequencePlaybackSettings`](../values.md#moviescenesequenceplaybacksettings).
