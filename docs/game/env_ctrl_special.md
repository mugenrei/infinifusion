# Special air

`smtvv.env_ctrl_special`, the game's `BPL_EnvCtrlSpecial`, a Blueprint the game loads when it needs it.

A Blueprint.

| Function | What it does |
| --- | --- |
| [`GetEnvCtrlIndex`](#getenvctrlindex) | Gives a special air from the game's table: how strong, and how far away it starts. |

### GetEnvCtrlIndex

Gives a special air from the game's table: how strong, and how far away it starts.

```lua
smtvv.env_ctrl_special.GetEnvCtrlIndex(index: integer) -> LightParam: ST_EnvCtrl_Special
```

| Takes | Type | |
| --- | --- | --- |
| `index` | integer | the row |

**Gives** `LightParam` ([ST_EnvCtrl_Special](structs.md#st_envctrl_special))

In the game: `GetEnvCtrlIndex(1)` gave `{Intensity = 0, Misc = {A = 0, B = 0, G = 0, R = 0}, StartOffset = 0}` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `MapCommonCtrl`.

**See** [`smtvv.env_ctrl.SetSpecialEnvCtrl_Base`](env_ctrl.md#setspecialenvctrl_base)

*From the game's own Blueprints that use it. Seen in the running game.*
