# Blueprints: Map / Daath

How to call or watch them is under [the game's classes](../classes.md).

### BP_OneWayCtrl_C

A way that closes behind the player: what they came through is solid from then on.

`/Game/Blueprints/Map/Daath/BP_OneWayCtrl.BP_OneWayCtrl_C`, a kind of `Actor`.

```lua
カスタムイベント_0(OverlappedActor: Actor, OtherActor: Actor)
Init()
OnComponentEndOverlap(OverlappedComponent: PrimitiveComponent, OtherActor: Actor, OtherComp: PrimitiveComponent, OtherBodyIndex: integer)
OnBeginOverlap_ForceOnFlag(OverlappedActor: Actor, OtherActor: Actor)
```

### DAF_Base_C

Sand and smoke in the air.

`/Game/Blueprints/Map/Daath/EFF/DAF_Base.DAF_Base_C`, a kind of `Actor`.

```lua
Visible(Visible: boolean)
```

### DAF_CommonSandSmoke_C

Sand and smoke in the air.

`/Game/Blueprints/Map/Daath/EFF/DAF_CommonSandSmoke.DAF_CommonSandSmoke_C`, a kind of `DAF_Base_C`.

```lua
OnSystemFinished_イベント_0(PSystem: ParticleSystemComponent)
```

### BPI_EnvCtrl_C

Answered by `BP_EnvChange`, `BP_HeightFogCtrlBox`, `BP_HeightFogCtrlBox_ForBattle`, `BP_HeightFogCtrlSphere`.

`/Game/Blueprints/Map/Daath/EnvCtrl/BPI_EnvCtrl.BPI_EnvCtrl_C`, a kind of `Interface`.

```lua
BPI_EnvReset()
```
