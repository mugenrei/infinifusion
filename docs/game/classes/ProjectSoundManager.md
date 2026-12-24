# The music and the volumes

`/Script/Project.ProjectSoundManager`, a kind of `Object`.

Plays the music, the sounds of the surroundings and the sounds of the menus. `Get` gives the one there is.

There is one piece of music for each scene: the map, a battle, an event, the menu. The game says which scene it is in (`SetBGMScene`), and that scene's music plays; the music of the others waits where it stopped. `PlayPriorityBGM` plays something above all of them until it is stopped.

The game keeps all its music loaded, 367 pieces, so a mod can name any of them by its path: `BGM_B…` are battles, `BGM_D…` maps, `BGM_E…` events. This plays one at once; the running game then gave it as its current music:

```lua
local call = unreal.object.call
local sound = unreal.class("/Script/Project.ProjectSoundManager").Get()
call(sound, "PlayPriorityBGM", "/Game/Sound/CueSheet/BGM/BGM_B81.BGM_B81", "CrossFade", -1, false)
-- and later: call(sound, "StopPriorityBGM", "CrossFade", -1, false)
```

To change a scene's music, change it where the game sets it. This gives every battle the same piece:

```lua
unreal.class("/Script/Project.ProjectSoundManager").SetBGM.on("pre", function(call)
    if call.Scene == "Battle" then
        call.Cue = "/Game/Sound/CueSheet/BGM/BGM_B81.BGM_B81"
    end
end)
```

Which piece a battle has is in the table of the encounters; see [`smtvv.battle_bgm`](../battle_bgm.md).

| Function | What it does |
| --- | --- |
| [`BeginMapCrisisBGM`](#beginmapcrisisbgm) | Sets the music of the map while a strong enemy is near. |
| [`DecrementDefaultAttenuationRefCnt`](#decrementdefaultattenuationrefcnt) | Takes that back. |
| [`EndEncountEffect`](#endencounteffect) | Ends that. |
| [`EndMapCrisisBGM`](#endmapcrisisbgm) | Ends that. |
| [`ForceStopENV`](#forcestopenv) | Ends all sounds of the surroundings. |
| [`Get`](#get) | Gives the sound manager. |
| [`GetAttenationVolumeMultiply`](#getattenationvolumemultiply) | Gives how much the distance counts. |
| [`GetBGM`](#getbgm) | Gives the music of a scene. |
| [`GetBGMComponent`](#getbgmcomponent) | Gives the player the music plays in. |
| [`GetBGMScene`](#getbgmscene) | Tells which scene it is. |
| [`GetCurrentBGM`](#getcurrentbgm) | Gives the music that plays now. |
| [`GetCurrentMainENV`](#getcurrentmainenv) | Gives it. |
| [`GetCurrentSubENV`](#getcurrentsubenv) | Gives it. |
| [`GetDevilVoiceAssetMap`](#getdevilvoiceassetmap) | Gives the list of all demons' voices. |
| [`GetGameVolume`](#getgamevolume) | Gives that. |
| [`GetListenerLocation`](#getlistenerlocation) | Gives from where the player hears. |
| [`GetMasterVolume`](#getmastervolume) | Gives that. |
| [`GetOptionVolume`](#getoptionvolume) | Gives that. |
| [`GetOptionVolumeDefault`](#getoptionvolumedefault) | Gives what the game starts with. |
| [`GetQuestMapBGM`](#getquestmapbgm) | Gives that music. |
| [`IncrementDefaultAttenuationRefCnt`](#incrementdefaultattenuationrefcnt) | Asks for the usual fading with distance in some places of the story. Each call needs a `DecrementDefaultAttenuationRefCnt`. |
| [`InReverbArea`](#inreverbarea) | The player entered a place with an echo. |
| [`IsPlayingMapCrisisBGM`](#isplayingmapcrisisbgm) | Tells whether it is set. |
| [`IsPlayingPriorityBGM`](#isplayingprioritybgm) | Tells whether such a music plays. |
| [`IsPlayingPriorityENV`](#isplayingpriorityenv) | Tells whether such a sound plays. |
| [`OnBeginPlay`](#onbeginplay) | The map's sounds begin. |
| [`OnEndPlay`](#onendplay) | The map's sounds end. |
| [`OutReverbArea`](#outreverbarea) | The player left it. |
| [`PauseBGM`](#pausebgm) | Holds the music. |
| [`PauseENV`](#pauseenv) | Holds the sounds of the surroundings. |
| [`PlayerPawnOperational`](#playerpawnoperational) | The player can walk again: goes to the map's scene. |
| [`PlayPriorityBGM`](#playprioritybgm) | Plays a music above all scenes until `StopPriorityBGM`. |
| [`PlayPriorityENV`](#playpriorityenv) | Plays a sound of the surroundings above the others. |
| [`PlaySystemSE`](#playsystemse) | Plays a sound of the menus. |
| [`PreTerminateBattleScene`](#preterminatebattlescene) | Tells the battle's sounds that the battle ends. |
| [`PrintSoundVerbose`](#printsoundverbose) | A help for the makers; it does nothing in the retail game. |
| [`ResetBGMSelectorLabel`](#resetbgmselectorlabel) | Puts that back. |
| [`ResetGameVolume`](#resetgamevolume) | Puts all groups back. |
| [`ResetPerGame`](#resetpergame) | Puts everything back when the player goes to the title. |
| [`ResumeBGM`](#resumebgm) | Lets it go on. |
| [`ResumeENV`](#resumeenv) | Lets them go on. |
| [`SetBattleSub2Mute`](#setbattlesub2mute) | Mutes the second extra part of a battle's music. |
| [`SetBattleSub3Mute`](#setbattlesub3mute) | Mutes the third extra part, for the Magatsuhi of the enemy. |
| [`SetBattleSubMute`](#setbattlesubmute) | Mutes the part of a battle's music that belongs to the player's turn. It works in the battle's scene only. |
| [`SetBGM`](#setbgm) | Sets the music of a scene and goes to that scene. |
| [`SetBGMRequestPosition`](#setbgmrequestposition) | Sets where the next music begins. |
| [`SetBGMScene`](#setbgmscene) | Goes to a scene; its music goes on. In the Demon Haunt, asking for `"Map"` gives `"Garden"`. |
| [`SetBGMSelectorLabel`](#setbgmselectorlabel) | Changes how a scene's music sounds, for pieces with several forms, such as with and without fog. |
| [`SetCoasterBGM`](#setcoasterbgm) | Sets the music while the player rides a rail. |
| [`SetFieldBGMVolume`](#setfieldbgmvolume) | Fades the map's music to a volume. |
| [`SetGameVolume`](#setgamevolume) | Sets how loud a group is, on top of the player's own setting. |
| [`SetGardenMode`](#setgardenmode) | The Demon Haunt begins or ends: its music, and the other sounds at a quarter. |
| [`SetListenerActor`](#setlisteneractor) | Sets from where the player hears. |
| [`SetMainENV`](#setmainenv) | Sets the sound of the surroundings. |
| [`SetMapTopCameraMode`](#setmaptopcameramode) | The view from above begins or ends. |
| [`SetMasterVolume`](#setmastervolume) | Sets how loud everything is. |
| [`SetOffCategoryAisac`](#setoffcategoryaisac) | Turns it off. |
| [`SetOnCategoryAisac`](#setoncategoryaisac) | Turns on an effect for a group of sounds, such as the dull sound while time stands still. |
| [`SetOptionVolume`](#setoptionvolume) | Sets how loud a group is, as the player's setting. It does not change the option itself. |
| [`SetQuestMapBGM`](#setquestmapbgm) | Sets a music for the map while a quest runs. Nothing takes it away. |
| [`SetSubENV`](#setsubenv) | Sets the second sound of the surroundings, for a part of a map. |
| [`SetSubENVRate`](#setsubenvrate) | Sets how loud the second one is. |
| [`SetVoiceStop_BattleSub1`](#setvoicestop_battlesub1) | Keeps the voices of the battle's first extra part silent. |
| [`StartEncountEffect`](#startencounteffect) | Turns the map's sound away when a battle begins. |
| [`StopAllSkillSE`](#stopallskillse) | Stops every sound of skills. |
| [`StopBattleSubSound`](#stopbattlesubsound) | Stops the second row of a battle's sounds. |
| [`StopBGM`](#stopbgm) | Stops the music of a scene and forgets it. |
| [`StopCategory`](#stopcategory) | Stops every sound of a group. |
| [`StopPriorityBGM`](#stopprioritybgm) | Goes back to the scene's music. |
| [`StopPriorityENV`](#stoppriorityenv) | Ends that. |

### BeginMapCrisisBGM

Sets the music of the map while a strong enemy is near.

```lua
BeginMapCrisisBGM(InCue: SoundAtomCue)
```

| Takes | Type | |
| --- | --- | --- |
| `InCue` | SoundAtomCue | the music |

**Called by** 1 function of the game's Blueprints, in `MapCommonCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### DecrementDefaultAttenuationRefCnt

Takes that back.

```lua
DecrementDefaultAttenuationRefCnt()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### EndEncountEffect

Ends that.

```lua
EndEncountEffect()
```

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*Read in its code. From the game's own Blueprints that use it.*

### EndMapCrisisBGM

Ends that.

```lua
EndMapCrisisBGM()
```

**Called by** 1 function of the game's Blueprints, in `MapCommonCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### ForceStopENV

Ends all sounds of the surroundings.

```lua
ForceStopENV(FadeTime: number)
```

| Takes | Type | |
| --- | --- | --- |
| `FadeTime` | number | seconds it takes |

**Called by** 1 function of the game's Blueprints, in `MEC_Ryuketsu`.

*Read in its code. From the game's own Blueprints that use it.*

### Get

Gives the sound manager.

```lua
Get() -> ProjectSoundManager
```

**Gives** ProjectSoundManager

**Called by** 764 functions of the game's Blueprints, among them `BattleEventBase`, `EB0210_MODECHANGE_1`, `EB_GameOver`, `BeginRenzokuEncount`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetAttenationVolumeMultiply

Gives how much the distance counts.

```lua
GetAttenationVolumeMultiply() -> number
```

**Gives** number

**Called by** no Blueprint of the game.

*Read in its code.*

### GetBGM

Gives the music of a scene.

```lua
GetBGM(Scene: EBgmScene) -> SoundAtomCue
```

| Takes | Type | |
| --- | --- | --- |
| `Scene` | [EBgmScene](../enums.md#ebgmscene) | the scene |

**Gives** SoundAtomCue

**Called by** 28 functions of the game's Blueprints, among them `BP_EventBase`, `BP_EventMissionBaseCommon`, `MM_M064_E2516`, `EM_M061_TutorialNavi02`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetBGMComponent

Gives the player the music plays in.

```lua
GetBGMComponent() -> AtomComponent
```

**Gives** AtomComponent

**Called by** 1 function of the game's Blueprints, in `BP_EventBase`.

*Read in its code. From the game's own Blueprints that use it.*

### GetBGMScene

Tells which scene it is.

```lua
GetBGMScene() -> EBgmScene
```

**Gives** [EBgmScene](../enums.md#ebgmscene)

**Called by** 29 functions of the game's Blueprints, among them `BattleSoundManager`, `CharaBase`, `PlayerBase`, `BP_DebugResultSpawner`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetCurrentBGM

Gives the music that plays now.

```lua
GetCurrentBGM() -> SoundAtomCue
```

**Gives** SoundAtomCue

**Called by** 13 functions of the game's Blueprints, among them `BPL_BattleBGM`, `BattleSoundManager`, `BP_CampCotrol_2`, `BP_EventBase`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetCurrentMainENV

Gives it.

```lua
GetCurrentMainENV() -> SoundAtomCue
```

**Gives** SoundAtomCue

**Called by** no Blueprint of the game.

*Read in its code.*

### GetCurrentSubENV

Gives it.

```lua
GetCurrentSubENV() -> SoundAtomCue
```

**Gives** SoundAtomCue

**Called by** no Blueprint of the game.

*Read in its code.*

### GetDevilVoiceAssetMap

Gives the list of all demons' voices.

```lua
GetDevilVoiceAssetMap() -> DevilVoiceAssetMap
```

**Gives** DevilVoiceAssetMap

**Called by** 3 functions of the game's Blueprints, in `WBP_DevilVoiceTest`.

*Read in its code. From the game's own Blueprints that use it.*

### GetGameVolume

Gives that.

```lua
GetGameVolume(category: EGameVolumeCategory) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `category` | [EGameVolumeCategory](../enums.md#egamevolumecategory) | the group |

**Gives** number

**Called by** 8 functions of the game's Blueprints, among them `BattleEventBase`, `EscapeFailed`, `BattleCharAction`, `BattleCommand`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetListenerLocation

Gives from where the player hears.

```lua
GetListenerLocation() -> Vector
```

**Gives** [Vector](../engine/values.md#vector)

**Called by** 1 function of the game's Blueprints, in `BPC_ResidentSound`.

*Read in its code. From the game's own Blueprints that use it.*

### GetMasterVolume

Gives that.

```lua
GetMasterVolume() -> number
```

**Gives** number

**Called by** 1 function of the game's Blueprints, in `WB_Option_GamePlay`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetOptionVolume

Gives that.

```lua
GetOptionVolume(category: EOptionVolumeCategory) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `category` | [EOptionVolumeCategory](../enums.md#eoptionvolumecategory) | the group |

**Gives** number

**Called by** 7 functions of the game's Blueprints, in `EB_GameOver`, `BP_MovieCtrl`, `BP_TitleMovieCtrl2`, `WB_Option_GamePlay`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetOptionVolumeDefault

Gives what the game starts with.

```lua
GetOptionVolumeDefault(category: EOptionVolumeCategory) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `category` | [EOptionVolumeCategory](../enums.md#eoptionvolumecategory) | the group |

**Gives** number

**Called by** 1 function of the game's Blueprints, in `Lv_LevelBoot`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetQuestMapBGM

Gives that music.

```lua
GetQuestMapBGM() -> SoundAtomCue
```

**Gives** SoundAtomCue

**Called by** 2 functions of the game's Blueprints, in `BP_EventBase`, `BP_EventMissionBaseCommon`.

*Read in its code. From the game's own Blueprints that use it.*

### IncrementDefaultAttenuationRefCnt

Asks for the usual fading with distance in some places of the story. Each call needs a `DecrementDefaultAttenuationRefCnt`.

```lua
IncrementDefaultAttenuationRefCnt()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### InReverbArea

The player entered a place with an echo.

```lua
InReverbArea(ReverbType: EReverbType, Priority: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `ReverbType` | [EReverbType](../enums.md#ereverbtype) | how strong |
| `Priority` | integer | which one counts where two overlap |

**Called by** 1 function of the game's Blueprints, in `BP_ReverbArea`.

*Read in its code. From the game's own Blueprints that use it.*

### IsPlayingMapCrisisBGM

Tells whether it is set.

```lua
IsPlayingMapCrisisBGM() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### IsPlayingPriorityBGM

Tells whether such a music plays.

```lua
IsPlayingPriorityBGM() -> boolean
```

**Gives** boolean

**Called by** 5 functions of the game's Blueprints, among them `EB_GameOver`, `BP_EventMissionBaseCommon`, `EncountActor_New`, `BP_GardenTalk`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### IsPlayingPriorityENV

Tells whether such a sound plays.

```lua
IsPlayingPriorityENV() -> boolean
```

**Gives** boolean

**Called by** 13 functions of the game's Blueprints, among them `BP_EventMissionBaseCommon`, `BP_EventScript`, `MM_M115_E2405_Direct`, `LV_E0361`.

*From the game's own Blueprints that use it.*

### OnBeginPlay

The map's sounds begin.

```lua
OnBeginPlay()
```

**Called by** 1 function of the game's Blueprints, in `BPC_MapSoundSelector`.

*Read in its code. From the game's own Blueprints that use it.*

### OnEndPlay

The map's sounds end.

```lua
OnEndPlay()
```

**Called by** 1 function of the game's Blueprints, in `BPC_MapSoundSelector`.

*Read in its code. From the game's own Blueprints that use it.*

### OutReverbArea

The player left it.

```lua
OutReverbArea(ReverbType: EReverbType, Priority: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `ReverbType` | [EReverbType](../enums.md#ereverbtype) | how strong |
| `Priority` | integer | which one counts where two overlap |

**Called by** 1 function of the game's Blueprints, in `BP_ReverbArea`.

*Read in its code. From the game's own Blueprints that use it.*

### PauseBGM

Holds the music.

```lua
PauseBGM()
```

**Called by** 1 function of the game's Blueprints, in `BP_EventBase`.

*Read in its code. From the game's own Blueprints that use it.*

### PauseENV

Holds the sounds of the surroundings.

```lua
PauseENV()
```

**Called by** 1 function of the game's Blueprints, in `BP_EventBase`.

*Read in its code. From the game's own Blueprints that use it.*

### PlayerPawnOperational

The player can walk again: goes to the map's scene.

```lua
PlayerPawnOperational()
```

**Called by** 1 function of the game's Blueprints, in `PlayerBase`.

*Read in its code. From the game's own Blueprints that use it.*

### PlayPriorityBGM

Plays a music above all scenes until `StopPriorityBGM`.

```lua
PlayPriorityBGM(Cue: SoundAtomCue, FadeType: EFadeType, FadeTime: number, bForceReplay: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `Cue` | SoundAtomCue | the music |
| `FadeType` | [EFadeType](../enums.md#efadetype) | how the change sounds |
| `FadeTime` | number | seconds it takes; -1 for the usual time |
| `bForceReplay` | boolean | true to begin again if it plays already |

**Called by** 32 functions of the game's Blueprints, among them `BP_EventBase`, `BP_EventStaff`, `BP_EventScript`, `MM_M060_EM2480`.

*From the game's own Blueprints that use it. Seen in the running game.*

### PlayPriorityENV

Plays a sound of the surroundings above the others.

```lua
PlayPriorityENV(Cue: SoundAtomCue, FadeTime: number, bForceReplay: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `Cue` | SoundAtomCue | the sound |
| `FadeTime` | number | seconds it takes; -1 for the usual time |
| `bForceReplay` | boolean | true to begin again if it plays already |

**Called by** 21 functions of the game's Blueprints, among them `BP_EventBase`, `MM_M062_E2326_Direct`, `MM_M061_E0251_hit`, `BP_law_stopgateA`.

*Read in its code. From the game's own Blueprints that use it.*

### PlaySystemSE

Plays a sound of the menus.

```lua
PlaySystemSE(SE: ESystemSE)
```

| Takes | Type | |
| --- | --- | --- |
| `SE` | [ESystemSE](../enums.md#esystemse) | which, such as `"Decide"` |

**Called by** 448 functions of the game's Blueprints, among them `BattleCommand`, `BattleSoundManager`, `BP_TalkCtrl`, `BP_StatusUICtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### PreTerminateBattleScene

Tells the battle's sounds that the battle ends.

```lua
PreTerminateBattleScene()
```

**Called by** 1 function of the game's Blueprints, in `EncountActor_New`.

*Read in its code. From the game's own Blueprints that use it.*

### PrintSoundVerbose

A help for the makers; it does nothing in the retail game.

```lua
PrintSoundVerbose(inString: string, bVeryVerbose: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `inString` | string | the text |
| `bVeryVerbose` | boolean | true for the long form |

**Called by** 1 function of the game's Blueprints, in `BP_BGMArea`.

*Read in its code.*

### ResetBGMSelectorLabel

Puts that back.

```lua
ResetBGMSelectorLabel(Scene: EBgmScene)
```

| Takes | Type | |
| --- | --- | --- |
| `Scene` | [EBgmScene](../enums.md#ebgmscene) | the scene |

**Called by** 3 functions of the game's Blueprints, in `BP_law_movegateA`, `BP_law_stopgateA`.

*Read in its code. From the game's own Blueprints that use it.*

### ResetGameVolume

Puts all groups back.

```lua
ResetGameVolume(bImmediately: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `bImmediately` | boolean | true for at once |

**Called by** 2 functions of the game's Blueprints, in `BP_EventBase`, `MM_M082_E3030_Direct`.

*From the game's own Blueprints that use it.*

### ResetPerGame

Puts everything back when the player goes to the title.

```lua
ResetPerGame()
```

**Called by** 2 functions of the game's Blueprints, in `BP_LevelBoot_BackCall`, `MapCommonCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### ResumeBGM

Lets it go on.

```lua
ResumeBGM()
```

**Called by** 1 function of the game's Blueprints, in `BP_EventBase`.

*From the game's own Blueprints that use it.*

### ResumeENV

Lets them go on.

```lua
ResumeENV()
```

**Called by** 1 function of the game's Blueprints, in `BP_EventBase`.

*From the game's own Blueprints that use it.*

### SetBattleSub2Mute

Mutes the second extra part of a battle's music.

```lua
SetBattleSub2Mute(bMute: boolean, bFade: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `bMute` | boolean | true to mute it |
| `bFade` | boolean | true to fade |

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*Read in its code. From the game's own Blueprints that use it.*

### SetBattleSub3Mute

Mutes the third extra part, for the Magatsuhi of the enemy.

```lua
SetBattleSub3Mute(bMute: boolean, bFade: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `bMute` | boolean | true to mute it |
| `bFade` | boolean | true to fade |

**Called by** 3 functions of the game's Blueprints, in `OOMAGATOKI`, `sk_999`, `BattleMain`.

*Read in its code. From the game's own Blueprints that use it.*

### SetBattleSubMute

Mutes the part of a battle's music that belongs to the player's turn. It works in the battle's scene only.

```lua
SetBattleSubMute(bMute: boolean, bFade: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `bMute` | boolean | true to mute it |
| `bFade` | boolean | true to fade |

**Called by** 5 functions of the game's Blueprints, in `BattleMain`, `EncountActor_New`.

*Read in its code. From the game's own Blueprints that use it.*

### SetBGM

Sets the music of a scene and goes to that scene.

```lua
SetBGM(Scene: EBgmScene, Cue: SoundAtomCue, FadeType: EFadeType, bForceReplay: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `Scene` | [EBgmScene](../enums.md#ebgmscene) | the scene |
| `Cue` | SoundAtomCue | the music |
| `FadeType` | [EFadeType](../enums.md#efadetype) | how the change sounds |
| `bForceReplay` | boolean | true to begin again if it plays already |

**Called by** 352 functions of the game's Blueprints, among them `EB0210_MODECHANGE_1`, `BattleSoundManager`, `BP_TalkCtrl`, `BP_CampCotrol_2`.

*From the game's own Blueprints that use it.*

### SetBGMRequestPosition

Sets where the next music begins.

```lua
SetBGMRequestPosition(InStartPositionSeconds: number)
```

| Takes | Type | |
| --- | --- | --- |
| `InStartPositionSeconds` | number | seconds from its start |

**Called by** 1 function of the game's Blueprints, in `MM_M064_EM2552`.

*Read in its code. From the game's own Blueprints that use it.*

### SetBGMScene

Goes to a scene; its music goes on. In the Demon Haunt, asking for `"Map"` gives `"Garden"`.

```lua
SetBGMScene(Scene: EBgmScene, FadeType: EFadeType, bForceReplay: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `Scene` | [EBgmScene](../enums.md#ebgmscene) | the scene |
| `FadeType` | [EFadeType](../enums.md#efadetype) | how the change sounds |
| `bForceReplay` | boolean | true to begin again if it plays already |

**Called by** 357 functions of the game's Blueprints, among them `BattleEventSystem`, `BattleSoundManager`, `BP_TalkCtrl`, `BP_CampCotrol_2`.

*Read in its code. From the game's own Blueprints that use it.*

### SetBGMSelectorLabel

Changes how a scene's music sounds, for pieces with several forms, such as with and without fog.

```lua
SetBGMSelectorLabel(Scene: EBgmScene, Selector: string, Label: string)
```

| Takes | Type | |
| --- | --- | --- |
| `Scene` | [EBgmScene](../enums.md#ebgmscene) | the scene |
| `Selector` | string | what is chosen, such as `"BGM_Daath3_Fog"` |
| `Label` | string | the form, such as `"fog"` or `"normal"` |

**Called by** 4 functions of the game's Blueprints, in `BP_law_movegateA`, `BP_law_stopgateA`, `BP_m063_SoundFogArea`, `BP_m064_SoundTochoArea`.

*Read in its code. From the game's own Blueprints that use it.*

### SetCoasterBGM

Sets the music while the player rides a rail.

```lua
SetCoasterBGM(Cue: SoundAtomCue)
```

| Takes | Type | |
| --- | --- | --- |
| `Cue` | SoundAtomCue | the music; nothing ends it |

**Called by** 1 function of the game's Blueprints, in `BP_CoasterSpline`.

*Read in its code. From the game's own Blueprints that use it.*

### SetFieldBGMVolume

Fades the map's music to a volume.

```lua
SetFieldBGMVolume(Volume: number, FadeTime: number)
```

| Takes | Type | |
| --- | --- | --- |
| `Volume` | number | 0 to 1 |
| `FadeTime` | number | seconds it takes |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetGameVolume

Sets how loud a group is, on top of the player's own setting.

```lua
SetGameVolume(category: EGameVolumeCategory, Volume: number, FadeValuePerSecond: number)
```

| Takes | Type | |
| --- | --- | --- |
| `category` | [EGameVolumeCategory](../enums.md#egamevolumecategory) | the group |
| `Volume` | number | 0 to 1 |
| `FadeValuePerSecond` | number | how much it changes in a second; 0 for at once |

**Called by** 18 functions of the game's Blueprints, among them `BattleEventBase`, `EscapeFailed`, `BattleCharAction`, `BattleCommand`.

*Read in its code. From the game's own Blueprints that use it.*

### SetGardenMode

The Demon Haunt begins or ends: its music, and the other sounds at a quarter.

```lua
SetGardenMode(bin: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `bin` | boolean | true for begins |

**Called by** 1 function of the game's Blueprints, in `MapCommonCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetListenerActor

Sets from where the player hears.

```lua
SetListenerActor(InListenerActor: Actor)
```

| Takes | Type | |
| --- | --- | --- |
| `InListenerActor` | Actor | the actor |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetMainENV

Sets the sound of the surroundings.

```lua
SetMainENV(Cue: SoundAtomCue)
```

| Takes | Type | |
| --- | --- | --- |
| `Cue` | SoundAtomCue | the sound |

**Called by** 2 functions of the game's Blueprints, in `BPC_MapSoundSelector`.

*From the game's own Blueprints that use it.*

### SetMapTopCameraMode

The view from above begins or ends.

```lua
SetMapTopCameraMode(bin: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `bin` | boolean | true for begins |

**Called by** 2 functions of the game's Blueprints, in `BP_MapTopCamera`.

*Read in its code. From the game's own Blueprints that use it.*

### SetMasterVolume

Sets how loud everything is.

```lua
SetMasterVolume(Volume: number)
```

| Takes | Type | |
| --- | --- | --- |
| `Volume` | number | 0 to 1 |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetOffCategoryAisac

Turns it off.

```lua
SetOffCategoryAisac(InCategory: name, InAisac: name, bIgnoreWarning: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `InCategory` | name | the group |
| `InAisac` | name | the effect's name in the sound data |
| `bIgnoreWarning` | boolean | not needed: true to say nothing if it was not on |

**Called by** 2 functions of the game's Blueprints, in `MapDaathEnemyBase`, `BP_DG_ToMove`.

*Read in its code. From the game's own Blueprints that use it.*

### SetOnCategoryAisac

Turns on an effect for a group of sounds, such as the dull sound while time stands still.

```lua
SetOnCategoryAisac(InCategory: name, InAisac: name)
```

| Takes | Type | |
| --- | --- | --- |
| `InCategory` | name | the group |
| `InAisac` | name | the effect's name in the sound data |

**Called by** 2 functions of the game's Blueprints, in `MapDaathEnemyBase`, `BP_DG_ToStop`.

*Read in its code. From the game's own Blueprints that use it.*

### SetOptionVolume

Sets how loud a group is, as the player's setting. It does not change the option itself.

```lua
SetOptionVolume(category: EOptionVolumeCategory, Volume: number)
```

| Takes | Type | |
| --- | --- | --- |
| `category` | [EOptionVolumeCategory](../enums.md#eoptionvolumecategory) | the group |
| `Volume` | number | 0 to 1 |

**Called by** 1 function of the game's Blueprints, in `Lv_LevelBoot`.

*Read in its code. From the game's own Blueprints that use it.*

### SetQuestMapBGM

Sets a music for the map while a quest runs. Nothing takes it away.

```lua
SetQuestMapBGM(Cue: SoundAtomCue)
```

| Takes | Type | |
| --- | --- | --- |
| `Cue` | SoundAtomCue | the music |

**Called by** 3 functions of the game's Blueprints, in `MM_M050_EM2410`, `MM_M050_EM2410_Return`, `ProjectGameMode`.

*Read in its code. From the game's own Blueprints that use it.*

### SetSubENV

Sets the second sound of the surroundings, for a part of a map.

```lua
SetSubENV(Cue: SoundAtomCue)
```

| Takes | Type | |
| --- | --- | --- |
| `Cue` | SoundAtomCue | the sound |

**Called by** 2 functions of the game's Blueprints, in `BPC_MapSoundSelector`, `BP_ENVArea`.

*From the game's own Blueprints that use it.*

### SetSubENVRate

Sets how loud the second one is.

```lua
SetSubENVRate(InRate: number)
```

| Takes | Type | |
| --- | --- | --- |
| `InRate` | number | 0 to 1 |

**Called by** 2 functions of the game's Blueprints, in `BPC_MapSoundSelector`, `BP_ENVArea`.

*Read in its code. From the game's own Blueprints that use it.*

### SetVoiceStop_BattleSub1

Keeps the voices of the battle's first extra part silent.

```lua
SetVoiceStop_BattleSub1(bStop: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `bStop` | boolean | true for silent |

**Called by** 12 functions of the game's Blueprints, among them `BeginRenzokuEncount`, `CallReinforcement`, `EnemyOOMAGATOKI`, `OOMAGATOKI`.

*Read in its code. From the game's own Blueprints that use it.*

### StartEncountEffect

Turns the map's sound away when a battle begins.

```lua
StartEncountEffect()
```

**Called by** 1 function of the game's Blueprints, in `BP_EncountSceneMainCtrl`.

*From the game's own Blueprints that use it.*

### StopAllSkillSE

Stops every sound of skills.

```lua
StopAllSkillSE()
```

**Called by** 4 functions of the game's Blueprints, in `EnemyOOMAGATOKI`, `BattleMain`, `BattleSoundManager`.

*Read in its code. From the game's own Blueprints that use it.*

### StopBattleSubSound

Stops the second row of a battle's sounds.

```lua
StopBattleSubSound()
```

**Called by** 1 function of the game's Blueprints, in `BattleCharAction`.

*Read in its code. From the game's own Blueprints that use it.*

### StopBGM

Stops the music of a scene and forgets it.

```lua
StopBGM(Scene: EBgmScene, FadeType: EFadeoutType)
```

| Takes | Type | |
| --- | --- | --- |
| `Scene` | [EBgmScene](../enums.md#ebgmscene) | the scene |
| `FadeType` | [EFadeoutType](../enums.md#efadeouttype) | `"Middle"` or `"Long"` |

**Called by** 2 functions of the game's Blueprints, in `EB_GameOver`, `WBP_BGMTest`.

*Read in its code. From the game's own Blueprints that use it.*

### StopCategory

Stops every sound of a group.

```lua
StopCategory(InCategory: EGameVolumeCategory)
```

| Takes | Type | |
| --- | --- | --- |
| `InCategory` | [EGameVolumeCategory](../enums.md#egamevolumecategory) | the group |

**Called by** 1 function of the game's Blueprints, in `BP_EventBase`.

*Read in its code. From the game's own Blueprints that use it.*

### StopPriorityBGM

Goes back to the scene's music.

```lua
StopPriorityBGM(FadeType: EFadeType, FadeTime: number, bForceReplay: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `FadeType` | [EFadeType](../enums.md#efadetype) | how the change sounds |
| `FadeTime` | number | seconds it takes; -1 for the usual time |
| `bForceReplay` | boolean | true to begin the scene's music from the start |

**Called by** 35 functions of the game's Blueprints, among them `EB_GameOver`, `BP_EventBase`, `BP_EventMissionBaseCommon`, `BP_EventScript`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### StopPriorityENV

Ends that.

```lua
StopPriorityENV(FadeTime: number)
```

| Takes | Type | |
| --- | --- | --- |
| `FadeTime` | number | seconds it takes; -1 for the usual time |

**Called by** 23 functions of the game's Blueprints, among them `BP_EventBase`, `BP_EventMissionBaseCommon`, `BP_EventScript`, `MM_M115_E2405_Direct`.

*From the game's own Blueprints that use it.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `CursorSE` | SoundAtomCue | the sounds of the menus. Another sound here changes it everywhere |  |
| `DecideSE` | SoundAtomCue | the sounds of the menus. Another sound here changes it everywhere |  |
| `CancelSE` | SoundAtomCue | the sounds of the menus. Another sound here changes it everywhere |  |
| `ErrorSE` | SoundAtomCue | the sounds of the menus. Another sound here changes it everywhere |  |
| `ActionWindowOpenSE` | SoundAtomCue | the sounds of the menus. Another sound here changes it everywhere |  |
| `ActionWindowCloseSE` | SoundAtomCue | the sounds of the menus. Another sound here changes it everywhere |  |
| `ActionWindowDecideSE` | SoundAtomCue | the sounds of the menus. Another sound here changes it everywhere |  |
| `MessageSkipSE` | SoundAtomCue | the sounds of the menus. Another sound here changes it everywhere |  |
| `BattleCursorSE` | SoundAtomCue | the sounds of the menus. Another sound here changes it everywhere |  |
| `BattleCursor2SE` | SoundAtomCue | the sounds of the menus. Another sound here changes it everywhere |  |
| `BattleDecideSE` | SoundAtomCue | the sounds of the menus. Another sound here changes it everywhere |  |
| `BattleDecide2SE` | SoundAtomCue | the sounds of the menus. Another sound here changes it everywhere |  |
| `BattleCancelSE` | SoundAtomCue | the sounds of the menus. Another sound here changes it everywhere |  |
| `CursorSEComp` | AtomComponent | what plays them |  |
| `DecideSEComp` | AtomComponent | what plays them |  |
| `CancelSEComp` | AtomComponent | what plays them |  |
| `ErrorSEComp` | AtomComponent | what plays them |  |
| `ActionWindowOpenComp` | AtomComponent | what plays them |  |
| `ActionWindowCloseComp` | AtomComponent | what plays them |  |
| `ActionWindowDecideComp` | AtomComponent | what plays them |  |
| `MessageSkipComp` | AtomComponent | what plays them |  |
| `BattleCursorSEComp` | AtomComponent | what plays them |  |
| `BattleCursor2SEComp` | AtomComponent | what plays them |  |
| `BattleDecideSEComp` | AtomComponent | what plays them |  |
| `BattleDecide2SEComp` | AtomComponent | what plays them |  |
| `BattleCancelSEComp` | AtomComponent | what plays them |  |
| `DevilVoiceAssetMap` | class of DevilVoiceAssetMap | the class with the voices of the demons |  |
| `OnBGMSceneChanged` | function | called when another kind of music begins |  |
| `CurrentBGM` | SoundAtomCue | the music that plays |  |
| `NextBGM` | SoundAtomCue | the music that waits for it to fade |  |
| `SceneBGMMap` | map of [EBgmScene](../enums.md#ebgmscene) to SoundAtomCue | the music of each scene: the map, a battle, an event, the menu |  |
| `BGMRequest` | [BGMRequest](../structs.md#bgmrequest) | how the music was asked to change |  |
| `MapCrisisBGM` | SoundAtomCue | music that takes the place of the map's: in danger, in a quest, on a Magatsu Rail |  |
| `QuestMapBGM` | SoundAtomCue | music that takes the place of the map's: in danger, in a quest, on a Magatsu Rail |  |
| `CoasterBGM` | SoundAtomCue | music that takes the place of the map's: in danger, in a quest, on a Magatsu Rail |  |
| `CurrentMainENV` | SoundAtomCue | the sounds of the surroundings that play |  |
| `CurrentSubENV` | SoundAtomCue | the sounds of the surroundings that play |  |
| `NotPriorityMainENV` | SoundAtomCue | those that come back when something above them ends |  |
| `NotPrioritySubENV` | SoundAtomCue | those that come back when something above them ends |  |
| `MapUniqueFuncCounter` | integer | how many places with a sound of their own the player is in, on some maps | `BP_m063_SoundFogArea`, `BP_m064_SoundTochoArea` |
| `ListenerActor` | Actor | from where the player hears |  |
