# The game's classes

Beside its [libraries](README.md), the game has classes: a battle's party, a menu, a demon on the map. Their functions work on an object that exists at that moment, so a mod finds it first:

```lua
infinifusion.tick.on(function()
    local demons = unreal.object.find { class = "/Script/Project.MapSymbolComponentCPP" }
    if demons[1] then infinifusion.log(#demons, "demons on the map;", #unreal.object.call(demons[1], "GetNearSymbols"), "near the first") end
end)
```

Looking for an object takes long; keep what you found. To run something each time the game calls one of them:

```lua
unreal.class("/Script/Project.SaveLoadBase").IsEndDataLoad.on("post", function(call)
    if call.complete and call.Success then infinifusion.log("a save was loaded") end
end)
```

`on` sees the calls of the game's Blueprints and of mods, not those the game's own C++ makes. An event that the class only names and a Blueprint answers, such as `Notify_EndInhale_Tick` of the demons on the map, is watched on the Blueprint's class: `unreal.class("/Game/Blueprints/Map/Encount/Mover/MapSymbolBaseCompornent.MapSymbolBaseCompornent_C").Notify_EndInhale_Tick`. If a [library](README.md) does the same, take the library: it needs no object.

Each page also lists what an object of the class holds: its variables, such as how fast the player runs. `unreal.object.get(object, "VelocityMax")` reads one, and an `unreal.object` definition changes it, on the object that is there or on the class for all to come ([an example that changes the jump](classes/PlayerMovementComponent.md)). What they mean was read from their values in the running game, on the map and in a battle, from the Blueprints that use them, and from their names; "by its name" stands where only the name speaks. The game's own C++ can use any of them, which the lists of Blueprints do not show.

## Battle

| Class | Functions | Explained | |
| --- | ---: | ---: | --- |
| [A bar of experience](classes/ResultExpBarBase.md) `ResultExpBarBase` | 6 | 6 | A line of the result's first page, and how much HP and MP a level gives |
| [A fighter's ailments](classes/BPI_PTBadStatusInterface.md) `BPI_PTBadStatusInterface` | 6 | 6 |  |
| [A list of commands](classes/BtlCommandWidgetBase.md) `BtlCommandWidgetBase` | 24 | 24 | What the battle's lists of commands have in common, on the PC: a line with its button, which can be held down, and its small animations |
| [Chance and rewards](classes/BattleCalcBase.md) `BattleCalcBase` | 10 | 10 | The part `BattleCalc` of the battle draws its random numbers and works out the rewards |
| [Everybody in the battle](classes/BattlePartySystemComponentBase.md) `BattlePartySystemComponentBase` | 298 | 298 | The battle keeps its fighters here, each in a place with a number |
| [Level ups](classes/LevelUpManager.md) `LevelUpManager` | 35 | 35 | Works out what happens after a battle to everybody who gained a level: stats, new skills, gifts |
| [One fighter's action](classes/BattleCharaActionBase.md) `BattleCharaActionBase` | 38 | 38 | While somebody acts, an object of the class `BattleCharAction_C` leads them through it: choosing, paying, the effect, counterattacks, the end |
| [One turn icon](classes/UIBtlPressIconPartsBase.md) `UIBtlPressIconPartsBase` | 19 | 19 | The picture of one turn icon |
| [Particles as a mesh that changes](classes/ParticleModuleS3N2SubMesh.md) `ParticleModuleS3N2SubMesh` | 0 | 0 | A part of the makers' for Unreal's effects (Cascade): shows the parts of a mesh one after another, as a film |
| [Particles drawn to a line](classes/ParticleModuleS3N2AttractorLine.md) `ParticleModuleS3N2AttractorLine` | 0 | 0 | A part of the makers' for Unreal's effects (Cascade) |
| [Particles that hit something](classes/ParticleModuleS3N2ActorCollision.md) `ParticleModuleS3N2ActorCollision` | 0 | 0 | A part of the makers' for Unreal's effects (Cascade) |
| [Questions about the fighters, for the battle's parts](classes/BPI_PTUtilInterface.md) `BPI_PTUtilInterface` | 81 | 81 | Every function here can be called on the battle itself: `unreal.object.call(battle, "BI_GetUpliftingGauge", "E_BTL_SIDE_PLAYER")` |
| [Talking with demons](classes/TalkCtrl.md) `TalkCtrl` | 90 | 90 | The talk itself, from the first word to the demon's answer |
| [The battle itself](classes/BattleMainWorkBase.md) `BattleMainWorkBase` | 148 | 148 | The actor `BattleMain` runs a battle |
| [The battle's arithmetic, for its parts](classes/BPI_CalcInterface.md) `BPI_CalcInterface` | 10 | 10 | Every function here can be called on the battle itself: `unreal.object.call(battle, "BI_BattleRand2", 1, 6)` |
| [The battle's cameras](classes/BattleCamActorFactoryBase.md) `BattleCamActorFactoryBase` | 2 | 2 | Helpers of `BattleCamActorFactory_C`, which makes the cameras that travel through a skill |
| [The battle, for its parts](classes/BPI_MainInterface.md) `BPI_MainInterface` | 61 | 61 | Every function here can be called on the battle itself: `unreal.object.call(battle, "BI_SetPressIconAddNum", 2, "E_BTL_SIDE_PLAYER")` |
| [The fighters' data, for the battle's parts](classes/BPI_PTMemDataInterface.md) `BPI_PTMemDataInterface` | 110 | 110 | Every function here can be called on the battle itself: `unreal.object.call(battle, "BI_GetPartyData", 0)` |
| [The first list of commands](classes/BtlMainCommandWidgetBase.md) `BtlMainCommandWidgetBase` | 6 | 6 | Skills, items, talk and the rest: what a fighter can choose first |
| [The first page of the result](classes/ResultTopDataObj.md) `ResultTopDataObj` | 9 | 9 | What the bars of experience show |
| [The look of the battle's picture](classes/BattlePostProcessVolume.md) `BattlePostProcessVolume` | 4 | 4 | Unreal's volume for effects on the whole picture, with a few functions so that a Blueprint can change the brightness |
| [The Magatsuhi Gauge](classes/UIBtlUpliftingGaugeBase.md) `UIBtlUpliftingGaugeBase` | 11 | 11 | The bar on the screen |
| [The marks of a fighter](classes/BPI_PTFlagInterface.md) `BPI_PTFlagInterface` | 17 | 17 |  |
| [The order of the turn](classes/BPI_PTActOrderInterface.md) `BPI_PTActOrderInterface` | 5 | 5 |  |
| [The party panels](classes/BattleCharaPanelCtrlBase.md) `BattleCharaPanelCtrlBase` | 109 | 109 | The windows of the battle that list fighters: the summon window, the choice of an ally for a skill or an item, the status window |
| [The result of a battle](classes/ResultMainBase.md) `ResultMainBase` | 10 | 10 | Gives what a battle earned and notes what the screens show |
| [The results of a battle](classes/BattleResultActorComponentBase.md) `BattleResultActorComponentBase` | 7 | 7 | The part `BattleResult` of the battle keeps what was won and gives it to the party |
| [The row of turn icons](classes/UIBtlPressIconBase.md) `UIBtlPressIconBase` | 13 | 13 | The turn icons at the top of the screen |
| [The second list of commands](classes/BtlSubCommandWidgetBase.md) `BtlSubCommandWidgetBase` | 9 | 9 | The list behind a command of a battle |
| [The tasks of an action](classes/BattleActionTaskFactoryBase.md) `BattleActionTaskFactoryBase` | 7 | 7 | An action in battle is a row of small tasks, such as a camera, a motion, the damage, a message |
| [The words for a bad status](classes/BattleMessageTable.md) `BattleMessageTable` | 1 | 1 | The texts of a battle |
| [The words for each way a demon talks](classes/TalkToneTable.md) `TalkToneTable` | 0 | 0 |  |
| [What a demon learns, in the result](classes/ResultGettingSkillBase.md) `ResultGettingSkillBase` | 2 | 2 | Shows how well a demon suits the elements |
| [What the battle's actors have in common](classes/BattleActorBase.md) `BattleActorBase` | 1 | 1 | Only a help for the makers |
| [What the enemies' decisions ask](classes/BattleAICommandBase.md) `BattleAICommandBase` | 120 | 120 | An enemy's Blueprint decides with these questions, and with the orders of `BattleAICommand_C`, which stands on this class |
| [Where the fighters stand](classes/BattlePlaceInFieldComponent.md) `BattlePlaceInFieldComponent` | 3 | 3 | Finds room for the fighters on the battle's field |
| [Work beside the battle](classes/BattleAsyncTaskWorkComponent.md) `BattleAsyncTaskWorkComponent` | 1 | 1 | Works out the marks of the skill menu while the battle goes on, on another thread |

## Camera

| Class | Functions | Explained | |
| --- | ---: | ---: | --- |
| [A camera that follows an animation](classes/AnimationCameraComponent.md) `AnimationCameraComponent` | 6 | 6 | Moves the camera as an animation says, for skills and scenes |
| [A camera's animation](classes/CameraAnimationAsset.md) `CameraAnimationAsset` | 0 | 0 |  |
| [A flight along a path](classes/CameraPath.md) `CameraPath` | 2 | 2 | Moves the camera along a line of points |
| [A rail](classes/CustomCameraRig_Rail.md) `CustomCameraRig_Rail` | 5 | 5 | A line in the world along which a camera or a figure moves |
| [Goes from one camera to another](classes/CameraBlend.md) `CameraBlend` | 0 | 0 | Where the camera is between two actors |
| [Moving along a rail](classes/RailMoveComponentBase.md) `RailMoveComponentBase` | 1 | 1 | Moves a figure or the camera along a [rail](classes/CustomCameraRig_Rail.md) |
| [Shows what can become see-through](classes/CameraDitherVisualizer.md) `CameraDitherVisualizer` | 3 | 3 | A help for the makers: colours the things that fade when they stand before the camera |
| [The arm that holds the camera](classes/CustomSpringArmComponent.md) `CustomSpringArmComponent` | 1 | 1 | Holds the camera behind the player; it follows with a small delay |
| [The camera of a talk](classes/TalkCamera.md) `TalkCamera` | 10 | 10 | How the camera stands when somebody speaks to a demon: tables with a distance, a height and an angle for low, middle and tall demons |
| [The controls of the free camera](classes/GardenFreeCameraController.md) `GardenFreeCameraController` | 6 | 6 | What the player steers while the free camera of the Demon Haunt is on |
| [The first visit to the Demon Haunt](classes/GardenTutorialSettings.md) `GardenTutorialSettings` | 0 | 0 |  |
| [The free camera of the Demon Haunt](classes/GardenFreeCameraManager.md) `GardenFreeCameraManager` | 8 | 8 | Switches between the player and the free camera |
| [The look from above](classes/MapTopCamera.md) `MapTopCamera` | 8 | 8 | The flight of the camera up over the map and back |
| [The picture as a texture](classes/FrameGrabberActor.md) `FrameGrabberActor` | 4 | 4 | Copies what is on the screen into a material |
| [The picture as a texture, once](classes/CaptureByFrameGrabberAction.md) `CaptureByFrameGrabberAction` | 1 | 1 | Takes one picture of the screen |
| [The player's camera](classes/CustomPlayerCameraManager.md) `CustomPlayerCameraManager` | 2 | 2 | Holds where the picture is taken from |
| [Things in front of the camera become see-through](classes/CameraDitherComponent.md) `CameraDitherComponent` | 9 | 9 | Finds what stands between the camera and the player, and fades it |
| [What the free camera of the Demon Haunt moves](classes/GardenFreeCameraPawn.md) `GardenFreeCameraPawn` | 0 | 0 |  |

## Characters

| Class | Functions | Explained | |
| --- | ---: | ---: | --- |
| [A character's movements](classes/CharaMotionPlayerComponent.md) `CharaMotionPlayerComponent` | 17 | 17 | Plays the animations of a character, one after the other |
| [A face](classes/CharaFaceComponent.md) `CharaFaceComponent` | 18 | 18 | Moves a character's eyelids, lips and expression |
| [A figure in the world](classes/CustomPawn.md) `CustomPawn` | 14 | 14 | What the player's figures and the demons of the map have in common |
| [A path for the camera](classes/PathComponent.md) `PathComponent` | 24 | 24 | A curve through points, like Unreal's `SplineComponent`, with eight more numbers at each point, which change smoothly along it |
| [A sign from a head's animation](classes/BPI_CharaMotionHeadInterface.md) `BPI_CharaMotionHeadInterface` | 1 | 1 | What a figure with its own head answers |
| [Dust and splashes under the feet](classes/CharaStampEffectTable.md) `CharaStampEffectTable` | 1 | 1 | Which effect and sound a step makes |
| [Feet on uneven ground](classes/ProjectIKAnimInstance.md) `ProjectIKAnimInstance` | 3 | 3 | Bends the player figure's legs so that both feet stand on the ground |
| [How fast one movement goes over into another](classes/CharaMotionOverrideBlendTimeTable.md) `CharaMotionOverrideBlendTimeTable` | 0 | 0 |  |
| [How large a character is and how it moves in a battle](classes/CharaParamComponent.md) `CharaParamComponent` | 0 | 0 | Every character has one, and each kind of demon sets its own: `unreal.object.get(demon, "CharaParam")` |
| [How lips move to a voice](classes/CharaLipSync.md) `CharaLipSync` | 0 | 0 |  |
| [How strongly a pose shows](classes/CustomPoseWeightTable.md) `CustomPoseWeightTable` | 0 | 0 |  |
| [How the hair swings](classes/KawaiiHairParameter.md) `KawaiiHairParameter` | 2 | 2 | The numbers for the Nahobino's hair |
| [How the player moves](classes/PlayerMovementComponent.md) `PlayerMovementComponent` | 31 | 31 | Walks, runs, jumps and climbs the figure the player steers |
| [The expressions of a face](classes/CharaExpressionTable.md) `CharaExpressionTable` | 0 | 0 |  |
| [The movements of a character](classes/CharaMotionTable.md) `CharaMotionTable` | 0 | 0 |  |
| [Values for a character's materials](classes/MaterialParameterApplier.md) `MaterialParameterApplier` | 0 | 0 | An asset with values that are set together, such as those with which a body dissolves |
| [What a figure can look at](classes/GazeTarget.md) `GazeTarget` | 2 | 2 | Everything the [player's figure looks at](classes/GazeTargetHolder.md) answers these |
| [What moves a demon](classes/DevilMovementComponent.md) `DevilMovementComponent` | 1 | 1 | Builds on [`CharaMovementComponent`](classes/CharaMovementComponent.md) |
| [What moves a figure](classes/CharaMovementComponent.md) `CharaMovementComponent` | 3 | 3 | The part of a figure that moves it over the ground |
| [What the player's figure looks at](classes/GazeTargetHolder.md) `GazeTargetHolder` | 5 | 5 | A list of things worth a look |
| [When a character blinks](classes/CharaBlink.md) `CharaBlink` | 0 | 0 |  |

## Events

| Class | Functions | Explained | |
| --- | ---: | ---: | --- |
| [A part of the track for faces](classes/MovieSceneFacialAnimationPresetSection.md) `MovieSceneFacialAnimationPresetSection` | 0 | 0 |  |
| [A scene](classes/EventBase.md) `EventBase` | 7 | 7 | What every scene of the story answers |
| [A track of a scene that calls functions of actors](classes/MovieSceneActorEventTrack.md) `MovieSceneActorEventTrack` | 0 | 0 | Unreal's own event track, changed by the makers |
| [How faces are lit and drawn in a scene](classes/FacialAnimationPreset.md) `FacialAnimationPreset` | 0 | 0 | Every value has a mark `b…_Enable`: whether the scene changes it |
| [The spots where an event begins](classes/MapEventManager.md) `MapEventManager` | 2 | 2 | Asks the spots of the map whether they work now |
| [The track for faces](classes/MovieSceneFacialAnimationPresetTrack.md) `MovieSceneFacialAnimationPresetTrack` | 0 | 0 |  |

## Main

| Class | Functions | Explained | |
| --- | ---: | ---: | --- |
| [A file of messages](classes/ScriptMessageAsset.md) `ScriptMessageAsset` | 4 | 4 | The game's texts lie in these |
| [A JSON text](classes/JsonDataCtrl.md) `JsonDataCtrl` | 15 | 15 | Builds and reads JSON |
| [A table of the game's data](classes/MMIAsset.md) `MMIAsset` | 0 | 0 | Holds one of the tables that `smtvv.tbcr` changes |
| [Achievements](classes/AchievementManager.md) `AchievementManager` | 6 | 6 | Unlocks the achievements of Steam or the console |
| [Buttons, sticks and the mouse](classes/PadController.md) `PadController` | 19 | 19 | What the player presses |
| [Can the menu be opened?](classes/ProjectGameModeBase.md) `ProjectGameModeBase` | 11 | 11 | The base of the game's running world |
| [Freeing memory](classes/ProjectGCManager.md) `ProjectGCManager` | 5 | 5 | Runs the engine's clean-up of what nobody uses, and holds what must stay loaded |
| [How many pictures a second](classes/FrameRateManager.md) `FrameRateManager` | 6 | 6 | Keeps to the player's option |
| [More numbers of the extras in a shop](classes/DlcSubIdTableData.md) `DlcSubIdTableData` | 0 | 0 |  |
| [Saves of the PlayStation 4](classes/SaveDataConverter.md) `SaveDataConverter` | 2 | 2 | Turns them into saves of the PlayStation 5 |
| [Short texts of the system](classes/SystemMess.md) `SystemMess` | 3 | 3 | The texts many windows share, such as the names of the buttons |
| [The cards of the PlayStation 5](classes/ActivityManager.md) `ActivityManager` | 3 | 3 | Remembers which story the player chose on the console's own screen |
| [The engine](classes/ProjectGameEngine.md) `ProjectGameEngine` | 1 | 1 | The game's own version of Unreal's engine object |
| [The extras the player owns](classes/DlcTableData.md) `DlcTableData` | 7 | 7 | The list of the game's DLC |
| [The file with the tables of fusion](classes/UniteTableAsset.md) `UniteTableAsset` | 0 | 0 |  |
| [The game's own object](classes/ProjectGameInstanceBase.md) `ProjectGameInstanceBase` | 71 | 71 | There is one of it from the start to the end of the game |
| [The makers' list of animations](classes/MotionViewerTableCtrl.md) `MotionViewerTableCtrl` | 3 | 3 | Belongs to a page of the makers that shows a figure's animations |
| [What a Blueprint's buttons do](classes/ActionPadDelegateBinding.md) `ActionPadDelegateBinding` | 0 | 0 |  |
| [Who may steer](classes/CustomPlayerController.md) `CustomPlayerController` | 17 | 17 | Shuts off the player's controls while something else happens, and turns the camera |

## Map

| Class | Functions | Explained | |
| --- | ---: | ---: | --- |
| [A ball in the world](classes/SphereVolumeComponent.md) `SphereVolumeComponent` | 1 | 1 | A place with an inner and an outer edge |
| [A box that shows or hides parts of the map](classes/SubLevelVisibilityVolume.md) `SubLevelVisibilityVolume` | 0 | 0 |  |
| [A demon in the Demon Haunt](classes/GardenDevil.md) `GardenDevil` | 4 | 4 | The place where one demon stands |
| [A demon on the map](classes/MapSymbolComponentCPP.md) `MapSymbolComponentCPP` | 38 | 38 | The part of every demon that walks around on a map and decides what it does: stroll, notice you, chase, return |
| [A help to place things in the Demon Haunt](classes/GardenActorSpawner.md) `GardenActorSpawner` | 2 | 2 | The makers' tool for the places of the demons in the editor |
| [A light for a scene's materials](classes/MaterialEventLightLocator.md) `MaterialEventLightLocator` | 0 | 0 | By its name: marks the place from which the materials of a scene are lit |
| [A mesh bent along a line](classes/DaathSplineMesh.md) `DaathSplineMesh` | 0 | 0 | Bends meshes along a line, such as a road or a cable |
| [A part of a dungeon that can be hidden](classes/DG_ActorVisibilityVolume.md) `DG_ActorVisibilityVolume` | 5 | 5 | Holds what stands in it, so that the game draws only the parts the player can see |
| [A place to arrive at](classes/MapWarpPoint.md) `MapWarpPoint` | 2 | 2 | Marks where the player stands after a change of place |
| [A place with things to use](classes/MapGimmickArea.md) `MapGimmickArea` | 1 | 1 | Groups the things of a level that belong together |
| [A room that turns](classes/DG_RoomRotator.md) `DG_RoomRotator` | 20 | 20 | A cube of a dungeon that a switch turns by a quarter, with everything in it |
| [A talk in the Demon Haunt](classes/GardenTalk.md) `GardenTalk` | 12 | 12 | One demon that can be talked to: what it says and what it gives |
| [Everything drawn on the map](classes/MinimapManager.md) `MinimapManager` | 102 | 102 | The small map, the large map and the marks that float in the world |
| [Plants that never fade](classes/FoliageDitherData.md) `FoliageDitherData` | 0 | 0 |  |
| [The areas with demons](classes/BPC_EncountAreaManager.md) `BPC_EncountAreaManager` | 8 | 8 | The list of the map's areas with demons, and the clock that drives them |
| [The arrows at the edge of the small map](classes/MinimapRadarManager.md) `MinimapRadarManager` | 0 | 0 |  |
| [The count for the moon](classes/MoonAgeBase.md) `MoonAgeBase` | 3 | 3 | Counts how long the player walks |
| [The Demon Haunt](classes/GardenManager.md) `GardenManager` | 30 | 30 | Runs the place where the player rests with the demons of the party: who stands where and who has something to say |
| [The demons' trust](classes/GardenTalkPointManager.md) `GardenTalkPointManager` | 33 | 33 | Keeps how much each demon trusts the player and how much it wants to talk in the Demon Haunt |
| [The effects over the bench of the Demon Haunt](classes/GardenBenchEffectMap.md) `GardenBenchEffectMap` | 0 | 0 |  |
| [The fog over what you have not seen](classes/MinimapFogGridManager.md) `MinimapFogGridManager` | 0 | 0 |  |
| [The icons on the map](classes/MinimapPOIManager.md) `MinimapPOIManager` | 10 | 10 | The list behind the icons |
| [The light over the bench of the Demon Haunt](classes/GardenBenchGodrayMap.md) `GardenBenchGodrayMap` | 0 | 0 |  |
| [The list of maps](classes/MapSelectManager.md) `MapSelectManager` | 13 | 13 | The list on the big map from which the player picks another map: regions, and in each its areas |
| [The list of places to travel to](classes/TransportListCtrlBase.md) `TransportListCtrlBase` | 4 | 4 | The Blueprint is `BP_TransportListCtrl2_C` |
| [The list of the map's icons](classes/MinimapIconHelpManager.md) `MinimapIconHelpManager` | 2 | 2 | What each icon on the 2D map means, and which of them are shown |
| [The Nahobino's own talks](classes/GardenPlayerTalk.md) `GardenPlayerTalk` | 4 | 4 | The talks on the bench of the Demon Haunt, with Aogami or Tsukuyomi |
| [The name of a place](classes/LocationWindowBase.md) `LocationWindowBase` | 7 | 7 | The words that appear when you enter a place |
| [The party's panels on the map](classes/MapCharaPanelCtrlBase.md) `MapCharaPanelCtrlBase` | 6 | 6 | The four small panels with HP and MP while the player walks around |
| [The picture of one map](classes/MinimapBGTextureEntry.md) `MinimapBGTextureEntry` | 2 | 2 | One of the [pictures of the maps](classes/MinimapBGTextureManager.md) |
| [The pictures of the maps](classes/MinimapBGTextureManager.md) `MinimapBGTextureManager` | 8 | 8 | Loads the drawn maps and lets them go again |
| [The player's way on the 2D map](classes/MinimapFootprintManager.md) `MinimapFootprintManager` | 1 | 1 | Remembers where the player went |
| [The rails on the map](classes/MinimapCoasterLineManager.md) `MinimapCoasterLineManager` | 0 | 0 |  |
| [The rails on the small map](classes/MinimapCoasterLineMinimap.md) `MinimapCoasterLineMinimap` | 0 | 0 |  |
| [The signs over demons](classes/PopUpIconManager.md) `PopUpIconManager` | 8 | 8 | The signs that appear over a demon when it notices you or gives up, and over the demon navigator |
| [Things along a line](classes/DaathMeshPlacerSpline.md) `DaathMeshPlacerSpline` | 0 | 0 | Sets meshes along a line, such as the lamps of a road: one at the start, one at the end and others between |
| [What a battle does with a mesh of the map](classes/MapObjectAssetUserData.md) `MapObjectAssetUserData` | 0 | 0 |  |
| [What a part follows](classes/TransformConverterComponent.md) `TransformConverterComponent` | 0 | 0 |  |
| [What a place with an event must be able to do](classes/MapEventHitManageInterface.md) `MapEventHitManageInterface` | 4 | 4 | The spots on the map where something begins answer these |
| [What has an icon in the world](classes/Map3DIconOwnerInterface.md) `Map3DIconOwnerInterface` | 1 | 1 | Everything with an icon over it answers this |
| [What has icons on the 2D map](classes/MinimapIconTableInterface.md) `MinimapIconTableInterface` | 1 | 1 | Everything that adds icons of its own answers this |
| [What Magatsuhi an Estoma costs](classes/EstomaData_Base.md) `EstomaData_Base` | 0 | 0 | `MapCommonCtrl` and `BP_EstomaCtrl` read it |
| [What plants do when they are touched](classes/FoliageHitEffect.md) `FoliageHitEffect` | 0 | 0 |  |
| [What stands in a turning room](classes/DG_RoomRotatableInterface.md) `DG_RoomRotatableInterface` | 4 | 4 | What turns with a room of a dungeon answers these |
| [What the game asks an area with demons](classes/BPI_EncountAreaCpp.md) `BPI_EncountAreaCpp` | 13 | 13 | Every area with demons answers these |
| [Where in an area demons appear](classes/EncountAreaComp_CPP.md) `EncountAreaComp_CPP` | 6 | 6 | The part of an area that looks for free places |
| [Which parts of a dungeon are drawn](classes/DG_ActorVisibilityVolumeManager.md) `DG_ActorVisibilityVolumeManager` | 4 | 4 | Works with the [parts that can be hidden](classes/DG_ActorVisibilityVolume.md) |
| [Which parts of a map are drawn](classes/SubLevelVisibilityManager.md) `SubLevelVisibilityManager` | 3 | 3 | A map is made of several levels |
| [Which turning rooms are drawn](classes/DG_RoomRotatorVisibility.md) `DG_RoomRotatorVisibility` | 4 | 4 | In a dungeon with rooms that turn: hides those the player cannot see |

## Menus

| Class | Functions | Explained | |
| --- | ---: | ---: | --- |
| [A button for the mouse](classes/ButtonS5.md) `ButtonS5` | 3 | 3 | The button the menus use for clicks, holds and drags |
| [A cursor in a list](classes/UIListCursor.md) `UIListCursor` | 6 | 6 | Counts for a list that is longer than its window: the line under the cursor and the first line shown |
| [A fusion as it is carried out](classes/UniteCtrl.md) `UniteCtrl` | 40 | 40 | Holds the fusion the player chose: what goes in, what comes out, the skills handed on |
| [A line of text from the game's messages](classes/MessageSimpleTextWidget.md) `MessageSimpleTextWidget` | 0 | 0 |  |
| [A window that can go on while the game stands](classes/PauseUserWidget.md) `PauseUserWidget` | 2 | 2 | Some windows must move while the game is paused |
| [A window with small animations](classes/UIWidgetAnim.md) `UIWidgetAnim` | 10 | 10 | Moves, fades and grows parts of a window |
| [Fading the screen](classes/UIFadeBase.md) `UIFadeBase` | 12 | 12 | Makes the whole picture dark, or another colour, and back |
| [Finding a demon by a skill](classes/SkillSearchSortWindowBase.md) `SkillSearchSortWindowBase` | 2 | 2 | The list of skills to look for, in fusion |
| [One panel of a demon](classes/CharaPanelBase.md) `CharaPanelBase` | 42 | 42 | A single panel with a face, HP, MP, ailments and signs, as the battle, the menu, the World of Shadows and the Leyline Founts show it |
| [Pictures inside texts](classes/RichTextInsertWidgetPool.md) `RichTextInsertWidgetPool` | 0 | 0 |  |
| [Small movements of the windows](classes/UIAnimtionCtrl.md) `UIAnimtionCtrl` | 3 | 3 | Moves, turns and fades pieces of a window as a table says |
| [The bodies the status screen shows](classes/StatusDevilModelTblData.md) `StatusDevilModelTblData` | 0 | 0 | A tool of the makers' that writes the table with the bodies |
| [The change from one screen to another](classes/ScreenTransitionBase.md) `ScreenTransitionBase` | 0 | 0 |  |
| [The data of the status window at a fusion](classes/UIStatusCtrlDataObjUnite.md) `UIStatusCtrlDataObjUnite` | 13 | 13 | What the window shows of the new demon and of those that go in |
| [The data of the status window in a battle](classes/UIStatusCtrlDataObjBtlBase.md) `UIStatusCtrlDataObjBtlBase` | 11 | 11 | What the window shows of the enemies and of your party during a battle |
| [The demons' stories](classes/DevilProfileTable.md) `DevilProfileTable` | 3 | 3 | The texts about each demon in the menu and the Compendium |
| [The fade of the screen](classes/UIFadePause.md) `UIFadePause` | 2 | 2 | The fade to black and back that can stop on its way |
| [The first page of the menu](classes/CampTopCtrlBase.md) `CampTopCtrlBase` | 24 | 24 | The menu's list of seven pages, and the small list behind "System" |
| [The game's version on the screen](classes/UISystemInfoBase.md) `UISystemInfoBase` | 5 | 5 | A line for the makers that slides in and out |
| [The healing window of a Leyline Fount](classes/HealCharaPanelCtrlBase.md) `HealCharaPanelCtrlBase` | 49 | 49 | The window that heals the party for Macca |
| [The line of buttons at the bottom](classes/ButtonHelpBase.md) `ButtonHelpBase` | 4 | 4 | Which buttons do what now |
| [The list of a shop](classes/ShopItemList.md) `ShopItemList` | 11 | 11 | What a shop's page lists: items with whether they are new |
| [The list of items](classes/CampItemCtrlBase.md) `CampItemCtrlBase` | 63 | 63 | The menu's window with items, relics and key items |
| [The list of Miracles](classes/KamuiSortList.md) `KamuiSortList` | 10 | 10 | The makers call Miracles "Kamui" |
| [The list of skills](classes/CampSkillCtrlBase.md) `CampSkillCtrlBase` | 85 | 85 | The window with skills: the menu's "Skills", the skills of a demon in the status window, of a fusion's result, of the Compendium, of an analysed enemy and of an Essence |
| [The list of tutorials](classes/CampHelpCtrlBase.md) `CampHelpCtrlBase` | 49 | 49 | The menu's window that shows the tutorials again |
| [The menu](classes/CampControlBase.md) `CampControlBase` | 3 | 3 | Holds the pages of the menu |
| [The menu's lists of demons](classes/CampCharaPanelCtrlBase.md) `CampCharaPanelCtrlBase` | 182 | 182 | The menu's windows that list demons or Essences: the party, the choice of a target for a skill or an item, the Essences, and the demons you analysed |
| [The Miracles' window](classes/KamuiWindowBase.md) `KamuiWindowBase` | 1 | 1 | The Blueprint is `BP_KamuiWindowCtrl_C` |
| [The number that jumps over a fighter in the menu](classes/CharaPanelVNumberCtrlBase.md) `CharaPanelVNumberCtrlBase` | 12 | 12 | How much was healed, drawn digit by digit |
| [The options](classes/OptionBase.md) `OptionBase` | 39 | 39 | The window with the options |
| [The page of a demon, for one demon](classes/UIStatusCtrlDataObjSimple.md) `UIStatusCtrlDataObjSimple` | 1 | 1 | What the page shows when it is opened for one demon only |
| [The page of a demon, from the menu](classes/UIStatusCtrlDataObjCampParty.md) `UIStatusCtrlDataObjCampParty` | 3 | 3 | What the page shows when it is opened from the party |
| [The pages of the menu](classes/CampCommandTable.md) `CampCommandTable` | 6 | 6 | The menu's pages with their names and help texts |
| [The part that opens the windows](classes/ProjectUIManager.md) `ProjectUIManager` | 56 | 56 | One object that makes and keeps every window that is not part of a menu: messages, notices, Macca, the moon |
| [The picture of a button](classes/BtnHelp_ActionMappingIconBase.md) `BtnHelp_ActionMappingIconBase` | 11 | 11 | The picture of a button or key in the menus' lines of help |
| [The quests in the menu](classes/CampQuestWindowCtrlBase.md) `CampQuestWindowCtrlBase` | 7 | 7 | The lists behind the menu's quest page |
| [The quests in the menu, the older window](classes/CampQuestCtrlBase.md) `CampQuestCtrlBase` | 2 | 2 | Left from an earlier version; no Blueprint of the game builds on it |
| [The records](classes/RecordDataTable.md) `RecordDataTable` | 0 | 0 |  |
| [The row of faces on a demon's page](classes/UIStatusFaceIconObjBase.md) `UIStatusFaceIconObjBase` | 2 | 2 | What the row at the top of the page asks to know which faces to show |
| [The row of faces on a demon's page](classes/UIStatusFaceIconList.md) `UIStatusFaceIconList` | 2 | 2 | What everything that gives the row its faces answers |
| [The skills of a fighter](classes/StatusSkillCtrlBase.md) `StatusSkillCtrlBase` | 23 | 23 | The menu's window that lists what one fighter can do |
| [The tables of fusion](classes/UniteTable.md) `UniteTable` | 0 | 0 | They are there while the World of Shadows is open |
| [The text of a message](classes/MessageRichTextWidget.md) `MessageRichTextWidget` | 12 | 12 | Writes a message letter by letter, page by page |
| [The window to choose how a list is sorted](classes/SortWindowBase.md) `SortWindowBase` | 5 | 5 | The Blueprint is `BP_SortWindowCtrl2_C` |
| [The window to save and load](classes/SaveLoadBase.md) `SaveLoadBase` | 30 | 30 | Lists the slots, saves and loads |
| [The windows of the World of Shadows](classes/UniteCharaPanelCtrlBase.md) `UniteCharaPanelCtrlBase` | 243 | 243 | Everything in the World of Shadows that lists demons: the party, the Compendium, Dyad, Reverse, Special and Essence Fusion |
| [Typing the name](classes/SingleKeyboardAsyncFunction.md) `SingleKeyboardAsyncFunction` | 9 | 9 | The window in which the player types their name at the start of a new game |
| [What a text must be able to do](classes/MessageTagInterface.md) `MessageTagInterface` | 9 | 9 | Texts with places to fill, such as a name or a number, answer these |
| [What the extras give](classes/BenefitDataTable.md) `BenefitDataTable` | 1 | 1 | The gifts of the DLC the player can take |
| [What the game's windows have in common](classes/UIWidgetBase.md) `UIWidgetBase` | 4 | 4 | A window works at every picture only while it has something to do |
| [What the status window shows](classes/UIStatusCtrlDataObjBase.md) `UIStatusCtrlDataObjBase` | 67 | 67 | The status window can be opened from the menu, a battle, a fusion or the Compendium |
| [Which gifts of the extras are there](classes/BenefitDataReader.md) `BenefitDataReader` | 1 | 1 | Looks which gifts of the DLC the player can take now |

## Sound

| Class | Functions | Explained | |
| --- | ---: | ---: | --- |
| [The music and the volumes](classes/ProjectSoundManager.md) `ProjectSoundManager` | 70 | 70 | Plays the music, the sounds of the surroundings and the sounds of the menus |
| [The music of the Demon Haunt](classes/GardenBGMAssetMap.md) `GardenBGMAssetMap` | 0 | 0 |  |
| [The voices of the demons](classes/DevilVoiceAssetMap.md) `DevilVoiceAssetMap` | 0 | 0 |  |
| [Which music a map plays](classes/MapSoundSelectorBase.md) `MapSoundSelectorBase` | 6 | 6 | Chooses the map's music: that of a Magatsuka the player is at, else that of the area with the highest priority they are in, else the map's own |

## Blueprint classes

By folder of the game: what each class is, and the functions it does not get from its parent. What a class is was read in its functions, its start values and who uses it.

| Folder | Classes | Functions | |
| --- | ---: | ---: | --- |
| [Battle / Blueprint](blueprints/Battle-Blueprint.md) | 61 | 633 | What is put into the battle's scene: the scenes of skills and of the story, the cameras that travel, and the ground the fighters stand on. |
| [Battle / FrameWork](blueprints/Battle-FrameWork.md) | 52 | 2,433 | The parts of the actor `BattleMain`, which runs a battle, and what each answers. |
| [Battle / Logic](blueprints/Battle-Logic.md) | 180 | 1,590 | What each enemy does in its turn. |
| [Camp](blueprints/Camp.md) | 1 | 5 |  |
| [Camp / Status](blueprints/Camp-Status.md) | 15 | 387 | The pages about one demon: stats, skills, resistances, biography. |
| [Character / AnimNotify](blueprints/Character-AnimNotify.md) | 3 | 7 | Marks in an animation that make a sound at that moment. |
| [Character / Base](blueprints/Character-Base.md) | 47 | 911 | What all figures have in common: the player's, the demons', the people. |
| [Character / Devil](blueprints/Character-Devil.md) | 55 | 157 | The figures of single demons that need more than others. |
| [Character / Interface](blueprints/Character-Interface.md) | 1 | 1 |  |
| [Character / Mob](blueprints/Character-Mob.md) | 3 | 16 | People in a crowd. |
| [Character / NPC](blueprints/Character-NPC.md) | 7 | 18 | People of the story who come along or fight. |
| [Character / Player](blueprints/Character-Player.md) | 25 | 149 | What the player steers, and the camera behind it. |
| [Common](blueprints/Common.md) | 1 | 1 |  |
| [Common / AssetTable](blueprints/Common-AssetTable.md) | 6 | 35 | Which files belong to which figure. |
| [Common / Character](blueprints/Common-Character.md) | 2 | 20 |  |
| [Common / Map](blueprints/Common-Map.md) | 1 | 44 |  |
| [DLC](blueprints/DLC.md) | 3 | 14 |  |
| [Design / Common](blueprints/Design-Common.md) | 25 | 45 | What the scenes of the story share. |
| [Design / E0000](blueprints/Design-E0000.md) | 4 | 215 | The scenes of the story, one level each; the number is the scene's, and the [flags](../ids/flags.md) `MAP_FLAG_E...` with the same number belong to it. |
| [Design / E0100](blueprints/Design-E0100.md) | 6 | 330 | The scenes of the story, one level each; the number is the scene's, and the [flags](../ids/flags.md) `MAP_FLAG_E...` with the same number belong to it. |
| [Design / E0200](blueprints/Design-E0200.md) | 8 | 438 | The scenes of the story, one level each; the number is the scene's, and the [flags](../ids/flags.md) `MAP_FLAG_E...` with the same number belong to it. |
| [Design / E0300](blueprints/Design-E0300.md) | 18 | 966 | The scenes of the story, one level each; the number is the scene's, and the [flags](../ids/flags.md) `MAP_FLAG_E...` with the same number belong to it. |
| [Design / E0400](blueprints/Design-E0400.md) | 11 | 596 | The scenes of the story, one level each; the number is the scene's, and the [flags](../ids/flags.md) `MAP_FLAG_E...` with the same number belong to it. |
| [Design / E0500](blueprints/Design-E0500.md) | 6 | 318 | The scenes of the story, one level each; the number is the scene's, and the [flags](../ids/flags.md) `MAP_FLAG_E...` with the same number belong to it. |
| [Design / E0600](blueprints/Design-E0600.md) | 7 | 367 | The scenes of the story, one level each; the number is the scene's, and the [flags](../ids/flags.md) `MAP_FLAG_E...` with the same number belong to it. |
| [Design / E0700](blueprints/Design-E0700.md) | 6 | 317 | The scenes of the story, one level each; the number is the scene's, and the [flags](../ids/flags.md) `MAP_FLAG_E...` with the same number belong to it. |
| [Design / E0800](blueprints/Design-E0800.md) | 11 | 576 | The scenes of the story, one level each; the number is the scene's, and the [flags](../ids/flags.md) `MAP_FLAG_E...` with the same number belong to it. |
| [Design / E0900](blueprints/Design-E0900.md) | 15 | 788 | The scenes of the story, one level each; the number is the scene's, and the [flags](../ids/flags.md) `MAP_FLAG_E...` with the same number belong to it. |
| [Design / E1000](blueprints/Design-E1000.md) | 5 | 268 | The scenes of the story, one level each; the number is the scene's, and the [flags](../ids/flags.md) `MAP_FLAG_E...` with the same number belong to it. |
| [Design / E1100](blueprints/Design-E1100.md) | 1 | 53 | The scenes of the story, one level each; the number is the scene's, and the [flags](../ids/flags.md) `MAP_FLAG_E...` with the same number belong to it. |
| [Design / E2000](blueprints/Design-E2000.md) | 13 | 712 | The scenes of the story, one level each; the number is the scene's, and the [flags](../ids/flags.md) `MAP_FLAG_E...` with the same number belong to it. |
| [Design / E2100](blueprints/Design-E2100.md) | 5 | 272 | The scenes of the story, one level each; the number is the scene's, and the [flags](../ids/flags.md) `MAP_FLAG_E...` with the same number belong to it. |
| [Design / E2200](blueprints/Design-E2200.md) | 7 | 377 | The scenes of the story, one level each; the number is the scene's, and the [flags](../ids/flags.md) `MAP_FLAG_E...` with the same number belong to it. |
| [Design / E2300](blueprints/Design-E2300.md) | 4 | 211 | The scenes of the story, one level each; the number is the scene's, and the [flags](../ids/flags.md) `MAP_FLAG_E...` with the same number belong to it. |
| [Design / E2400](blueprints/Design-E2400.md) | 1 | 56 | The scenes of the story, one level each; the number is the scene's, and the [flags](../ids/flags.md) `MAP_FLAG_E...` with the same number belong to it. |
| [Design / E2500](blueprints/Design-E2500.md) | 3 | 156 | The scenes of the story, one level each; the number is the scene's, and the [flags](../ids/flags.md) `MAP_FLAG_E...` with the same number belong to it. |
| [Design / E2600](blueprints/Design-E2600.md) | 9 | 480 | The scenes of the story, one level each; the number is the scene's, and the [flags](../ids/flags.md) `MAP_FLAG_E...` with the same number belong to it. |
| [Design / E2700](blueprints/Design-E2700.md) | 15 | 798 | The scenes of the story, one level each; the number is the scene's, and the [flags](../ids/flags.md) `MAP_FLAG_E...` with the same number belong to it. |
| [Design / E2900](blueprints/Design-E2900.md) | 3 | 163 | The scenes of the story, one level each; the number is the scene's, and the [flags](../ids/flags.md) `MAP_FLAG_E...` with the same number belong to it. |
| [Design / E3000](blueprints/Design-E3000.md) | 3 | 160 | The scenes of the story, one level each; the number is the scene's, and the [flags](../ids/flags.md) `MAP_FLAG_E...` with the same number belong to it. |
| [Design / E3100](blueprints/Design-E3100.md) | 2 | 108 | The scenes of the story, one level each; the number is the scene's, and the [flags](../ids/flags.md) `MAP_FLAG_E...` with the same number belong to it. |
| [Design / E3200](blueprints/Design-E3200.md) | 2 | 106 | The scenes of the story, one level each; the number is the scene's, and the [flags](../ids/flags.md) `MAP_FLAG_E...` with the same number belong to it. |
| [Design / E3300](blueprints/Design-E3300.md) | 13 | 698 | The scenes of the story, one level each; the number is the scene's, and the [flags](../ids/flags.md) `MAP_FLAG_E...` with the same number belong to it. |
| [Design / E3400](blueprints/Design-E3400.md) | 11 | 586 | The scenes of the story, one level each; the number is the scene's, and the [flags](../ids/flags.md) `MAP_FLAG_E...` with the same number belong to it. |
| [Design / EventUnite2](blueprints/Design-EventUnite2.md) | 1 | 66 | The scenes of the story, one level each; the number is the scene's, and the [flags](../ids/flags.md) `MAP_FLAG_E...` with the same number belong to it. |
| [Event / Common](blueprints/Event-Common.md) | 25 | 331 | What runs the story's scenes. |
| [Event / Mob](blueprints/Event-Mob.md) | 1 | 4 |  |
| [Event / Script](blueprints/Event-Script.md) | 616 | 3,079 | What waits on the maps: a quest's talk, a scene of the story, a tutorial. |
| [Facility / Blueprints](blueprints/Facility-Blueprints.md) | 2 | 53 | What the shop and the World of Shadows share. |
| [Facility / Shop](blueprints/Facility-Shop.md) | 3 | 10 |  |
| [Gamedata](blueprints/Gamedata.md) | 4 | 93 | What lives as long as the game runs, or as long as a map does. |
| [Level](blueprints/Level.md) | 1 | 7 |  |
| [Level / Battle](blueprints/Level-Battle.md) | 1 | 3 |  |
| [Level / Boot](blueprints/Level-Boot.md) | 1 | 1 |  |
| [Level / Camp](blueprints/Level-Camp.md) | 2 | 15 |  |
| [Level / Event](blueprints/Level-Event.md) | 16 | 37 | The levels that hold a map's scripts. |
| [Level / Map](blueprints/Level-Map.md) | 58 | 188 | Pieces of the maps with something of their own to do: mostly areas that begin a scene when a flag is set (`EventHit`). |
| [Level / Title](blueprints/Level-Title.md) | 2 | 2 |  |
| [Level / Tokyo](blueprints/Level-Tokyo.md) | 3 | 20 |  |
| [Logo](blueprints/Logo.md) | 2 | 2 |  |
| [Map](blueprints/Map.md) | 2 | 134 |  |
| [Map / Common](blueprints/Map-Common.md) | 1 | 103 |  |
| [Map / Daath](blueprints/Map-Daath.md) | 4 | 7 |  |
| [Map / Dungeon](blueprints/Map-Dungeon.md) | 15 | 72 | What moves in the dungeons. |
| [Map / Encount](blueprints/Map-Encount.md) | 41 | 668 | Where demons walk on the map, how they behave, and how a battle begins. |
| [Map / Facility](blueprints/Map-Facility.md) | 1 | 3 |  |
| [Map / FastTravel](blueprints/Map-FastTravel.md) | 2 | 6 |  |
| [Map / Fog](blueprints/Map-Fog.md) | 4 | 13 | Areas that change the fog as the player walks in. |
| [Map / Garden](blueprints/Map-Garden.md) | 22 | 286 | The Demon Haunt. |
| [Map / Gimic](blueprints/Map-Gimic.md) | 48 | 381 | What the player finds on the map. |
| [Map / Heal](blueprints/Map-Heal.md) | 2 | 6 |  |
| [Map / Hit](blueprints/Map-Hit.md) | 14 | 51 | An area of the map that does something. |
| [Map / Info](blueprints/Map-Info.md) | 4 | 26 | The small windows at the map's edge. |
| [Map / MapCreate](blueprints/Map-MapCreate.md) | 2 | 7 |  |
| [Map / Move](blueprints/Map-Move.md) | 5 | 116 | How somebody follows the player. |
| [Map / OptionBrightness](blueprints/Map-OptionBrightness.md) | 2 | 14 |  |
| [Map / Parts](blueprints/Map-Parts.md) | 16 | 52 | Pieces of the scenery that move. |
| [Map / Tokyo](blueprints/Map-Tokyo.md) | 9 | 43 | The large map of Tokyo, where the player walks as a small figure. |
| [Map / TopCamera](blueprints/Map-TopCamera.md) | 1 | 33 |  |
| [Mission](blueprints/Mission.md) | 2 | 7 |  |
| [Result](blueprints/Result.md) | 11 | 257 | The screens after a battle. |
| [Result / BPI](blueprints/Result-BPI.md) | 5 | 29 | What the result screens answer. |
| [Sound](blueprints/Sound.md) | 2 | 5 |  |
| [Sound / BGMArea](blueprints/Sound-BGMArea.md) | 1 | 2 |  |
| [Sound / ENVArea](blueprints/Sound-ENVArea.md) | 1 | 1 |  |
| [Sound / Misc](blueprints/Sound-Misc.md) | 2 | 2 |  |
| [Sound / PlacementSE](blueprints/Sound-PlacementSE.md) | 1 | 1 |  |
| [SystemMenu](blueprints/SystemMenu.md) | 5 | 23 | The save, load and options menu. |
| [SystemMenu / Actor](blueprints/SystemMenu-Actor.md) | 6 | 33 | One page each of that menu. |
| [Title](blueprints/Title.md) | 7 | 57 | From the start of the game to the title's menu. |
| [Title / ActivityStart](blueprints/Title-ActivityStart.md) | 1 | 5 |  |
| [Title / ConvertSaveData](blueprints/Title-ConvertSaveData.md) | 2 | 13 |  |
| [Title / Copyright](blueprints/Title-Copyright.md) | 3 | 13 |  |
| [UI](blueprints/UI.md) | 4 | 48 |  |
| [UI / Battle](blueprints/UI-Battle.md) | 26 | 370 | What a battle draws. |
| [UI / ButtonHelp](blueprints/UI-ButtonHelp.md) | 10 | 121 | The line that says what each button does, for controller, keyboard and mouse. |
| [UI / Camp](blueprints/UI-Camp.md) | 21 | 605 | The pages of the player's menu. |
| [UI / Common](blueprints/UI-Common.md) | 4 | 46 |  |
| [UI / CommonWindow](blueprints/UI-CommonWindow.md) | 45 | 772 | Windows the whole game shares. |
| [UI / DifficulitySelect](blueprints/UI-DifficulitySelect.md) | 2 | 29 |  |
| [UI / Facility](blueprints/UI-Facility.md) | 13 | 237 | The shop. |
| [UI / Icon](blueprints/UI-Icon.md) | 8 | 34 | Small pictures and digits that many windows use. |
| [UI / KamuiWindow](blueprints/UI-KamuiWindow.md) | 7 | 147 | The Miracles. |
| [UI / LevelBoot](blueprints/UI-LevelBoot.md) | 2 | 26 |  |
| [UI / List](blueprints/UI-List.md) | 1 | 5 |  |
| [UI / Loading](blueprints/UI-Loading.md) | 1 | 9 |  |
| [UI / LocationWin](blueprints/UI-LocationWin.md) | 2 | 18 |  |
| [UI / Map](blueprints/UI-Map.md) | 28 | 454 | What the map draws. |
| [UI / Message](blueprints/UI-Message.md) | 10 | 310 | The window people and demons speak in. |
| [UI / Mission](blueprints/UI-Mission.md) | 1 | 2 |  |
| [UI / MoonAge](blueprints/UI-MoonAge.md) | 3 | 26 |  |
| [UI / Option](blueprints/UI-Option.md) | 5 | 121 |  |
| [UI / PartyPanel](blueprints/UI-PartyPanel.md) | 23 | 1,250 | The panels with the party's faces, HP and MP. |
| [UI / SaveLoad](blueprints/UI-SaveLoad.md) | 5 | 147 |  |
| [UI / ScreenTransition](blueprints/UI-ScreenTransition.md) | 2 | 24 |  |
| [UI / SystemMenu](blueprints/UI-SystemMenu.md) | 13 | 90 | Pictures of the save, load and options menu. |
| [UI / Title](blueprints/UI-Title.md) | 2 | 20 |  |
| [UI / UIFade](blueprints/UI-UIFade.md) | 3 | 17 |  |
| [UI / Unite](blueprints/UI-Unite.md) | 5 | 22 | Pictures of a fusion. |
| [Unit / Blueprints](blueprints/Unit-Blueprints.md) | 19 | 221 | The World of Shadows. |

The makers left 1,208 functions for their tests and debug menus in the game, native and Blueprint. They are [listed](classes/_debug.md) but not explained: many do nothing in the retail game.
