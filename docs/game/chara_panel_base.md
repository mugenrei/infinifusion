# Numbers on the party's panels

`smtvv.chara_panel_base`, the game's `BPLCharaPanelBase`.

| Function | What it does |
| --- | --- |
| [`CalcSupportParameter`](#calcsupportparameter) | Tells which sign a panel shows for a counter of the battle, such as a raised attack. |
| [`GetBezier`](#getbezier) | Gives a point of a curve with four points. |
| [`GetCharaPanelVNumberMoveMode`](#getcharapanelvnumbermovemode) | Tells how the numbers over a panel move. |
| [`GetCharaPanelVNumberPosMode`](#getcharapanelvnumberposmode) | Tells where the numbers over a panel stand. |
| [`GetInterporatePosition`](#getinterporateposition) | Gives the place a part of the way from one place to another. |
| [`GetSupportParameter`](#getsupportparameter) | Tells which sign a panel shows for a counter of the battle, whatever its value. |
| [`GetVNumberMode`](#getvnumbermode) | Tells whether the numbers over a panel show HP or MP or both: 0 for none, 1 for one, 2 for both. |
| [`SetCharaPanelVNumberMoveMode`](#setcharapanelvnumbermovemode) | Sets how the numbers over a panel move. |
| [`SetCharaPanelVNumberPosMode`](#setcharapanelvnumberposmode) | Sets where the numbers over a panel stand. |

### CalcSupportParameter

Tells which sign a panel shows for a counter of the battle, such as a raised attack.

```lua
smtvv.chara_panel_base.CalcSupportParameter(InBTLCNT: E_BTL_CNT, InValue: integer) -> E_CHARAPANEL_SUPPORTICON_TYPE
```

| Takes | Type | |
| --- | --- | --- |
| `InBTLCNT` | [E_BTL_CNT](enums.md#e_btl_cnt) | the counter |
| `InValue` | integer | its value |

**Gives** [E_CHARAPANEL_SUPPORTICON_TYPE](enums.md#e_charapanel_supporticon_type)

In the game: `CalcSupportParameter("E_BTL_CNT_DMG", 1)` gave `"CP_SUPPORTICON_TYPE_NONE"` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `WB_BtlTargetDevil_Info`, `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetBezier

Gives a point of a curve with four points.

```lua
smtvv.chara_panel_base.GetBezier(x0: number, x1: number, x2: number, x3: number, bt: number) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `x0` | number | the first |
| `x1` | number | the second |
| `x2` | number | the third |
| `x3` | number | the fourth |
| `bt` | number | the part of the way, 0 to 1 |

**Gives** number

In the game: `GetBezier(0.5, 0.5, 0.5, 0.5, 0.5)` gave `0.5` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetCharaPanelVNumberMoveMode

Tells how the numbers over a panel move.

```lua
smtvv.chara_panel_base.GetCharaPanelVNumberMoveMode() -> integer
```

**Gives** integer

In the game: `GetCharaPanelVNumberMoveMode()` gave `0` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_CharaPanel`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetCharaPanelVNumberPosMode

Tells where the numbers over a panel stand.

```lua
smtvv.chara_panel_base.GetCharaPanelVNumberPosMode() -> integer
```

**Gives** integer

In the game: `GetCharaPanelVNumberPosMode()` gave `0` on the map; `GetCharaPanelVNumberPosMode()` gave `1` in a battle

**Called by** 1 function of the game's Blueprints, in `BP_CharaPanel`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetInterporatePosition

Gives the place a part of the way from one place to another.

```lua
smtvv.chara_panel_base.GetInterporatePosition(InPosStart: Vector2D, InPosEnd: Vector2D, InRatio: number) -> Vector2D
```

| Takes | Type | |
| --- | --- | --- |
| `InPosStart` | [Vector2D](engine/values.md#vector2d) | the first place |
| `InPosEnd` | [Vector2D](engine/values.md#vector2d) | the second place |
| `InRatio` | number | the part, 0 to 1 |

**Gives** [Vector2D](engine/values.md#vector2d)

In the game: `GetInterporatePosition({X = 1, Y = 2}, {X = 1, Y = 2}, 0.5)` gave `{X = 1, Y = 2}` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetSupportParameter

Tells which sign a panel shows for a counter of the battle, whatever its value.

```lua
smtvv.chara_panel_base.GetSupportParameter(InBTLCNT: E_BTL_CNT) -> E_CHARAPANEL_SUPPORTICON_TYPE
```

| Takes | Type | |
| --- | --- | --- |
| `InBTLCNT` | [E_BTL_CNT](enums.md#e_btl_cnt) | the counter |

**Gives** [E_CHARAPANEL_SUPPORTICON_TYPE](enums.md#e_charapanel_supporticon_type)

In the game: `GetSupportParameter("E_BTL_CNT_DMG")` gave `"CP_SUPPORTICON_TYPE_NONE"` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetVNumberMode

Tells whether the numbers over a panel show HP or MP or both: 0 for none, 1 for one, 2 for both.

```lua
smtvv.chara_panel_base.GetVNumberMode(InCalcHP: integer, InCalcMP: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InCalcHP` | integer | the change of the HP |
| `InCalcMP` | integer | the change of the MP |

**Gives** integer

In the game: `GetVNumberMode(1, 1)` gave `2` on the map and in a battle

**Called by** 3 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`, `BP_HealCharaPanelCtrl`, `BP_MapCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### SetCharaPanelVNumberMoveMode

Sets how the numbers over a panel move.

```lua
smtvv.chara_panel_base.SetCharaPanelVNumberMoveMode(InMoveMode: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InMoveMode` | integer | 0 in all of the game's menus |

**Gives** boolean

**Called by** 6 functions of the game's Blueprints, among them `BP_UIDebug_PanelNumberMove`, `BP_CampTopCtrl`, `BP_BattleCharaPanelCtrl`, `BP_CampCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### SetCharaPanelVNumberPosMode

Sets where the numbers over a panel stand.

```lua
smtvv.chara_panel_base.SetCharaPanelVNumberPosMode(InPosMode: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InPosMode` | integer | 0 to 5 |

**Gives** boolean

**Called by** 6 functions of the game's Blueprints, among them `BP_UIDebug_PanelNumberPos`, `BP_CampTopCtrl`, `BP_BattleCharaPanelCtrl`, `BP_CampCharaPanelCtrl`.

*From the game's own Blueprints that use it.*
