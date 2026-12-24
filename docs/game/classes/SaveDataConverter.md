# Saves of the PlayStation 4

`/Script/Project.SaveDataConverter`, a kind of `Object`.

Turns them into saves of the PlayStation 5.

| Function | What it does |
| --- | --- |
| [`ConvertSaveDataPS4toPS5Async`](#convertsavedataps4tops5async) | Does that, in the background. |
| [`OverrideTrophyDataByConvertResult`](#overridetrophydatabyconvertresult) | Takes over which trophies were won. |

### ConvertSaveDataPS4toPS5Async

Does that, in the background.

```lua
ConvertSaveDataPS4toPS5Async()
```

**Called by** 1 function of the game's Blueprints, in `BP_ConvertSaveData`.

*From the game's own Blueprints that use it.*

### OverrideTrophyDataByConvertResult

Takes over which trophies were won.

```lua
OverrideTrophyDataByConvertResult(convertResult: SaveDataConvertResult)
```

| Takes | Type | |
| --- | --- | --- |
| `convertResult` | [SaveDataConvertResult](../structs.md#savedataconvertresult) | how the turn went |

**Called by** 1 function of the game's Blueprints, in `BP_ConvertSaveData`.

*From the game's own Blueprints that use it.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `ConvertComplete` | function | called when an old save is taken over | `BP_ConvertSaveData` |
