# Blueprints: Sound

How to call or watch them is under [the game's classes](../classes.md).

### BPC_MapSoundSelector_C

Chooses the map's music and sounds as the map starts. It also has the functions of [`MapSoundSelectorBase`](../classes/MapSoundSelectorBase.md).

`/Game/Blueprints/Sound/BPC_MapSoundSelector.BPC_MapSoundSelector_C`, a kind of `MapSoundSelectorBase`.

```lua
InitMapSoundSelector(bEventRunning: boolean)
InitMapENV()
InitMapBGM()
```

### BPC_ResidentSound_C

A sound that stays with an object.

`/Game/Blueprints/Sound/BPC_ResidentSound.BPC_ResidentSound_C`, a kind of `SceneComponent`.

```lua
Stop()
Play()
```
