# The brightness option

`smtvv.option_display_brightness`, the game's `BPL_OptionDisplayBrightness`, a Blueprint the game loads when it needs it.

A Blueprint.

| Function | What it does |
| --- | --- |
| [`ResetOptionDisplayBrightness`](#resetoptiondisplaybrightness) | Sets the picture's brightness to the usual, 2.2. |
| [`SetOptionDisplayBrightness`](#setoptiondisplaybrightness) | Sets the picture's brightness by the value of the option. |

### ResetOptionDisplayBrightness

Sets the picture's brightness to the usual, 2.2.

```lua
smtvv.option_display_brightness.ResetOptionDisplayBrightness()
```

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### SetOptionDisplayBrightness

Sets the picture's brightness by the value of the option.

```lua
smtvv.option_display_brightness.SetOptionDisplayBrightness(Volume: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `Volume` | integer | the option's value |

**Called by** 4 functions of the game's Blueprints, in `BP_BootCtrl`, `BP_OptionCtrl_2`.

*From the game's own Blueprints that use it.*
