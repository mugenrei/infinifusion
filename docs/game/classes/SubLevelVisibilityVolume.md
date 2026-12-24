# A box that shows or hides parts of the map

`/Script/Project.SubLevelVisibilityVolume`, a kind of `Volume`.




## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `StreamingLevelNames` | list of [PrimaryAssetId](../engine/values.md#primaryassetid) | the levels it is about |  |
| `bDisabled` | boolean | whether it does nothing |  |
| `VisibilityVolumeUsage` | [ASubLevelVisibilityVolumeUsage](../enums.md#asublevelvisibilityvolumeusage) | whether the player inside it shows or hides them |  |
| `LevelStreamings` | list of LevelStreaming | these levels, found |  |
