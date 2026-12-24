# Blueprints: Map / OptionBrightness

How to call or watch them is under [the game's classes](../classes.md).

### BPC_OptionFieldBrightnessCtrl_C

The brightness of the map from the player's options.

`/Game/Blueprints/Map/OptionBrightness/BPC_OptionFieldBrightnessCtrl.BPC_OptionFieldBrightnessCtrl_C`, a kind of `ActorComponent`.

```lua
MultiplyBrightness()
MultiplyBrightness_SelectPP(PostProcess: PostProcessVolume)
ResetBrightness()
SetOptionBrightnessActive(Active: boolean)
GetDefaultGainColor(Info: OptionFieldBrightnessPP_st) -> Color: Vector4
OnMainEnvLevelLoaded()
OnSpecialEnvLevelLoaded()
OnAreaEnvLevelLoaded()
OnBattleEnvLevelLoaded()
OnEnvLevelLoaded_Base(Level: LevelStreaming)
UpdateBrightnessVolume()
OnGardenEnvLevelLoaded()
```

### BPI_OptionFieldBrightnessCtrl_C

Answered by `BPC_OptionFieldBrightnessCtrl`.

`/Game/Blueprints/Map/OptionBrightness/BPI_OptionFieldBrightnessCtrl.BPI_OptionFieldBrightnessCtrl_C`, a kind of `Interface`.

```lua
BPI_MultiplyBrightness_SelectPP(PostProcess: PostProcessVolume) -> NewParam: boolean
BPI_SetOptionBrightnessActive(Active: boolean) -> NewParam: boolean
```
