# The row of turn icons

`/Script/Project.UIBtlPressIconBase`, a kind of `UIWidgetBase`.

It has what these have too: [`UIWidgetBase`](UIWidgetBase.md).

The turn icons at the top of the screen. Each is a [`UIBtlPressIconPartsBase`](UIBtlPressIconPartsBase.md). They only show what the battle counts; how it counts is in [the rules of battle](../rules/battle.md).

| Function | What it does |
| --- | --- |
| [`AddDrawPressIcon`](#adddrawpressicon) | Adds or takes icons, with their effect. |
| [`BP_AddDrawPressIcon`](#bp_adddrawpressicon) | The Blueprint does the same. |
| [`BP_InStart`](#bp_instart) | The Blueprint lets the row appear. |
| [`BP_OutStart`](#bp_outstart) | The Blueprint lets it go away. |
| [`BP_SlideInStart`](#bp_slideinstart) | The Blueprint slides it onto the screen. |
| [`BP_SlideOutStart`](#bp_slideoutstart) | The Blueprint slides it off the screen. |
| [`CalcDrawPressIconNum`](#calcdrawpressiconnum) | Works out how many full and blinking icons to draw. |
| [`GetAddDrawPressIconNum`](#getadddrawpressiconnum) | Works out how many the row lacks. |
| [`InStart`](#instart) | Lets the row appear. |
| [`OutStart`](#outstart) | Lets it go away. |
| [`SetSide`](#setside) | Sets whose turn the row shows. |
| [`SlideInStart`](#slideinstart) | Slides it onto the screen. |
| [`SlideOutStart`](#slideoutstart) | Slides it off the screen. |

### AddDrawPressIcon

Adds or takes icons, with their effect.

```lua
AddDrawPressIcon(add_press_icon: PressIcon, pressType: E_BTL_PRESS_TYPE)
```

| Takes | Type | |
| --- | --- | --- |
| `add_press_icon` | [PressIcon](../structs.md#pressicon) | how many full and blinking ones |
| `pressType` | [E_BTL_PRESS_TYPE](../enums.md#e_btl_press_type) | why, such as a weakness |

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*Read in its code. From the game's own Blueprints that use it.*

### BP_AddDrawPressIcon

The Blueprint does the same.

```lua
BP_AddDrawPressIcon(add_press_icon: PressIcon, pressType: E_BTL_PRESS_TYPE)
```

| Takes | Type | |
| --- | --- | --- |
| `add_press_icon` | [PressIcon](../structs.md#pressicon) | how many full and blinking ones |
| `pressType` | [E_BTL_PRESS_TYPE](../enums.md#e_btl_press_type) | why, such as a weakness |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BP_InStart

The Blueprint lets the row appear.

```lua
BP_InStart()
```

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BP_OutStart

The Blueprint lets it go away.

```lua
BP_OutStart(isIconBreak: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `isIconBreak` | boolean | true if it breaks |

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

### CalcDrawPressIconNum

Works out how many full and blinking icons to draw.

```lua
CalcDrawPressIconNum(root_press_icon: PressIcon, is_apply: boolean) -> PressIcon
```

| Takes | Type | |
| --- | --- | --- |
| `root_press_icon` | [PressIcon](../structs.md#pressicon) | what the battle has |
| `is_apply` | boolean | true to take it over |

**Gives** [PressIcon](../structs.md#pressicon)

**Called by** 2 functions of the game's Blueprints, in `BattleMain`.

*Read in its code. From the game's own Blueprints that use it.*

### GetAddDrawPressIconNum

Works out how many the row lacks.

```lua
GetAddDrawPressIconNum(root_press_icon: PressIcon) -> PressIcon
```

| Takes | Type | |
| --- | --- | --- |
| `root_press_icon` | [PressIcon](../structs.md#pressicon) | what the battle has |

**Gives** [PressIcon](../structs.md#pressicon)

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*Read in its code. From the game's own Blueprints that use it.*

### InStart

Lets the row appear.

```lua
InStart()
```

**Called by** 3 functions of the game's Blueprints, in `BattleMain`, `WB_PressIcon`.

*Read in its code. From the game's own Blueprints that use it.*

### OutStart

Lets it go away.

```lua
OutStart(isIconBreak: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `isIconBreak` | boolean | true if it breaks |

**Called by** 2 functions of the game's Blueprints, in `WB_PressIcon`.

*Read in its code. From the game's own Blueprints that use it.*

### SetSide

Sets whose turn the row shows.

```lua
SetSide(side: E_BTL_SIDE)
```

| Takes | Type | |
| --- | --- | --- |
| `side` | [E_BTL_SIDE](../enums.md#e_btl_side) | the player's or the enemies' |

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*Read in its code. From the game's own Blueprints that use it.*

### SlideInStart

Slides it onto the screen.

```lua
SlideInStart()
```

**Called by** 1 function of the game's Blueprints, in `BattleUIManager`.

*Read in its code. From the game's own Blueprints that use it.*

### SlideOutStart

Slides it off the screen.

```lua
SlideOutStart()
```

**Called by** 1 function of the game's Blueprints, in `BattleUIManager`.

*Read in its code. From the game's own Blueprints that use it.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `m_PressIconParts` | list of UIBtlPressIconPartsBase | the icons, one widget each | `WB_PressIcon` |
| `m_DrawPressIconNum` | [PressIcon](../structs.md#pressicon) | how many full and blinking ones it shows | `WB_PressIcon` |
