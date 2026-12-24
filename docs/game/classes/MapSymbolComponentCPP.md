# A demon on the map

`/Script/Project.MapSymbolComponentCPP`, a kind of `ActorComponent`.

The part of every demon that walks around on a map and decides what it does: stroll, notice you, chase, return. The Blueprint `MapSymbolBaseCompornent_C` (the makers' spelling) builds on it and holds the decisions; here are the movement and the clocks. The functions ending in `_cpp` are that Blueprint's helpers.

| Function | What it does |
| --- | --- |
| [`AddDeltaSecAfterMove`](#adddeltasecaftermove) | Adds to them. |
| [`AddNextLocation`](#addnextlocation) | Moves that place by a distance. |
| [`AsyncLineTrace`](#asynclinetrace) | Looks for an obstacle between two places; the answer comes later. |
| [`Calc_ShouldChangeDir_NearbySymbols`](#calc_shouldchangedir_nearbysymbols) | Works out whether it must turn so as not to run into other demons. |
| [`CalcNextLocation_StickWall_cpp`](#calcnextlocation_stickwall_cpp) | Lets it slide along a wall. |
| [`CalcRouteCore`](#calcroutecore) | Works out a way to a place along the points of the map. |
| [`CalcSlope_cpp`](#calcslope_cpp) | Works out how it moves on a slope. |
| [`CheckAttackMotionCounterEnd_cpp`](#checkattackmotioncounterend_cpp) | Tells whether the attack is over. |
| [`CheckRender`](#checkrender) | Tells whether it was drawn just now. |
| [`CheckSomeTimes_cpp`](#checksometimes_cpp) | Tells whether the slow questions, such as whether it sees you, are due. They are not asked in every picture. |
| [`CheckSomeTimes_Long_cpp`](#checksometimes_long_cpp) | The same with a longer clock. |
| [`CheckSomeTimes_Short_cpp`](#checksometimes_short_cpp) | The same with a shorter clock. |
| [`CheckUniqueSymbolBGM`](#checkuniquesymbolbgm) | Tells whether this one brings the music of a strong enemy. |
| [`ConvertDevilLevel`](#convertdevillevel) | Gives the level a demon has on the map. |
| [`GetDeltaSecAfterMove`](#getdeltasecaftermove) | Gives the seconds since it last moved. |
| [`GetMotionBlendAlpha_cpp`](#getmotionblendalpha_cpp) | Gives how far it is, 0 to 1. |
| [`GetMotionBlendCounterEnd_cpp`](#getmotionblendcounterend_cpp) | Gives how long it takes. |
| [`GetNearSymbols`](#getnearsymbols) | Lists the demons near this one. |
| [`GetPrevLocation`](#getprevlocation) | Gives where it was before. |
| [`GetPrevRotation`](#getprevrotation) | Gives where it looked before. |
| [`GetSpaceWhenSpawning`](#getspacewhenspawning) | Gives how much room it needs to appear. |
| [`Notify_EndInhale_Begin`](#notify_endinhale_begin) | The Blueprint does what begins with the end of breathing in. |
| [`Notify_EndInhale_End`](#notify_endinhale_end) | The Blueprint does what comes after it. |
| [`Notify_EndInhale_Tick`](#notify_endinhale_tick) | The Blueprint does what goes on meanwhile. |
| [`Notify_StartInhale_Begin`](#notify_startinhale_begin) | The Blueprint does what begins with the start of breathing in. |
| [`Notify_StartInhale_End`](#notify_startinhale_end) | The Blueprint does what comes after it. |
| [`Notify_StartInhale_Tick`](#notify_startinhale_tick) | The Blueprint does what goes on meanwhile. |
| [`ReserveAsyncLineTrace`](#reserveasynclinetrace) | The Blueprint takes that answer. |
| [`SetNextLocation`](#setnextlocation) | Sets where it goes in this step. |
| [`SetNextRotation`](#setnextrotation) | Sets where it looks after this step. |
| [`StartAttackMotionCounter_cpp`](#startattackmotioncounter_cpp) | Starts the clock of its attack. |
| [`StartMotionBlendCounter_cpp`](#startmotionblendcounter_cpp) | Starts the change from one movement to the next. |
| [`TraceStickWall_cpp`](#tracestickwall_cpp) | Looks along a wall for the next hit. |
| [`UpdateActCounter`](#updateactcounter) | Moves the clock of what it is doing on. |
| [`UpdateAttackMotionCounter_cpp`](#updateattackmotioncounter_cpp) | Moves that on. |
| [`UpdateLocationInfo`](#updatelocationinfo) | Notes where the demon is before it moves. |
| [`UpdateMotionBlendCounter_cpp`](#updatemotionblendcounter_cpp) | Moves that on. |
| [`UpdateSomeTimes_cpp`](#updatesometimes_cpp) | Moves those three clocks on. |

### AddDeltaSecAfterMove

Adds to them.

```lua
AddDeltaSecAfterMove(deltaSec: number)
```

| Takes | Type | |
| --- | --- | --- |
| `deltaSec` | number | seconds |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### AddNextLocation

Moves that place by a distance.

```lua
AddNextLocation(Add: Vector)
```

| Takes | Type | |
| --- | --- | --- |
| `Add` | [Vector](../engine/values.md#vector) | the distance |

**Called by** 1 function of the game's Blueprints, in `MapSymbolBaseCompornent`.

*Read in its code. From the game's own Blueprints that use it.*

### AsyncLineTrace

Looks for an obstacle between two places; the answer comes later.

```lua
AsyncLineTrace(StartPos: Vector, goalPos: Vector, Channel: ECollisionChannel)
```

| Takes | Type | |
| --- | --- | --- |
| `StartPos` | [Vector](../engine/values.md#vector) | from |
| `goalPos` | [Vector](../engine/values.md#vector) | to |
| `Channel` | [ECollisionChannel](../engine/values.md#ecollisionchannel) | what counts as an obstacle |

**Called by** no Blueprint of the game.

*Read in its code.*

### Calc_ShouldChangeDir_NearbySymbols

Works out whether it must turn so as not to run into other demons.

```lua
Calc_ShouldChangeDir_NearbySymbols(isTarget: boolean, target: Vector, DevilLength: number, PlayerLength: number) -> ShouldChange: boolean, TargetVec: Vector
```

| Takes | Type | |
| --- | --- | --- |
| `isTarget` | boolean | true if it has somewhere to go |
| `target` | [Vector](../engine/values.md#vector) | that place |
| `DevilLength` | number | how much room it leaves to demons |
| `PlayerLength` | number | how much room it leaves to the player |

**Gives** whether, and the direction instead

**Called by** 4 functions of the game's Blueprints, in `MapSymbolBaseCompornent`.

*Read in its code. From the game's own Blueprints that use it.*

### CalcNextLocation_StickWall_cpp

Lets it slide along a wall.

```lua
CalcNextLocation_StickWall_cpp(CollisionProfileName: name, ground: boolean, HitNormal: Vector, traceFrameCount: integer, symbolSize: Vector, climbableHeight: number, collisionHeight: number, drawDebugTrace: EDrawDebugTrace) -> out_hit: boolean, out_wallLocation: Vector, out_deltaMove: Vector
```

| Takes | Type | |
| --- | --- | --- |
| `CollisionProfileName` | name | what counts as an obstacle |
| `ground` | boolean | true on the ground |
| `HitNormal` | [Vector](../engine/values.md#vector) | which way the wall faces |
| `traceFrameCount` | integer | for how many pictures ahead |
| `symbolSize` | [Vector](../engine/values.md#vector) | how big the demon is |
| `climbableHeight` | number | how high a step it climbs |
| `collisionHeight` | number | how high the demon is |
| `drawDebugTrace` | [EDrawDebugTrace](../engine/values.md#edrawdebugtrace) | not used in the retail game |

**Gives** whether it hit something, and where it goes

**Called by** 1 function of the game's Blueprints, in `MapSymbolBaseCompornent`.

*Read in its code. From the game's own Blueprints that use it.*

### CalcRouteCore

Works out a way to a place along the points of the map.

```lua
CalcRouteCore(routeNodeList: list of MapSymbolRouteNode, StartLoc: Vector, goalLoc: Vector, CollisionProfileName: name, routeNodeSpace: number, Radius: number, Fly: boolean) -> Success: boolean, resultRoute: list of Vector, straightHit: HitResult
```

| Takes | Type | |
| --- | --- | --- |
| `routeNodeList` | list of [MapSymbolRouteNode](../structs.md#mapsymbolroutenode) | the points |
| `StartLoc` | [Vector](../engine/values.md#vector) | from |
| `goalLoc` | [Vector](../engine/values.md#vector) | to |
| `CollisionProfileName` | name | what counts as an obstacle |
| `routeNodeSpace` | number | how far apart the points are |
| `Radius` | number | how wide the demon is |
| `Fly` | boolean | true for one that flies |

**Gives** whether there is a way, its points and what stands in the straight line

**Called by** 1 function of the game's Blueprints, in `MapSymbolBaseCompornent`.

*Read in its code. From the game's own Blueprints that use it.*

### CalcSlope_cpp

Works out how it moves on a slope.

```lua
CalcSlope_cpp(Slope: number, HitNormal: Vector, climbableHeight: number, CollisionRadius: number, collisionHeight: number, CollisionProfileName: name, drawDebugTrace: EDrawDebugTrace, willMove: boolean) -> out_move: boolean, out_deltaMove: Vector, out_adjustMin: number, out_adjustMax: number
```

| Takes | Type | |
| --- | --- | --- |
| `Slope` | number | how steep, in degrees; only from 45 to 100 is anything done |
| `HitNormal` | [Vector](../engine/values.md#vector) | which way the wall faces |
| `climbableHeight` | number | how high a step it climbs |
| `CollisionRadius` | number | how wide the demon is |
| `collisionHeight` | number | how high the demon is |
| `CollisionProfileName` | name | what counts as an obstacle |
| `drawDebugTrace` | [EDrawDebugTrace](../engine/values.md#edrawdebugtrace) | not used in the retail game |
| `willMove` | boolean | true if it is moving |

**Gives** whether it moves, how far, and between which heights

**Called by** 1 function of the game's Blueprints, in `MapSymbolBaseCompornent`.

*Read in its code. From the game's own Blueprints that use it.*

### CheckAttackMotionCounterEnd_cpp

Tells whether the attack is over.

```lua
CheckAttackMotionCounterEnd_cpp() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `MapSymbolBaseCompornent`.

*Read in its code. From the game's own Blueprints that use it.*

### CheckRender

Tells whether it was drawn just now.

```lua
CheckRender() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `WB_MapDebug_SymbolView`.

*Read in its code. From the game's own Blueprints that use it.*

### CheckSomeTimes_cpp

Tells whether the slow questions, such as whether it sees you, are due. They are not asked in every picture.

```lua
CheckSomeTimes_cpp() -> boolean
```

**Gives** boolean

**Called by** 5 functions of the game's Blueprints, in `MapSymbolBaseCompornent`.

*Read in its code. From the game's own Blueprints that use it.*

### CheckSomeTimes_Long_cpp

The same with a longer clock.

```lua
CheckSomeTimes_Long_cpp() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `MapSymbolBaseCompornent`.

*Read in its code. From the game's own Blueprints that use it.*

### CheckSomeTimes_Short_cpp

The same with a shorter clock.

```lua
CheckSomeTimes_Short_cpp() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `MapSymbolBaseCompornent`.

*Read in its code. From the game's own Blueprints that use it.*

### CheckUniqueSymbolBGM

Tells whether this one brings the music of a strong enemy.

```lua
CheckUniqueSymbolBGM() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `MapCommonCtrl`.

*From the game's own Blueprints that use it.*

### ConvertDevilLevel

Gives the level a demon has on the map.

```lua
ConvertDevilLevel(DevilID: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the demon |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `MapSymbolBaseCompornent`.

*Read in its code. From the game's own Blueprints that use it.*

### GetDeltaSecAfterMove

Gives the seconds since it last moved.

```lua
GetDeltaSecAfterMove() -> number
```

**Gives** number

**Called by** no Blueprint of the game.

*Read in its code.*

### GetMotionBlendAlpha_cpp

Gives how far it is, 0 to 1.

```lua
GetMotionBlendAlpha_cpp() -> number
```

**Gives** number

**Called by** 2 functions of the game's Blueprints, in `MapSymbolBaseCompornent`.

*Read in its code. From the game's own Blueprints that use it.*

### GetMotionBlendCounterEnd_cpp

Gives how long it takes.

```lua
GetMotionBlendCounterEnd_cpp() -> number
```

**Gives** number

**Called by** 1 function of the game's Blueprints, in `MapSymbolBaseCompornent`.

*From the game's own Blueprints that use it.*

### GetNearSymbols

Lists the demons near this one.

```lua
GetNearSymbols() -> list of CustomPawn
```

**Gives** list of CustomPawn

**Called by** 1 function of the game's Blueprints, in `MapSymbolBaseCompornent`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetPrevLocation

Gives where it was before.

```lua
GetPrevLocation() -> Vector
```

**Gives** [Vector](../engine/values.md#vector)

**Called by** 1 function of the game's Blueprints, in `WB_MapDebug_OneSymbolView`.

*From the game's own Blueprints that use it.*

### GetPrevRotation

Gives where it looked before.

```lua
GetPrevRotation() -> Rotator
```

**Gives** [Rotator](../engine/values.md#rotator)

**Called by** no Blueprint of the game.

*Read in its code.*

### GetSpaceWhenSpawning

Gives how much room it needs to appear.

```lua
GetSpaceWhenSpawning() -> number
```

**Gives** number

**Called by** no Blueprint of the game.

*Read in its code.*

### Notify_EndInhale_Begin

The Blueprint does what begins with the end of breathing in.

```lua
Notify_EndInhale_Begin(totalTime: number)
```

| Takes | Type | |
| --- | --- | --- |
| `totalTime` | number | seconds it takes |

**Called by** 2 functions of the game's Blueprints, in `AnimNotifyState_MapSymbolEndInhale`, `MapSymbolBaseCompornent`.

*Only from its name and types: a guess.*

### Notify_EndInhale_End

The Blueprint does what comes after it.

```lua
Notify_EndInhale_End()
```

**Called by** 2 functions of the game's Blueprints, in `AnimNotifyState_MapSymbolEndInhale`, `MapSymbolBaseCompornent`.

*Only from its name and types: a guess.*

### Notify_EndInhale_Tick

The Blueprint does what goes on meanwhile.

```lua
Notify_EndInhale_Tick(deltaSec: number)
```

| Takes | Type | |
| --- | --- | --- |
| `deltaSec` | number | seconds since the last picture |

**Called by** 2 functions of the game's Blueprints, in `AnimNotifyState_MapSymbolEndInhale`, `MapSymbolBaseCompornent`.

*Only from its name and types: a guess.*

### Notify_StartInhale_Begin

The Blueprint does what begins with the start of breathing in.

```lua
Notify_StartInhale_Begin(totalTime: number)
```

| Takes | Type | |
| --- | --- | --- |
| `totalTime` | number | seconds it takes |

**Called by** 2 functions of the game's Blueprints, in `AnimNotifyState_MapSymbolStartInhale`, `MapSymbolBaseCompornent`.

*Only from its name and types: a guess.*

### Notify_StartInhale_End

The Blueprint does what comes after it.

```lua
Notify_StartInhale_End()
```

**Called by** 2 functions of the game's Blueprints, in `AnimNotifyState_MapSymbolStartInhale`, `MapSymbolBaseCompornent`.

*Only from its name and types: a guess.*

### Notify_StartInhale_Tick

The Blueprint does what goes on meanwhile.

```lua
Notify_StartInhale_Tick(deltaSec: number)
```

| Takes | Type | |
| --- | --- | --- |
| `deltaSec` | number | seconds since the last picture |

**Called by** 2 functions of the game's Blueprints, in `AnimNotifyState_MapSymbolStartInhale`, `MapSymbolBaseCompornent`.

*Only from its name and types: a guess.*

### ReserveAsyncLineTrace

The Blueprint takes that answer.

```lua
ReserveAsyncLineTrace(HitResult: list of HitResult)
```

| Takes | Type | |
| --- | --- | --- |
| `HitResult` | list of [HitResult](../engine/values.md#hitresult) | what was hit |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### SetNextLocation

Sets where it goes in this step.

```lua
SetNextLocation(Location: Vector)
```

| Takes | Type | |
| --- | --- | --- |
| `Location` | [Vector](../engine/values.md#vector) | the place |

**Called by** 4 functions of the game's Blueprints, in `MapSymbolBaseCompornent`.

*Read in its code. From the game's own Blueprints that use it.*

### SetNextRotation

Sets where it looks after this step.

```lua
SetNextRotation(Rotation: Rotator)
```

| Takes | Type | |
| --- | --- | --- |
| `Rotation` | [Rotator](../engine/values.md#rotator) | the direction |

**Called by** 5 functions of the game's Blueprints, in `MapSymbolBaseCompornent`.

*Read in its code. From the game's own Blueprints that use it.*

### StartAttackMotionCounter_cpp

Starts the clock of its attack.

```lua
StartAttackMotionCounter_cpp(endSec: number)
```

| Takes | Type | |
| --- | --- | --- |
| `endSec` | number | seconds it takes |

**Called by** 1 function of the game's Blueprints, in `MapSymbolBaseCompornent`.

*From the game's own Blueprints that use it.*

### StartMotionBlendCounter_cpp

Starts the change from one movement to the next.

```lua
StartMotionBlendCounter_cpp(endSec: number)
```

| Takes | Type | |
| --- | --- | --- |
| `endSec` | number | seconds it takes |

**Called by** 1 function of the game's Blueprints, in `MapSymbolBaseCompornent`.

*Read in its code. From the game's own Blueprints that use it.*

### TraceStickWall_cpp

Looks along a wall for the next hit.

```lua
TraceStickWall_cpp(moveDir: Vector, moveLength: number, traceFrameCount: integer, CollisionProfileName: name, ground: boolean, HitNormal: Vector, symbolSize: Vector, climbableHeight: number, collisionHeight: number, drawDebugTrace: EDrawDebugTrace) -> out_hit: boolean, out_hitLocation: Vector, out_canMoveLength: number, out_beginningHit: boolean
```

| Takes | Type | |
| --- | --- | --- |
| `moveDir` | [Vector](../engine/values.md#vector) | the direction |
| `moveLength` | number | how far |
| `traceFrameCount` | integer | for how many pictures ahead |
| `CollisionProfileName` | name | what counts as an obstacle |
| `ground` | boolean | true on the ground |
| `HitNormal` | [Vector](../engine/values.md#vector) | which way the wall faces |
| `symbolSize` | [Vector](../engine/values.md#vector) | how big the demon is |
| `climbableHeight` | number | how high a step it climbs |
| `collisionHeight` | number | how high the demon is |
| `drawDebugTrace` | [EDrawDebugTrace](../engine/values.md#edrawdebugtrace) | not used in the retail game |

**Gives** whether it hit something, the way, how far and what

**Called by** 4 functions of the game's Blueprints, in `MapSymbolBaseCompornent`.

*Read in its code. From the game's own Blueprints that use it.*

### UpdateActCounter

Moves the clock of what it is doing on.

```lua
UpdateActCounter()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### UpdateAttackMotionCounter_cpp

Moves that on.

```lua
UpdateAttackMotionCounter_cpp()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### UpdateLocationInfo

Notes where the demon is before it moves.

```lua
UpdateLocationInfo()
```

**Called by** 1 function of the game's Blueprints, in `MapSymbolBaseCompornent`.

*Read in its code. From the game's own Blueprints that use it.*

### UpdateMotionBlendCounter_cpp

Moves that on.

```lua
UpdateMotionBlendCounter_cpp()
```

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### UpdateSomeTimes_cpp

Moves those three clocks on.

```lua
UpdateSomeTimes_cpp()
```

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `m_ActCounter` | number | how long the demon has done what it does, and when it stops, in seconds |  |
| `m_ActCounterEnd` | number | how long the demon has done what it does, and when it stops, in seconds |  |
| `m_SmallActCounter` | number | the same for a part of it |  |
| `m_SmallActCounterEnd` | number | the same for a part of it |  |
| `m_PlayerLocation` | [Vector](../engine/values.md#vector) | where the player is | `MapSymbolBaseCompornent` |
| `m_PrevLocation` | [Vector](../engine/values.md#vector) | where the demon was and looked in the last frame | `MapSymbolBaseCompornent` |
| `m_PrevRotation` | [Rotator](../engine/values.md#rotator) | where the demon was and looked in the last frame | `MapSymbolBaseCompornent` |
| `m_NextLocation` | [Vector](../engine/values.md#vector) | where it goes, and how it will look | `MapSymbolBaseCompornent` |
| `m_NextRotation` | [Rotator](../engine/values.md#rotator) | where it goes, and how it will look | `MapSymbolBaseCompornent` |
| `m_NextForward` | [Vector](../engine/values.md#vector) | where it goes, and how it will look | `MapSymbolBaseCompornent` |
| `m_IsMove_PrevFrame` | boolean | whether it moved in the last frame | `MapSymbolBaseCompornent` |
| `m_DeltaSec` | number | seconds of this frame, and since it last moved |  |
| `m_DeltaSecAfterMove` | number | seconds of this frame, and since it last moved |  |
| `m_SelfActor` | Actor | the demon and the player |  |
| `m_PlayerActor` | Actor | the demon and the player |  |
| `m_CollisionObjectTypes` | list of [EObjectTypeQuery](../engine/values.md#eobjecttypequery) | the kinds of things it cannot walk through |  |
| `m_CollisionRadius` | number | how wide it is, in centimetres | `MapSymbolBaseCompornent` |
| `m_EncountCollisionSizeX` | number | how far the box reaches whose touch starts a battle | `MapSymbolBaseCompornent` |
| `m_MinimapLocation` | [Vector](../engine/values.md#vector) | where its mark is on the map |  |
| `m_MinimapRotation` | [Rotator](../engine/values.md#rotator) | where its mark is on the map |  |
| `m_DeltaTime_ForMinimap` | number | seconds since its mark moved |  |
| `m_SpaceWhenSpawning` | number | how much room it needs to appear | `MapSymbolBaseCompornent` |
| `m_UniqueSymbolBGM` | boolean | whether it has music of its own, as demons that stand on the map once can | `MapSymbolBaseCompornent` |
