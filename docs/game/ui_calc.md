# Rectangles that do not cover each other

`smtvv.ui_calc`, the game's `UICalc`.

The battle puts the signs over its units with these.

| Function | What it does |
| --- | --- |
| [`CalcRect_SlideSide`](#calcrect_slideside) | Moves rectangles to the side until none covers another. |
| [`CalcRect_Sort_MinPostionX`](#calcrect_sort_minpostionx) | Sorts rectangles from left to right. |
| [`CalcRectNoOverlaid`](#calcrectnooverlaid) | Moves rectangles until none covers another. |

### CalcRect_SlideSide

Moves rectangles to the side until none covers another.

```lua
smtvv.ui_calc.CalcRect_SlideSide(rect: list of UICalcRectCheck) -> list of UICalcRectCheck
```

| Takes | Type | |
| --- | --- | --- |
| `rect` | list of [UICalcRectCheck](structs.md#uicalcrectcheck) | the rectangles |

**Gives** list of [UICalcRectCheck](structs.md#uicalcrectcheck)

**Called by** no Blueprint of the game.

*Read in its code.*

### CalcRect_Sort_MinPostionX

Sorts rectangles from left to right.

```lua
smtvv.ui_calc.CalcRect_Sort_MinPostionX(rect: list of UICalcRectCheck) -> list of UICalcRectCheck
```

| Takes | Type | |
| --- | --- | --- |
| `rect` | list of [UICalcRectCheck](structs.md#uicalcrectcheck) | the rectangles |

**Gives** list of [UICalcRectCheck](structs.md#uicalcrectcheck)

**Called by** no Blueprint of the game.

*Read in its code.*

### CalcRectNoOverlaid

Moves rectangles until none covers another.

```lua
smtvv.ui_calc.CalcRectNoOverlaid(rect: list of UICalcRectCheck, ScreenSize: Vector2D) -> list of UICalcRectCheck
```

| Takes | Type | |
| --- | --- | --- |
| `rect` | list of [UICalcRectCheck](structs.md#uicalcrectcheck) | the rectangles |
| `ScreenSize` | [Vector2D](engine/values.md#vector2d) | the screen's size |

**Gives** list of [UICalcRectCheck](structs.md#uicalcrectcheck)

**Called by** no Blueprint of the game.

*Read in its code.*
