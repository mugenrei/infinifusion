# The Magatsuhi Gauge

`/Script/Project.UIBtlUpliftingGaugeBase`, a kind of `UIWidgetBase`.

It has what these have too: [`UIWidgetBase`](UIWidgetBase.md).

The bar on the screen. It only shows; the value itself is [`GetUpliftingGauge`](../party_data.md#getupliftinggauge).

| Function | What it does |
| --- | --- |
| [`BP_InStart`](#bp_instart) | The Blueprint lets it appear. |
| [`BP_OutStart`](#bp_outstart) | The Blueprint lets it go away. |
| [`BP_SetGaugeValue`](#bp_setgaugevalue) | The Blueprint moves the bar. |
| [`BP_SlideInStart`](#bp_slideinstart) | The Blueprint slides it onto the screen. |
| [`BP_SlideOutStart`](#bp_slideoutstart) | The Blueprint slides it off the screen. |
| [`Init`](#init) | Makes it ready. |
| [`InStart`](#instart) | Lets it appear. |
| [`OutStart`](#outstart) | Lets it go away. |
| [`SetGaugeValue`](#setgaugevalue) | Moves the bar to a value. |
| [`SlideInStart`](#slideinstart) | Slides it onto the screen. |
| [`SlideOutStart`](#slideoutstart) | Slides it off the screen. |

### BP_InStart

The Blueprint lets it appear.

```lua
BP_InStart()
```

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BP_OutStart

The Blueprint lets it go away.

```lua
BP_OutStart()
```

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BP_SetGaugeValue

The Blueprint moves the bar.

```lua
BP_SetGaugeValue()
```

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BP_SlideInStart

The Blueprint slides it onto the screen.

```lua
BP_SlideInStart()
```

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BP_SlideOutStart

The Blueprint slides it off the screen.

```lua
BP_SlideOutStart()
```

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### Init

Makes it ready.

```lua
Init()
```

**Called by** 2 functions of the game's Blueprints, in `BattleUIManager`, `BP_MagatsuhiGaugeCtrl`.

*From the game's own Blueprints that use it.*

### InStart

Lets it appear.

```lua
InStart()
```

**Called by** 1 function of the game's Blueprints, in `WB_MagatsuhiGauge`.

*Read in its code. From the game's own Blueprints that use it.*

### OutStart

Lets it go away.

```lua
OutStart()
```

**Called by** 1 function of the game's Blueprints, in `WB_MagatsuhiGauge`.

*Read in its code. From the game's own Blueprints that use it.*

### SetGaugeValue

Moves the bar to a value.

```lua
SetGaugeValue(root_gauge_value: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `root_gauge_value` | integer | the value |

**Called by** 2 functions of the game's Blueprints, in `BattleMain`, `BP_MagatsuhiGaugeCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SlideInStart

Slides it onto the screen.

```lua
SlideInStart()
```

**Called by** 2 functions of the game's Blueprints, in `BattleUIManager`, `BP_MagatsuhiGaugeCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SlideOutStart

Slides it off the screen.

```lua
SlideOutStart()
```

**Called by** 2 functions of the game's Blueprints, in `BattleUIManager`, `BP_MagatsuhiGaugeCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `m_Gauge` | integer | how full the gauge is drawn, in percent | `BattleMain`, `BP_MagatsuhiGaugeCtrl`, `WB_MagatsuhiGauge` |
| `m_IsFirstSetGauge` | boolean | whether it gets its first value, which it takes without a movement | `WB_MagatsuhiGauge` |
| `m_FluctuationAmount` | integer | how much it still has to move | `WB_MagatsuhiGauge` |
