# Blueprints: Event / Mob

How to call or watch them is under [the game's classes](../classes.md).

### EventMobBase_C

One person of a crowd in a scene. It also has the functions of [`CustomPawn`](../classes/CustomPawn.md).

`/Game/Blueprints/Event/Mob/EventMobBase.EventMobBase_C`, a kind of `CharaBaseLight_C`.

```lua
RandomChoice(InList: list of integer) -> InList: list of integer, OutID: integer
RandomColor(inList: list of LinearColor, NowColor: LinearColor) -> inList: list of LinearColor, OutColor: LinearColor
DMIRandomColor(Mesh: SkeletalMeshComponent, ColorList: list of LinearColor, RandomColor: boolean, FixColor: LinearColor) -> ColorList: list of LinearColor, OutDMI: MaterialInstanceDynamic, OutColor: LinearColor
ApplyLightingChannel()
```
