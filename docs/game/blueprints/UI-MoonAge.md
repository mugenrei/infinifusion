# Blueprints: UI / MoonAge

How to call or watch them is under [the game's classes](../classes.md).

### BPI_MoonAgeCtrl_C

Answered by `BP_MoonAgeCtrl`.

`/Game/Blueprints/UI/MoonAge/BPI_MoonAgeCtrl.BPI_MoonAgeCtrl_C`, a kind of `Interface`.

```lua
BPI_OpenMoonAge(inAnimation: boolean)
BPI_CloseMoonAge(inAnimation: boolean)
BPI_SetMoonAge(inMoonType: E_MOON_AGE)
BPI_AddMoonAge()
BPI_ResetMoonAge()
BPI_AddPlayerMoveCount_Normal(inDeltaSeconds: number)
BPI_AddPlayerMoveCount_TokyoLargeMap(inDeltaSeconds: number)
BPI_SetMoonAgeCntUpdateTime(InSecond: number)
BPI_GetMoonAgeCntUpdateTime() -> CounterUpdateTime: number
BPI_GetMoonAgeAnimState() -> outState: E_MoonAgeAnimationState
```

### BP_MoonAgeCtrl_C

The moon in the corner. It also has the functions of [`MoonAgeBase`](../classes/MoonAgeBase.md).

`/Game/Blueprints/UI/MoonAge/BP_MoonAgeCtrl.BP_MoonAgeCtrl_C`, a kind of `MoonAgeBase`.

```lua
PlayMoonChangeSE()
SetWidgetAnimState(InAnimState: E_MoonAgeAnimationState)
AddPlayerMoveCnt(IsLargeMap: boolean, InDeltaSeconds: number)
```

### WB_MoonAge_C

The moon in the corner.

`/Game/Blueprints/UI/MoonAge/WB_MoonAge.WB_MoonAge_C`, a kind of `UserWidget`.

```lua
close(inAnimation: boolean)
open(inAnimation: boolean)
playBGAnimation()
getMoonAnimPackName(inType: E_MOON_AGE) -> outName: name
changeMoonAge(inType: E_MOON_AGE)
setImageNumber(inImage: Image, inUPosition: integer, inVPosition: integer)
getMoonNumber(inType: E_MOON_AGE) -> outNumber: integer
isShowNumber(inType: E_MOON_AGE) -> outShow: boolean
getFontAnimPackName(inType: E_MOON_AGE) -> outName: name
checkVisibility()
changeState(inState: E_MoonAgeState)
isPlayAnimation() -> outPlay: boolean
initializePosition()
```
