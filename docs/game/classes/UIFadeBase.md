# Fading the screen

`/Script/Project.UIFadeBase`, a kind of `Object`.

Makes the whole picture dark, or another colour, and back. [`smtvv.ui_manager`](../ui_manager.md) does the same and needs no object.

| Function | What it does |
| --- | --- |
| [`CallDebug`](#calldebug) | A help for the makers. |
| [`FadeClear`](#fadeclear) | Uncovers it at once. |
| [`FadeIn`](#fadein) | Uncovers it. |
| [`FadeOut`](#fadeout) | Covers the picture. |
| [`GetFadeColor`](#getfadecolor) | Gives the colour of the cover. |
| [`GetFadeState`](#getfadestate) | Tells what it is doing. |
| [`IsFadeAnim`](#isfadeanim) | Tells whether either is under way. |
| [`IsFadeIn`](#isfadein) | Tells whether it is being uncovered. |
| [`IsFadeOut`](#isfadeout) | Tells whether it is being covered. |
| [`IsFadePaused`](#isfadepaused) | Tells whether it is held. |
| [`SetFadeColor`](#setfadecolor) | Sets the colour of the cover. |
| [`SetFadePaused`](#setfadepaused) | Holds it, or lets it go on. |

### CallDebug

A help for the makers.

```lua
CallDebug() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### FadeClear

Uncovers it at once.

```lua
FadeClear() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### FadeIn

Uncovers it.

```lua
FadeIn(Color: Color, Time: number, isInterrupt: boolean) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Color` | [Color](../engine/values.md#color) | the colour |
| `Time` | number | seconds |
| `isInterrupt` | boolean | true to replace one that is under way |

**Gives** boolean

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### FadeOut

Covers the picture.

```lua
FadeOut(Color: Color, Time: number, isInterrupt: boolean) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Color` | [Color](../engine/values.md#color) | the colour |
| `Time` | number | seconds |
| `isInterrupt` | boolean | true to replace one that is under way |

**Gives** boolean

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### GetFadeColor

Gives the colour of the cover.

```lua
GetFadeColor() -> Color
```

**Gives** [Color](../engine/values.md#color)

**Called by** 2 functions of the game's Blueprints, in `BP_Result_TopCtrl`, `BP_UIManager`.

*From the game's own Blueprints that use it.*

### GetFadeState

Tells what it is doing.

```lua
GetFadeState() -> E_UI_FADE_STATE
```

**Gives** [E_UI_FADE_STATE](../enums.md#e_ui_fade_state)

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### IsFadeAnim

Tells whether either is under way.

```lua
IsFadeAnim() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### IsFadeIn

Tells whether it is being uncovered.

```lua
IsFadeIn() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### IsFadeOut

Tells whether it is being covered.

```lua
IsFadeOut() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### IsFadePaused

Tells whether it is held.

```lua
IsFadePaused() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### SetFadeColor

Sets the colour of the cover.

```lua
SetFadeColor(col: Color)
```

| Takes | Type | |
| --- | --- | --- |
| `col` | [Color](../engine/values.md#color) | the colour |

**Called by** 1 function of the game's Blueprints, in `BP_UIManager`.

*From the game's own Blueprints that use it.*

### SetFadePaused

Holds it, or lets it go on.

```lua
SetFadePaused(sw: boolean) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `sw` | boolean | true to hold it |

**Gives** boolean

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `OnEventDispather_EndFadeIn` | function | called when the picture is back, and when the screen is dark | `BP_ScreenFade`, `BP_TalkCtrl`, `BP_Traport`, `BP_UniteCtrl` and 193 more |
| `OnEventDispather_EndFadeOut` | function | called when the picture is back, and when the screen is dark | `BP_CoasterSpline`, `BP_ScreenFade`, `BP_TalkCtrl`, `BP_Traport` and 192 more |
| `m_FadeColor` | [Color](../engine/values.md#color) | the colour |  |
