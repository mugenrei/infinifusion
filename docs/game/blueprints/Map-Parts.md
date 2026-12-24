# Blueprints: Map / Parts

Pieces of the scenery that move.

How to call or watch them is under [the game's classes](../classes.md).

### BP_BillboardActor_C

A flat picture that always faces the camera.

`/Game/Blueprints/Map/Parts/Common/BP_BillboardActor.BP_BillboardActor_C`, a kind of `Actor`.

```lua
FindLookAtRotation(Start: Vector, Target: Vector, ZOnly: boolean) -> Rotator
```

### MP_GodRay_C

A ray of light.

`/Game/Blueprints/Map/Parts/Common/MP_GodRay.MP_GodRay_C`, a kind of `Actor`.

```lua
UpdateOpacity(NewOpacity: number)
```

### MP_UltraDynamicSky_C

The sky.

`/Game/Blueprints/Map/Parts/Common/MP_UltraDynamicSky.MP_UltraDynamicSky_C`, a kind of `Actor`.

```lua
Set Solar Angle()
Set Material Variables()
SetHorizonBaseColor(Color: LinearColor)
GetHorizonBaseColor() -> Color: LinearColor
```

### BP_wheel_gateA_C

A gate in the Shakan.

`/Game/Blueprints/Map/Parts/Daath/Dungeon_Wheel/BP_wheel_gateA.BP_wheel_gateA_C`, a kind of `MapActorCore_C`.

```lua
InitIconEndBattle(BtlEndType: E_BTL_END, ChainEncountNum: integer)
Init()
MoveOverlappingDevil()
IsShouldClose() -> IsShouldClose: boolean
SwitchLoopSE(NewSE: AtomComponent) -> NewSE: AtomComponent
ResetLoopSE()
IsPlayerOverlap(OtherActor: Actor) -> OtherActor: Actor, IsPlayer: boolean
IsInOriginalState() -> original: boolean
```

### BP_wheel_gateA_static_C

A gate in the Shakan.

`/Game/Blueprints/Map/Parts/Daath/Dungeon_Wheel/BP_wheel_gateA_static.BP_wheel_gateA_static_C`, a kind of `MapActorCore_C`.

```lua
MoveOverlappingDevil()
IsShouldClose() -> IsShouldClose: boolean
SwitchLoopSE(NewSE: AtomComponent) -> NewSE: AtomComponent
ResetLoopSE()
IsPlayerOverlap(OtherActor: Actor) -> OtherActor: Actor, IsPlayer: boolean
IsInOriginalState() -> original: boolean
```

### BP_chaos_gateA_v1_C

A gate in the Demon King's Castle.

`/Game/Blueprints/Map/Parts/Daath/chaos_dungeon/BP_chaos_gateA_v1.BP_chaos_gateA_v1_C`, a kind of `MapActorCore_C`.

```lua
MoveOverlappingDevil()
IsShouldClose() -> IsShouldClose: boolean
SwitchLoopSE(NewSE: AtomComponent) -> NewSE: AtomComponent
ResetLoopSE()
IsPlayerOverlap(OtherActor: Actor) -> OtherActor: Actor, IsPlayer: boolean
```

### BP_konton_gateA_v1_C

A gate in the Demon King's Castle.

`/Game/Blueprints/Map/Parts/Daath/chaos_dungeon/konton/BP_konton_gateA_v1.BP_konton_gateA_v1_C`, a kind of `MapActorCore_C`.

```lua
MoveOverlappingDevil()
IsShouldClose() -> IsShouldClose: boolean
SwitchLoopSE(NewSE: AtomComponent) -> NewSE: AtomComponent
ResetLoopSE()
```

### BP_DG_ToMove_C

The crystals that let time move and stop in the Temple of Eternity.

`/Game/Blueprints/Map/Parts/Daath/law_dungeon/BP_DG_ToMove.BP_DG_ToMove_C`, a kind of `MapEventHit_Type_SHit_C`.

```lua
LinkModel()
MoveParticles()
RestoreEffectParam()
```

### BP_DG_ToStop_C

The crystals that let time move and stop in the Temple of Eternity.

`/Game/Blueprints/Map/Parts/Daath/law_dungeon/BP_DG_ToStop.BP_DG_ToStop_C`, a kind of `MapEventHit_Type_SHit_C`.

```lua
LinkModel()
StopParticles()
ChangeEffectParam()
```

### BP_law_gateA_v1_C

A gate in the Temple of Eternity; the other two close as time stops or moves.

`/Game/Blueprints/Map/Parts/Daath/law_dungeon/BP_law_gateA_v1.BP_law_gateA_v1_C`, a kind of `MapActorCore_C`.

```lua
MoveOverlappingDevil()
IsShouldClose() -> IsShouldClose: boolean
SwitchLoopSE(NewSE: AtomComponent) -> NewSE: AtomComponent
ResetLoopSE()
IsPlayerOverlap(OtherActor: Actor) -> OtherActor: Actor, IsPlayer: boolean
```

### BP_law_movegateA_C

A gate in the Temple of Eternity; the other two close as time stops or moves.

`/Game/Blueprints/Map/Parts/Daath/law_dungeon/BP_law_movegateA.BP_law_movegateA_C`, a kind of `Actor`.

```lua
WaitAnim(IsStop: boolean)
```

### BP_law_stopgateA_C

A gate in the Temple of Eternity; the other two close as time stops or moves.

`/Game/Blueprints/Map/Parts/Daath/law_dungeon/BP_law_stopgateA.BP_law_stopgateA_C`, a kind of `Actor`.

```lua
WaitAnim(IsStop: boolean)
```

### MP_CrowdAng_C

Flat pictures of a crowd, angels and demons.

`/Game/Blueprints/Map/Parts/LargeMap/MP_CrowdAng.MP_CrowdAng_C`, a kind of `PaperFlipbookActor`.

```lua
Crowd_reset(cam_pos: Vector)
```

### MP_CrowdDev_C

Flat pictures of a crowd, angels and demons.

`/Game/Blueprints/Map/Parts/LargeMap/MP_CrowdDev.MP_CrowdDev_C`, a kind of `PaperFlipbookActor`.

```lua
Crowd_reset(cam_pos: Vector)
```

### BP_School_Classroom_Door_C

A classroom's door.

`/Game/Blueprints/Map/Parts/Tokyo/School/BP_School_Classroom_Door.BP_School_Classroom_Door_C`, a kind of `MapEventHit_Type_AAction_C`.

```lua
door open(reverse: boolean)
```

### BattleField_kakunin_C

A battle's ground the makers used for checks.

`/Game/Blueprints/Map/Parts/Tokyo/School_break/BattleField_kakunin.BattleField_kakunin_C`, a kind of `BattleFieldCheckerBase_C`.

```lua
ApplyEncount()
MakeEnemySide(symbolActor: CharaBase_C, aroundDevil: list of CharaBase_C, SpawnIDList: list of integer) -> aroundDevil: list of CharaBase_C, SpawnIDList: list of integer
MakePlayerSide(isJump: boolean)
GetAddPost(index: integer) -> Output: SceneComponent
MakeEnemySideNoLoad(enemyList: list of CharaBase_C) -> enemyList: list of CharaBase_C
GetCommandBoxTransform() -> retValue: Transform
SetFieldCollisionEnable(sw: boolean)
```
