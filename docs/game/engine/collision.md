# What is where

How the game knows what stands in the way, what the player touches and what lies in a direction. Each part of a thing belongs to one *kind* and says for every kind and every *trace* whether it blocks it, notices it (overlap), or lets it through.

## The kinds and traces of this game
Unreal gives them numbers; these are the makers' names for the numbers, from the game's settings. A function that takes kinds wants a list of `ObjectTypeQuery`, one that takes a trace a `TraceTypeQuery`; a part's own kind is an `ECollisionChannel`. What each stands for is read from its name.

| Kind | For traces | As a part's kind | What it is |
| --- | --- | --- | --- |
| WorldStatic | `ObjectTypeQuery1` | `ECC_WorldStatic` | The ground, walls, buildings |
| WorldDynamic | `ObjectTypeQuery2` | `ECC_WorldDynamic` | What can move; also most invisible boxes |
| Pawn | `ObjectTypeQuery3` | `ECC_Pawn` | The meshes of figures |
| PhysicsBody | `ObjectTypeQuery4` | `ECC_PhysicsBody` | What falls and rolls |
| Vehicle | `ObjectTypeQuery5` | `ECC_Vehicle` | |
| Destructible | `ObjectTypeQuery6` | `ECC_Destructible` | What breaks |
| PlayerPawn | `ObjectTypeQuery7` | `ECC_GameTraceChannel1` | The player |
| DitherCamera | `ObjectTypeQuery8` | `ECC_GameTraceChannel2` | What fades in front of the camera |
| Devil | `ObjectTypeQuery9` | `ECC_GameTraceChannel3` | Demons |
| Npc | `ObjectTypeQuery10` | `ECC_GameTraceChannel4` | People and demons to talk to |
| Mob | `ObjectTypeQuery11` | `ECC_GameTraceChannel5` | Passers-by |
| EncountArea | `ObjectTypeQuery12` | `ECC_GameTraceChannel6` | Where demons appear |
| MapGimmick | `ObjectTypeQuery13` | `ECC_GameTraceChannel7` | What does something on the map |
| PlayerPawnEventTrigger | `ObjectTypeQuery14` | `ECC_GameTraceChannel8` | What starts an event when the player is there |
| TraceOnly | `ObjectTypeQuery15` | `ECC_GameTraceChannel9` | What only traces find |
| Obstacle | `ObjectTypeQuery16` | `ECC_GameTraceChannel10` | Obstacles |
| PlayerPawnLookTrigger | `ObjectTypeQuery17` | `ECC_GameTraceChannel12` | What the player can look at |
| EdgeGrip | `ObjectTypeQuery18` | `ECC_GameTraceChannel13` | Edges to hold on to |
| WaterSurface | `ObjectTypeQuery19` | `ECC_GameTraceChannel14` | Water |

| Trace | Input | As an answer |
| --- | --- | --- |
| Visibility | `TraceTypeQuery1` | `ECC_Visibility` |
| Camera | `TraceTypeQuery2` | `ECC_Camera` |
| Geometry | `TraceTypeQuery3` | `ECC_GameTraceChannel11` |
| TraceWaterSurface | `TraceTypeQuery4` | `ECC_GameTraceChannel15` |
| TraceEdgeGrip | `TraceTypeQuery5` | `ECC_GameTraceChannel16` |
| TraceSoundOcclusion | `TraceTypeQuery6` | `ECC_GameTraceChannel17` |
| TraceDither | `TraceTypeQuery7` | `ECC_GameTraceChannel18` |

All these answers under one name are a *profile*. The game's own are `PlayerPawn`, `Devil`, `Npc`, `Mob`, `MapSymbol`, `NaviDevil`, `NaviDevilBlock`, `Obstacle`, `Takara`, `TakaraDestructible`, `MovePiece`, `MapGimmick`, `MapAttack`, `EncountArea`, `EncountArea_PlayerSide`, `SymbolTrigger`, `EventTrigger`, `EventTriggerWithDevil`, `PlayerPawnEventTrigger`, `PlayerPawnLookTrigger`, `LookTrigger`, `EdgeGrip`, `Steps`, `WaterSurface`, `OverwrapWaterSurface`, `BlockPlayerPawn`, `BlockDevil`, `BlockPlayerPawnAndDevil`, `BlockCamera`, `BlockSound`, `BlockAll_IgnoreCamera`, `BlockAll_IgnoreDither`, `TraceOnly`, `NPC_HiddenCamera`, `MOB_HiddenCamera` and `m060_FusigiBox`. Unreal's own are there too: `NoCollision`, `BlockAll`, `BlockAllDynamic`, `OverlapAll`, `OverlapAllDynamic`, `Trigger`, `Pawn`, `CharacterMesh`, `PhysicsActor`, `Ragdoll`, `Destructible`, `InvisibleWall` and others.

## KismetSystemLibrary

Looking along a line, `unreal.system`. [All its 250 functions](all/Engine.md#kismetsystemlibrary). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Kismet/UKismetSystemLibrary?application_version=4.27).

A trace goes from `Start` to `End` and tells what it meets.

```lua
-- The ground below the player.
local done
infinifusion.tick.on(function()
    local player = unreal.gameplay_statics.GetPlayerPawn(0)
    if done or not player then return end
    done = true
    local at = unreal.object.call(player, "K2_GetActorLocation")
    local below = { X = at.X, Y = at.Y, Z = at.Z - 1000 }
    local met, hit = unreal.system.LineTraceSingle(at, below, "TraceTypeQuery1", false, { player }, "None", true, {}, {}, 0)
    if met then infinifusion.log("ground", at.Z - hit.Location.Z, "below:", hit.Component) end
end)
```

`bTraceComplex` true looks at each triangle of a mesh, which is slower and can miss what has none; `ActorsToIgnore` leaves actors out, the player first of all. The four inputs after it only draw lines for the makers, which the retail game does not: write `"None"`, `{}`, `{}` and `0` around `bIgnoreSelf`, which does nothing for a mod.

The answer is whether it met something, and a HitResult: `Actor`, `Component`, `Location` (where the thing that looks would stand), `ImpactPoint` (where it touches), `Normal`, `ImpactNormal` (which way the surface faces), `Distance`, `Time` (0 to 1 of the way), `BoneName`, `PhysMaterial`. A *Multi* function gives a list of them.

| Function | What it does | Used |
| --- | --- | ---: |
| `LineTraceSingle(Start: Vector, End: Vector, TraceChannel: ETraceTypeQuery, bTraceComplex: boolean, ActorsToIgnore: list of Actor, DrawDebugType: EDrawDebugTrace, bIgnoreSelf: boolean, TraceColor: LinearColor, TraceHitColor: LinearColor, DrawTime: number) -> boolean, OutHit: HitResult`<br>`LineTraceMulti` | Along a line, by a trace: the first thing that blocks it; or all it goes through, and the first that blocks it. | 52 |
| `LineTraceSingleForObjects(Start: Vector, End: Vector, ObjectTypes: list of EObjectTypeQuery, bTraceComplex: boolean, ActorsToIgnore: list of Actor, DrawDebugType: EDrawDebugTrace, bIgnoreSelf: boolean, TraceColor: LinearColor, TraceHitColor: LinearColor, DrawTime: number) -> boolean, OutHit: HitResult`<br>`LineTraceMultiForObjects` | Along a line, for the kinds in a list, whether they block or not. | 11 |
| `LineTraceSingleByProfile(Start: Vector, End: Vector, ProfileName: name, bTraceComplex: boolean, ActorsToIgnore: list of Actor, DrawDebugType: EDrawDebugTrace, bIgnoreSelf: boolean, TraceColor: LinearColor, TraceHitColor: LinearColor, DrawTime: number) -> boolean, OutHit: HitResult` | Along a line, as something with this profile would meet things. | 5 |
| `SphereTraceSingle(Start: Vector, End: Vector, Radius: number, TraceChannel: ETraceTypeQuery, bTraceComplex: boolean, ActorsToIgnore: list of Actor, DrawDebugType: EDrawDebugTrace, bIgnoreSelf: boolean, TraceColor: LinearColor, TraceHitColor: LinearColor, DrawTime: number) -> boolean, OutHit: HitResult`<br>`SphereTraceMulti`<br>`SphereTraceSingleForObjects`<br>`SphereTraceMultiForObjects` | The same with a ball of `Radius` that moves from start to end. Start and end may be nearly the same place: then it tells what is near. | 28 |
| `BoxTraceSingle(Start: Vector, End: Vector, HalfSize: Vector, Orientation: Rotator, TraceChannel: ETraceTypeQuery, bTraceComplex: boolean, ActorsToIgnore: list of Actor, DrawDebugType: EDrawDebugTrace, bIgnoreSelf: boolean, TraceColor: LinearColor, TraceHitColor: LinearColor, DrawTime: number) -> boolean, OutHit: HitResult`<br>`BoxTraceMulti`<br>`BoxTraceSingleForObjects`<br>`BoxTraceMultiForObjects`<br>`BoxTraceSingleByProfile` | The same with a box. `HalfSize` is half its size, `Orientation` its turn. | 8 |
| `CapsuleTraceSingle(Start: Vector, End: Vector, Radius: number, HalfHeight: number, TraceChannel: ETraceTypeQuery, bTraceComplex: boolean, ActorsToIgnore: list of Actor, DrawDebugType: EDrawDebugTrace, bIgnoreSelf: boolean, TraceColor: LinearColor, TraceHitColor: LinearColor, DrawTime: number) -> boolean, OutHit: HitResult`<br>`CapsuleTraceSingleForObjects`<br>`CapsuleTraceMultiForObjects` | The same with the upright shape of a figure. `HalfHeight` counts from its middle to its top. | 7 |

Values: [`EDrawDebugTrace`](values.md#edrawdebugtrace), [`EObjectTypeQuery`](values.md#eobjecttypequery), [`ETraceTypeQuery`](values.md#etracetypequery), [`HitResult`](values.md#hitresult), [`LinearColor`](values.md#linearcolor), [`Rotator`](values.md#rotator), [`Vector`](values.md#vector).

## PrimitiveComponent

A part that can be touched. [All its 123 functions](all/Engine.md#primitivecomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/UPrimitiveComponent?application_version=4.27). It has the functions of [`SceneComponent`](actors.md#scenecomponent), [`ActorComponent`](actors.md#actorcomponent) too.

### What it touches

| Function | What it does | Used |
| --- | --- | ---: |
| `GetOverlappingActors(ClassFilter: class of Actor) -> OverlappingActors: list of Actor`<br>`GetOverlappingComponents() -> OutOverlappingComponents: list of PrimitiveComponent` | What it touches now, for kinds it notices. | 26 |
| `SetGenerateOverlapEvents(bInGenerateOverlapEvents: boolean)` | Whether anybody is told when something begins to touch it. | 3 |
| `K2_LineTraceComponent(TraceStart: Vector, TraceEnd: Vector, bTraceComplex: boolean, bShowTrace: boolean, bPersistentShowTrace: boolean) -> boolean, HitLocation: Vector, HitNormal: Vector, BoneName: name, OutHit: HitResult`<br>`K2_SphereTraceComponent(TraceStart: Vector, TraceEnd: Vector, SphereRadius: number, bTraceComplex: boolean, bShowTrace: boolean, bPersistentShowTrace: boolean) -> boolean, HitLocation: Vector, HitNormal: Vector, BoneName: name, OutHit: HitResult` | Whether a line or ball meets this one part, whatever else is there. | 35 |

### What it is for others

| Function | What it does | Used |
| --- | --- | ---: |
| `SetCollisionEnabled(NewType: ECollisionEnabled)` | `"NoCollision"` nothing, `"QueryOnly"` traces and touching, `"PhysicsOnly"` only physics, `"QueryAndPhysics"` all. | 47 |
| `K2_IsCollisionEnabled() -> boolean` | Whether any of it is on. | 4 |
| `SetCollisionProfileName(InCollisionProfileName: name, bUpdateOverlaps: boolean)`<br>`GetCollisionProfileName() -> name` | Its profile. A part whose answers were changed one by one has `Custom`. | 24 |
| `SetCollisionObjectType(Channel: ECollisionChannel)`<br>`GetCollisionObjectType() -> ECollisionChannel` | Its kind. | 18 |
| `SetCollisionResponseToChannel(Channel: ECollisionChannel, NewResponse: ECollisionResponse)`<br>`SetCollisionResponseToAllChannels(NewResponse: ECollisionResponse)`<br>`GetCollisionResponseToChannel(Channel: ECollisionChannel) -> ECollisionResponse` | Its answer to a kind or trace, or to all: `"ECR_Ignore"`, `"ECR_Overlap"` or `"ECR_Block"`. | 13 |

### Falling and being pushed

| Function | What it does | Used |
| --- | --- | ---: |
| `SetSimulatePhysics(bSimulate: boolean)` | Whether it falls and is pushed. It lets go of what it hangs on. | 3 |
| `SetEnableGravity(bGravityEnabled: boolean)`<br>`IsGravityEnabled() -> boolean` | Whether it falls. | 4 |
| `AddImpulse(Impulse: Vector, BoneName: name, bVelChange: boolean)` | One push. `bVelChange` true gives the same speed to heavy and light things. | 3 |

Values: [`ECollisionChannel`](values.md#ecollisionchannel), [`ECollisionEnabled`](values.md#ecollisionenabled), [`ECollisionResponse`](values.md#ecollisionresponse), [`HitResult`](values.md#hitresult), [`Vector`](values.md#vector).

## BoxComponent

A box that notices things. [All its 3 functions](all/Engine.md#boxcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/UBoxComponent?application_version=4.27). It has the functions of [`PrimitiveComponent`](collision.md#primitivecomponent), [`SceneComponent`](actors.md#scenecomponent), [`ActorComponent`](actors.md#actorcomponent) too.

| Function | What it does | Used |
| --- | --- | ---: |
| `SetBoxExtent(InBoxExtent: Vector, bUpdateOverlaps: boolean)` | Half its size, before its own scale. | 36 |
| `GetUnscaledBoxExtent() -> Vector`<br>`GetScaledBoxExtent() -> Vector` | Half its size, without and with its scale. | 7 |

Values: [`Vector`](values.md#vector).

## SphereComponent

A ball that notices things. [All its 4 functions](all/Engine.md#spherecomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/USphereComponent?application_version=4.27). It has the functions of [`PrimitiveComponent`](collision.md#primitivecomponent), [`SceneComponent`](actors.md#scenecomponent), [`ActorComponent`](actors.md#actorcomponent) too.

| Function | What it does | Used |
| --- | --- | ---: |
| `SetSphereRadius(InSphereRadius: number, bUpdateOverlaps: boolean)` | Its radius, before its own scale. | 15 |
| `GetShapeScale() -> number` | Its scale as one number: the smallest of the three. | 1 |

## CapsuleComponent

The upright shape of a figure. [All its 14 functions](all/Engine.md#capsulecomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/UCapsuleComponent?application_version=4.27). It has the functions of [`PrimitiveComponent`](collision.md#primitivecomponent), [`SceneComponent`](actors.md#scenecomponent), [`ActorComponent`](actors.md#actorcomponent) too.

| Function | What it does | Used |
| --- | --- | ---: |
| `SetCapsuleSize(InRadius: number, InHalfHeight: number, bUpdateOverlaps: boolean)`<br>`SetCapsuleRadius(Radius: number, bUpdateOverlaps: boolean)`<br>`SetCapsuleHalfHeight(HalfHeight: number, bUpdateOverlaps: boolean)` | How thick it is, and how high from its middle. | 16 |
| `GetScaledCapsuleRadius() -> number`<br>`GetScaledCapsuleHalfHeight() -> number` | The same, with its scale. | 36 |
| `GetUnscaledCapsuleHalfHeight() -> number` | Half its height without its scale. | 2 |
| `GetScaledCapsuleHalfHeight_WithoutHemisphere() -> number` | Half its height without the round end. | 1 |

## DestructibleComponent

A thing that breaks. [All its 4 functions](all/ApexDestruction.md#destructiblecomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Plugins/ApexDestruction/UDestructibleComponent?application_version=4.27). It has the functions of [`SkinnedMeshComponent`](meshes.md#skinnedmeshcomponent), [`MeshComponent`](meshes.md#meshcomponent), [`PrimitiveComponent`](collision.md#primitivecomponent), [`SceneComponent`](actors.md#scenecomponent), [`ActorComponent`](actors.md#actorcomponent) too.

| Function | What it does | Used |
| --- | --- | ---: |
| `SetDestructibleMesh(NewMesh: DestructibleMesh)` | The mesh and its pieces. | 2 |
| `ApplyDamage(DamageAmount: number, HitLocation: Vector, ImpulseDir: Vector, ImpulseStrength: number)` | Hits it at a place; enough breaks it there. | 1 |
| `ApplyRadiusDamage(BaseDamage: number, HurtOrigin: Vector, DamageRadius: number, ImpulseStrength: number, bFullDamage: boolean)` | The same all around a place. | 1 |

Values: [`Vector`](values.md#vector).
