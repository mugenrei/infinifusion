# Drawing a window into a picture

`smtvv.render_widget_to_target`, the game's `BPL_RenderWidgetToTarget`.

| Function | What it does |
| --- | --- |
| [`CreateSlateBrushByWidgetToRender2D`](#createslatebrushbywidgettorender2d) | Draws a window into a picture, and makes a brush of it that other windows can show. |
| [`DrawWidgetToTargetTex`](#drawwidgettotargettex) | Draws a window into a picture. |

### CreateSlateBrushByWidgetToRender2D

Draws a window into a picture, and makes a brush of it that other windows can show.

```lua
smtvv.render_widget_to_target.CreateSlateBrushByWidgetToRender2D(InSourceWidget: UserWidget, InRenderTarget: TextureRenderTarget2D) -> InBlush: SlateBrush
```

| Takes | Type | |
| --- | --- | --- |
| `InSourceWidget` | UserWidget | the window |
| `InRenderTarget` | TextureRenderTarget2D | the picture |

**Gives** `InBlush` ([SlateBrush](engine/values.md#slatebrush))

**Called by** no Blueprint of the game.

*Read in its code.*

### DrawWidgetToTargetTex

Draws a window into a picture.

```lua
smtvv.render_widget_to_target.DrawWidgetToTargetTex(target: TextureRenderTarget2D, WidgetToRender: UserWidget, DrawSize: Vector2D, UseGamma: boolean, Filter: TextureFilter, DeltaTime: number) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `target` | TextureRenderTarget2D | the picture |
| `WidgetToRender` | UserWidget | the window |
| `DrawSize` | [Vector2D](engine/values.md#vector2d) | its size |
| `UseGamma` | boolean | true for the screen's colours |
| `Filter` | [TextureFilter](engine/values.md#texturefilter) | how the picture is smoothed |
| `DeltaTime` | number | the seconds since the last time |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*
