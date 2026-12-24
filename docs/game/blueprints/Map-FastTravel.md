# Blueprints: Map / FastTravel

How to call or watch them is under [the game's classes](../classes.md).

### BP_FastTravelPoint_C

A place the player can travel to.

`/Game/Blueprints/Map/FastTravel/BP_FastTravelPoint.BP_FastTravelPoint_C`, a kind of `MapActorCore_C`.

```lua
GetNameText() -> return: text
```

### BP_Traport_C

Does the traveling: fade out, move, fade in.

`/Game/Blueprints/Map/FastTravel/BP_Traport.BP_Traport_C`, a kind of `Actor`.

```lua
FinishFadeIn()
FinishFadeOut()
DgGimmickResetSameMap(SameArea: boolean)
IsSameArea() -> SameArea: boolean
DgGimmickResetOtherMap()
```
