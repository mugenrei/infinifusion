---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Unreal's `GameplayStatics`
---@class unreal.gameplay_statics
---@field ActivateReverbEffect GameFunction
---@field AnnounceAccessibleString GameFunction
---@field ApplyDamage GameFunction
---@field ApplyPointDamage GameFunction
---@field ApplyRadialDamage GameFunction
---@field ApplyRadialDamageWithFalloff GameFunction
---@field AreAnyListenersWithinRange GameFunction
---@field AreSubtitlesEnabled GameFunction
---@field BeginDeferredActorSpawnFromClass GameFunction
---@field BeginSpawningActorFromBlueprint GameFunction
---@field BeginSpawningActorFromClass GameFunction
---@field Blueprint_PredictProjectilePath_Advanced GameFunction
---@field Blueprint_PredictProjectilePath_ByObjectType GameFunction
---@field Blueprint_PredictProjectilePath_ByTraceChannel GameFunction
---@field BlueprintSuggestProjectileVelocity GameFunction
---@field BreakHitResult GameFunction
---@field CancelAsyncLoading GameFunction
---@field ClearSoundMixClassOverride GameFunction
---@field ClearSoundMixModifiers GameFunction
---@field CreatePlayer GameFunction
---@field CreateSaveGameObject GameFunction
---@field CreateSound2D GameFunction
---@field DeactivateReverbEffect GameFunction
---@field DeleteGameInSlot GameFunction
---@field DeprojectScreenToWorld GameFunction
---@field DoesSaveGameExist GameFunction
---@field EnableLiveStreaming GameFunction
---@field FindCollisionUV GameFunction
---@field FindNearestActor GameFunction
---@field FinishSpawningActor GameFunction
---@field FlushLevelStreaming GameFunction
---@field GetAccurateRealTime GameFunction
---@field GetActorArrayAverageLocation GameFunction
---@field GetActorArrayBounds GameFunction
---@field GetActorOfClass GameFunction
---@field GetAllActorsOfClass GameFunction
---@field GetAllActorsOfClassWithTag GameFunction
---@field GetAllActorsWithInterface GameFunction
---@field GetAllActorsWithTag GameFunction
---@field GetAudioTimeSeconds GameFunction
---@field GetClosestListenerLocation GameFunction
---@field GetCurrentLevelName GameFunction
---@field GetCurrentReverbEffect GameFunction
---@field GetEnableWorldRendering GameFunction
---@field GetGameInstance GameFunction
---@field GetGameMode GameFunction
---@field GetGameState GameFunction
---@field GetGlobalTimeDilation GameFunction
---@field GetIntOption GameFunction
---@field GetKeyValue GameFunction
---@field GetMaxAudioChannelCount GameFunction
---@field GetObjectClass GameFunction
---@field GetPlatformName GameFunction
---@field GetPlayerCameraManager GameFunction
---@field GetPlayerCharacter GameFunction
---@field GetPlayerController GameFunction
---@field GetPlayerControllerFromID GameFunction
---@field GetPlayerControllerID GameFunction
---@field GetPlayerPawn GameFunction
---@field GetRealTimeSeconds GameFunction
---@field GetStreamingLevel GameFunction
---@field GetSurfaceType GameFunction
---@field GetTimeSeconds GameFunction
---@field GetUnpausedTimeSeconds GameFunction
---@field GetViewportMouseCaptureMode GameFunction
---@field GetViewProjectionMatrix GameFunction
---@field GetWorldDeltaSeconds GameFunction
---@field GetWorldOriginLocation GameFunction
---@field GrassOverlappingSphereCount GameFunction
---@field HasLaunchOption GameFunction
---@field HasOption GameFunction
---@field IsGamePaused GameFunction
---@field IsSplitscreenForceDisabled GameFunction
---@field LoadGameFromSlot GameFunction
---@field LoadStreamLevel GameFunction
---@field LoadStreamLevelBySoftObjectPtr GameFunction
---@field MakeHitResult GameFunction
---@field OpenLevel GameFunction
---@field OpenLevelBySoftObjectPtr GameFunction
---@field ParseOption GameFunction
---@field PlayDialogue2D GameFunction
---@field PlayDialogueAtLocation GameFunction
---@field PlaySound2D GameFunction
---@field PlaySoundAtLocation GameFunction
---@field PlayWorldCameraShake GameFunction
---@field PopSoundMixModifier GameFunction
---@field PrimeAllSoundsInSoundClass GameFunction
---@field PrimeSound GameFunction
---@field ProjectWorldToScreen GameFunction
---@field PushSoundMixModifier GameFunction
---@field RebaseLocalOriginOntoZero GameFunction
---@field RebaseZeroOriginOntoLocal GameFunction
---@field RemovePlayer GameFunction
---@field SaveGameToSlot GameFunction
---@field SetBaseSoundMix GameFunction
---@field SetEnableWorldRendering GameFunction
---@field SetForceDisableSplitscreen GameFunction
---@field SetGamePaused GameFunction
---@field SetGlobalListenerFocusParameters GameFunction
---@field SetGlobalPitchModulation GameFunction
---@field SetGlobalTimeDilation GameFunction
---@field SetMaxAudioChannelsScaled GameFunction
---@field SetPlayerControllerID GameFunction
---@field SetSoundClassDistanceScale GameFunction
---@field SetSoundMixClassOverride GameFunction
---@field SetSubtitlesEnabled GameFunction
---@field SetViewportMouseCaptureMode GameFunction
---@field SetWorldOriginLocation GameFunction
---@field SpawnDecalAtLocation GameFunction
---@field SpawnDecalAttached GameFunction
---@field SpawnDialogue2D GameFunction
---@field SpawnDialogueAtLocation GameFunction
---@field SpawnDialogueAttached GameFunction
---@field SpawnEmitterAtLocation GameFunction
---@field SpawnEmitterAttached GameFunction
---@field SpawnForceFeedbackAtLocation GameFunction
---@field SpawnForceFeedbackAttached GameFunction
---@field SpawnObject GameFunction
---@field SpawnSound2D GameFunction
---@field SpawnSoundAtLocation GameFunction
---@field SpawnSoundAttached GameFunction
---@field SuggestProjectileVelocity_CustomArc GameFunction
---@field UnloadStreamLevel GameFunction
---@field UnloadStreamLevelBySoftObjectPtr GameFunction
---@field UnRetainAllSoundsInSoundClass GameFunction
unreal.gameplay_statics = {}

---@param ReverbEffect string
---@param TagName string
---@param Priority number
---@param Volume number
---@param FadeTime number
function unreal.gameplay_statics.ActivateReverbEffect(ReverbEffect, TagName, Priority, Volume, FadeTime) end

---@param AnnouncementString string
function unreal.gameplay_statics.AnnounceAccessibleString(AnnouncementString) end

---@param DamagedActor string
---@param BaseDamage number
---@param EventInstigator string
---@param DamageCauser string
---@param DamageTypeClass string
---@return number
function unreal.gameplay_statics.ApplyDamage(DamagedActor, BaseDamage, EventInstigator, DamageCauser, DamageTypeClass) end

---@param DamagedActor string
---@param BaseDamage number
---@param HitFromDirection table
---@param HitInfo table
---@param EventInstigator string
---@param DamageCauser string
---@param DamageTypeClass string
---@return number
function unreal.gameplay_statics.ApplyPointDamage(DamagedActor, BaseDamage, HitFromDirection, HitInfo, EventInstigator, DamageCauser, DamageTypeClass) end

---@param BaseDamage number
---@param Origin table
---@param DamageRadius number
---@param DamageTypeClass string
---@param IgnoreActors string[]
---@param DamageCauser string
---@param InstigatedByController string
---@param bDoFullDamage boolean
---@param DamagePreventionChannel ECollisionChannel
---@return boolean
function unreal.gameplay_statics.ApplyRadialDamage(BaseDamage, Origin, DamageRadius, DamageTypeClass, IgnoreActors, DamageCauser, InstigatedByController, bDoFullDamage, DamagePreventionChannel) end

---@param BaseDamage number
---@param MinimumDamage number
---@param Origin table
---@param DamageInnerRadius number
---@param DamageOuterRadius number
---@param DamageFalloff number
---@param DamageTypeClass string
---@param IgnoreActors string[]
---@param DamageCauser string
---@param InstigatedByController string
---@param DamagePreventionChannel ECollisionChannel
---@return boolean
function unreal.gameplay_statics.ApplyRadialDamageWithFalloff(BaseDamage, MinimumDamage, Origin, DamageInnerRadius, DamageOuterRadius, DamageFalloff, DamageTypeClass, IgnoreActors, DamageCauser, InstigatedByController, DamagePreventionChannel) end

---@param Location table
---@param MaximumRange number
---@return boolean
function unreal.gameplay_statics.AreAnyListenersWithinRange(Location, MaximumRange) end

---@return boolean
function unreal.gameplay_statics.AreSubtitlesEnabled() end

---Makes a new thing on the map, in two steps. After the first its values can be set, the second starts it. Give both the same transform. `CollisionHandlingOverride` is `"AlwaysSpawn"`, or the thing may not come when something stands there. The class has to be loaded: [`LoadClassAsset_Blocking`](https://mugenrei.com/infinifusion/#/game/system) loads it.
---@param ActorClass string
---@param SpawnTransform table
---@param CollisionHandlingOverride ESpawnActorCollisionHandlingMethod
---@param Owner string
---@return string
function unreal.gameplay_statics.BeginDeferredActorSpawnFromClass(ActorClass, SpawnTransform, CollisionHandlingOverride, Owner) end

---@param Blueprint string
---@param SpawnTransform table
---@param bNoCollisionFail boolean
---@return string
function unreal.gameplay_statics.BeginSpawningActorFromBlueprint(Blueprint, SpawnTransform, bNoCollisionFail) end

---@param ActorClass string
---@param SpawnTransform table
---@param bNoCollisionFail boolean
---@param Owner string
---@return string
function unreal.gameplay_statics.BeginSpawningActorFromClass(ActorClass, SpawnTransform, bNoCollisionFail, Owner) end

---@param PredictParams table
---@return boolean
---@return table PredictResult
function unreal.gameplay_statics.Blueprint_PredictProjectilePath_Advanced(PredictParams) end

---@param StartPos table
---@param LaunchVelocity table
---@param bTracePath boolean
---@param ProjectileRadius number
---@param ObjectTypes EObjectTypeQuery[]
---@param bTraceComplex boolean
---@param ActorsToIgnore string[]
---@param DrawDebugType EDrawDebugTrace
---@param DrawDebugTime number
---@param SimFrequency number
---@param MaxSimTime number
---@param OverrideGravityZ number
---@return boolean
---@return table OutHit
---@return table[] OutPathPositions
---@return table OutLastTraceDestination
function unreal.gameplay_statics.Blueprint_PredictProjectilePath_ByObjectType(StartPos, LaunchVelocity, bTracePath, ProjectileRadius, ObjectTypes, bTraceComplex, ActorsToIgnore, DrawDebugType, DrawDebugTime, SimFrequency, MaxSimTime, OverrideGravityZ) end

---@param StartPos table
---@param LaunchVelocity table
---@param bTracePath boolean
---@param ProjectileRadius number
---@param TraceChannel ECollisionChannel
---@param bTraceComplex boolean
---@param ActorsToIgnore string[]
---@param DrawDebugType EDrawDebugTrace
---@param DrawDebugTime number
---@param SimFrequency number
---@param MaxSimTime number
---@param OverrideGravityZ number
---@return boolean
---@return table OutHit
---@return table[] OutPathPositions
---@return table OutLastTraceDestination
function unreal.gameplay_statics.Blueprint_PredictProjectilePath_ByTraceChannel(StartPos, LaunchVelocity, bTracePath, ProjectileRadius, TraceChannel, bTraceComplex, ActorsToIgnore, DrawDebugType, DrawDebugTime, SimFrequency, MaxSimTime, OverrideGravityZ) end

---@param StartLocation table
---@param EndLocation table
---@param LaunchSpeed number
---@param OverrideGravityZ number
---@param TraceOption ESuggestProjVelocityTraceOption
---@param CollisionRadius number
---@param bFavorHighArc boolean
---@param bDrawDebug boolean
---@return boolean
---@return table TossVelocity
function unreal.gameplay_statics.BlueprintSuggestProjectileVelocity(StartLocation, EndLocation, LaunchSpeed, OverrideGravityZ, TraceOption, CollisionRadius, bFavorHighArc, bDrawDebug) end

---The parts of a HitResult. A script reads them by name: `hit.Actor`, `hit.Location`. See [what is where](https://mugenrei.com/infinifusion/#/game/collision).
---@param Hit table
---@return boolean bBlockingHit
---@return boolean bInitialOverlap
---@return number Time
---@return number Distance
---@return table Location
---@return table ImpactPoint
---@return table Normal
---@return table ImpactNormal
---@return string PhysMat
---@return string HitActor
---@return string HitComponent
---@return string HitBoneName
---@return integer HitItem
---@return integer ElementIndex
---@return integer FaceIndex
---@return table TraceStart
---@return table TraceEnd
function unreal.gameplay_statics.BreakHitResult(Hit) end

function unreal.gameplay_statics.CancelAsyncLoading() end

---@param InSoundMixModifier string
---@param InSoundClass string
---@param FadeOutTime number
function unreal.gameplay_statics.ClearSoundMixClassOverride(InSoundMixModifier, InSoundClass, FadeOutTime) end

function unreal.gameplay_statics.ClearSoundMixModifiers() end

---@param ControllerId integer
---@param bSpawnPlayerController boolean
---@return string
function unreal.gameplay_statics.CreatePlayer(ControllerId, bSpawnPlayerController) end

---@param SaveGameClass string
---@return string
function unreal.gameplay_statics.CreateSaveGameObject(SaveGameClass) end

---@param Sound string
---@param VolumeMultiplier number
---@param PitchMultiplier number
---@param startTime number
---@param ConcurrencySettings string
---@param bPersistAcrossLevelTransition boolean
---@param bAutoDestroy boolean
---@return string
function unreal.gameplay_statics.CreateSound2D(Sound, VolumeMultiplier, PitchMultiplier, startTime, ConcurrencySettings, bPersistAcrossLevelTransition, bAutoDestroy) end

---@param TagName string
function unreal.gameplay_statics.DeactivateReverbEffect(TagName) end

---@param SlotName string
---@param UserIndex integer
---@return boolean
function unreal.gameplay_statics.DeleteGameInSlot(SlotName, UserIndex) end

---@param Player string
---@param ScreenPosition table
---@return boolean
---@return table WorldPosition
---@return table WorldDirection
function unreal.gameplay_statics.DeprojectScreenToWorld(Player, ScreenPosition) end

---@param SlotName string
---@param UserIndex integer
---@return boolean
function unreal.gameplay_statics.DoesSaveGameExist(SlotName, UserIndex) end

---@param Enable boolean
function unreal.gameplay_statics.EnableLiveStreaming(Enable) end

---@param Hit table
---@param UVChannel integer
---@return boolean
---@return table UV
function unreal.gameplay_statics.FindCollisionUV(Hit, UVChannel) end

---@param Origin table
---@param ActorsToCheck string[]
---@return string
---@return number Distance
function unreal.gameplay_statics.FindNearestActor(Origin, ActorsToCheck) end

---Makes a new thing on the map, in two steps. After the first its values can be set, the second starts it. Give both the same transform. `CollisionHandlingOverride` is `"AlwaysSpawn"`, or the thing may not come when something stands there. The class has to be loaded: [`LoadClassAsset_Blocking`](https://mugenrei.com/infinifusion/#/game/system) loads it.
---@param Actor string
---@param SpawnTransform table
---@return string
function unreal.gameplay_statics.FinishSpawningActor(Actor, SpawnTransform) end

---Waits until all parts are there. The game stands still for so long.
function unreal.gameplay_statics.FlushLevelStreaming() end

---@return integer Seconds
---@return number PartialSeconds
function unreal.gameplay_statics.GetAccurateRealTime() end

---@param Actors string[]
---@return table
function unreal.gameplay_statics.GetActorArrayAverageLocation(Actors) end

---@param Actors string[]
---@param bOnlyCollidingComponents boolean
---@return table Center
---@return table BoxExtent
function unreal.gameplay_statics.GetActorArrayBounds(Actors, bOnlyCollidingComponents) end

---The first thing of a class, or no object. The classes that stand on it count too.
---@param ActorClass string
---@return string
function unreal.gameplay_statics.GetActorOfClass(ActorClass) end

---All of them. Characters of the game are Pawns, not Characters: `"/Script/Engine.Character"` finds none.
---@param ActorClass string
---@return string[] OutActors
function unreal.gameplay_statics.GetAllActorsOfClass(ActorClass) end

---All with a word the makers gave them.
---@param ActorClass string
---@param Tag string
---@return string[] OutActors
function unreal.gameplay_statics.GetAllActorsOfClassWithTag(ActorClass, Tag) end

---All that promise a set of functions.
---@param Interface string
---@return string[] OutActors
function unreal.gameplay_statics.GetAllActorsWithInterface(Interface) end

---All with a word the makers gave them.
---@param Tag string
---@return string[] OutActors
function unreal.gameplay_statics.GetAllActorsWithTag(Tag) end

---@return number
function unreal.gameplay_statics.GetAudioTimeSeconds() end

---@param Location table
---@param MaximumRange number
---@param bAllowAttenuationOverride boolean
---@return boolean
---@return table ListenerPosition
function unreal.gameplay_statics.GetClosestListenerLocation(Location, MaximumRange, bAllowAttenuationOverride) end

---The name of the map, such as `LV_m061_Persistent`.
---@param bRemovePrefixString boolean
---@return string
function unreal.gameplay_statics.GetCurrentLevelName(bRemovePrefixString) end

---@return string
function unreal.gameplay_statics.GetCurrentReverbEffect() end

---@return boolean
function unreal.gameplay_statics.GetEnableWorldRendering() end

---The one object that lives from start to end, whatever map is there. The game keeps its data in it.
---@return string
function unreal.gameplay_statics.GetGameInstance() end

---The object with the rules of the map: `ProjectGameMode_Main_C` on the maps, others at the start and in Tokyo.
---@return string
function unreal.gameplay_statics.GetGameMode() end

---@return string
function unreal.gameplay_statics.GetGameState() end

---How fast it goes now.
---@return number
function unreal.gameplay_statics.GetGlobalTimeDilation() end

---@param options string
---@param Key string
---@param DefaultValue integer
---@return integer
function unreal.gameplay_statics.GetIntOption(options, Key, DefaultValue) end

---@param Pair string
---@return string Key
---@return string Value
function unreal.gameplay_statics.GetKeyValue(Pair) end

---@return integer
function unreal.gameplay_statics.GetMaxAudioChannelCount() end

---The class of an object, as its path.
---@param Object string
---@return string
function unreal.gameplay_statics.GetObjectClass(Object) end

---@return string
function unreal.gameplay_statics.GetPlatformName() end

---Where the camera is and where it looks.
---@param PlayerIndex integer
---@return string
function unreal.gameplay_statics.GetPlayerCameraManager(PlayerIndex) end

---@param PlayerIndex integer
---@return string
function unreal.gameplay_statics.GetPlayerCharacter(PlayerIndex) end

---What stands between the buttons and the figure. It knows the camera and the mouse: [the camera](https://mugenrei.com/infinifusion/#/game/camera), [keys](https://mugenrei.com/infinifusion/#/game/input).
---@param PlayerIndex integer
---@return string
function unreal.gameplay_statics.GetPlayerController(PlayerIndex) end

---@param ControllerId integer
---@return string
function unreal.gameplay_statics.GetPlayerControllerFromID(ControllerId) end

---@param Player string
---@return integer
function unreal.gameplay_statics.GetPlayerControllerID(Player) end

---The figure that is played now: on the map the Nahobino, in the story also others. No object at the title and while a map loads.
---@param PlayerIndex integer
---@return string
function unreal.gameplay_statics.GetPlayerPawn(PlayerIndex) end

---The same with pauses.
---@return number
function unreal.gameplay_statics.GetRealTimeSeconds() end

---The part with this name, for the functions of `LevelStreaming`.
---@param PackageName string
---@return string
function unreal.gameplay_statics.GetStreamingLevel(PackageName) end

---@param Hit table
---@return EPhysicalSurface
function unreal.gameplay_statics.GetSurfaceType(Hit) end

---Seconds since the map began, without pauses.
---@return number
function unreal.gameplay_statics.GetTimeSeconds() end

---@return number
function unreal.gameplay_statics.GetUnpausedTimeSeconds() end

---@return EMouseCaptureMode
function unreal.gameplay_statics.GetViewportMouseCaptureMode() end

---@param DesiredView table
---@return table ViewMatrix
---@return table ProjectionMatrix
---@return table ViewProjectionMatrix
function unreal.gameplay_statics.GetViewProjectionMatrix(DesiredView) end

---How long the last frame was, in game time: 0 while the game is paused. A tick's own `frame.seconds` goes on.
---@return number
function unreal.gameplay_statics.GetWorldDeltaSeconds() end

---@return table
function unreal.gameplay_statics.GetWorldOriginLocation() end

---@param StaticMesh string
---@param CenterPosition table
---@param Radius number
---@return integer
function unreal.gameplay_statics.GrassOverlappingSphereCount(StaticMesh, CenterPosition, Radius) end

---@param OptionToCheck string
---@return boolean
function unreal.gameplay_statics.HasLaunchOption(OptionToCheck) end

---@param options string
---@param InKey string
---@return boolean
function unreal.gameplay_statics.HasOption(options, InKey) end

---Whether it is paused.
---@return boolean
function unreal.gameplay_statics.IsGamePaused() end

---@return boolean
function unreal.gameplay_statics.IsSplitscreenForceDisabled() end

---@param SlotName string
---@param UserIndex integer
---@return string
function unreal.gameplay_statics.LoadGameFromSlot(SlotName, UserIndex) end

---Loads a part of a map. A script does not wait for it; look with `IsLevelLoaded` of [`GetStreamingLevel`](https://mugenrei.com/infinifusion/#/game?id=gameplaystatics).
---@param LevelName string
---@param bMakeVisibleAfterLoad boolean
---@param bShouldBlockOnLoad boolean
---@param LatentInfo table
function unreal.gameplay_statics.LoadStreamLevel(LevelName, bMakeVisibleAfterLoad, bShouldBlockOnLoad, LatentInfo) end

---Loads a part of a map. A script does not wait for it; look with `IsLevelLoaded` of [`GetStreamingLevel`](https://mugenrei.com/infinifusion/#/game?id=gameplaystatics).
---@param Level string
---@param bMakeVisibleAfterLoad boolean
---@param bShouldBlockOnLoad boolean
---@param LatentInfo table
function unreal.gameplay_statics.LoadStreamLevelBySoftObjectPtr(Level, bMakeVisibleAfterLoad, bShouldBlockOnLoad, LatentInfo) end

---@param bBlockingHit boolean
---@param bInitialOverlap boolean
---@param Time number
---@param Distance number
---@param Location table
---@param ImpactPoint table
---@param Normal table
---@param ImpactNormal table
---@param PhysMat string
---@param HitActor string
---@param HitComponent string
---@param HitBoneName string
---@param HitItem integer
---@param ElementIndex integer
---@param FaceIndex integer
---@param TraceStart table
---@param TraceEnd table
---@return table
function unreal.gameplay_statics.MakeHitResult(bBlockingHit, bInitialOverlap, Time, Distance, Location, ImpactPoint, Normal, ImpactNormal, PhysMat, HitActor, HitComponent, HitBoneName, HitItem, ElementIndex, FaceIndex, TraceStart, TraceEnd) end

---Leaves this map for another one and forgets everything on it. The game does it between the title and the maps.
---@param LevelName string
---@param bAbsolute boolean
---@param options string
function unreal.gameplay_statics.OpenLevel(LevelName, bAbsolute, options) end

---@param Level string
---@param bAbsolute boolean
---@param options string
function unreal.gameplay_statics.OpenLevelBySoftObjectPtr(Level, bAbsolute, options) end

---@param options string
---@param Key string
---@return string
function unreal.gameplay_statics.ParseOption(options, Key) end

---@param Dialogue string
---@param Context table
---@param VolumeMultiplier number
---@param PitchMultiplier number
---@param startTime number
function unreal.gameplay_statics.PlayDialogue2D(Dialogue, Context, VolumeMultiplier, PitchMultiplier, startTime) end

---@param Dialogue string
---@param Context table
---@param Location table
---@param Rotation table
---@param VolumeMultiplier number
---@param PitchMultiplier number
---@param startTime number
---@param AttenuationSettings string
function unreal.gameplay_statics.PlayDialogueAtLocation(Dialogue, Context, Location, Rotation, VolumeMultiplier, PitchMultiplier, startTime, AttenuationSettings) end

---@param Sound string
---@param VolumeMultiplier number
---@param PitchMultiplier number
---@param startTime number
---@param ConcurrencySettings string
---@param OwningActor string
---@param bIsUISound boolean
function unreal.gameplay_statics.PlaySound2D(Sound, VolumeMultiplier, PitchMultiplier, startTime, ConcurrencySettings, OwningActor, bIsUISound) end

---@param Sound string
---@param Location table
---@param Rotation table
---@param VolumeMultiplier number
---@param PitchMultiplier number
---@param startTime number
---@param AttenuationSettings string
---@param ConcurrencySettings string
---@param OwningActor string
function unreal.gameplay_statics.PlaySoundAtLocation(Sound, Location, Rotation, VolumeMultiplier, PitchMultiplier, startTime, AttenuationSettings, ConcurrencySettings, OwningActor) end

---Shakes the camera of whoever is near enough: fully up to `InnerRadius`, not at all from `OuterRadius` on.
---@param Shake string
---@param Epicenter table
---@param InnerRadius number
---@param OuterRadius number
---@param Falloff number
---@param bOrientShakeTowardsEpicenter boolean
function unreal.gameplay_statics.PlayWorldCameraShake(Shake, Epicenter, InnerRadius, OuterRadius, Falloff, bOrientShakeTowardsEpicenter) end

---@param InSoundMixModifier string
function unreal.gameplay_statics.PopSoundMixModifier(InSoundMixModifier) end

---@param InSoundClass string
function unreal.gameplay_statics.PrimeAllSoundsInSoundClass(InSoundClass) end

---@param InSound string
function unreal.gameplay_statics.PrimeSound(InSound) end

---Where on the screen a place of the map is, in points from the top left corner; false when it is behind the camera. For a menu, [`ProjectWorldLocationToWidgetPosition`](https://mugenrei.com/infinifusion/#/game/menus) is the better one.
---@param Player string
---@param WorldPosition table
---@param bPlayerViewportRelative boolean
---@return boolean
---@return table ScreenPosition
function unreal.gameplay_statics.ProjectWorldToScreen(Player, WorldPosition, bPlayerViewportRelative) end

---@param InSoundMixModifier string
function unreal.gameplay_statics.PushSoundMixModifier(InSoundMixModifier) end

---@param WorldLocation table
---@return table
function unreal.gameplay_statics.RebaseLocalOriginOntoZero(WorldLocation) end

---@param WorldLocation table
---@return table
function unreal.gameplay_statics.RebaseZeroOriginOntoLocal(WorldLocation) end

---@param Player string
---@param bDestroyPawn boolean
function unreal.gameplay_statics.RemovePlayer(Player, bDestroyPawn) end

---@param SaveGameObject string
---@param SlotName string
---@param UserIndex integer
---@return boolean
function unreal.gameplay_statics.SaveGameToSlot(SaveGameObject, SlotName, UserIndex) end

---@param InSoundMix string
function unreal.gameplay_statics.SetBaseSoundMix(InSoundMix) end

---@param bEnable boolean
function unreal.gameplay_statics.SetEnableWorldRendering(bEnable) end

---@param bDisable boolean
function unreal.gameplay_statics.SetForceDisableSplitscreen(bDisable) end

---Stops the game, or lets it go on. Whether it worked. The game itself pauses only for films and some scenes. What you pause you have to free again.
---@param bPaused boolean
---@return boolean
function unreal.gameplay_statics.SetGamePaused(bPaused) end

---@param FocusAzimuthScale number
---@param NonFocusAzimuthScale number
---@param FocusDistanceScale number
---@param NonFocusDistanceScale number
---@param FocusVolumeScale number
---@param NonFocusVolumeScale number
---@param FocusPriorityScale number
---@param NonFocusPriorityScale number
function unreal.gameplay_statics.SetGlobalListenerFocusParameters(FocusAzimuthScale, NonFocusAzimuthScale, FocusDistanceScale, NonFocusDistanceScale, FocusVolumeScale, NonFocusVolumeScale, FocusPriorityScale, NonFocusPriorityScale) end

---@param PitchModulation number
---@param TimeSec number
function unreal.gameplay_statics.SetGlobalPitchModulation(PitchModulation, TimeSec) end

---How fast everything goes: 0.5 is half as fast. In a battle the game sets it for the short stop when a blow hits, and sets it back.
---@param TimeDilation number
function unreal.gameplay_statics.SetGlobalTimeDilation(TimeDilation) end

---@param MaxChannelCountScale number
function unreal.gameplay_statics.SetMaxAudioChannelsScaled(MaxChannelCountScale) end

---@param Player string
---@param ControllerId integer
function unreal.gameplay_statics.SetPlayerControllerID(Player, ControllerId) end

---@param SoundClass string
---@param DistanceAttenuationScale number
---@param TimeSec number
function unreal.gameplay_statics.SetSoundClassDistanceScale(SoundClass, DistanceAttenuationScale, TimeSec) end

---@param InSoundMixModifier string
---@param InSoundClass string
---@param Volume number
---@param Pitch number
---@param FadeInTime number
---@param bApplyToChildren boolean
function unreal.gameplay_statics.SetSoundMixClassOverride(InSoundMixModifier, InSoundClass, Volume, Pitch, FadeInTime, bApplyToChildren) end

---@param bEnabled boolean
function unreal.gameplay_statics.SetSubtitlesEnabled(bEnabled) end

---@param MouseCaptureMode EMouseCaptureMode
function unreal.gameplay_statics.SetViewportMouseCaptureMode(MouseCaptureMode) end

---@param NewLocation table
function unreal.gameplay_statics.SetWorldOriginLocation(NewLocation) end

---Paints a picture onto the ground or a wall. `DecalSize` is half the size of the box it paints in, `LifeSpan` how many seconds it stays; 0 is for ever.
---@param DecalMaterial string
---@param DecalSize table
---@param Location table
---@param Rotation table
---@param LifeSpan number
---@return string
function unreal.gameplay_statics.SpawnDecalAtLocation(DecalMaterial, DecalSize, Location, Rotation, LifeSpan) end

---Paints a picture onto the ground or a wall. `DecalSize` is half the size of the box it paints in, `LifeSpan` how many seconds it stays; 0 is for ever.
---@param DecalMaterial string
---@param DecalSize table
---@param AttachToComponent string
---@param AttachPointName string
---@param Location table
---@param Rotation table
---@param LocationType EAttachLocation
---@param LifeSpan number
---@return string
function unreal.gameplay_statics.SpawnDecalAttached(DecalMaterial, DecalSize, AttachToComponent, AttachPointName, Location, Rotation, LocationType, LifeSpan) end

---@param Dialogue string
---@param Context table
---@param VolumeMultiplier number
---@param PitchMultiplier number
---@param startTime number
---@param bAutoDestroy boolean
---@return string
function unreal.gameplay_statics.SpawnDialogue2D(Dialogue, Context, VolumeMultiplier, PitchMultiplier, startTime, bAutoDestroy) end

---@param Dialogue string
---@param Context table
---@param Location table
---@param Rotation table
---@param VolumeMultiplier number
---@param PitchMultiplier number
---@param startTime number
---@param AttenuationSettings string
---@param bAutoDestroy boolean
---@return string
function unreal.gameplay_statics.SpawnDialogueAtLocation(Dialogue, Context, Location, Rotation, VolumeMultiplier, PitchMultiplier, startTime, AttenuationSettings, bAutoDestroy) end

---@param Dialogue string
---@param Context table
---@param AttachToComponent string
---@param AttachPointName string
---@param Location table
---@param Rotation table
---@param LocationType EAttachLocation
---@param bStopWhenAttachedToDestroyed boolean
---@param VolumeMultiplier number
---@param PitchMultiplier number
---@param startTime number
---@param AttenuationSettings string
---@param bAutoDestroy boolean
---@return string
function unreal.gameplay_statics.SpawnDialogueAttached(Dialogue, Context, AttachToComponent, AttachPointName, Location, Rotation, LocationType, bStopWhenAttachedToDestroyed, VolumeMultiplier, PitchMultiplier, startTime, AttenuationSettings, bAutoDestroy) end

---Shows a particle effect at a place. With `bAutoDestroy` it goes when it is over. `PoolingMethod` is `"None"`.
---@param EmitterTemplate string
---@param Location table
---@param Rotation table
---@param Scale table
---@param bAutoDestroy boolean
---@param PoolingMethod EPSCPoolMethod
---@param bAutoActivateSystem boolean
---@return string
function unreal.gameplay_statics.SpawnEmitterAtLocation(EmitterTemplate, Location, Rotation, Scale, bAutoDestroy, PoolingMethod, bAutoActivateSystem) end

---The same on something that moves, at a bone or socket of it. `LocationType` is `"KeepRelativeOffset"`: the place counts from there.
---@param EmitterTemplate string
---@param AttachToComponent string
---@param AttachPointName string
---@param Location table
---@param Rotation table
---@param Scale table
---@param LocationType EAttachLocation
---@param bAutoDestroy boolean
---@param PoolingMethod EPSCPoolMethod
---@param bAutoActivate boolean
---@return string
function unreal.gameplay_statics.SpawnEmitterAttached(EmitterTemplate, AttachToComponent, AttachPointName, Location, Rotation, Scale, LocationType, bAutoDestroy, PoolingMethod, bAutoActivate) end

---@param ForceFeedbackEffect string
---@param Location table
---@param Rotation table
---@param bLooping boolean
---@param IntensityMultiplier number
---@param startTime number
---@param AttenuationSettings string
---@param bAutoDestroy boolean
---@return string
function unreal.gameplay_statics.SpawnForceFeedbackAtLocation(ForceFeedbackEffect, Location, Rotation, bLooping, IntensityMultiplier, startTime, AttenuationSettings, bAutoDestroy) end

---@param ForceFeedbackEffect string
---@param AttachToComponent string
---@param AttachPointName string
---@param Location table
---@param Rotation table
---@param LocationType EAttachLocation
---@param bStopWhenAttachedToDestroyed boolean
---@param bLooping boolean
---@param IntensityMultiplier number
---@param startTime number
---@param AttenuationSettings string
---@param bAutoDestroy boolean
---@return string
function unreal.gameplay_statics.SpawnForceFeedbackAttached(ForceFeedbackEffect, AttachToComponent, AttachPointName, Location, Rotation, LocationType, bStopWhenAttachedToDestroyed, bLooping, IntensityMultiplier, startTime, AttenuationSettings, bAutoDestroy) end

---Makes an object that is no thing on the map, such as a manager. `Outer` is what it belongs to. When nothing in the game holds it, Unreal removes it after a while.
---@param ObjectClass string
---@param Outer string
---@return string
function unreal.gameplay_statics.SpawnObject(ObjectClass, Outer) end

---@param Sound string
---@param VolumeMultiplier number
---@param PitchMultiplier number
---@param startTime number
---@param ConcurrencySettings string
---@param bPersistAcrossLevelTransition boolean
---@param bAutoDestroy boolean
---@return string
function unreal.gameplay_statics.SpawnSound2D(Sound, VolumeMultiplier, PitchMultiplier, startTime, ConcurrencySettings, bPersistAcrossLevelTransition, bAutoDestroy) end

---@param Sound string
---@param Location table
---@param Rotation table
---@param VolumeMultiplier number
---@param PitchMultiplier number
---@param startTime number
---@param AttenuationSettings string
---@param ConcurrencySettings string
---@param bAutoDestroy boolean
---@return string
function unreal.gameplay_statics.SpawnSoundAtLocation(Sound, Location, Rotation, VolumeMultiplier, PitchMultiplier, startTime, AttenuationSettings, ConcurrencySettings, bAutoDestroy) end

---@param Sound string
---@param AttachToComponent string
---@param AttachPointName string
---@param Location table
---@param Rotation table
---@param LocationType EAttachLocation
---@param bStopWhenAttachedToDestroyed boolean
---@param VolumeMultiplier number
---@param PitchMultiplier number
---@param startTime number
---@param AttenuationSettings string
---@param ConcurrencySettings string
---@param bAutoDestroy boolean
---@return string
function unreal.gameplay_statics.SpawnSoundAttached(Sound, AttachToComponent, AttachPointName, Location, Rotation, LocationType, bStopWhenAttachedToDestroyed, VolumeMultiplier, PitchMultiplier, startTime, AttenuationSettings, ConcurrencySettings, bAutoDestroy) end

---@param StartPos table
---@param EndPos table
---@param OverrideGravityZ number
---@param ArcParam number
---@return boolean
---@return table OutLaunchVelocity
function unreal.gameplay_statics.SuggestProjectileVelocity_CustomArc(StartPos, EndPos, OverrideGravityZ, ArcParam) end

---Removes a part of a map.
---@param LevelName string
---@param LatentInfo table
---@param bShouldBlockOnUnload boolean
function unreal.gameplay_statics.UnloadStreamLevel(LevelName, LatentInfo, bShouldBlockOnUnload) end

---Removes a part of a map.
---@param Level string
---@param LatentInfo table
---@param bShouldBlockOnUnload boolean
function unreal.gameplay_statics.UnloadStreamLevelBySoftObjectPtr(Level, LatentInfo, bShouldBlockOnUnload) end

---@param InSoundClass string
function unreal.gameplay_statics.UnRetainAllSoundsInSoundClass(InSoundClass) end
