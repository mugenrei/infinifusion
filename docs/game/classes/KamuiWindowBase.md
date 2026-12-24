# The Miracles' window

`/Script/Project.KamuiWindowBase`, a kind of `Actor`.

The Blueprint is `BP_KamuiWindowCtrl_C`. What each Miracle does is in [the list of the Miracles](../../ids/miracles.md).

| Function | What it does |
| --- | --- |
| [`UpdateKamuiWindowInputInfo`](#updatekamuiwindowinputinfo) | Works out for the buttons what the player can do now. |

### UpdateKamuiWindowInputInfo

Works out for the buttons what the player can do now.

```lua
UpdateKamuiWindowInputInfo()
```

**Called by** 1 function of the game's Blueprints, in `BP_KamuiWindowCtrl`.

*From the game's own Blueprints that use it.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `m_KamuiWIndowInputType` | [E_KAMUI_UI_INPUT_TYPE](../enums.md#e_kamui_ui_input_type) | what the player pressed last, and how | `BP_KamuiWindowCtrl` |
| `m_KamuiWIndowInputKey` | [E_KAMUI_UI_USE_KEY](../enums.md#e_kamui_ui_use_key) | what the player pressed last, and how | `BP_KamuiWindowCtrl` |
