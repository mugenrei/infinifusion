# The running game

Players, time, pause, maps, and finding and making things on a map: `unreal.gameplay_statics`, the library most mods start with.

```lua
-- Every figure on the map, and how far it is from the player.
local done
infinifusion.tick.on(function()
    local world = unreal.gameplay_statics
    local player = world.GetPlayerPawn(0)
    if done or not player then return end
    done = true
    for _, figure in ipairs(world.GetAllActorsOfClass("/Script/Engine.Pawn")) do
        infinifusion.log(figure, unreal.object.call(figure, "GetDistanceTo", player))
    end
end)
```

What a mod makes with these functions stays until the map goes, also when the mod is turned off. Destroy it yourself: `unreal.object.call(actor, "K2_DestroyActor")`.

## GameplayStatics

The running game, `unreal.gameplay_statics`. [All its 125 functions](all/Engine.md#gameplaystatics). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Kismet/UGameplayStatics?application_version=4.27).

### The player
SMT V has one player, so `PlayerIndex` is always 0.

| Function | What it does | Used |
| --- | --- | ---: |
| `GetPlayerPawn(PlayerIndex: integer) -> Pawn` | The figure that is played now: on the map the Nahobino, in the story also others. No object at the title and while a map loads. | 786 |
| `GetPlayerController(PlayerIndex: integer) -> PlayerController` | What stands between the buttons and the figure. It knows the camera and the mouse: [the camera](camera.md), [keys](input.md). | 601 |
| `GetPlayerCameraManager(PlayerIndex: integer) -> PlayerCameraManager` | Where the camera is and where it looks. | 68 |
| `GetGameInstance() -> GameInstance` | The one object that lives from start to end, whatever map is there. The game keeps its data in it. | 1127 |
| `GetGameMode() -> GameModeBase` | The object with the rules of the map: `ProjectGameMode_Main_C` on the maps, others at the start and in Tokyo. | 143 |

### Finding things
They look at each thing of the map being played: 0.4 ms for a common class. Ask once and keep the answer, not in every frame.

| Function | What it does | Used |
| --- | --- | ---: |
| `GetActorOfClass(ActorClass: class of Actor) -> Actor` | The first thing of a class, or no object. The classes that stand on it count too. | 15 |
| `GetAllActorsOfClass(ActorClass: class of Actor) -> OutActors: list of Actor` | All of them. Characters of the game are Pawns, not Characters: `"/Script/Engine.Character"` finds none. | 895 |
| `GetAllActorsWithTag(Tag: name) -> OutActors: list of Actor`<br>`GetAllActorsOfClassWithTag(ActorClass: class of Actor, Tag: name) -> OutActors: list of Actor` | All with a word the makers gave them. | 55 |
| `GetAllActorsWithInterface(Interface: class of Interface) -> OutActors: list of Actor` | All that promise a set of functions. | 43 |
| `GetObjectClass(Object: Object) -> class of Object` | The class of an object, as its path. | 37 |

### Making things

| Function | What it does | Used |
| --- | --- | ---: |
| `BeginDeferredActorSpawnFromClass(ActorClass: class of Actor, SpawnTransform: Transform, CollisionHandlingOverride: ESpawnActorCollisionHandlingMethod, Owner: Actor) -> Actor`<br>`FinishSpawningActor(Actor: Actor, SpawnTransform: Transform) -> Actor` | Makes a new thing on the map, in two steps. After the first its values can be set, the second starts it. Give both the same transform. `CollisionHandlingOverride` is `"AlwaysSpawn"`, or the thing may not come when something stands there. The class has to be loaded: [`LoadClassAsset_Blocking`](system.md) loads it. | 966 |
| `SpawnObject(ObjectClass: class of Object, Outer: Object) -> Object` | Makes an object that is no thing on the map, such as a manager. `Outer` is what it belongs to. When nothing in the game holds it, Unreal removes it after a while. | 49 |
| `SpawnEmitterAtLocation(EmitterTemplate: ParticleSystem, Location: Vector, Rotation: Rotator, Scale: Vector, bAutoDestroy: boolean, PoolingMethod: EPSCPoolMethod, bAutoActivateSystem: boolean) -> ParticleSystemComponent` | Shows a particle effect at a place. With `bAutoDestroy` it goes when it is over. `PoolingMethod` is `"None"`. | 72 |
| `SpawnEmitterAttached(EmitterTemplate: ParticleSystem, AttachToComponent: SceneComponent, AttachPointName: name, Location: Vector, Rotation: Rotator, Scale: Vector, LocationType: EAttachLocation, bAutoDestroy: boolean, PoolingMethod: EPSCPoolMethod, bAutoActivate: boolean) -> ParticleSystemComponent` | The same on something that moves, at a bone or socket of it. `LocationType` is `"KeepRelativeOffset"`: the place counts from there. | 51 |
| `SpawnDecalAtLocation(DecalMaterial: MaterialInterface, DecalSize: Vector, Location: Vector, Rotation: Rotator, LifeSpan: number) -> DecalComponent`<br>`SpawnDecalAttached(DecalMaterial: MaterialInterface, DecalSize: Vector, AttachToComponent: SceneComponent, AttachPointName: name, Location: Vector, Rotation: Rotator, LocationType: EAttachLocation, LifeSpan: number) -> DecalComponent` | Paints a picture onto the ground or a wall. `DecalSize` is half the size of the box it paints in, `LifeSpan` how many seconds it stays; 0 is for ever. | 5 |

### Time

| Function | What it does | Used |
| --- | --- | ---: |
| `GetWorldDeltaSeconds() -> number` | How long the last frame was, in game time: 0 while the game is paused. A tick's own `frame.seconds` goes on. | 98 |
| `GetTimeSeconds() -> number` | Seconds since the map began, without pauses. | 9 |
| `GetRealTimeSeconds() -> number` | The same with pauses. | 1 |
| `SetGamePaused(bPaused: boolean) -> boolean` | Stops the game, or lets it go on. Whether it worked. The game itself pauses only for films and some scenes. What you pause you have to free again. | 7 |
| `IsGamePaused() -> boolean` | Whether it is paused. | 1 |
| `SetGlobalTimeDilation(TimeDilation: number)` | How fast everything goes: 0.5 is half as fast. In a battle the game sets it for the short stop when a blow hits, and sets it back. | 1 |
| `GetGlobalTimeDilation() -> number` | How fast it goes now. | 1 |

### Maps
A map of this game is one small map, `…_Persistent`, that loads its parts (`_BG`, `_GM`, …) while you walk. Changing maps goes through the game's own [`smtvv.map_load`](../map_load.md), which also moves the player, saves and shows the loading picture.

| Function | What it does | Used |
| --- | --- | ---: |
| `GetCurrentLevelName(bRemovePrefixString: boolean) -> string` | The name of the map, such as `LV_m061_Persistent`. | 2 |
| `OpenLevel(LevelName: name, bAbsolute: boolean, options: string)` | Leaves this map for another one and forgets everything on it. The game does it between the title and the maps. | 15 |
| `LoadStreamLevel(LevelName: name, bMakeVisibleAfterLoad: boolean, bShouldBlockOnLoad: boolean, LatentInfo: LatentActionInfo)`<br>`LoadStreamLevelBySoftObjectPtr(Level: World, bMakeVisibleAfterLoad: boolean, bShouldBlockOnLoad: boolean, LatentInfo: LatentActionInfo)` | Loads a part of a map. A script does not wait for it; look with `IsLevelLoaded` of [`GetStreamingLevel`](#gameplaystatics). | 46 |
| `UnloadStreamLevel(LevelName: name, LatentInfo: LatentActionInfo, bShouldBlockOnUnload: boolean)`<br>`UnloadStreamLevelBySoftObjectPtr(Level: World, LatentInfo: LatentActionInfo, bShouldBlockOnUnload: boolean)` | Removes a part of a map. | 36 |
| `GetStreamingLevel(PackageName: name) -> LevelStreaming` | The part with this name, for the functions of `LevelStreaming`. | 53 |
| `FlushLevelStreaming()` | Waits until all parts are there. The game stands still for so long. | 18 |

### The picture

| Function | What it does | Used |
| --- | --- | ---: |
| `ProjectWorldToScreen(Player: PlayerController, WorldPosition: Vector, bPlayerViewportRelative: boolean) -> boolean, ScreenPosition: Vector2D` | Where on the screen a place of the map is, in points from the top left corner; false when it is behind the camera. For a menu, [`ProjectWorldLocationToWidgetPosition`](menus.md) is the better one. | 7 |
| `PlayWorldCameraShake(Shake: class of CameraShakeBase, Epicenter: Vector, InnerRadius: number, OuterRadius: number, Falloff: number, bOrientShakeTowardsEpicenter: boolean)` | Shakes the camera of whoever is near enough: fully up to `InnerRadius`, not at all from `OuterRadius` on. | 2 |

### What a trace met

| Function | What it does | Used |
| --- | --- | ---: |
| `BreakHitResult(Hit: HitResult) -> bBlockingHit: boolean, bInitialOverlap: boolean, Time: number, Distance: number, Location: Vector, ImpactPoint: Vector, Normal: Vector, ImpactNormal: Vector, PhysMat: PhysicalMaterial, HitActor: Actor, HitComponent: PrimitiveComponent, HitBoneName: name, HitItem: integer, ElementIndex: integer, FaceIndex: integer, TraceStart: Vector, TraceEnd: Vector` | The parts of a HitResult. A script reads them by name: `hit.Actor`, `hit.Location`. See [what is where](collision.md). | 106 |

Values: [`EAttachLocation`](values.md#eattachlocation), [`EPSCPoolMethod`](values.md#epscpoolmethod), [`ESpawnActorCollisionHandlingMethod`](values.md#espawnactorcollisionhandlingmethod), [`HitResult`](values.md#hitresult), [`LatentActionInfo`](values.md#latentactioninfo), [`Rotator`](values.md#rotator), [`Transform`](values.md#transform), [`Vector`](values.md#vector), [`Vector2D`](values.md#vector2d).

## LevelStreaming

A part of a map. [All its 14 functions](all/Engine.md#levelstreaming). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Engine/ULevelStreaming?application_version=4.27).

| Function | What it does | Used |
| --- | --- | ---: |
| `IsLevelLoaded() -> boolean`<br>`IsLevelVisible() -> boolean` | Whether it is in memory, and whether it is shown. | 18 |
| `SetShouldBeVisible(bInShouldBeVisible: boolean)`<br>`SetShouldBeLoaded(bInShouldBeLoaded: boolean)` | Shows or hides it; loads or removes it. It takes some frames. | 30 |
| `GetLevelScriptActor() -> LevelScriptActor` | The thing that runs the part's own script. | 17 |

## LevelStreamingDynamic

A part that is loaded more than once. [All its 2 functions](all/Engine.md#levelstreamingdynamic). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Engine/ULevelStreamingDynamic?application_version=4.27). It has the functions of [`LevelStreaming`](world.md#levelstreaming) too.

| Function | What it does | Used |
| --- | --- | ---: |
| `LoadLevelInstance(LevelName: string, Location: Vector, Rotation: Rotator, OptionalLevelNameOverride: string) -> LevelStreamingDynamic, bOutSuccess: boolean`<br>`LoadLevelInstanceBySoftObjectPtr(Level: World, Location: Vector, Rotation: Rotator, OptionalLevelNameOverride: string) -> LevelStreamingDynamic, bOutSuccess: boolean` | Loads a map as one more part, at any place. Gives the new part and whether it worked. The game does this for the place of a fusion, for scenes in battles and for the quests in the Demon Haunt. | 9 |

Values: [`Rotator`](values.md#rotator), [`Vector`](values.md#vector).

## GameUserSettings

Settings of the picture. [All its 70 functions](all/Engine.md#gameusersettings). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/GameFramework/UGameUserSettings?application_version=4.27).

| Function | What it does | Used |
| --- | --- | ---: |
| `GetGameUserSettings() -> GameUserSettings` | The object with the settings. | 9 |
| `SetDynamicResolutionEnabled(bEnable: boolean)` | Whether the game may lower its resolution when it gets slow. | 9 |
| `ApplyNonResolutionSettings()` | Makes the changed settings count, all but the resolution. | 9 |
