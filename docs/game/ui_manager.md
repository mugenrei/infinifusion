# Shared windows

`smtvv.ui_manager`, the game's `BPL_UIManager`, a Blueprint the game loads when it needs it.

The windows several screens share: Macca, Glory, the moon, the name of the place, the tabs at the top, and the fading of the screen. A Blueprint; it asks the game's `UIManager` for the window and passes the call on.

| Function | What it does |
| --- | --- |
| [`CategoryWindow_alignNewIconAnim`](#categorywindow_alignnewiconanim) | Sets how far the blinking of the "new" signs is, so that all blink together. |
| [`CategoryWindow_close`](#categorywindow_close) | Hides the row of tabs. |
| [`CategoryWindow_getCursorIndex`](#categorywindow_getcursorindex) | Tells which tab is chosen, from 0. |
| [`CategoryWindow_getNewIconAnimFrame`](#categorywindow_getnewiconanimframe) | Tells how far the blinking of the "new" signs is, or -1 without any. |
| [`CategoryWindow_getState`](#categorywindow_getstate) | Tells whether the row of tabs is hidden, coming, shown or going. |
| [`CategoryWindow_moveCursor`](#categorywindow_movecursor) | Goes to the next or the previous tab. |
| [`CategoryWindow_open`](#categorywindow_open) | Shows the row of tabs a screen has at its top. |
| [`CategoryWindow_setCursorIndex`](#categorywindow_setcursorindex) | Chooses a tab. |
| [`CategoryWindow_setNewIconVisibility`](#categorywindow_setnewiconvisibility) | Gives a tab its "new" sign or takes it away. |
| [`CategoryWindow_setPosition`](#categorywindow_setposition) | Moves the row of tabs. |
| [`CreateSSPPositionData`](#createssppositiondata) | Turns a place in a drawn window, measured from its middle, into one measured from the corner. |
| [`GetCommonUI_EventCtrl`](#getcommonui_eventctrl) | Gives the object that tells screens when a shared window was clicked. |
| [`GetSSPPositionDataByPartsName`](#getssppositiondatabypartsname) | Tells where on the screen a named part of a drawn window is, to put something there. |
| [`LocationWindow_close`](#locationwindow_close) | Hides the name of the place. |
| [`LocationWindow_getState`](#locationwindow_getstate) | Tells whether the name of the place is hidden, coming, shown or going. |
| [`LocationWindow_open`](#locationwindow_open) | Shows the name of the place. |
| [`LocationWindow_setAutomapName`](#locationwindow_setautomapname) | Sets the name the large map shows. |
| [`LocationWindow_setFacilityName`](#locationwindow_setfacilityname) | Sets the name a shop or Leyline Fount shows. |
| [`LocationWindow_setMapName`](#locationwindow_setmapname) | Sets the name the map shows. |
| [`LocationWindow_setNormalColor`](#locationwindow_setnormalcolor) | Gives the name of the place its usual colour. |
| [`LocationWindow_setOtherColor`](#locationwindow_setothercolor) | Gives the name of the place the colour for "not where you are", as the large map does. |
| [`LocationWindow_setTokyoLargeMapName`](#locationwindow_settokyolargemapname) | Sets the name the map of Tokyo shows. |
| [`MakkaWindow2_AddCost`](#makkawindow2_addcost) | Adds to the price in its line. |
| [`MakkaWindow2_AddMoney`](#makkawindow2_addmoney) | Adds Macca in the window; negative takes away. |
| [`MakkaWindow2_AddTotal`](#makkawindow2_addtotal) | Adds an amount in the line that tells by how much the Macca change. |
| [`MakkaWindow2_CloseCost`](#makkawindow2_closecost) | Closes the line with a price. |
| [`MakkaWindow2_CloseMoney`](#makkawindow2_closemoney) | Closes the window with the party's Macca. |
| [`MakkaWindow2_CloseTotal`](#makkawindow2_closetotal) | Closes the line that tells by how much the Macca change. |
| [`MakkaWindow2_GetAnimState_Cost`](#makkawindow2_getanimstate_cost) | Tells whether the line with a price is closed, opening, open or closing. |
| [`MakkaWindow2_GetAnimState_Money`](#makkawindow2_getanimstate_money) | Tells whether the window with the party's Macca is closed, opening, open or closing. |
| [`MakkaWindow2_GetAnimState_Total`](#makkawindow2_getanimstate_total) | Tells whether the line with the change is closed, opening, open or closing. |
| [`MakkaWindow2_IsPlayingDigitAnim`](#makkawindow2_isplayingdigitanim) | Tells whether any digits still run. |
| [`MakkaWindow2_OpenCost`](#makkawindow2_opencost) | Shows the line with a price. |
| [`MakkaWindow2_OpenMoney`](#makkawindow2_openmoney) | Shows the window with the party's Macca. |
| [`MakkaWindow2_OpenTotal`](#makkawindow2_opentotal) | Shows the line that tells by how much the Macca change. |
| [`MakkaWindow2_SetCost`](#makkawindow2_setcost) | Writes a price into its line. |
| [`MakkaWindow2_SetCostColor`](#makkawindow2_setcostcolor) | Sets the colour of the price; the game makes it red when the Macca are not enough. |
| [`MakkaWindow2_SetMoney`](#makkawindow2_setmoney) | Writes an amount of Macca into the window. |
| [`MakkaWindow2_SetTotal`](#makkawindow2_settotal) | Writes an amount into the line that tells by how much the Macca change. |
| [`MakkaWindow2_SkipDigitAnim`](#makkawindow2_skipdigitanim) | Shows the final digits at once. |
| [`MiitsuWindow_AddPoint`](#miitsuwindow_addpoint) | Adds Glory in the window. The party's Glory stays as it is. |
| [`MiitsuWindow_AddTotal`](#miitsuwindow_addtotal) | Adds an amount in the line that tells by how much the Glory changes. |
| [`MiitsuWindow_CloseTotalWinidow`](#miitsuwindow_closetotalwinidow) | Closes the line that tells by how much the Glory changes. |
| [`MiitsuWindow_CloseWindow`](#miitsuwindow_closewindow) | Closes the window with the party's Glory. |
| [`MiitsuWindow_IsPlayingFrameIn`](#miitsuwindow_isplayingframein) | Tells whether the window with the Glory is opening. |
| [`MiitsuWindow_IsPlayingFramOut`](#miitsuwindow_isplayingframout) | Tells whether the window with the Glory is closing. |
| [`MiitsuWindow_IsPlayingPointAnim`](#miitsuwindow_isplayingpointanim) | Tells whether the digits of the Glory still run. |
| [`MiitsuWindow_IsShow`](#miitsuwindow_isshow) | Tells whether the window with the Glory is shown. |
| [`MiitsuWindow_OpenTotalWindow`](#miitsuwindow_opentotalwindow) | Shows the line that tells by how much the Glory changes. |
| [`MiitsuWindow_OpenWindow`](#miitsuwindow_openwindow) | Shows the window with the party's Glory. |
| [`MiitsuWindow_SetPoint`](#miitsuwindow_setpoint) | Writes an amount of Glory into the window. The party's Glory stays as it is. |
| [`MiitsuWindow_SetTotal`](#miitsuwindow_settotal) | Writes an amount into the line that tells by how much the Glory changes. |
| [`MiitsuWindow_SkipPointAnim`](#miitsuwindow_skippointanim) | Shows the final digits of the Glory at once. |
| [`MoonAge_addMoonAge`](#moonage_addmoonage) | Lets the moon go on by one step, in the game and in the corner. |
| [`MoonAge_addPlayerMoveCount`](#moonage_addplayermovecount) | Counts the time the player walks; after 15 seconds of it the moon goes on by one phase. |
| [`MoonAge_addTokyoLargeMapPlayerMoveCount`](#moonage_addtokyolargemapplayermovecount) | Counts the time the player moves on the map of Tokyo, for the moon. |
| [`MoonAge_changeMoonAge`](#moonage_changemoonage) | Sets the age of the moon, in the game and in the corner. |
| [`MoonAge_close`](#moonage_close) | Hides the moon in the corner. |
| [`MoonAge_getAnimationState`](#moonage_getanimationstate) | Tells whether the moon in the corner is hidden, coming, shown or going. |
| [`MoonAge_GetCounterUpdateSecond`](#moonage_getcounterupdatesecond) | Tells how often the time walked is counted for the moon. |
| [`MoonAge_open`](#moonage_open) | Shows the moon in the corner. |
| [`MoonAge_resetMoonAge`](#moonage_resetmoonage) | Sets the moon to the shrinking half moon (`E_MOON_AGE_HALF_REV`), as a scene of the story does. |
| [`MoonAge_SetCounterUpdateSecond`](#moonage_setcounterupdatesecond) | Sets how often the time walked is counted for the moon. |
| [`MsgWindowIsNextPageIconClicked`](#msgwindowisnextpageiconclicked) | Tells whether the player clicked the sign that turns a message's page. |
| [`ScreenTransition_fadeIn`](#screentransition_fadein) | Lets the picture come back after `ScreenTransition_fadeOut`. |
| [`ScreenTransition_fadeOut`](#screentransition_fadeout) | Lets the screen become dark. |
| [`ScreenTransition_getFadeState`](#screentransition_getfadestate) | Tells whether the screen is becoming dark, becoming clear or neither. |
| [`ScreenTransition_getFinishByFrame`](#screentransition_getfinishbyframe) | Tells how many frames the fading still takes. |
| [`ScreenTransition_isFadeFinish`](#screentransition_isfadefinish) | Tells whether the screen finished becoming dark or clear. |
| [`ScreenTransition_screenClear`](#screentransition_screenclear) | Makes the picture come back at once. |
| [`ScreenTransition_screenCover`](#screentransition_screencover) | Makes the screen dark at once. |
| [`UIIconHelpProc`](#uiiconhelpproc) | Runs the window that explains icons: opens, scrolls and closes it. |
| [`UIManager_IsSpawnedCtrlActors`](#uimanager_isspawnedctrlactors) | Tells whether all objects that run the windows are there. |

### CategoryWindow_alignNewIconAnim

Sets how far the blinking of the "new" signs is, so that all blink together.

```lua
smtvv.ui_manager.CategoryWindow_alignNewIconAnim(AnimFrame: number)
```

| Takes | Type | |
| --- | --- | --- |
| `AnimFrame` | number | the frame |

**Called by** 2 functions of the game's Blueprints, in `BP_ShopCtrl2`, `BP_KamuiWindowCtrl`.

*From the game's own Blueprints that use it.*

### CategoryWindow_close

Hides the row of tabs.

```lua
smtvv.ui_manager.CategoryWindow_close(IsSkipAnim: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `IsSkipAnim` | boolean | true hides it at once |

**Called by** 19 functions of the game's Blueprints, among them `BP_CampHelpCtrl`, `BP_CampItemCtrl`, `BP_CampQuestCtrl2`, `BP_ShopCtrl2`.

*From the game's own Blueprints that use it.*

### CategoryWindow_getCursorIndex

Tells which tab is chosen, from 0.

```lua
smtvv.ui_manager.CategoryWindow_getCursorIndex() -> CursorIndex: integer
```

**Gives** `CursorIndex` (integer)

In the game: `CategoryWindow_getCursorIndex()` gave `0` on the map and in a battle

**Called by** 4 functions of the game's Blueprints, in `BP_CampQuestCtrl2`, `BP_ShopCtrl2`, `BP_KamuiWindowCtrl`, `BP_UniteCharaPanelCtrl`.

*From the game's own Blueprints that use it. Seen in the running game.*

### CategoryWindow_getNewIconAnimFrame

Tells how far the blinking of the "new" signs is, or -1 without any.

```lua
smtvv.ui_manager.CategoryWindow_getNewIconAnimFrame() -> Frame: number
```

**Gives** `Frame` (number)

In the game: `CategoryWindow_getNewIconAnimFrame()` gave `-1` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `WB_ShopItemSlot2`, `WB_KamuiWindowPanel`.

*From the game's own Blueprints that use it. Seen in the running game.*

### CategoryWindow_getState

Tells whether the row of tabs is hidden, coming, shown or going.

```lua
smtvv.ui_manager.CategoryWindow_getState() -> State: E_CATEGORY_UI_STATE
```

**Gives** `State` ([E_CATEGORY_UI_STATE](enums.md#e_category_ui_state))

In the game: `CategoryWindow_getState()` gave `"NOT_ACTIVE"` on the map and in a battle

**Called by** 4 functions of the game's Blueprints, in `BP_CampHelpCtrl`, `BP_CampItemCtrl`, `BP_CampQuestCtrl2`, `BP_CampSkillCtrl`.

*From the game's own Blueprints that use it. Seen in the running game.*

### CategoryWindow_moveCursor

Goes to the next or the previous tab.

```lua
smtvv.ui_manager.CategoryWindow_moveCursor(MoveDirection: E_CATEGORY_CURSOR_MOVE_DIRECTION)
```

| Takes | Type | |
| --- | --- | --- |
| `MoveDirection` | [E_CATEGORY_CURSOR_MOVE_DIRECTION](enums.md#e_category_cursor_move_direction) | which way |

**Called by** 14 functions of the game's Blueprints, among them `BP_CampHelpCtrl`, `BP_CampItemCtrl`, `BP_CampQuestCtrl2`, `BP_ShopCtrl2`.

*From the game's own Blueprints that use it.*

### CategoryWindow_open

Shows the row of tabs a screen has at its top.

```lua
smtvv.ui_manager.CategoryWindow_open(WidgetPrio: E_WIDGET_PRIO, CategoryPattern: E_CATEGORY_PATTERN, FrameInPattern: E_CATEGORY_FRAMEIN_TYPE, DefaultCursorIdx: integer, IsSkipAnim: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `WidgetPrio` | [E_WIDGET_PRIO](enums.md#e_widget_prio) | how far in front it is |
| `CategoryPattern` | [E_CATEGORY_PATTERN](enums.md#e_category_pattern) | which tabs: those of the shop, the items, the quests, … |
| `FrameInPattern` | [E_CATEGORY_FRAMEIN_TYPE](enums.md#e_category_framein_type) | how it glides in |
| `DefaultCursorIdx` | integer | the tab that is chosen first, from 0 |
| `IsSkipAnim` | boolean | true shows it at once |

**Called by** 12 functions of the game's Blueprints, among them `BP_CampHelpCtrl`, `BP_CampItemCtrl`, `BP_CampQuestCtrl2`, `BP_ShopCtrl2`.

*From the game's own Blueprints that use it.*

### CategoryWindow_setCursorIndex

Chooses a tab.

```lua
smtvv.ui_manager.CategoryWindow_setCursorIndex(CursorIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `CursorIndex` | integer | the tab, from 0 |

**Called by** 10 functions of the game's Blueprints, among them `BP_CampHelpCtrl`, `BP_CampItemCtrl`, `BP_CampQuestCtrl2`, `BP_ShopCtrl2`.

*From the game's own Blueprints that use it.*

### CategoryWindow_setNewIconVisibility

Gives a tab its "new" sign or takes it away.

```lua
smtvv.ui_manager.CategoryWindow_setNewIconVisibility(CursorIndex: integer, IsVisible: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `CursorIndex` | integer | the tab, from 0 |
| `IsVisible` | boolean | true gives it |

**Called by** 6 functions of the game's Blueprints, in `BP_ShopCtrl2`, `BP_KamuiWindowCtrl`.

*From the game's own Blueprints that use it.*

### CategoryWindow_setPosition

Moves the row of tabs.

```lua
smtvv.ui_manager.CategoryWindow_setPosition(Position: Vector2D)
```

| Takes | Type | |
| --- | --- | --- |
| `Position` | [Vector2D](engine/values.md#vector2d) | where on the screen, 1,920 by 1,080 |

**Called by** 11 functions of the game's Blueprints, among them `BP_CampHelpCtrl`, `BP_CampItemCtrl`, `BP_CampQuestCtrl2`, `BP_ShopCtrl2`.

*From the game's own Blueprints that use it.*

### CreateSSPPositionData

Turns a place in a drawn window, measured from its middle, into one measured from the corner.

```lua
smtvv.ui_manager.CreateSSPPositionData(InVec: Vector2D, InSizeX: number, InSizeY: number) -> OutVec: Vector2D
```

| Takes | Type | |
| --- | --- | --- |
| `InVec` | [Vector2D](engine/values.md#vector2d) | the place |
| `InSizeX` | number | the window's width |
| `InSizeY` | number | the window's height |

**Gives** `OutVec` ([Vector2D](engine/values.md#vector2d))

In the game: `CreateSSPPositionData({X = 1, Y = 2}, 0.5, 0.5)` gave `{X = 0.25, Y = 0.75}` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BPL_UIManager`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetCommonUI_EventCtrl

Gives the object that tells screens when a shared window was clicked.

```lua
smtvv.ui_manager.GetCommonUI_EventCtrl() -> outActor: BP_CommonUI_EventCtrl_C
```

**Gives** `outActor` (BP_CommonUI_EventCtrl_C)

**Called by** 39 functions of the game's Blueprints, among them `BPL_UIManager`, `BP_CampHelpCtrl`, `BP_CampItemCtrl`, `BP_CampQuestCtrl2`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetSSPPositionDataByPartsName

Tells where on the screen a named part of a drawn window is, to put something there.

```lua
smtvv.ui_manager.GetSSPPositionDataByPartsName(InPartsName: name, InSSPData: SsPlayerWidget, InSizeX: number, InSizeY: number) -> OutVec: Vector2D
```

| Takes | Type | |
| --- | --- | --- |
| `InPartsName` | name | the part, such as "pos_title" |
| `InSSPData` | SsPlayerWidget | the drawn window |
| `InSizeX` | number | the window's width; the game uses 1,920 |
| `InSizeY` | number | the window's height; the game uses 1,080 |

**Gives** `OutVec` ([Vector2D](engine/values.md#vector2d))

**Called by** 76 functions of the game's Blueprints, among them `WB_CharaStatus`, `WB_ResultCharaPanel`, `WB_ResultTop`, `WB_BtlCommandMenu`.

*From the game's own Blueprints that use it.*

### LocationWindow_close

Hides the name of the place.

```lua
smtvv.ui_manager.LocationWindow_close(PlayAnim: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `PlayAnim` | boolean | true lets it glide out |

**Called by** 11 functions of the game's Blueprints, among them `MEC_Ryuketsu`, `BP_ShopCtrl2`, `BP_MapUICtrl`, `WB_Minimap`.

*From the game's own Blueprints that use it.*

### LocationWindow_getState

Tells whether the name of the place is hidden, coming, shown or going.

```lua
smtvv.ui_manager.LocationWindow_getState() -> State: E_LOCATION_WINDOW_STATE
```

**Gives** `State` ([E_LOCATION_WINDOW_STATE](enums.md#e_location_window_state))

**Called by** 4 functions of the game's Blueprints, in `MEC_Ryuketsu`, `BP_MapMakkaWinCtrl`, `BP_MapUICtrl`.

*From the game's own Blueprints that use it.*

### LocationWindow_open

Shows the name of the place.

```lua
smtvv.ui_manager.LocationWindow_open(InType: E_LOCATION_WINDOW_TYPE, PlayAnim: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `InType` | [E_LOCATION_WINDOW_TYPE](enums.md#e_location_window_type) | which look: a map, a shop, … |
| `PlayAnim` | boolean | true lets it glide in |

**Called by** 9 functions of the game's Blueprints, among them `BP_EventMissionBaseCommon`, `MEC_Ryuketsu`, `BP_ShopCtrl2`, `BP_MapUICtrl`.

*From the game's own Blueprints that use it.*

### LocationWindow_setAutomapName

Sets the name the large map shows.

```lua
smtvv.ui_manager.LocationWindow_setAutomapName(InName: text)
```

| Takes | Type | |
| --- | --- | --- |
| `InName` | text | the name |

**Called by** 2 functions of the game's Blueprints, in `WB_Minimap`.

*From the game's own Blueprints that use it.*

### LocationWindow_setFacilityName

Sets the name a shop or Leyline Fount shows.

```lua
smtvv.ui_manager.LocationWindow_setFacilityName(InName: text)
```

| Takes | Type | |
| --- | --- | --- |
| `InName` | text | the name |

**Called by** 3 functions of the game's Blueprints, in `BP_ShopCtrl2`, `WB_Ryuketsu`, `BP_UniteCtrl`.

*From the game's own Blueprints that use it.*

### LocationWindow_setMapName

Sets the name the map shows.

```lua
smtvv.ui_manager.LocationWindow_setMapName(InName: text)
```

| Takes | Type | |
| --- | --- | --- |
| `InName` | text | the name |

**Called by** 1 function of the game's Blueprints, in `BP_MapUICtrl`.

*From the game's own Blueprints that use it.*

### LocationWindow_setNormalColor

Gives the name of the place its usual colour.

```lua
smtvv.ui_manager.LocationWindow_setNormalColor()
```

**Called by** 1 function of the game's Blueprints, in `WB_Minimap`.

*From the game's own Blueprints that use it.*

### LocationWindow_setOtherColor

Gives the name of the place the colour for "not where you are", as the large map does.

```lua
smtvv.ui_manager.LocationWindow_setOtherColor()
```

**Called by** 1 function of the game's Blueprints, in `WB_Minimap`.

*From the game's own Blueprints that use it.*

### LocationWindow_setTokyoLargeMapName

Sets the name the map of Tokyo shows.

```lua
smtvv.ui_manager.LocationWindow_setTokyoLargeMapName(InName: text)
```

| Takes | Type | |
| --- | --- | --- |
| `InName` | text | the name |

**Called by** 2 functions of the game's Blueprints, in `BP_TokyoMap_PlaceChange`, `WB_TokyoMapUI`.

*From the game's own Blueprints that use it.*

### MakkaWindow2_AddCost

Adds to the price in its line.

```lua
smtvv.ui_manager.MakkaWindow2_AddCost(InNumber: integer, IsPlayAnimation: boolean, InDelayBeforeAnim: number)
```

| Takes | Type | |
| --- | --- | --- |
| `InNumber` | integer | the amount |
| `IsPlayAnimation` | boolean | true lets the digits run |
| `InDelayBeforeAnim` | number | the seconds before they run |

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### MakkaWindow2_AddMoney

Adds Macca in the window; negative takes away.

```lua
smtvv.ui_manager.MakkaWindow2_AddMoney(InNumber: integer, IsPlayAnimation: boolean, InDelayBeforeAnim: number, IsPlaySE: boolean, IsReflectGameData: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `InNumber` | integer | the amount |
| `IsPlayAnimation` | boolean | true lets the digits run |
| `InDelayBeforeAnim` | number | the seconds before they run; the game uses 0.35 |
| `IsPlaySE` | boolean | true plays the sound |
| `IsReflectGameData` | boolean | true also gives the party the Macca |

```lua
smtvv.ui_manager.MakkaWindow2_AddMoney(500, true, 0.35, true, true)
```

**Called by** 19 functions of the game's Blueprints, among them `BP_TalkCtrl`, `MM_M063_EM0070`, `BP_EventMiman_Answer`, `MM_M016_EM1480`.

*From the game's own Blueprints that use it.*

### MakkaWindow2_AddTotal

Adds an amount in the line that tells by how much the Macca change.

```lua
smtvv.ui_manager.MakkaWindow2_AddTotal(InNumber: integer, IsPlayAnimation: boolean, InDelayBeforeAnim: number)
```

| Takes | Type | |
| --- | --- | --- |
| `InNumber` | integer | the amount |
| `IsPlayAnimation` | boolean | true lets the digits run |
| `InDelayBeforeAnim` | number | the seconds before they run |

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### MakkaWindow2_CloseCost

Closes the line with a price.

```lua
smtvv.ui_manager.MakkaWindow2_CloseCost(IsSkipAnimation: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `IsSkipAnimation` | boolean | true closes it at once |

**Called by** 1 function of the game's Blueprints, in `BP_StatusUICtrl`.

*From the game's own Blueprints that use it.*

### MakkaWindow2_CloseMoney

Closes the window with the party's Macca.

```lua
smtvv.ui_manager.MakkaWindow2_CloseMoney(IsSkipAnimation: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `IsSkipAnimation` | boolean | true closes it at once |

**Called by** 35 functions of the game's Blueprints, among them `BP_TalkCtrl`, `BP_StatusUICtrl`, `MM_M063_EM0070`, `BP_EventMiman_Answer`.

*From the game's own Blueprints that use it.*

### MakkaWindow2_CloseTotal

Closes the line that tells by how much the Macca change.

```lua
smtvv.ui_manager.MakkaWindow2_CloseTotal(IsSkipAnimation: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `IsSkipAnimation` | boolean | true closes it at once |

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### MakkaWindow2_GetAnimState_Cost

Tells whether the line with a price is closed, opening, open or closing.

```lua
smtvv.ui_manager.MakkaWindow2_GetAnimState_Cost() -> AnimState: E_MakkaWindowAnimState
```

**Gives** `AnimState` ([E_MakkaWindowAnimState](enums.md#e_makkawindowanimstate))

In the game: `MakkaWindow2_GetAnimState_Cost()` gave `"SETUP"` on the map and in a battle

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### MakkaWindow2_GetAnimState_Money

Tells whether the window with the party's Macca is closed, opening, open or closing.

```lua
smtvv.ui_manager.MakkaWindow2_GetAnimState_Money() -> AnimState: E_MakkaWindowAnimState
```

**Gives** `AnimState` ([E_MakkaWindowAnimState](enums.md#e_makkawindowanimstate))

In the game: `MakkaWindow2_GetAnimState_Money()` gave `"SETUP"` on the map and in a battle

**Called by** 14 functions of the game's Blueprints, among them `BP_TalkCtrl`, `MM_M063_EM0070`, `BP_EventMiman_Answer`, `MM_M016_EM1480`.

*From the game's own Blueprints that use it. Seen in the running game.*

### MakkaWindow2_GetAnimState_Total

Tells whether the line with the change is closed, opening, open or closing.

```lua
smtvv.ui_manager.MakkaWindow2_GetAnimState_Total() -> AnimState: E_MakkaWindowAnimState
```

**Gives** `AnimState` ([E_MakkaWindowAnimState](enums.md#e_makkawindowanimstate))

In the game: `MakkaWindow2_GetAnimState_Total()` gave `"SETUP"` on the map and in a battle

**Called by** 14 functions of the game's Blueprints, among them `BP_TalkCtrl`, `MM_M063_EM0070`, `BP_EventMiman_Answer`, `MM_M016_EM1480`.

*From the game's own Blueprints that use it. Seen in the running game.*

### MakkaWindow2_IsPlayingDigitAnim

Tells whether any digits still run.

```lua
smtvv.ui_manager.MakkaWindow2_IsPlayingDigitAnim() -> IsPlaying: boolean
```

**Gives** `IsPlaying` (boolean)

In the game: `MakkaWindow2_IsPlayingDigitAnim()` gave `false` on the map and in a battle

**Called by** 19 functions of the game's Blueprints, among them `BP_TalkCtrl`, `MM_M063_EM0070`, `BP_EventMiman_Answer`, `MM_M016_EM1480`.

*From the game's own Blueprints that use it. Seen in the running game.*

### MakkaWindow2_OpenCost

Shows the line with a price.

```lua
smtvv.ui_manager.MakkaWindow2_OpenCost(IsSkipAnimation: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `IsSkipAnimation` | boolean | true shows it at once |

**Called by** 1 function of the game's Blueprints, in `BP_StatusUICtrl`.

*From the game's own Blueprints that use it.*

### MakkaWindow2_OpenMoney

Shows the window with the party's Macca.

```lua
smtvv.ui_manager.MakkaWindow2_OpenMoney(IsSkipAnimation: boolean, IsSetPartyMakka: boolean, WIthOpenTotalWindow: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `IsSkipAnimation` | boolean | true shows it at once |
| `IsSetPartyMakka` | boolean | true fills in the party's Macca, as the game does |
| `WIthOpenTotalWindow` | boolean | true also opens the line below that shows a change |

```lua
smtvv.ui_manager.MakkaWindow2_OpenMoney(false, true, false)
```

**Called by** 23 functions of the game's Blueprints, among them `BP_TalkCtrl`, `BP_StatusUICtrl`, `MM_M063_EM0070`, `BP_EventMiman_Answer`.

*From the game's own Blueprints that use it.*

### MakkaWindow2_OpenTotal

Shows the line that tells by how much the Macca change.

```lua
smtvv.ui_manager.MakkaWindow2_OpenTotal(IsSkipAnimation: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `IsSkipAnimation` | boolean | true shows it at once |

**Called by** 1 function of the game's Blueprints, in `MM_M061_EM2380`.

*From the game's own Blueprints that use it.*

### MakkaWindow2_SetCost

Writes a price into its line.

```lua
smtvv.ui_manager.MakkaWindow2_SetCost(InNumber: integer, IsPlayAnimation: boolean, InDelayBeforeAnim: number)
```

| Takes | Type | |
| --- | --- | --- |
| `InNumber` | integer | the price |
| `IsPlayAnimation` | boolean | true lets the digits run |
| `InDelayBeforeAnim` | number | the seconds before they run |

**Called by** 2 functions of the game's Blueprints, in `BP_StatusUICtrl`.

*From the game's own Blueprints that use it.*

### MakkaWindow2_SetCostColor

Sets the colour of the price; the game makes it red when the Macca are not enough.

```lua
smtvv.ui_manager.MakkaWindow2_SetCostColor(InColor: LinearColor)
```

| Takes | Type | |
| --- | --- | --- |
| `InColor` | [LinearColor](engine/values.md#linearcolor) | the colour |

**Called by** 3 functions of the game's Blueprints, in `BP_StatusUICtrl`.

*From the game's own Blueprints that use it.*

### MakkaWindow2_SetMoney

Writes an amount of Macca into the window.

```lua
smtvv.ui_manager.MakkaWindow2_SetMoney(InNumber: integer, IsPlayAnimation: boolean, InDelayBeforeAnim: number, IsPlaySE: boolean, IsReflectGameData: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `InNumber` | integer | the amount |
| `IsPlayAnimation` | boolean | true lets the digits run |
| `InDelayBeforeAnim` | number | the seconds before they run |
| `IsPlaySE` | boolean | true plays the sound |
| `IsReflectGameData` | boolean | true also gives the party that amount |

**Called by** 1 function of the game's Blueprints, in `BP_MapMakkaWinCtrl`.

*From the game's own Blueprints that use it.*

### MakkaWindow2_SetTotal

Writes an amount into the line that tells by how much the Macca change.

```lua
smtvv.ui_manager.MakkaWindow2_SetTotal(InNumber: integer, IsPlayAnimation: boolean, InDelayBeforeAnim: number)
```

| Takes | Type | |
| --- | --- | --- |
| `InNumber` | integer | the amount, negative for a price |
| `IsPlayAnimation` | boolean | true lets the digits run |
| `InDelayBeforeAnim` | number | the seconds before they run |

**Called by** 38 functions of the game's Blueprints, among them `BP_TalkCtrl`, `BP_StatusUICtrl`, `MM_M063_EM0070`, `BP_EventMiman_Answer`.

*From the game's own Blueprints that use it.*

### MakkaWindow2_SkipDigitAnim

Shows the final digits at once.

```lua
smtvv.ui_manager.MakkaWindow2_SkipDigitAnim()
```

**Called by** 17 functions of the game's Blueprints, among them `BP_StatusUICtrl`, `BP_MapMakkaWinCtrl`, `BP_ShopCtrl2`, `BP_HealCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### MiitsuWindow_AddPoint

Adds Glory in the window. The party's Glory stays as it is.

```lua
smtvv.ui_manager.MiitsuWindow_AddPoint(AddNum: integer, PlayAnim: boolean, PlaySE: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `AddNum` | integer | the amount |
| `PlayAnim` | boolean | true lets the digits run |
| `PlaySE` | boolean | true plays the sound |

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### MiitsuWindow_AddTotal

Adds an amount in the line that tells by how much the Glory changes.

```lua
smtvv.ui_manager.MiitsuWindow_AddTotal(AddNum: integer, PlayAnim: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `AddNum` | integer | the amount |
| `PlayAnim` | boolean | true lets the digits run |

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### MiitsuWindow_CloseTotalWinidow

Closes the line that tells by how much the Glory changes.

```lua
smtvv.ui_manager.MiitsuWindow_CloseTotalWinidow(NotPlayAnim: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `NotPlayAnim` | boolean | true closes it at once |

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### MiitsuWindow_CloseWindow

Closes the window with the party's Glory.

```lua
smtvv.ui_manager.MiitsuWindow_CloseWindow(NotPlayAnim: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `NotPlayAnim` | boolean | true closes it at once |

**Called by** 4 functions of the game's Blueprints, in `BP_MapMakkaWinCtrl`, `BP_CampTopCtrl`, `BP_KamuiWindowCtrl`, `BP_CampCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### MiitsuWindow_IsPlayingFrameIn

Tells whether the window with the Glory is opening.

```lua
smtvv.ui_manager.MiitsuWindow_IsPlayingFrameIn() -> IsPlaying: boolean
```

**Gives** `IsPlaying` (boolean)

In the game: `MiitsuWindow_IsPlayingFrameIn()` gave `false` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*From the game's own Blueprints that use it. Seen in the running game.*

### MiitsuWindow_IsPlayingFramOut

Tells whether the window with the Glory is closing.

```lua
smtvv.ui_manager.MiitsuWindow_IsPlayingFramOut() -> IsPlaying: boolean
```

**Gives** `IsPlaying` (boolean)

In the game: `MiitsuWindow_IsPlayingFramOut()` gave `false` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*From the game's own Blueprints that use it. Seen in the running game.*

### MiitsuWindow_IsPlayingPointAnim

Tells whether the digits of the Glory still run.

```lua
smtvv.ui_manager.MiitsuWindow_IsPlayingPointAnim() -> IsPlaying: boolean
```

**Gives** `IsPlaying` (boolean)

**Called by** 3 functions of the game's Blueprints, in `BP_MapMakkaWinCtrl`, `BP_KamuiWindowCtrl`, `BP_CampCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### MiitsuWindow_IsShow

Tells whether the window with the Glory is shown.

```lua
smtvv.ui_manager.MiitsuWindow_IsShow() -> IsShow: boolean
```

**Gives** `IsShow` (boolean)

**Called by** 2 functions of the game's Blueprints, in `BP_MapMakkaWinCtrl`, `BP_CampCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### MiitsuWindow_OpenTotalWindow

Shows the line that tells by how much the Glory changes.

```lua
smtvv.ui_manager.MiitsuWindow_OpenTotalWindow(NotPlayAnim: boolean, IsUnderMakkaWin: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `NotPlayAnim` | boolean | true shows it at once |
| `IsUnderMakkaWin` | boolean | true puts it below the window with the Macca |

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### MiitsuWindow_OpenWindow

Shows the window with the party's Glory.

```lua
smtvv.ui_manager.MiitsuWindow_OpenWindow(NotPlayAnim: boolean, IsUnderMakkaWin: boolean, WithOpenTotalWindow: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `NotPlayAnim` | boolean | true shows it at once |
| `IsUnderMakkaWin` | boolean | true puts it below the window with the Macca |
| `WithOpenTotalWindow` | boolean | true also opens the line that tells the change |

**Called by** 4 functions of the game's Blueprints, in `BP_MapMakkaWinCtrl`, `BP_CampTopCtrl`, `BP_KamuiWindowCtrl`, `BP_CampCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### MiitsuWindow_SetPoint

Writes an amount of Glory into the window. The party's Glory stays as it is.

```lua
smtvv.ui_manager.MiitsuWindow_SetPoint(NewNum: integer, PlayAnim: boolean, PlaySE: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `NewNum` | integer | the amount |
| `PlayAnim` | boolean | true lets the digits run |
| `PlaySE` | boolean | true plays the sound |

**Called by** 5 functions of the game's Blueprints, in `BP_MapMakkaWinCtrl`, `BP_CampTopCtrl`, `BP_KamuiWindowCtrl`, `BP_CampCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### MiitsuWindow_SetTotal

Writes an amount into the line that tells by how much the Glory changes.

```lua
smtvv.ui_manager.MiitsuWindow_SetTotal(NewNum: integer, PlayAnim: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `NewNum` | integer | the amount |
| `PlayAnim` | boolean | true lets the digits run |

**Called by** 4 functions of the game's Blueprints, in `BP_MapMakkaWinCtrl`, `BP_KamuiWindowCtrl`, `BP_CampCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### MiitsuWindow_SkipPointAnim

Shows the final digits of the Glory at once.

```lua
smtvv.ui_manager.MiitsuWindow_SkipPointAnim()
```

**Called by** 3 functions of the game's Blueprints, in `BP_MapMakkaWinCtrl`, `BP_KamuiWindowCtrl`, `BP_CampCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### MoonAge_addMoonAge

Lets the moon go on by one step, in the game and in the corner.

```lua
smtvv.ui_manager.MoonAge_addMoonAge()
```

**Called by** 1 function of the game's Blueprints, in `MM_M060_EM2332`.

*From the game's own Blueprints that use it. Seen in the running game.*

### MoonAge_addPlayerMoveCount

Counts the time the player walks; after 15 seconds of it the moon goes on by one phase.

```lua
smtvv.ui_manager.MoonAge_addPlayerMoveCount(inDeltaSeconds: number)
```

| Takes | Type | |
| --- | --- | --- |
| `inDeltaSeconds` | number | the seconds walked |

**Called by** 1 function of the game's Blueprints, in `PlayerBase`.

*From the game's own Blueprints that use it. Seen in the running game.*

### MoonAge_addTokyoLargeMapPlayerMoveCount

Counts the time the player moves on the map of Tokyo, for the moon.

```lua
smtvv.ui_manager.MoonAge_addTokyoLargeMapPlayerMoveCount(inDeltaSeconds: number)
```

| Takes | Type | |
| --- | --- | --- |
| `inDeltaSeconds` | number | the seconds moved |

**Called by** 1 function of the game's Blueprints, in `TokyoMapPlayerController`.

*From the game's own Blueprints that use it.*

### MoonAge_changeMoonAge

Sets the age of the moon, in the game and in the corner.

```lua
smtvv.ui_manager.MoonAge_changeMoonAge(inTyoe: E_MOON_AGE)
```

| Takes | Type | |
| --- | --- | --- |
| `inTyoe` | [E_MOON_AGE](enums.md#e_moon_age) | the age |

**Called by** 1 function of the game's Blueprints, in `BP_MapDebug_MoonAge`.

*From the game's own Blueprints that use it. Seen in the running game.*

### MoonAge_close

Hides the moon in the corner.

```lua
smtvv.ui_manager.MoonAge_close(inAnimation: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `inAnimation` | boolean | true lets it glide out |

**Called by** 45 functions of the game's Blueprints, among them `BattleCommand`, `BattleMain`, `BP_StatusUICtrl`, `MM_M061_E0243`.

*From the game's own Blueprints that use it.*

### MoonAge_getAnimationState

Tells whether the moon in the corner is hidden, coming, shown or going.

```lua
smtvv.ui_manager.MoonAge_getAnimationState() -> outState: E_MoonAgeAnimationState
```

**Gives** `outState` ([E_MoonAgeAnimationState](enums.md#e_moonageanimationstate))

In the game: `MoonAge_getAnimationState()` gave `"Hide"` on the map; `MoonAge_getAnimationState()` gave `"Display"` in a battle

**Called by** 9 functions of the game's Blueprints, in `BattleEventBase`, `BattleMain`, `MEC_Ryuketsu`, `BP_UniteCtrl`.

*From the game's own Blueprints that use it. Seen in the running game.*

### MoonAge_GetCounterUpdateSecond

Tells how often the time walked is counted for the moon.

```lua
smtvv.ui_manager.MoonAge_GetCounterUpdateSecond() -> CounterUpdateSecond: number
```

**Gives** the seconds; 1 at first

In the game: `MoonAge_GetCounterUpdateSecond()` gave `1` on the map and in a battle

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### MoonAge_open

Shows the moon in the corner.

```lua
smtvv.ui_manager.MoonAge_open(inAnimation: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `inAnimation` | boolean | true lets it glide in |

**Called by** 36 functions of the game's Blueprints, among them `BattleEventBase`, `BattleCharAction`, `BattleMain`, `BP_StatusUICtrl`.

*From the game's own Blueprints that use it.*

### MoonAge_resetMoonAge

Sets the moon to the shrinking half moon (`E_MOON_AGE_HALF_REV`), as a scene of the story does.

```lua
smtvv.ui_manager.MoonAge_resetMoonAge()
```

**Called by** 1 function of the game's Blueprints, in `LV_E0235`.

*From the game's own Blueprints that use it. Seen in the running game.*

### MoonAge_SetCounterUpdateSecond

Sets how often the time walked is counted for the moon.

```lua
smtvv.ui_manager.MoonAge_SetCounterUpdateSecond(InSecond: number)
```

| Takes | Type | |
| --- | --- | --- |
| `InSecond` | number | the seconds |

**Called by** 1 function of the game's Blueprints, in `BP_MapDebug_MoonAge`.

*From the game's own Blueprints that use it. Seen in the running game.*

### MsgWindowIsNextPageIconClicked

Tells whether the player clicked the sign that turns a message's page.

```lua
smtvv.ui_manager.MsgWindowIsNextPageIconClicked() -> OutClicked: boolean
```

**Gives** `OutClicked` (boolean)

**Called by** 5 functions of the game's Blueprints, among them `BP_CampItemCtrl`, `BP_ShopCtrl2`, `BP_KamuiWindowCtrl`, `BP_CampCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### ScreenTransition_fadeIn

Lets the picture come back after `ScreenTransition_fadeOut`.

```lua
smtvv.ui_manager.ScreenTransition_fadeIn(inType: E_ScreenTransitionFadeType)
```

| Takes | Type | |
| --- | --- | --- |
| `inType` | [E_ScreenTransitionFadeType](enums.md#e_screentransitionfadetype) | how; the game uses 1 |

**Called by** 118 functions of the game's Blueprints, among them `BP_DebugResultSpawner`, `BP_EventStatueLvUp`, `BP_EventAreaActor`, `MM_M062_E0380`.

*From the game's own Blueprints that use it.*

### ScreenTransition_fadeOut

Lets the screen become dark.

```lua
smtvv.ui_manager.ScreenTransition_fadeOut(inType: E_ScreenTransitionFadeType)
```

| Takes | Type | |
| --- | --- | --- |
| `inType` | [E_ScreenTransitionFadeType](enums.md#e_screentransitionfadetype) | how; the game uses 1 |

**Called by** 111 functions of the game's Blueprints, among them `BP_CampCotrol_2`, `MM_M062_E0380`, `MM_M062_E0386`, `MM_M062_E0390`.

**See** [`ScreenTransition_fadeIn`](#screentransition_fadein), [`ScreenTransition_isFadeFinish`](#screentransition_isfadefinish)

*From the game's own Blueprints that use it.*

### ScreenTransition_getFadeState

Tells whether the screen is becoming dark, becoming clear or neither.

```lua
smtvv.ui_manager.ScreenTransition_getFadeState() -> outType: E_UI_FADE_STATE
```

**Gives** `outType` ([E_UI_FADE_STATE](enums.md#e_ui_fade_state))

In the game: `ScreenTransition_getFadeState()` gave `"E_UI_FADE_STATE_NONE"` on the map and in a battle

**Called by** 8 functions of the game's Blueprints, among them `BP_CampCotrol_2`, `PlayerBase`, `BP_EventAreaActor`, `MapCommonCtrl`.

*From the game's own Blueprints that use it. Seen in the running game.*

### ScreenTransition_getFinishByFrame

Tells how many frames the fading still takes.

```lua
smtvv.ui_manager.ScreenTransition_getFinishByFrame() -> outValue: number
```

**Gives** `outValue` (number)

In the game: `ScreenTransition_getFinishByFrame()` gave `0` on the map and in a battle

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### ScreenTransition_isFadeFinish

Tells whether the screen finished becoming dark or clear.

```lua
smtvv.ui_manager.ScreenTransition_isFadeFinish() -> outValue: boolean
```

**Gives** `outValue` (boolean)

In the game: `ScreenTransition_isFadeFinish()` gave `true` on the map and in a battle

**Called by** 110 functions of the game's Blueprints, among them `BP_CampCotrol_2`, `MM_M062_E0380`, `MM_M062_E0386`, `MM_M062_E0390`.

*From the game's own Blueprints that use it. Seen in the running game.*

### ScreenTransition_screenClear

Makes the picture come back at once.

```lua
smtvv.ui_manager.ScreenTransition_screenClear()
```

**Called by** 12 functions of the game's Blueprints, among them `BP_UIDebug_FadeTransition`, `BP_EventSave_M030_Direct`, `BP_EventSave_M050_Direct`, `BP_EventSave_M096_Direct`.

*From the game's own Blueprints that use it.*

### ScreenTransition_screenCover

Makes the screen dark at once.

```lua
smtvv.ui_manager.ScreenTransition_screenCover(inType: E_ScreenTransitionFadeType)
```

| Takes | Type | |
| --- | --- | --- |
| `inType` | [E_ScreenTransitionFadeType](enums.md#e_screentransitionfadetype) | how; the game uses 0 and 1 |

**Called by** 2 functions of the game's Blueprints, in `BattleMain`, `BP_CampCotrol_2`.

*From the game's own Blueprints that use it.*

### UIIconHelpProc

Runs the window that explains icons: opens, scrolls and closes it.

```lua
smtvv.ui_manager.UIIconHelpProc()
```

**Called by** 3 functions of the game's Blueprints, in `BP_CampTopCtrl`, `BP_BattleCharaPanelCtrl`, `BP_UniteCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### UIManager_IsSpawnedCtrlActors

Tells whether all objects that run the windows are there.

```lua
smtvv.ui_manager.UIManager_IsSpawnedCtrlActors() -> Complete: boolean
```

**Gives** `Complete` (boolean)

In the game: `UIManager_IsSpawnedCtrlActors()` gave `true` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `ProjectGameMode`.

*From the game's own Blueprints that use it. Seen in the running game.*
