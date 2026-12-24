# The line of buttons at the bottom

`/Script/Project.ButtonHelpBase`, a kind of `Actor`.

Which buttons do what now. The Blueprint is `BP_BtnHelpCtrl2_C`.

| Function | What it does |
| --- | --- |
| [`GetHelpInfo`](#gethelpinfo) | Gives what it shows. |
| [`SetHelpInfo_Manual`](#sethelpinfo_manual) | Shows a line of your own. |
| [`SetHelpInfo_Preset`](#sethelpinfo_preset) | Shows one of the game's own lines. |
| [`SortHelpInfo`](#sorthelpinfo) | Puts the buttons in the usual order. |

### GetHelpInfo

Gives what it shows.

```lua
GetHelpInfo(InDirection: E_BTN_HELP_DIR) -> list of BtnHelpInfo
```

| Takes | Type | |
| --- | --- | --- |
| `InDirection` | [E_BTN_HELP_DIR](../enums.md#e_btn_help_dir) | beside each other or below each other |

**Gives** list of [BtnHelpInfo](../structs.md#btnhelpinfo)

**Called by** 9 functions of the game's Blueprints, in `BP_ResultBtnHelpInfoGetter`, `BP_BtnHelpCtrl2`.

*Read in its code. From the game's own Blueprints that use it.*

### SetHelpInfo_Manual

Shows a line of your own.

```lua
SetHelpInfo_Manual(InDirection: E_BTN_HELP_DIR, InHelpInfo: list of BtnHelpInfo, IsSort: boolean) -> InHelpInfo: list of BtnHelpInfo
```

| Takes | Type | |
| --- | --- | --- |
| `InDirection` | [E_BTN_HELP_DIR](../enums.md#e_btn_help_dir) | beside each other or below each other |
| `InHelpInfo` | list of [BtnHelpInfo](../structs.md#btnhelpinfo) | the buttons with their words |
| `IsSort` | boolean | true to put the buttons in the usual order |

**Gives** `InHelpInfo` (list of [BtnHelpInfo](../structs.md#btnhelpinfo))

**Called by** 1 function of the game's Blueprints, in `BP_BtnHelpCtrl2`.

*From the game's own Blueprints that use it.*

### SetHelpInfo_Preset

Shows one of the game's own lines.

```lua
SetHelpInfo_Preset(InDirection: E_BTN_HELP_DIR, InPattern: E_BTN_HELP_SET, IsSort: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `InDirection` | [E_BTN_HELP_DIR](../enums.md#e_btn_help_dir) | beside each other or below each other |
| `InPattern` | [E_BTN_HELP_SET](../enums.md#e_btn_help_set) | which line |
| `IsSort` | boolean | true to put the buttons in the usual order |

**Called by** 2 functions of the game's Blueprints, in `BP_ResultBtnHelpInfoGetter`, `BP_BtnHelpCtrl2`.

*From the game's own Blueprints that use it.*

### SortHelpInfo

Puts the buttons in the usual order.

```lua
SortHelpInfo(InDirection: E_BTN_HELP_DIR)
```

| Takes | Type | |
| --- | --- | --- |
| `InDirection` | [E_BTN_HELP_DIR](../enums.md#e_btn_help_dir) | beside each other or below each other |

**Called by** no Blueprint of the game.

*Read in its code.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `m_BtnHelpInfo_Horizontal` | list of [BtnHelpInfo](../structs.md#btnhelpinfo) | the lines of help at the edge of the screen: a button and its text, side by side and one above the other |  |
| `m_BtnHelpInfo_Vertical` | list of [BtnHelpInfo](../structs.md#btnhelpinfo) | the lines of help at the edge of the screen: a button and its text, side by side and one above the other |  |
