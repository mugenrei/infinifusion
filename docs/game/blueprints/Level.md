# Blueprints: Level

How to call or watch them is under [the game's classes](../classes.md).

### Lv_LevelBoot_C

The makers' start screen, where they chose a map.

`/Game/Level/Lv_LevelBoot.Lv_LevelBoot_C`, a kind of `LevelScriptActor`.

```lua
loadSoundVolum()
CharaSetting()
CallLevel(LevelName: string)
Ev_CallLevelSelect(LevelName: string)
CreateBootData()
AddCategoryData(CategoryName: string, IsDirectData: boolean, BootData: list of UILevelBootItemData) -> BootData: list of UILevelBootItemData
setSound()
```
