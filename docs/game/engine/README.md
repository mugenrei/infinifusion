# Unreal's functions

SMT V: Vengeance runs on Unreal Engine 4.27, and a mod can call the engine's functions as well as [the game's own](../README.md). The game has 6,026 of them, in 511 classes. Its own Blueprints use 1,046 from 114 classes: those are explained here, by subject. The others are listed with what they take and give.

There are two ways to call one:

```lua
infinifusion.tick.on(function()
    -- A library, by its name under `unreal`.
    local player = unreal.gameplay_statics.GetPlayerPawn(0)
    if not player then return end
    -- A function of an object, by the object's path.
    local at = unreal.object.call(player, "K2_GetActorLocation")
end)
```

[Every explained function by name](functions.md) is the index. [Values](values.md) has the names of the choices they take and the fields of the tables they give.

## Subjects

| Subject | |
| --- | --- |
| [Keys and buttons](input.md) | Unreal's side of the keyboard, the mouse and the pad. |
| [Lists and maps](lists.md) | Unreal has functions for lists because a Blueprint has no other way. |
| [Loading, waiting and console commands](system.md) | What every program needs, under `unreal.system`, and what a Blueprint needs and a script does otherwise. |
| [Materials, light and effects](look.md) | How things look. |
| [Maths](math.md) | Positions, turns, colours and smooth movement, under `unreal.math`. |
| [Menus and text on the screen](menus.md) | Everything flat on the screen is a *widget*: a window, a picture, a line of text. |
| [Meshes and animation](meshes.md) | What figures look like and how they move. |
| [Paths on the map](splines.md) | A *spline* is a line through some points: the way a figure walks, a rail, a flight. |
| [Scenes and timelines](scenes.md) | A scene of the story is a *sequence*: cameras, figures, sounds and lights on one line of time. |
| [Sound and films](sound.md) | The game plays its sound with CRI Atom and its films with CRI Sofdec (Mana). |
| [Text](text.md) | Unreal has three kinds of text: a *string* is any text, a *name* is a short word from the engine's list that has no case (`Head` and `head` are one), and a *text* is what the player reads, which can have a translation. |
| [The camera](camera.md) | What the player sees. |
| [The running game](world.md) | Players, time, pause, maps, and finding and making things on a map: `unreal.gameplay_statics`, the library most mods start with. |
| [Things on the map](actors.md) | In Unreal a thing on the map is an *actor*: the player, a demon, a chest, a light, also things nobody sees. |
| [What is where](collision.md) | How the game knows what stands in the way, what the player touches and what lies in a direction. |

## What to know before you call one

- Call them once the game is running: from a tick, a hook or an event. While a mod loads, there is no map and no player.
- An object is a path, as text. It holds only for as long as the thing is there: after a new map ask again. What is not there is `nil`.
- A class is a path too: `"/Script/Engine.PointLight"` for one of Unreal's, `"/Game/…/Dev025.Dev025_C"` for a Blueprint.
- A choice is given by its name: `"KeepWorld"`, not `1`. A table can leave out fields; they are then 0, off or nothing.
- What a call changes is not put back when the mod is turned off. Where Infinifusion has a service for it, such as [`unreal.material`](../../REFERENCE.md#unrealmaterial) or [`unreal.object`](../../REFERENCE.md#unrealobject), take that one.
- A function with a waiting part, such as `Delay`, comes back at once. The table says so where it matters.
- *Used* in the tables is how many functions of the game's Blueprints call it. A function nothing uses may lack a part in the finished game.

## The libraries

A library's functions belong to no object. These have a name under `unreal`, and `on` can watch their calls. Any other class is reached with [`unreal.class`](../../REFERENCE.md#calling-the-game).

| Name | Class | Functions | Explained |
| --- | --- | ---: | --- |
| `unreal.achievement` | [`AchievementBlueprintLibrary`](all/OnlineSubsystemUtils.md#achievementblueprintlibrary) | 2 |  |
| `unreal.ai_blueprint_helper` | [`AIBlueprintHelperLibrary`](all/AIModule.md#aiblueprinthelperlibrary) | 16 |  |
| `unreal.android_permission` | [`AndroidPermissionFunctionLibrary`](all/AndroidPermission.md#androidpermissionfunctionlibrary) | 2 |  |
| `unreal.animation` | [`KismetAnimationLibrary`](all/AnimGraphRuntime.md#kismetanimationlibrary) | 10 |  |
| `unreal.ar` | [`ARBlueprintLibrary`](all/AugmentedReality.md#arblueprintlibrary) | 61 |  |
| `unreal.ar_trace_result` | [`ARTraceResultLibrary`](all/AugmentedReality.md#artraceresultlibrary) | 6 |  |
| `unreal.atom_category` | [`AtomCategory`](all/CriWareRuntime.md#atomcategory) | 14 |  |
| `unreal.atom_profile_data` | [`AtomProfileData`](all/CriWareRuntime.md#atomprofiledata) | 2 |  |
| `unreal.atom_spectrum_analyzer` | [`AtomSpectrumAnalyzer`](all/CriWareRuntime.md#atomspectrumanalyzer) | 3 |  |
| `unreal.atom_statics` | [`AtomStatics`](all/CriWareRuntime.md#atomstatics) | 15 | [yes](sound.md#atomstatics) |
| `unreal.atom_trigger_table` | [`AtomTriggerTableFunctionLibrary`](all/CriWareRuntime.md#atomtriggertablefunctionlibrary) | 1 |  |
| `unreal.audio_mixer` | [`AudioMixerBlueprintLibrary`](all/AudioMixer.md#audiomixerblueprintlibrary) | 34 |  |
| `unreal.bt` | [`BTFunctionLibrary`](all/AIModule.md#btfunctionlibrary) | 27 |  |
| `unreal.cri_ware` | [`CriWareFunctionLibrary`](all/CriWareRuntime.md#criwarefunctionlibrary) | 3 |  |
| `unreal.data_table_library` | [`DataTableFunctionLibrary`](all/Engine.md#datatablefunctionlibrary) | 5 | [yes](system.md#datatablefunctionlibrary) |
| `unreal.eye_tracker` | [`EyeTrackerFunctionLibrary`](all/EyeTracker.md#eyetrackerfunctionlibrary) | 5 |  |
| `unreal.foliage_statistics` | [`FoliageStatistics`](all/Foliage.md#foliagestatistics) | 2 |  |
| `unreal.gameplay_statics` | [`GameplayStatics`](all/Engine.md#gameplaystatics) | 125 | [yes](world.md#gameplaystatics) |
| `unreal.gameplay_tag` | [`BlueprintGameplayTagLibrary`](all/GameplayTags.md#blueprintgameplaytaglibrary) | 30 |  |
| `unreal.guid` | [`KismetGuidLibrary`](all/Engine.md#kismetguidlibrary) | 7 |  |
| `unreal.hand_keypoint_conversion` | [`HandKeypointConversion`](all/HeadMountedDisplay.md#handkeypointconversion) | 1 |  |
| `unreal.head_mounted_display` | [`HeadMountedDisplayFunctionLibrary`](all/HeadMountedDisplay.md#headmounteddisplayfunctionlibrary) | 45 | [yes](system.md#headmounteddisplayfunctionlibrary) |
| `unreal.health_snapshot` | [`HealthSnapshotBlueprintLibrary`](all/Engine.md#healthsnapshotblueprintlibrary) | 3 |  |
| `unreal.image_write` | [`ImageWriteBlueprintLibrary`](all/ImageWriteQueue.md#imagewriteblueprintlibrary) | 1 |  |
| `unreal.importance_sampling` | [`ImportanceSamplingLibrary`](all/Engine.md#importancesamplinglibrary) | 9 |  |
| `unreal.input` | [`KismetInputLibrary`](all/Engine.md#kismetinputlibrary) | 49 | [yes](input.md#kismetinputlibrary) |
| `unreal.internationalization` | [`KismetInternationalizationLibrary`](all/Engine.md#kismetinternationalizationlibrary) | 15 | [yes](text.md#kismetinternationalizationlibrary) |
| `unreal.layers` | [`LayersBlueprintLibrary`](all/ActorLayerUtilities.md#layersblueprintlibrary) | 3 |  |
| `unreal.leaderboard` | [`LeaderboardBlueprintLibrary`](all/OnlineSubsystemUtils.md#leaderboardblueprintlibrary) | 1 |  |
| `unreal.material_library` | [`KismetMaterialLibrary`](all/Engine.md#kismetmateriallibrary) | 5 | [yes](look.md#kismetmateriallibrary) |
| `unreal.math` | [`KismetMathLibrary`](all/Engine.md#kismetmathlibrary) | 672 | [yes](math.md#kismetmathlibrary) |
| `unreal.matinee_camera_shake` | [`MatineeCameraShakeFunctionLibrary`](all/GameplayCameras.md#matineecamerashakefunctionlibrary) | 1 |  |
| `unreal.media` | [`MediaBlueprintFunctionLibrary`](all/MediaAssets.md#mediablueprintfunctionlibrary) | 3 |  |
| `unreal.mesh_vertex_painter` | [`MeshVertexPainterKismetLibrary`](all/Engine.md#meshvertexpainterkismetlibrary) | 3 |  |
| `unreal.motion_tracked_device` | [`MotionTrackedDeviceFunctionLibrary`](all/HeadMountedDisplay.md#motiontrackeddevicefunctionlibrary) | 18 |  |
| `unreal.net_push_model_helpers` | [`NetPushModelHelpers`](all/Engine.md#netpushmodelhelpers) | 2 | [yes](system.md#netpushmodelhelpers) |
| `unreal.node_helper` | [`KismetNodeHelperLibrary`](all/Engine.md#kismetnodehelperlibrary) | 13 | [yes](system.md#kismetnodehelperlibrary) |
| `unreal.paper_sprite` | [`PaperSpriteBlueprintLibrary`](all/Paper2D.md#paperspriteblueprintlibrary) | 1 |  |
| `unreal.paths` | [`BlueprintPathsLibrary`](all/Engine.md#blueprintpathslibrary) | 82 | [yes](text.md#blueprintpathslibrary) |
| `unreal.platform` | [`BlueprintPlatformLibrary`](all/Engine.md#blueprintplatformlibrary) | 9 |  |
| `unreal.prism` | [`PrismFunctionLibrary`](all/Prism.md#prismfunctionlibrary) | 4 |  |
| `unreal.rendering` | [`KismetRenderingLibrary`](all/Engine.md#kismetrenderinglibrary) | 21 |  |
| `unreal.slate` | [`SlateBlueprintLibrary`](all/UMG.md#slateblueprintlibrary) | 16 |  |
| `unreal.ss_statics` | [`SsStatics`](all/SpriteStudio6.md#ssstatics) | 2 |  |
| `unreal.stereo_layer` | [`StereoLayerFunctionLibrary`](all/Engine.md#stereolayerfunctionlibrary) | 4 |  |
| `unreal.string` | [`KismetStringLibrary`](all/Engine.md#kismetstringlibrary) | 66 | [yes](text.md#kismetstringlibrary) |
| `unreal.string_table` | [`KismetStringTableLibrary`](all/Engine.md#kismetstringtablelibrary) | 8 |  |
| `unreal.subsystem` | [`SubsystemBlueprintLibrary`](all/Engine.md#subsystemblueprintlibrary) | 5 |  |
| `unreal.system` | [`KismetSystemLibrary`](all/Engine.md#kismetsystemlibrary) | 250 | [yes](collision.md#kismetsystemlibrary) |
| `unreal.text` | [`KismetTextLibrary`](all/Engine.md#kismettextlibrary) | 45 | [yes](text.md#kismettextlibrary) |
| `unreal.tile_map` | [`TileMapBlueprintLibrary`](all/Paper2D.md#tilemapblueprintlibrary) | 4 |  |
| `unreal.time_management` | [`TimeManagementBlueprintLibrary`](all/TimeManagement.md#timemanagementblueprintlibrary) | 17 | [yes](scenes.md#timemanagementblueprintlibrary) |
| `unreal.turn_based` | [`TurnBasedBlueprintLibrary`](all/OnlineSubsystemUtils.md#turnbasedblueprintlibrary) | 4 |  |
| `unreal.user_list_entry` | [`UserListEntryLibrary`](all/UMG.md#userlistentrylibrary) | 3 |  |
| `unreal.user_object_list_entry` | [`UserObjectListEntryLibrary`](all/UMG.md#userobjectlistentrylibrary) | 1 |  |
| `unreal.visual_logger` | [`VisualLoggerKismetLibrary`](all/Engine.md#visualloggerkismetlibrary) | 6 |  |
| `unreal.voip_statics` | [`VOIPStatics`](all/Engine.md#voipstatics) | 1 |  |
| `unreal.widget` | [`WidgetBlueprintLibrary`](all/UMG.md#widgetblueprintlibrary) | 56 | [yes](menus.md#widgetblueprintlibrary) |
| `unreal.widget_layout` | [`WidgetLayoutLibrary`](all/UMG.md#widgetlayoutlibrary) | 22 | [yes](menus.md#widgetlayoutlibrary) |
| `unreal.xr_asset` | [`XRAssetFunctionLibrary`](all/HeadMountedDisplay.md#xrassetfunctionlibrary) | 2 |  |
| `unreal.xr_loading_screen` | [`XRLoadingScreenFunctionLibrary`](all/HeadMountedDisplay.md#xrloadingscreenfunctionlibrary) | 5 |  |

## Everything, by module

| Module | Classes | Functions | The game uses |
| --- | ---: | ---: | ---: |
| [ACLPlugin](all/ACLPlugin.md) | 1 | 2 |  |
| [AIModule](all/AIModule.md) | 33 | 219 |  |
| [ActorLayerUtilities](all/ActorLayerUtilities.md) | 1 | 3 |  |
| [AndroidPermission](all/AndroidPermission.md) | 1 | 2 |  |
| [AnimGraphRuntime](all/AnimGraphRuntime.md) | 2 | 15 |  |
| [AnimationSharing](all/AnimationSharing.md) | 3 | 7 |  |
| [ApexDestruction](all/ApexDestruction.md) | 1 | 4 | 3 |
| [AssetRegistry](all/AssetRegistry.md) | 2 | 33 | 5 |
| [AssetTags](all/AssetTags.md) | 1 | 6 |  |
| [AtRichTextWidget](all/AtRichTextWidget.md) | 1 | 27 | 14 |
| [AudioMixer](all/AudioMixer.md) | 7 | 93 |  |
| [AugmentedReality](all/AugmentedReality.md) | 39 | 227 |  |
| [CinematicCamera](all/CinematicCamera.md) | 3 | 12 | 1 |
| [ClothingSystemRuntimeInterface](all/ClothingSystemRuntimeInterface.md) | 1 | 14 |  |
| [ClothingSystemRuntimeNv](all/ClothingSystemRuntimeNv.md) | 1 | 1 |  |
| [CoreUObject](all/CoreUObject.md) | 1 | 1 |  |
| [CriWareRuntime](all/CriWareRuntime.md) | 22 | 253 | 36 |
| [Engine](all/Engine.md) | 178 | 3,499 | 857 |
| [EngineSettings](all/EngineSettings.md) | 1 | 3 |  |
| [EyeTracker](all/EyeTracker.md) | 1 | 5 |  |
| [Foliage](all/Foliage.md) | 3 | 4 |  |
| [GameplayCameras](all/GameplayCameras.md) | 2 | 7 | 1 |
| [GameplayTags](all/GameplayTags.md) | 2 | 34 |  |
| [GameplayTasks](all/GameplayTasks.md) | 5 | 12 |  |
| [GeometryCache](all/GeometryCache.md) | 5 | 28 |  |
| [HeadMountedDisplay](all/HeadMountedDisplay.md) | 7 | 84 | 1 |
| [ImageWriteQueue](all/ImageWriteQueue.md) | 1 | 1 |  |
| [Landscape](all/Landscape.md) | 5 | 20 |  |
| [LevelSequence](all/LevelSequence.md) | 7 | 38 | 4 |
| [LoadAssetByAssetData](all/LoadAssetByAssetData.md) | 1 | 4 |  |
| [MRMesh](all/MRMesh.md) | 3 | 20 |  |
| [MediaAssets](all/MediaAssets.md) | 8 | 112 | 1 |
| [MeshDescription](all/MeshDescription.md) | 1 | 85 |  |
| [MovieScene](all/MovieScene.md) | 6 | 67 | 8 |
| [MovieSceneCapture](all/MovieSceneCapture.md) | 5 | 30 |  |
| [MovieSceneTracks](all/MovieSceneTracks.md) | 7 | 28 |  |
| [NavigationSystem](all/NavigationSystem.md) | 6 | 36 |  |
| [OnlineSubsystem](all/OnlineSubsystem.md) | 1 | 2 |  |
| [OnlineSubsystemUtils](all/OnlineSubsystemUtils.md) | 29 | 54 |  |
| [Paper2D](all/Paper2D.md) | 8 | 67 | 1 |
| [Prism](all/Prism.md) | 1 | 4 |  |
| [SpriteStudio6](all/SpriteStudio6.md) | 6 | 93 | 18 |
| [StaticMeshDescription](all/StaticMeshDescription.md) | 1 | 4 |  |
| [TemplateSequence](all/TemplateSequence.md) | 2 | 6 |  |
| [TimeManagement](all/TimeManagement.md) | 1 | 17 | 1 |
| [UMG](all/UMG.md) | 88 | 743 | 95 |

## Where the words come from

What the functions do was read in Unreal's own source and documentation, and is told here in other words. Things with a number or a name of this game, such as [the kinds of collision](collision.md#the-kinds-and-traces-of-this-game), come from the game's settings and from the running game. CRI's sound and films and the text class `AtRichText` have no source here: their pages say what is read only from a name.

Unreal's page of a class, where there is one, is linked beside it.
