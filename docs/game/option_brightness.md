# Brightness of the picture

`smtvv.option_brightness`, the game's `BPL_OptionBrightness`.

| Function | What it does |
| --- | --- |
| [`GetDisplayGamma`](#getdisplaygamma) | Tells the picture's gamma: 2.2 is the usual. |
| [`ResetDisplayGamma`](#resetdisplaygamma) | Sets the picture's gamma back to the usual. |
| [`SetDisplayGamma`](#setdisplaygamma) | Sets the picture's gamma. Higher is brighter. |

### GetDisplayGamma

Tells the picture's gamma: 2.2 is the usual.

```lua
smtvv.option_brightness.GetDisplayGamma() -> number
```

**Gives** number

In the game: `GetDisplayGamma()` gave `2.2` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### ResetDisplayGamma

Sets the picture's gamma back to the usual.

```lua
smtvv.option_brightness.ResetDisplayGamma()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### SetDisplayGamma

Sets the picture's gamma. Higher is brighter.

```lua
smtvv.option_brightness.SetDisplayGamma(Gamma: number)
```

| Takes | Type | |
| --- | --- | --- |
| `Gamma` | number | the value |

```lua
smtvv.option_brightness.SetDisplayGamma(2.4)
```

**Called by** 2 functions of the game's Blueprints, in `BPL_OptionDisplayBrightness`.

*Read in its code. From the game's own Blueprints that use it.*
