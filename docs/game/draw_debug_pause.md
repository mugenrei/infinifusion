# Lines and shapes while the game is paused

`smtvv.draw_debug_pause`, the game's `BPL_DrawDebugPause`.

For the makers: the retail game draws none of them.

| Function | What it does |
| --- | --- |
| [`DrawDebugArrowWhenPaused`](#drawdebugarrowwhenpaused) | A help for the makers; it does nothing in the retail game. |
| [`DrawDebugBoxWhenPaused`](#drawdebugboxwhenpaused) | A help for the makers; it does nothing in the retail game. |
| [`DrawDebugCapsuleWhenPaused`](#drawdebugcapsulewhenpaused) | A help for the makers; it does nothing in the retail game. |
| [`DrawDebugCircleWhenPaused`](#drawdebugcirclewhenpaused) | A help for the makers; it does nothing in the retail game. |
| [`DrawDebugConeInDegreesWhenPaused`](#drawdebugconeindegreeswhenpaused) | A help for the makers; it does nothing in the retail game. |
| [`DrawDebugConeWhenPaused`](#drawdebugconewhenpaused) | A help for the makers; it does nothing in the retail game. |
| [`DrawDebugCoordinateSystemWhenPaused`](#drawdebugcoordinatesystemwhenpaused) | A help for the makers; it does nothing in the retail game. |
| [`DrawDebugCylinderWhenPaused`](#drawdebugcylinderwhenpaused) | A help for the makers; it does nothing in the retail game. |
| [`DrawDebugLineWhenPaused`](#drawdebuglinewhenpaused) | A help for the makers; it does nothing in the retail game. |
| [`DrawDebugPointWhenPaused`](#drawdebugpointwhenpaused) | A help for the makers; it does nothing in the retail game. |
| [`DrawDebugSphereWhenPaused`](#drawdebugspherewhenpaused) | A help for the makers; it does nothing in the retail game. |
| [`DrawDebugStringWhenPaused`](#drawdebugstringwhenpaused) | A help for the makers; it does nothing in the retail game. |

### DrawDebugArrowWhenPaused

A help for the makers; it does nothing in the retail game.

```lua
smtvv.draw_debug_pause.DrawDebugArrowWhenPaused(LineStart: Vector, LineEnd: Vector, ArrowSize: number, LineColor: LinearColor, Thickness: number)
```

| Takes | Type | |
| --- | --- | --- |
| `LineStart` | [Vector](engine/values.md#vector) |  |
| `LineEnd` | [Vector](engine/values.md#vector) |  |
| `ArrowSize` | number |  |
| `LineColor` | [LinearColor](engine/values.md#linearcolor) |  |
| `Thickness` | number |  |

**Called by** 10 functions of the game's Blueprints, among them `CharaBodyComponent`, `CharaEyeComponent`, `CharaFloatingComponent`, `CharaHeadComponent`.

*Read in its code.*

### DrawDebugBoxWhenPaused

A help for the makers; it does nothing in the retail game.

```lua
smtvv.draw_debug_pause.DrawDebugBoxWhenPaused(Center: Vector, Extent: Vector, LineColor: LinearColor, Rotation: Rotator, Thickness: number)
```

| Takes | Type | |
| --- | --- | --- |
| `Center` | [Vector](engine/values.md#vector) |  |
| `Extent` | [Vector](engine/values.md#vector) |  |
| `LineColor` | [LinearColor](engine/values.md#linearcolor) |  |
| `Rotation` | [Rotator](engine/values.md#rotator) |  |
| `Thickness` | number |  |

**Called by** 1 function of the game's Blueprints, in `DebugTrace_Pos`.

*Read in its code.*

### DrawDebugCapsuleWhenPaused

A help for the makers; it does nothing in the retail game.

```lua
smtvv.draw_debug_pause.DrawDebugCapsuleWhenPaused(Center: Vector, HalfHeight: number, Radius: number, Rotation: Rotator, LineColor: LinearColor, Thickness: number)
```

| Takes | Type | |
| --- | --- | --- |
| `Center` | [Vector](engine/values.md#vector) |  |
| `HalfHeight` | number |  |
| `Radius` | number |  |
| `Rotation` | [Rotator](engine/values.md#rotator) |  |
| `LineColor` | [LinearColor](engine/values.md#linearcolor) |  |
| `Thickness` | number |  |

**Called by** 1 function of the game's Blueprints, in `DebugTrace_Pos`.

*Read in its code.*

### DrawDebugCircleWhenPaused

A help for the makers; it does nothing in the retail game.

```lua
smtvv.draw_debug_pause.DrawDebugCircleWhenPaused(Center: Vector, Radius: number, NumSegments: integer, LineColor: LinearColor, Thickness: number, YAxis: Vector, ZAxis: Vector, bDrawAxis: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `Center` | [Vector](engine/values.md#vector) |  |
| `Radius` | number |  |
| `NumSegments` | integer |  |
| `LineColor` | [LinearColor](engine/values.md#linearcolor) |  |
| `Thickness` | number |  |
| `YAxis` | [Vector](engine/values.md#vector) |  |
| `ZAxis` | [Vector](engine/values.md#vector) |  |
| `bDrawAxis` | boolean |  |

**Called by** no Blueprint of the game.

*Read in its code.*

### DrawDebugConeInDegreesWhenPaused

A help for the makers; it does nothing in the retail game.

```lua
smtvv.draw_debug_pause.DrawDebugConeInDegreesWhenPaused(Origin: Vector, Direction: Vector, Length: number, AngleWidth: number, AngleHeight: number, NumSides: integer, LineColor: LinearColor, Thickness: number)
```

| Takes | Type | |
| --- | --- | --- |
| `Origin` | [Vector](engine/values.md#vector) |  |
| `Direction` | [Vector](engine/values.md#vector) |  |
| `Length` | number |  |
| `AngleWidth` | number |  |
| `AngleHeight` | number |  |
| `NumSides` | integer |  |
| `LineColor` | [LinearColor](engine/values.md#linearcolor) |  |
| `Thickness` | number |  |

**Called by** no Blueprint of the game.

*Read in its code.*

### DrawDebugConeWhenPaused

A help for the makers; it does nothing in the retail game.

```lua
smtvv.draw_debug_pause.DrawDebugConeWhenPaused(Origin: Vector, Direction: Vector, Length: number, AngleWidth: number, AngleHeight: number, NumSides: integer, LineColor: LinearColor, Thickness: number)
```

| Takes | Type | |
| --- | --- | --- |
| `Origin` | [Vector](engine/values.md#vector) |  |
| `Direction` | [Vector](engine/values.md#vector) |  |
| `Length` | number |  |
| `AngleWidth` | number |  |
| `AngleHeight` | number |  |
| `NumSides` | integer |  |
| `LineColor` | [LinearColor](engine/values.md#linearcolor) |  |
| `Thickness` | number |  |

**Called by** no Blueprint of the game.

*Read in its code.*

### DrawDebugCoordinateSystemWhenPaused

A help for the makers; it does nothing in the retail game.

```lua
smtvv.draw_debug_pause.DrawDebugCoordinateSystemWhenPaused(AxisLoc: Vector, AxisRot: Rotator, Scale: number, Thickness: number)
```

| Takes | Type | |
| --- | --- | --- |
| `AxisLoc` | [Vector](engine/values.md#vector) |  |
| `AxisRot` | [Rotator](engine/values.md#rotator) |  |
| `Scale` | number |  |
| `Thickness` | number |  |

**Called by** 5 functions of the game's Blueprints, among them `CharaBodyComponent`, `CharaEyeComponent`, `CharaFloatingComponent`, `CharaHeadComponent`.

*Read in its code.*

### DrawDebugCylinderWhenPaused

A help for the makers; it does nothing in the retail game.

```lua
smtvv.draw_debug_pause.DrawDebugCylinderWhenPaused(Start: Vector, End: Vector, Radius: number, Segments: integer, LineColor: LinearColor, Thickness: number)
```

| Takes | Type | |
| --- | --- | --- |
| `Start` | [Vector](engine/values.md#vector) |  |
| `End` | [Vector](engine/values.md#vector) |  |
| `Radius` | number |  |
| `Segments` | integer |  |
| `LineColor` | [LinearColor](engine/values.md#linearcolor) |  |
| `Thickness` | number |  |

**Called by** no Blueprint of the game.

*Read in its code.*

### DrawDebugLineWhenPaused

A help for the makers; it does nothing in the retail game.

```lua
smtvv.draw_debug_pause.DrawDebugLineWhenPaused(LineStart: Vector, LineEnd: Vector, LineColor: LinearColor, Thickness: number)
```

| Takes | Type | |
| --- | --- | --- |
| `LineStart` | [Vector](engine/values.md#vector) |  |
| `LineEnd` | [Vector](engine/values.md#vector) |  |
| `LineColor` | [LinearColor](engine/values.md#linearcolor) |  |
| `Thickness` | number |  |

**Called by** 1 function of the game's Blueprints, in `DebugTrace_Pos`.

*Read in its code.*

### DrawDebugPointWhenPaused

A help for the makers; it does nothing in the retail game.

```lua
smtvv.draw_debug_pause.DrawDebugPointWhenPaused(Position: Vector, Size: number, PointColor: LinearColor)
```

| Takes | Type | |
| --- | --- | --- |
| `Position` | [Vector](engine/values.md#vector) |  |
| `Size` | number |  |
| `PointColor` | [LinearColor](engine/values.md#linearcolor) |  |

**Called by** no Blueprint of the game.

*Read in its code.*

### DrawDebugSphereWhenPaused

A help for the makers; it does nothing in the retail game.

```lua
smtvv.draw_debug_pause.DrawDebugSphereWhenPaused(Center: Vector, Radius: number, Segments: integer, LineColor: LinearColor, Thickness: number)
```

| Takes | Type | |
| --- | --- | --- |
| `Center` | [Vector](engine/values.md#vector) |  |
| `Radius` | number |  |
| `Segments` | integer |  |
| `LineColor` | [LinearColor](engine/values.md#linearcolor) |  |
| `Thickness` | number |  |

**Called by** 3 functions of the game's Blueprints, in `CharaEyeComponent`, `CharaSinkHelperComponent`, `DebugTrace_Pos`.

*Read in its code.*

### DrawDebugStringWhenPaused

A help for the makers; it does nothing in the retail game.

```lua
smtvv.draw_debug_pause.DrawDebugStringWhenPaused(TextLocation: Vector, Text: string, TextColor: LinearColor)
```

| Takes | Type | |
| --- | --- | --- |
| `TextLocation` | [Vector](engine/values.md#vector) |  |
| `Text` | string |  |
| `TextColor` | [LinearColor](engine/values.md#linearcolor) |  |

**Called by** 8 functions of the game's Blueprints, among them `CharaBodyComponent`, `CharaEyeComponent`, `CharaFloatingComponent`, `CharaHeadComponent`.

*Read in its code.*
