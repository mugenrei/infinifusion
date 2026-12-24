# One turn icon

`/Script/Project.UIBtlPressIconPartsBase`, a kind of `UIWidgetBase`.

It has what these have too: [`UIWidgetBase`](UIWidgetBase.md).

The picture of one turn icon. A row of them is [`UIBtlPressIconBase`](UIBtlPressIconBase.md). How turn icons are won and lost is in [the rules of battle](../rules/battle.md).

| Function | What it does |
| --- | --- |
| [`BP_HalfIconAddEffectStart`](#bp_halficonaddeffectstart) | The Blueprint plays the effect of an added blinking icon. |
| [`BP_HalfIconDrawStart`](#bp_halficondrawstart) | The Blueprint draws a blinking icon. |
| [`BP_HalfIconHideStart`](#bp_halficonhidestart) | The Blueprint takes a blinking icon away. |
| [`BP_IsChangable`](#bp_ischangable) | The Blueprint answers whether it can change now. |
| [`BP_NormalIconDrawStart`](#bp_normalicondrawstart) | The Blueprint draws a full icon. |
| [`BP_NormalIconHideStart`](#bp_normaliconhidestart) | The Blueprint takes a full icon away. |
| [`CallDrawStartedEvent`](#calldrawstartedevent) | Tells those who wait that it has appeared. |
| [`CallEndHalfBlinkEvent`](#callendhalfblinkevent) | Tells those who wait that it has blinked. |
| [`DrawStart`](#drawstart) | Lets it appear. |
| [`EnableExtendedIcon`](#enableextendedicon) | Makes it one of the icons a Magatsuhi Skill or a Miracle added. |
| [`GetIconType`](#geticontype) | Tells which it is. |
| [`GetSide`](#getside) | Tells whose it is. |
| [`HalfAddEffectStart`](#halfaddeffectstart) | Plays the effect of an added blinking icon. |
| [`HideStart`](#hidestart) | Lets it go away. |
| [`IsHalfAddEffectPerforming`](#ishalfaddeffectperforming) | Tells whether that effect plays. |
| [`SetIconType`](#seticontype) | Makes it a full or a blinking icon. |
| [`SetSide`](#setside) | Sets whose it is. |
| [`SetStartDelayRemainFrame`](#setstartdelayremainframe) | The same in pictures. |
| [`SetStartDelayRemainSec`](#setstartdelayremainsec) | Lets it wait before it appears. |

### BP_HalfIconAddEffectStart

The Blueprint plays the effect of an added blinking icon.

```lua
BP_HalfIconAddEffectStart(AutoLoop: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `AutoLoop` | boolean | true to repeat it |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BP_HalfIconDrawStart

The Blueprint draws a blinking icon.

```lua
BP_HalfIconDrawStart()
```

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BP_HalfIconHideStart

The Blueprint takes a blinking icon away.

```lua
BP_HalfIconHideStart(isImmediately: boolean, isIconBreak: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `isImmediately` | boolean | true to skip its animation |
| `isIconBreak` | boolean | true if it breaks |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BP_IsChangable

The Blueprint answers whether it can change now.

```lua
BP_IsChangable() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `WB_PressIcon`.

*Only from its name and types: a guess.*

### BP_NormalIconDrawStart

The Blueprint draws a full icon.

```lua
BP_NormalIconDrawStart(isExtendedIcon: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `isExtendedIcon` | boolean | true for an added one |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BP_NormalIconHideStart

The Blueprint takes a full icon away.

```lua
BP_NormalIconHideStart(isImmediately: boolean, isIconBreak: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `isImmediately` | boolean | true to skip its animation |
| `isIconBreak` | boolean | true if it breaks |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### CallDrawStartedEvent

Tells those who wait that it has appeared.

```lua
CallDrawStartedEvent()
```

**Called by** 1 function of the game's Blueprints, in `WB_PressIconParts`.

*Read in its code. From the game's own Blueprints that use it.*

### CallEndHalfBlinkEvent

Tells those who wait that it has blinked.

```lua
CallEndHalfBlinkEvent()
```

**Called by** 1 function of the game's Blueprints, in `WB_PressIconParts`.

*Read in its code. From the game's own Blueprints that use it.*

### DrawStart

Lets it appear.

```lua
DrawStart()
```

**Called by** 2 functions of the game's Blueprints, in `WB_PressIcon`.

*Read in its code. From the game's own Blueprints that use it.*

### EnableExtendedIcon

Makes it one of the icons a Magatsuhi Skill or a Miracle added.

```lua
EnableExtendedIcon()
```

**Called by** 2 functions of the game's Blueprints, in `WB_PressIcon`.

*From the game's own Blueprints that use it.*

### GetIconType

Tells which it is.

```lua
GetIconType() -> E_BTL_PRESSICON_TYPE
```

**Gives** [E_BTL_PRESSICON_TYPE](../enums.md#e_btl_pressicon_type)

**Called by** 1 function of the game's Blueprints, in `WB_PressIcon`.

*Read in its code. From the game's own Blueprints that use it.*

### GetSide

Tells whose it is.

```lua
GetSide() -> E_BTL_SIDE
```

**Gives** [E_BTL_SIDE](../enums.md#e_btl_side)

**Called by** 2 functions of the game's Blueprints, in `WB_PressIcon`, `WB_PressIconParts`.

*Read in its code. From the game's own Blueprints that use it.*

### HalfAddEffectStart

Plays the effect of an added blinking icon.

```lua
HalfAddEffectStart(AutoLoop: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `AutoLoop` | boolean | true to repeat it |

**Called by** 1 function of the game's Blueprints, in `WB_PressIcon`.

*Read in its code. From the game's own Blueprints that use it.*

### HideStart

Lets it go away.

```lua
HideStart(isImmediately: boolean, isIconBreak: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `isImmediately` | boolean | true to skip its animation |
| `isIconBreak` | boolean | true if it breaks |

**Called by** 2 functions of the game's Blueprints, in `WB_PressIcon`.

*Read in its code. From the game's own Blueprints that use it.*

### IsHalfAddEffectPerforming

Tells whether that effect plays.

```lua
IsHalfAddEffectPerforming() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `WB_PressIcon`.

*Read in its code. From the game's own Blueprints that use it.*

### SetIconType

Makes it a full or a blinking icon.

```lua
SetIconType(icon_type: E_BTL_PRESSICON_TYPE)
```

| Takes | Type | |
| --- | --- | --- |
| `icon_type` | [E_BTL_PRESSICON_TYPE](../enums.md#e_btl_pressicon_type) | which |

**Called by** 3 functions of the game's Blueprints, in `WB_PressIcon`, `WB_PressIconParts`.

*Read in its code. From the game's own Blueprints that use it.*

### SetSide

Sets whose it is.

```lua
SetSide(side: E_BTL_SIDE)
```

| Takes | Type | |
| --- | --- | --- |
| `side` | [E_BTL_SIDE](../enums.md#e_btl_side) | the player's or the enemies' |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetStartDelayRemainFrame

The same in pictures.

```lua
SetStartDelayRemainFrame(InFrame: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InFrame` | integer | how many |

**Called by** 2 functions of the game's Blueprints, in `WB_PressIcon`, `WB_PressIconParts`.

*Read in its code. From the game's own Blueprints that use it.*

### SetStartDelayRemainSec

Lets it wait before it appears.

```lua
SetStartDelayRemainSec(inSec: number)
```

| Takes | Type | |
| --- | --- | --- |
| `inSec` | number | seconds |

**Called by** no Blueprint of the game.

*Read in its code.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `m_StartDelayRemainSec` | number | how long the icon still waits before it appears, in seconds and in frames |  |
| `m_StartDelayRemainFrame` | integer | how long the icon still waits before it appears, in seconds and in frames | `WB_PressIconParts` |
| `m_IsHalfAddEffectPerforming` | boolean | whether it is just turning into a blinking one | `WB_PressIconParts` |
| `m_IsDrawIcon` | boolean | whether it is drawn | `WB_PressIconParts` |
| `OnEndHalfBlink` | function | called when it has turned | `WB_PressIcon` |
| `OnDrawStarted` | function | called when it appears | `WB_PressIcon` |
