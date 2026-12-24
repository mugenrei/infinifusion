# Blueprints: Event / Script

What waits on the maps: a quest's talk, a scene of the story, a tutorial. Each is one class. `MM` and `EM` are the makers' words for main mission and event mission, `M061` is [the map](../../ids/maps.md); the number after `EM` is **not** the quest's: that is given below where the class holds one (`MissionDataId`), and as *belongs to* where it shares its texts with one that does. *Texts* are the message files it takes its lines from, *battle* is the number for [`GetEncountData`](../encount_data.md#getencountdata).

How to call or watch them is under [the game's classes](../classes.md).

### BPI_EventScript_C

Answered by `BP_EventKeyFree`, `BP_EventMissionBase`, `BP_EventMissionBase_Direct`, `BP_EventMissionBase_HitAction`, `BP_EventMissionBase_Hit`, `BP_EventScriptArea`, `BP_EventScriptBase`, `BP_EventScriptFade`, `BP_GardenEventMissionBase`, `MM_M201_EM2040`, `MapDaathEnemyBase_AnimBP`.

`/Game/Blueprints/Event/Script/BPI_EventScript.BPI_EventScript_C`, a kind of `Interface`.

```lua
CheckActive()
DestroyKeyFree()
CallDeactivate()
SpawnReflesh() -> NoUse: boolean
PlayDeadMotion(Active: boolean)
BI_FadeInBlack(Time: number) -> ret: boolean
BI_FadeOutBlack(Time: number) -> ret: boolean
BI_FadeInWhite(Time: number) -> ret: boolean
BI_FadeOutWhite(Time: number) -> ret: boolean
BI_DeleteScript() -> NoUse: boolean
BI_SpawnScript() -> NoUse: boolean
BI_CheckActiveArea() -> IsActive: boolean
ForceSpawnScript() -> NoUse: boolean
BI_SetInvalidWindow(Invalid: boolean) -> NoUse: boolean
BI_ChangeMaterialAlice()
BI_RecalcOverlap()
```

### BP_EventAreaActor_C

What all of them have in common: beginning and ending, the fades, an icon on the map.

`/Game/Blueprints/Event/Script/BP_EventAreaActor.BP_EventAreaActor_C`, a kind of `Actor`.

```lua
DeactivateBase()
ActivateBase()
StartMapEvent(PlayerVisible: boolean, NoStopPrioBGM: boolean, PlayerCameraEnable: boolean, NoStopQuestBGM: boolean) -> Dummy: boolean
EndMapEvent() -> Dummy: boolean
FadeOutMapEvent() -> Delay: number
FadeInMapEvent() -> Delay: number
Add3DIconToStaticPOI(POIType: E_MINIMAP_POI_TYPE, DataId: integer, AreaId: integer, Owner: Actor)
Delete3DIconFromStaticPOI()
HandShakeStart(ShakeClass: class of MatineeCameraShake, ShakeScale: number)
HandShakeStop(bImmediately: boolean)
HandShakeStartEx(ShakeScale: number)
SetEndMapEventParam() -> Dummy: boolean
AddTokyoLargeMapIconTalk(ActorLocation: Vector, InactiveFlag: name)
DeleteTokyoLargeMapIcon()
EndMapEventAfterBattle() -> Dummy: boolean
AddTokyoLargeMapIconMission(ActorLocation: Vector, MissionId: integer)
```

### BP_EventCameraBlend_C

Leads the camera from one place to another while somebody talks.

`/Game/Blueprints/Event/Script/BP_EventCameraBlend.BP_EventCameraBlend_C`, a kind of `Actor`.

```lua
SetCameraBlend(NewViewTarget: Actor, BlendTime: number, BlendFunc: EViewTargetBlendFunction, BlendExp: number, CheckPrevBlend: boolean)
SetCameraChange(NewViewTarget: Actor)
```

### BP_EventLipSync_C

Moves a mouth to a voice.

`/Game/Blueprints/Event/Script/BP_EventLipSync.BP_EventLipSync_C`, a kind of `Actor`.

```lua
Stop()
Start()
Initialize(ScriptMessageAsset: ScriptMessageAsset, Label: name, SpeakingActor: Actor)
GetFinish() -> IsFinish: boolean
InitializeIndex(ScriptMessageAsset: ScriptMessageAsset, Index: integer, SpeakingActor: Actor)
```

### BP_EventMissionBase_C

A quest's script that waits for the player to press the button in front of it.

`/Game/Blueprints/Event/Script/BP_EventMissionBase.BP_EventMissionBase_C`, a kind of `BP_EventMissionBaseCommon_C`.

```lua
ResetWindowType(WindowType: E_AActionWindowType)
Load_PP(Material: MaterialInstance, CameraActor: CameraActor)
Remove_PP(CameraActor: CameraActor)
Deactivate_PP()
Activate_PP()
SetInvalidWindow(Invalid: boolean)
ActionOut()
ActionIn()
EndQuest()
Deactivate()
AreaOut()
AreaIn()
ReadyQuest()
StartQuest()
SetPlayerLookAt(Enable: boolean)
```

### BP_EventMissionBaseCommon_C

A quest's script: its number, its battle, who takes part.

`/Game/Blueprints/Event/Script/BP_EventMissionBaseCommon.BP_EventMissionBaseCommon_C`, a kind of `BP_EventAreaActor_C`.

```lua
Character(Class: class of Actor, PosX: number, PosY: number, PosZ: number, RotZ: number, Tag: name)
SetLookAt(lookAt: boolean)
GetActive() -> IsActive: boolean
ToiletMark(Type: E_EVENT_TOILETMARK_TYPE, Tag: name) -> SpawnedActor: StaticMeshActor
AddCharacter(Character: Actor, Tag: name)
QuestExecute()
CreateMessageWindow(Scene: EBgmScene)
DeleteMessageWindow()
IsPlayerLooking() -> IsLooking: boolean
RegisterMissionIcon(3DCharacter: Actor)
StartMapEventEx(PlayerVisible: boolean, BGMCue: SoundAtomCue, NoStopPrioBGM: boolean, PlayerCameraEnable: boolean) -> Dummy: boolean
EndMapEventEx(BGMScene: EBgmScene) -> Dummy: boolean
EndMapEventRyuketsu(RyuketsuIndex: integer)
```

### BP_EventMissionBase_Direct_C

A quest's script that begins at once.

`/Game/Blueprints/Event/Script/BP_EventMissionBase_Direct.BP_EventMissionBase_Direct_C`, a kind of `BP_EventMissionBaseCommon_C`.

```lua
EndQuest()
StartQuest()
```

### BP_EventMissionBase_Hit_C

A quest's script that begins when the player walks into its area.

`/Game/Blueprints/Event/Script/BP_EventMissionBase_Hit.BP_EventMissionBase_Hit_C`, a kind of `BP_EventMissionBaseCommon_C`.

```lua
EndQuest()
Deactivate()
ReadyQuest()
StartQuest()
```

### BP_EventMissionBase_HitAction_C

A quest's script with an area to walk into and one to press the button in.

`/Game/Blueprints/Event/Script/BP_EventMissionBase_HitAction.BP_EventMissionBase_HitAction_C`, a kind of `BP_EventMissionBaseCommon_C`.

```lua
SetInvalidWindow(Invalid: boolean)
ActionOut()
ActionIn()
StartQuestHit()
EndQuest()
Deactivate()
AreaOut()
AreaIn()
ReadyQuest()
StartQuestAction()
QuestFunctionHit()
SetPlayerLookAt(Enable: boolean)
```

### BP_EventScript_C

A script of the map or a battle.

`/Game/Blueprints/Event/Script/BP_EventScript.BP_EventScript_C`, a kind of `Actor`.

```lua
Evt_FinishComplete()
Evt_Finish()
Update()
SetDataTable(DataTable: DataTable, MessageAsset: ScriptMessageAsset)
Play()
TickEnable()
TickDisable()
IsSystemMessage(Index: integer) -> ret: boolean
IsSystemMessageLabel(Label: name) -> ret: boolean
IsFinish() -> Finish: boolean
```

### BP_EventScriptArea_C

A script with an area.

`/Game/Blueprints/Event/Script/BP_EventScriptArea.BP_EventScriptArea_C`, a kind of `Actor`.

```lua
SpawnScriptSplit()
SpawnRefresh()
EndOverlap()
BeginOverlap()
MakeActorList()
SpawnScript()
DeleteScript()
CheckActiveArea() -> IsActive: boolean
```

### BP_EventScriptBase_C

What those scripts have in common.

`/Game/Blueprints/Event/Script/BP_EventScriptBase.BP_EventScriptBase_C`, a kind of `BP_EventAreaActor_C`.

```lua
ToiletMark(Type: E_EVENT_TOILETMARK_TYPE, Tag: name)
SetInvalidWindow(Invalid: boolean)
ActionOut()
ActionIn()
Deactivate()
AreaOut()
AreaIn()
ReadyScript()
EndScript()
StartScript()
Initialize(PlayerCamera: boolean, PlayerVisible: boolean)
Character(Class: class of Actor, PosX: number, PosY: number, PosZ: number, RotZ: number, Tag: name) -> SpawnActor: Actor
SetLookAt(lookAt: boolean)
GetActive() -> IsActive: boolean
SetDataTable(DataTable: DataTable)
SetMessage(MessageAsset: ScriptMessageAsset)
AddCharacter(Character: Actor, Tag: name)
RegisterTalkIcon(3DCharacter: Actor)
SetPlayerLookAt(Enable: boolean)
```

### MM_M016_E0885_C

Texts: `e0885`. On map 16, Empyrean.

`/Game/Blueprints/Event/Script/MainMission/M016/MM_M016_E0885.MM_M016_E0885_C`, a kind of `BP_EventMissionBase_C`.

```lua
CloseMsgWindow()
CameraFocus()
TalkStart()
TalkEnd()
```

### MM_M016_E0885_Direct_C

Texts: `e0885`. On map 16, Empyrean.

`/Game/Blueprints/Event/Script/MainMission/M016/MM_M016_E0885_Direct.MM_M016_E0885_Direct_C`, a kind of `BP_EventMissionBase_Direct_C`.

```lua
EndMission()
```

### MM_M016_E0890_Direct_C

Texts: `e1001`, `e0860`. On map 16, Empyrean.

`/Game/Blueprints/Event/Script/MainMission/M016/MM_M016_E0890_Direct.MM_M016_E0890_Direct_C`, a kind of `BP_EventMissionBase_Direct_C`.

```lua
EvtDis_Finish_イベント_0()
EndEvent()
```

### MM_M016_E0891_C

Texts: `e0891`. On map 16, Empyrean. Battle 13.

`/Game/Blueprints/Event/Script/MainMission/M016/MM_M016_E0891.MM_M016_E0891_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
OnDestroyed_イベント_0(DestroyedActor: Actor)
MoveEnd()
```

### MM_M016_E0892_C

Texts: `e0891`. On map 16, Empyrean. Battle 14.

`/Game/Blueprints/Event/Script/MainMission/M016/MM_M016_E0892.MM_M016_E0892_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
OnDestroyed_イベント_0(DestroyedActor: Actor)
MoveEnd()
```

### MM_M016_E0893_C

Texts: `e0891`. On map 16, Empyrean. Battle 15.

`/Game/Blueprints/Event/Script/MainMission/M016/MM_M016_E0893.MM_M016_E0893_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
EndBattle_イベント_0()
OnDestroyed_イベント_0(DestroyedActor: Actor)
MoveEnd()
```

### MM_M016_E0900_C

Texts: `e0900`. On map 16, Empyrean.

`/Game/Blueprints/Event/Script/MainMission/M016/MM_M016_E0900.MM_M016_E0900_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M016_E3321_Direct_C

Quest 117, *Toward a New World*. On map 16, Empyrean.

`/Game/Blueprints/Event/Script/MainMission/M016/MM_M016_E3321_Direct.MM_M016_E3321_Direct_C`, a kind of `BP_EventMissionBase_Direct_C`.

```lua
EvtDis_Finish_Entry()
```

### MM_M016_E3331_C

On map 16, Empyrean.

`/Game/Blueprints/Event/Script/MainMission/M016/MM_M016_E3331.MM_M016_E3331_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### BP_EventSave_M030_Direct_C

On map 30, Tokyo Diet Building.

`/Game/Blueprints/Event/Script/MainMission/M030/BP_EventSave_M030_Direct.BP_EventSave_M030_Direct_C`, a kind of `BP_EventMissionBase_Direct_C`.

```lua
EndEvent()
```

### MM_M030_Foothold_C

Texts: `FootholdMessage`. On map 30, Tokyo Diet Building.

`/Game/Blueprints/Event/Script/MainMission/M030/MM_M030_Foothold.MM_M030_Foothold_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
EndMoved()
```

### MM_M030_TrialStop_C

On map 30, Tokyo Diet Building.

`/Game/Blueprints/Event/Script/MainMission/M030/MM_M030_TrialStop.MM_M030_TrialStop_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
EndMoved()
```

### MM_M061_E0525_C

Texts: `e0525`. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/MainMission/M030/MM_M061_E0525.MM_M061_E0525_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M035_DoorEmitter_C

On map 35, Temple of Eternity.

`/Game/Blueprints/Event/Script/MainMission/M035/MM_M035_DoorEmitter.MM_M035_DoorEmitter_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M035_E0825_C

Quest 95, *To the Empyrean*. Texts: `e0825`. On map 35, Temple of Eternity. Battle 128.

`/Game/Blueprints/Event/Script/MainMission/M035/MM_M035_E0825.MM_M035_E0825_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
EvtDis_Finish_Complete()
FallStop()
カスタムイベント_0()
OnDestroyed_イベント_0(DestroyedActor: Actor)
BattleStandby()
MoveFinish()
```

### MM_M035_E0826_C

Texts: `e0830`. On map 35, Temple of Eternity.

`/Game/Blueprints/Event/Script/MainMission/M035/MM_M035_E0826.MM_M035_E0826_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M035_E0830_C

Texts: `e0830`. On map 35, Temple of Eternity.

`/Game/Blueprints/Event/Script/MainMission/M035/MM_M035_E0830.MM_M035_E0830_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M035_E3220_C

Texts: `e3220`. On map 35, Temple of Eternity.

`/Game/Blueprints/Event/Script/MainMission/M035/MM_M035_E3220.MM_M035_E3220_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M035_E3231_C

On map 35, Temple of Eternity.

`/Game/Blueprints/Event/Script/MainMission/M035/MM_M035_E3231.MM_M035_E3231_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M035_E3251_C

On map 35, Temple of Eternity.

`/Game/Blueprints/Event/Script/MainMission/M035/MM_M035_E3251.MM_M035_E3251_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M036_E0631_C

Texts: `e0631`. On map 36, Demon King's Castle.

`/Game/Blueprints/Event/Script/MainMission/M036/MM_M036_E0631.MM_M036_E0631_C`, a kind of `BP_EventMissionBase_Direct_C`.

```lua
MoveEnd()
```

### MM_M036_E0640_C

Texts: `e0640`. On map 36, Demon King's Castle.

`/Game/Blueprints/Event/Script/MainMission/M036/MM_M036_E0640.MM_M036_E0640_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M036_E0642_C

Texts: `e0640`. On map 36, Demon King's Castle.

`/Game/Blueprints/Event/Script/MainMission/M036/MM_M036_E0642.MM_M036_E0642_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M036_E0643_C

Texts: `e0640`. On map 36, Demon King's Castle.

`/Game/Blueprints/Event/Script/MainMission/M036/MM_M036_E0643.MM_M036_E0643_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M036_E0644_C

Texts: `e0640`. On map 36, Demon King's Castle. Battle 2.

`/Game/Blueprints/Event/Script/MainMission/M036/MM_M036_E0644.MM_M036_E0644_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
OnDestroyed_イベント_0(DestroyedActor: Actor)
カスタムイベント_0()
MoveEnd()
```

### MM_M036_E0650_C

Texts: `e0650`. On map 36, Demon King's Castle.

`/Game/Blueprints/Event/Script/MainMission/M036/MM_M036_E0650.MM_M036_E0650_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
MoveEnd()
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M036_E0659_hit_C

Texts: `mm_em1031`. On map 36, Demon King's Castle.

`/Game/Blueprints/Event/Script/MainMission/M036/MM_M036_E0659_hit.MM_M036_E0659_hit_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M036_E0670_C

Texts: `e0670`. On map 36, Demon King's Castle.

`/Game/Blueprints/Event/Script/MainMission/M036/MM_M036_E0670.MM_M036_E0670_C`, a kind of `BP_EventMissionBase_Direct_C`.

```lua
CharaRoll(Befor: Actor, Changeafter: Actor, rollChara: Actor)
MoveEnd()
E0675Start()
```

### MM_M038_E2910_C

Texts: `e2910`. On map 38, Shakan.

`/Game/Blueprints/Event/Script/MainMission/M038/MM_M038_E2910.MM_M038_E2910_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
MoveFinish()
```

### MM_M038_E2912_C

Texts: `e2912`. On map 38, Shakan. Battle 248.

`/Game/Blueprints/Event/Script/MainMission/M038/MM_M038_E2912.MM_M038_E2912_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
OnDestroyed_イベント_0(DestroyedActor: Actor)
EndBattle_イベント_0()
```

### MM_M038_E2915_C

Texts: `e2915`. On map 38, Shakan.

`/Game/Blueprints/Event/Script/MainMission/M038/MM_M038_E2915.MM_M038_E2915_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M038_E2917_C

Texts: `e2917`. On map 38, Shakan. Battle 249.

`/Game/Blueprints/Event/Script/MainMission/M038/MM_M038_E2917.MM_M038_E2917_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
OnDestroyed_イベント_0(DestroyedActor: Actor)
EndBattle_イベント_0()
```

### MM_M038_E2920_Hit_C

On map 38, Shakan.

`/Game/Blueprints/Event/Script/MainMission/M038/MM_M038_E2920_Hit.MM_M038_E2920_Hit_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M038_E2921_C

On map 38, Shakan.

`/Game/Blueprints/Event/Script/MainMission/M038/MM_M038_E2921.MM_M038_E2921_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### BP_EventSave_M050_Direct_C

On map 50, The large map of Tokyo.

`/Game/Blueprints/Event/Script/MainMission/M050/BP_EventSave_M050_Direct.BP_EventSave_M050_Direct_C`, a kind of `BP_EventMissionBase_Direct_C`.

```lua
EndEvent()
```

### MM_M050_E0421_Direct_C

Quest 91, *Defending Jozoji Temple*. On map 50, The large map of Tokyo.

`/Game/Blueprints/Event/Script/MainMission/M050/MM_M050_E0421_Direct.MM_M050_E0421_Direct_C`, a kind of `BP_EventMissionBase_Direct_C`.

```lua
EvtDis_Finish_イベント_0()
```

### MM_M050_E0433_Direct_C

Quest 91, *Defending Jozoji Temple*. On map 50, The large map of Tokyo.

`/Game/Blueprints/Event/Script/MainMission/M050/MM_M050_E0433_Direct.MM_M050_E0433_Direct_C`, a kind of `BP_EventMissionBase_Direct_C`.

```lua
EvtDis_FadeFinish_イベント_0()
EvtDis_Finish_Complete()
```

### MM_M050_E2166_Direct_C

Quest 102, *Head to Jozoji Temple*. On map 50, The large map of Tokyo.

`/Game/Blueprints/Event/Script/MainMission/M050/MM_M050_E2166_Direct.MM_M050_E2166_Direct_C`, a kind of `BP_EventMissionBase_Direct_C`.

```lua
EvtDis_Finish_イベント_0()
```

### MM_M050_E2171_Direct_C

Quest 102, *Head to Jozoji Temple*. On map 50, The large map of Tokyo.

`/Game/Blueprints/Event/Script/MainMission/M050/MM_M050_E2171_Direct.MM_M050_E2171_Direct_C`, a kind of `BP_EventMissionBase_Direct_C`.

```lua
EvtDis_FadeFinish_イベント_0()
EvtDis_Finish_Complete()
```

### MM_M050_E2681_C

On map 50, The large map of Tokyo.

`/Game/Blueprints/Event/Script/MainMission/M050/MM_M050_E2681.MM_M050_E2681_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M050_EM369_Ready_C

Texts: `e0369`. On map 50, The large map of Tokyo.

`/Game/Blueprints/Event/Script/MainMission/M050/MM_M050_EM369_Ready.MM_M050_EM369_Ready_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M050_EM425_Hit_C

Texts: `e0425`. On map 50, The large map of Tokyo.

`/Game/Blueprints/Event/Script/MainMission/M050/MM_M050_EM425_Hit.MM_M050_EM425_Hit_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_Road_Closed_C

Texts: `LMapRoadClosed`.

`/Game/Blueprints/Event/Script/MainMission/M050/MM_Road_Closed.MM_Road_Closed_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M060_E0762_C

Texts: `e0762`, `mm_em0142`. On map 60, Da'at: Taito.

`/Game/Blueprints/Event/Script/MainMission/M060/MM_M060_E0762.MM_M060_E0762_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
JokaFadeOut()
YakumoFadeOut()
```

### MM_M060_E0763_C

Quest 88, *The Three Keys*. Texts: `e0763`. On map 60, Da'at: Taito.

`/Game/Blueprints/Event/Script/MainMission/M060/MM_M060_E0763.MM_M060_E0763_C`, a kind of `BP_EventMissionBase_Direct_C`.

```lua
EvtDis_Finish_イベント_0()
```

### MM_M060_E0764_C

Texts: `e0763`. On map 60, Da'at: Taito.

`/Game/Blueprints/Event/Script/MainMission/M060/MM_M060_E0764.MM_M060_E0764_C`, a kind of `BP_EventMissionBase_C`.

```lua
CloseMsgWindow()
CameraFocus()
TalkStart()
EndMission()
```

### MM_M060_E0766_C

Texts: `e0763`. On map 60, Da'at: Taito.

`/Game/Blueprints/Event/Script/MainMission/M060/MM_M060_E0766.MM_M060_E0766_C`, a kind of `BP_EventMissionBase_Direct_C`.

```lua
EndMoved_1_1_1_1()
```

### MM_M060_E0774_hit_C

Texts: `mm_em1031`. On map 60, Da'at: Taito.

`/Game/Blueprints/Event/Script/MainMission/M060/MM_M060_E0774_hit.MM_M060_E0774_hit_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M060_E0778_C

Quest 88, *The Three Keys*. Texts: `e0778`, `e0775`, `mm_em0144`, `mm_em0149`. On map 60, Da'at: Taito.

`/Game/Blueprints/Event/Script/MainMission/M060/MM_M060_E0778.MM_M060_E0778_C`, a kind of `BP_EventMissionBase_Direct_C`.

```lua
EvtDis_Finish_Complete()
AmanoLast()
EventEnd()
MoveFinish()
```

### MM_M060_E0784_hit_C

Texts: `mm_em1031`. On map 60, Da'at: Taito.

`/Game/Blueprints/Event/Script/MainMission/M060/MM_M060_E0784_hit.MM_M060_E0784_hit_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M060_E0785_C

On map 60, Da'at: Taito.

`/Game/Blueprints/Event/Script/MainMission/M060/MM_M060_E0785.MM_M060_E0785_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M060_E0790_C

Quest 88, *The Three Keys*. Texts: `e0778`, `e0785`, `mm_em0146`, `mm_em0149`. On map 60, Da'at: Taito.

`/Game/Blueprints/Event/Script/MainMission/M060/MM_M060_E0790.MM_M060_E0790_C`, a kind of `BP_EventMissionBase_Direct_C`.

```lua
EvtDis_Finish_Complete()
AmanoLast()
EventEnd()
MoveFinish()
```

### MM_M060_E0804_hit_C

Texts: `mm_em1031`. On map 60, Da'at: Taito.

`/Game/Blueprints/Event/Script/MainMission/M060/MM_M060_E0804_hit.MM_M060_E0804_hit_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M060_E0810_C

Quest 88, *The Three Keys*. Texts: `e0778`, `e0805`, `mm_em0148`, `mm_em0149`. On map 60, Da'at: Taito.

`/Game/Blueprints/Event/Script/MainMission/M060/MM_M060_E0810.MM_M060_E0810_C`, a kind of `BP_EventMissionBase_Direct_C`.

```lua
EvtDis_Finish_Complete()
EventEnd()
AmanoLast()
MoveFinish()
```

### MM_M060_E0815_C

Texts: `e0815`. On map 60, Da'at: Taito.

`/Game/Blueprints/Event/Script/MainMission/M060/MM_M060_E0815.MM_M060_E0815_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
EndMoved()
```

### MM_M060_E0820_C

Quest 95, *To the Empyrean*. Texts: `e0820`. On map 60, Da'at: Taito.

`/Game/Blueprints/Event/Script/MainMission/M060/MM_M060_E0820.MM_M060_E0820_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
EvtDis_Finish_イベント_0()
```

### MM_M060_E3001_Direct_C

Quest 115, *The Three Keys*. Texts: `e0763`. On map 60, Da'at: Taito.

`/Game/Blueprints/Event/Script/MainMission/M060/MM_M060_E3001_Direct.MM_M060_E3001_Direct_C`, a kind of `BP_EventMissionBase_Direct_C`.

```lua
EvtDis_Finish_イベント_0()
```

### MM_M060_E3010_C

Texts: `e3015`, `e3010`. On map 60, Da'at: Taito.

`/Game/Blueprints/Event/Script/MainMission/M060/MM_M060_E3010.MM_M060_E3010_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
MoveEnd2()
```

### MM_M060_E3020_C

Texts: `e3020`. On map 60, Da'at: Taito.

`/Game/Blueprints/Event/Script/MainMission/M060/MM_M060_E3020.MM_M060_E3020_C`, a kind of `BP_EventMissionBase_Direct_C`.

```lua
MoveEnd2()
```

### MM_M060_E3101_C

On map 60, Da'at: Taito.

`/Game/Blueprints/Event/Script/MainMission/M060/MM_M060_E3101.MM_M060_E3101_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M060_E3110_Direct_C

Quest 115, *The Three Keys*. Texts: `e3160`, `e3110`. On map 60, Da'at: Taito.

`/Game/Blueprints/Event/Script/MainMission/M060/MM_M060_E3110_Direct.MM_M060_E3110_Direct_C`, a kind of `BP_EventMissionBase_Direct_C`.

```lua
EvtDis_Finish_Complete()
EndEvent()
MoveFinish()
```

### MM_M060_E3130_Direct_C

Quest 115, *The Three Keys*. Texts: `e3160`, `e3130`. On map 60, Da'at: Taito.

`/Game/Blueprints/Event/Script/MainMission/M060/MM_M060_E3130_Direct.MM_M060_E3130_Direct_C`, a kind of `BP_EventMissionBase_Direct_C`.

```lua
EvtDis_Finish_Complete()
EndEvent()
MoveFinish()
```

### MM_M060_E3141_C

On map 60, Da'at: Taito.

`/Game/Blueprints/Event/Script/MainMission/M060/MM_M060_E3141.MM_M060_E3141_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M060_E3200_C

Quest 116, *To the Empyrean*. Texts: `e3200`. On map 60, Da'at: Taito.

`/Game/Blueprints/Event/Script/MainMission/M060/MM_M060_E3200.MM_M060_E3200_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
EvtDis_Finish_イベント_0()
```

### MM_M060_EM0141_C

Texts: `mm_em0141`. On map 60, Da'at: Taito.

`/Game/Blueprints/Event/Script/MainMission/M060/MM_M060_EM0141.MM_M060_EM0141_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M060_EM0143_C

Texts: `mm_em0143`. On map 60, Da'at: Taito.

`/Game/Blueprints/Event/Script/MainMission/M060/MM_M060_EM0143.MM_M060_EM0143_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M060_EM0145_C

Texts: `mm_em0145`. On map 60, Da'at: Taito.

`/Game/Blueprints/Event/Script/MainMission/M060/MM_M060_EM0145.MM_M060_EM0145_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M060_EM0147_C

Texts: `mm_em0147`. On map 60, Da'at: Taito.

`/Game/Blueprints/Event/Script/MainMission/M060/MM_M060_EM0147.MM_M060_EM0147_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M060_Npc609Talk_C

Texts: `npc_m060`. On map 60, Da'at: Taito.

`/Game/Blueprints/Event/Script/MainMission/M060/MM_M060_Npc609Talk.MM_M060_Npc609Talk_C`, a kind of `BP_EventMissionBase_HitAction_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
EndRotate()
```

### MM_M062_E0377_C

Texts: `e0377`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/MainMission/M062/MM_M062_E0377.MM_M062_E0377_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M062_E0378_C

Texts: `e0378`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/MainMission/M062/MM_M062_E0378.MM_M062_E0378_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
MoveEnd()
```

### MM_M062_E0380_C

Quest 92, *Eliminate Lahmu*. Texts: `e0380`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/MainMission/M062/MM_M062_E0380.MM_M062_E0380_C`, a kind of `BP_EventMissionBase_Direct_C`.

```lua
FocusMissionEnd()
Evt end()
Evt Start()
```

### MM_M062_E0385_Block_C

Belongs to quest 92, *Eliminate Lahmu*. Texts: `e0385`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/MainMission/M062/MM_M062_E0385_Block.MM_M062_E0385_Block_C`, a kind of `BP_EventMissionBase_HitAction_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M062_E0386_C

Quest 92, *Eliminate Lahmu*. Texts: `e0385`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/MainMission/M062/MM_M062_E0386.MM_M062_E0386_C`, a kind of `BP_EventMissionBase_Direct_C`.

```lua
FocusMissionEnd()
```

### MM_M062_E0390_C

Quest 92, *Eliminate Lahmu*. Texts: `e0390`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/MainMission/M062/MM_M062_E0390.MM_M062_E0390_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
FocusMissionEnd()
Evt_End()
EvtStart()
```

### MM_M062_E0485_C

Texts: `e0485`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/MainMission/M062/MM_M062_E0485.MM_M062_E0485_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M062_E0492_C

Texts: `e0490`. On map 62, Da'at: Shinagawa. Battle 99.

`/Game/Blueprints/Event/Script/MainMission/M062/MM_M062_E0492.MM_M062_E0492_C`, a kind of `BP_EventMissionBase_Direct_C`.

```lua
カスタムイベント_0(DestroyedActor: Actor)
Evt_Start()
```

### MM_M062_E0512_C

Texts: `e0512`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/MainMission/M062/MM_M062_E0512.MM_M062_E0512_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M062_EM0030_C

Quest 10, *Save the Students*. Texts: `e0375`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/MainMission/M062/MM_M062_EM0030.MM_M062_EM0030_C`, a kind of `BP_EventMissionBase_Direct_C`.

```lua
EvtDis_Finish_イベント_0()
```

### MM_M062_EM0030_Return_C

Belongs to quest 10, *Save the Students*. Texts: `mm_em0031`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/MainMission/M062/MM_M062_EM0030_Return.MM_M062_EM0030_Return_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EndMoved()
```

### MM_M062_EM003x_EM0121_C

Quest 10, *Save the Students*. Texts: `mm_em0031`, `mm_em0121`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/MainMission/M062/MM_M062_EM003x_EM0121.MM_M062_EM003x_EM0121_C`, a kind of `BP_EventMissionBase_HitAction_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
FocusMissionEnd()
MinimapOpen()
EndMission()
StateCheck()
EvtDis_Finish_Complete()
SpawnSelect()
GetCount() -> Count: integer
1CameraSet()
```

### MM_M062_EM0040_C

Quest 11, *Save the Students (cont.)*. Texts: `mm_em0040`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/MainMission/M062/MM_M062_EM0040.MM_M062_EM0040_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M062_EM0041_C

Quest 11, *Save the Students (cont.)*. Texts: `mm_em0041`. On map 62, Da'at: Shinagawa. Battle 67.

`/Game/Blueprints/Event/Script/MainMission/M062/MM_M062_EM0041.MM_M062_EM0041_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
FocusMissionEnd()
OnDestroyed_イベント_0(DestroyedActor: Actor)
End Mission()
Event Battle()
EndBattle_イベント_0()
```

### MM_M062_EM0043_C

Belongs to quest 11, *Save the Students (cont.)*. Texts: `mm_em0040`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/MainMission/M062/MM_M062_EM0043.MM_M062_EM0043_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M062_EM0044_C

Quest 92, *Eliminate Lahmu*. Texts: `mm_em0044`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/MainMission/M062/MM_M062_EM0044.MM_M062_EM0044_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
FocusMissionEnd()
MoveEnd()
EventStart()
```

### MM_M062_EM0050_C

Quest 12, *A Golden Opportunity*. Texts: `mm_em0050`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/MainMission/M062/MM_M062_EM0050.MM_M062_EM0050_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
TaoRot()
EM0057_Start()
End Mission()
EM0050_Start()
```

### MM_M062_EM0050_Oberon_C

Quest 12, *A Golden Opportunity*. Texts: `npc_m062`, `mm_em0050`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/MainMission/M062/MM_M062_EM0050_Oberon.MM_M062_EM0050_Oberon_C`, a kind of `BP_EventMissionBase_C`.

```lua
CloseMsgWindow()
Talk End()
talk start()
GetCount() -> Count: integer
```

### MM_M062_EM0050_Titania_C

Belongs to quest 12, *A Golden Opportunity*. Texts: `npc_m062`, `mm_em0050`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/MainMission/M062/MM_M062_EM0050_Titania.MM_M062_EM0050_Titania_C`, a kind of `BP_EventMissionBase_C`.

```lua
CloseMsgWindow()
Talk End()
talk start()
GetCount() -> Count: integer
```

### MM_M062_EM0051_C

Quest 12, *A Golden Opportunity*. Texts: `mm_em0051`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/MainMission/M062/MM_M062_EM0051.MM_M062_EM0051_C`, a kind of `BP_EventMissionBase_HitAction_C`.

```lua
FocusMissionEnd()
CloseMsgWindow()
CameraFocus()
First Contact()
Talk Start()
talk end()
Evt End()
Evt Start()
```

### MM_M062_EM0052_C

Quest 12, *A Golden Opportunity*. Texts: `mm_em0052`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/MainMission/M062/MM_M062_EM0052.MM_M062_EM0052_C`, a kind of `BP_EventMissionBase_C`.

```lua
GetCount() -> Count: integer
```

### MM_M062_EM0053_C

Quest 12, *A Golden Opportunity*. Texts: `mm_em0052`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/MainMission/M062/MM_M062_EM0053.MM_M062_EM0053_C`, a kind of `BP_EventMissionBase_C`.

```lua
GetCount() -> Count: integer
```

### MM_M062_EM0054_C

Quest 12, *A Golden Opportunity*. Texts: `mm_em0052`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/MainMission/M062/MM_M062_EM0054.MM_M062_EM0054_C`, a kind of `BP_EventMissionBase_C`.

```lua
GetCount() -> Count: integer
```

### MM_M062_EM0122_C

Texts: `mm_em0122`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/MainMission/M062/MM_M062_EM0122.MM_M062_EM0122_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
NewRouteEvent()
EventStart()
```

### MM_M062_EM0123_C

Texts: `mm_em0123`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/MainMission/M062/MM_M062_EM0123.MM_M062_EM0123_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
NewRouteEvent()
EventStart()
```

### MM_M062_EM0124_C

Texts: `mm_em0124`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/MainMission/M062/MM_M062_EM0124.MM_M062_EM0124_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
PlayTimeline_TurnAmanozako(from_id: integer, to_id: integer)
PlayTimeline_TurnTao()
PlayTimeline_MoveTao()
PlayTimeline_MoveAmanozako(from_id: integer, to_id: integer)
PlayTimeline_MoveYoko()
OnArrived()
NewRouteEvent()
EventStart()
```

### MM_M062_EM0125_C

Texts: `mm_em0125`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/MainMission/M062/MM_M062_EM0125.MM_M062_EM0125_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
StopNavi2()
StopNavi()
MoveEnd()
EventStart()
```

### MM_M062_EM0126_C

Quest 73, *A Power Beyond Control*. Texts: `mm_em0126`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/MainMission/M062/MM_M062_EM0126.MM_M062_EM0126_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
EndMission()
EventStart()
```

### MM_M062_E2271_Direct_C

Quest 104, *Save the Students*. Texts: `e2270`, `mm_em0120`, `e0371`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/MainMission/M062/Pleiades/MM_M062_E2271_Direct.MM_M062_E2271_Direct_C`, a kind of `BP_EventMissionBase_Direct_C`.

```lua
EvtDis_Finish_Complete()
RyuketsuOpen()
OnStop_E2271_c1()
AmanozakoEvent()
FocusMissionEnd()
EvtDis_Finish_イベント_0()
```

### MM_M062_E2272_Hit_C

Belongs to quest 104, *Save the Students*. Texts: `e2270`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/MainMission/M062/Pleiades/MM_M062_E2272_Hit.MM_M062_E2272_Hit_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M062_E2275_C

Texts: `e2275`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/MainMission/M062/Pleiades/MM_M062_E2275.MM_M062_E2275_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
MoveEnd()
```

### MM_M062_E2280_Return_C

Texts: `mm_em0031`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/MainMission/M062/Pleiades/MM_M062_E2280_Return.MM_M062_E2280_Return_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
EndMoved()
```

### MM_M062_E2285_C

Quest 105, *Save the Students (cont.)*. Texts: `e2290`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/MainMission/M062/Pleiades/MM_M062_E2285.MM_M062_E2285_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
EvtDis_Finish_イベント_0()
FocusMissionEnd()
```

### MM_M062_E2289_C

Texts: `e2290`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/MainMission/M062/Pleiades/MM_M062_E2289.MM_M062_E2289_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M062_E2289_Hit_C

Texts: `e2289`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/MainMission/M062/Pleiades/MM_M062_E2289_Hit.MM_M062_E2289_Hit_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M062_E228x_C

Quest 104, *Save the Students*. Texts: `e2280`, `mm_em0121`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/MainMission/M062/Pleiades/MM_M062_E228x.MM_M062_E228x_C`, a kind of `BP_EventMissionBase_HitAction_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
FocusEnd()
TaoRotation()
FocusMissionEnd()
EvtDis_Finish_Complete()
EndMission()
```

### MM_M062_E2295_Direct_C

Quest 105, *Save the Students (cont.)*. Texts: `e2295`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/MainMission/M062/Pleiades/MM_M062_E2295_Direct.MM_M062_E2295_Direct_C`, a kind of `BP_EventMissionBase_Direct_C`.

```lua
EvtDis_Finish_Complete()
FocusMissionEnd()
ResultFadeFunc()
```

### MM_M062_E2296_C

Texts: `e2296`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/MainMission/M062/Pleiades/MM_M062_E2296.MM_M062_E2296_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
FocusEnd()
FocusMissionEnd()
MoveEnd()
```

### MM_M062_E2298_Direct_C

Texts: `e2298`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/MainMission/M062/Pleiades/MM_M062_E2298_Direct.MM_M062_E2298_Direct_C`, a kind of `BP_EventMissionBase_Direct_C`.

```lua
FocusEnd()
FocusMissionEnd()
```

### MM_M062_E2300_C

Texts: `e2300`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/MainMission/M062/Pleiades/MM_M062_E2300.MM_M062_E2300_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
FocusMissionEnd()
FocusEnd()
OnStop_c2()
MoveEnd()
```

### MM_M062_E2302_C

Texts: `e2305`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/MainMission/M062/Pleiades/MM_M062_E2302.MM_M062_E2302_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M062_E2305_C

Quest 106, *A Golden Opportunity*. Texts: `mm_em0050_b`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/MainMission/M062/Pleiades/MM_M062_E2305.MM_M062_E2305_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
EvtDis_Finish_Complete()
EvtDis_Finish_Entry()
E2305End()
E2305Start()
```

### MM_M062_E2305_2_C

Quest 106, *A Golden Opportunity*. Texts: `mm_em0051`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/MainMission/M062/Pleiades/MM_M062_E2305_2.MM_M062_E2305_2_C`, a kind of `BP_EventMissionBase_HitAction_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
FocusMissionEnd()
```

### MM_M062_E2311_C

On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/MainMission/M062/Pleiades/MM_M062_E2311.MM_M062_E2311_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M062_E2312_Direct_C

Quest 107, *Go to Yuzuru's Aid*. Texts: `e2310`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/MainMission/M062/Pleiades/MM_M062_E2312_Direct.MM_M062_E2312_Direct_C`, a kind of `BP_EventMissionBase_Direct_C`.

```lua
EvtDis_Finish_Entry()
```

### MM_M062_E2331_Direct_C

Quest 107, *Go to Yuzuru's Aid*. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/MainMission/M062/Pleiades/MM_M062_E2331_Direct.MM_M062_E2331_Direct_C`, a kind of `BP_EventMissionBase_Direct_C`.

```lua
EvtDis_Finish_Complete()
```

### MM_M063_E0598_Foothold_C

Texts: `mm_em1031`. On map 63, Da'at: Chiyoda.

`/Game/Blueprints/Event/Script/MainMission/M063/MM_M063_E0598_Foothold.MM_M063_E0598_Foothold_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M063_E0611_Direct_C

Quest 93, *Defeat the Demon King's Armies*. Texts: `e0610`. On map 63, Da'at: Chiyoda.

`/Game/Blueprints/Event/Script/MainMission/M063/MM_M063_E0611_Direct.MM_M063_E0611_Direct_C`, a kind of `BP_EventMissionBase_Direct_C`.

```lua
FocusMissionEnd()
```

### MM_M063_E0619_hit_C

Texts: `mm_em0060`. On map 63, Da'at: Chiyoda.

`/Game/Blueprints/Event/Script/MainMission/M063/MM_M063_E0619_hit.MM_M063_E0619_hit_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M063_E0625_C

Texts: `e0625`. On map 63, Da'at: Chiyoda.

`/Game/Blueprints/Event/Script/MainMission/M063/MM_M063_E0625.MM_M063_E0625_C`, a kind of `BP_EventMissionBase_Direct_C`.

```lua
CharaMove2(TargetPoint: integer, MoveChara: integer, Time: number)
CharaRot(TargetNo1: integer, ActorNo1: integer) -> ActorNo: integer, TargetNo: integer
```

### MM_M063_E0627_C

Texts: `e0627`. On map 63, Da'at: Chiyoda.

`/Game/Blueprints/Event/Script/MainMission/M063/MM_M063_E0627.MM_M063_E0627_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M063_E0628_C

Texts: `e0628`. On map 63, Da'at: Chiyoda.

`/Game/Blueprints/Event/Script/MainMission/M063/MM_M063_E0628.MM_M063_E0628_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
CustomEvent1()
カスタムイベント_0()
MoveEnd()
```

### MM_M063_EM0060_C

Quest 22, *Hellfire Highway*. Texts: `mm_em0060`. On map 63, Da'at: Chiyoda.

`/Game/Blueprints/Event/Script/MainMission/M063/MM_M063_EM0060.MM_M063_EM0060_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
FocusMissionEnd()
EvtDis_FinishComplete()
EvtDis_Finish()
カスタムイベント_0()
```

### MM_M063_EM0060_Foothold_C

Texts: `FootholdMessage`. On map 63, Da'at: Chiyoda.

`/Game/Blueprints/Event/Script/MainMission/M063/MM_M063_EM0060_Foothold.MM_M063_EM0060_Foothold_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
EndMoved()
```

### MM_M063_EM0061_C

Belongs to quest 22, *Hellfire Highway*. Texts: `mm_em0060`. On map 63, Da'at: Chiyoda.

`/Game/Blueprints/Event/Script/MainMission/M063/MM_M063_EM0061.MM_M063_EM0061_C`, a kind of `BP_EventMissionBase_HitAction_C`.

```lua
カスタムイベント_0()
EvtDis_FinishComplete()
EvtDis_Finish()
EM_0061_Main()
EndEvent()
E0061_CPart()
```

### MM_M063_EM0063_C

Quest 22, *Hellfire Highway*. Texts: `mm_em0060`. On map 63, Da'at: Chiyoda.

`/Game/Blueprints/Event/Script/MainMission/M063/MM_M063_EM0063.MM_M063_EM0063_C`, a kind of `BP_EventMissionBase_Direct_C`.

```lua
Evt_Finish()
FocusMissionEnd()
ResultFadeFunc()
```

### MM_M063_EM0064_C

Belongs to quest 22, *Hellfire Highway*. Texts: `mm_em0060`. On map 63, Da'at: Chiyoda.

`/Game/Blueprints/Event/Script/MainMission/M063/MM_M063_EM0064.MM_M063_EM0064_C`, a kind of `BP_EventMissionBase_C`.

```lua
CloseMsgWindow()
CameraFocus()
EndEvent()
TalkStart()
```

### MM_M063_EM0065_C

Belongs to quest 22, *Hellfire Highway*. Texts: `mm_em0060`. On map 63, Da'at: Chiyoda.

`/Game/Blueprints/Event/Script/MainMission/M063/MM_M063_EM0065.MM_M063_EM0065_C`, a kind of `BP_EventMissionBase_C`.

```lua
CloseMsgWindow()
CameraFocus()
EndEvent()
TalkStart()
```

### MM_M063_EM0066_C

Quest 22, *Hellfire Highway*. Texts: `mm_em0060`. On map 63, Da'at: Chiyoda.

`/Game/Blueprints/Event/Script/MainMission/M063/MM_M063_EM0066.MM_M063_EM0066_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
FocusMissionEnd()
```

### MM_M063_EM0070_C

Quest 23, *The Augmented Goddess*. Texts: `mm_em0070`. On map 63, Da'at: Chiyoda.

`/Game/Blueprints/Event/Script/MainMission/M063/MM_M063_EM0070.MM_M063_EM0070_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
1stPayment()
2ndPay()
SuplyInfo()
SuplyIcon()
FocusMissionEnd()
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M063_EM0079_C

Quest 23, *The Augmented Goddess*. Texts: `mm_em0070`. On map 63, Da'at: Chiyoda.

`/Game/Blueprints/Event/Script/MainMission/M063/MM_M063_EM0079.MM_M063_EM0079_C`, a kind of `BP_EventMissionBase_Direct_C`.

```lua
Evt_Finish()
ResultFadeFunc()
```

### MM_M063_EM0130_C

Texts: `mm_em0130`. On map 63, Da'at: Chiyoda.

`/Game/Blueprints/Event/Script/MainMission/M063/MM_M063_EM0130.MM_M063_EM0130_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
MoveEnd()
AmanoRotate()
DelayEnd()
StopLeave()
KoppaAct()
EndMission()
AmanoTalk()
```

### MM_M063_M0680_C

Texts: `e0680`. On map 63, Da'at: Chiyoda.

`/Game/Blueprints/Event/Script/MainMission/M063/MM_M063_M0680.MM_M063_M0680_C`, a kind of `BP_EventMissionBase_Direct_C`.

```lua
MoveEnd()
```

### MM_M064_E2501_Direct_C

Quest 109, *Investigate the Salt Incidents*. Texts: `e2500`. On map 64, Da'at: Shinjuku.

`/Game/Blueprints/Event/Script/MainMission/M064/MM_M064_E2501_Direct.MM_M064_E2501_Direct_C`, a kind of `BP_EventMissionBase_Direct_C`.

```lua
FocusMissionEnd()
```

### MM_M064_E2510_Direct_C

Texts: `e2510`. On map 64, Da'at: Shinjuku. Battle 236.

`/Game/Blueprints/Event/Script/MainMission/M064/MM_M064_E2510_Direct.MM_M064_E2510_Direct_C`, a kind of `BP_EventMissionBase_Direct_C`.

```lua
EndBattle_イベント_0()
OnDestroyed_イベント_0(DestroyedActor: Actor)
```

### MM_M064_E2511_C

Texts: `e2500`. On map 64, Da'at: Shinjuku.

`/Game/Blueprints/Event/Script/MainMission/M064/MM_M064_E2511.MM_M064_E2511_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
EndMoved()
```

### MM_M064_E2512_C

Texts: `e2512`. On map 64, Da'at: Shinjuku. Battle 237.

`/Game/Blueprints/Event/Script/MainMission/M064/MM_M064_E2512.MM_M064_E2512_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
EndBattle_イベント_0()
OnDestroyed_イベント_0(DestroyedActor: Actor)
```

### MM_M064_E2514_C

Quest 109, *Investigate the Salt Incidents*. Texts: `e2514`. On map 64, Da'at: Shinjuku.

`/Game/Blueprints/Event/Script/MainMission/M064/MM_M064_E2514.MM_M064_E2514_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
FocusMissionEnd()
OnStop_E2514_c1()
```

### MM_M064_E2516_C

Texts: `e2516`. On map 64, Da'at: Shinjuku.

`/Game/Blueprints/Event/Script/MainMission/M064/MM_M064_E2516.MM_M064_E2516_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
reverse yoko()
RotateYoko()
RotateSandman()
MoveYoko()
MoveTao()
```

### MM_M064_E2520_Direct_C

Quest 110, *Breaking Angelic Ranks*. Texts: `e2520`. On map 64, Da'at: Shinjuku.

`/Game/Blueprints/Event/Script/MainMission/M064/MM_M064_E2520_Direct.MM_M064_E2520_Direct_C`, a kind of `BP_EventMissionBase_Direct_C`.

```lua
FocusMissionEnd()
EvtDis_Finish_Entry()
```

### MM_M064_E2540_C

Quest 110, *Breaking Angelic Ranks*. Texts: `e2530`, `e2531`. On map 64, Da'at: Shinjuku. Battle 232.

`/Game/Blueprints/Event/Script/MainMission/M064/MM_M064_E2540.MM_M064_E2540_C`, a kind of `BP_EventMissionBase_HitAction_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
FocusMissionEnd()
EndBattle_イベント_0()
OnDestroyed_イベント_0(DestroyedActor: Actor)
```

### MM_M064_E2550_C

Quest 110, *Breaking Angelic Ranks*. Texts: `e2515`. On map 64, Da'at: Shinjuku.

`/Game/Blueprints/Event/Script/MainMission/M064/MM_M064_E2550.MM_M064_E2550_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
KelStop()
Kel_Rot2_Ob()
Kel_Rot2_Re()
Kel_Rot_Ob()
Kel_Rot_Re()
Kel_Search()
EvtDis_Finish_Complete()
```

### MM_M064_E2560_C

Texts: `e2560`. On map 64, Da'at: Shinjuku.

`/Game/Blueprints/Event/Script/MainMission/M064/MM_M064_E2560.MM_M064_E2560_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M064_E2638_C

Texts: `e2638`. On map 64, Da'at: Shinjuku.

`/Game/Blueprints/Event/Script/MainMission/M064/MM_M064_E2638.MM_M064_E2638_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M064_E2646_Direct_C

Quest 109, *Investigate the Salt Incidents*. Texts: `e2646`. On map 64, Da'at: Shinjuku.

`/Game/Blueprints/Event/Script/MainMission/M064/MM_M064_E2646_Direct.MM_M064_E2646_Direct_C`, a kind of `BP_EventMissionBase_Direct_C`.

```lua
EvtDis_Finish_Complete()
```

### MM_M064_E2647_C

Texts: `mm_em0130`. On map 64, Da'at: Shinjuku.

`/Game/Blueprints/Event/Script/MainMission/M064/MM_M064_E2647.MM_M064_E2647_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
MoveEnd()
```

### MM_M064_E2690_C

Texts: `e2515`. On map 64, Da'at: Shinjuku.

`/Game/Blueprints/Event/Script/MainMission/M064/MM_M064_E2690.MM_M064_E2690_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M064_E2699_C

On map 64, Da'at: Shinjuku.

`/Game/Blueprints/Event/Script/MainMission/M064/MM_M064_E2699.MM_M064_E2699_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M064_E2701_C

On map 64, Da'at: Shinjuku.

`/Game/Blueprints/Event/Script/MainMission/M064/MM_M064_E2701.MM_M064_E2701_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M064_E2708_C

Texts: `e2708`. On map 64, Da'at: Shinjuku.

`/Game/Blueprints/Event/Script/MainMission/M064/MM_M064_E2708.MM_M064_E2708_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M064_E2709_C

Texts: `e2709`. On map 64, Da'at: Shinjuku.

`/Game/Blueprints/Event/Script/MainMission/M064/MM_M064_E2709.MM_M064_E2709_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M064_E2711_C

On map 64, Da'at: Shinjuku.

`/Game/Blueprints/Event/Script/MainMission/M064/MM_M064_E2711.MM_M064_E2711_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M064_E2795_Direct_C

Quest 113, *Qadištu Showdown*. Texts: `e2795`. On map 64, Da'at: Shinjuku.

`/Game/Blueprints/Event/Script/MainMission/M064/MM_M064_E2795_Direct.MM_M064_E2795_Direct_C`, a kind of `BP_EventMissionBase_Direct_C`.

```lua
EvtDis_Finish_Complete()
```

### MM_M064_E2797_C

Belongs to quest 113, *Qadištu Showdown*. Texts: `e2795`. On map 64, Da'at: Shinjuku.

`/Game/Blueprints/Event/Script/MainMission/M064/MM_M064_E2797.MM_M064_E2797_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M064_E2900_C

Quest 114, *Chase Through Shakan*. Texts: `e2900`. On map 64, Da'at: Shinjuku.

`/Game/Blueprints/Event/Script/MainMission/M064/MM_M064_E2900.MM_M064_E2900_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
EvtDis_Finish_Entry()
MoveEnd2()
```

### MM_M064_E2950_Direct_C

Quest 114, *Chase Through Shakan*. Texts: `e2950`. On map 64, Da'at: Shinjuku.

`/Game/Blueprints/Event/Script/MainMission/M064/MM_M064_E2950_Direct.MM_M064_E2950_Direct_C`, a kind of `BP_EventMissionBase_Direct_C`.

```lua
EvtDis_Finish_Complete()
```

### MM_M080_NpcTalk_C

Texts: `npc_m080`. On map 80, The dormitory.

`/Game/Blueprints/Event/Script/MainMission/M080/MM_M080_NpcTalk.MM_M080_NpcTalk_C`, a kind of `BP_EventMissionBase_Direct_C`.

```lua
EndTalkEvent()
```

### MM_M0082_E0171_C

Texts: `e0171`. On map 82, Jouin High School.

`/Game/Blueprints/Event/Script/MainMission/M082/MM_M0082_E0171.MM_M0082_E0171_C`, a kind of `BP_EventMissionBase_C`.

```lua
CloseMsgWindow()
CameraFocus()
EndMission()
TalkStart()
```

### MM_M0082_E0172_C

Texts: `e0171`. On map 82, Jouin High School.

`/Game/Blueprints/Event/Script/MainMission/M082/MM_M0082_E0172.MM_M0082_E0172_C`, a kind of `BP_EventMissionBase_C`.

```lua
CloseMsgWindow()
CameraFocus()
EndMission()
TalkStart()
```

### MM_M0082_E0173_C

Texts: `e0171`. On map 82, Jouin High School.

`/Game/Blueprints/Event/Script/MainMission/M082/MM_M0082_E0173.MM_M0082_E0173_C`, a kind of `BP_EventMissionBase_C`.

```lua
CloseMsgWindow()
CameraFocus()
EndMission()
TalkStart()
```

### MM_M0082_E0174_Hit_C

Texts: `e0171`. On map 82, Jouin High School.

`/Game/Blueprints/Event/Script/MainMission/M082/MM_M0082_E0174_Hit.MM_M0082_E0174_Hit_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M082_E0363_C

Texts: `e0363`. On map 82, Jouin High School.

`/Game/Blueprints/Event/Script/MainMission/M082/MM_M082_E0363.MM_M082_E0363_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M082_E0366_C

Texts: `e0366`. On map 82, Jouin High School.

`/Game/Blueprints/Event/Script/MainMission/M082/MM_M082_E0366.MM_M082_E0366_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M082_E0367_C

Texts: `e0367`. On map 82, Jouin High School.

`/Game/Blueprints/Event/Script/MainMission/M082/MM_M082_E0367.MM_M082_E0367_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M082_EN0155_C

Quest 156, *Prince of Her Dreams*. Texts: `mm_em1402`, `mm_em2080`. On map 82, Jouin High School.

`/Game/Blueprints/Event/Script/MainMission/M082/MM_M082_EN0155.MM_M082_EN0155_C`, a kind of `BP_EventMissionBase_HitAction_C`.

```lua
Evt_Finish()
EvtDis_FinishComplete()
EvtDis_Finish()
MiyazuEntryTalk()
CameraFocus()
MissionSequence()
EndTalk()
```

### MM_M082_Npc606_C

Texts: `es606_m082`. On map 82, Jouin High School.

`/Game/Blueprints/Event/Script/MainMission/M082/MM_M082_Npc606.MM_M082_Npc606_C`, a kind of `BP_EventMissionBase_C`.

```lua
TalkEnd()
TalkStart()
```

### MM_M083_EM192_C

Texts: `npc_m083`. On map 83, Shinagawa Station.

`/Game/Blueprints/Event/Script/MainMission/M083/MM_M083_EM192.MM_M083_EM192_C`, a kind of `BP_EventMissionBase_HitAction_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M083_EM195_C

Texts: `e0195`. On map 83, Shinagawa Station.

`/Game/Blueprints/Event/Script/MainMission/M083/MM_M083_EM195.MM_M083_EM195_C`, a kind of `BP_EventMissionBase_HitAction_C`.

```lua
CloseMsgWindow()
CameraFocus()
```

### MM_M083_Foothold_C

Texts: `e0195`, `FootholdMessage`. On map 83, Shinagawa Station.

`/Game/Blueprints/Event/Script/MainMission/M083/MM_M083_Foothold.MM_M083_Foothold_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
EndMoved()
```

### MM_M085_E0352_C

Texts: `e0350`. On map 85, Medical Research Lab, with its terminal.

`/Game/Blueprints/Event/Script/MainMission/M085/MM_M085_E0352.MM_M085_E0352_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M085_E0353_C

Texts: `e0350`. On map 85, Medical Research Lab, with its terminal.

`/Game/Blueprints/Event/Script/MainMission/M085/MM_M085_E0353.MM_M085_E0353_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
EndMoved()
```

### MM_M085_E0550_hit_C

Quest 92, *Eliminate Lahmu*. Texts: `e0550`. On map 85, Medical Research Lab, with its terminal.

`/Game/Blueprints/Event/Script/MainMission/M085/MM_M085_E0550_hit.MM_M085_E0550_hit_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_Finish_Complete()
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M085_E0570_C

Quest 93, *Defeat the Demon King's Armies*. Texts: `e0570`. On map 85, Medical Research Lab, with its terminal.

`/Game/Blueprints/Event/Script/MainMission/M085/MM_M085_E0570.MM_M085_E0570_C`, a kind of `BP_EventMissionBase_Direct_C`.

```lua
OchiRoll()
EvtDis_Finish_イベント_0()
```

### MM_M085_E0575_C

Texts: `e0575`. On map 85, Medical Research Lab, with its terminal.

`/Game/Blueprints/Event/Script/MainMission/M085/MM_M085_E0575.MM_M085_E0575_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M085_E0690_C

Quest 94, *Escort the Prime Minister*. Texts: `e0690`. On map 85, Medical Research Lab, with its terminal.

`/Game/Blueprints/Event/Script/MainMission/M085/MM_M085_E0690.MM_M085_E0690_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_Finish_Complete()
EvtDis_FinishComplete()
EvtDis_Finish()
EvtDis_Finish_イベント_0()
```

### MM_M085_E0715_C

Texts: `e0715`. On map 85, Medical Research Lab, with its terminal.

`/Game/Blueprints/Event/Script/MainMission/M085/MM_M085_E0715.MM_M085_E0715_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M085_E0730_C

Belongs to quest 94, *Escort the Prime Minister*. Texts: `e0730`. On map 85, Medical Research Lab, with its terminal.

`/Game/Blueprints/Event/Script/MainMission/M085/MM_M085_E0730.MM_M085_E0730_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M085_E0730_ready_C

Quest 94, *Escort the Prime Minister*. Texts: `e0730`. On map 85, Medical Research Lab, with its terminal.

`/Game/Blueprints/Event/Script/MainMission/M085/MM_M085_E0730_ready.MM_M085_E0730_ready_C`, a kind of `BP_EventMissionBase_Direct_C`.

```lua
EvtDis_Finish_Complete()
SoriRot()
```

### MM_M085_E0735_C

Texts: `e0735`. On map 85, Medical Research Lab, with its terminal.

`/Game/Blueprints/Event/Script/MainMission/M085/MM_M085_E0735.MM_M085_E0735_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M085_E0740_C

Texts: `e0740`. On map 85, Medical Research Lab, with its terminal.

`/Game/Blueprints/Event/Script/MainMission/M085/MM_M085_E0740.MM_M085_E0740_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M085_E2410_C

Quest 108, *Investigate the Anomalies in Tokyo*. Texts: `e2410`. On map 85, Medical Research Lab, with its terminal.

`/Game/Blueprints/Event/Script/MainMission/M085/MM_M085_E2410.MM_M085_E2410_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
EvtDis_Finish_Entry()
```

### MM_M085_E2420_C

Texts: `e2420`. On map 85, Medical Research Lab, with its terminal.

`/Game/Blueprints/Event/Script/MainMission/M085/MM_M085_E2420.MM_M085_E2420_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M085_E2435_C

Quest 108, *Investigate the Anomalies in Tokyo*. Texts: `e2435`. On map 85, Medical Research Lab, with its terminal.

`/Game/Blueprints/Event/Script/MainMission/M085/MM_M085_E2435.MM_M085_E2435_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
EvtDis_Finish_Complete()
```

### MM_M085_E2445_C

Quest 109, *Investigate the Salt Incidents*. Texts: `e2445`. On map 85, Medical Research Lab, with its terminal.

`/Game/Blueprints/Event/Script/MainMission/M085/MM_M085_E2445.MM_M085_E2445_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
EvtDis_Finish_Entry()
```

### MM_M085_E2575_Direct_C

Texts: `e2575`. On map 85, Medical Research Lab, with its terminal.

`/Game/Blueprints/Event/Script/MainMission/M085/MM_M085_E2575_Direct.MM_M085_E2575_Direct_C`, a kind of `BP_EventMissionBase_Direct_C`.

```lua
PlayTimeline_TurnIchiro()
```

### MM_M085_E2600_C

Quest 111, *Rescue Miyazu Atsuta*. Texts: `e2600`. On map 85, Medical Research Lab, with its terminal.

`/Game/Blueprints/Event/Script/MainMission/M085/MM_M085_E2600.MM_M085_E2600_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
EvtDis_Finish_Entry()
```

### MM_M085_E2660_C

Quest 112, *Investigate Jozoji Temple*. Texts: `e2660`. On map 85, Medical Research Lab, with its terminal.

`/Game/Blueprints/Event/Script/MainMission/M085/MM_M085_E2660.MM_M085_E2660_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
EvtDis_Finish_Entry()
```

### MM_M085_E2688_C

Quest 113, *Qadištu Showdown*. Texts: `e2688`. On map 85, Medical Research Lab, with its terminal.

`/Game/Blueprints/Event/Script/MainMission/M085/MM_M085_E2688.MM_M085_E2688_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
EvtDis_Finish_Complete()
EvtDis_Finish_Entry()
```

### MM_M085_E2955_C

Texts: `e2953`, `e2955`. On map 85, Medical Research Lab, with its terminal.

`/Game/Blueprints/Event/Script/MainMission/M085/MM_M085_E2955.MM_M085_E2955_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M085_E2960_C

Texts: `e2960`. On map 85, Medical Research Lab, with its terminal.

`/Game/Blueprints/Event/Script/MainMission/M085/MM_M085_E2960.MM_M085_E2960_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M085_Foothold_C

Texts: `FootholdMessage`. On map 85, Medical Research Lab, with its terminal.

`/Game/Blueprints/Event/Script/MainMission/M085/MM_M085_Foothold.MM_M085_Foothold_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
EndMoved()
```

### MM_M087_E2490_C

Texts: `e2490`. On map 87, Jozoji.

`/Game/Blueprints/Event/Script/MainMission/M087/MM_M087_E2490.MM_M087_E2490_C`, a kind of `BP_EventMissionBase_HitAction_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M088_E0602_Ichiro_C

Texts: `e0602`. On map 88, The room of the demons' summit (Shiva's space).

`/Game/Blueprints/Event/Script/MainMission/M088/MM_M088_E0602_Ichiro.MM_M088_E0602_Ichiro_C`, a kind of `BP_EventMissionBase_C`.

```lua
CloseMsgWindow()
CameraFocus()
```

### MM_M088_E0602_Khons_C

Texts: `e0602`. On map 88, The room of the demons' summit (Shiva's space).

`/Game/Blueprints/Event/Script/MainMission/M088/MM_M088_E0602_Khons.MM_M088_E0602_Khons_C`, a kind of `BP_EventMissionBase_C`.

```lua
CameraFocus()
CloseMsgWindow()
```

### MM_M088_E0602_Koshimizu_C

Texts: `e0602`. On map 88, The room of the demons' summit (Shiva's space).

`/Game/Blueprints/Event/Script/MainMission/M088/MM_M088_E0602_Koshimizu.MM_M088_E0602_Koshimizu_C`, a kind of `BP_EventMissionBase_C`.

```lua
CloseMsgWindow()
CameraFocus()
```

### MM_M088_E0602_Odin_C

Texts: `e0602`. On map 88, The room of the demons' summit (Shiva's space).

`/Game/Blueprints/Event/Script/MainMission/M088/MM_M088_E0602_Odin.MM_M088_E0602_Odin_C`, a kind of `BP_EventMissionBase_C`.

```lua
CameraFocus()
CloseMsgWindow()
```

### MM_M088_E0602_Stop_C

Texts: `e0602`. On map 88, The room of the demons' summit (Shiva's space).

`/Game/Blueprints/Event/Script/MainMission/M088/MM_M088_E0602_Stop.MM_M088_E0602_Stop_C`, a kind of `BP_EventMissionBase_Direct_C`.

```lua
MoveEnd()
EndMoved_1_1_1()
```

### MM_M088_E0602_Vasuki_C

Texts: `e0602`. On map 88, The room of the demons' summit (Shiva's space).

`/Game/Blueprints/Event/Script/MainMission/M088/MM_M088_E0602_Vasuki.MM_M088_E0602_Vasuki_C`, a kind of `BP_EventMissionBase_C`.

```lua
CloseMsgWindow()
CameraFocus()
```

### MM_M088_E0602_Yuzuru_C

Texts: `e0602`. On map 88, The room of the demons' summit (Shiva's space).

`/Game/Blueprints/Event/Script/MainMission/M088/MM_M088_E0602_Yuzuru.MM_M088_E0602_Yuzuru_C`, a kind of `BP_EventMissionBase_C`.

```lua
CameraFocus()
CloseMsgWindow()
```

### MM_M088_E0602_Zeus_C

Texts: `e0602`. On map 88, The room of the demons' summit (Shiva's space).

`/Game/Blueprints/Event/Script/MainMission/M088/MM_M088_E0602_Zeus.MM_M088_E0602_Zeus_C`, a kind of `BP_EventMissionBase_C`.

```lua
CloseMsgWindow()
CameraFocus()
```

### MM_M092_E0476_C

Texts: `e0476`, `e2240`. On map 92, Jouin High School, attacked, inside.

`/Game/Blueprints/Event/Script/MainMission/M092/MM_M092_E0476.MM_M092_E0476_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
MoveEnd()
NPC出現()
```

### MM_M092_E2186_Direct_C

Texts: `e2186`. On map 92, Jouin High School, attacked, inside.

`/Game/Blueprints/Event/Script/MainMission/M092/MM_M092_E2186_Direct.MM_M092_E2186_Direct_C`, a kind of `BP_EventMissionBase_Direct_C`.

```lua
MoveEnd()
```

### MM_M092_E2190_hit_C

Texts: `e2190`. On map 92, Jouin High School, attacked, inside.

`/Game/Blueprints/Event/Script/MainMission/M092/MM_M092_E2190_hit.MM_M092_E2190_hit_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M092_E2251_hit_C

On map 92, Jouin High School, attacked, inside.

`/Game/Blueprints/Event/Script/MainMission/M092/MM_M092_E2251_hit.MM_M092_E2251_hit_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M092_EM100_C

On map 92, Jouin High School, attacked, inside.

`/Game/Blueprints/Event/Script/MainMission/M092/MM_M092_EM100.MM_M092_EM100_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
End Mission()
```

### MM_M092_EM101__C

On map 92, Jouin High School, attacked, inside. Battle 63.

`/Game/Blueprints/Event/Script/MainMission/M092/MM_M092_EM101_.MM_M092_EM101__C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
MovAct()
OnDestroyed_イベント_0(DestroyedActor: Actor)
BattleStandby()
EndBattle_イベント_1()
End Mission()
```

### MM_M092_EM102__C

Texts: `e2200`. On map 92, Jouin High School, attacked, inside. Battle 56.

`/Game/Blueprints/Event/Script/MainMission/M092/MM_M092_EM102_.MM_M092_EM102__C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
OnDestroyed_イベント_0(DestroyedActor: Actor)
BattleStandby()
End Mission()
EndBattle_イベント_0()
```

### MM_M092_EM104_C

Texts: `e2230`. On map 92, Jouin High School, attacked, inside. Battle 58.

`/Game/Blueprints/Event/Script/MainMission/M092/MM_M092_EM104.MM_M092_EM104_C`, a kind of `BP_EventMissionBase_HitAction_C`.

```lua
OnDestroyed_イベント_0(DestroyedActor: Actor)
EndBattle_イベント_0()
BattleStandby()
End Mission()
```

### MM_M092_EM105__C

On map 92, Jouin High School, attacked, inside.

`/Game/Blueprints/Event/Script/MainMission/M092/MM_M092_EM105_.MM_M092_EM105__C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
End Mission()
```

### MM_M092_EM105_1_C

On map 92, Jouin High School, attacked, inside. Battle 62.

`/Game/Blueprints/Event/Script/MainMission/M092/MM_M092_EM105_1.MM_M092_EM105_1_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
TaoTurn()
OnDestroyed_イベント_0(DestroyedActor: Actor)
End Mission()
EndBattle_イベント_0()
```

### MM_M092_EM106__C

On map 92, Jouin High School, attacked, inside. Battle 66.

`/Game/Blueprints/Event/Script/MainMission/M092/MM_M092_EM106_.MM_M092_EM106__C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
PlaReturn()
MoveEnd()
OnDestroyed_イベント_0(DestroyedActor: Actor)
BattleStandby()
EndBattle_イベント_0()
End Mission()
```

### MM_M092_EM107__C

Texts: `e2200`. On map 92, Jouin High School, attacked, inside. Battle 57.

`/Game/Blueprints/Event/Script/MainMission/M092/MM_M092_EM107_.MM_M092_EM107__C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
OnDestroyed_イベント_0(DestroyedActor: Actor)
BattleStandbay()
EndBattle_イベント_0()
End Mission()
```

### MM_M092_EM108__C

On map 92, Jouin High School, attacked, inside. Battle 59.

`/Game/Blueprints/Event/Script/MainMission/M092/MM_M092_EM108_.MM_M092_EM108__C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
OnDestroyed_イベント_0(DestroyedActor: Actor)
BattleStandbay()
EndBattle_イベント_1()
End Mission()
```

### MM_M092_EM109_a_C

Texts: `mm_em0109`. On map 92, Jouin High School, attacked, inside. Battle 64.

`/Game/Blueprints/Event/Script/MainMission/M092/MM_M092_EM109_a.MM_M092_EM109_a_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
EndMission()
カスタムイベント_0()
OnDestroyed_イベント_0(DestroyedActor: Actor)
BattleStandby()
```

### MM_M092_EM109_b_C

Texts: `mm_em0109`. On map 92, Jouin High School, attacked, inside.

`/Game/Blueprints/Event/Script/MainMission/M092/MM_M092_EM109_b.MM_M092_EM109_b_C`, a kind of `BP_EventMissionBase_C`.

```lua
CloseMsgWindow()
CameraFocus()
TalkStart()
EndMission()
```

### MM_M092_EM110_C

On map 92, Jouin High School, attacked, inside. Battle 61.

`/Game/Blueprints/Event/Script/MainMission/M092/MM_M092_EM110.MM_M092_EM110_C`, a kind of `BP_EventMissionBase_HitAction_C`.

```lua
End Event()
OnDestroyed_イベント_0(DestroyedActor: Actor)
BattleStandby()
EndBattle_イベント_0()
End Talk()
```

### MM_M092_EM111_C

On map 92, Jouin High School, attacked, inside. Battle 65.

`/Game/Blueprints/Event/Script/MainMission/M092/MM_M092_EM111.MM_M092_EM111_C`, a kind of `BP_EventMissionBase_HitAction_C`.

```lua
EndMission2()
カスタムイベント_0(DestroyedActor: Actor)
OnDestroyed_イベント_0(DestroyedActor: Actor)
EndBattle_イベント_1()
HaveItemNotPass()
NotPassItem()
PassItem()
EndBattle_イベント_0()
End Mission()
```

### MM_M092_EM112__C

On map 92, Jouin High School, attacked, inside. Battle 60.

`/Game/Blueprints/Event/Script/MainMission/M092/MM_M092_EM112_.MM_M092_EM112__C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
カスタムイベント_1(DestroyedActor: Actor)
カスタムイベント_0(DestroyedActor: Actor)
OnDestroyed_イベント_0(DestroyedActor: Actor)
CustomEvent_3()
CustomEvent_2()
CustomEvent_1()
Battle3()
Battle2()
Battle1()
End Mission()
```

### MM_M092_Npc_0_C

Texts: `npc_m092`. On map 92, Jouin High School, attacked, inside.

`/Game/Blueprints/Event/Script/MainMission/M092/MM_M092_Npc_0.MM_M092_Npc_0_C`, a kind of `BP_EventMissionBase_HitAction_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
ReturnE2245()
E2245()
MoveEnd()
End Mission()
CloseMsgWindow()
CameraFocus()
```

### MM_M094_E1002_C

Texts: `e1001`. On map 94, Empyrean Throne Room.

`/Game/Blueprints/Event/Script/MainMission/M094/MM_M094_E1002.MM_M094_E1002_C`, a kind of `BP_EventMissionBase_C`.

```lua
OnDestroyed_イベント_1(DestroyedActor: Actor)
```

### MM_M094_E3372_C

Texts: `e1001`. On map 94, Empyrean Throne Room.

`/Game/Blueprints/Event/Script/MainMission/M094/MM_M094_E3372.MM_M094_E3372_C`, a kind of `BP_EventMissionBase_C`.

```lua
OnDestroyed_イベント_1(DestroyedActor: Actor)
```

### BP_EventSave_M096_Direct_C

On map 96, Ending "Law".

`/Game/Blueprints/Event/Script/MainMission/M096/BP_EventSave_M096_Direct.BP_EventSave_M096_Direct_C`, a kind of `BP_EventMissionBase_Direct_C`.

```lua
EndEvent()
```

### MM_M0101_E0436_Direct_C

Quest 92, *Eliminate Lahmu*. On map 101, Jouin High School, attacked, outside.

`/Game/Blueprints/Event/Script/MainMission/M101/MM_M0101_E0436_Direct.MM_M0101_E0436_Direct_C`, a kind of `BP_EventMissionBase_Direct_C`.

```lua
EvtDis_Finish_イベント_0()
```

### MM_M115_E2140_C

Texts: `e2140`. On map 115, The protagonist's room.

`/Game/Blueprints/Event/Script/MainMission/M115/MM_M115_E2140.MM_M115_E2140_C`, a kind of `BP_EventMissionBase_C`.

```lua
NextEvent()
```

### MM_M115_MapChange_C

Texts: `LMapRoadClosed`. On map 115, The protagonist's room.

`/Game/Blueprints/Event/Script/MainMission/M115/MM_M115_MapChange.MM_M115_MapChange_C`, a kind of `BP_EventMissionBase_C`.

```lua
GateOpenCheck()
```

### MM_M203_E2718_Direct_C

Texts: `e2718`. On map 203, Serpent's Grave.

`/Game/Blueprints/Event/Script/MainMission/M203/MM_M203_E2718_Direct.MM_M203_E2718_Direct_C`, a kind of `BP_EventMissionBase_Direct_C`.

```lua
MotionLoop()
ChangeMaterial(Table: DataTable, Actor: Actor)
ChangeMaterialCore(Mesh: MeshComponent, DataTable: DataTable, UseColor: boolean, Color: LinearColor)
```

### MM_M203_E3354_C

On map 203, Serpent's Grave.

`/Game/Blueprints/Event/Script/MainMission/M203/MM_M203_E3354.MM_M203_E3354_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### EM_M061_DevilTalk_C

Texts: `em0015`. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/MainMission_M061/EM_M061_DevilTalk.EM_M061_DevilTalk_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
BattleEnd()
OnDestroyed_イベント_0(DestroyedActor: Actor)
CameraMove()
Dev059_Move1()
EvtDis_FinishComplete()
EvtDis_Finish()
MoveFinish()
Dev059_Move2()
PL_Move()
```

### EM_M061_EM0021_C

Texts: `em0021`. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/MainMission_M061/EM_M061_EM0021.EM_M061_EM0021_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
StopShake()
CameraShake()
StartEffect()
```

### EM_M061_Foothold_C

Texts: `npc_m061`. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/MainMission_M061/EM_M061_Foothold.EM_M061_Foothold_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### EM_M061_GenericTutorial_C

On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/MainMission_M061/EM_M061_GenericTutorial.EM_M061_GenericTutorial_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
EndText()
EndCamera()
TextOpen()
ChangeCamera()
EndEvent()
```

### EM_M061_MimanTutorial_C

Texts: `em0018`. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/MainMission_M061/EM_M061_MimanTutorial.EM_M061_MimanTutorial_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### EM_M061_MimanTutorial_Stop_C

Texts: `em0018`. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/MainMission_M061/EM_M061_MimanTutorial_Stop.EM_M061_MimanTutorial_Stop_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
EndMoved()
```

### EM_M061_PlayGoStop_C

On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/MainMission_M061/EM_M061_PlayGoStop.EM_M061_PlayGoStop_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
EndMoved()
```

### EM_M061_Q0010_C

Quest 85, *The Lay of the Land*. Texts: `em0010`. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/MainMission_M061/EM_M061_Q0010.EM_M061_Q0010_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
MoveEnd2()
MoveEnd()
EvtDis_Finish_イベント_0()
StartMission()
EndMission()
```

### EM_M061_Q0011B_C

Texts: `e0260`, `em0011`, `e2015`. On map 61, Da'at: Minato. Battle 56.

`/Game/Blueprints/Event/Script/MainMission_M061/EM_M061_Q0011B.EM_M061_Q0011B_C`, a kind of `BP_EventMissionBase_Direct_C`.

```lua
End Mission()
```

### EM_M061_Q0013_C

Texts: `em0013`. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/MainMission_M061/EM_M061_Q0013.EM_M061_Q0013_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
MoveEnd()
```

### EM_M061_Q0019_C

On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/MainMission_M061/EM_M061_Q0019.EM_M061_Q0019_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
Evt_FinishComplete()
StartMission()
EndMission()
```

### EM_M061_TutorialMagatsuhiCrystal_C

Texts: `em0022`. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/MainMission_M061/EM_M061_TutorialMagatsuhiCrystal.EM_M061_TutorialMagatsuhiCrystal_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### EM_M061_TutorialMagatsuhiDevil_C

Texts: `e2009`. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/MainMission_M061/EM_M061_TutorialMagatsuhiDevil.EM_M061_TutorialMagatsuhiDevil_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### EM_M061_TutorialMagatsuka_C

Texts: `em0012`. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/MainMission_M061/EM_M061_TutorialMagatsuka.EM_M061_TutorialMagatsuka_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### EM_M061_TutorialMagatsuro_C

Texts: `e2008`. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/MainMission_M061/EM_M061_TutorialMagatsuro.EM_M061_TutorialMagatsuro_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### EM_M061_TutorialNavi02_C

Texts: `em0017`. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/MainMission_M061/EM_M061_TutorialNavi02.EM_M061_TutorialNavi02_C`, a kind of `BP_EventMissionBase_Direct_C`.

```lua
MoveEnd()
```

### EM_M061_TutorialSkyView_C

Texts: `e2005`. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/MainMission_M061/EM_M061_TutorialSkyView.EM_M061_TutorialSkyView_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### EM_M061_TutorialSlash_C

Texts: `em0016`. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/MainMission_M061/EM_M061_TutorialSlash.EM_M061_TutorialSlash_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### EM_M061_TutorialUniqueSymbol_C

Texts: `em0020`. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/MainMission_M061/EM_M061_TutorialUniqueSymbol.EM_M061_TutorialUniqueSymbol_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M061_E0242_C

Texts: `e0242`. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/MainMission_M061/MM_M061_E0242.MM_M061_E0242_C`, a kind of `BP_EventMissionBase_Direct_C`.

```lua
FocusEnd()
EndEvent()
StartTutorial()
```

### MM_M061_E0243_C

Texts: `e0251`. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/MainMission_M061/MM_M061_E0243.MM_M061_E0243_C`, a kind of `BP_EventMissionBase_Direct_C`.

```lua
OnDestroyed_イベント_0(DestroyedActor: Actor)
```

### MM_M061_E0250_C

Texts: `e0250`, `em0014`. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/MainMission_M061/MM_M061_E0250.MM_M061_E0250_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
MoveEnd2()
OnDestroyed_イベント_1(DestroyedActor: Actor)
MoveEnd()
```

### MM_M061_E0250_2_C

Texts: `em0014`. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/MainMission_M061/MM_M061_E0250_2.MM_M061_E0250_2_C`, a kind of `BP_EventMissionBase_Direct_C`.

```lua
OnDestroyed_イベント_0(DestroyedActor: Actor)
```

### MM_M061_E0251_hit_C

Texts: `e0250`. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/MainMission_M061/MM_M061_E0251_hit.MM_M061_E0251_hit_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
OnDestroyed_イベント_1(DestroyedActor: Actor)
MoveEnd()
```

### MM_M061_E2006_Hit_C

Texts: `e2005`. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/MainMission_M061/MM_M061_E2006_Hit.MM_M061_E2006_Hit_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
MoveEnd()
```

### MM_M061_E2019_Hit_C

On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/MainMission_M061/MM_M061_E2019_Hit.MM_M061_E2019_Hit_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M061_E2610_C

Texts: `e2610`. On map 61, Da'at: Minato. Battle 242.

`/Game/Blueprints/Event/Script/MainMission_M061/MM_M061_E2610.MM_M061_E2610_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
EndBattle_イベント_0()
OnDestroyed_イベント_0(DestroyedActor: Actor)
```

### MM_M061_E2611_C

Texts: `e2610`. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/MainMission_M061/MM_M061_E2611.MM_M061_E2611_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
EndMoved()
```

### MM_M061_E2620_C

Texts: `e2620`. On map 61, Da'at: Minato. Battle 56.

`/Game/Blueprints/Event/Script/MainMission_M061/MM_M061_E2620.MM_M061_E2620_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M061_E2621_C

On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/MainMission_M061/MM_M061_E2621.MM_M061_E2621_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M061_E2625_Direct_C

Quest 111, *Rescue Miyazu Atsuta*. Texts: `e2625`. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/MainMission_M061/MM_M061_E2625_Direct.MM_M061_E2625_Direct_C`, a kind of `BP_EventMissionBase_Direct_C`.

```lua
EvtDis_Finish_Complete()
FocusMissionEnd()
```

### MM_M061_E2626_C

Texts: `npc_m061`. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/MainMission_M061/MM_M061_E2626.MM_M061_E2626_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
EndMoved()
```

### MM_M061_EM0025_C

Texts: `em0025`. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/MainMission_M061/MM_M061_EM0025.MM_M061_EM0025_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M061_EM0026_C

Quest 85, *The Lay of the Land*. Texts: `em0026`. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/MainMission_M061/MM_M061_EM0026.MM_M061_EM0026_C`, a kind of `BP_EventMissionBase_Direct_C`.

```lua
EvtDis_Finish_Complete()
MissionCompleteEnd()
E2019_Event()
```

### MM_M061_EM0027_C

Quest 4, *The Angel's Trail*. Texts: `em0027`. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/MainMission_M061/MM_M061_EM0027.MM_M061_EM0027_C`, a kind of `BP_EventMissionBase_Direct_C`.

```lua
FocusMissionEnd()
move2()
EvtDis_Finish_イベント_0()
MoveFinish()
ReverseRot()
```

### MM_M061_EM0028_C

Quest 4, *The Angel's Trail*. Texts: `e2020`, `em0028`, `e0325`. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/MainMission_M061/MM_M061_EM0028.MM_M061_EM0028_C`, a kind of `BP_EventMissionBase_HitAction_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
CloseMsgWindow()
CameraFocus()
FoucusEnd()
```

### MM_M061_EM0181_C

Texts: `em0181`. On map 61, Da'at: Minato. Battle 132.

`/Game/Blueprints/Event/Script/MainMission_M061/MM_M061_EM0181.MM_M061_EM0181_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M061_EM0182_C

Texts: `em0182`. On map 61, Da'at: Minato. Battle 132.

`/Game/Blueprints/Event/Script/MainMission_M061/MM_M061_EM0182.MM_M061_EM0182_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
OnDestroyed_イベント_1(DestroyedActor: Actor)
MoveEnd()
```

### MM_M200_EN0100_C

Texts: `e2028`. On map 200, Behind a boss battle, for general use.

`/Game/Blueprints/Event/Script/MainMission_M061/MM_M200_EN0100.MM_M200_EN0100_C`, a kind of `BP_EventMissionBase_Direct_C`.

```lua
EvtDis_Finish_Complete()
FoucusEnd()
```

### BPI_EventMiman_C

Answered by `BP_EventMiman`.

`/Game/Blueprints/Event/Script/Miman/BPI_EventMiman.BPI_EventMiman_C`, a kind of `Interface`.

```lua
BPI_ShowAgainMiman()
BPI_HideMiman()
BPI_UpdateIconView()
```

### BP_EventMiman_C

Texts: `MimanMessage`.

`/Game/Blueprints/Event/Script/Miman/BP_EventMiman.BP_EventMiman_C`, a kind of `BP_EventMissionBase_C`.

```lua
OnMontageEnded_(Montage: AnimMontage, bInterrupted: boolean)
Func5()
Func4()
Func1()
Func3()
Func2()
ShiftCameraCheck() -> Shift: boolean, Rotate: Rotator
AddGardenPoint()
CheckMimanFoundNum()
```

### BP_EventMiman_Answer_C

Texts: `MimanAnswerMessage`.

`/Game/Blueprints/Event/Script/Miman/BP_EventMiman_Answer.BP_EventMiman_Answer_C`, a kind of `BP_EventMissionBase_C`.

```lua
OpenDaath5()
CancelTalk()
NoMakka()
OpenMiman()
EndTalk()
OpenDaath4()
OpenDaath3()
OpenDaath2()
OpenDaath1()
TalkStart()
```

### BP_AutoRotateFocus_C

Turns the player and the camera to somebody who begins to talk.

`/Game/Blueprints/Event/Script/ScriptManager/BP_AutoRotateFocus.BP_AutoRotateFocus_C`, a kind of `Actor`.

```lua
Start()
End()
SetInitialize(Npc: Actor, ScriptActor: Actor, IsRotate: boolean, Height: number, ArmLength: number, FieldOfView: number, GazeTarget: name)
GetFinish() -> IsFinish: boolean
SetOverrideGazeTarget(UseOverrideTargetLocation: boolean, OverrideTargetLocation: Vector)
```

### BP_EventScriptCamera_C

A camera a script sets.

`/Game/Blueprints/Event/Script/ScriptManager/BP_EventScriptCamera.BP_EventScriptCamera_C`, a kind of `Actor`.

```lua
CheckStart(Delay: number)
InitializeCore(ArmLength: number, FieldOfView: number, BlendTime: number, CameraRot: number)
CheckFinish(Delay: number)
Initialize(ArmLength: number, FieldOfView: number, BlendTime: number, CameraRot: number)
Finalize(BlendTime: number)
ReturnCamera(BlendTime: number)
MovePosition(Location: Vector, Time: number)
SetKeyFree(KeyFree: boolean)
GetRotateScale(Axis: E_AXIS_MAPPING_TYPE) -> RotateScale: number
CheckMouseButtonDown()
GetMouseAxis(AxisMapping: E_AXIS_MAPPING_TYPE) -> Axis: number
```

### BP_EventScriptFade_C

The fade a script makes.

`/Game/Blueprints/Event/Script/ScriptManager/BP_EventScriptFade.BP_EventScriptFade_C`, a kind of `Actor`.

```lua
SetFade(FirstColor: LinearColor, FinalColor: LinearColor, Time: number)
FadeInBlack(Time: number)
FadeOutBlack(Time: number)
FadeInWhite(Time: number)
FadeOutWhite(Time: number)
SetAdditiveMode(Additive: boolean)
```

### BP_JakyoEvent_C

What is said in the World of Shadows as the player comes in, by what happened since.

`/Game/Blueprints/Event/Script/ShopEvent/BP_JakyoEvent.BP_JakyoEvent_C`, a kind of `Actor`.

```lua
EvtDis_Finish_Entry_New()
EvtDis_Finish_Entry()
Play(SophiaActor: Actor)
```

### BP_ShopAfterEvent_C

The scene after the first visit to the shop.

`/Game/Blueprints/Event/Script/ShopEvent/BP_ShopAfterEvent.BP_ShopAfterEvent_C`, a kind of `Actor`.

```lua
Play()
return()
```

### BP_ShopEvent_C

What Gustave says as the player comes to the shop, and the gifts for the Miman.

`/Game/Blueprints/Event/Script/ShopEvent/BP_ShopEvent.BP_ShopEvent_C`, a kind of `Actor`.

```lua
Play()
return()
```

### BP_StatueLvUp_C

Texts: `StatueLvUpMessage`.

`/Game/Blueprints/Event/Script/StatueLvUp/BP_StatueLvUp.BP_StatueLvUp_C`, a kind of `BP_EventMissionBase_C`.

```lua
EndStatueEvent()
```

### MM_EM2330_C

Quest 181, *Heroes of the Celts*. Texts: `mm_em2330`.

`/Game/Blueprints/Event/Script/SubMission/Garden/MM_EM2330.MM_EM2330_C`, a kind of `BP_GardenEventMissionBase_C`.

```lua
Evt_Finish()
FocusFinish_Event()
StartFirstTalk()
EndTalk()
StartEntryTalk()
```

### MM_EM2350_C

Quest 183, *Rascal of the Norse*.

`/Game/Blueprints/Event/Script/SubMission/Garden/MM_EM2350.MM_EM2350_C`, a kind of `BP_GardenEventMissionBase_C`.

```lua
Evt_Finish()
FocusMissionEnd()
```

### MM_EM2570_C

Quest 205, *Goddesses of Fate*. Texts: `mm_em2570`.

`/Game/Blueprints/Event/Script/SubMission/Garden/MM_EM2570.MM_EM2570_C`, a kind of `BP_GardenEventMissionBase_C`.

```lua
Evt_Finish()
FocusFinish_Event()
```

### MM_EM2571_C

Quest 205, *Goddesses of Fate*. Texts: `mm_em2570`.

`/Game/Blueprints/Event/Script/SubMission/Garden/MM_EM2571.MM_EM2571_C`, a kind of `BP_GardenEventMissionBase_C`.

```lua
Evt_Finish()
FocusFinish_Event()
```

### MM_EM2572_C

Quest 205, *Goddesses of Fate*. Texts: `mm_em2570`.

`/Game/Blueprints/Event/Script/SubMission/Garden/MM_EM2572.MM_EM2572_C`, a kind of `BP_GardenEventMissionBase_C`.

```lua
Evt_Finish()
FocusFinish_Event()
```

### MM_EM2580_C

Quest 206, *Will of the Samurai*. Texts: `mm_em2580`.

`/Game/Blueprints/Event/Script/SubMission/Garden/MM_EM2580.MM_EM2580_C`, a kind of `BP_GardenEventMissionBase_C`.

```lua
Evt_Finish()
EndTalk()
FocusMissionEnd()
```

### MM_M060_EM2351_C

Quest 183, *Rascal of the Norse*. Texts: `mm_em2030`, `mm_em2350`. On map 60, Da'at: Taito. Battle 178.

`/Game/Blueprints/Event/Script/SubMission/Garden/MM_M060_EM2351.MM_M060_EM2351_C`, a kind of `BP_EventMissionBase_HitAction_C`.

```lua
Evt_FinishComplete()
EvtDis_FinishComplete()
EvtDis_Finish()
Roki_StartRotate()
BattleStandBy()
BattleEnd()
OnDestroyed_イベント_0(DestroyedActor: Actor)
CameraFocus()
PlayerTeleportFunc(NewParam: integer)
```

### MM_M060_EM2352_C

Belongs to quest 183, *Rascal of the Norse*. Texts: `mm_em2350`. On map 60, Da'at: Taito.

`/Game/Blueprints/Event/Script/SubMission/Garden/MM_M060_EM2352.MM_M060_EM2352_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M016_EM1450_C

Quest 47, *A Plot Revealed*. Texts: `mm_em1450`. On map 16, Empyrean.

`/Game/Blueprints/Event/Script/SubMission/M016/MM_M016_EM1450.MM_M016_EM1450_C`, a kind of `BP_EventMissionBase_C`.

```lua
EndBattle_イベント_0()
OnDestroyed_イベント_0(DestroyedActor: Actor)
Evt_Finish()
Evt_FinishComplete()
CamShake()
BattleStandby()
PartyJoin()
EndMission()
TalkStart()
ResultFadeFunc()
```

### MM_M016_EM1480_C

Quest 50, *The Seraph's Return*. Texts: `mm_em1480`. On map 16, Empyrean.

`/Game/Blueprints/Event/Script/SubMission/M016/MM_M016_EM1480.MM_M016_EM1480_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_Finish()
Evt_FinishComplete()
CloseMsgWindow()
CameraFocus()
EntryFlagOn()
EndMission()
TalkStart()
```

### MM_M016_EM1490_C

Quest 51, *The Red Dragon's Invitation*. Texts: `mm_em1490`. On map 16, Empyrean.

`/Game/Blueprints/Event/Script/SubMission/M016/MM_M016_EM1490.MM_M016_EM1490_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_Finish()
Evt_FinishComplete()
CloseMsgWindow()
CameraFocus()
EntryFlagOn()
EndMission()
TalkStart()
```

### MM_M016_EM1500_C

Quest 52, *The Compassionate Queen*. Texts: `mm_em1500`. On map 16, Empyrean.

`/Game/Blueprints/Event/Script/SubMission/M016/MM_M016_EM1500.MM_M016_EM1500_C`, a kind of `BP_EventMissionBase_C`.

```lua
EndBattle_イベント_0()
OnDestroyed_イベント_0(DestroyedActor: Actor)
Evt_Finish()
Evt_FinishComplete()
BattleStart()
EndMission()
TalkStart()
RecultFadeFunc()
```

### MM_M016_EM1530_C

Belongs to quest 55, *A Universe in Peril*. Texts: `mm_em1530`. On map 16, Empyrean.

`/Game/Blueprints/Event/Script/SubMission/M016/MM_M016_EM1530.MM_M016_EM1530_C`, a kind of `BP_EventMissionBase_C`.

```lua
OnDestroyed_イベント_1(DestroyedActor: Actor)
```

### MM_M016_EM1531_C

Quest 55, *A Universe in Peril*. Texts: `mm_em1530`. On map 16, Empyrean. Battle 88.

`/Game/Blueprints/Event/Script/SubMission/M016/MM_M016_EM1531.MM_M016_EM1531_C`, a kind of `BP_EventMissionBase_Direct_C`.

```lua
EvtDis_Finish_イベント_1()
EvtDis_Finish_イベント_0()
PlaMove()
MoveFinish()
OnDestroyed_イベント_0(DestroyedActor: Actor)
BattleStandby()
ReturnMap()
ReSelect()
EndBattle_イベント_0()
```

### MM_M030_AddVirtualTrainer_C

Texts: `mm_em2180`. On map 30, Tokyo Diet Building.

`/Game/Blueprints/Event/Script/SubMission/M030/MM_M030_AddVirtualTrainer.MM_M030_AddVirtualTrainer_C`, a kind of `BP_EventMissionBase_C`.

```lua
SelectCancel()
ConfluentEvent()
EndTalk()
StartRepeatTalk()
StartFirstTalk()
CancelToSelectBattle()
OnDestroyed_Encount(DestroyedActor: Actor)
RushBattleReady(IsChallengeMode: boolean)
StartChallengeMode()
StartOriginalMode()
AfterSelectBattle()
OpenModeSelectWindow()
OpenBossRushSelectWindow()
PrepareBossRushSelect()
ReturnGameEvent_AllClear()
Check_Hard999AllClear()
ReturnGameEvent_Prise()
CheckAfterTalk()
EndRushBattle_Event()
TickModeSelect()
TickBossRushSelect()
CreateSelectsFromDataTable()
GetSelectInput_Button(MaxSelect: integer) -> InputButton: integer
MoveSelectCursor(MaxSelect: integer) -> Moved: boolean
SetMsgCursorPos(NewIndex: integer, MaxSelect: integer)
Set_SelectedBattle_HelpText()
MWUpdateAuto() -> IsAuto: boolean
GetSelectInput_Cursor() -> InputNum: integer, IsTrigger: boolean
```

### MM_M030_EM1769_C

Belongs to quest 166, *Training: Minato*. Texts: `mm_em1769`, `mm_em2600`, `mm_em2610`. On map 30, Tokyo Diet Building.

`/Game/Blueprints/Event/Script/SubMission/M030/MM_M030_EM1769.MM_M030_EM1769_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_Finish()
Evt_FinishComplete()
CloseMsgWindow()
CameraFocus()
ExitTalk()
BattleCommand()
FullCommand()
NotClear()
Announce()
TalkStart()
EndMission()
HannyoTalk()
EventTalkStart()
QuestTalkEnd()
QuestTalkStart()
OnDestroyed_イベント_0(DestroyedActor: Actor)
BattleStandby()
VirtualBattleStart()
MephistJoin()
EndJoinTalk()
JoinTalkStart()
StartUtsusemiTalk(event_no: integer)
Check DLCFlags(Flags: list of name) -> Flags: list of name, Open: boolean
CheckRequestTalk() -> QuestNum: integer
CheckUtsusemiTalk() -> event_no: integer
```

### MM_M030_EM1770_C

Quest 81, *The Doctor's Last Wish*. Texts: `mm_em1770`. On map 30, Tokyo Diet Building.

`/Game/Blueprints/Event/Script/SubMission/M030/MM_M030_EM1770.MM_M030_EM1770_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
FocusMissionEnd()
CloseMsgWindow()
EndMission()
TalkStart()
```

### MM_M030_EM1780_C

Quest 82, *The Rage of a Queen*. Texts: `mm_em1780`. On map 30, Tokyo Diet Building.

`/Game/Blueprints/Event/Script/SubMission/M030/MM_M030_EM1780.MM_M030_EM1780_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
FocusMissionEnd()
CloseMsgWindow()
EndMission()
TalkStart()
CheckFogGridOpen()
```

### MM_M030_EM1790_C

Quest 83, *A Goddess in Training*. Texts: `mm_em1790`. On map 30, Tokyo Diet Building.

`/Game/Blueprints/Event/Script/SubMission/M030/MM_M030_EM1790.MM_M030_EM1790_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
FocusMissionEnd()
CloseMsgWindow()
EndMission()
TalkStart()
```

### MM_M030_EM2180_C

Quest 166, *Training: Minato*. Texts: `mm_em2180`, `mm_em1769`. On map 30, Tokyo Diet Building.

`/Game/Blueprints/Event/Script/SubMission/M030/MM_M030_EM2180.MM_M030_EM2180_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
SelectCancel()
Start_AfterBattle_FirstVictoryTalk()
DefaultTalk()
EntryCheck()
WhichBattleSelect()
QuestClear()
EndTalk()
StartTalk()
StartChallengeMode()
StartOriginalMode()
OpenModeSelectWindow()
AfterSelectBattle()
OpenBossRushSelectWindow()
BossRushTalk_Event()
ReturnGame_Event()
EndRushBattle_Event()
OnDestroyed_Encount(DestroyedActor: Actor)
RushBattleReady(isChallengeMode: boolean)
RushBattleChoice()
EndNotRushBattle_Event()
OnDestroyed_Encount_NotRush(DestroyedActor: Actor)
NotRushBattleReady()
CautionMsg()
NotRushBattleChoice()
CheckMainQuestState()
CheckDLCQuestState()
Check_RushActiveChoices()
EM2180_Start_AfterReport_Talk()
EM2180_Start_Entry_Talk()
EM2180_Start_NotEntry_Talk()
EM2180_Start_CanEntry_Talk()
TickModeSelect()
TickBossRushSelect()
PickUpSelects() -> OutputChoices: list of name, NewIcons: list of boolean
CalcFirstArrayIndex_FromPage() -> ret_first_index: integer
GetSelectInput_Cursor() -> InputNum: integer, IsTrigger: boolean
GetSelectInput_Button(MaxSelect: integer) -> InputButton: integer
MoveSelectCursor(MaxSelect: integer) -> Moved: boolean
SetMsgCursorPos(NewIndex: integer, MaxSelect: integer)
Set_SelectedBattle_HelpText()
MWUpdateAuto() -> IsAuto: boolean
CreateSelectsFromDataTableFunc()
CheckSecondLap() -> isFirstLap: boolean
```

### MM_M030_EM2250_C

Quest 173, *Special Training: The Kunitsukami*. Texts: `mm_em2250`. On map 30, Tokyo Diet Building.

`/Game/Blueprints/Event/Script/SubMission/M030/MM_M030_EM2250.MM_M030_EM2250_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
ReportTalk()
EndTalk()
StartTalk()
```

### MM_M030_EM2260_C

Quest 174, *Special Training: Army of Chaos*. Texts: `mm_em2260`. On map 30, Tokyo Diet Building. Battle 190.

`/Game/Blueprints/Event/Script/SubMission/M030/MM_M030_EM2260.MM_M030_EM2260_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
ReportTalk()
EndTalk()
StartTalk()
```

### MM_M030_EM2600_C

Quest 208, *Sakura Cinders of the East*. Texts: `mm_em2600`. On map 30, Tokyo Diet Building.

`/Game/Blueprints/Event/Script/SubMission/M030/MM_M030_EM2600.MM_M030_EM2600_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
FocusFinish_Event()
EndTalk()
StartTalk()
```

### MM_M030_EM2610_C

Quest 209, *Holy Will and Profane Dissent*. Texts: `mm_em2610`. On map 30, Tokyo Diet Building.

`/Game/Blueprints/Event/Script/SubMission/M030/MM_M030_EM2610.MM_M030_EM2610_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
FocusFinish_Event()
StartTalk()
EndTalk()
```

### MM_M030_EM2641_C

Belongs to quest 212, *Classified Courier*. Texts: `mm_em2640`. On map 30, Tokyo Diet Building.

`/Game/Blueprints/Event/Script/SubMission/M030/MM_M030_EM2641.MM_M030_EM2641_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
StartTalk()
```

### MM_M060_EM1819_C

Quest 84, *Return of the True Demon*. Texts: `mm_em1801`, `mm_em1819`, `mm_em1820`. On map 60, Da'at: Taito. Battle 116.

`/Game/Blueprints/Event/Script/SubMission/M030/MM_M060_EM1819.MM_M060_EM1819_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
OnDestroyed_イベント_1(DestroyedActor: Actor)
BattleStandby()
カスタムイベント_0()
OnDestroyed_イベント_0(DestroyedActor: Actor)
EndMission()
EventStart()
```

### MM_M060_EM1819_NewRoute_C

Quest 144, *Return of the True Demon*. Texts: `mm_em1801`, `mm_em1819`, `mm_em1820`. On map 60, Da'at: Taito. Battle 116.

`/Game/Blueprints/Event/Script/SubMission/M030/MM_M060_EM1819_NewRoute.MM_M060_EM1819_NewRoute_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
OnDestroyed_イベント_1(DestroyedActor: Actor)
BattleStandby()
カスタムイベント_0()
OnDestroyed_イベント_0(DestroyedActor: Actor)
EndMission()
EventStart()
```

### MM_M060_EM1821_C

Quest 84, *Return of the True Demon*. Texts: `mm_em1801`, `mm_em1821`, `mm_em1822`. On map 60, Da'at: Taito. Battle 117.

`/Game/Blueprints/Event/Script/SubMission/M030/MM_M060_EM1821.MM_M060_EM1821_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
OnDestroyed_イベント_1(DestroyedActor: Actor)
BattleStandby()
カスタムイベント_0()
OnDestroyed_イベント_0(DestroyedActor: Actor)
EndMission()
EventStart()
```

### MM_M060_EM1821_NewRoute_C

Quest 144, *Return of the True Demon*. Texts: `mm_em1801`, `mm_em1821`, `mm_em1822`. On map 60, Da'at: Taito. Battle 117.

`/Game/Blueprints/Event/Script/SubMission/M030/MM_M060_EM1821_NewRoute.MM_M060_EM1821_NewRoute_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
OnDestroyed_イベント_1(DestroyedActor: Actor)
BattleStandby()
カスタムイベント_0()
OnDestroyed_イベント_0(DestroyedActor: Actor)
EndMission()
EventStart()
```

### MM_M061_EM1771_C

Quest 81, *The Doctor's Last Wish*. Texts: `mm_em1770`. On map 61, Da'at: Minato. Battle 120.

`/Game/Blueprints/Event/Script/SubMission/M030/MM_M061_EM1771.MM_M061_EM1771_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
EndMission()
MoveFinish()
カスタムイベント_0()
OnDestroyed_イベント_0(DestroyedActor: Actor)
BattleStandby()
EventStart()
EndMoved()
```

### MM_M061_EM1781_C

Quest 82, *The Rage of a Queen*. Texts: `mm_em1780`. On map 61, Da'at: Minato. Battle 119.

`/Game/Blueprints/Event/Script/SubMission/M030/MM_M061_EM1781.MM_M061_EM1781_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
EndAfterTalk()
EndMission()
カスタムイベント_0()
OnDestroyed_イベント_0(DestroyedActor: Actor)
BattleStandby()
EventStart()
EndMoved()
```

### MM_M061_EM1782_C

Quest 82, *The Rage of a Queen*. Texts: `mm_em1780`. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/SubMission/M030/MM_M061_EM1782.MM_M061_EM1782_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
CloseMsgWindow()
CameraFocus()
EndMission()
TalkStart()
```

### MM_M061_EM1791_C

Quest 83, *A Goddess in Training*. Texts: `mm_em1790`. On map 61, Da'at: Minato. Battle 118.

`/Game/Blueprints/Event/Script/SubMission/M030/MM_M061_EM1791.MM_M061_EM1791_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
BattleStandby()
カスタムイベント_0()
OnDestroyed_イベント_0(DestroyedActor: Actor)
EventEnd()
EventStart()
CloseMsgWindow()
CameraFocus()
EventToJoin()
NormalTalk1()
NormalTalkStandby()
TalkEnd()
JoinTalkStart()
```

### MM_M061_EM1801_C

Quest 84, *Return of the True Demon*. Texts: `mm_em1801`. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/SubMission/M030/MM_M061_EM1801.MM_M061_EM1801_C`, a kind of `BP_EventMissionBase_Direct_C`.

```lua
FocusMissionEnd()
```

### MM_M061_EM1802_C

Quest 84, *Return of the True Demon*. Texts: `mm_em1801`, `mm_em1802`, `mm_em1803`. On map 61, Da'at: Minato. Battle 109.

`/Game/Blueprints/Event/Script/SubMission/M030/MM_M061_EM1802.MM_M061_EM1802_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
MoveFinish()
OnDestroyed_イベント_1(DestroyedActor: Actor)
BattleStandby()
カスタムイベント_0()
OnDestroyed_イベント_0(DestroyedActor: Actor)
EndMission()
EventStart()
```

### MM_M061_EM1802_NewRoute_C

Quest 144, *Return of the True Demon*. Texts: `mm_em1801`, `mm_em1802`, `mm_em1803`. On map 61, Da'at: Minato. Battle 109.

`/Game/Blueprints/Event/Script/SubMission/M030/MM_M061_EM1802_NewRoute.MM_M061_EM1802_NewRoute_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
MoveFinish()
OnDestroyed_イベント_1(DestroyedActor: Actor)
BattleStandby()
カスタムイベント_0()
OnDestroyed_イベント_0(DestroyedActor: Actor)
EndMission()
EventStart()
```

### MM_M061_EM2611_C

Quest 209, *Holy Will and Profane Dissent*. Texts: `mm_em2610`. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/SubMission/M030/MM_M061_EM2611.MM_M061_EM2611_C`, a kind of `BP_EventMissionBase_HitAction_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
ReFocus()
FocusFinish_Event()
MoveFinish()
EndMission()
```

### MM_M061_EM2612_C

On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/SubMission/M030/MM_M061_EM2612.MM_M061_EM2612_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M061_EM2613_HitAction_C

Belongs to quest 209, *Holy Will and Profane Dissent*. Texts: `mm_em2610`. On map 61, Da'at: Minato. Battle 167.

`/Game/Blueprints/Event/Script/SubMission/M030/MM_M061_EM2613_HitAction.MM_M061_EM2613_HitAction_C`, a kind of `BP_EventMissionBase_HitAction_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
JoinTalk()
EndMission()
BattleEnd()
OnDestroyed_イベント_0(DestroyedActor: Actor)
BattleStandby()
```

### MM_M062_EM1804_C

Quest 84, *Return of the True Demon*. Texts: `mm_em1801`, `mm_em1804`, `mm_em1805`. On map 62, Da'at: Shinagawa. Battle 110.

`/Game/Blueprints/Event/Script/SubMission/M030/MM_M062_EM1804.MM_M062_EM1804_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
DelayMove()
MoveFinish()
OnDestroyed_イベント_1(DestroyedActor: Actor)
BattleStandby()
カスタムイベント_0()
OnDestroyed_イベント_0(DestroyedActor: Actor)
EndMission()
EventStart()
```

### MM_M062_EM1804_NewRoute_C

Quest 144, *Return of the True Demon*. Texts: `mm_em1801`, `mm_em1804`, `mm_em1805`. On map 62, Da'at: Shinagawa. Battle 110.

`/Game/Blueprints/Event/Script/SubMission/M030/MM_M062_EM1804_NewRoute.MM_M062_EM1804_NewRoute_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
DelayMove()
MoveFinish()
OnDestroyed_イベント_1(DestroyedActor: Actor)
BattleStandby()
カスタムイベント_0()
OnDestroyed_イベント_0(DestroyedActor: Actor)
EndMission()
EventStart()
```

### MM_M062_EM1806_C

Quest 84, *Return of the True Demon*. Texts: `mm_em1801`, `mm_em1806`, `mm_em1807`. On map 62, Da'at: Shinagawa. Battle 111.

`/Game/Blueprints/Event/Script/SubMission/M030/MM_M062_EM1806.MM_M062_EM1806_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
MoveEnd2()
MoveEnd1()
MoveEnd0()
HellsMove()
OnDestroyed_イベント_1(DestroyedActor: Actor)
BattleStandby()
カスタムイベント_0()
OnDestroyed_イベント_0(DestroyedActor: Actor)
EndMission()
EventStart()
CheckFogGridOpen()
```

### MM_M062_EM1806_NewRoute_C

Quest 144, *Return of the True Demon*. Texts: `mm_em1801`, `mm_em1806`, `mm_em1807`. On map 62, Da'at: Shinagawa. Battle 111.

`/Game/Blueprints/Event/Script/SubMission/M030/MM_M062_EM1806_NewRoute.MM_M062_EM1806_NewRoute_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
MoveEnd2()
MoveEnd1()
MoveEnd0()
HellsMove()
OnDestroyed_イベント_1(DestroyedActor: Actor)
BattleStandby()
カスタムイベント_0()
OnDestroyed_イベント_0(DestroyedActor: Actor)
EndMission()
EventStart()
CheckFogGridOpen()
```

### MM_M063_EM1809_C

Quest 84, *Return of the True Demon*. Texts: `mm_em1809`. On map 63, Da'at: Chiyoda.

`/Game/Blueprints/Event/Script/SubMission/M030/MM_M063_EM1809.MM_M063_EM1809_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
FocusMissionEnd()
EndMission()
CamPan()
```

### MM_M063_EM1810_C

Quest 84, *Return of the True Demon*. Texts: `mm_em1801`, `mm_em1810`, `mm_em1811`. On map 63, Da'at: Chiyoda. Battle 112.

`/Game/Blueprints/Event/Script/SubMission/M030/MM_M063_EM1810.MM_M063_EM1810_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
CameraMove()
MoveEnd2()
MoveEnd1()
MoveEnd0()
WhiteMove()
OnDestroyed_イベント_1(DestroyedActor: Actor)
BattleStandby()
カスタムイベント_0()
OnDestroyed_イベント_0(DestroyedActor: Actor)
EndMission()
EventStart()
```

### MM_M063_EM1812_C

Quest 84, *Return of the True Demon*. Texts: `mm_em1801`, `mm_em1812`, `mm_em1813`. On map 63, Da'at: Chiyoda. Battle 113.

`/Game/Blueprints/Event/Script/SubMission/M030/MM_M063_EM1812.MM_M063_EM1812_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
ShakeStop()
CameraShake()
OnDestroyed_イベント_1(DestroyedActor: Actor)
BattleStandby()
カスタムイベント_0()
OnDestroyed_イベント_0(DestroyedActor: Actor)
EndMission()
EventStart()
```

### MM_M063_EM1814_C

Quest 84, *Return of the True Demon*. Texts: `mm_em1801`, `mm_em1814`, `mm_em1815`. On map 63, Da'at: Chiyoda. Battle 114.

`/Game/Blueprints/Event/Script/SubMission/M030/MM_M063_EM1814.MM_M063_EM1814_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
OnDestroyed_イベント_1(DestroyedActor: Actor)
BattleStandby()
カスタムイベント_0()
OnDestroyed_イベント_0(DestroyedActor: Actor)
EndMission()
EventStart()
```

### MM_M063_EM1816_C

Quest 84, *Return of the True Demon*. Texts: `mm_em1801`, `mm_em1816`, `mm_em1817`. On map 63, Da'at: Chiyoda. Battle 115.

`/Game/Blueprints/Event/Script/SubMission/M030/MM_M063_EM1816.MM_M063_EM1816_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
OnDestroyed_イベント_1(DestroyedActor: Actor)
BattleStandby()
カスタムイベント_0()
OnDestroyed_イベント_0(DestroyedActor: Actor)
EndMission()
EventStart()
```

### MM_M064_EM1809_C

Quest 144, *Return of the True Demon*. Texts: `mm_em1809`. On map 64, Da'at: Shinjuku.

`/Game/Blueprints/Event/Script/SubMission/M030/MM_M064_EM1809.MM_M064_EM1809_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
FocusMissionEnd()
EndMove()
EndMission()
CamPan()
```

### MM_M064_EM1810_C

Quest 144, *Return of the True Demon*. Texts: `mm_em1801`, `mm_em1810`, `mm_em1811`. On map 64, Da'at: Shinjuku. Battle 112.

`/Game/Blueprints/Event/Script/SubMission/M030/MM_M064_EM1810.MM_M064_EM1810_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
CameraMove()
MoveEnd2()
MoveEnd1()
MoveEnd0()
WhiteMove()
OnDestroyed_イベント_1(DestroyedActor: Actor)
BattleStandby()
カスタムイベント_0()
OnDestroyed_イベント_0(DestroyedActor: Actor)
EndMission()
EventStart()
```

### MM_M064_EM1812_C

Quest 144, *Return of the True Demon*. Texts: `mm_em1801`, `mm_em1812`, `mm_em1813`. On map 64, Da'at: Shinjuku. Battle 113.

`/Game/Blueprints/Event/Script/SubMission/M030/MM_M064_EM1812.MM_M064_EM1812_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
ShakeStop()
CameraShake()
OnDestroyed_イベント_1(DestroyedActor: Actor)
BattleStandby()
カスタムイベント_0()
OnDestroyed_イベント_0(DestroyedActor: Actor)
EndMission()
EventStart()
```

### MM_M064_EM1814_C

Quest 144, *Return of the True Demon*. Texts: `mm_em1801`, `mm_em1814`, `mm_em1815`. On map 64, Da'at: Shinjuku. Battle 114.

`/Game/Blueprints/Event/Script/SubMission/M030/MM_M064_EM1814.MM_M064_EM1814_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
OnDestroyed_イベント_1(DestroyedActor: Actor)
BattleStandby()
カスタムイベント_0()
OnDestroyed_イベント_0(DestroyedActor: Actor)
EndMission()
EventStart()
```

### MM_M064_EM1816_C

Quest 144, *Return of the True Demon*. Texts: `mm_em1801`, `mm_em1816`, `mm_em1817`. On map 64, Da'at: Shinjuku. Battle 115.

`/Game/Blueprints/Event/Script/SubMission/M030/MM_M064_EM1816.MM_M064_EM1816_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
OnDestroyed_イベント_1(DestroyedActor: Actor)
BattleStandby()
カスタムイベント_0()
OnDestroyed_イベント_0(DestroyedActor: Actor)
EndMission()
EventStart()
```

### MM_M107_EM1824_C

Texts: `mm_em1825`. On map 107, Hall of Chaos.

`/Game/Blueprints/Event/Script/SubMission/M030/MM_M107_EM1824.MM_M107_EM1824_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
EndMoved()
```

### MM_M107_EM1825_Dev059_C

Texts: `mm_em1825`. On map 107, Hall of Chaos.

`/Game/Blueprints/Event/Script/SubMission/M030/MM_M107_EM1825_Dev059.MM_M107_EM1825_Dev059_C`, a kind of `BP_EventMissionBase_C`.

```lua
CloseMsgWindow()
CameraFocus()
TalkStart()
EndMission()
```

### MM_M107_EM1825_Dev651_C

Texts: `mm_em1825`. On map 107, Hall of Chaos. Battle 121.

`/Game/Blueprints/Event/Script/SubMission/M030/MM_M107_EM1825_Dev651.MM_M107_EM1825_Dev651_C`, a kind of `BP_EventMissionBase_C`.

```lua
FinishMission()
CloseMsgWindow()
CameraFocus()
OnDestroyed_イベント_0(DestroyedActor: Actor)
TalkStart()
EndMission()
```

### MM_M107_EM1825_Direct_C

Texts: `mm_em1825`. On map 107, Hall of Chaos.

`/Game/Blueprints/Event/Script/SubMission/M030/MM_M107_EM1825_Direct.MM_M107_EM1825_Direct_C`, a kind of `BP_EventMissionBase_Direct_C`.

```lua
EvtDis_Finish_Complete_New()
EvtDis_Finish_Complete()
```

### MM_M107_EM1825_Hit_C

Texts: `mm_em1825`. On map 107, Hall of Chaos. Battle 121.

`/Game/Blueprints/Event/Script/SubMission/M030/MM_M107_EM1825_Hit.MM_M107_EM1825_Hit_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
BattleStandby()
BattleEnd()
OnDestroyed_イベント_0(DestroyedActor: Actor)
ExitEvent()
```

### MM_M035_EM1480_C

Quest 50, *The Seraph's Return*. Texts: `mm_em1480`. On map 35, Temple of Eternity.

`/Game/Blueprints/Event/Script/SubMission/M035/MM_M035_EM1480.MM_M035_EM1480_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_Finish()
Evt_FinishComplete()
FocusMissionEnd()
ReJoin()
EndMission()
TalkStart()
```

### MM_M035_EM1491_C

Quest 51, *The Red Dragon's Invitation*. Texts: `mm_em1490`. On map 35, Temple of Eternity. Battle 30.

`/Game/Blueprints/Event/Script/SubMission/M035/MM_M035_EM1491.MM_M035_EM1491_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
OnDestroyed_イベント_0(DestroyedActor: Actor)
EndBattle_イベント_0()
BattleStart()
```

### MM_M036_EM1481_C

Quest 50, *The Seraph's Return*. Texts: `mm_em1480`. On map 36, Demon King's Castle. Battle 29.

`/Game/Blueprints/Event/Script/SubMission/M036/MM_M036_EM1481.MM_M036_EM1481_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
OnDestroyed_イベント_0(DestroyedActor: Actor)
EndBattle_イベント_0()
BattleStart()
```

### MM_M036_EM1490_C

Quest 51, *The Red Dragon's Invitation*. Texts: `mm_em1490`. On map 36, Demon King's Castle.

`/Game/Blueprints/Event/Script/SubMission/M036/MM_M036_EM1490.MM_M036_EM1490_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_Finish()
Evt_FinishComplete()
FocusMissionEnd()
ReJoin()
EndMission()
TalkStart()
```

### MM_M060_EM2480_C

Quest 196, *Wannabee-ho Nahobino*. Texts: `mm_em2480`. On map 60, Da'at: Taito.

`/Game/Blueprints/Event/Script/SubMission/M060/EM2480/MM_M060_EM2480.MM_M060_EM2480_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
InterruptEvent()
WalkToGate()
StartHitEvent()
EntryFirstTalk()
StartReportTalk()
StartRetryTalk()
StartCanEntryTalk()
TraportEvent()
EntryTalk()
StartFirstTalk()
EndTalk()
StartNaviTalk()
```

### MM_M060_EM2480_hit_C

On map 60, Da'at: Taito.

`/Game/Blueprints/Event/Script/SubMission/M060/EM2480/MM_M060_EM2480_hit.MM_M060_EM2480_hit_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M060_EM2700_C

Quest 218, *The Guardian of Light*. Texts: `es632_m060_01`, `mm_em2700`. On map 60, Da'at: Taito.

`/Game/Blueprints/Event/Script/SubMission/M060/EM2700/MM_M060_EM2700.MM_M060_EM2700_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
TalkEnd()
CheckFogGridOpen()
```

### MM_M060_EM2701_C

Texts: `mm_em2700`. On map 60, Da'at: Taito.

`/Game/Blueprints/Event/Script/SubMission/M060/EM2700/MM_M060_EM2701.MM_M060_EM2701_C`, a kind of `BP_EventMissionBase_C`.

```lua
FocusMissionEnd()
EndMission()
```

### MM_M061_EM2705_C

Quest 218, *The Guardian of Light*. Texts: `mm_em2700`. On map 61, Da'at: Minato. Battle 252.

`/Game/Blueprints/Event/Script/SubMission/M060/EM2700/MM_M061_EM2705.MM_M061_EM2705_C`, a kind of `BP_EventMissionBase_C`.

```lua
EvtDis_AnimFinished_Evt()
カスタムイベント_0()
EvtDis_Finish_Complete()
EndEvent()
JoinTalk()
BattleStandby()
BattleEnd()
OnDestroyed_イベント_0(DestroyedActor: Actor)
OnDestroyed_イベント_1(DestroyedActor: Actor)
EndMission()
```

### MM_M062_EM2704_C

Texts: `mm_em2700`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/SubMission/M060/EM2700/MM_M062_EM2704.MM_M062_EM2704_C`, a kind of `BP_EventMissionBase_C`.

```lua
FocusMissionEnd()
カスタムイベント_0()
EndMission()
```

### MM_M063_EM2703_C

Quest 219, *The Guardian of Light*. Texts: `mm_em2700`. On map 63, Da'at: Chiyoda.

`/Game/Blueprints/Event/Script/SubMission/M060/EM2700/MM_M063_EM2703.MM_M063_EM2703_C`, a kind of `BP_EventMissionBase_C`.

```lua
カスタムイベント_0()
FocusMissionEnd()
EndMission()
```

### MM_M064_EM2702_C

Quest 218, *The Guardian of Light*. Texts: `mm_em2700`. On map 64, Da'at: Shinjuku.

`/Game/Blueprints/Event/Script/SubMission/M060/EM2700/MM_M064_EM2702.MM_M064_EM2702_C`, a kind of `BP_EventMissionBase_C`.

```lua
FocusMissionEnd()
カスタムイベント_0()
EndMission()
```

### MM_M060_EM1310_C

Quest 33, *Downtown Rock 'n Roll*. Texts: `mm_em1310`. On map 60, Da'at: Taito.

`/Game/Blueprints/Event/Script/SubMission/M060/MM_M060_EM1310.MM_M060_EM1310_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_Finish()
Evt_FinishComplete()
CloseMsgWindow()
CameraFocus()
EndMission()
TalkStart()
```

### MM_M060_EM1320_C

Quest 34, *An Unusual Forecast*. Texts: `mm_em1320`. On map 60, Da'at: Taito.

`/Game/Blueprints/Event/Script/SubMission/M060/MM_M060_EM1320.MM_M060_EM1320_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_Finish()
Evt_FinishComplete()
FocusMissionEnd2()
CloseMsgWindow()
CameraFocus()
EndMission()
TalkStart()
```

### MM_M060_EM1370_C

Quest 39, *Keeper of the North*. Texts: `mm_em1370`. On map 60, Da'at: Taito. Battle 20.

`/Game/Blueprints/Event/Script/SubMission/M060/MM_M060_EM1370.MM_M060_EM1370_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
BattleStandby()
CloseMsgWindow()
CameraFocus()
OnDestroyed_イベント_0(DestroyedActor: Actor)
EndBattle_イベント_0()
BattleStart()
EndMission()
TalkStart()
```

### MM_M060_EM1380_C

Quest 40, *The Egyptians' Fate*. Texts: `mm_em1380`. On map 60, Da'at: Taito.

`/Game/Blueprints/Event/Script/SubMission/M060/MM_M060_EM1380.MM_M060_EM1380_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_Finish()
Evt_FinishComplete()
FocusMissionEnd()
CloseMsgWindow()
CameraFocus()
EndMission()
TalkStart()
```

### MM_M060_EM1381_C

Quest 40, *The Egyptians' Fate*. Texts: `mm_em1380`. On map 60, Da'at: Taito. Battle 21.

`/Game/Blueprints/Event/Script/SubMission/M060/MM_M060_EM1381.MM_M060_EM1381_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
OnDestroyed_イベント_0(DestroyedActor: Actor)
EndMission()
カスタムイベント_0()
BattleStandby()
EndMoved()
```

### MM_M060_EM1390_C

Quest 41, *The Winged Sun*. Texts: `mm_em1390`. On map 60, Da'at: Taito. Battle 23.

`/Game/Blueprints/Event/Script/SubMission/M060/MM_M060_EM1390.MM_M060_EM1390_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
FocusMissionEnd()
OnDestroyed_イベント_0(DestroyedActor: Actor)
BeforeEntry()
EndMission()
カスタムイベント_0()
BattleStandby()
```

### MM_M060_EM1390_Hit_C

Texts: `mm_em1390`. On map 60, Da'at: Taito.

`/Game/Blueprints/Event/Script/SubMission/M060/MM_M060_EM1390_Hit.MM_M060_EM1390_Hit_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M060_EM1390_NewRoute_C

Quest 143, *The Winged Sun*. Texts: `mm_em1390`. On map 60, Da'at: Taito. Battle 23.

`/Game/Blueprints/Event/Script/SubMission/M060/MM_M060_EM1390_NewRoute.MM_M060_EM1390_NewRoute_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
FocusMissionEnd()
OnDestroyed_イベント_0(DestroyedActor: Actor)
BeforeEntry()
EndMission()
カスタムイベント_0()
BattleStandby()
```

### MM_M060_EM1391_C

Quest 41, *The Winged Sun*. Texts: `mm_em1390`. On map 60, Da'at: Taito.

`/Game/Blueprints/Event/Script/SubMission/M060/MM_M060_EM1391.MM_M060_EM1391_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
OnDestroyed_イベント_0(DestroyedActor: Actor)
ShakeStop()
CameraShake()
EndMission()
カスタムイベント_0()
BattleStandby()
EndMoved()
```

### MM_M060_EM1410_C

Quest 43, *Abaddon's Assault*. Texts: `mm_em1410`. On map 60, Da'at: Taito.

`/Game/Blueprints/Event/Script/SubMission/M060/MM_M060_EM1410.MM_M060_EM1410_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_Finish()
Evt_FinishComplete()
CloseMsgWindow()
CameraFocus()
EarlyFinish()
EndMission()
TalkStart()
```

### MM_M060_EM1411_C

Quest 43, *Abaddon's Assault*. Texts: `mm_em1410`. On map 60, Da'at: Taito.

`/Game/Blueprints/Event/Script/SubMission/M060/MM_M060_EM1411.MM_M060_EM1411_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_Finish()
Evt_FinishComplete()
CloseMsgWindow()
CameraFocus()
EndMission()
TalkStart()
```

### MM_M060_EM1412_C

Quest 43, *Abaddon's Assault*. Texts: `mm_em1410`. On map 60, Da'at: Taito.

`/Game/Blueprints/Event/Script/SubMission/M060/MM_M060_EM1412.MM_M060_EM1412_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_Finish()
Evt_FinishComplete()
CloseMsgWindow()
CameraFocus()
EndMission()
TalkStart()
```

### MM_M060_EM1413_C

Quest 43, *Abaddon's Assault*. Texts: `mm_em1410`. On map 60, Da'at: Taito.

`/Game/Blueprints/Event/Script/SubMission/M060/MM_M060_EM1413.MM_M060_EM1413_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_Finish()
Evt_FinishComplete()
CloseMsgWindow()
CameraFocus()
EndMission()
TalkStart()
```

### MM_M060_EM1414_C

Quest 43, *Abaddon's Assault*. Texts: `mm_em1410`. On map 60, Da'at: Taito.

`/Game/Blueprints/Event/Script/SubMission/M060/MM_M060_EM1414.MM_M060_EM1414_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_Finish()
Evt_FinishComplete()
CloseMsgWindow()
CameraFocus()
EndMission()
TalkStart()
```

### MM_M060_EM1415_C

Quest 43, *Abaddon's Assault*. Texts: `mm_em1410`. On map 60, Da'at: Taito.

`/Game/Blueprints/Event/Script/SubMission/M060/MM_M060_EM1415.MM_M060_EM1415_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_Finish()
Evt_FinishComplete()
CloseMsgWindow()
CameraFocus()
EndMission()
TalkStart()
```

### MM_M060_EM1420_C

Quest 44, *Fionn's Resolve*. Texts: `mm_em1420`. On map 60, Da'at: Taito. Battle 24.

`/Game/Blueprints/Event/Script/SubMission/M060/MM_M060_EM1420.MM_M060_EM1420_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_Finish()
Evt_FinishComplete()
ReEntry()
OnDestroyed_イベント_0(DestroyedActor: Actor)
CamMove()
PartyJoin()
EndBattle_イベント_0()
BattleStart()
EndMission()
TalkStart()
```

### MM_M060_EM1430_C

Quest 45, *The Holy Ring*. Texts: `mm_em1430`. On map 60, Da'at: Taito.

`/Game/Blueprints/Event/Script/SubMission/M060/MM_M060_EM1430.MM_M060_EM1430_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_Finish()
Evt_FinishComplete()
FocusMissionEnd()
CloseMsgWindow()
CameraFocus()
Fly()
Turn()
EndTalk()
EndMission()
TalkStart()
```

### MM_M060_EM1431_C

Quest 45, *The Holy Ring*. Texts: `mm_em1430`. On map 60, Da'at: Taito. Battle 25.

`/Game/Blueprints/Event/Script/SubMission/M060/MM_M060_EM1431.MM_M060_EM1431_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_Finish()
Evt_FinishComplete()
CloseMsgWindow()
CameraFocus()
OnDestroyed_イベント_0(DestroyedActor: Actor)
BattleStart()
EndBattle_イベント_0()
EndMission()
TalkStart()
ResultFadeFunc()
```

### MM_M060_EM1440_C

Quest 46, *The Bull God's Lineage*. Texts: `mm_em1440`. On map 60, Da'at: Taito.

`/Game/Blueprints/Event/Script/SubMission/M060/MM_M060_EM1440.MM_M060_EM1440_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_Finish()
Evt_FinishComplete()
FocusMissionEnd()
CloseMsgWindow()
CameraFocus()
EndMission()
TalkStart()
```

### MM_M060_EM1441_C

Quest 46, *The Bull God's Lineage*. Texts: `mm_em1440`. On map 60, Da'at: Taito. Battle 26.

`/Game/Blueprints/Event/Script/SubMission/M060/MM_M060_EM1441.MM_M060_EM1441_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EndBattle_イベント_0()
OnDestroyed_イベント_0(DestroyedActor: Actor)
EvtDis_FinishComplete()
EvtDis_Finish()
BattleStart()
ShakeStop()
CameraShake()
ReturnOut()
```

### MM_M060_EM1460_C

Quest 48, *The Golden Dragon's Arrival*. Texts: `mm_em1460`, `mm_em1470`. On map 60, Da'at: Taito. Battle 28.

`/Game/Blueprints/Event/Script/SubMission/M060/MM_M060_EM1460.MM_M060_EM1460_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_Finish()
Evt_FinishComplete()
EndMapEventOnly()
SelectFinish()
EnrtyEM1460()
SelectEntry()
NoEntry()
EndMission()
TalkStart()
EM1470BattleStandby()
OnDestroyed_イベント_0(DestroyedActor: Actor)
EM1470Finish()
EndBattle_イベント_0()
EntryEM1470()
EM1470Standby()
```

### MM_M060_EM1461_C

Quest 48, *The Golden Dragon's Arrival*. Texts: `mm_em1460`. On map 60, Da'at: Taito.

`/Game/Blueprints/Event/Script/SubMission/M060/MM_M060_EM1461.MM_M060_EM1461_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_Finish()
Evt_FinishComplete()
CloseMsgWindow()
CameraFocus()
FirstContactBefore()
FirstContact()
EM1470Finished()
DestroyCheck()
EndMission()
TalkStart()
```

### MM_M060_EM1540_C

Quest 64, *The Sleeping Sands*. Texts: `mm_em1540`. On map 60, Da'at: Taito.

`/Game/Blueprints/Event/Script/SubMission/M060/MM_M060_EM1540.MM_M060_EM1540_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_Finish()
Evt_FinishComplete()
CloseMsgWindow()
CameraFocus()
EndMission()
TalkStart()
```

### MM_M060_EM1550_C

Quest 65, *A Princess in a Pickle*. Texts: `mm_em1550`. On map 60, Da'at: Taito.

`/Game/Blueprints/Event/Script/SubMission/M060/MM_M060_EM1550.MM_M060_EM1550_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_Finish()
Evt_FinishComplete()
CloseMsgWindow()
CameraFocus()
EndMission()
TalkStart()
```

### MM_M060_EM1560_C

Quest 66, *An Incentive for Incense*. Texts: `mm_em1560`. On map 60, Da'at: Taito.

`/Game/Blueprints/Event/Script/SubMission/M060/MM_M060_EM1560.MM_M060_EM1560_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_Finish()
Evt_FinishComplete()
CloseMsgWindow()
CameraFocus()
EndMission()
TalkStart()
```

### MM_M060_EM1570_C

Quest 67, *A Need for Nectar*. Texts: `mm_em1570`. On map 60, Da'at: Taito.

`/Game/Blueprints/Event/Script/SubMission/M060/MM_M060_EM1570.MM_M060_EM1570_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_Finish()
Evt_FinishComplete()
CloseMsgWindow()
CameraFocus()
EndMission()
TalkStart()
```

### MM_M060_EM1580_C

Quest 63, *On Bended Knees*. Texts: `mm_em1580`. On map 60, Da'at: Taito.

`/Game/Blueprints/Event/Script/SubMission/M060/MM_M060_EM1580.MM_M060_EM1580_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_Finish()
Evt_FinishComplete()
CloseMsgWindow()
CameraFocus()
FastReport()
EndMission()
TalkStart()
```

### MM_M060_EM1600_C

Quest 74, *The Destined Leader*. Texts: `mm_em1600`. On map 60, Da'at: Taito.

`/Game/Blueprints/Event/Script/SubMission/M060/MM_M060_EM1600.MM_M060_EM1600_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_Finish()
Evt_FinishComplete()
FocusMissionEnd()
CloseMsgWindow()
CameraFocus()
EndMission()
TalkStart()
```

### MM_M060_EM1601_C

Quest 74, *The Destined Leader*. Texts: `mm_em1601`, `mm_em1602`, `mm_em1603`. On map 60, Da'at: Taito. Battle 101.

`/Game/Blueprints/Event/Script/SubMission/M060/MM_M060_EM1601.MM_M060_EM1601_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_Finish()
Evt_FinishComplete()
CloseMsgWindow()
CameraFocus()
FinishMission()
JoinCheck()
Reverse()
カスタムイベント_1()
カスタムイベント_0(DestroyedActor: Actor)
BattleStandby()
EarlyEM1601()
EM1601()
EndMission()
TalkStart()
```

### MM_M060_EM1601_Hit_C

Belongs to quest 74, *The Destined Leader*. Texts: `mm_em1602`. On map 60, Da'at: Taito.

`/Game/Blueprints/Event/Script/SubMission/M060/MM_M060_EM1601_Hit.MM_M060_EM1601_Hit_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M060_EM1602_C

Quest 74, *The Destined Leader*. Texts: `mm_em1603`. On map 60, Da'at: Taito.

`/Game/Blueprints/Event/Script/SubMission/M060/MM_M060_EM1602.MM_M060_EM1602_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_Finish()
Evt_FinishComplete()
CloseMsgWindow()
CameraFocus()
EndMission()
TalkStart()
```

### MM_M060_EM1690_C

Quest 79, *The Raid on Tokyo*. Texts: `mm_em1690`. On map 60, Da'at: Taito. Battle 107.

`/Game/Blueprints/Event/Script/SubMission/M060/MM_M060_EM1690.MM_M060_EM1690_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_Finish()
Evt_FinishComplete()
mm_em1695()
FocusMissionEnd()
CloseMsgWindow()
CameraFocus()
AddEntryMission()
OnDestroyed_イベント_0(DestroyedActor: Actor)
BattleEnd()
BattleStandby()
PartyJoin()
EndMission()
TalkStart()
```

### MM_M060_EM1700_C

Quest 80, *In Defense of Tokyo*. Texts: `mm_em1700`. On map 60, Da'at: Taito. Battle 106.

`/Game/Blueprints/Event/Script/SubMission/M060/MM_M060_EM1700.MM_M060_EM1700_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_Finish()
Evt_FinishComplete()
mm_em1705()
FocusMissionEnd()
CloseMsgWindow()
CameraFocus()
AddEntryMission()
OnDestroyed_イベント_0(DestroyedActor: Actor)
BattleEnd()
BattleStandby()
PartyJoin()
EndMission()
TalkStart()
```

### MM_M060_EM2330_C

Quest 181, *Heroes of the Celts*. Texts: `mm_em2330`. On map 60, Da'at: Taito.

`/Game/Blueprints/Event/Script/SubMission/M060/MM_M060_EM2330.MM_M060_EM2330_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
Focus()
SelectFirst()
SelectReTry()
Introduction(Goto: boolean)
EndMapFocus()
MapFocus()
Focus2()
DirectReport2()
DirectReport()
ReTry()
StartTA()
StartInTATalk()
StartTalk_FirstTime()
StartReportTalk_FirstTime()
StartEntryTalk_FirstTime()
EndTalk()
StartTalk()
```

### MM_M060_EM2331_C

Quest 181, *Heroes of the Celts*. On map 60, Da'at: Taito.

`/Game/Blueprints/Event/Script/SubMission/M060/MM_M060_EM2331.MM_M060_EM2331_C`, a kind of `BP_EventMissionBase_C`.

```lua
EvtDis_EndAction()
```

### MM_M060_EM2332_C

Belongs to quest 181, *Heroes of the Celts*. Texts: `mm_em2330`. On map 60, Da'at: Taito.

`/Game/Blueprints/Event/Script/SubMission/M060/MM_M060_EM2332.MM_M060_EM2332_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M060_EM2333_C

Belongs to quest 181, *Heroes of the Celts*. Texts: `mm_em2330`. On map 60, Da'at: Taito.

`/Game/Blueprints/Event/Script/SubMission/M060/MM_M060_EM2333.MM_M060_EM2333_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M060_EM2370_C

Quest 185, *Maker of Myth*. Texts: `mm_em2370`. On map 60, Da'at: Taito.

`/Game/Blueprints/Event/Script/SubMission/M060/MM_M060_EM2370.MM_M060_EM2370_C`, a kind of `BP_EventMissionBase_HitAction_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
FocusMissionEnd()
CustomEvent()
EvtDis_Finish_Complete()
ReEntry()
EndMission()
EvtDis_Finish_イベント_0()
```

### MM_M060_EM2570_C

Quest 205, *Goddesses of Fate*. Texts: `mm_em2570`. On map 60, Da'at: Taito. Battle 179.

`/Game/Blueprints/Event/Script/SubMission/M060/MM_M060_EM2570.MM_M060_EM2570_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
StartBattleEvent()
StartNotPartyInTalk()
ResultFadeFunc()
AfterBattle()
OnDestroyed_Event(DestroyedActor: Actor)
```

### MM_M060_EM2630_C

Quest 211, *God of Old, Devourer of Kin*. Texts: `mm_em2630`. On map 60, Da'at: Taito. Battle 230.

`/Game/Blueprints/Event/Script/SubMission/M060/MM_M060_EM2630.MM_M060_EM2630_C`, a kind of `BP_EventMissionBase_HitAction_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
BattleEnd()
OnDestroyed_イベント_0(DestroyedActor: Actor)
BattleStart()
ReEntry()
DirectReport()
EndMission()
EndMoved()
```

### MM_M061_EM0151_C

Quest 87, *A Preta Predicament*. Texts: `mm_em0151`. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/SubMission/M061/EM0150/MM_M061_EM0151.MM_M061_EM0151_C`, a kind of `BP_EventMissionBase_C`.

```lua
TalkStart()
TalkEnd()
```

### MM_M061_EM0152_C

Quest 87, *A Preta Predicament*. Texts: `mm_em0150`, `mm_em0152`. On map 61, Da'at: Minato. Battle 132.

`/Game/Blueprints/Event/Script/SubMission/M061/EM0150/MM_M061_EM0152.MM_M061_EM0152_C`, a kind of `BP_EventMissionBase_C`.

```lua
ResultFadeFunc()
EvtDis_Finish_Complete()
EvtDis_Finish_イベント_0()
FinishEvent()
カスタムイベント_0()
OnDestroyed_イベント_0(DestroyedActor: Actor)
BattleSetting()
EventEnd()
TalkEnd()
CloseMsgWindow()
CameraFocus()
EventStart()
TalkStart()
```

### MM_M061_EM0154_C

Quest 87, *A Preta Predicament*. Texts: `mm_em0150`. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/SubMission/M061/EM0150/MM_M061_EM0154.MM_M061_EM0154_C`, a kind of `BP_EventMissionBase_C`.

```lua
TalkEnd_Focus()
FocusMissionEnd()
TalkStart()
TalkEnd()
CloseMsgWindow()
CameraFocus()
```

### MM_M061_EM1640_Hit_C

Texts: `mm_em1641`. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/SubMission/M061/EM1640/MM_M061_EM1640_Hit.MM_M061_EM1640_Hit_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
2ndTalk()
EndMission()
```

### MM_M061_EM1641_C

Texts: `mm_em1641`, `mm_em1642`. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/SubMission/M061/EM1640/MM_M061_EM1641.MM_M061_EM1641_C`, a kind of `BP_EventMissionBase_C`.

```lua
TalkEnd()
CloseMsgWindow()
TalkStart()
CameraFocus()
```

### MM_M061_EM1710_C

Quest 86, *Movin' on Up*. Texts: `mm_em0170`, `mm_em0172`, `mm_em0174`. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/SubMission/M061/EM1710/MM_M061_EM1710.MM_M061_EM1710_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
GotoEndEvent()
TalkEnd()
TalkStart()
EM2190End()
EM2190Event()
```

### MM_M061_EM1711_C

Texts: `mm_em0171`. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/SubMission/M061/EM1710/MM_M061_EM1711.MM_M061_EM1711_C`, a kind of `BP_EventMissionBase_C`.

```lua
CloseMsgWindow()
TalkEnd()
TalkStart()
CameraFocus()
```

### MM_M061_EM1712_C

Texts: `mm_em0171`. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/SubMission/M061/EM1710/MM_M061_EM1712.MM_M061_EM1712_C`, a kind of `BP_EventMissionBase_C`.

```lua
CloseMsgWindow()
TalkEnd()
TalkStart()
CameraFocus()
```

### MM_M061_EM1713_C

Texts: `mm_em0171`. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/SubMission/M061/EM1710/MM_M061_EM1713.MM_M061_EM1713_C`, a kind of `BP_EventMissionBase_C`.

```lua
CloseMsgWindow()
TalkEnd()
TalkStart()
CameraFocus()
```

### MM_M061_EM1714_C

Texts: `mm_em0171`. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/SubMission/M061/EM1710/MM_M061_EM1714.MM_M061_EM1714_C`, a kind of `BP_EventMissionBase_C`.

```lua
CloseMsgWindow()
TalkEnd()
TalkStart()
CameraFocus()
```

### MM_M061_EM1715_C

Texts: `mm_em0173`. On map 61, Da'at: Minato. Battle 133.

`/Game/Blueprints/Event/Script/SubMission/M061/EM1710/MM_M061_EM1715.MM_M061_EM1715_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
カスタムイベント_0()
BattleSetting()
OnDestroyed_イベント_0(DestroyedActor: Actor)
```

### MM_M061_EM1715_Hit_C

Texts: `mm_em0173`. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/SubMission/M061/EM1710/MM_M061_EM1715_Hit.MM_M061_EM1715_Hit_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M061_EM2020_C

Quest 150, *Beastly Battle of Wits*. Texts: `mm_em2020`. On map 61, Da'at: Minato. Battle 145.

`/Game/Blueprints/Event/Script/SubMission/M061/EM2020/MM_M061_EM2020.MM_M061_EM2020_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
ResultFadeFunc()
StartCameraFocus()
EndBattle_Event()
OnDestroyed_EncountEvent(DestroyedActor: Actor)
StartEventBattle()
StartQuizTalk()
EndTalk()
StartTalk()
```

### MM_M061_EM2030_C

Quest 151, *Brawny Ambitions*. Texts: `MissionInfo`, `mm_em2030`. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/SubMission/M061/EM2030/MM_M061_EM2030.MM_M061_EM2030_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
ReportMSG()
AddEntryMission()
CameraFocus()
FirstEvent()
TalkStart()
PlayerPawnTeleport()
```

### MM_M061_EM2040_C

Quest 152, *Guide to the Lost*. Texts: `MissionInfo`, `mm_em2040`, `mm_em2042`. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/SubMission/M061/EM2040/MM_M061_EM2040.MM_M061_EM2040_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
ReportMSG()
AddEntryMission()
CameraFocus()
TalkStart()
PlayerPawnTeleport()
ResultFadeFunc_2040()
```

### MM_M061_EM2041_FirstEvent_C

Quest 152, *Guide to the Lost*. Texts: `mm_em2040`. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/SubMission/M061/EM2040/MM_M061_EM2041_FirstEvent.MM_M061_EM2041_FirstEvent_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
Light Intensity()
RotateActor()
EvtDis_Finish_イベント_0()
```

### MM_M201_EM2040_C

Texts: `mm_em2041`. On map 201, Behind a battle in the real Tokyo. Battle 147.

`/Game/Blueprints/Event/Script/SubMission/M061/EM2040/MM_M201_EM2040.MM_M201_EM2040_C`, a kind of `BP_EventMissionBaseCommon_C`.

```lua
BattleStandBy()
BattleEnd()
OnDestroyed_イベント_0(DestroyedActor: Actor)
EndQuest()
StartQuest()
```

### MM_M061_EM2240_C

Quest 172, *Rite of Resurrection*. Texts: `mm_em2240`. On map 61, Da'at: Minato. Battle 38.

`/Game/Blueprints/Event/Script/SubMission/M061/EM2240/MM_M061_EM2240.MM_M061_EM2240_C`, a kind of `BP_EventMissionBase_HitAction_C`.

```lua
EvtDis_FinishComplete()
Evt_Finish()
EvtDis_Finish()
Entry()
EndEvent2()
EndEvent()
BattleEnd()
OnDestroyed_イベント_0(DestroyedActor: Actor)
BattleStandby()
EndTalk()
result fade func()
```

### MM_M061_EM2241_C

Belongs to quest 172, *Rite of Resurrection*. Texts: `mm_em2240`, `npc_m061_b`. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/SubMission/M061/EM2240/MM_M061_EM2241.MM_M061_EM2241_C`, a kind of `BP_EventMissionBase_HitAction_C`.

```lua
EndEvent()
CameraFocus()
```

### MM_M061_EM2242_C

Belongs to quest 172, *Rite of Resurrection*. Texts: `mm_em2240`, `npc_m061_b`. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/SubMission/M061/EM2240/MM_M061_EM2242.MM_M061_EM2242_C`, a kind of `BP_EventMissionBase_HitAction_C`.

```lua
EndEvent()
CameraFocus()
```

### MM_M061_EM2243_C

Belongs to quest 172, *Rite of Resurrection*. Texts: `mm_em2240`, `npc_m061_b`. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/SubMission/M061/EM2240/MM_M061_EM2243.MM_M061_EM2243_C`, a kind of `BP_EventMissionBase_HitAction_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
EndEvent()
CameraFocus()
```

### MM_M061_EM2244_C

Belongs to quest 172, *Rite of Resurrection*. Texts: `mm_em2240`, `npc_m061_b`. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/SubMission/M061/EM2240/MM_M061_EM2244.MM_M061_EM2244_C`, a kind of `BP_EventMissionBase_HitAction_C`.

```lua
EndEvent()
CameraFocus()
```

### MM_M061_EM2245_C

Belongs to quest 172, *Rite of Resurrection*. Texts: `mm_em2240`. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/SubMission/M061/EM2240/MM_M061_EM2245.MM_M061_EM2245_C`, a kind of `BP_EventMissionBase_HitAction_C`.

```lua
EndEvent()
CameraFocus()
```

### MM_M061_EM2246_C

Belongs to quest 172, *Rite of Resurrection*. Texts: `mm_em2240`. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/SubMission/M061/EM2240/MM_M061_EM2246.MM_M061_EM2246_C`, a kind of `BP_EventMissionBase_HitAction_C`.

```lua
EndEvent()
CameraFocus()
```

### MM_M061_EM2380_C

Quest 186, *To New Horizons*. Texts: `mm_em2380`. On map 61, Da'at: Minato. Battle 228.

`/Game/Blueprints/Event/Script/SubMission/M061/EM2380/MM_M061_EM2380.MM_M061_EM2380_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
InterruptEvent()
RotateMoshobou()
AfterBattle()
OnDestroyed_Event(DestroyedActor: Actor)
MoveDev272()
MoveDev289()
TraportEvent()
EndTalk()
StartFirstEvent()
StartRepeatEvent()
StartRetryEvent()
StartBattleEvent()
```

### MM_M061_EM2381_C

Belongs to quest 186, *To New Horizons*. Texts: `mm_em2380`. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/SubMission/M061/EM2380/MM_M061_EM2381.MM_M061_EM2381_C`, a kind of `BP_DevilControlBase_C`.

```lua
EndTalk()
```

### MM_M061_EM2383_C

Belongs to quest 186, *To New Horizons*. Texts: `mm_em2380`. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/SubMission/M061/EM2380/MM_M061_EM2383.MM_M061_EM2383_C`, a kind of `BP_EventMissionBase_C`.

```lua
ShrinkEmitter()
RotateMoshobou()
```

### MM_M061_EM2384_C

Belongs to quest 186, *To New Horizons*. Texts: `mm_em2380`. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/SubMission/M061/EM2380/MM_M061_EM2384.MM_M061_EM2384_C`, a kind of `BP_DevilControlBase_C`.

```lua
MakeSelectArray() -> ReturnArray: list of name, CursorPos: integer, IsGray: list of boolean, UseCancel: boolean
```

### MM_M061_EM2385_C

Belongs to quest 186, *To New Horizons*. Texts: `mm_em2380`. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/SubMission/M061/EM2380/MM_M061_EM2385.MM_M061_EM2385_C`, a kind of `BP_DevilControlBase_C`.

```lua
FirstTalk()
EndTalk()
```

### MM_M061_EM0020_C

Quest 5, *The Angels' Request*. Texts: `mm_em0020`. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/SubMission/M061/MM_M061_EM0020.MM_M061_EM0020_C`, a kind of `BP_EventMissionBase_HitAction_C`.

```lua
EvtDis_Finish()
Evt_FinishComplete()
FocusMissionEnd()
FinishMission()
actor dead()
Re Entry()
Not Report()
Can Report()
End Mission()
ResultFadeFunc()
```

### MM_M061_EM0021_C

Quest 5, *The Angels' Request*. On map 61, Da'at: Minato. Battle 34.

`/Game/Blueprints/Event/Script/SubMission/M061/MM_M061_EM0021.MM_M061_EM0021_C`, a kind of `BP_EventMissionBase_HitAction_C`.

```lua
Evt_FinishComplete()
EvtDis_Finish()
OnDestroyed_イベント_0(DestroyedActor: Actor)
EndBattle_イベント_0()
End Mission()
E2031_Event()
```

### MM_M061_EM0021_Ready_C

Texts: `mm_em0021`. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/SubMission/M061/MM_M061_EM0021_Ready.MM_M061_EM0021_Ready_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M061_EM1010_C

Quest 6, *No Stone Unturned*. Texts: `mm_em1010`. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/SubMission/M061/MM_M061_EM1010.MM_M061_EM1010_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
CloseMsgWindow()
CameraFocus()
Fast Report()
End Mission()
After Complete()
Not Report()
Can Report()
Can Entry()
Before Entry()
```

### MM_M061_EM1020_C

Quest 7, *The Ultimate Omelet*. Texts: `mm_em1020`. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/SubMission/M061/MM_M061_EM1020.MM_M061_EM1020_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
CloseMsgWindow()
CameraFocus()
Leave Event()
dev leave()
dev motion()
Fast Report()
End Mission()
After Complete()
Not Report()
Can Report()
Can Entry()
Before Entry()
```

### MM_M061_EM1030_C

Quest 8, *The Cursed Mermaids*. Texts: `mm_em1030`, `mm_em1040`. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/SubMission/M061/MM_M061_EM1030.MM_M061_EM1030_C`, a kind of `BP_EventMissionBase_HitAction_C`.

```lua
Evt_FinishComplete()
EvtDis_Finish()
FocusMissionEnd()
CloseMsgWindow()
CameraFocus()
Complete EM1040()
Entry EM1040()
Complete EM1030()
Entry EM1030()
Complete Mission Event()
Entry Mission Event()
Not Report EM1040()
Can Repor EM1040()
Re Entry EM1040()
EM_1040()
EM_1030()
Re Entry()
Not Report()
Can Report()
End Mission()
ResultFadeFunc()
```

### MM_M061_EM1031_C

Quest 8, *The Cursed Mermaids*. Texts: `mm_em1031`. On map 61, Da'at: Minato. Battle 36.

`/Game/Blueprints/Event/Script/SubMission/M061/MM_M061_EM1031.MM_M061_EM1031_C`, a kind of `BP_EventMissionBase_HitAction_C`.

```lua
OnDestroyed_イベント_0(DestroyedActor: Actor)
Dev Motion()
Dev Rot Stop()
Dev Rot Start()
Look Stop()
Look Dev()
EndBattle_イベント_0()
End Mission()
```

### MM_M061_EM1031_Ready_C

Belongs to quest 8, *The Cursed Mermaids*. Texts: `mm_em1031`. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/SubMission/M061/MM_M061_EM1031_Ready.MM_M061_EM1031_Ready_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M061_EM1041_C

Quest 9, *The Demon of the Spring*. Texts: `mm_em1041`. On map 61, Da'at: Minato. Battle 37.

`/Game/Blueprints/Event/Script/SubMission/M061/MM_M061_EM1041.MM_M061_EM1041_C`, a kind of `BP_EventMissionBase_HitAction_C`.

```lua
OnDestroyed_イベント_0(DestroyedActor: Actor)
Re talk2()
Re talk()
End mission()
Battle Start()
dev_motion2()
EndBattle_イベント_0()
Clear Mission()
```

### MM_M061_EM1050_New_C

Quest 13, *Talisman Hunt*. Texts: `mm_em1050`. On map 61, Da'at: Minato. Battle 84.

`/Game/Blueprints/Event/Script/SubMission/M061/MM_M061_EM1050_New.MM_M061_EM1050_New_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
FocusMissionEnd()
CloseMsgWindow()
CameraFocus()
OnDestroyed_イベント_0(DestroyedActor: Actor)
EndBattle_イベント_0()
Talk Start()
Before_Entry()
After_Complete()
Can_Report()
Can_Entry()
Not_Report()
End Mission()
ResultFadeFunc()
```

### MM_M061_EM1060_C

Quest 56, *To Cure a Curse*. Texts: `mm_em1060`. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/SubMission/M061/MM_M061_EM1060.MM_M061_EM1060_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_Finish()
Evt_FinishComplete()
CloseMsgWindow()
CameraFocus()
EndMission()
TalkStart()
```

### MM_M061_EM1360_C

Quest 38, *Keeper of the West*. Texts: `mm_em1350`. On map 61, Da'at: Minato. Battle 18.

`/Game/Blueprints/Event/Script/SubMission/M061/MM_M061_EM1360.MM_M061_EM1360_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
BattleStandby()
CloseMsgWindow()
CameraFocus()
OnDestroyed_イベント_0(DestroyedActor: Actor)
EndBattle_イベント_0()
BattleStart()
EndMission()
TalkStart()
```

### MM_M061_EM1382_C

Quest 40, *The Egyptians' Fate*. Texts: `mm_em1380`. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/SubMission/M061/MM_M061_EM1382.MM_M061_EM1382_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M061_EM1383_C

Belongs to quest 40, *The Egyptians' Fate*. Texts: `mm_em1380`. On map 61, Da'at: Minato. Battle 108.

`/Game/Blueprints/Event/Script/SubMission/M061/MM_M061_EM1383.MM_M061_EM1383_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
NahobinoMotionPlay()
OnDestroyed_イベント_0(DestroyedActor: Actor)
MoveEnd()
```

### MM_M061_EM1400_C

Quest 42, *The Succession of Ra*. Texts: `mm_em1400`. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/SubMission/M061/MM_M061_EM1400.MM_M061_EM1400_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
FocusMissionEnd()
CloseMsgWindow()
CameraFocus()
ReSelect()
OldTale()
TalkStart()
EndMission()
```

### MM_M061_EM1610_C

Quest 68, *Bully Breaker*. Texts: `mm_em1610`. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/SubMission/M061/MM_M061_EM1610.MM_M061_EM1610_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_Finish()
Evt_FinishComplete()
CloseMsgWindow()
CameraFocus()
EndMission()
TalkStart()
ResultFadeFunc()
```

### MM_M061_EM1620_C

Quest 69, *Pollution Panic*. Texts: `mm_em1620`. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/SubMission/M061/MM_M061_EM1620.MM_M061_EM1620_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_Finish()
Evt_FinishComplete()
CloseMsgWindow()
CameraFocus()
EndMission()
TalkStart()
ResultFadeFunc()
```

### MM_M061_EM1630_C

Quest 70, *The Water Nymph*. Texts: `mm_em1630`. On map 61, Da'at: Minato. Battle 97.

`/Game/Blueprints/Event/Script/SubMission/M061/MM_M061_EM1630.MM_M061_EM1630_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_Finish()
Evt_FinishComplete()
E2018()
FocusMissionEnd()
EndEvent()
FirstEvent()
CloseMsgWindow()
CameraFocus()
OnDestroyed_イベント_0(DestroyedActor: Actor)
BattleEnd()
SpawnFriend()
AddEntryMission()
BattleStandby()
PartyJoin()
EndMission()
TalkStart()
```

### MM_M061_EM1631_C

Belongs to quest 70, *The Water Nymph*. Texts: `mm_em1630`. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/SubMission/M061/MM_M061_EM1631.MM_M061_EM1631_C`, a kind of `BP_EventMissionBase_C`.

```lua
CloseMsgWindow()
TalkEnd()
TalkStart()
CameraFocus()
```

### MM_M061_EM1640_C

Quest 71, *The Spirit of Love*. Texts: `mm_em1640`. On map 61, Da'at: Minato. Battle 98.

`/Game/Blueprints/Event/Script/SubMission/M061/MM_M061_EM1640.MM_M061_EM1640_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_Finish()
Evt_FinishComplete()
FocusMissionEnd()
CameraFocus()
EndMission()
CloseMsgWindow()
OnDestroyed_イベント_0(DestroyedActor: Actor)
BattleEnd()
SpawnFriend()
AddEntryMission()
BattleStandby()
PartyJoin()
TalkStart()
```

### MM_M061_EM2050_C

Quest 153, *Picture-Perfect Debut*. Texts: `mm_em2050`, `mm_em2300`. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/SubMission/M061/MM_M061_EM2050.MM_M061_EM2050_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
Start_EM2300_Talk()
ReEntry()
EndMission()
IconFlagCtrl()
```

### MM_M061_EM2190_C

Quest 167, *Home Sweet Home*. Texts: `mm_em2190`. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/SubMission/M061/MM_M061_EM2190.MM_M061_EM2190_C`, a kind of `BP_EventMissionBase_HitAction_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
EvtDis_Finish_Complete()
ReEntry()
EndMission()
EvtDis_Finish_イベント_0()
```

### MM_M061_EM2220_C

Quest 170, *She Who Rules the Night*. Texts: `mm_em2220`. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/SubMission/M061/MM_M061_EM2220.MM_M061_EM2220_C`, a kind of `BP_EventMissionBase_HitAction_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
ReDirectReport()
ReTimeFall()
ReTimeSuccess()
MapFocusEnd2()
DirectReport(DirectEnd: boolean)
MapFocusEnd1()
MapFocusEnd0()
Focus()
MapFocus(Int: integer)
TA_Start()
EvtDis_Finish_Complete()
NowOtherTimeAttack()
ReTry()
ReEntry()
EndMission()
EvtDis_Finish_イベント_0()
```

### MM_M061_EM2221_C

Quest 170, *She Who Rules the Night*. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/SubMission/M061/MM_M061_EM2221.MM_M061_EM2221_C`, a kind of `BP_EventMissionBase_C`.

```lua
EvtDis_EndAction_イベント_0()
```

### MM_M061_EM2530_C

Quest 201, *Knocking on Death's Door*. Texts: `mm_em2530`. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/SubMission/M061/MM_M061_EM2530.MM_M061_EM2530_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
FocusMissionEnd()
EndTalk()
StartTalk()
```

### MM_M061_EM2531_C

Quest 201, *Knocking on Death's Door*. Texts: `mm_em2530`. On map 61, Da'at: Minato. Battle 144.

`/Game/Blueprints/Event/Script/SubMission/M061/MM_M061_EM2531.MM_M061_EM2531_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
EndBattle()
OnDestroyed_Event(DestroyedActor: Actor)
StartTalk()
```

### MM_M061_EM2601_C

Quest 208, *Sakura Cinders of the East*. Texts: `mm_em2600`. On map 61, Da'at: Minato. Battle 166.

`/Game/Blueprints/Event/Script/SubMission/M061/MM_M061_EM2601.MM_M061_EM2601_C`, a kind of `BP_EventMissionBase_C`.

```lua
StartNPCCamera()
StartJoinTalk()
ToBattle()
EndBattle()
OnDestroyed_Event(DestroyedActor: Actor)
ToReportTalk()
StartNotReportTalk()
EndTalk()
StartReportEvent()
StartBattleEvent()
StartFirstTakeEvent()
```

### MM_M062_EM2060_C

Texts: `mm_em2060`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/SubMission/M062/EM2060/MM_M062_EM2060.MM_M062_EM2060_C`, a kind of `BP_EventMissionBase_C`.

```lua
EvtDis_FinishComplete()
Evt_Finish()
StartCheck()
NearLandingEvent()
EventBinding()
AddHitAmount()
EndCameraFocus()
StartCameraFocus()
TalkEndCamera()
TalkStartCamera()
RespawnMagatsuhi()
LandHitEvent()
RespawnEventMagatsuhi()
ReplaceToMapMagatsuhi()
ReplaceToEventMagatsuhi()
EndTalk()
StartTalk()
```

### MM_M062_EM2110_C

Quest 159, *Heart of Garnet*. Texts: `mm_em2111`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/SubMission/M062/EM2110/MM_M062_EM2110.MM_M062_EM2110_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
FocusMissionENd_Event()
EndTalk()
StartTalk()
```

### MM_M062_EM2110_Enemy_C

Quest 159, *Heart of Garnet*. Texts: `mm_em2111`. On map 62, Da'at: Shinagawa. Battle 171.

`/Game/Blueprints/Event/Script/SubMission/M062/EM2110/MM_M062_EM2110_Enemy.MM_M062_EM2110_Enemy_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
ResultFadeFunc()
MoveVirvure()
MissionComplete()
Selected_NotKill()
Selected_Kill()
BattleEnd()
OnDestroyed_Encount(DestroyedActor: Actor)
PrepareBattle()
StartRotate()
EndWalk()
StartTalk()
PrepareEvent()
StartAddEvent_Chaos()
StartAddEvent_Law()
```

### MM_M062_EM2111_C

On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/SubMission/M062/EM2110/MM_M062_EM2111.MM_M062_EM2111_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M062_EM2430_C

Quest 191, *Pixie on the Case*. Texts: `mm_em2430`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/SubMission/M062/EM2430/MM_M062_EM2430.MM_M062_EM2430_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
EndTalk_Interrupted()
InterruptEvent()
Report_Resume()
ResultFade()
MovePixy()
StartQuizTalk()
TurnPixy()
Traport()
EndTalk()
StartRetryTalk()
StartCanEntryTalk()
StartEntryTalk()
StartFirstTalk()
ProcMiitsuGetEvent()
OnDestroyed_Event(DestroyedActor: Actor)
OnSystemFinished_Event(PSystem: ParticleSystemComponent)
Start_MiitsuAnim()
```

### MM_M062_EM2440_C

Quest 192, *Infiltrate the Demon Feast*. Texts: `mm_em2440`. On map 62, Da'at: Shinagawa. Battle 170.

`/Game/Blueprints/Event/Script/SubMission/M062/EM2440/MM_M062_EM2440.MM_M062_EM2440_C`, a kind of `BP_EventMissionBase_HitAction_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
InterruptEvent()
RotateAmanozako(from: integer, to: integer)
OnArrived_Event()
ResultFadeFunc()
EndBattle_Event()
OnDestroyed_Encount(DestroyedActor: Actor)
MoveAmanozako(from_index: integer, to_index: integer)
StartBattleEvent()
CheckExistAmanozako()
MissionEntry()
TraportEvent()
EndTalk()
IchiroRotate(isTurnRight: boolean, FromIndex: integer, ToIndex: integer)
```

### MM_M062_EM2441_C

Belongs to quest 192, *Infiltrate the Demon Feast*. Texts: `mm_em2440`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/SubMission/M062/EM2440/MM_M062_EM2441.MM_M062_EM2441_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
OnArrived_Event_1()
OnArrived_Event_0()
SetPlayerLookAt(Enable: boolean)
```

### MM_M062_EM2442_C

Belongs to quest 192, *Infiltrate the Demon Feast*. Texts: `mm_em2440`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/SubMission/M062/EM2440/MM_M062_EM2442.MM_M062_EM2442_C`, a kind of `BP_DevilControlBase_C`.

```lua
EndTalk()
StartEvent()
StartNPCTalk()
```

### MM_M062_EM2443_C

Belongs to quest 192, *Infiltrate the Demon Feast*. Texts: `mm_em2440`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/SubMission/M062/EM2440/MM_M062_EM2443.MM_M062_EM2443_C`, a kind of `BP_EventMissionBase_C`.

```lua
EndTalk()
StartEvent()
StartNPCTalk()
MoveAmanozako()
```

### MM_M062_EM2446_C

Belongs to quest 192, *Infiltrate the Demon Feast*. Texts: `mm_em2440`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/SubMission/M062/EM2440/MM_M062_EM2446.MM_M062_EM2446_C`, a kind of `BP_EventMissionBase_C`.

```lua
EndTalk()
TurnAmanozako()
StartEvent()
StartNPCTalk()
```

### MM_M062_EM2448_C

Belongs to quest 192, *Infiltrate the Demon Feast*. Texts: `mm_em2440`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/SubMission/M062/EM2440/MM_M062_EM2448.MM_M062_EM2448_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
SpawnChara()
EndMoved()
```

### MM_M062_EM2449_C

Belongs to quest 192, *Infiltrate the Demon Feast*. Texts: `mm_em2440`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/SubMission/M062/EM2440/MM_M062_EM2449.MM_M062_EM2449_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M062_EM2454_C

Texts: `mm_em2440`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/SubMission/M062/EM2440/MM_M062_EM2454.MM_M062_EM2454_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
EndMoved()
```

### MM_M062_EM1070_C

Quest 57, *Chakra Drop Chomp*. Texts: `mm_em1070`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/SubMission/M062/MM_M062_EM1070.MM_M062_EM1070_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_Finish()
Evt_FinishComplete()
CloseMsgWindow()
CameraFocus()
EndMission()
TalkStart()
```

### MM_M062_EM1080_C

Quest 58, *Iced Out*. Texts: `mm_em1080`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/SubMission/M062/MM_M062_EM1080.MM_M062_EM1080_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_Finish()
Evt_FinishComplete()
CloseMsgWindow()
CameraFocus()
EndMission()
TalkStart()
```

### MM_M062_EM1110_C

Quest 14, *The Root of the Problem*. Texts: `mm_em1110`, `mm_em1172`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/SubMission/M062/MM_M062_EM1110.MM_M062_EM1110_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
CloseMsgWindow()
CameraFocus()
Talk_EM1170()
Talk Start()
End Mission()
```

### MM_M062_EM1120_C

Quest 15, *Can I Keep Them?*. Texts: `mm_em1120`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/SubMission/M062/MM_M062_EM1120.MM_M062_EM1120_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
CloseMsgWindow()
CameraFocus()
Talk Start()
End Mission()
CheckNaviMothmanFogGridOpen()
```

### MM_M062_EM1130_C

Quest 16, *Birds of a Feather*. Texts: `mm_em1130`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/SubMission/M062/MM_M062_EM1130.MM_M062_EM1130_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
FocusMissionEnd2()
FocusMissionEnd()
CloseMsgWindow()
EarlyClear()
CameraFocus()
Talk Start()
End Mission()
```

### MM_M062_EM1132_C

Texts: `mm_em1132`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/SubMission/M062/MM_M062_EM1132.MM_M062_EM1132_C`, a kind of `BP_EventMissionBase_C`.

```lua
CloseMsgWindow()
CameraFocus()
Focus()
```

### MM_M062_EM1133_C

Texts: `mm_em1132`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/SubMission/M062/MM_M062_EM1133.MM_M062_EM1133_C`, a kind of `BP_EventMissionBase_C`.

```lua
TalkEnd()
```

### MM_M062_EM1140_C

Quest 17, *Kumbhanda's Bottle*. Texts: `mm_em1140`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/SubMission/M062/MM_M062_EM1140.MM_M062_EM1140_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
CloseMsgWindow()
CameraFocus()
EarlyClear()
Talk Start()
End Mission()
ResultFadeFunc()
```

### MM_M062_EM1150_C

Quest 18, *A Goddess Stolen*. Texts: `mm_em1150`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/SubMission/M062/MM_M062_EM1150.MM_M062_EM1150_C`, a kind of `BP_EventMissionBase_HitAction_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
StartAddEvent()
ResultFadeEvt()
FocusMissionEnd()
MissionReport()
CloseMsgWindow()
CameraFocus()
End Mission()
ResultFadeFunc()
```

### MM_M062_EM1151_Hit_C

Quest 18, *A Goddess Stolen*. Texts: `mm_em1151`. On map 62, Da'at: Shinagawa. Battle 73.

`/Game/Blueprints/Event/Script/SubMission/M062/MM_M062_EM1151_Hit.MM_M062_EM1151_Hit_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
BattleReady()
OnDestroyed_イベント_0(DestroyedActor: Actor)
EndBattle_イベント_0()
MoveFinish()
```

### MM_M062_EM1151_Ready_C

Belongs to quest 18, *A Goddess Stolen*. Texts: `mm_em1151`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/SubMission/M062/MM_M062_EM1151_Ready.MM_M062_EM1151_Ready_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M062_EM1160_C

Quest 19, *The Tyrant of Tennozu*. Texts: `mm_em1160`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/SubMission/M062/MM_M062_EM1160.MM_M062_EM1160_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
FocusMissionEnd()
CloseMsgWindow()
CameraFocus()
Mission Finish()
Talk Start()
End Mission()
ResultFadeFunc()
```

### MM_M062_EM1161_A_C

Quest 19, *The Tyrant of Tennozu*. Texts: `mm_em1161`. On map 62, Da'at: Shinagawa. Battle 72.

`/Game/Blueprints/Event/Script/SubMission/M062/MM_M062_EM1161_A.MM_M062_EM1161_A_C`, a kind of `BP_EventMissionBase_C`.

```lua
BattleStandby()
OnDestroyed_イベント_0(DestroyedActor: Actor)
EndBattle_イベント_0()
TalkEnd()
CloseMsgWindow()
TalkStart()
CameraFocus()
```

### MM_M062_EM1170_C

Quest 20, *The One I Love*. Texts: `mm_em1170`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/SubMission/M062/MM_M062_EM1170.MM_M062_EM1170_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
FocusMissionEnd()
CloseMsgWindow()
CameraFocus()
Talk Makka()
Talk Start()
End Mission()
ResultFadeFunc()
```

### MM_M062_EM1180_C

Quest 21, *A Wish for a Fish*. Texts: `mm_em1180`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/SubMission/M062/MM_M062_EM1180.MM_M062_EM1180_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
StartAddEvent()
CloseMsgWindow()
CameraFocus()
Talk Start()
End Mission()
```

### MM_M062_EM1181_C

Quest 21, *A Wish for a Fish*. Texts: `mm_em1182`. On map 62, Da'at: Shinagawa. Battle 85.

`/Game/Blueprints/Event/Script/SubMission/M062/MM_M062_EM1181.MM_M062_EM1181_C`, a kind of `BP_EventMissionBase_C`.

```lua
OnDestroyed_イベント_0(DestroyedActor: Actor)
BattleStandby()
Finish Misson()
EndBattle_イベント_0()
Talk Start()
End Mission()
```

### MM_M062_EM1190_C

Quest 61, *Magic from the East*. Texts: `mm_em1190`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/SubMission/M062/MM_M062_EM1190.MM_M062_EM1190_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_Finish()
Evt_FinishComplete()
CloseMsgWindow()
CameraFocus()
EndMission()
TalkStart()
```

### MM_M062_EM1300_C

Quest 72, *The Falcon's Head*. Texts: `mm_em1300`, `mm_em1400`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/SubMission/M062/MM_M062_EM1300.MM_M062_EM1300_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_Finish()
Evt_FinishComplete()
FocusMissionEnd2()
CloseMsgWindow()
CameraFocus()
OldTale()
EndMission()
TalkStart()
```

### MM_M062_EM1331_C

Quest 35, *The Ancient Guardian*. Texts: `mm_em1330`. On map 62, Da'at: Shinagawa. Battle 16.

`/Game/Blueprints/Event/Script/SubMission/M062/MM_M062_EM1331.MM_M062_EM1331_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
FinishMission()
OnDestroyed_イベント_0(DestroyedActor: Actor)
BattleStandby()
EndMission()
EndBattle_イベント_0()
ResultFadeFunc()
```

### MM_M062_EM1340_C

Quest 36, *Keeper of the South*. Texts: `mm_em1340`. On map 62, Da'at: Shinagawa. Battle 17.

`/Game/Blueprints/Event/Script/SubMission/M062/MM_M062_EM1340.MM_M062_EM1340_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
BattleStandby()
CloseMsgWindow()
CameraFocus()
OnDestroyed_イベント_0(DestroyedActor: Actor)
EndBattle_イベント_0()
BattleStart()
EndMission()
TalkStart()
```

### MM_M062_EM1401_C

Quest 42, *The Succession of Ra*. Texts: `mm_em1401`. On map 62, Da'at: Shinagawa. Battle 38.

`/Game/Blueprints/Event/Script/SubMission/M062/MM_M062_EM1401.MM_M062_EM1401_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
ChangeBGM()
MoveFinish()
OnDestroyed_イベント_0(DestroyedActor: Actor)
FinishMission()
StopKhons()
KillKhons()
ShakeStop()
CameraShake()
EndMission()
カスタムイベント_0()
BattleStandby()
EndMoved()
```

### MM_M062_EM1402_C

Quest 42, *The Succession of Ra*. Texts: `e0365`, `mm_em1402`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/SubMission/M062/MM_M062_EM1402.MM_M062_EM1402_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
CloseMsgWindow()
CameraFocus()
Finish()
AfterTalk()
TalkStart()
EndMission()
IconDataSetting()
```

### MM_M062_EM1403_C

Texts: `mm_em1400`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/SubMission/M062/MM_M062_EM1403.MM_M062_EM1403_C`, a kind of `BP_EventMissionBase_C`.

```lua
TalkStart()
```

### MM_M062_EM1650_C

Quest 75, *Those Seeking Sanctuary*. Texts: `mm_em1650`. On map 62, Da'at: Shinagawa. Battle 103.

`/Game/Blueprints/Event/Script/SubMission/M062/MM_M062_EM1650.MM_M062_EM1650_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_Finish()
Evt_FinishComplete()
FocusMissionEnd()
CloseMsgWindow()
CameraFocus()
OnDestroyed_イベント_0(DestroyedActor: Actor)
BattleEnd()
AddEntryMission()
BattleStandby()
PartyJoin()
EndMission()
TalkStart()
StartAddEvent()
```

### MM_M062_EM1660_C

Quest 76, *Holding the Line*. Texts: `mm_em1660`. On map 62, Da'at: Shinagawa. Battle 102.

`/Game/Blueprints/Event/Script/SubMission/M062/MM_M062_EM1660.MM_M062_EM1660_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_Finish()
Evt_FinishComplete()
FocusMissionEnd()
CloseMsgWindow()
CameraFocus()
AddEntryMission()
OnDestroyed_イベント_0(DestroyedActor: Actor)
BattleEnd()
BattleStandby()
PartyJoin()
EndMission()
TalkStart()
StartAddEvent()
```

### MM_M062_EM2040_C

On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/SubMission/M062/MM_M062_EM2040.MM_M062_EM2040_C`, a kind of `BP_EventMissionBase_C`.

```lua
EndTalk()
CameraFocus()
```

### MM_M062_EM2090_C

Quest 157, *Supply Run*. Texts: `mm_em2090`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/SubMission/M062/MM_M062_EM2090.MM_M062_EM2090_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
StartFirstEvent()
ResultFade_Func()
Start_ReportTalk()
StartTalk()
EndTalk()
EntryDialog()
TurnYuduru(startTP: TargetPoint, endTP: TargetPoint)
NoticeYuduru()
```

### MM_M062_EM2120_C

Quest 160, *Song of Nostalgia*. Texts: `mm_em2120`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/SubMission/M062/MM_M062_EM2120.MM_M062_EM2120_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
FailSongQuiz()
StartSongTalk()
StartReportTalk()
StartRotate()
EndTalk()
StartTalk()
```

### MM_M062_EM2210_C

Quest 169, *The One I (Still) Love*. Texts: `mm_em2210`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/SubMission/M062/MM_M062_EM2210.MM_M062_EM2210_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
EndMission()
```

### MM_M062_EM2212_C

Quest 169, *The One I (Still) Love*. Texts: `mm_em2210`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/SubMission/M062/MM_M062_EM2212.MM_M062_EM2212_C`, a kind of `BP_EventMissionBase_C`.

```lua
EndMission()
```

### MM_M062_EM2450_C

Texts: `mm_em2910`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/SubMission/M062/MM_M062_EM2450.MM_M062_EM2450_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
```

### MM_M062_EM2490_C

Quest 197, *Brawny Ambitions II*. Texts: `mm_em2030`, `mm_em2490`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/SubMission/M062/MM_M062_EM2490.MM_M062_EM2490_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_Finish()
Evt_FinishComplete()
StartReport()
EndTalk()
StartTalk()
```

### MM_M063_EM2390_C

Quest 187, *Trial of the Seven Stars*. Texts: `mm_em2390`. On map 63, Da'at: Chiyoda.

`/Game/Blueprints/Event/Script/SubMission/M063/EM2390/MM_M063_EM2390.MM_M063_EM2390_C`, a kind of `BP_EventMissionBase_HitAction_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
InterruptEvent()
FallingDev128()
StartReportTalk()
EntryTalk()
TraportEvent()
EndTalk()
```

### MM_M063_EM2390_ReStart_C

Quest 187, *Trial of the Seven Stars*. Texts: `mm_em2390`. On map 63, Da'at: Chiyoda.

`/Game/Blueprints/Event/Script/SubMission/M063/EM2390/MM_M063_EM2390_Restart.MM_M063_EM2390_ReStart_C`, a kind of `BP_EventMissionBase_Direct_C`.

```lua
Resarch_RestartPoint() -> ReStartNo: integer
```

### MM_M063_EM2390_Start_C

Belongs to quest 187, *Trial of the Seven Stars*. Texts: `mm_em2390`. On map 63, Da'at: Chiyoda.

`/Game/Blueprints/Event/Script/SubMission/M063/EM2390/MM_M063_EM2390_Start.MM_M063_EM2390_Start_C`, a kind of `BP_EventMissionBase_Direct_C`.

```lua
MovePlayer()
```

### MM_M063_EM2390_ViewPoint_C

Belongs to quest 187, *Trial of the Seven Stars*. Texts: `mm_em2390`. On map 63, Da'at: Chiyoda.

`/Game/Blueprints/Event/Script/SubMission/M063/EM2390/MM_M063_EM2390_ViewPoint.MM_M063_EM2390_ViewPoint_C`, a kind of `BP_EventMissionBase_C`.

```lua
ScaleUpEffects()
ReScaleEffects()
ClearEffects()
```

### MM_M063_EM2392_C

Belongs to quest 187, *Trial of the Seven Stars*. Texts: `mm_em2390`. On map 63, Da'at: Chiyoda.

`/Game/Blueprints/Event/Script/SubMission/M063/EM2390/MM_M063_EM2392.MM_M063_EM2392_C`, a kind of `BP_DevilControlBase_C`.

```lua
CheckRestartPoint() -> return_index: integer
```

### MM_M063_EM2397_C

Belongs to quest 187, *Trial of the Seven Stars*. Texts: `mm_em2390`. On map 63, Da'at: Chiyoda.

`/Game/Blueprints/Event/Script/SubMission/M063/EM2390/MM_M063_EM2397.MM_M063_EM2397_C`, a kind of `BP_DevilControlBase_C`.

```lua
FocusEnd()
```

### MM_M063_EM1090_C

Quest 59, *Lighting the Way*. Texts: `mm_em1090`. On map 63, Da'at: Chiyoda.

`/Game/Blueprints/Event/Script/SubMission/M063/MM_M063_EM1090.MM_M063_EM1090_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_Finish()
Evt_FinishComplete()
CloseMsgWindow()
CameraFocus()
EndMission()
TalkStart()
```

### MM_M063_EM1200_C

Quest 62, *Stones of Malice*. Texts: `mm_em1200`. On map 63, Da'at: Chiyoda.

`/Game/Blueprints/Event/Script/SubMission/M063/MM_M063_EM1200.MM_M063_EM1200_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_Finish()
Evt_FinishComplete()
CloseMsgWindow()
CameraFocus()
EndMission()
TalkStart()
```

### MM_M063_EM1210_C

Quest 24, *The Search for Oyamatsumi*. Texts: `mm_em1210`. On map 63, Da'at: Chiyoda.

`/Game/Blueprints/Event/Script/SubMission/M063/MM_M063_EM1210.MM_M063_EM1210_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete2()
Evt_Finish()
CloseMsgWindow()
CameraFocus()
RebornOyama()
TalkStart()
End_Mission()
```

### MM_M063_EM1211_C

Quest 24, *The Search for Oyamatsumi*. Texts: `mm_em1210`. On map 63, Da'at: Chiyoda.

`/Game/Blueprints/Event/Script/SubMission/M063/MM_M063_EM1211.MM_M063_EM1211_C`, a kind of `BP_EventMissionBase_C`.

```lua
CloseMsgWindow()
CameraFocus()
End_Mission()
TalkStart()
```

### MM_M063_EM1220_C

Quest 25, *One Mokoi's Trash...*. Texts: `mm_em1220`. On map 63, Da'at: Chiyoda.

`/Game/Blueprints/Event/Script/SubMission/M063/MM_M063_EM1220.MM_M063_EM1220_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
FocusMissionEnd()
CloseMsgWindow()
CameraFocus()
EndMission()
TalkStart()
```

### MM_M063_EM1230_HitAAction_C

Quest 26, *The Path to Myojin Forest*. Texts: `mm_em1230`. On map 63, Da'at: Chiyoda.

`/Game/Blueprints/Event/Script/SubMission/M063/MM_M063_EM1230_HitAAction.MM_M063_EM1230_HitAAction_C`, a kind of `BP_EventMissionBase_HitAction_C`.

```lua
EvtDis_Finish()
FocusMissionEnd()
KahakuNavi()
End_Mission()
TalkStart()
```

### MM_M063_EM1231_C

Quest 26, *The Path to Myojin Forest*. Texts: `mm_em1230`. On map 63, Da'at: Chiyoda.

`/Game/Blueprints/Event/Script/SubMission/M063/MM_M063_EM1231.MM_M063_EM1231_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
ResultFadeFunc()
```

### MM_M063_EM1240_C

Quest 27, *Glitter in Ginza*. Texts: `mm_em1240`. On map 63, Da'at: Chiyoda.

`/Game/Blueprints/Event/Script/SubMission/M063/MM_M063_EM1240.MM_M063_EM1240_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
CloseMsgWindow()
CameraFocus()
EndMission()
RetryTrade()
CancelTrade()
TalkStart()
```

### MM_M063_EM1241_Navi_C

Belongs to quest 27, *Glitter in Ginza*. Texts: `NaviDevil_Dev273`, `mm_em1240`. On map 63, Da'at: Chiyoda.

`/Game/Blueprints/Event/Script/SubMission/M063/MM_M063_EM1241_Navi.MM_M063_EM1241_Navi_C`, a kind of `BP_EventMissionBase_C`.

```lua
EndEvent2()
CloseMsgWindow()
CameraFocus()
EndEvent()
TalkStart()
```

### MM_M063_EM1250_C

Quest 28, *Clash with the Kunitsukami*. Texts: `mm_em1250`, `mm_em1330`, `mm_em2500`. On map 63, Da'at: Chiyoda. Battle 3.

`/Game/Blueprints/Event/Script/SubMission/M063/MM_M063_EM1250.MM_M063_EM1250_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
ReBattleEvent()
CloseMsgWindow()
CameraFocus()
OnDestroyed_イベント_0(DestroyedActor: Actor)
EM1250Entry()
EntryMissionSelect()
EndBattleEv()
EvetBattle()
TalkStart()
End_Mission()
FocusMissionEnd()
EM1330Entry()
EM1330_TalkStart()
```

### MM_M063_EM1251_C

Quest 28, *Clash with the Kunitsukami*. Texts: `mm_em1250`. On map 63, Da'at: Chiyoda.

`/Game/Blueprints/Event/Script/SubMission/M063/MM_M063_EM1251.MM_M063_EM1251_C`, a kind of `BP_EventMissionBase_C`.

```lua
CloseMsgWindow()
CameraFocus()
End_Mission()
TalkStart()
```

### MM_M063_EM1260_C

Quest 29, *The Horn of Plenty*. Texts: `mm_em1260`. On map 63, Da'at: Chiyoda.

`/Game/Blueprints/Event/Script/SubMission/M063/MM_M063_EM1260.MM_M063_EM1260_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
FocusMissionEnd()
CloseMsgWindow()
CameraFocus()
FinishEvent()
EM1290_Entry()
EM1290_Report()
EM1290_TalkStart()
EM1260_Report()
EM1260Entry()
CommonReport()
CommonEntry()
Report()
End_Mission()
EM1260_TalkStart()
```

### MM_M063_EM1270_C

Quest 30, *He of a Hundred Hands*. Texts: `mm_em1270`. On map 63, Da'at: Chiyoda.

`/Game/Blueprints/Event/Script/SubMission/M063/MM_M063_EM1270.MM_M063_EM1270_C`, a kind of `BP_EventMissionBase_C`.

```lua
FocusMissionEnd()
Evt_FinishComplete()
Evt_Finish()
CloseMsgWindow()
CameraFocus()
EntryReport()
End_MissionEX()
TalkStart()
End_Mission()
```

### MM_M063_EM1280_C

Quest 31, *The Angel of Destruction*. Texts: `mm_em1280`. On map 63, Da'at: Chiyoda.

`/Game/Blueprints/Event/Script/SubMission/M063/MM_M063_EM1280.MM_M063_EM1280_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_Finish()
FocusMissionEnd()
CloseMsgWindow()
CameraFocus()
End_Mission()
TalkStart()
```

### MM_M063_EM1281_C

Quest 31, *The Angel of Destruction*. Texts: `mm_em1280`. On map 63, Da'at: Chiyoda. Battle 4.

`/Game/Blueprints/Event/Script/SubMission/M063/MM_M063_EM1281.MM_M063_EM1281_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
OnDestroyed_イベント_0(DestroyedActor: Actor)
MoveEnd()
EvtDis_FinishComplete()
EvtDis_Finish()
AfterBattle()
EndMoved()
```

### MM_M063_EM1291_C

Quest 32, *Roar of Hatred*. Texts: `mm_em1290`. On map 63, Da'at: Chiyoda. Battle 5.

`/Game/Blueprints/Event/Script/SubMission/M063/MM_M063_EM1291.MM_M063_EM1291_C`, a kind of `BP_EventMissionBase_C`.

```lua
OnDestroyed_イベント_0(DestroyedActor: Actor)
CloseMsgWindow()
CameraFocus()
AfterBattle()
End_Mission()
TalkStart()
```

### MM_M063_EM1350_C

Quest 37, *Keeper of the East*. Texts: `mm_em1360`. On map 63, Da'at: Chiyoda. Battle 19.

`/Game/Blueprints/Event/Script/SubMission/M063/MM_M063_EM1350.MM_M063_EM1350_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
BattleStandby()
CloseMsgWindow()
CameraFocus()
OnDestroyed_イベント_0(DestroyedActor: Actor)
EndBattle_イベント_0()
BattleStart()
EndMission()
TalkStart()
```

### MM_M063_EM1590_C

Quest 73, *A Power Beyond Control*. Texts: `mm_em1590`, `mm_em1593`. On map 63, Da'at: Chiyoda.

`/Game/Blueprints/Event/Script/SubMission/M063/MM_M063_EM1590.MM_M063_EM1590_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_Finish()
Evt_FinishComplete()
FocusMissionEnd()
CloseMsgWindow()
CameraFocus()
EndMission()
TalkStart()
ResultFadeFunc()
```

### MM_M063_EM1591_C

Quest 73, *A Power Beyond Control*. Texts: `mm_em1591`. On map 63, Da'at: Chiyoda.

`/Game/Blueprints/Event/Script/SubMission/M063/MM_M063_EM1591.MM_M063_EM1591_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_Finish()
Evt_FinishComplete()
CloseMsgWindow()
CameraFocus()
EndMission()
TalkStart()
```

### MM_M063_EM1592_C

Belongs to quest 73, *A Power Beyond Control*. Texts: `mm_em1590`, `mm_em1591`, `mm_em1592`. On map 63, Da'at: Chiyoda. Battle 100.

`/Game/Blueprints/Event/Script/SubMission/M063/MM_M063_EM1592.MM_M063_EM1592_C`, a kind of `BP_EventMissionBase_HitAction_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
CloseMsgWindow()
CameraFocus()
BattleSetting()
カスタムイベント_1()
カスタムイベント_0(DestroyedActor: Actor)
EndMission()
```

### MM_M063_EM1593_C

Quest 73, *A Power Beyond Control*. Texts: `mm_em1591`. On map 63, Da'at: Chiyoda.

`/Game/Blueprints/Event/Script/SubMission/M063/MM_M063_EM1593.MM_M063_EM1593_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M063_EM1670_C

Quest 77, *Black Frost Strikes Back*. Texts: `mm_em1670`. On map 63, Da'at: Chiyoda.

`/Game/Blueprints/Event/Script/SubMission/M063/MM_M063_EM1670.MM_M063_EM1670_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_Finish()
Evt_FinishComplete()
CloseMsgWindow()
CameraFocus()
AddEntryMission()
OnDestroyed_イベント_0(DestroyedActor: Actor)
BattleEnd()
BattleStandby()
PartyJoin()
EndMission()
TalkStart()
```

### MM_M063_EM1680_C

Quest 78, *A Sobering Standoff*. Texts: `mm_em1680`. On map 63, Da'at: Chiyoda.

`/Game/Blueprints/Event/Script/SubMission/M063/MM_M063_EM1680.MM_M063_EM1680_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_Finish()
Evt_FinishComplete()
CloseMsgWindow()
CameraFocus()
AddEntryMission()
OnDestroyed_イベント_0(DestroyedActor: Actor)
BattleEnd()
BattleStandby()
PartyJoin()
EndMission()
TalkStart()
```

### MM_M063_EM2170_C

Quest 165, *Guardian of Tokyo*. Texts: `mm_em2170`. On map 63, Da'at: Chiyoda.

`/Game/Blueprints/Event/Script/SubMission/M063/MM_M063_EM2170.MM_M063_EM2170_C`, a kind of `BP_EventMissionBase_HitAction_C`.

```lua
EvtDis_Finish()
EndMove()
StartReportTalk()
Not_GetItem_Talk()
EndTalk()
EntryTalk()
EvtDis_FinishComplete()
RepeatTalk()
YoshitsuneTalk_AfterBattle()
Start_RepeatGrowly()
Start_FirstGrowly()
AfterBattle()
OnDestroyed_Event(DestroyedActor: Actor)
StartBattleEvent()
FirstTake_Talk()
StartBattleTalk()
```

### MM_M063_EM2170_Ready_C

Belongs to quest 165, *Guardian of Tokyo*. Texts: `mm_em2170`. On map 63, Da'at: Chiyoda.

`/Game/Blueprints/Event/Script/SubMission/M063/MM_M063_EM2170_Ready.MM_M063_EM2170_Ready_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M063_EM2500_C

On map 63, Da'at: Chiyoda.

`/Game/Blueprints/Event/Script/SubMission/M063/MM_M063_EM2500.MM_M063_EM2500_C`, a kind of `BP_EventMissionBase_C`.

```lua
CameraFocus()
```

### MM_M063_EM2560_C

Quest 204, *Netherworld Relay Racing*. Texts: `mm_em2560`. On map 63, Da'at: Chiyoda.

`/Game/Blueprints/Event/Script/SubMission/M063/MM_M063_EM2560.MM_M063_EM2560_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
FocusMissionEnd3()
TA_Cancel2()
RepeatTry()
FocusMissionEnd2()
TA_Cancel()
ReTry()
ReEntry()
Focus()
FocusMissionEnd()
NowAtherTimeAttack()
EndMission()
MissionTalk()
```

### MM_M063_EM2561_C

Quest 204, *Netherworld Relay Racing*. On map 63, Da'at: Chiyoda.

`/Game/Blueprints/Event/Script/SubMission/M063/MM_M063_EM2561.MM_M063_EM2561_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M063_EM2580_C

Quest 206, *Will of the Samurai*. Texts: `mm_em2580`. On map 63, Da'at: Chiyoda. Battle 177.

`/Game/Blueprints/Event/Script/SubMission/M063/MM_M063_EM2580.MM_M063_EM2580_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
AfterBattle()
OnDestroyed_Event(DestroyedActor: Actor)
TurnYoshitsune(from_index: integer, to_index: integer)
```

### MM_M064_EM2300_C

Quest 178, *A Star Is Born*. Texts: `mm_em2300`. On map 64, Da'at: Shinjuku.

`/Game/Blueprints/Event/Script/SubMission/M064/EM2300/MM_M064_EM2300.MM_M064_EM2300_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
EndTalk()
EntryTalk()
StartAfterCompleteTalk()
StartNotReportTalk()
StartReportTalk()
StartCanEntryTalk()
StartFirstTalk()
```

### MM_M064_EM2301_C

Texts: `mm_em2300`. On map 64, Da'at: Shinjuku.

`/Game/Blueprints/Event/Script/SubMission/M064/EM2300/MM_M064_EM2301.MM_M064_EM2301_C`, a kind of `BP_EventMissionBase_C`.

```lua
StartTalk()
```

### MM_M064_EM2302_C

Texts: `mm_em2300`. On map 64, Da'at: Shinjuku.

`/Game/Blueprints/Event/Script/SubMission/M064/EM2300/MM_M064_EM2302.MM_M064_EM2302_C`, a kind of `BP_EventMissionBase_C`.

```lua
StartTalk()
```

### MM_M064_EM2303_C

Texts: `mm_em2300`. On map 64, Da'at: Shinjuku.

`/Game/Blueprints/Event/Script/SubMission/M064/EM2300/MM_M064_EM2303.MM_M064_EM2303_C`, a kind of `BP_EventMissionBase_C`.

```lua
StartTalk()
```

### MM_M064_EM2304_C

Texts: `mm_em2300`. On map 64, Da'at: Shinjuku.

`/Game/Blueprints/Event/Script/SubMission/M064/EM2300/MM_M064_EM2304.MM_M064_EM2304_C`, a kind of `BP_EventMissionBase_C`.

```lua
StartTalk()
```

### MM_M064_EM2305_C

Texts: `mm_em2300`. On map 64, Da'at: Shinjuku.

`/Game/Blueprints/Event/Script/SubMission/M064/EM2300/MM_M064_EM2305.MM_M064_EM2305_C`, a kind of `BP_EventMissionBase_C`.

```lua
StartTalk()
```

### MM_M064_EM2306_C

Texts: `mm_em2300`. On map 64, Da'at: Shinjuku.

`/Game/Blueprints/Event/Script/SubMission/M064/EM2300/MM_M064_EM2306.MM_M064_EM2306_C`, a kind of `BP_EventMissionBase_C`.

```lua
StartTalk()
```

### MM_M064_EM2360_C

Quest 184, *Alice's Wonderland*. Texts: `mm_em2360`. On map 64, Da'at: Shinjuku.

`/Game/Blueprints/Event/Script/SubMission/M064/EM2360/MM_M064_EM2360.MM_M064_EM2360_C`, a kind of `BP_EventMissionBase_HitAction_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
InterruptEvent()
RotateAlice()
ResultFade()
StartReportTalk()
StartRetryTalk()
StartCanEntryTalk()
TraportEvent()
EntryTalk()
OnArrived_Event()
EndTalk()
```

### MM_M064_EM2360_Event_C

Belongs to quest 184, *Alice's Wonderland*. Texts: `mm_em2360`. On map 64, Da'at: Shinjuku.

`/Game/Blueprints/Event/Script/SubMission/M064/EM2360/MM_M064_EM2360_Event.MM_M064_EM2360_Event_C`, a kind of `BP_EventMissionBase_Direct_C`.

```lua
SetDeadEffect(Value: number)
```

### MM_M064_EM2361_C

Belongs to quest 184, *Alice's Wonderland*. Texts: `mm_em2360`. On map 64, Da'at: Shinjuku.

`/Game/Blueprints/Event/Script/SubMission/M064/EM2360/MM_M064_EM2361.MM_M064_EM2361_C`, a kind of `BP_EventMissionBase_C`.

```lua
EndTalk()
SetDeadEffect(Value: number)
```

### MM_M064_EM2362_C

Belongs to quest 184, *Alice's Wonderland*. Texts: `mm_em2360`. On map 64, Da'at: Shinjuku.

`/Game/Blueprints/Event/Script/SubMission/M064/EM2360/MM_M064_EM2362.MM_M064_EM2362_C`, a kind of `BP_EventMissionBase_C`.

```lua
EndTalk()
SetDeadEffect(Value: number)
```

### MM_M064_EM2363_C

Belongs to quest 184, *Alice's Wonderland*. Texts: `mm_em2360`. On map 64, Da'at: Shinjuku.

`/Game/Blueprints/Event/Script/SubMission/M064/EM2360/MM_M064_EM2363.MM_M064_EM2363_C`, a kind of `BP_EventMissionBase_C`.

```lua
EndTalk()
SetDeadEffect(Value: number)
```

### MM_M064_EM2364_C

Belongs to quest 184, *Alice's Wonderland*. Texts: `mm_em2360`. On map 64, Da'at: Shinjuku.

`/Game/Blueprints/Event/Script/SubMission/M064/EM2360/MM_M064_EM2364.MM_M064_EM2364_C`, a kind of `BP_EventMissionBase_C`.

```lua
EndTalk2()
EndTalk()
SetDeadEffect(Value: number)
```

### MM_M064_EM2620_C

Quest 210, *Heroes of Heaven and Earth*. Texts: `mm_em2620`, `npc_m064`. On map 64, Da'at: Shinjuku.

`/Game/Blueprints/Event/Script/SubMission/M064/EM2620/MM_M064_EM2620.MM_M064_EM2620_C`, a kind of `BP_EventMissionBase_HitAction_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
EndFocus()
StartEntryDialog()
StartCanEntryTalk()
StartReportTalk()
StartTalk()
EndTalk()
```

### MM_M064_EM2621_C

Belongs to quest 210, *Heroes of Heaven and Earth*. Texts: `mm_em2620`. On map 64, Da'at: Shinjuku. Battle 176.

`/Game/Blueprints/Event/Script/SubMission/M064/EM2620/MM_M064_EM2621.MM_M064_EM2621_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
Ready_verTsukuyomi()
Start_EmitterScaleDown()
AfterBattle()
OnDestroyed_Event(DestroyedActor: Actor)
```

### MM_M064_EM2622_C

On map 64, Da'at: Shinjuku.

`/Game/Blueprints/Event/Script/SubMission/M064/EM2620/MM_M064_EM2622.MM_M064_EM2622_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M064_EM2623_C

Quest 210, *Heroes of Heaven and Earth*. Texts: `npc_m064`. On map 64, Da'at: Shinjuku.

`/Game/Blueprints/Event/Script/SubMission/M064/EM2620/MM_M064_EM2623.MM_M064_EM2623_C`, a kind of `BP_EventMissionBase_C`.

```lua
EndTalk()
StartTalk()
```

### MM_M064_EM2624_C

Quest 210, *Heroes of Heaven and Earth*. Texts: `npc_m064`. On map 64, Da'at: Shinjuku.

`/Game/Blueprints/Event/Script/SubMission/M064/EM2620/MM_M064_EM2624.MM_M064_EM2624_C`, a kind of `BP_EventMissionBase_C`.

```lua
EndTalk()
StartTalk()
```

### MM_M064_EM2625_C

Quest 210, *Heroes of Heaven and Earth*. Texts: `npc_m064`. On map 64, Da'at: Shinjuku.

`/Game/Blueprints/Event/Script/SubMission/M064/EM2620/MM_M064_EM2625.MM_M064_EM2625_C`, a kind of `BP_EventMissionBase_C`.

```lua
EndTalk()
StartTalk()
```

### MM_M064_EM1260_C

Quest 140, *The Horn of Plenty*. Texts: `mm_em1260`. On map 64, Da'at: Shinjuku.

`/Game/Blueprints/Event/Script/SubMission/M064/MM_M064_EM1260.MM_M064_EM1260_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
ReportMission()
EntryMission()
EndTalk()
StartTalk()
FocusMissionEnd_Event()
Report_EM1260()
Entry_EM1260()
Start_EM1260_Talk()
Report_EM1290()
FocusMissionEnd()
Entry_EM1290()
Start_EM1290_Talk()
```

### MM_M064_EM1261_C

Texts: `mm_em1260`. On map 64, Da'at: Shinjuku. Battle 229.

`/Game/Blueprints/Event/Script/SubMission/M064/MM_M064_EM1261.MM_M064_EM1261_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
AfterBattle()
OnDestroyed_Event(DestroyedActor: Actor)
```

### MM_M064_EM1280_C

Quest 142, *The Angel of Destruction*. Texts: `mm_em1280`. On map 64, Da'at: Shinjuku.

`/Game/Blueprints/Event/Script/SubMission/M064/MM_M064_EM1280.MM_M064_EM1280_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
FocusMissionEnd()
EndTalk()
StartTalk()
```

### MM_M064_EM1281_C

Texts: `mm_em1280`. On map 64, Da'at: Shinjuku. Battle 4.

`/Game/Blueprints/Event/Script/SubMission/M064/MM_M064_EM1281.MM_M064_EM1281_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
OnDestroyed_Event(DestroyedActor: Actor)
MoveEnd()
Evt_FinishComplete()
Evt_Finish()
AfterBattle()
EndMoved()
```

### MM_M064_EM1291_C

Quest 141, *Roar of Hatred*. Texts: `mm_em1290`. On map 64, Da'at: Shinjuku. Battle 5.

`/Game/Blueprints/Event/Script/SubMission/M064/MM_M064_EM1291.MM_M064_EM1291_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
AfterBattle()
OnDestroyed_Event(DestroyedActor: Actor)
EndTalk()
StartTalk()
```

### MM_M064_EM1391_C

Texts: `mm_em1390`. On map 64, Da'at: Shinjuku. Battle 22.

`/Game/Blueprints/Event/Script/SubMission/M064/MM_M064_EM1391.MM_M064_EM1391_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
EndBattle()
OnDestroyed_Event(DestroyedActor: Actor)
EndShake()
StartShake()
EndMoved()
```

### MM_M064_EM2130_C

Quest 161, *Tough Love*. Texts: `mm_em2130`. On map 64, Da'at: Shinjuku.

`/Game/Blueprints/Event/Script/SubMission/M064/MM_M064_EM2130.MM_M064_EM2130_C`, a kind of `BP_EventMissionBase_HitAction_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
CharaRot2(CharaRotInt: integer)
ReDirectReport()
DirectReport()
NowOtherTimeAttack()
EvtDis_Finish_Complete()
ReTry()
ReEntry()
EvtDis_Finish_イベント_0()
EndMission(IsFade: boolean)
CharaRot(CharaRotInt: integer)
```

### MM_M064_EM2131_C

Belongs to quest 161, *Tough Love*. Texts: `mm_em2130`. On map 64, Da'at: Shinjuku.

`/Game/Blueprints/Event/Script/SubMission/M064/MM_M064_EM2131.MM_M064_EM2131_C`, a kind of `BP_EventMissionBase_Direct_C`.

```lua
FocusEnd()
```

### MM_M064_EM2170_Item_C

Belongs to quest 165, *Guardian of Tokyo*. Texts: `mm_em2170`. On map 64, Da'at: Shinjuku.

`/Game/Blueprints/Event/Script/SubMission/M064/MM_M064_EM2170_Item.MM_M064_EM2170_Item_C`, a kind of `BP_EventMissionBase_C`.

```lua
DevilMove()
```

### MM_M064_EM2230_C

Quest 171, *A Self of My Own*. Texts: `mm_em2230`. On map 64, Da'at: Shinjuku.

`/Game/Blueprints/Event/Script/SubMission/M064/MM_M064_EM2230.MM_M064_EM2230_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
Start_QuizComplete()
Start_ReportTalk()
EndTalk()
StartTalk()
Start_MimanQuiz_AfterComplete()
DefeatQuiz(CameraTurn: integer)
ConnectQuizToQuiz()
Start_MimanQuiz()
ReadyQuiz()
SpawnMiman(MimanPatterns: list of string, CorrectAnswers: list of integer) -> MimanPatterns: list of string, CorrectAnswers: list of integer
DestroyMiman()
JudgeAnswer(PlayerSelect: list of integer, Answer: list of integer) -> PlayerSelect: list of integer, Answer: list of integer, return: boolean
```

### MM_M064_EM2270_C

Quest 175, *The Hunter in White*. Texts: `mm_em2270`. On map 64, Da'at: Shinjuku. Battle 175.

`/Game/Blueprints/Event/Script/SubMission/M064/MM_M064_EM2270.MM_M064_EM2270_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
FocusMissionEnd()
PartyJoin()
BattleEnd()
OnDestroyed_イベント_0(DestroyedActor: Actor)
BreakDown()
BattleStandby()
ReEntry()
EndMission()
StartAddEvent()
```

### MM_M064_EM2280_C

Quest 176, *The Vampire in Black*. Texts: `mm_em2280`. On map 64, Da'at: Shinjuku. Battle 174.

`/Game/Blueprints/Event/Script/SubMission/M064/MM_M064_EM2280.MM_M064_EM2280_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
FocusMissionEnd()
PartyJoin()
BattleEnd()
OnDestroyed_イベント_0(DestroyedActor: Actor)
BreakDown()
BattleStandby()
ReEntry()
EndMission()
StartAddEvent()
```

### MM_M064_EM2290_C

Quest 177, *As God Wills*. Texts: `mm_em2290`. On map 64, Da'at: Shinjuku.

`/Game/Blueprints/Event/Script/SubMission/M064/MM_M064_EM2290.MM_M064_EM2290_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
ReEntry()
DirectReport()
EndMission()
MissionTalk()
```

### MM_M064_EM2310_C

Quest 179, *Reclaim the Golden Stool*. Texts: `mm_em2310`. On map 64, Da'at: Shinjuku. Battle 172.

`/Game/Blueprints/Event/Script/SubMission/M064/MM_M064_EM2310.MM_M064_EM2310_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
AfterEventBattle()
OnDestroyed_Encount(DestroyedActor: Actor)
ReadyEventBattle()
EndTalk()
Evt_Finish()
FocusMissionEnd()
Start_EM2320_Talk()
MissionEntryDialog()
Start_EM2310_Talk()
StartAddEvent()
```

### MM_M064_EM2320_C

Quest 180, *Liberate the Golden Stool*. Texts: `mm_em2320`. On map 64, Da'at: Shinjuku. Battle 173.

`/Game/Blueprints/Event/Script/SubMission/M064/MM_M064_EM2320.MM_M064_EM2320_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
AfterEventBattle()
OnDestroyed_Encount(DestroyedActor: Actor)
ReadyEventBattle()
EndTalk()
Evt_Finish()
Start_EM2310_Talk()
FocusMissionEnd()
MissionEntryDialog()
Start_EM2320_Talk()
StartAddEvent()
```

### MM_M064_EM2400_C

Quest 188, *The Serpent King*. Texts: `mm_em2400`. On map 64, Da'at: Shinjuku.

`/Game/Blueprints/Event/Script/SubMission/M064/MM_M064_EM2400.MM_M064_EM2400_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
ReEntry()
FocusMissionEnd()
EndMission()
ReEntryEM2420()
EvtDis_Finish_Entry()
EM2420Start()
```

### MM_M064_EM2401_C

On map 64, Da'at: Shinjuku.

`/Game/Blueprints/Event/Script/SubMission/M064/MM_M064_EM2401.MM_M064_EM2401_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
```

### MM_M064_EM2402_C

Belongs to quest 188, *The Serpent King*. Texts: `mm_em2400`. On map 64, Da'at: Shinjuku. Battle 165.

`/Game/Blueprints/Event/Script/SubMission/M064/MM_M064_EM2402.MM_M064_EM2402_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
BattleEnd()
OnDestroyed_イベント_0(DestroyedActor: Actor)
BattleStandby()
```

### MM_M064_EM2420_C

Texts: `mm_em2420`. On map 64, Da'at: Shinjuku.

`/Game/Blueprints/Event/Script/SubMission/M064/MM_M064_EM2420.MM_M064_EM2420_C`, a kind of `BP_EventMissionBase_C`.

```lua
OnDestroyed_イベント_1(DestroyedActor: Actor)
```

### MM_M064_EM2421_Direct_C

Texts: `mm_em2420`. On map 64, Da'at: Shinjuku. Battle 157.

`/Game/Blueprints/Event/Script/SubMission/M064/MM_M064_EM2421_Direct.MM_M064_EM2421_Direct_C`, a kind of `BP_EventMissionBase_Direct_C`.

```lua
EvtDis_Finish_Complete()
BattleEnd()
OnDestroyed_イベント_0(DestroyedActor: Actor)
BattleStabdby()
MoveFinish()
```

### MM_M064_EM2450_C

Quest 193, *The Heartbroken*. Texts: `mm_em2910`. On map 64, Da'at: Shinjuku.

`/Game/Blueprints/Event/Script/SubMission/M064/MM_M064_EM2450.MM_M064_EM2450_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
Start_BeforeEntryTalk()
StartReportTalk()
Start_CanEntryTalk()
StartEntryDialogTalk()
EndTalk()
StartTalk()
```

### MM_M064_EM2451_C

Quest 14, *The Root of the Problem*. Texts: `mm_em2910`. On map 64, Da'at: Shinjuku.

`/Game/Blueprints/Event/Script/SubMission/M064/MM_M064_EM2451.MM_M064_EM2451_C`, a kind of `BP_EventMissionBase_C`.

```lua
Start_AfterCompleteTalk()
StartTalk()
EndTalk()
Evt_FinishComplete()
Evt_Finish()
ResultFadeFunc()
Start_EM1110_Talk()
```

### MM_M064_EM2460_C

Quest 194, *Devotion to Order*. Texts: `mm_em2460`. On map 64, Da'at: Shinjuku.

`/Game/Blueprints/Event/Script/SubMission/M064/MM_M064_EM2460.MM_M064_EM2460_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
StartReportTalk()
EndTalk()
StartTalk()
```

### MM_M064_EM2500_C

Quest 198, *Brawny Ambitions III*. Texts: `mm_em2500`. On map 64, Da'at: Shinjuku.

`/Game/Blueprints/Event/Script/SubMission/M064/MM_M064_EM2500.MM_M064_EM2500_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
FadeFinish_Evt()
Evt_Finish()
StartReportTalk()
PrepareReport()
EndTalk()
StartTalk()
```

### MM_M064_EM2520_C

Quest 200, *Shinjuku Jewel Hunt*. Texts: `mm_em2520`. On map 64, Da'at: Shinjuku.

`/Game/Blueprints/Event/Script/SubMission/M064/MM_M064_EM2520.MM_M064_EM2520_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
ToMissionEntry()
ToMissionComplete()
SeqEndTalk()
EndTalk()
StartTalk()
Start_CybereEvent()
CybereEvent_Report()
CybereEvent_NotReport()
CybereEvent_RepeatEntry()
CybereEvent_FirstEntry()
```

### MM_M064_EM2521_Navi_C

Belongs to quest 200, *Shinjuku Jewel Hunt*. Texts: `mm_em2520`. On map 64, Da'at: Shinjuku.

`/Game/Blueprints/Event/Script/SubMission/M064/MM_M064_EM2521_Navi.MM_M064_EM2521_Navi_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
EndTalk()
StartTalk()
```

### MM_M064_EM2540_C

Quest 202, *The Disgraced Bird God*. Texts: `mm_em2540`. On map 64, Da'at: Shinjuku.

`/Game/Blueprints/Event/Script/SubMission/M064/MM_M064_EM2540.MM_M064_EM2540_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
StartReport()
EndTalk()
StartTalk()
```

### MM_M064_EM2550_C

Quest 203, *Part-Time Gasser*. Texts: `mm_em2550`. On map 64, Da'at: Shinjuku.

`/Game/Blueprints/Event/Script/SubMission/M064/MM_M064_EM2550.MM_M064_EM2550_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
FocusEndFall()
FocusEndSuccess()
MapFocus(Success: boolean)
Focus2()
FocusMissionEnd()
Focus()
ReTimeFall()
ReDirectReport()
ReTimeSuccess()
Retry2()
DirectReport()
ReTry()
ReEntry()
NowAtherTimeAttack()
EndMission()
MissionTalk()
```

### MM_M064_EM2551_C

Quest 203, *Part-Time Gasser*. On map 64, Da'at: Shinjuku.

`/Game/Blueprints/Event/Script/SubMission/M064/MM_M064_EM2551.MM_M064_EM2551_C`, a kind of `BP_EventMissionBase_C`.

```lua
EvtDis_EndAction()
```

### MM_M064_EM2552_C

On map 64, Da'at: Shinjuku.

`/Game/Blueprints/Event/Script/SubMission/M064/MM_M064_EM2552.MM_M064_EM2552_C`, a kind of `BP_EventMissionBase_Hit_C`.

```lua
EvtDis_FinishComplete()
EvtDis_Finish()
EvtDis_EndBattle(BtlEndType: E_BTL_END, ChainEncountNum: integer)
BattleEnd()
OnDestroyed_イベント_0(DestroyedActor: Actor)
ChinIdleMotion()
```

### MM_M082_EM2080_C

Quest 156, *Prince of Her Dreams*. Texts: `mm_em2050`, `mm_em2080`, `mm_em1402`, `e0365`. On map 82, Jouin High School.

`/Game/Blueprints/Event/Script/SubMission/M082/EM2080/MM_M082_EM2080.MM_M082_EM2080_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
カスタムイベント_0()
Evt_Finish()
AskedMiyazu()
Mission Sequence()
CameraFocus()
FirstTalk()
ResultFadeFunc()
```

### MM_M082_EM2081_C

Belongs to quest 156, *Prince of Her Dreams*. Texts: `mm_em2080`. On map 82, Jouin High School.

`/Game/Blueprints/Event/Script/SubMission/M082/EM2080/MM_M082_EM2081.MM_M082_EM2081_C`, a kind of `BP_EventMissionBase_C`.

```lua
CameraFocus()
FirstEvent()
```

### MM_M082_EM2051_C

Texts: `mm_em2050`. On map 82, Jouin High School.

`/Game/Blueprints/Event/Script/SubMission/M082/MM_M082_EM2051.MM_M082_EM2051_C`, a kind of `BP_EventMissionBase_C`.

```lua
EndMission()
```

### MM_M082_EM2052_C

Texts: `mm_em2050`. On map 82, Jouin High School.

`/Game/Blueprints/Event/Script/SubMission/M082/MM_M082_EM2052.MM_M082_EM2052_C`, a kind of `BP_EventMissionBase_C`.

```lua
EndMission()
```

### MM_M082_EM2053_C

Texts: `mm_em2050`. On map 82, Jouin High School.

`/Game/Blueprints/Event/Script/SubMission/M082/MM_M082_EM2053.MM_M082_EM2053_C`, a kind of `BP_EventMissionBase_C`.

```lua
EndMission()
```

### MM_M082_EM2055_C

Texts: `mm_em2050`. On map 82, Jouin High School.

`/Game/Blueprints/Event/Script/SubMission/M082/MM_M082_EM2055.MM_M082_EM2055_C`, a kind of `BP_EventMissionBase_C`.

```lua
EndMission()
```

### MM_M085_EM2070_C

Quest 155, *Essential Research*. Texts: `mm_em2070`. On map 85, Medical Research Lab, with its terminal.

`/Game/Blueprints/Event/Script/SubMission/M085/MM_M085_EM2070.MM_M085_EM2070_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
CheckTalkFlag()
StartReport()
EndTalk()
StartTalk()
StartAfterTalk()
IsMissionComplete() -> complete: boolean
```

### MM_M085_EM2160_C

Quest 164, *Miracle Research*. Texts: `mm_em2160`. On map 85, Medical Research Lab, with its terminal.

`/Game/Blueprints/Event/Script/SubMission/M085/MM_M085_EM2160.MM_M085_EM2160_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
Start_ReportTalk()
EndTalk()
StartTalk()
```

### MM_M085_EM2180_C

Belongs to quest 166, *Training: Minato*. Texts: `mm_em2180`. On map 85, Medical Research Lab, with its terminal.

`/Game/Blueprints/Event/Script/SubMission/M085/MM_M085_EM2180.MM_M085_EM2180_C`, a kind of `BP_EventMissionBase_C`.

```lua
StartRepeatTalk()
StartFirstTalk()
EndTalk()
StartTalk()
ExistNextTalk()
Start_SpecialTalk_1()
```

### MM_M085_EM2640_C

Quest 212, *Classified Courier*. Texts: `mm_em2640`. On map 85, Medical Research Lab, with its terminal.

`/Game/Blueprints/Event/Script/SubMission/M085/MM_M085_EM2640.MM_M085_EM2640_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
EndTalk()
StartTalk()
```

### MM_M050_EM2040_Buisiness_C

Texts: `mm_em2041`. On map 50, The large map of Tokyo.

`/Game/Blueprints/Event/Script/SubMission/m050/EM2040/MM_M050_EM2040_Buisiness.MM_M050_EM2040_Buisiness_C`, a kind of `BP_EventMissionBase_C`.

```lua
RepeatTalk()
FirstEvent()
```

### MM_M050_EM2040_Epron_C

Texts: `mm_em2041`. On map 50, The large map of Tokyo.

`/Game/Blueprints/Event/Script/SubMission/m050/EM2040/MM_M050_EM2040_Epron.MM_M050_EM2040_Epron_C`, a kind of `BP_EventMissionBase_C`.

```lua
FirstEvent()
```

### MM_M050_EM2040_Girl_C

Texts: `MissionInfo`, `mm_em2041`. On map 50, The large map of Tokyo.

`/Game/Blueprints/Event/Script/SubMission/m050/EM2040/MM_M050_EM2040_Girl.MM_M050_EM2040_Girl_C`, a kind of `BP_EventMissionBase_C`.

```lua
FirstEvent()
```

### MM_M050_EM2040_Knitcap_C

Texts: `mm_em2041`. On map 50, The large map of Tokyo.

`/Game/Blueprints/Event/Script/SubMission/m050/EM2040/MM_M050_EM2040_Knitcap.MM_M050_EM2040_Knitcap_C`, a kind of `BP_EventMissionBase_C`.

```lua
FirstEvent()
```

### BP_EM2410_SplineRoute_C

A path for a quest's script.

`/Game/Blueprints/Event/Script/SubMission/m050/EM2410/BP_EM2410_SplineRoute.BP_EM2410_SplineRoute_C`, a kind of `Actor`.

```lua
GetCurrentLocation(Length: number, Loop: boolean) -> Location: Vector
GetSplineLength() -> Length: number
IsArrived(Length: number) -> IsArrived: boolean
```

### MM_M050_EM2410_C

Quest 189, *Supersonic Racing*. Texts: `mm_em2470`. On map 50, The large map of Tokyo.

`/Game/Blueprints/Event/Script/SubMission/m050/EM2410/MM_M050_EM2410.MM_M050_EM2410_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
StartChaseTalk()
EndTalk()
StartTalk()
```

### MM_M050_EM2411_1_C

Texts: `mm_em2470`. On map 50, The large map of Tokyo.

`/Game/Blueprints/Event/Script/SubMission/m050/EM2410/MM_M050_EM2411_1.MM_M050_EM2411_1_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
ScaleDown_HitBox()
ScaleUp_HitBox()
SplineCheck()
StartCutOut()
StartCutIn()
InitPosition()
```

### MM_M201_EM2411_C

Texts: `mm_em2470`. On map 201, Behind a battle in the real Tokyo. Battle 146.

`/Game/Blueprints/Event/Script/SubMission/m050/EM2410/MM_M201_EM2411.MM_M201_EM2411_C`, a kind of `BP_EventMissionBase_C`.

```lua
RunAwayBaachan()
StartThirdEvent()
StartFirstEvent()
AfterBattleTalk()
OnDestroyed_Encount(DestroyedActor: Actor)
```

### MM_M050_EM2050_C

Quest 153, *Picture-Perfect Debut*. Texts: `mm_em2050`. On map 50, The large map of Tokyo.

`/Game/Blueprints/Event/Script/SubMission/m050/MM_M050_EM2050.MM_M050_EM2050_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
EndTalk()
StartTalk()
```

### MM_M050_EM2140_C

Quest 162, *In Pursuit of Knowledge*. Texts: `mm_em2140`. On map 50, The large map of Tokyo.

`/Game/Blueprints/Event/Script/SubMission/m050/MM_M050_EM2140.MM_M050_EM2140_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
LoseQuiz()
StartQuiz(IsRetry: boolean)
EndTalk()
StartTalk()
```

### MM_M050_EM2150_C

Texts: `mm_em2150`. On map 50, The large map of Tokyo.

`/Game/Blueprints/Event/Script/SubMission/m050/MM_M050_EM2150.MM_M050_EM2150_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
StartSpecialTalk()
ShopTalk()
EndTalk()
StartTalk()
```

### MM_M050_EM2380_C

Quest 186, *To New Horizons*. Texts: `mm_em2380`. On map 50, The large map of Tokyo.

`/Game/Blueprints/Event/Script/SubMission/m050/MM_M050_EM2380.MM_M050_EM2380_C`, a kind of `BP_EventMissionBase_C`.

```lua
Evt_FinishComplete()
Evt_Finish()
EndTalk()
StartTalk()
```

### es605_m085_01_C

Texts: `e0360`. On map 85, Medical Research Lab, with its terminal.

`/Game/Blueprints/Event/Script/es605_m085/es605_m085_01.es605_m085_01_C`, a kind of `BP_EventMissionBase_HitAction_C`.

```lua
CloseMsgWindow()
CameraFocus()
```

### es609_m085_01_C

Texts: `e0360`. On map 85, Medical Research Lab, with its terminal.

`/Game/Blueprints/Event/Script/es609_m085/es609_m085_01.es609_m085_01_C`, a kind of `BP_EventMissionBase_HitAction_C`.

```lua
CameraFocus()
CloseMsgWindow()
```

### es611_m085_01_C

Texts: `e0360`. On map 85, Medical Research Lab, with its terminal.

`/Game/Blueprints/Event/Script/es611_m085/es611_m085_01.es611_m085_01_C`, a kind of `BP_EventMissionBase_HitAction_C`.

```lua
CloseMsgWindow()
CameraFocus()
```

### BP_es632_m063_01_C

On map 63, Da'at: Chiyoda.

`/Game/Blueprints/Event/Script/es632_m063/BP_es632_m063_01.BP_es632_m063_01_C`, a kind of `BP_EventScriptBase_C`.

```lua
CustomEvent()
```

### BP_es632_m064_01_C

On map 64, Da'at: Shinjuku.

`/Game/Blueprints/Event/Script/es632_m063/BP_es632_m064_01.BP_es632_m064_01_C`, a kind of `BP_EventScriptBase_C`.

```lua
CustomEvent()
```

### esNPC_m060_14_Navi_C

Texts: `npc_m060_navi`. On map 60, Da'at: Taito.

`/Game/Blueprints/Event/Script/esNPC_m060/esNPC_m060_14_Navi.esNPC_m060_14_Navi_C`, a kind of `BP_EventMissionBase_C`.

```lua
CheckFogGridOpen()
```

### esNPC_m060_15_Navi_C

Texts: `npc_m060_navi`. On map 60, Da'at: Taito.

`/Game/Blueprints/Event/Script/esNPC_m060/esNPC_m060_15_Navi.esNPC_m060_15_Navi_C`, a kind of `BP_EventMissionBase_C`.

```lua
CheckFogGridOpen()
```

### esNPC_m061_37_Navi_C

Texts: `npc_m061_navi`. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/esNPC_m061/esNPC_m061_37_Navi.esNPC_m061_37_Navi_C`, a kind of `BP_EventMissionBase_C`.

```lua
CheckFogGridOpen()
```

### esNPC_m061_38_Navi_C

Texts: `npc_m061_navi`. On map 61, Da'at: Minato.

`/Game/Blueprints/Event/Script/esNPC_m061/esNPC_m061_38_Navi.esNPC_m061_38_Navi_C`, a kind of `BP_EventMissionBase_C`.

```lua
CheckFogGridOpen()
```

### esNPC_m062_NaviDevil_41_C

Texts: `npc_m062_navi`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/esNPC_m062/esNPC_m062_NaviDevil_41.esNPC_m062_NaviDevil_41_C`, a kind of `BP_EventMissionBase_C`.

```lua
CheckFogGridOpen()
```

### esNPC_m062_NaviDevil_42_C

Texts: `npc_m062_navi`. On map 62, Da'at: Shinagawa.

`/Game/Blueprints/Event/Script/esNPC_m062/esNPC_m062_NaviDevil_42.esNPC_m062_NaviDevil_42_C`, a kind of `BP_EventMissionBase_C`.

```lua
CheckFogGridOpen()
```

### BP_esNPC_m082_14_C

On map 82, Jouin High School.

`/Game/Blueprints/Event/Script/esNPC_m082/BP_esNPC_m082_14.BP_esNPC_m082_14_C`, a kind of `BP_EventScriptBase_C`.

```lua
OnDestroyed_(DestroyedActor: Actor)
```
