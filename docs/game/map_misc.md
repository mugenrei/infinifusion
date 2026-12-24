# Fog, colours and shapes

`smtvv.map_misc`, the game's `BPFL_MapMisc`.

| Function | What it does |
| --- | --- |
| [`ColorHSVInterp`](#colorhsvinterp) | Mixes two colours by their hue, so that the way between does not go grey. |
| [`CreateRandomSeedFromString`](#createrandomseedfromstring) | Makes a number out of a text: always the same for the same text. |
| [`PrintFogVerbose`](#printfogverbose) | A help for the makers; it does nothing in the retail game. |
| [`SetSecondFogData`](#setsecondfogdata) | Sets the second layer of a fog. |
| [`SetShapeComponentColor`](#setshapecomponentcolor) | Sets the colour of an invisible shape's lines, which only the makers see. |

### ColorHSVInterp

Mixes two colours by their hue, so that the way between does not go grey.

```lua
smtvv.map_misc.ColorHSVInterp(ColorA: LinearColor, ColorB: LinearColor, Alpha: number) -> LinearColor
```

| Takes | Type | |
| --- | --- | --- |
| `ColorA` | [LinearColor](engine/values.md#linearcolor) | the first |
| `ColorB` | [LinearColor](engine/values.md#linearcolor) | the second |
| `Alpha` | number | how much of the second, 0 to 1 |

**Gives** [LinearColor](engine/values.md#linearcolor)

In the game: `ColorHSVInterp({A = 1, B = 0, G = 0.5, R = 1}, {A = 1, B = 0, G = 0.5, …)` gave `{A = 1, B = 0, G = 0.5, R = 1}` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `BPFL_HeightFogCtrl`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### CreateRandomSeedFromString

Makes a number out of a text: always the same for the same text.

```lua
smtvv.map_misc.CreateRandomSeedFromString(Str: string) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `Str` | string | the text |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_BGMArea`.

*Read in its code. From the game's own Blueprints that use it.*

### PrintFogVerbose

A help for the makers; it does nothing in the retail game.

```lua
smtvv.map_misc.PrintFogVerbose(inString: string, bVeryVerbose: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `inString` | string |  |
| `bVeryVerbose` | boolean |  |

**Called by** 3 functions of the game's Blueprints, in `BP_FogCtrlHolder`, `BP_HeightFogCtrlBox`, `BP_HeightFogCtrlSphere`.

*Read in its code.*

### SetSecondFogData

Sets the second layer of a fog.

```lua
smtvv.map_misc.SetSecondFogData(target: ExponentialHeightFogComponent, FogDensity: number, FogHeightFalloff: number, FogHeightOffset: number)
```

| Takes | Type | |
| --- | --- | --- |
| `target` | ExponentialHeightFogComponent | the fog |
| `FogDensity` | number | how thick |
| `FogHeightFalloff` | number | how quickly it gets thinner upwards |
| `FogHeightOffset` | number | how high it lies |

**Called by** 5 functions of the game's Blueprints, in `BP_FogCtrlHolder`, `BP_HeightFogCtrlBox`, `BP_HeightFogCtrlSphere`, `LV_m062_ENV`.

*Read in its code. From the game's own Blueprints that use it.*

### SetShapeComponentColor

Sets the colour of an invisible shape's lines, which only the makers see.

```lua
smtvv.map_misc.SetShapeComponentColor(ShapeComponent: ShapeComponent, Color: Color)
```

| Takes | Type | |
| --- | --- | --- |
| `ShapeComponent` | ShapeComponent | the shape |
| `Color` | [Color](engine/values.md#color) | the colour |

**Called by** 3 functions of the game's Blueprints, in `BP_EncountAreaBase`, `BP_MapSymbolEffect_CherubAttack`, `BP_BGMArea`.

*Read in its code. From the game's own Blueprints that use it.*
