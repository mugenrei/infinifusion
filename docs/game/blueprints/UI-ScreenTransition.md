# Blueprints: UI / ScreenTransition

How to call or watch them is under [the game's classes](../classes.md).

### BPI_ScreenTransition_C

Answered by `BP_ScreenTransitionCtrl`.

`/Game/Blueprints/UI/ScreenTransition/BPI_ScreenTransition.BPI_ScreenTransition_C`, a kind of `Interface`.

```lua
fadeIn(type: E_ScreenTransitionFadeType)
fadeOut(type: E_ScreenTransitionFadeType)
isFadeFinish() -> outValue: boolean
getFinishByFrame() -> outValue: number
getCaptureTexture() -> outTexture: Texture2D
setCaptureTexture(inTexture: Texture2D)
resetParameter()
getFadeState() -> outType: E_UI_FADE_STATE
screenCover(inType: E_ScreenTransitionFadeType)
screenClear()
```

### WB_ScreenTransition_C

The picture that covers the screen between two places.

`/Game/Blueprints/UI/ScreenTransition/WB_ScreenTransition.WB_ScreenTransition_C`, a kind of `UserWidget`.

```lua
SetTransitionTexture(inTexture: Texture2D)
FadeIn(inType: E_ScreenTransitionFadeType)
FadeOut(inType: E_ScreenTransitionFadeType)
Clear()
Cover(inType: E_ScreenTransitionFadeType)
SetVectorValue(ParameterName: name, Value: LinearColor)
PlayStart(AnimType: integer, ScreenType: E_ScreenTransitionFadeType, StartFrame: number)
UpdateAnim(PastTime: number) -> AnimEnd: boolean
InitTexture(ScreenType: E_ScreenTransitionFadeType)
PlaySsPlayer(AnimType: integer, StartFrame: number)
IsEndAnim() -> IsEnd: boolean
GetFinishByFrame() -> OutFrame: number
GetFadeState() -> FadeState: E_UI_FADE_STATE
UpdateUV(bForceUpdate: boolean)
```
