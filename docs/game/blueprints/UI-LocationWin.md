# Blueprints: UI / LocationWin

How to call or watch them is under [the game's classes](../classes.md).

### BPI_LocationWinCtrl_C

Answered by `BP_LocationWinCtrl`.

`/Game/Blueprints/UI/LocationWin/BPI_LocationWinCtrl.BPI_LocationWinCtrl_C`, a kind of `Interface`.

```lua
open(InType: E_LOCATION_WINDOW_TYPE, PlayAnim: boolean)
close(PlayAnim: boolean)
BPI_setFacilityName(InName: text)
BPI_getCurrentName() -> OutText: text
BPI_setTokyoLargeMapPlaceName(InName: text)
BPI_setOtherColor()
BPI_setNormalColor()
BPI_setMapName(InName: text)
BPI_setAutomapName(InName: text)
BPI_getState() -> State: E_LOCATION_WINDOW_STATE
```

### WB_LocationWin_C

The name of a place as the player arrives.

`/Game/Blueprints/UI/LocationWin/WB_LocationWin.WB_LocationWin_C`, a kind of `UserWidget`.

```lua
close(PlayAnim: boolean)
open(PlayAnim: boolean)
GetMapAreaNameText() -> text
SetOtherColor()
SetNormalColor()
Get_AtRichText_Location_ColorAndOpacity_0() -> SlateColor
SetCurrentText(InText: text) -> InText: text
GetState() -> State: E_LOCATION_WINDOW_STATE
```
