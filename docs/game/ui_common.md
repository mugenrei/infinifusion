# Putting windows on the screen

`smtvv.ui_common`, the game's `UICommon`.

| Function | What it does |
| --- | --- |
| [`AddToWidgetPrio`](#addtowidgetprio) | Puts a window on the screen, before or behind others by its order. |
| [`CalcScreenToWidgetUV`](#calcscreentowidgetuv) | Tells which part of a picture as large as the screen lies under a window. |
| [`CalcScreenToWidgetUVEx`](#calcscreentowidgetuvex) | Tells which part of a picture as large as the screen lies under a window, and the window's scale. |
| [`GeometryEquals`](#geometryequals) | Tells whether two windows have the same place and size. |
| [`SpawnUIActor`](#spawnuiactor) | Makes an object that runs a window, or anything else that is not in the world. |

### AddToWidgetPrio

Puts a window on the screen, before or behind others by its order.

```lua
smtvv.ui_common.AddToWidgetPrio(Widget: UserWidget, prio: E_WIDGET_PRIO) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Widget` | UserWidget | the window |
| `prio` | [E_WIDGET_PRIO](enums.md#e_widget_prio) | the order |

**Gives** boolean

**Called by** 120 functions of the game's Blueprints, among them `BattleCommand`, `BattleMain`, `BattleUIManager`, `BP_StatusUICtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CalcScreenToWidgetUV

Tells which part of a picture as large as the screen lies under a window.

```lua
smtvv.ui_common.CalcScreenToWidgetUV(Canvas: CanvasPanel, Geometry: Geometry) -> LinearColor
```

| Takes | Type | |
| --- | --- | --- |
| `Canvas` | CanvasPanel | the window's canvas |
| `Geometry` | [Geometry](engine/values.md#geometry) | the window's place and size |

**Gives** [LinearColor](engine/values.md#linearcolor)

**Called by** 4 functions of the game's Blueprints, in `WB_GardenResultTransition`, `WB_ResultTop`, `WB_MinimapRadar`, `WB_ScreenTransition`.

*From the game's own Blueprints that use it.*

### CalcScreenToWidgetUVEx

Tells which part of a picture as large as the screen lies under a window, and the window's scale.

```lua
smtvv.ui_common.CalcScreenToWidgetUVEx(Canvas: CanvasPanel, Geometry: Geometry) -> LinearColor, OutScale: number
```

| Takes | Type | |
| --- | --- | --- |
| `Canvas` | CanvasPanel | the window's canvas |
| `Geometry` | [Geometry](engine/values.md#geometry) | the window's place and size |

**Gives** [LinearColor](engine/values.md#linearcolor), `OutScale` (number)

**Called by** no Blueprint of the game.

*Read in its code.*

### GeometryEquals

Tells whether two windows have the same place and size.

```lua
smtvv.ui_common.GeometryEquals(A: Geometry, B: Geometry) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `A` | [Geometry](engine/values.md#geometry) | the first window's place and size |
| `B` | [Geometry](engine/values.md#geometry) | the second window's |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `WB_ScreenTransition`.

*Read in its code. From the game's own Blueprints that use it.*

### SpawnUIActor

Makes an object that runs a window, or anything else that is not in the world.

```lua
smtvv.ui_common.SpawnUIActor(pClass: class of Object) -> Actor
```

| Takes | Type | |
| --- | --- | --- |
| `pClass` | class of Object | its class |

**Gives** Actor

**Called by** 6 functions of the game's Blueprints, among them `BPL_CharaBaseTableData`, `BPL_DevilAssetTable`, `BPL_GraphicDebug`, `BPL_AchievementDebug`.

*From the game's own Blueprints that use it.*
