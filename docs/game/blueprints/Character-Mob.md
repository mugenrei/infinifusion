# Blueprints: Character / Mob

People in a crowd.

How to call or watch them is under [the game's classes](../classes.md).

### MobBase_C

One person of a crowd, with a motion and colors by chance.

`/Game/Blueprints/Character/Mob/Base/MobBase.MobBase_C`, a kind of `Actor`.

```lua
TempHidden()
RandomChoice(InList: list of integer) -> InList: list of integer, OutID: integer
RandomColor(InList: list of LinearColor) -> InList: list of LinearColor, OutColor: LinearColor
DMIRandomColor(Mesh: SkeletalMeshComponent, ColorList: list of LinearColor, RandomColor: boolean, FixColor: LinearColor) -> Mesh: SkeletalMeshComponent, ColorList: list of LinearColor, OutDMI: MaterialInstanceDynamic, OutColor: LinearColor
PrintLog()
RandomizeAnimationPosition()
ApplyLightingChannel()
```

### BP_MobMoveList_C

Crowd figures that go together.

`/Game/Blueprints/Character/Mob/SplineMove/BP_MobMoveList.BP_MobMoveList_C`, a kind of `Actor`.

```lua
OnStartMove(MobBase: MobBase_C)
OnStopMove(MobBase: MobBase_C)
GetIdleMob() -> Return: MobBase_C
```

### BP_MobSplineMoveSpawner_C

Sends crowd figures along a curve, one after the other.

`/Game/Blueprints/Character/Mob/SplineMove/BP_MobSplineMoveSpawner.BP_MobSplineMoveSpawner_C`, a kind of `Actor`.

```lua
EventShowMob()
EventHideMob()
OnArriveSplineEnd(ThisComponent: BPC_CharaSplineMover_C)
InitializeSpawnTimer()
StartMove(MobBase: MobBase_C, IsFirst: boolean) -> SplineMover: BPC_CharaSplineMover_C
StopMove(SplineMover: BPC_CharaSplineMover_C)
```
