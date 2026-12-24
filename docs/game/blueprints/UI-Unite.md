# Blueprints: UI / Unite

Pictures of a fusion.

How to call or watch them is under [the game's classes](../classes.md).

### WB_UniteBG_C

What is behind it.

`/Game/Blueprints/UI/Unite/WB_UniteBG.WB_UniteBG_C`, a kind of `UserWidget`.

```lua
SetUniteBGPosition()
InUniteBG(AnimPackName_Fusion: name, bInAnim: boolean)
OutUniteBG()
SetDispBlur(bDisp: boolean)
EndPlayAnimInBG(Player: SsPlayerWidget, AnimPackName: name, AnimName: name) -> Player: SsPlayerWidget
```

### WB_UniteHits_C

How many results the search found.

`/Game/Blueprints/UI/Unite/WB_UniteHits.WB_UniteHits_C`, a kind of `UserWidget`.

```lua
SetNumber(InNumber: integer)
SetNumberBase(InImage: Image, InNumber: integer)
SetNumberBase2(InImage: Image, InNumber: integer)
InWindow(InHits: integer, bInAnim: boolean)
OutWindow()
```

### WB_UnitePossibleLv_C

Up to which level the player can have a demon.

`/Game/Blueprints/UI/Unite/WB_UnitePossibleLv.WB_UnitePossibleLv_C`, a kind of `UserWidget`.

```lua
SetNumber(InNumber: integer)
SetNumberBase(InImage: Image, InNumber: integer)
SetNumberBase2(InImage: Image, InNumber: integer)
InWindow(InLv: integer, bInAnim: boolean)
OutWindow()
SetFaceIcon(IconID: integer)
```

### WB_UniteRegistration_C

How much of the Compendium is filled.

`/Game/Blueprints/UI/Unite/WB_UniteRegistration.WB_UniteRegistration_C`, a kind of `UserWidget`.

```lua
SetNumberColor(InColorAndOpacity: LinearColor)
SetNumber(InNumber: integer)
SetNumberBase(InImage: Image, InNumber: integer)
InWindow(InNumber: integer, bInAnim: boolean)
OutWindow()
```

### WB_UniteSummonFlash_C

The flash as a demon is called.

`/Game/Blueprints/UI/Unite/WB_UniteSummonFlash.WB_UniteSummonFlash_C`, a kind of `UserWidget`.

```lua
StartFlash()
```
