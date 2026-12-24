# Blueprints: Facility / Shop

How to call or watch them is under [the game's classes](../classes.md).

### BPI_ShopLevel_C

Answered by `LV_m104_01_BG`.

`/Game/Blueprints/Facility/Shop/BPI_ShopLevel.BPI_ShopLevel_C`, a kind of `Interface`.

```lua
GetNpcGustave() -> OutPawn: Pawn
UseShopCamera() -> bOk: boolean
UseBuyCamera() -> bOk: boolean
GetShopCamera_Top() -> CameraActor: CameraActor
GetShopCamera_Shopping() -> CameraActor: CameraActor
GetShopCamera_ChangeGlory() -> CameraActor: CameraActor
```

### BP_ShopCtrlBase_C

What a shop's screen has in common: its fades.

`/Game/Blueprints/Facility/Shop/BP_ShopCtrlBase.BP_ShopCtrlBase_C`, a kind of `Actor`.

```lua
CallEvShopExitFadeOut()
CallEvShopEnterFadeOut()
```

### BP_EvEnterShop_C

Entering the shop, with what the owner says about relics.

`/Game/Blueprints/Facility/Shop/ShopEvent/BP_EvEnterShop.BP_EvEnterShop_C`, a kind of `Actor`.

```lua
StartEvent()
CheckRelicMsg() -> bNeedMsg: boolean
```
