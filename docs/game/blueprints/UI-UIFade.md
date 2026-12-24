# Blueprints: UI / UIFade

How to call or watch them is under [the game's classes](../classes.md).

### BPI_ScreenFade_C

Answered by `BP_ScreenFade`.

`/Game/Blueprints/UI/UIFade/BPI_ScreenFade.BPI_ScreenFade_C`, a kind of `Interface`.

```lua
BPI_EndFadeIn()
BPI_EndFadeOut()
```

### BP_ScreenFade_C

The fade to a color. It also has the functions of [`UIFadeBase`](../classes/UIFadeBase.md).

`/Game/Blueprints/UI/UIFade/BP_ScreenFade.BP_ScreenFade_C`, a kind of `UIFadeBase`.

```lua
GetWBScreenFade(IsCreate: boolean) -> Widget: WB_ScreenFade_C
DeleteWBScreenFade()
DebugPrint_NoWidget()
```

### WB_ScreenFade_C

The fade to a color. It also has the functions of [`UIFadePause`](../classes/UIFadePause.md).

`/Game/Blueprints/UI/UIFade/WB_ScreenFade.WB_ScreenFade_C`, a kind of `UIFadePause`.

```lua
PlayAnimTime(DeltaTime: number)
PlayScreenFadeIn(Color: LinearColor, Time: number, isInterrupt: boolean)
PlayScreenFadeOut(Color: LinearColor, Time: number, isInterrupt: boolean)
SetColor(Color: LinearColor)
Clear()
GetAnimSpeed(Time: number, DefaultTime: number) -> Speed: number
GetFadeState() -> State: E_UI_FADE_STATE
SetFadeOut()
CallEvDispach(FadeState: E_UI_FADE_STATE)
Calc_AnimInterrptTime(CallFadeState: E_UI_FADE_STATE) -> StartTime: number, EndTime: number
DebugPrint()
CheckCallEvDispach(EndState: E_UI_FADE_STATE)
```
