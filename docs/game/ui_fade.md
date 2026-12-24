# Fading the screen

`smtvv.ui_fade`, the game's `UIFade`.

Makes the screen dark or white and clear again, as between two scenes.

| Function | What it does |
| --- | --- |
| [`CallDebug`](#calldebug) | A help for the makers. |
| [`FadeClear`](#fadeclear) | Makes the screen clear at once. |
| [`FadeIn_BeforeColor`](#fadein_beforecolor) | Makes the screen clear again from the colour used last. |
| [`FadeIn_Black`](#fadein_black) | Makes the screen clear again from black. |
| [`FadeIn_Color`](#fadein_color) | Makes the screen clear again from a colour. |
| [`FadeIn_White`](#fadein_white) | Makes the screen clear again from white. |
| [`FadeOut_BeforeColor`](#fadeout_beforecolor) | Fills the screen with the colour used last. |
| [`FadeOut_Black`](#fadeout_black) | Makes the screen black. |
| [`FadeOut_Color`](#fadeout_color) | Fills the screen with a colour. |
| [`FadeOut_White`](#fadeout_white) | Makes the screen white. |
| [`GetBP_ScreenFade`](#getbp_screenfade) | Gives the object that fades the screen. |
| [`GetFadeState`](#getfadestate) | Tells whether the screen is clear, filled, or on its way. |
| [`IsFadeAnim`](#isfadeanim) | Tells whether the screen is on its way. |
| [`IsFadeIn`](#isfadein) | Tells whether the screen became clear again. |
| [`IsFadeOut`](#isfadeout) | Tells whether the screen is filled. |
| [`IsFadePaused`](#isfadepaused) | Tells whether the fading stands still. |
| [`SetFadePaused`](#setfadepaused) | Lets the fading stand still, or go on. |

### CallDebug

A help for the makers.

```lua
smtvv.ui_fade.CallDebug()
```

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### FadeClear

Makes the screen clear at once.

```lua
smtvv.ui_fade.FadeClear()
```

**Called by** 12 functions of the game's Blueprints, among them `BP_UIDebug_FadeTransition`, `ProjectGameMode`, `EncountActor_New`, `MapDaathEnemyBase`.

*From the game's own Blueprints that use it.*

### FadeIn_BeforeColor

Makes the screen clear again from the colour used last.

```lua
smtvv.ui_fade.FadeIn_BeforeColor(Time: number, isInterrupt: boolean) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Time` | number | the seconds it takes; 0 for at once |
| `isInterrupt` | boolean | true ends a fading that still runs |

**Gives** boolean

**Called by** 13 functions of the game's Blueprints, among them `BattleEventBase`, `EB_GameOver`, `BeginRenzokuEncount`, `OOMAGATOKI`.

*Read in its code. From the game's own Blueprints that use it.*

### FadeIn_Black

Makes the screen clear again from black.

```lua
smtvv.ui_fade.FadeIn_Black(Time: number, isInterrupt: boolean) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Time` | number | the seconds it takes; 0 for at once |
| `isInterrupt` | boolean | true ends a fading that still runs |

**Gives** boolean

**Called by** 324 functions of the game's Blueprints, among them `BeginRenzokuEncount`, `BattleActionTask`, `BattleEventSystem`, `BP_TalkCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### FadeIn_Color

Makes the screen clear again from a colour.

```lua
smtvv.ui_fade.FadeIn_Color(Color: Color, Time: number, isInterrupt: boolean) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Color` | [Color](engine/values.md#color) | the colour, each part 0 to 255 |
| `Time` | number | the seconds it takes; 0 for at once |
| `isInterrupt` | boolean | true ends a fading that still runs |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### FadeIn_White

Makes the screen clear again from white.

```lua
smtvv.ui_fade.FadeIn_White(Time: number, isInterrupt: boolean) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Time` | number | the seconds it takes; 0 for at once |
| `isInterrupt` | boolean | true ends a fading that still runs |

**Gives** boolean

**Called by** 245 functions of the game's Blueprints, among them `sk_322`, `BattleActionTask`, `MM_M016_E0890_Direct`, `MM_M030_E0525`.

*Read in its code. From the game's own Blueprints that use it.*

### FadeOut_BeforeColor

Fills the screen with the colour used last.

```lua
smtvv.ui_fade.FadeOut_BeforeColor(Time: number, isInterrupt: boolean) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Time` | number | the seconds it takes; 0 for at once |
| `isInterrupt` | boolean | true ends a fading that still runs |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### FadeOut_Black

Makes the screen black.

```lua
smtvv.ui_fade.FadeOut_Black(Time: number, isInterrupt: boolean) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Time` | number | the seconds it takes; 0 for at once |
| `isInterrupt` | boolean | true ends a fading that still runs |

**Gives** boolean

```lua
smtvv.ui_fade.FadeOut_Black(0.5, false)
```

**Called by** 347 functions of the game's Blueprints, among them `EB_GameOver`, `BattleActionTask`, `BattleEventSystem`, `BattleMain`.

*Read in its code. From the game's own Blueprints that use it.*

### FadeOut_Color

Fills the screen with a colour.

```lua
smtvv.ui_fade.FadeOut_Color(Color: Color, Time: number, isInterrupt: boolean) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Color` | [Color](engine/values.md#color) | the colour, each part 0 to 255 |
| `Time` | number | the seconds it takes; 0 for at once |
| `isInterrupt` | boolean | true ends a fading that still runs |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### FadeOut_White

Makes the screen white.

```lua
smtvv.ui_fade.FadeOut_White(Time: number, isInterrupt: boolean) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Time` | number | the seconds it takes; 0 for at once |
| `isInterrupt` | boolean | true ends a fading that still runs |

**Gives** boolean

**Called by** 254 functions of the game's Blueprints, among them `BattleHitStopCtrl`, `sk_322`, `BattleActionTask`, `Pla355`.

*From the game's own Blueprints that use it.*

### GetBP_ScreenFade

Gives the object that fades the screen.

```lua
smtvv.ui_fade.GetBP_ScreenFade() -> UIFadeBase
```

**Gives** UIFadeBase

**Called by** 200 functions of the game's Blueprints, among them `BP_TalkCtrl`, `MapCommonCtrl`, `BP_Traport`, `BP_CoasterSpline`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetFadeState

Tells whether the screen is clear, filled, or on its way.

```lua
smtvv.ui_fade.GetFadeState() -> E_UI_FADE_STATE
```

**Gives** [E_UI_FADE_STATE](enums.md#e_ui_fade_state)

In the game: `GetFadeState()` gave `"E_UI_FADE_STATE_NONE"` on the map and in a battle

**Called by** 37 functions of the game's Blueprints, among them `BattleEventBase`, `EB0090_BOSS_JOKA`, `EB_GameOver`, `BeginRenzokuEncount`.

*From the game's own Blueprints that use it. Seen in the running game.*

### IsFadeAnim

Tells whether the screen is on its way.

```lua
smtvv.ui_fade.IsFadeAnim() -> boolean
```

**Gives** boolean

In the game: `IsFadeAnim()` gave `false` on the map and in a battle

**Called by** 10 functions of the game's Blueprints, among them `EB_GameOver`, `BattleActionTask`, `BattleMain`, `BP_TitleCtrl`.

*From the game's own Blueprints that use it. Seen in the running game.*

### IsFadeIn

Tells whether the screen became clear again.

```lua
smtvv.ui_fade.IsFadeIn() -> boolean
```

**Gives** boolean

In the game: `IsFadeIn()` gave `false` on the map and in a battle

**Called by** 13 functions of the game's Blueprints, among them `MM_EM2330`, `MM_EM2350`, `MM_EM2570`, `MM_EM2571`.

*From the game's own Blueprints that use it. Seen in the running game.*

### IsFadeOut

Tells whether the screen is filled.

```lua
smtvv.ui_fade.IsFadeOut() -> boolean
```

**Gives** boolean

In the game: `IsFadeOut()` gave `false` on the map and in a battle

**Called by** 18 functions of the game's Blueprints, among them `BattleMain`, `BP_EventUniteLvUp`, `MM_EM2330`, `MM_EM2350`.

*From the game's own Blueprints that use it. Seen in the running game.*

### IsFadePaused

Tells whether the fading stands still.

```lua
smtvv.ui_fade.IsFadePaused() -> boolean
```

**Gives** boolean

In the game: `IsFadePaused()` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### SetFadePaused

Lets the fading stand still, or go on.

```lua
smtvv.ui_fade.SetFadePaused(sw: boolean) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `sw` | boolean | true for still |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_EventPause`.

*Read in its code. From the game's own Blueprints that use it.*
