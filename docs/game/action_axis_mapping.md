# Writing out the keys, for the makers

`smtvv.action_axis_mapping`, the game's `BPL_ActionAxisMapping`.

| Function | What it does |
| --- | --- |
| [`LoadDefaultInputIniFile`](#loaddefaultinputinifile) | Reads the usual keys from the game's settings again. |
| [`OutputActionAxisMappingCSV`](#outputactionaxismappingcsv) | A help for the makers; it does nothing in the retail game. |
| [`OutputDefaultActionAxisMappingCSV`](#outputdefaultactionaxismappingcsv) | Writes the usual keys into a file. The makers' menu used it. |

### LoadDefaultInputIniFile

Reads the usual keys from the game's settings again.

```lua
smtvv.action_axis_mapping.LoadDefaultInputIniFile()
```

**Called by** 1 function of the game's Blueprints, in `BP_KeyConfigDebug_OutputCSV`.

*From the game's own Blueprints that use it.*

### OutputActionAxisMappingCSV

A help for the makers; it does nothing in the retail game.

```lua
smtvv.action_axis_mapping.OutputActionAxisMappingCSV()
```

**Called by** 1 function of the game's Blueprints, in `BP_KeyConfigDebug_OutputCSV`.

*Read in its code.*

### OutputDefaultActionAxisMappingCSV

Writes the usual keys into a file. The makers' menu used it.

```lua
smtvv.action_axis_mapping.OutputDefaultActionAxisMappingCSV(actonMappingRows: list of ActionMappingInfoRow, axisMappingRows: list of AxisMappingInfoRow)
```

| Takes | Type | |
| --- | --- | --- |
| `actonMappingRows` | list of [ActionMappingInfoRow](structs.md#actionmappinginforow) | the actions |
| `axisMappingRows` | list of [AxisMappingInfoRow](structs.md#axismappinginforow) | the sticks |

**Called by** 1 function of the game's Blueprints, in `BP_KeyConfigDebug_OutputCSV`.

*From the game's own Blueprints that use it.*
