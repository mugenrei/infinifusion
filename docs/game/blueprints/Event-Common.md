# Blueprints: Event / Common

What runs the story's scenes.

How to call or watch them is under [the game's classes](../classes.md).

### BPI_EventBase_C

Answered by `BP_EventBase`.

`/Game/Blueprints/Event/Common/BPI_EventBase.BPI_EventBase_C`, a kind of `Interface`.

```lua
BI_EB_PlayStart() -> NoUse: boolean
BI_EB_IsFinish() -> Finish: boolean
```

### BPI_EventInstance_C

Answered by `ProjectGameInstance`.

`/Game/Blueprints/Event/Common/BPI_EventInstance.BPI_EventInstance_C`, a kind of `Interface`.

```lua
BPI_GetEventBase() -> return: EventBase
BPI_SetEventBase(base: EventBase) -> NoUse: boolean
```

### BPI_EventStaff_C

Answered by `BP_EventStaff`.

`/Game/Blueprints/Event/Common/BPI_EventStaff.BPI_EventStaff_C`, a kind of `Interface`.

```lua
BI_StaffIsFinished() -> IsFinished: boolean
BI_StaffPause(Puase: boolean)
BI_StaffStop()
BI_StaffPlay(BGM: SoundAtomCue)
```

### BPI_EventTemplate_C

Answered by `LV_E0008`, `LV_E0009`, `LV_E0031M`, `LV_E0060`, `LV_E0120M`, `LV_E0170`, `LV_E0180`, `LV_E0181`, `LV_E0185`, `LV_E0190`, `LV_E0215`, `LV_E0225`, `LV_E0235`, `LV_E0241`, `LV_E0251M`, `LV_E0251`, `LV_E0260`, `LV_E0261`, `LV_E0300`, `LV_E0310`, `LV_E0320`, `LV_E0330`, `LV_E0345`, `LV_E0347`, `LV_E0360`, `LV_E0361`, `LV_E0362`, `LV_E0364`, `LV_E0365`, `LV_E0369`, `LV_E0370`, `LV_E0375`, `LV_E0379`, `LV_E0385`, `LV_E0400`, `LV_E0420`, `LV_E0430`, `LV_E0435`, `LV_E0470`, `LV_E0473`, `LV_E0480`, `LV_E0490`, `LV_E0491`, `LV_E0510`, `LV_E0530`, `LV_E0580`, `LV_E0590M`, `LV_E0595`, `LV_E0598`, `LV_E0600`, `LV_E0603`, `LV_E0604`, `LV_E0610M`, `LV_E0620`, `LV_E0630`, `LV_E0660`, `LV_E0736`, `LV_E0750`, `LV_E0760`, `LV_E0765`, `LV_E0775`, `LV_E0785`, `LV_E0805`, `LV_E0830`, `LV_E0835`, `LV_E0840`, `LV_E0841`, `LV_E0842`, `LV_E0843`, `LV_E0850`, `LV_E0860`, `LV_E0870`, `LV_E0880`, `LV_E0900`, `LV_E0905`, `LV_E0910`, `LV_E0915`, `LV_E0920`, `LV_E0930`, `LV_E0940`, `LV_E0945`, `LV_E0950`, `LV_E0955`, `LV_E0957`, `LV_E0960`, `LV_E0965`, `LV_E0970`, `LV_E0975`, `LV_E1000`, `LV_E1010`, `LV_E1015`, `LV_E1020`, `LV_E1025`, `LV_E1100`, `LV_E2000`, `LV_E2010`, `LV_E2015`, `LV_E2020`, `LV_E2022`, `LV_E2025`, `LV_E2030`, `LV_E2035`, `LV_E2043`, `LV_E2051`, `LV_E2060`, `LV_E2130`, `LV_E2160`, `LV_E2164`, `LV_E2170`, `LV_E2180`, `LV_E2210`, `LV_E2250`, `LV_E2255`, `LV_E2260`, `LV_E2270`, `LV_E2290`, `LV_E2297`, `LV_E2310`, `LV_E2320`, `LV_E2325`, `LV_E2330`, `LV_E2440`, `LV_E2500`, `LV_E2519`, `LV_E2560`, `LV_E2605`, `LV_E2623`, `LV_E2633`, `LV_E2640`, `LV_E2643`, `LV_E2645`, `LV_E2648`, `LV_E2680`, `LV_E2685`, `LV_E2700`, `LV_E2703`, `LV_E2705`, `LV_E2710`, `LV_E2713`, `LV_E2715`, `LV_E2717`, `LV_E2720M`, `LV_E2720`, `LV_E2730`, `LV_E2735`, `LV_E2740`, `LV_E2760`, `LV_E2770`, `LV_E2790`, `LV_E2920`, `LV_E2970`, `LV_E2980`, `LV_E3000`, `LV_E3015`, `LV_E3040`, `LV_E3100`, `LV_E3120`, `LV_E3250`, `LV_E3260`, `LV_E3300`, `LV_E3310`, `LV_E3320`, `LV_E3330`, `LV_E3340`, `LV_E3350`, `LV_E3352`, `LV_E3355`, `LV_E3358`, `LV_E3360`, `LV_E3387`, `LV_E3390M`, `LV_E3390`, `LV_E3400`, `LV_E3410`, `LV_E3415`, `LV_E3420`, `LV_E3425`, `LV_E3450`, `LV_E3460`, `LV_E3475`, `LV_E3477`, `LV_E3480M`, `LV_E3480`, `LV_EventUnite2`.

`/Game/Blueprints/Event/Common/BPI_EventTemplate.BPI_EventTemplate_C`, a kind of `Interface`.

```lua
TestFunction(Target: Object)
UniteInitialize(OwnerBase: BP_EventBase_C) -> NoUse: boolean
GetUniteInitialized() -> IsFinish: boolean
```

### BPI_StaffRollCtrl_C

Answered by `BP_StaffRollCtrl_2`, `BP_StaffRollCtrl`.

`/Game/Blueprints/Event/Common/BPI_StaffRollCtrl.BPI_StaffRollCtrl_C`, a kind of `Interface`.

```lua
BI_Play()
BI_Pause()
BI_Stop(FadeTime: number)
BI_Init(MovieTime: number, StartRate: number, StartFadeTime: number, EndFadeTime: number, FadeColor: LinearColor, UseSlowDown: boolean)
BI_GetIsFinished() -> IsFinished: boolean
BI_RemoveWidget()
```

### BP_EventBase_C

Runs one scene: its film or motions, its texts, voices, choices, and the fades around it. It also has the functions of [`EventBase`](../classes/EventBase.md).

`/Game/Blueprints/Event/Common/BP_EventBase.BP_EventBase_C`, a kind of `EventBase`.

```lua
CE_DebugOutputTextTIme()
AutoPlaySE(SoundID: string, Volume: number, Pitch: number, Time: number)
PlayStart()
IsFinish() -> Finish: boolean
SetPosition(PositionActor: Actor)
Initialize(MessageAsset: ScriptMessageAsset)
InitMessage()
SetMessageAsset(NewParam: ScriptMessageAsset)
StepFirst(EventID: string, NoBGM: boolean, NoChangeScene: boolean, NoAutoFade: boolean, PlayerHidden: boolean, MaxFPS: integer) -> Next: boolean
StepFinal(IsFade: boolean, AutoFadeOut: boolean, NoResetVolume: boolean, NoStopPrioBGM: boolean)
Set Activate(Activate: boolean)
PlaySequence(Sequencer: LevelSequenceActor, CineCamera: CineCameraActor, BindID: MovieSceneObjectBindingID, FadeEnd: boolean) -> Play: boolean
WaitSequence(PrintTime: boolean)
DrawText(MessageID: integer, System: boolean, CharaTag: name, ForceAuto: boolean, AutoDelay: number)
ClearText(VoiceOnlyStop: boolean)
DrawSelect()
ChangePlayRate(PlayRate: number)
GetNextMessageTime() -> NextTime: number
GetNextMessageID() -> MessageID: integer, SkipBlock: boolean, system: boolean, CharaTag: name, ForceAuto: boolean, AutoDelay: number
IsNextMessage() -> Next: boolean
IsNextSelect() -> return: boolean
SetMessage(MessageID: integer, StartTime: number, SkipBlock: boolean, System: boolean, CharaTag: name, ForceAuto: boolean, AutoDelay: number)
SetSelectMessage(MessageID_1: integer, MessageID_2: integer, MessageID_3: integer, MessageID_4: integer)
IsEndSequence() -> End: boolean
EndSequence()
OneSequencer()
SetDummyMessage(StartTime: number)
PlaySE(SoundID: name)
PlayMotion(Tag: name, AnimSequence: name, IsLoop: boolean, BlendTime: number, OffsetTime: number, EventTime: number)
LookAtActor(CharaTag: name, TargetTag: name, Immediately: boolean)
LookAtChara(CharaTag: name, TargetTag: name, Socket: name, Immediately: boolean)
SelectBranch(Select1: integer, Select2: integer, Select3: integer, Select4: integer) -> Return: integer
PlayMotionID(Tag: name, AnimSequence: AnimSequenceBase, IsLoop: boolean, BlendTime: number, OffsetTime: number, EventTime: number)
Facial(Tag: name, Facial: name)
PlayBGM(SoundID: name, FadeTime: number)
PlayPriorityBGM(SoundID: name, FadeTime: number)
StopPriorityBGM(FadeTime: number)
ChangeVolume(Category: EGameVolumeCategory, Volume: number)
PlayVoice(Voice: name, CharaTag: name)
UpdateVoice()
TerminateVoice()
TerminateSE()
GetInput(Action: E_ACTION_MAPPING_TYPE) -> Return: boolean
DebugTextOn(Text: text)
DebugTextOff()
DebugFlagControl(Text: text, Left: name, L_Flag: boolean, Right: name, R_Flag: boolean, Up: name, U_Flag: boolean, Down: name, D_Flag: boolean) -> Next: boolean
DebugPrintInfo(UserData: string)
InitSelectionLR(Chara: CharaBase_C, LeftImage: Image, RightImage: Image, LeftLookAt: BP_EventLookAt_C, RightLookAt: BP_EventLookAt_C, LeftEffect: Emitter, RightEffect: Emitter, LeftGoToStep: integer, RightGoToStep: integer, LeftKey: E_ACTION_MAPPING_TYPE, RightKey: E_ACTION_MAPPING_TYPE)
ProcSelectionLR(DeltaSeconds: number) -> IsEnd: boolean, Next: integer
SetSelectionLRVoiceBase(Voice: AtomSound)
SetSelectionLRVoiceLeft(Voice: AtomSound)
SetSelectionLRVoiceRight(Voice: AtomSound)
_GetSelectionVoiceArray(VoiceArray: list of AtomSound) -> VoiceArray: list of AtomSound, Voice: AtomSound
InitSelection(CharaTag: name, BaseVoiceSE: AtomSound)
ProcSelection(DeltaSeconds: number) -> IsEnd: boolean, Next: integer
AddSelection(Image: Image, LookAt: BP_EventLookAt_C, Facial: name, Motion: AnimSequence, Emitter: Emitter, NextStep: integer, InputKey: E_ACTION_MAPPING_TYPE, VoiceSE: list of AtomSound) -> VoiceSE: list of AtomSound
AutoMotion(Tag: name, IsLoop: boolean, BlendTime: number, OffsetTime: number, EventTime: number)
ChangeMaterial(Tag: name, Table: DataTable)
ClearMaterial(Tag: name)
DebugOpenWindow()
DebugAddSoundKey()
SetBlurInvalid()
ResetBlurInvalid()
DebugForceFinish()
Set Force End()
PlayCue(SoundID: string, Volume: number, Pitch: number, Time: number)
PlayCueLoop(SoundID: string, Volume: number, Pitch: number)
StopCueLoop(SoundID: string)
SetVolumeCueLoop(SoundID: string, Volume: number)
PlayMotionConv(Tag: string, AnimSequence: string, isLoop: boolean, BlendTime: number, OffsetTime: number, EventTime: number, PlayRate: number)
PlayMotionProp(Tag: string, AnimSequence: string, IsLoop: boolean, OffsetTime: number, EventTime: number, PlayRate: number)
CutFinalize(LevelSelf: Actor)
DebugPrintTime()
PlayCueBGM(SoundID: string, Volume: number, Pitch: number, Time: number)
StopCueBGM(FadeTime: number, NoBGM: boolean)
ChangeCueVolume(Category: EOptionVolumeCategory, Volume: number)
DebugPrintRate()
SimpleTextOn(Id: integer)
SimpleTextOff()
GetRate(ObjectName: string) -> Rate: number
SetRate(ObjectName: string, Rate: number)
PlayShake()
StopShake()
EventFlagSetUp(EventID: string, Last: boolean)
SetNormalUnite(1stDevilID: integer, 2ndDevilID: integer, ResultID: integer, Accident: boolean)
SetBindingActors(BindingActors: list of name, EventCtrl: Actor) -> BindingActors: list of name
ClearBindingActors(BindingActors: list of name) -> BindingActors: list of name
Reflesh()
PlayMotionMob(Tag: string, AnimSequence: string, IsLoop: boolean, OffsetTime: number, EventTime: number, PlayRate: number)
MakeRateTable()
SetCharaForcedLOD()
ClearCharaForcedLOD()
GetEventTableItem(Table: list of EventTableStrInt, Object: string) -> Table: list of EventTableStrInt, Find: boolean, Value: integer
PlayDefaultBlink(Tag: name)
StopDefaultBlink(Tag: name)
EnterSkip()
CheckSkip() -> Return: boolean
ChangeCueVolumeTime(Category: EOptionVolumeCategory, Volume: number, Time: number)
SetColorFade(FirstColor: LinearColor, FinalColor: LinearColor, Time: number, Additive: boolean)
ChangeColorFade(FinalColor: LinearColor, Time: number, Additive: boolean)
SetIKEnable(Type: E_IK_TYPE_LIST, Enable: boolean, Immediately: boolean, Tag: name)
AttachMesh(Tag: name, SrcMesh: name, DestMesh: name, DestBone: name)
ChangeMaterialCore(Mesh: MeshComponent, DataTable: DataTable, UseColor: boolean, Color: LinearColor)
SetUniteDevils(Accident: boolean, ResultDevil: integer, 1st: integer, 2nd: integer, 3rd: integer, 4th: integer)
DebugSlomoFunc()
DebugTextTime()
GetTextFixTime(Index: integer) -> FixTime: number
Set Event Pause(Puase: boolean, Stop: boolean)
SetSkipEnable(Enable: boolean)
InitSelectionEx(SelectType: E_EVENT_SELECTION_EX_TYPE, SelectMax: integer)
ProcSelectionEx(SoundFlag: boolean) -> Return: integer, Enter: boolean
AddVisibleLevel(LevelName: name, Visible: boolean)
VisibleLevelInit()
VisibleLevelFinal()
DrawTemporaryText(MessageID: integer)
ClearTemporaryText()
PlayCueENV(SoundID: string, Volume: number, Pitch: number, Time: number)
StopCueENV(FadeTime: number, NoBGM: boolean)
StartChooseSE(Sound: SoundAtomCue)
SetSearchAssetPath(VoiceAssetPath: name, LipAssetPath: name)
InitPlayerPosition(PositionActor: Actor)
DebugDrawSkip()
GetMessageWidget() -> MessageWidget: WB_Message_C
MovieText(MessageID: integer)
CheckMovieText()
ChangeCueVolumeEase(Category: EOptionVolumeCategory, Volume: number, Time: number)
FadeOutBattle()
SetFontAlpha(Alpha: number)
SetMotionBlur(switch: boolean)
ChangeMapPostProcess(Daath: integer, DownIntensity: number, TopIntensity: number)
RevertMapPostProcess()
ChangeMapPostProcessEx(PostProcessMaterial: MaterialInterface, ParameterName: list of name, Value: list of number) -> ParameterName: list of name, Value: list of number
ChangeMovieLanguage(Culture: string)
InterpolationEvent(Type: integer)
DebugPrintAperture()
DebugOutputTextTime()
SetUniteSkip(Use: boolean)
SetStaffSkip(Use: boolean, EventStaff: Actor)
GetFinish() -> IsFinish: boolean
PlaySelectionSoundSelect(SoundFlag: boolean)
PlaySelectionSoundEnter(SoundFlag: boolean)
```

### BP_EventCtrl_C

Starts a scene and says when it is over.

`/Game/Blueprints/Event/Common/BP_EventCtrl.BP_EventCtrl_C`, a kind of `Actor`.

```lua
PlayStart()
IsFinish() -> Finish: boolean
SetPosition(PositionActor: Actor)
```

### BP_EventFusigiKusa_C

The strange plant of two quests on map 64.

`/Game/Blueprints/Event/Common/BP_EventFusigiKusa.BP_EventFusigiKusa_C`, a kind of `Actor`.

```lua
StartFunc()
EndFunc()
IsActive() -> IsActive: boolean
SetLODScale(Scale: number)
SetParameter(Emissive_Border: number, Emissive_Range: number, WPO_Border: number, WPO_Range: number)
```

### BP_EventHoveringGrass_C

Grass under a demon the player steers.

`/Game/Blueprints/Event/Common/BP_EventHoveringGrass.BP_EventHoveringGrass_C`, a kind of `Actor`.

```lua
Reset()
Setup()
```

### BP_EventKeyFree_C

A text the player does not need to press a button for.

`/Game/Blueprints/Event/Common/BP_EventKeyFree.BP_EventKeyFree_C`, a kind of `Actor`.

```lua
Destroy()
SetMessage(MessageAsset: ScriptMessageAsset)
```

### BP_EventPause_C

The pause in a scene, with its help.

`/Game/Blueprints/Event/Common/BP_EventPause.BP_EventPause_C`, a kind of `Actor`.

```lua
PauseEvent()
OpenHelp()
CloseHelp()
TickHelp(DeltaTime: number)
```

### BP_EventPlayerChange_C

Exchanges the figure the player steers for a scene, and gives it back.

`/Game/Blueprints/Event/Common/BP_EventPlayerChange.BP_EventPlayerChange_C`, a kind of `Actor`.

```lua
ChangePlayerEx(Class: class of Actor)
ReturnPlayer(Select: E_PLAYER_MANAGER_TYPE)
ChangePlayer(PlayerBase: class of PlayerBase_C)
```

### BP_EventSelectSE_C

The sounds of a choice.

`/Game/Blueprints/Event/Common/BP_EventSelectSE.BP_EventSelectSE_C`, a kind of `Actor`.

```lua
SetSelectA(Voice1: SoundAtomCue, Voice2: SoundAtomCue)
SetSelectB(Voice1: SoundAtomCue, Voice2: SoundAtomCue)
SetSelectC(Voice1: SoundAtomCue, Voice2: SoundAtomCue)
SetSelectVal(Select: integer)
EnterSelect()
```

### BP_EventStaff_C

Shows the credits as a scene.

`/Game/Blueprints/Event/Common/BP_EventStaff.BP_EventStaff_C`, a kind of `Actor`.

```lua
IsFinish() -> NewParam: boolean
```

### BP_EventStatueLvUp_C

The level ups a statue gives, as a scene.

`/Game/Blueprints/Event/Common/BP_EventStatueLvUp.BP_EventStatueLvUp_C`, a kind of `Actor`.

```lua
Initialize()
ResultFinish()
Start()
GetFinish() -> IsFinish: boolean
```

### BP_EventUniteLvUp_C

The level ups at a fusion, as a scene.

`/Game/Blueprints/Event/Common/BP_EventUniteLvUp.BP_EventUniteLvUp_C`, a kind of `Actor`.

```lua
Initialize(ResultNkmIndex: integer, FadeTime: number, LvUpEventActor: Actor, ResultDevilActor: Actor)
Play()
IsExistLvUpEvent() -> IsExist: boolean
DestroyUsedActor()
```

### BP_EventVoice_C

One spoken line.

`/Game/Blueprints/Event/Common/BP_EventVoice.BP_EventVoice_C`, a kind of `Actor`.

```lua
PlayVoice(Voice: name, Chara: CharaBase_C)
StopVoice()
IsPlaying() -> Play: boolean
ForceEnd()
GetEnd() -> End: boolean
```

### BP_MovieCtrl_C

Plays a film, with pause and help. It also has the functions of [`EventBase`](../classes/EventBase.md).

`/Game/Blueprints/Event/Common/BP_MovieCtrl.BP_MovieCtrl_C`, a kind of `EventBase`.

```lua
PauseEvent()
Play()
IsEnd() -> IsEnd: boolean
Stop()
Finish()
Prepare()
IsPrepare() -> IsPrepare: boolean
SetData(Texture: ManaTexture, Sound: SoundAtomCue)
Reset()
StartPause()
EndPause()
OpenHelp()
CloseHelp()
TickHelp(DeltaTime: number)
```

### BP_NameEntry_C

Where the player gives their name.

`/Game/Blueprints/Event/Common/BP_NameEntry.BP_NameEntry_C`, a kind of `Actor`.

```lua
OnSecondConfirmed()
OnFirstConfirmed()
Start()
ActPadEvt_Utl_Action_K2Node_ActionPadEvent_0(Key: Key)
GetKeyboardText(MessageLabel: name) -> text
```

### BP_StaffRollCtrl_C

The credits.

`/Game/Blueprints/Event/Common/BP_StaffRollCtrl.BP_StaffRollCtrl_C`, a kind of `Actor`.

```lua
Init(MovieTime: number, StartRate: number, StartFadeTime: number, EndFadeTime: number, FadeColor: LinearColor, UseSlowDown: boolean)
InitBySpeed(Speed: number, StartRate: number, StartFadeTime: number, EndFadeTime: number, FadeColor: LinearColor, UseSlowDown: boolean)
Play()
Pause()
Stop(FadeTime: number)
Get Is Finished() -> isFinished: boolean
GetIsPlaying() -> isPlaying: boolean
GetIsPaused() -> isPaused: boolean
GetFadeFinished() -> FadeFinished: boolean
GetIsSlowDown() -> isSlowDown: boolean
RemoveWidget()
FadeInColor(FadeTime: number, FadeColor: LinearColor)
FadeOutColor(FadeTime: number, FadeColor: LinearColor)
SlowDown(SlowDownTime: number)
GetNeedSlowDown() -> lastListAdded: boolean
Set Speed Rate(Rate: integer)
SetSpeed(speed: number)
InputCheck()
GetSpeed() -> ReturnSpeed: number
ChangeFontSize(FontSize: integer)
SetParallelNum(ParallelNum: integer)
ChangeAllName(Name: string)
```

### BP_StaffRollCtrl_2_C

The credits.

`/Game/Blueprints/Event/Common/BP_StaffRollCtrl_2.BP_StaffRollCtrl_2_C`, a kind of `Actor`.

```lua
Init(MovieTime: number, StartRate: number, StartFadeTime: number, EndFadeTime: number, FadeColor: LinearColor, UseSlowDown: boolean)
InitBySpeed(Speed: number, StartRate: number, StartFadeTime: number, EndFadeTime: number, FadeColor: LinearColor, UseSlowDown: boolean)
Play()
Pause()
Stop(FadeTime: number)
Get Is Finished() -> isFinished: boolean
GetIsPlaying() -> isPlaying: boolean
GetIsPaused() -> isPaused: boolean
GetFadeFinished() -> FadeFinished: boolean
GetIsSlowDown() -> isSlowDown: boolean
RemoveWidget()
FadeInColor(FadeTime: number, FadeColor: LinearColor)
FadeOutColor(FadeTime: number, FadeColor: LinearColor)
SlowDown(SlowDownTime: number)
GetNeedSlowDown() -> lastListAdded: boolean
Set Speed Rate(Rate: integer)
SetSpeed(speed: number)
InputCheck()
GetSpeed() -> ReturnSpeed: number
ChangeFontSize(FontSize: integer)
SetParallelNum(ParallelNum: integer)
ChangeAllName(Name: string)
```

### WB_NameEntry_C

Where the player gives their name.

`/Game/Blueprints/Event/Common/WB_NameEntry.WB_NameEntry_C`, a kind of `UserWidget`.

```lua
OnSsEndPlay_イベント_1(AnimPackName: name, AnimationName: name, AnimPackIndex: integer, AnimationIndex: integer)
OnSsEndPlay_イベント_0(AnimPackName: name, AnimationName: name, AnimPackIndex: integer, AnimationIndex: integer)
OnEnterInput()
OnOutAnimFinished(AnimPackName: name, AnimationName: name, AnimPackIndex: integer, AnimationIndex: integer)
SsHeader_toLoop(AnimPackName: name, AnimationName: name, AnimPackIndex: integer, AnimationIndex: integer)
SsError_toLoop(AnimPackName: name, AnimationName: name, AnimPackIndex: integer, AnimationIndex: integer)
SsEntry_toLoop(AnimPackName: name, AnimationName: name, AnimPackIndex: integer, AnimationIndex: integer)
SsConfim_toLoop(AnimPackName: name, AnimationName: name, AnimPackIndex: integer, AnimationIndex: integer)
```

### WB_StaffRoll_C

The credits.

`/Game/Blueprints/Event/Common/WB_StaffRoll.WB_StaffRoll_C`, a kind of `UserWidget`.

```lua
FadeOutScreen(FadeTime: number)
FadeInScreen(FadeTime: number)
FadeInScreen_WithColor(FadeTime: number, Color: LinearColor)
Test_TextAdd()
FadeOutAll(FadeTime: number)
Test_TextureAdd()
TickCanvas(DeltaTime: number)
FadeOut()
FadeIn()
FadeOutScreen_WithColor(FadeTime: number, FadeColor: LinearColor)
CheckRemoveList(MoveAmount: number)
Init(Speed: number, StartPosition: number, StartFade: number, EndFade: number, FadeColor: LinearColor, UseSlowDown: boolean)
End()
Check Add List(MoveAmount: number)
SetIsPlaying(isPlaying: boolean)
SetIsPaused(isPaused: boolean)
SetIsFinished(isFinished: boolean)
Set Is Slow Down(isSlowDown: boolean)
Finish()
SetFadeFinished(FadeFinished: boolean)
GetIsBackVisible() -> isVislble: boolean
Start()
StartSlowDown(SlowDownTime: number)
CheckVisibleList(DeltaTime: number)
ChangeFontSize(FontSize: integer)
Test_AddList_ParallelLine(StartNum: integer) -> SettedText: boolean
ForceChangeAllName(name: string)
```

### WB_StaffRoll_2_C

The credits.

`/Game/Blueprints/Event/Common/WB_StaffRoll_2.WB_StaffRoll_2_C`, a kind of `UserWidget`.

```lua
FadeOutScreen(FadeTime: number)
FadeInScreen(FadeTime: number)
FadeOutAll(FadeTime: number)
Test_TextAdd()
Test_TextureAdd()
TickCanvas(DeltaTime: number)
FadeOut()
FadeIn()
FadeInScreen_WithColor(FadeTime: number, Color: LinearColor)
FadeOutScreen_WithColor(FadeTime: number, FadeColor: LinearColor)
CheckRemoveList(MoveAmount: number)
Init(Speed: number, StartPosition: number, StartFade: number, EndFade: number, FadeColor: LinearColor, UseSlowDown: boolean)
End()
Check Add List(MoveAmount: number)
SetIsPlaying(isPlaying: boolean)
SetIsPaused(isPaused: boolean)
SetIsFinished(isFinished: boolean)
Set Is Slow Down(isSlowDown: boolean)
Finish()
SetFadeFinished(FadeFinished: boolean)
GetIsBackVisible() -> isVislble: boolean
Start()
StartSlowDown(SlowDownTime: number)
CheckVisibleList(DeltaTime: number)
ChangeFontSize(FontSize: integer)
Test_AddList_ParallelLine(StartNum: integer) -> SettedText: boolean
ForceChangeAllName(name: string)
```

### WB_StaffRoll_List_C

The credits.

`/Game/Blueprints/Event/Common/WB_StaffRoll_List.WB_StaffRoll_List_C`, a kind of `UserWidget`.

```lua
ChangePersonText(Name: string)
Set_PersonText(Title: string, Name_1: string, Name_2: string, FontSize: integer)
Set_PersonsName(FontSize: integer, NamesStr: string)
SetFontSize(FontSize: integer)
Set_Nothing()
Set_Texture(Texture: Texture2D)
Set_CategoryText(CategoryStr: string, FontSize: integer)
GetIsTexture() -> isTexture: boolean
GetTextureSize() -> retHeight: number
GetVisible() -> visible: boolean
```
