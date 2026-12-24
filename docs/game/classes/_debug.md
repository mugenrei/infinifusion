# Classes for the makers' tests

How to call or watch them is under [the game's classes](../classes.md).

### CharaSinkTesterInterface_C

`/Game/Blueprints/Character/Base/CharaSinkTesterInterface.CharaSinkTesterInterface_C`, a kind of `CustomComponent`.

```lua
TestSink(Mesh: SkinnedMeshComponent, SinkLimit: number, Debug: boolean) -> SinkMin: number, SinkMax: number
```

### BPI_DebugMenuUI_C

`/Game/Blueprints/Debug/DebugMenu/BPI_DebugMenuUI.BPI_DebugMenuUI_C`, a kind of `Interface`.

```lua
CallEnter()
ViewLoadMark(IsView: boolean)
GetBPIDebugBtlAITempViewCtrl() -> retValue: BPI_BtlDebugAITempView_C
SetDebugMenuVisibility(Visibility: ESlateVisibility) -> dummy: boolean
DisableDebugMenu()
```

### BPL_DebugMenu_C

`/Game/Blueprints/Debug/DebugMenu/BPL_DebugMenu.BPL_DebugMenu_C`, a kind of `BlueprintFunctionLibrary`.

```lua
DebugMenu_DispName_L10N(JP: string, EN: string) -> Text: string
GetBPIDebugMenuUI() -> retValue: BPI_DebugMenuUI_C
```

### BP_DebugMenuUI_C

`/Game/Blueprints/Debug/DebugMenu/BP_DebugMenuUI.BP_DebugMenuUI_C`, a kind of `Actor`.

```lua
EnterTypePullDown()
EnterTypeParam()
EnterTypeTextData()
EnterTypeFuncObj()
DeleteWB()
CreateWB()
EnterTypePageJump()
EnterTypeCheckBox()
Cancel()
Enter()
Close()
Open()
Open/Close()
KeyTypePullDown()
KeyTypeParam()
NormalKey()
ControlKey()
LoadAsset_LoadMark()
CheckSPAddEnd()
LoadCheck_ObjSP(DataTableArray: list of DataTable)
CheckDebugDLC()
Check_BtlAIUI()
CheckBtlAITempViewWB()
DeleteBtlAITempViewWB()
CreateBtlAITempViewWB()
CheckGodParameter()
CheckBtl(CheckBattleDebugUICreate: boolean)
AddDebugMenu()
MoveY(IsUp: boolean, IsLimitStop: boolean) -> IsMove: boolean
AddParam(Add: integer)
CheckDebugMenuItemLock()
AddDebugMenuSP(IsDatCreate: boolean)
DeleteDebugMenuSp()
CreateDebugMenuSp()
CastDebugMenuBox() -> AsWB Debug Menu Base: WB_DebugMenu_Base_C
GetKeyType() -> KeyType: E_D_MENU_TYPE
EndParam(IsCancel: boolean)
MoveCursorPullDown(Add: integer)
EndPullDown(IsCancel: boolean)
AddDebugMenu_FuncObj(Array: list of DataTable, IsCheck: boolean) -> Array: list of DataTable
Call_MenuViewChange(IsView: boolean)
GetBPIDebugMenuUI() -> retValue: BPI_DebugMenuUI_C
```

### BPL_BattleDebug_C

`/Game/Blueprints/Debug/DebugMenu/BattleDebug/BPL_BattleDebug.BPL_BattleDebug_C`, a kind of `BlueprintFunctionLibrary`.

```lua
AddDebugMenuBattleDebug()
BattleDebugIsEnemySideAvoid() -> boolean
BattleDebugIsPlayerSideAvoid() -> boolean
BattleDebugIsEnemyDamage0() -> boolean
BattleDebugIsPlayerDamage0() -> boolean
BattleDebugIsDamageMax() -> boolean
BattleDebugIsEnemySideBad0() -> boolean
BattleDebugIsPlayerSideBad0() -> boolean
BattleDebugIsEnemySideBad100() -> boolean
BattleDebugIsPlayerSideBad100() -> boolean
BattleDebugIsNumberPartyIndex() -> boolean
BattleDebugIsEnemySideCritical() -> boolean
BattleDebugIsPlayerSideCritical() -> boolean
Add Debug Menu Battle SP()
BattleDebugIsPartnerAct100() -> boolean
BattleDebugIsLogOn() -> boolean
BattleDebugIsUnionGaugeMax() -> retValue: boolean
BattleDebugSetMagGauge() -> retValue: integer
AddPartyIndexMenu(parentName: string, partyIndex: integer, partySystem: BPI_BattleParty_C)
BattleDebugIsEnemySideHit100() -> boolean
BattleDebugIsPlayerSideHit100() -> boolean
BattleDebugIsInochigoi100() -> boolean
BattleDebugIsEscapeSuccess() -> retValue: boolean
BattleDebugIsEscapeFail() -> retValue: boolean
BattleDebugGetEnemyCriticalCnt() -> retValue: integer
BattleDebugGetPlayerCriticalCnt() -> retValue: integer
BattleDebugIsOnlyMyTurn() -> boolean
BattleDebugGetFreeEnemySummon() -> retValue: integer
BattleDebugClearFreeEnemySummon()
BattleDebugGetGetFovyOverride() -> retValue: integer
BattleDebugIsActOrderOn() -> boolean
BattleDebugIsCommandUIChange() -> boolean
BattleDebugIsForcePartyChange() -> boolean
BattleDebugIsCycleLogOn() -> boolean
BattleDebugIsNoCostOn() -> retValue: boolean
BattleDebugDrawUIFlag() -> Panel: boolean, EnemyUI: boolean, Menu: boolean, PressIcon: boolean, Uplifting: boolean, MoonAge: boolean, Message: boolean, Damage: boolean, UI_Ctrl: boolean
BattleDebugDrawFieldEffect() -> area: boolean
BattleDebug2NoPress() -> Ret: boolean
BattleDebugGetBattleSpeedOverrideBase() -> BattleSpeed: number
BattleDebugPlayerUpliftingGauge() -> Ret: integer
BattleDebugEnemyUpliftingGauge() -> Ret: integer
BattleDebugIsAllRefrex() -> boolean
BattleDebugIsAllAbsorb() -> boolean
BattleDebugIsAllBlock() -> boolean
BattleDebugNoDamage() -> boolean
BattleDebugAllSkill() -> boolean
BattleDebugExpRate() -> Ret: integer
BattleDebugMakkaRate() -> Ret: integer
BattleDebugPlayerFirst() -> Ret: boolean
BattleDebugEnemyFirst() -> Ret: boolean
BattleDebugAutoFirstUnLock() -> Ret: boolean
BattleDebugCanUseRecome() -> boolean
BattleDebugCharm(CharmType: E_BTL_STATE_DEBUG_2) -> boolean
CheckParam(CheckName: name) -> Ret: boolean
BattleDebugConfuse(CharmType: E_BTL_STATE_DEBUG_2) -> boolean
BattleDebugNotCureBstTimeout() -> boolean
BattleDebugItemDropLoop100() -> boolean
BattleDebugResultSkip() -> boolean
BattleDebugBstHitLoop100() -> boolean
BattleDebugAllUseSkill() -> boolean
BattleDebugNoDamageOnlyHero() -> boolean
BattleDebugNoUpliftingGauge() -> boolean
BattleDebugGetBattleSpeedEnableAuto() -> Enable: boolean
BattleDebugGetBattleSpeedOverrideAuto() -> AutoSpeed: number
BattleDebugGetBattleSpeedEnableSkip() -> Enable: boolean
BattleDebugGetBattleSpeedOverrideSkip() -> AutoSpeed: number
BattleDebugGetBattleSpeedEnableBase() -> Enable: boolean
BattleDebugCounter100() -> boolean
BattleDebugIsAutoLogOn() -> boolean
BattleDebugForceEncount() -> boolean
BattleDebugNotForceEncount() -> boolean
BattleDebugRenzokuEncountID(index: integer) -> integer
BattleDebugForceChallengeMode() -> boolean
BattleDebugProvoke100() -> boolean
BattleDebugSkillSelectIcon(skillIcon: E_SKILL_ICON) -> boolean
BattleDebugNoDeath() -> boolean
BattleDebugCancelBadStatusTutorial() -> boolean
BattleDebugAIProgramLog() -> boolean
```

### BP_BattleDebug_BattleTempo_C

`/Game/Blueprints/Debug/DebugMenu/BattleDebug/BP_BattleDebug_BattleTempo.BP_BattleDebug_BattleTempo_C`, a kind of `DebugFuncBaseObj`.

```lua
ApplyBattleTempo()
```

### BPL_BtlDebugAITempView_C

`/Game/Blueprints/Debug/DebugMenu/BattleDebug/BtlDebugAITempView/BPL_BtlDebugAITempView.BPL_BtlDebugAITempView_C`, a kind of `BlueprintFunctionLibrary`.

```lua
AddDebugMenu_BtlAITempView()
BtlAIDebug_RegisterDebugFlag(Value: integer, DispName: string, comment: string)
BtlAIDebug_RegisterDebugValue(Index: integer, DispName: string, comment: string)
GetBPIBtlDebugAITempView() -> retValue: BPI_BtlDebugAITempView_C, bSuccess: boolean
```

### BP_BtlDebugAITempView_C

`/Game/Blueprints/Debug/DebugMenu/BattleDebug/BtlDebugAITempView/BP_BtlDebugAITempView.BP_BtlDebugAITempView_C`, a kind of `DebugFuncBaseObj`.

```lua
ActType_View(ItemPath: DebugMenuItemData)
GetBPIBtlDebugAITempViewCtrl() -> retValue: BPI_BtlDebugAITempView_C
ActType_CommentView(DebugMenuItemData: DebugMenuItemData)
ActType_RegisterOnly(Data: DebugMenuItemData)
ActType_SetPos()
```

### BPI_BtlDebugAITempView_C

`/Game/Blueprints/Debug/DebugMenu/BattleDebug/BtlDebugAITempView/UI/BPI_BtlDebugAITempView.BPI_BtlDebugAITempView_C`, a kind of `Interface`.

```lua
BPI_ChangeViewUI(IsOn: boolean) -> retValue: boolean
BPI_RegisterDebugFlagData(Index: integer, DispName: string, Comment: string) -> retValue: boolean
BPI_RegisterDebugValueData(Index: integer, DispName: string, comment: string) -> retValue: boolean
BPI_ChangeCommentView(IsOn: boolean) -> retValue: boolean
BPI_ChangeViewType_RegisterOnly(IsOn: boolean) -> retvalue: boolean
BPI_SetUIPosition(PosX: integer, PosY: integer) -> retValue: boolean
```

### BP_BtlDebugAITempViewCtrl_C

`/Game/Blueprints/Debug/DebugMenu/BattleDebug/BtlDebugAITempView/UI/BP_BtlDebugAITempViewCtrl.BP_BtlDebugAITempViewCtrl_C`, a kind of `BP_BtlDebugAITempViewCtrlBase_C`.

```lua
CreateWidget()
DeleteWidget()
ChangeUIView(IsOn: boolean)
UpDateUI()
CreateObj()
DeleteObj()
GetAITempValue(index: integer) -> retValue: integer
GetAITempFlag(inValue: integer) -> retValue: boolean
```

### BP_BtlDebugAITempViewCtrlBase_C

`/Game/Blueprints/Debug/DebugMenu/BattleDebug/BtlDebugAITempView/UI/BP_BtlDebugAITempViewCtrlBase.BP_BtlDebugAITempViewCtrlBase_C`, a kind of `Actor`.

```lua
Init() -> retValue: boolean
```

### WB_BtlDebugAITempView_C

`/Game/Blueprints/Debug/DebugMenu/BattleDebug/BtlDebugAITempView/UI/WB_BtlDebugAITempView.WB_BtlDebugAITempView_C`, a kind of `UserWidget`.

```lua
UpDataUI(Data: DebugBtlAITempViewData, IsFlag: boolean)
ChangeCommentView(IsOn: boolean)
ClearAllData()
GetWidget(Index: integer, IsFlag: boolean) -> Widget: WB_BtlDebugAITempView_Item_C
GetPageFromIndex(Index: integer) -> Page: integer
```

### WB_BtlDebugAITempView_Item_C

`/Game/Blueprints/Debug/DebugMenu/BattleDebug/BtlDebugAITempView/UI/WB_BtlDebugAITempView_Item.WB_BtlDebugAITempView_Item_C`, a kind of `UserWidget`.

```lua
SetData(Data: DebugBtlAITempViewData, IsFlag: boolean)
ChangeView_Comment(IsView: boolean)
```

### BPL_BattleDesignDebug_C

`/Game/Blueprints/Debug/DebugMenu/BattleDesignDebug/BPL_BattleDesignDebug.BPL_BattleDesignDebug_C`, a kind of `BlueprintFunctionLibrary`.

```lua
AddDebugMenuBattleDesignDebug()
BattleDebugAddCameraParam()
RetrieveCameraNames(Include: string) -> CameraNames: list of string
BattleDesignDebugIsUseDebugData(Path: string) -> IsUse: boolean
BattleDesignDebugGetCameraName(Path: string) -> IsCameraName: string
BattleDesignDebugIsPerformRigRail() -> IsPerform: boolean
BattleDesignDebugCalcTargetFovy(DistanceToTarget: number) -> Fovy: number
BattleDesignDebugIsAdjustFovy() -> IsAdjust: boolean
BattleDebugAddSlopeParam()
BattleDesignDebugIsEnableCharaTilt() -> IsEnable: boolean
BattleDesignDebugGetTiltStartDeg() -> TiltStart: number
BattleDesignDebugRetrieveApplyTiming() -> Timing: list of E_CHARA_TILT
BattleDesignDebugGetTiltSec() -> Sec: number
BattleDesignDebugDisableLookAtEnemyLine() -> DisableLook: boolean
BattleDesignDebugGetSkillCameraSideFB() -> SideStr: string
BattleDesignDebugGetSkillCameraSideLR() -> SideStr: string
BattleDesignDebugDisableLookAtEnemyHeight() -> DisableLook: boolean
BattleDesignDebugDisableAvoidBreakThrough() -> IsAvoid: boolean
BattleDesignDebugIsShowRigSight() -> IsShow: boolean
BattleDebugAddAnimNotifyParam()
BattleDesignDebugIsShowAnimNotify() -> IsEnable: boolean
BattleDesignDebugIsForceMotionChange() -> IsEnable: boolean
BattleDesignDebugDisableAdjustRelativePitch() -> DisableAdjust: boolean
BattleDesignDebugIsAdjustRelativeDistance() -> IsAdjust: boolean
BattleDebugAddUIParam()
BattleDesignDebugIsIgnoreCameraRelativeRotation() -> IsAdjust: boolean
BattleDebugAddActionTiming()
BattleDesignDebugGetMeleeStartDistance() -> Distance: number
BattleDesignDebugGetSkillMotionOffsetPosition() -> Distance: number
BattleDesignDebugIsNkmBoxOn() -> IsAdjust: boolean
BattleDesignDebugGetCutChangeDegree() -> Degree: number
BattleDebugAddCharaChange()
BattleDesignDebugGetAllowSameCamera() -> Allowed: boolean
BattleDebugAddDevilScale()
BattleDesignDebugGetEnemyDevilScaleParam() -> ScaleParam: integer
BattleDebugAddTaskDebug()
BattleDesignDebugIsDrawInfo() -> IsDraw: boolean
BattleDesignDebugIsUseOldTaskSystem() -> Enable: boolean
BattleDesignDebugIsSkillCheckAutoBattle() -> Enable: boolean
BattleDesignDebugGetSkillCheckStartSkillID() -> SkillID: integer
BattleDesignDebugIsNotSkipWhenWatingDamageTooLong() -> Enable: boolean
BattleDesignDebugIsSkillCheckRandomSelect() -> Enable: boolean
BattleDesignDebugCheckValidSkillID(SkillID: integer) -> Valid: boolean
BattleDesignDebugGetActorDitherAtSkillHit() -> Allowed: boolean
BattleDebugAddBattleFieldDebug()
BattleDesignDebugGetSkipProcessActivateSec() -> Enable: number
BattleDesignDebugGetSkipProcessForceExecuteSec() -> Enable: number
```

### BPL_CampDebugMenu_C

`/Game/Blueprints/Debug/DebugMenu/CampDebug/BPL_CampDebugMenu.BPL_CampDebugMenu_C`, a kind of `BlueprintFunctionLibrary`.

```lua
AddDebugMenuCamp()
AddDebugmenuCamp_Test()
LockDebugMenuCamp()
AddDebugMenuCampSp(IsDateCreate: boolean)
AddDebugMenuCamp_DataBase(Path: string)
AddDebugMenuCamp_Makka(PagePath: string)
```

### BP_CampDebug_MakkaMax_C

`/Game/Blueprints/Debug/DebugMenu/CampDebug/BP_CampDebug_MakkaMax.BP_CampDebug_MakkaMax_C`, a kind of `DebugFuncBaseObj`.

```lua
UpdateDebugMenuUI()
```

### BP_CampDebug_MakkaZero_C

`/Game/Blueprints/Debug/DebugMenu/CampDebug/BP_CampDebug_MakkaZero.BP_CampDebug_MakkaZero_C`, a kind of `DebugFuncBaseObj`.

```lua
UpDate_DebugMenuUI()
```

### BP_CampDebug_SetMakka_C

`/Game/Blueprints/Debug/DebugMenu/CampDebug/BP_CampDebug_SetMakka.BP_CampDebug_SetMakka_C`, a kind of `DebugFuncBaseObj`.

```lua
Update_DebugMenu(SetMakka: integer, PagePath: string)
GetDebugMenuSetMakka(PagePath: string) -> Makka: integer
```

### WB_CampDebug_Item_C

`/Game/Blueprints/Debug/DebugMenu/CampDebug/WB_CampDebug_Item.WB_CampDebug_Item_C`, a kind of `UserWidget`.

```lua
CallKey() -> IsEnd: boolean
```

### BPL_ConsoleCommand_C

`/Game/Blueprints/Debug/DebugMenu/ConsoleCommand/BPL_ConsoleCommand.BPL_ConsoleCommand_C`, a kind of `BlueprintFunctionLibrary`.

```lua
AddDebugMenuConsoleCommand()
AddDebugMenuConsoleCommand_FPS()
AddDebugMenuConsoleCommand_DebugFlag()
IsDisableDebugMenu() -> disable: boolean
AddDebugMenuConsoleCommand_DistanceScales()
```

### BP_Console_ProfileCore_C

`/Game/Blueprints/Debug/DebugMenu/ConsoleCommand/BP_Console_ProfileCore.BP_Console_ProfileCore_C`, a kind of `Actor`.

```lua
Initialize()
StatCommands()
```

### BPL_DebugDLC_C

`/Game/Blueprints/Debug/DebugMenu/DLC_Debug/BPL_DebugDLC.BPL_DebugDLC_C`, a kind of `BlueprintFunctionLibrary`.

```lua
AddDebugMenuDLC()
UpdateDebugMenuDLC()
```

### BPL_DebugGameSetUp_C

`/Game/Blueprints/Debug/DebugMenu/DebugGameSetUp/BPL_DebugGameSetUp.BPL_DebugGameSetUp_C`, a kind of `BlueprintFunctionLibrary`.

```lua
Add_DebugGameSetUp()
```

### BPL_DebugMenuTest_C

`/Game/Blueprints/Debug/DebugMenu/DebugMenuTest/BPL_DebugMenuTest.BPL_DebugMenuTest_C`, a kind of `BlueprintFunctionLibrary`.

```lua
AddDebugMenuTest()
AddDebugMenuTestSP()
AddDebugMenuScreenShot()
```

### BPL_DebugEvent_C

`/Game/Blueprints/Debug/DebugMenu/EventDebug/BPL_DebugEvent.BPL_DebugEvent_C`, a kind of `BlueprintFunctionLibrary`.

```lua
AddDebugMenuEvent()
IsDebugEventCutSkip() -> IsUse: boolean
IsDebugVoiceTiming() -> IsUse: boolean
IsDebugTextAlpha0() -> IsUse: boolean
GetDebugEventMaxFPS() -> MaxFPS: integer
IsDebugNewRoute() -> IsUse: boolean
IsDebugPrintAperture() -> NewParam: boolean
GetDebugAperture() -> Val: integer
IsDebugCutName() -> NewParam: boolean
IsDebugEventCameraBlend() -> IsCheck: boolean
IsDebugStaffRoll2() -> NewParam: boolean
```

### BP_DebugEventAlignmentFlag_C

`/Game/Blueprints/Debug/DebugMenu/EventDebug/BP_DebugEventAlignmentFlag.BP_DebugEventAlignmentFlag_C`, a kind of `Actor`.

```lua
SetChaosAlignment()
SetLawAlignment()
ClearAlignmentFlag()
```

### BPL_EventViewDebugMenu_C

`/Game/Blueprints/Debug/DebugMenu/EventView/BPL_EventViewDebugMenu.BPL_EventViewDebugMenu_C`, a kind of `BlueprintFunctionLibrary`.

```lua
AddDebugMenu_EventView()
AddDebugMenuSp_EventView()
AddDebugMenu_SaveData(PC_PathName: string, Game_PathName: string)
```

### BPL_EventView_C

`/Game/Blueprints/Debug/DebugMenu/EventView/EventViewTable/BPL_EventView.BPL_EventView_C`, a kind of `BlueprintFunctionLibrary`.

```lua
CheckEventView_ContinueEventFirst(MapEventId: integer) -> ret: boolean
GetEventViewStartTransform(MapEventId: integer) -> ret: boolean, Transform: Transform
SearchContinueEventStartId(MapEventId: integer) -> EventId: integer
```

### BP_EventView_FrameFeed_C

`/Game/Blueprints/Debug/DebugMenu/EventView/EventView_FrameFeed/BP_EventView_FrameFeed.BP_EventView_FrameFeed_C`, a kind of `DebugFuncBaseObj`.

```lua
EndWidget()
```

### WB_EventView_FrameFeed_C

`/Game/Blueprints/Debug/DebugMenu/EventView/EventView_FrameFeed/WB_EventView_FrameFeed.WB_EventView_FrameFeed_C`, a kind of `UserWidget`.

```lua
Init()
CallKey(DeltaTime: number)
StartFrameFeed()
EndFrameFeed()
```

### BPL_GameDataEdit_C

`/Game/Blueprints/Debug/DebugMenu/GameDataEdit/BPL_GameDataEdit.BPL_GameDataEdit_C`, a kind of `BlueprintFunctionLibrary`.

```lua
AddDebugMenu_GameDataEdit()
```

### BP_DebugGameData_PlayTimeEdit_C

`/Game/Blueprints/Debug/DebugMenu/GameDataEdit/BP_DebugGameData_PlayTimeEdit.BP_DebugGameData_PlayTimeEdit_C`, a kind of `DebugFuncBaseObj`.

```lua
GetItemType(Name: string) -> Index: integer
Exec_Clear()
Exec_Set()
UpDataViewTime()
```

### BPL_GodParameterDebug_C

`/Game/Blueprints/Debug/DebugMenu/GodParameterDebug/BPL_GodParameterDebug.BPL_GodParameterDebug_C`, a kind of `BlueprintFunctionLibrary`.

```lua
AddDebugMenuGodParameter()
UpdateDebugMenuGodParameter()
```

### BPL_GraphicDebug_C

`/Game/Blueprints/Debug/DebugMenu/GraphicDebug/BPL_GraphicDebug.BPL_GraphicDebug_C`, a kind of `BlueprintFunctionLibrary`.

```lua
AddDebugMenu_Graphic()
SpwanDebugMenu_Graphic()
```

### BP_GraphicDebug_GainTestActor_C

`/Game/Blueprints/Debug/DebugMenu/GraphicDebug/PostProcessGain/BP_GraphicDebug_GainTestActor.BP_GraphicDebug_GainTestActor_C`, a kind of `Actor`.

```lua
On_Destroyed(DestroyedActor: Actor)
UpdateGain_FromDefaultParam(Index: integer) -> Gain: Vector4
DebugLog(Index: integer)
UpdateGain_FromNowParam(Index: integer) -> Gain: Vector4
```

### BPL_KeyConfigDebug_C

`/Game/Blueprints/Debug/DebugMenu/KeyConfigDebug/BPL_KeyConfigDebug.BPL_KeyConfigDebug_C`, a kind of `BlueprintFunctionLibrary`.

```lua
AddDebugMenu_KeyConfig()
```

### BPL_KeyConfigDebug_PrioView_C

`/Game/Blueprints/Debug/DebugMenu/KeyConfigDebug/BPL_KeyConfigDebug_PrioView.BPL_KeyConfigDebug_PrioView_C`, a kind of `BlueprintFunctionLibrary`.

```lua
BPL_ShowDebugInputPrio()
```

### BP_KeyConfigDebug_SettingPrint_C

`/Game/Blueprints/Debug/DebugMenu/KeyConfigDebug/BP_KeyConfigDebug_SettingPrint.BP_KeyConfigDebug_SettingPrint_C`, a kind of `DebugFuncBaseObj`.

```lua
Print(Str: string)
```

### BPL_DebugKeyboard_C

`/Game/Blueprints/Debug/DebugMenu/KeyboardDebug/BPL_DebugKeyboard.BPL_DebugKeyboard_C`, a kind of `BlueprintFunctionLibrary`.

```lua
AddDebugMenuKeyboardDebug()
```

### BP_DebugNameEntry_C

`/Game/Blueprints/Debug/DebugMenu/KeyboardDebug/BP_DebugNameEntry.BP_DebugNameEntry_C`, a kind of `Actor`.

```lua
NameEntryAfter()
```

### BPL_LevelBoot_C

`/Game/Blueprints/Debug/DebugMenu/LevelBoot/BPL_LevelBoot.BPL_LevelBoot_C`, a kind of `BlueprintFunctionLibrary`.

```lua
AddDebugMenuLevelBoot()
```

### BPL_LevelDebugMenu_C

`/Game/Blueprints/Debug/DebugMenu/LevelDebug/BPL_LevelDebugMenu.BPL_LevelDebugMenu_C`, a kind of `BlueprintFunctionLibrary`.

```lua
AddDebugMenuLevelDebug()
AddDebugMenuLevelDebugLoad()
AddDebugMenuLevelDebugSp()
AddDebugMenuLevelDebugVolumetricLightmap()
```

### BP_LevelDebugVolumetricLightmap_C

`/Game/Blueprints/Debug/DebugMenu/LevelDebug/BP_LevelDebugVolumetricLightmap.BP_LevelDebugVolumetricLightmap_C`, a kind of `DebugFuncBaseObj`.

```lua
GetDebugMenuString(ItemPathName: name) -> DebugMenuString: string
```

### BP_LevelDebug_BossRush_C

`/Game/Blueprints/Debug/DebugMenu/LevelDebug/BossRush/BP_LevelDebug_BossRush.BP_LevelDebug_BossRush_C`, a kind of `DebugFuncBaseObj`.

```lua
Spawn(DataTableName: name)
```

### BP_LevelDebug_BossRushActor_C

`/Game/Blueprints/Debug/DebugMenu/LevelDebug/BossRush/BP_LevelDebug_BossRushActor.BP_LevelDebug_BossRushActor_C`, a kind of `Actor`.

```lua
End()
Load(RowName: name, First: boolean)
CheckLevelLoaded() -> Loaded: boolean
```

### WB_MapDebug_AogamiDebrisTimerViewList_C

`/Game/Blueprints/Debug/DebugMenu/MapDebug/AogamiDebris/WB_MapDebug_AogamiDebrisTimerViewList.WB_MapDebug_AogamiDebrisTimerViewList_C`, a kind of `UserWidget`.

```lua
MakeList()
UpdateList()
Init()
```

### BPL_MapDebug_C

`/Game/Blueprints/Debug/DebugMenu/MapDebug/BPL_MapDebug.BPL_MapDebug_C`, a kind of `BlueprintFunctionLibrary`.

```lua
AddDebugMenuMapDebug()
GetDebugEncountOff() -> IsContinue: boolean
AddDebugMenuMapSp()
GetDebugMenuMap_MoonAge() -> MoonAge: E_MOON_AGE
GetDebugMenuMap_PlayerSpeed() -> VelocityMax: number
GetDebugMenuMap_Ghost() -> IsGhost: boolean
GetDebugMenuMap_PlayerSpeedView() -> IsVew: boolean
GetDebugMenuMap_CheckNotGetPiece() -> IsNotGet: boolean
GetDebugVolumeHidden() -> Hidden: boolean
GetDebugVolumeDisable() -> Hidden: boolean
GetDebugTraceView() -> boolean
GetDebugTraceNow() -> boolean
GetDebugMenuMap_AutoMAGCure() -> AutoCure: boolean
GetDebugMenuMap_GodParamAlways() -> boolean
GetDebugMenuMap_SymbolScale() -> Scale: number, Default: boolean
GetDebugMenuMap_SymbolWalkSpeed() -> Speed: number, Default: boolean
GetDebugMenuMap_SymbolAttackSpeed() -> Speed: number, Default: boolean
GetDebugMenuMap_SymbolNotDiscovery() -> NotDiscovery: boolean
GetDebugMenuMap_SymbolComeSpeedAlpha() -> Alpha: number, Default: boolean
GetDebugMenuMap_SymbolCollisionView() -> View: boolean
GetDebugMenuMap_SymbolParamUpdate() -> Update: boolean
GetDebugMenuMap_MagatsukaNotFind() -> NotFind: boolean
AddDebugMenuMap_SafeBattle()
GetDebugMenuMap_SymbolEyeView() -> View: boolean
GetDebugMenuMap_SymbolNodeView() -> View: boolean
GetDebugMenuMap_SymbolPG() -> Value: integer
GetDebugMenuMap_SymbolLvDiscovery() -> NotDiscovery: boolean
GetDebugEncountOff_NotDestroy() -> IsContinue: boolean
AddDebugMenuMap_EventEncount(ScrMsgAsset: ScriptMessageAsset)
AddDebugMenuMap_SimpleEventEncount()
GetDebugMenuMap_LvDiff() -> Type: E_MapSymbolLevelDiff
GetDebugMenuMap_MagatsukaCamera() -> Value: integer
GetDebugMenuMap_ShortenedRandomWalk() -> Value: boolean
AddDebugMenuMap_Gimmick()
AddDebugMenuMap_ActorVisibility()
AddDebugMenuMap_TopCamera()
AddDebugMenuMap_Minimap()
```

### BP_MapDebug_TotyoLevel_C

`/Game/Blueprints/Debug/DebugMenu/MapDebug/BP_MapDebug_TotyoLevel.BP_MapDebug_TotyoLevel_C`, a kind of `DebugFuncBaseObj`.

```lua
After()
Before()
```

### BPL_CameraDither_C

`/Game/Blueprints/Debug/DebugMenu/MapDebug/CameraDither/BPL_CameraDither.BPL_CameraDither_C`, a kind of `BlueprintFunctionLibrary`.

```lua
AddDebugMenuCameraDither()
```

### BPL_CameraLag_C

`/Game/Blueprints/Debug/DebugMenu/MapDebug/CameraLag/BPL_CameraLag.BPL_CameraLag_C`, a kind of `BlueprintFunctionLibrary`.

```lua
AddDebugMenuCameraLag_SP()
```

### MapDebugWindow_C

`/Game/Blueprints/Debug/DebugMenu/MapDebug/DebugWindow/MapDebugWindow.MapDebugWindow_C`, a kind of `UserWidget`.

```lua
DeleteWindow()
UpdateWindow()
MakeWindow()
```

### MapdebugWindowMesBase_C

`/Game/Blueprints/Debug/DebugMenu/MapDebug/DebugWindow/MapdebugWindowMesBase.MapdebugWindowMesBase_C`, a kind of `UserWidget`.

```lua
GetText_0() -> text
```

### BP_ChainEncountRangeDebug_C

`/Game/Blueprints/Debug/DebugMenu/MapDebug/Encount/BP_ChainEncountRangeDebug.BP_ChainEncountRangeDebug_C`, a kind of `Actor`.

```lua
DebugPrint()
```

### BP_MapDebug_SpawnSymbol_C

`/Game/Blueprints/Debug/DebugMenu/MapDebug/Encount/BP_MapDebug_SpawnSymbol.BP_MapDebug_SpawnSymbol_C`, a kind of `DebugFuncBaseObj`.

```lua
Evt_Exec()
```

### WB_MapDebug_DeadEncountView_C

`/Game/Blueprints/Debug/DebugMenu/MapDebug/Encount/WB_MapDebug_DeadEncountView.WB_MapDebug_DeadEncountView_C`, a kind of `UserWidget`.

```lua
On()
カスタムイベント_0(BtlEndType: E_BTL_END, ChainEncountNum: integer)
InitList()
UpdateList()
UpdateEncountArea()
```

### WB_MapDebug_OneSymbolView_C

`/Game/Blueprints/Debug/DebugMenu/MapDebug/Encount/WB_MapDebug_OneSymbolView.WB_MapDebug_OneSymbolView_C`, a kind of `UserWidget`.

```lua
MakeSymbolList()
GetSymbolInfo(Pawn: Actor) -> Info: SpawnSymbolInfo, Index: integer
UpdateUI_Once()
UpdateUI_Tick()
FloatToString(Float: number) -> String: string
CheckChangeSymbols() -> Change: boolean
UpdateCollisionView(AllClear: boolean)
```

### WB_MapDebug_SymbolView_C

`/Game/Blueprints/Debug/DebugMenu/MapDebug/Encount/WB_MapDebug_SymbolView.WB_MapDebug_SymbolView_C`, a kind of `UserWidget`.

```lua
UpdateText()
```

### WB_MapSymbol_EncountAreaViewMode_C

`/Game/Blueprints/Debug/DebugMenu/MapDebug/Encount/WB_MapSymbol_EncountAreaViewMode.WB_MapSymbol_EncountAreaViewMode_C`, a kind of `UserWidget`.

```lua
MakeList() -> TargetChange: boolean, PrevArea: BP_EncountAreaBase_C
GetCurrentArea() -> Area: BP_EncountAreaBase_C
UpdateUI_Once()
UpdateUI_Tick()
GetLevel(DevilID: integer) -> Level: integer
ShowCollision(Area: BP_EncountAreaBase_C, View: boolean)
```

### BPL_Garden_C

`/Game/Blueprints/Debug/DebugMenu/MapDebug/Garden/BPL_Garden.BPL_Garden_C`, a kind of `BlueprintFunctionLibrary`.

```lua
AddDebugMenuGarden()
AddDebugMenuGarden_SP()
AddDebugMenuGarden_Nkm_SP()
ShouldDisplayJapaneseText() -> IsJapanese: boolean
```

### BP_MapDebug_Garden_CheckDevilGardenParameters_C

`/Game/Blueprints/Debug/DebugMenu/MapDebug/Garden/BP_MapDebug_Garden_CheckDevilGardenParameters.BP_MapDebug_Garden_CheckDevilGardenParameters_C`, a kind of `DebugFuncBaseObj`.

```lua
ByteFlagToText(Index: integer) -> string
Int to 1000(InInt: integer) -> string
Int to 10(InInt: integer) -> string
Int to 1500(InInt: integer) -> string
```

### BP_MapDebug_Garden_SetDevilGardenParams_C

`/Game/Blueprints/Debug/DebugMenu/MapDebug/Garden/BP_MapDebug_Garden_SetDevilGardenParams.BP_MapDebug_Garden_SetDevilGardenParams_C`, a kind of `DebugFuncBaseObj`.

```lua
ByteFlagToText(Index: integer) -> string
Int to 1000(InInt: integer) -> string
Int to 10(InInt: integer) -> string
```

### BP_MapDebug_Garden_SetPartyGardenParam_C

`/Game/Blueprints/Debug/DebugMenu/MapDebug/Garden/BP_MapDebug_Garden_SetPartyGardenParam.BP_MapDebug_Garden_SetPartyGardenParam_C`, a kind of `DebugFuncBaseObj`.

```lua
ByteFlagToText(Index: integer) -> string
Int to 1000(InInt: integer) -> string
Int to 10(InInt: integer) -> string
```

### BP_MapDebug_LookDownActor_C

`/Game/Blueprints/Debug/DebugMenu/MapDebug/LookDown/BP_MapDebug_LookDownActor.BP_MapDebug_LookDownActor_C`, a kind of `Actor`.

```lua
End()
Start(Rank: integer)
GetCameraTransform() -> Transform: Transform
```

### BP_MapDebug_ResetDBase_C

`/Game/Blueprints/Debug/DebugMenu/MapDebug/Magatsuka/BP_MapDebug_ResetDBase.BP_MapDebug_ResetDBase_C`, a kind of `DebugFuncBaseObj`.

```lua
Evt_ExecFunc()
```

### WB_MapDebug_NaviGimmickViewList_C

`/Game/Blueprints/Debug/DebugMenu/MapDebug/NaviDevil/WB_MapDebug_NaviGimmickViewList.WB_MapDebug_NaviGimmickViewList_C`, a kind of `UserWidget`.

```lua
InitList()
UpdateList()
```

### WB_MapDebug_NaviUniqueSaveView_C

`/Game/Blueprints/Debug/DebugMenu/MapDebug/NaviDevil/WB_MapDebug_NaviUniqueSaveView.WB_MapDebug_NaviUniqueSaveView_C`, a kind of `UserWidget`.

```lua
UpdateList()
Init()
```

### WB_MapDebug_RelicTimerViewList_C

`/Game/Blueprints/Debug/DebugMenu/MapDebug/Relic/WB_MapDebug_RelicTimerViewList.WB_MapDebug_RelicTimerViewList_C`, a kind of `UserWidget`.

```lua
MakeList()
UpdateList()
Init()
```

### BP_MapDebug_RebornShinsei_C

`/Game/Blueprints/Debug/DebugMenu/MapDebug/Shinsei/BP_MapDebug_RebornShinsei.BP_MapDebug_RebornShinsei_C`, a kind of `DebugFuncBaseObj`.

```lua
Evt_ExecFunc()
```

### BP_MapDebug_RebornTakara_C

`/Game/Blueprints/Debug/DebugMenu/MapDebug/Takara/BP_MapDebug_RebornTakara.BP_MapDebug_RebornTakara_C`, a kind of `DebugFuncBaseObj`.

```lua
Evt_ExecFunc()
```

### WB_MapDebug_TakaraViewList_C

`/Game/Blueprints/Debug/DebugMenu/MapDebug/Takara/WB_MapDebug_TakaraViewList.WB_MapDebug_TakaraViewList_C`, a kind of `UserWidget`.

```lua
MakeList()
UpdateList()
Init()
```

### BP_MapDebugManualWarpActor_C

`/Game/Blueprints/Debug/DebugMenu/MapDebug/Warp/BP_MapDebugManualWarpActor.BP_MapDebugManualWarpActor_C`, a kind of `BP_MapDebugManualWarpActorBase_C`.

```lua
UpdateCoordinate()
End(ManualDestroy: boolean)
CalcWarpPos()
GetWarpPos() -> Pos: Vector
UpdateMarker()
GetCursorSpeed(Zoom: boolean) -> Speed: number
GetLeftAxis() -> Push: boolean, Right: number, Up: number
GetRightAxis() -> Push: boolean, Down: number
SettingPlace()
SettingType()
SettingTakara()
GetMinimapTable() -> DataTable: DataTable
SettingRelic()
SettingShinsei()
SettingMiman()
SettingEncountArea()
SettingMagatsuka()
SettingRyuketsu()
SettingEvent()
SettingNaviGimmick()
GetNaviGimmickData(Actor: BP_NaviDevilGimmick_IgnorePause_C) -> NaviDevilGimmickData: NaviDevilGimmickData, tableIndex: integer
SettingNPC()
SettingAreaName()
DestroyAreaBox()
SettingGimmickArea()
GetMagatsukaRadius() -> InnerDistance: number, OuterDistance: number
SettingNaviGimmick2()
SettingNaviGimmickUnique()
SettingCoordinate()
SettingNaviGimmickLoot()
SettingEncountAreaSpline()
SettingCoaster()
SettingAogamiDebris()
GetEscapeWarpPoint() -> WarpPoint: integer
```

### WB_MapDebug_ManualWarp_C

`/Game/Blueprints/Debug/DebugMenu/MapDebug/Warp/WB_MapDebug_ManualWarp.WB_MapDebug_ManualWarp_C`, a kind of `UserWidget`.

```lua
SetCursorPos(Pos: Vector2D)
SetPlayerPos(Pos: Vector2D)
DestroyInfoUI()
AddInfoUI(WB: WB_ManualWarpBase_C)
UpdateInfoUI()
ChangeInfoType(Type: E_MapDebug_ManualWarp, Count: integer, CountMax: integer)
UpdateCountText(Count: integer, CountMax: integer)
UpdateCoordinate(PlayerPos: Vector, WarpPos: Vector)
```

### BPL_MissionDebug_C

`/Game/Blueprints/Debug/DebugMenu/MissionDebug/BPL_MissionDebug.BPL_MissionDebug_C`, a kind of `BlueprintFunctionLibrary`.

```lua
AddDebugMenuMission()
MissionDebug_GetMissionId() -> MissionId: integer
```

### BP_MissionDebug_Func_C

`/Game/Blueprints/Debug/DebugMenu/MissionDebug/BP_MissionDebug_Func.BP_MissionDebug_Func_C`, a kind of `DebugFuncBaseObj`.

```lua
Evt_AllCompleteFinish()
Evt_AllComplete()
Evt_AllEntryFinish()
Evt_AllEntry()
Evt_FinishComplete()
Evt_Cond()
Evt_Complete()
Evt_Finish()
Evt_Entry()
```

### BPL_PartyDebug_C

`/Game/Blueprints/Debug/DebugMenu/PartyDebug/BPL_PartyDebug.BPL_PartyDebug_C`, a kind of `BlueprintFunctionLibrary`.

```lua
AddDebugMenuParty()
AddDebugMenuPartyCharaData()
CalcDebugMenuPartyCharaData()
AddDebugMenuPartyCharaData_New()
AddCharaDataOne(Path: string, CharData: CharData, NkmData: NkmData, IsNkm: boolean)
AddDebugMenuParty_LevelUpOption()
```

### BP_DebugParty_PartyData_C

`/Game/Blueprints/Debug/DebugMenu/PartyDebug/BP_DebugParty_PartyData.BP_DebugParty_PartyData_C`, a kind of `DebugFuncBaseObj`.

```lua
GetEditType(TopSplitStr: string) -> Index: integer, EditType: string
updatePartyPanel()
EditPlayer()
EditNkm()
updateParam_Player(EditIndex: integer, Data01: integer)
GetEditType_Paramater() -> ParamType: E_PARAM_TYPE, AbilityType: E_ABILITY_TYPE
GetEditType_Tekisei() -> TekiseiCategory: E_SKILL_TEKISEI_CATEGORY
updateParam_Nkm(EditIndex: integer, Data01: integer, NkmIndex: integer)
GetParamter(Type: E_PARAM_TYPE, AbilData: AbilData) -> param: integer
GetFlag(DebugMenuItempathName: name) -> boolean
upDataParam_LevelChange(PagePathname: string, PlayerData: CharData, NkmData: NkmData, IsNkm: boolean)
GetSkillTekisei(TekiseiCategory: E_SKILL_TEKISEI_CATEGORY, nkmIndex: integer) -> Output: integer, ret: boolean
```

### BP_AchievementLogCtrl_C

`/Game/Blueprints/Debug/DebugMenu/PlatformDebug/Achievement/AchievementLog/BP_AchievementLogCtrl.BP_AchievementLogCtrl_C`, a kind of `Actor`.

```lua
ChangeAchievementLogType()
```

### WB_AchievementCounterLog_C

`/Game/Blueprints/Debug/DebugMenu/PlatformDebug/Achievement/AchievementLog/WB_AchievementCounterLog.WB_AchievementCounterLog_C`, a kind of `UserWidget`.

```lua
CreateLogPage_Full()
CreateLogPage_Second()
CreateLogPage_First()
UpdateCounter_PageFirst()
UpdateCounter_PageSecond()
```

### BPL_AchievementDebug_C

`/Game/Blueprints/Debug/DebugMenu/PlatformDebug/Achievement/BPL_AchievementDebug.BPL_AchievementDebug_C`, a kind of `BlueprintFunctionLibrary`.

```lua
AddDebugMenuAchievementDebug()
IsUtsusemiUnionIgnore() -> ignore: boolean
IsGodParameterIgnore() -> ignore: boolean
IsFoundMiman100Ignore() -> ignore: boolean
IsFoundMiman200Ignore() -> ignore: boolean
IsAogamiDebrisIgnore() -> ignore: boolean
IsGetRelicIgnore() -> ignore: boolean
IsFoundStatusIgnore() -> ignore: boolean
IsBreakMagatsukaIgnore() -> ignore: boolean
IsGetShinseiIgnore() -> ignore: boolean
IsCheckNaviDevilIgnore() -> ignore: boolean
IsGardenPresentIgnore() -> ignore: boolean
IsGardenTalkIgnore() -> ignore: boolean
IsClearSubQuestIgnore() -> ignore: boolean
AddDebugMenuAchievementCounter()
SpawnDebugMenu_AchievementLog()
IsBossRush_Original_Ignore() -> Ignore: boolean
IsBossRush_Challenge_Ignore() -> Ignore: boolean
IsGetGofuIgnore() -> ignore: boolean
IsGetReifuIgnore() -> ignore: boolean
```

### BP_PlatformDebug_AchievementEventFlag_C

`/Game/Blueprints/Debug/DebugMenu/PlatformDebug/Achievement/BP_PlatformDebug_AchievementEventFlag.BP_PlatformDebug_AchievementEventFlag_C`, a kind of `DebugFuncBaseObj`.

```lua
新規関数_0()
```

### BPL_ActivityDebug_C

`/Game/Blueprints/Debug/DebugMenu/PlatformDebug/Activity/BPL_ActivityDebug.BPL_ActivityDebug_C`, a kind of `BlueprintFunctionLibrary`.

```lua
AddDebugMenuActivityDebug()
```

### BPL_PlatformDebug_C

`/Game/Blueprints/Debug/DebugMenu/PlatformDebug/BPL_PlatformDebug.BPL_PlatformDebug_C`, a kind of `BlueprintFunctionLibrary`.

```lua
AddDebugMenuPlatformDebug()
```

### BPL_RandomInputDebugger_C

`/Game/Blueprints/Debug/DebugMenu/RandomInputDebugger/BPL_RandomInputDebugger.BPL_RandomInputDebugger_C`, a kind of `BlueprintFunctionLibrary`.

```lua
AddDebugMenu_RandomInput()
SpawnDebugMenu_RandomInput()
GetRandomInputDebuggerActionSetMax() -> SetMax: integer
GetRandomInputDebugger_MappingRootPath(ActionMapping: boolean) -> Path: string
GetRandomInputDebugger_ActionPath(Set: integer) -> RootPath: string, MappingPath: string, MinTimePath: string, MaxTimePath: string, HoldMinTimePath: string, HoldMaxTimePath: string
GetRandomInputDebugger_AnalogStickPath(LeftStick: boolean, AxisX: boolean) -> RootPath: string, Enable: string, MinPushTimePath: string, MaxPushTimePath: string, MinPopTimePath: string, MaxPopTimePath: string, MinValue: string, MaxValue: string, MaxValueRate: string, ReverseRate: string
ConvertRandomInputDebugger_AnalogStickType(Index: integer) -> LeftStick: boolean, AxisX: boolean
```

### BP_RandomInputDebugger_C

`/Game/Blueprints/Debug/DebugMenu/RandomInputDebugger/BP_RandomInputDebugger.BP_RandomInputDebugger_C`, a kind of `Actor`.

```lua
Get Debug Data(Path: string) -> Data: integer
CalcActionNextTime(InputData: RandomInputDebugger_Action_st) -> InputData: RandomInputDebugger_Action_st
CalcAnalogStickNextTime(InputData: RandomInputDebugger_AnalogStick_st) -> InputData: RandomInputDebugger_AnalogStick_st
OutputActionMapping(Data: RandomInputDebugger_Action_st)
Output(Str: string)
OutputAnalogStick(Data: RandomInputDebugger_AnalogStick_st, LeftStick: boolean, AxisX: boolean)
```

### BPL_DebugResult_C

`/Game/Blueprints/Debug/DebugMenu/ResultDebug/BPL_DebugResult.BPL_DebugResult_C`, a kind of `BlueprintFunctionLibrary`.

```lua
AddDebugMenuResultDebug()
```

### BP_DebugMotionTestResultSpawner_C

`/Game/Blueprints/Debug/DebugMenu/ResultDebug/BP_DebugMotionTestResultSpawner.BP_DebugMotionTestResultSpawner_C`, a kind of `Actor`.

```lua
private_MakeDestroySelfReservation()
private_SpawnMotionTestResultEvent(StartDevilId: integer, EndDevilId: integer, SkipPlayerResult: boolean, UseNowParty: boolean)
SpawnMotionTestResultEvent(StartDevilId: integer, EndDevilId: integer, SkipPlayerResult: boolean, UseNowParty: boolean) -> Success: boolean
StartDebugFlagOff()
```

### BP_DebugResultSpawner_C

`/Game/Blueprints/Debug/DebugMenu/ResultDebug/BP_DebugResultSpawner.BP_DebugResultSpawner_C`, a kind of `Actor`.

```lua
EndedResult()
SpawnResultEvent(TopItemID: integer, ItemSlotNum: integer, ItemGetNum: integer, Makka: integer, Exp: integer, EnemyPartyLv: integer, NextExpLvUp: boolean, BtlCnt: integer)
CreateArray(joinData: RESULT_JOINDATA) -> list of RESULT_JOINDATA
```

### BPL_SaveLoadDebug_C

`/Game/Blueprints/Debug/DebugMenu/SaveLoadDebug/BPL_SaveLoadDebug.BPL_SaveLoadDebug_C`, a kind of `BlueprintFunctionLibrary`.

```lua
AddDebugMenuSaveLoad()
AddSaveDebugRoot()
AddLoadDebugRoot()
AddDeleteDebugRoot()
AddDebugMenuSaveLoadSp()
AddSettingDebugRoot()
AddTemporarilySaveLoad()
AddConvert()
AddSkip()
AddRom()
AddPlatform()
```

### BPL_ShopDebug_C

`/Game/Blueprints/Debug/DebugMenu/ShopDebug/BPL_ShopDebug.BPL_ShopDebug_C`, a kind of `BlueprintFunctionLibrary`.

```lua
AddDebugMenuShop()
```

### BPL_TalkDebug_C

`/Game/Blueprints/Debug/DebugMenu/TalkDebug/BPL_TalkDebug.BPL_TalkDebug_C`, a kind of `BlueprintFunctionLibrary`.

```lua
AddDebugMenuTalk()
TalkDebug_CheckTurnContinue() -> IsContinue: boolean
TalkDebug_GetTone() -> ToneType: E_TALK_TONE_TYPE, IsDefault: boolean
TalkDebug_GetMotion() -> MotionId: E_CHARA_MOTION_ID, IsDefault: boolean
TalkDebug_GetCameraUpOffset(Camera: E_TalkCamera, DebugType: E_TalkCameraDebugType) -> Param: number
TalkDebug_GetCameraPageStr2(DebugType: E_TalkCameraDebugType) -> string
TalkDebug_GetSuccessType() -> IsSuccess: boolean, ParamType: integer, IsFail: boolean
TalkDebug_CheckOKLevelAndWant() -> Flag: boolean
TalkDebug_GetQuestion() -> QA: integer
TalkDebug_GetReaction() -> Reaction: E_TALK_QUE_REAC
TalkDebug_GetWantKind() -> WantKind: E_TALK_WANT_KIND
TalkDebug_IsForceEnd() -> IsContinue: boolean
TalkDebug_GetVoice() -> VoiceId: EDevilTalkVoice, IsDefault: boolean
TalkDebug_GetMythDevil() -> DevilId: integer
TalkDebug_GetMythId() -> MythId: integer
TalkDebug_GetCamera_NormalLookPlayerRate() -> Out: number
TalkDebug_GetCamera_NormalLookEnemyRate() -> Out: number
TalkDebug_GetCamera_NormalEyeRate() -> Out: number
TalkDebug_GetCamera_IsDebugMode() -> Out: boolean
TalkDebug_GetCamera_NormalEyeDistance() -> Out: number
TalkDebug_GetCamera_NormalLookDistance() -> Out: number
TalkDebug_GetCamera_NormalEyeHeight() -> Out: number
TalkDebug_GetCamera_NormalLookHeight() -> Out: number
TalkDebug_GetCamera_NormalEyeHorizontal() -> Out: number
TalkDebug_GetCamera_NormalLookHorizontal() -> Out: number
TalkDebug_GetCamera_NormalType() -> Out: E_TalkCamera
TalkDebug_Position_GetDistance() -> Out: number
TalkDebug_Position_GetEnemyRotate() -> Out: number
TalkDebug_Position_GetPlayerRotate() -> Out: number
TalkDebug_Position_IsDebugMode() -> Out: boolean
TalkDebug_CamIsKeyboard() -> Keyboard: boolean
TalkDebug_GetReactionIndex() -> ReactionIndex: integer
TalkDebug_CheckInochigoi100() -> IsContinue: boolean
TalkDebug_CheckMercy100() -> IsContinue: boolean
AddMythPage()
TalkDebug_GetCamera_CameraTable() -> Out: integer
TalkDebug_GetDebugCameraType() -> CameraType: E_TALK_DEBUG_CAMERA
TalkDebug_GetCamera_FloatParam(CameraType: E_TALK_DEBUG_CAMERA, PathName: string) -> Out: number
TalkDebug_GetCamera_IntParam(CameraType: E_TALK_DEBUG_CAMERA, PathName: string) -> Out: integer
TalkDebug_GetCamera_BoolParam(CameraType: E_TALK_DEBUG_CAMERA, PathName: string) -> Out: boolean
TalkDebug_GetCamera_EnumParam(CameraType: E_TALK_DEBUG_CAMERA, PathName: string) -> Out: integer
TalkDebug_GetCamera_ModelHide() -> Out: E_TALK_CAMERA_MODEL_HIDE
TalkDebug_ResetCameraParam(CameraType: E_TALK_DEBUG_CAMERA, PathName: string)
TalkDebug_ResetCameraParamAll()
TalkDebug_GetCamera_TableBase() -> Out: E_TalkCamera
TalkDebug_IsCameraShakeDisable() -> IsCameraShake: boolean
TalkDebug_GetCameraShake_Vector(VectorName: string) -> Out: Vector
TalkDebug_GetCameraShake_Float(ValueName: string) -> Out: number
TalkDebug_IsYoroCameraCheck() -> IsYoroCameraCheck: boolean
AddQuizPage()
AddUniqueSkillPage()
```

### BP_TalkDebug_FreeCameraActor_Quiz_C

`/Game/Blueprints/Debug/DebugMenu/TalkDebug/BP_TalkDebug_FreeCameraActor_Quiz.BP_TalkDebug_FreeCameraActor_Quiz_C`, a kind of `Actor`.

```lua
OnInputTriggered(PressedNumber: integer)
PrintHelp()
QuizMode(TalkCtrl: BP_TalkCtrl_C)
NormalTalk(TalkCtrl: BP_TalkCtrl_C)
```

### BP_TalkDebug_FreeCameraActor_Unique_C

`/Game/Blueprints/Debug/DebugMenu/TalkDebug/BP_TalkDebug_FreeCameraActor_Unique.BP_TalkDebug_FreeCameraActor_Unique_C`, a kind of `Actor`.

```lua
OnInputTriggered(PressedNumber: integer)
PrintHelp()
OutputCamera(TalkCtrl: BP_TalkCtrl_C)
NormalTalk(TalkCtrl: BP_TalkCtrl_C)
```

### BPI_DebugBG_C

`/Game/Blueprints/Debug/DebugMenu/UIDebug/BPI_DebugBG.BPI_DebugBG_C`, a kind of `Interface`.

```lua
SetBGColor(R: boolean, G: boolean, B: boolean, A: boolean, Param: integer) -> Success: boolean
```

### BPL_UIDebugMenu_C

`/Game/Blueprints/Debug/DebugMenu/UIDebug/BPL_UIDebugMenu.BPL_UIDebugMenu_C`, a kind of `BlueprintFunctionLibrary`.

```lua
AddDebugMenu_UIDebug()
```

### BP_DebugBGCtrl_C

`/Game/Blueprints/Debug/DebugMenu/UIDebug/BP_DebugBGCtrl.BP_DebugBGCtrl_C`, a kind of `Actor`.

```lua
Private_SpawnWIdget()
SetRGB(R: boolean, G: boolean, B: boolean, A: boolean, Param: integer)
ExecFunc(ItemPathName: name)
```

### BPL_UniteDebug_C

`/Game/Blueprints/Debug/DebugMenu/UniteDebug/BPL_UniteDebug.BPL_UniteDebug_C`, a kind of `BlueprintFunctionLibrary`.

```lua
AddDebugMenuUnite()
```

### BP_LevelBoot_C

`/Game/Blueprints/Debug/LevelBootData/BP_LevelBoot.BP_LevelBoot_C`, a kind of `Actor`.

```lua
CreateLevelBoot()
AddLevelBootData(DispName: string, LevelName: string)
GetLevelBootData() -> Data: list of UILevelBootItemData
```

### BP_LevelBoot_Battle_C

`/Game/Blueprints/Debug/LevelBootData/BP_LevelBoot_Battle.BP_LevelBoot_Battle_C`, a kind of `Actor`.

```lua
CreateLevelBoot()
AddLevelBootData(DispName: string, LevelName: string)
GetLevelBootData() -> Data: list of UILevelBootItemData
```

### BP_LevelBoot_Camp_C

`/Game/Blueprints/Debug/LevelBootData/BP_LevelBoot_Camp.BP_LevelBoot_Camp_C`, a kind of `Actor`.

```lua
CreateLevelBoot()
AddLevelBootData(DispName: string, LevelName: string)
GetLevelBootData() -> Data: list of UILevelBootItemData
```

### BP_LevelBoot_Design_C

`/Game/Blueprints/Debug/LevelBootData/BP_LevelBoot_Design.BP_LevelBoot_Design_C`, a kind of `Actor`.

```lua
CreateLevelBoot()
AddLevelBootData(DispName: string, LevelName: string)
GetLevelBootData() -> Data: list of UILevelBootItemData
```

### BP_LevelBoot_Dungeon_C

`/Game/Blueprints/Debug/LevelBootData/BP_LevelBoot_Dungeon.BP_LevelBoot_Dungeon_C`, a kind of `Actor`.

```lua
CreateLevelBoot()
AddLevelBootData(DispName: string, LevelName: string)
GetLevelBootData() -> Data: list of UILevelBootItemData
```

### BP_LevelBoot_Event_C

`/Game/Blueprints/Debug/LevelBootData/BP_LevelBoot_Event.BP_LevelBoot_Event_C`, a kind of `Actor`.

```lua
CreateLevelBoot()
AddLevelBootData(DispName: string, LevelName: string)
GetLevelBootData() -> Data: list of UILevelBootItemData
```

### BP_LevelBoot_Facility_C

`/Game/Blueprints/Debug/LevelBootData/BP_LevelBoot_Facility.BP_LevelBoot_Facility_C`, a kind of `Actor`.

```lua
CreateLevelBoot()
AddLevelBootData(DispName: string, LevelName: string)
GetLevelBootData() -> Data: list of UILevelBootItemData
```

### BP_LevelBoot_Kamui_C

`/Game/Blueprints/Debug/LevelBootData/BP_LevelBoot_Kamui.BP_LevelBoot_Kamui_C`, a kind of `Actor`.

```lua
CreateLevelBoot()
AddLevelBootData(DispName: string, LevelName: string)
GetLevelBootData() -> Data: list of UILevelBootItemData
```

### BP_LevelBoot_Map_C

`/Game/Blueprints/Debug/LevelBootData/BP_LevelBoot_Map.BP_LevelBoot_Map_C`, a kind of `Actor`.

```lua
CreateLevelBoot()
AddLevelBootData(DispName: string, LevelName: string)
GetLevelBootData() -> Data: list of UILevelBootItemData
IS_EN_ROM(JP: string, EN: string) -> Text: string
```

### BP_LevelBoot_NameEntry_C

`/Game/Blueprints/Debug/LevelBootData/BP_LevelBoot_NameEntry.BP_LevelBoot_NameEntry_C`, a kind of `Actor`.

```lua
CreateLevelBoot()
AddLevelBootData(DispName: string, LevelName: string)
GetLevelBootData() -> Data: list of UILevelBootItemData
```

### BP_LevelBoot_Party_C

`/Game/Blueprints/Debug/LevelBootData/BP_LevelBoot_Party.BP_LevelBoot_Party_C`, a kind of `Actor`.

```lua
CreateLevelBoot()
AddLevelBootData(DispName: string, LevelName: string)
GetLevelBootData() -> Data: list of UILevelBootItemData
```

### BP_LevelBoot_Test_C

`/Game/Blueprints/Debug/LevelBootData/BP_LevelBoot_Test.BP_LevelBoot_Test_C`, a kind of `Actor`.

```lua
CreateLevelBoot()
AddLevelBootData(DispName: string, LevelName: string)
GetLevelBootData() -> Data: list of UILevelBootItemData
```

### BP_LevelBoot_Unit_C

`/Game/Blueprints/Debug/LevelBootData/BP_LevelBoot_Unit.BP_LevelBoot_Unit_C`, a kind of `Actor`.

```lua
CreateLevelBoot()
AddLevelBootData(DispName: string, LevelName: string)
GetLevelBootData() -> Data: list of UILevelBootItemData
```

### BP_LevelBoot_Viewer_C

`/Game/Blueprints/Debug/LevelBootData/BP_LevelBoot_Viewer.BP_LevelBoot_Viewer_C`, a kind of `Actor`.

```lua
CreateLevelBoot()
AddLevelBootData(DispName: string, LevelName: string)
GetLevelBootData() -> Data: list of UILevelBootItemData
```

### BPL_PlayerTrace_C

`/Game/Blueprints/Map/Debug/BPL_PlayerTrace.BPL_PlayerTrace_C`, a kind of `BlueprintFunctionLibrary`.

```lua
Json_SkillPost(SkillID: integer, From_CharaID: integer, Target_CharaID: list of integer, PlayerSide?: boolean) -> Target_CharaID: list of integer
Json_CriticalPost(CharaID: integer)
Json_CounterPost(CharaID: integer)
Json_BattleStart(EncountID: integer)
Json_BattleEnd(RESULT: E_DEBUG_TRACE_BTL_END_TYPE)
Json_NkmIN(Nkm_in: integer, TYPE: E_DEBUG_TRACE_NKM)
Json_NkmOUT(Nkm_out: integer, type: E_DEBUG_TRACE_NKM)
Json_CounterAdd(encountAdd: integer, MagatukaNum: integer)
Json_CounterGet() -> Trace Counter Encount Num: integer, Trace Counter Magatukanum: integer
Json_MapGimicPost(TYPE: E_DEBUG_TRACE_MAP_TYPE, ID: integer)
Json_por()
```

### BP_MapDebugWarp_C

`/Game/Blueprints/Map/Debug/BP_MapDebugWarp.BP_MapDebugWarp_C`, a kind of `MapActorCore_C`.

```lua
GetDebugMemo() -> Memo: text
```

### BP_MapSymbolDebug_Eye_C

`/Game/Blueprints/Map/Encount/Mover/Debug/BP_MapSymbolDebug_Eye.BP_MapSymbolDebug_Eye_C`, a kind of `Actor`.

```lua
Init()
```

### WB_SymbolDebugText_C

`/Game/Blueprints/Map/Encount/Mover/Widget/WB_SymbolDebugText.WB_SymbolDebugText_C`, a kind of `UserWidget`.

```lua
Update(ActPatternList: list of E_Symbol_ActPattern, ActIndex: integer, Counter: number, CounterEnd: number, State: E_MapSymbolState, Speed: number, Discovery_LevelDiff: boolean) -> ActPatternList: list of E_Symbol_ActPattern
```

### BP_Call_Action_Hit_C

`/Game/Blueprints/Map/Test/TestGrayParts/BP_Call_Action_Hit.BP_Call_Action_Hit_C`, a kind of `Actor`.

```lua
CallAction_イベント_0()
```

### BP_PLDoorMove_C

`/Game/Blueprints/Map/Test/TestGrayParts/BP_PLDoorMove.BP_PLDoorMove_C`, a kind of `Actor`.

```lua
CallAction_イベント_0()
PlayAction()
```

### WD_GP_ButtonHelp_C

`/Game/Blueprints/Map/Test/WD_GP_ButtonHelp.WD_GP_ButtonHelp_C`, a kind of `UserWidget`.

```lua
Text On(Text Item: text)
Text Off()
Text End()
```

### WB_DebugMenuItem_TextView_C

`/Game/Blueprints/UI/DebugMenu/WB_DebugMenuItem_TextView.WB_DebugMenuItem_TextView_C`, a kind of `WB_DebugMenu_ItemBase_C`.

```lua
Setting(ItemId: integer, Text: string)
```

### WB_DebugMenuTab_C

`/Game/Blueprints/UI/DebugMenu/WB_DebugMenuTab.WB_DebugMenuTab_C`, a kind of `UserWidget`.

```lua
ReSizeBG()
```

### WB_DebugMenu_Base_C

`/Game/Blueprints/UI/DebugMenu/WB_DebugMenu_Base.WB_DebugMenu_Base_C`, a kind of `UserWidget`.

```lua
CallAction()
CallCancel() -> IsEnd: boolean
CallMoveY(IsUp: boolean, IsLimitStop: boolean) -> IsMove: boolean
Init(BPI_DebugMenu: BPI_DebugMenuUI_C)
UnInit()
WidgetView(IsView: boolean)
IsLoad() -> IsLoad: boolean
GetIsKeyLock() -> isKeyLock: boolean
TypeFunc_CallFunc()
TypeFunc_IsCall() -> IsCall: boolean
TypeFunc_IsKeyLock() -> IsKeyLock: boolean
CallAddParam(Add: integer)
CallMoveCurosrPullDown(Add: integer)
CallEndPullDown(IsCancel: boolean)
CallEndParam(IsCancel: boolean)
CallMenuViewChange(IsView: boolean) -> ret: boolean
GetKeyType() -> KeyType: E_D_MENU_TYPE
```

### WB_DebugMenu_Box_C

`/Game/Blueprints/UI/DebugMenu/WB_DebugMenu_Box.WB_DebugMenu_Box_C`, a kind of `WB_DebugMenu_Base_C`.

```lua
Delete()
CreateTopPage()
StartLoad()
Cast_DebugMenuItemBase(Widget: UserWidget) -> WB_DebugMenuBase: WB_DebugMenu_ItemBase_C
SlidePage()
AddPage(PageId: integer, IsDrawPlus: boolean)
GetNowPageWidget() -> AsWB Debug Menu Base: WB_DebugMenu_ItemBase_C, bSuccess: boolean
ClosePage() -> IsEnd: boolean
CheckMouse()
UpDataActivePagePathName()
UpdateAlwaysFunc()
```

### WB_DebugMenu_Item_C

`/Game/Blueprints/UI/DebugMenu/WB_DebugMenu_Item.WB_DebugMenu_Item_C`, a kind of `WB_DebugMenu_ItemBase_C`.

```lua
EndSp_Param()
EndWriteText()
StartWriteText()
StartSp_Param()
InitData()
InitView()
Setting_ItemName(Name: text)
InitType_Func()
InitType_CheckBox()
GetParamData_Param() -> Param: integer
Inverted_CheckBox()
Setting_IsCheck(IsCheck: boolean)
SetParamData_Param(Param: integer)
SetParamData_String(StringData: string)
SetParamData_Visibility(Visibility: boolean)
InitType_JumpPage()
InitType_Text()
Setting_WriteText(Text: text) -> width: number
GetParamData_Text() -> Text: string
InitType_Param()
TypeParam_UpDataView()
TypeParam_AddParam(Add: integer)
TypeParam_CalcParamLimitLock(In: integer, Min: integer, Max: integer) -> Out: integer
TypeParam_CalcParamNoLimitLock(In: integer, Min: integer, Max: integer) -> Out: integer
InitType_PullDown(InText: text, Array: list of string) -> Array: list of string
Get_ButtonText_TextName() -> text
TypeParamCalcParamNoLimit(In: integer, Min: integer, Max: integer) -> OutParam: integer
Get_Text_Max_Text() -> text
InitType_NameChange()
Get_Text_Param_Text_0() -> text
UpData_NameChangeDispName()
GetNameChange_DispName(ItemData: DebugMenuItemData) -> DispName: text
GetButtonTextSize() -> width: number
CheckItemWidth(width: number)
```

### WB_DebugMenu_ItemBase_C

`/Game/Blueprints/UI/DebugMenu/WB_DebugMenu_ItemBase.WB_DebugMenu_ItemBase_C`, a kind of `WB_DebugMenu_Base_C`.

```lua
Ev_ActionFuncObj()
SetPageData(PageData: DebugMenuPageData)
SetItemData(ItemData: DebugMenuItemData)
GetPageData() -> PageData: DebugMenuPageData
GetItemData() -> ItemData: DebugMenuItemData
InitPageData(BPIDebugMenu: BPI_DebugMenuUI_C, PageData: DebugMenuPageData, IsDrawPlus: boolean)
InitItemData(BPIDebugMenu: BPI_DebugMenuUI_C, ItemData: DebugMenuItemData)
UpDataViewState(IsView: boolean, Pos: Vector2D)
UpLoadItemData(itemData: DebugMenuItemData)
ChangeAnimForcs(IsForcs: boolean)
ChangePageState(IsView: boolean, PagePos: Vector2D)
GetItemData_ItemId() -> Item Id: integer
GetItemData_ItemType() -> Type: E_D_MENU_TYPE
GetItemData_ItemIsLock() -> Is Lock: boolean
CallActionType_FuncObj()
CallActionType_CheckBox()
CallActionType_PageJump()
CallActionType_TextData()
CallActionType_Param()
CallActionType_PullDown()
StartSp()
EndSp()
SetItemData_Text(Text: text) -> ItemData: DebugMenuItemData
CheckMouse()
ResetMouse()
ActionFuncObj()
UpdateMenuWidth(width: number)
GetMenuWidth() -> width: number
UpdateAlways_FuncObj()
```

### WB_DebugMenu_Page_C

`/Game/Blueprints/UI/DebugMenu/WB_DebugMenu_Page.WB_DebugMenu_Page_C`, a kind of `WB_DebugMenu_ItemBase_C`.

```lua
DeleteItem()
DeletePullDown()
DeleteTextView()
CreatePageItemData()
LoadClassAsset()
EndWriteText()
AddItemFormIndex(PageId: integer, PageIndex: integer)
AddItem(ItemData: DebugMenuItemData)
cast_to_DebugMenuItemBase(Widget: UserWidget) -> AsWB Debug Menu Item Base: WB_DebugMenu_ItemBase_C, bSuccess: boolean
ChangeDrawPlus(IsView: boolean)
GetListPos(Index: integer) -> Pos: Vector2D, IsView: boolean
UpDataItemAccessory()
GetItemWidget(Index: integer) -> ItemBaseWidget: WB_DebugMenu_ItemBase_C, bSuccess: boolean
CreateItemWidget(ItemData: DebugMenuItemData) -> Index: integer
CreateTextWidget(ItemData: DebugMenuItemData) -> Widget: UserWidget
CreatePullDownWidget(ItemData: DebugMenuItemData) -> Widget: UserWidget
GetItemWidget_NowForcus() -> AsWB Debug Menu Item Base: WB_DebugMenu_ItemBase_C, bSuccess: boolean
GetTextMesWidget(ItemId: integer) -> AsWB Debug Menu Item Base: WB_DebugMenu_ItemBase_C
GetPullDownWidget(ItemId: integer) -> AsWB Debug Menu Item Base: WB_DebugMenu_ItemBase_C
SetKeyType(KeyType: E_D_MENU_TYPE)
CreateWriteText()
DeleteWritetext()
CheckMouse_Hovered() -> AsWB Debug Menu Item Base: WB_DebugMenu_ItemBase_C, Index: integer, IsHit: boolean
UpDataCursor(BackIndex: integer, BackTop: integer)
CallMove_Mouse(Widget: WB_DebugMenu_ItemBase_C, Index: integer)
CheckMouse_Press() -> AsWB Debug Menu Item Base: WB_DebugMenu_ItemBase_C, Index: integer, IsHit: boolean
UpdateItemWidth(width: number)
Plugin_EditEnd(width: number)
Plugin_EditTick(width: number)
CheckTitleText()
UpDataCursor_Mouse(BackIndex: integer, BackTop: integer)
```

### WB_DebugMenu_PullDown_C

`/Game/Blueprints/UI/DebugMenu/WB_DebugMenu_PullDown.WB_DebugMenu_PullDown_C`, a kind of `WB_DebugMenu_ItemBase_C`.

```lua
End()
Start()
Setting(ItemId: integer, InitCursor: integer, TextArray: list of string)
AddItem(Arr: list of string) -> Arr: list of string
ChangeCursor(BackCursor: integer, NewCursor: integer)
MoveCursor(Add: integer, set: integer, isLimitStop: boolean) -> IsMove: boolean
GetSelData() -> Text: text, NowIndex: integer
CheckCursor(CursorIndex: integer, ViewMax: integer, ItemMax: integer) -> Out CursorIndex: integer, Out TopIndex: integer, Out ViewMax: integer, Out ItemMax: integer
ScrollList()
MoveCursor_Mouse(Index: integer)
ActionCursor_Mouse(Index: integer)
CheckStringLen(Strings: list of string) -> Strings: list of string, MaxLen: number
```

### WB_DebugMenu_PullDown_Item_C

`/Game/Blueprints/UI/DebugMenu/WB_DebugMenu_PullDown_Item.WB_DebugMenu_PullDown_Item_C`, a kind of `UserWidget`.

```lua
SetSelect(IsOn: boolean)
Setting(Index: integer, text: text, IsOn: boolean, MaxSizeX: number)
```

### WB_DebugMenu_WriteText_C

`/Game/Blueprints/UI/DebugMenu/WB_DebugMenu_WriteText.WB_DebugMenu_WriteText_C`, a kind of `WB_DebugMenu_ItemBase_C`.

```lua
StartWriteText(DefaultText: text)
SetTextInput(IsInput: boolean)
GetWriteText() -> text
```

### WB_MinimapDebugFogGrid_C

`/Game/Blueprints/UI/Map/Minimap/Debug/WB_MinimapDebugFogGrid.WB_MinimapDebugFogGrid_C`, a kind of `UserWidget`.

```lua
SetFogGridTexture(InTexture: Texture)
```

### BattleField_test01_C

`/Game/Design/Map/Tokyo/map_b_models/BattleField_test01.BattleField_test01_C`, a kind of `BattleFieldWorkBase`.

```lua
Evt_BattleFinished()
Evt_Err_Bottom(inMesh: Object)
Evt_CellingFinished()
Evt_Err_Celling(inMesh: Object, ErrorObject: Object)
Evt_ChipAngleFinished()
Evt_Err_ChipAngle(inMesh: Object, angle: number)
Evt_Err_Origin()
Evt_Err_EFAngle(angle: number)
Evt_Err_PFAngle(angle: number)
Evt_AboutAngle()
Evt_Success()
Evt_TraceBottom()
Evt_TraceCeiling()
Evt_Failed()
Evt_TraceAngle()
StartTrace()
TraceGroundObject(Base: Vector, Direction: Vector, Length: number, Radius: number, DrawDebugType: EDrawDebugTrace) -> Hit: boolean, Location: Vector, Normal: Vector, Surface: EPhysicalSurface, HitActor: Actor, HitComponent: PrimitiveComponent
HiddenObject(actor: Actor)
AroundSearch()
TriNormal(v0: Vector, v1: Vector, v2: Vector) -> Vector
ChipNormal(inChip: SceneComponent) -> hit: boolean, location: Vector, normal: Vector
Initialize()
SetAllVisibility(sw: boolean)
ChipTraceGround(chipLocationPoint: list of SceneComponent, upVector: Vector) -> chipLocationPoint: list of SceneComponent, hit: boolean, location: Vector, normal: Vector
DebugLog(str: string)
DisableMeshCollision()
GetEncountIDStr(inValue: integer) -> retValue: string
```

### LV_BattleBoss_Test_KaruAb_C

`/Game/Level/Battle/Boss/LV_BattleBoss_Test_KaruAb.LV_BattleBoss_Test_KaruAb_C`, a kind of `LevelScriptActor`.

```lua
Evt_BattleStep_2()
Evt_BattleStep_1()
GoToBattle()
```

### LV_BattleBoss_Test_Khons_C

`/Game/Level/Battle/Boss/LV_BattleBoss_Test_Khons.LV_BattleBoss_Test_Khons_C`, a kind of `LevelScriptActor`.

```lua
Evt_BattleStep_2()
Evt_BattleStep_1()
GoToBattle()
```

### LV_BattleBoss_Test_KichiJo_C

`/Game/Level/Battle/Boss/LV_BattleBoss_Test_KichiJo.LV_BattleBoss_Test_KichiJo_C`, a kind of `LevelScriptActor`.

```lua
Evt_BattleStep_2()
Evt_BattleStep_1()
GoToBattle()
```

### LV_BattleBoss_Test_Tsukuyomi_C

`/Game/Level/Battle/Boss/LV_BattleBoss_Test_Tsukuyomi.LV_BattleBoss_Test_Tsukuyomi_C`, a kind of `LevelScriptActor`.

```lua
Evt_BattleStep_2()
Evt_BattleStep_1()
GoToBattle()
```

### LV_BGMTest_C

`/Game/Level/Debug/BGMDebug/LV_BGMTest.LV_BGMTest_C`, a kind of `LevelScriptActor`.

```lua
ActPadEvt_Dbg_MenuLeft_K2Node_ActionPadEvent_0(Key: Key)
ActPadEvt_Dbg_MenuLeft_K2Node_ActionPadEvent_1(Key: Key)
ActPadEvt_Dbg_MenuRight_K2Node_ActionPadEvent_2(Key: Key)
ActPadEvt_Dbg_MenuRight_K2Node_ActionPadEvent_3(Key: Key)
ActPadEvt_Dbg_MenuUp_K2Node_ActionPadEvent_4(Key: Key)
ActPadEvt_Dbg_MenuUp_K2Node_ActionPadEvent_5(Key: Key)
ActPadEvt_Dbg_MenuDown_K2Node_ActionPadEvent_6(Key: Key)
ActPadEvt_Dbg_MenuDown_K2Node_ActionPadEvent_7(Key: Key)
```

### WBP_BGMTest_C

`/Game/Level/Debug/BGMDebug/WBP_BGMTest.WBP_BGMTest_C`, a kind of `UserWidget`.

```lua
Stop()
Play()
IncPage()
DecPage()
DecCursor()
IncCursor()
Get_DevilIdCursor_Text() -> text
Get_DevilIdList_Text() -> text
```

### BP_CMV_CharaBase_C

`/Game/Level/Debug/CharaMotionViewer/Actor/BP_CMV_CharaBase.BP_CMV_CharaBase_C`, a kind of `Actor`.

```lua
GetCamera() -> Camera: CameraComponent
MoveCamera()
CalcCameraRadian(Value: number) -> Radian: number
CalcCameraMoveRot(Radian: number)
ZoomCamera(Value: number)
CalcCameraRotY(Value: number)
ResetCamera()
CalcCameraMoveUp(Value: number)
ResetDefaultCameraPos(Laction_Head: Vector)
```

### BP_CMV_Ctrl_C

`/Game/Level/Debug/CharaMotionViewer/Actor/BP_CMV_Ctrl.BP_CMV_Ctrl_C`, a kind of `Actor`.

```lua
Init(EvnManager: BPI_CMVEvnManager_C)
CtrlKey()
ChangeViewModel(Index: integer, IsCamResetOff: boolean)
DeadEffectStep_Respown()
DeadEffectStep_StartDeadEff(DeltaSec: number)
DeadEffectStep_StartDmgMotion()
CallDeadEff(DeltaSec: number)
DeadEffectStep_Destory()
StartDeadEff(EffectType: E_BTL_DEAD_EFFECT)
DestoryViewActor()
SetUp()
ChangeMotion(MotionID: E_CHARA_MOTION_ID)
CheckPlayMotion()
GetTableData(Index: integer) -> TableData: MotionViewerTableData
CheckIsModelName(Name: name) -> ret: boolean
CreateDispCharaName()
SpwanCharaBase(CharaBase: class of CharaBase_C, IsCameraResetOff: boolean) -> CharaBase: class of CharaBase_C
CallActionExe(UIStep: eCMV_UI_Step, MotionId: E_CHARA_MOTION_ID, Index: integer)
SwitchScale()
SetScale(IsNkmScale: boolean)
```

### BPI_CMVEvnManager_C

`/Game/Level/Debug/CharaMotionViewer/BPI_CMVEvnManager.BPI_CMVEvnManager_C`, a kind of `Interface`.

```lua
BI_CMV_ChangePostProcess(IsOn: boolean) -> ret: boolean
BI_CMV_SwitchPostProcess() -> ret: boolean
```

### Lv_CMV_Evn_C

`/Game/Level/Debug/CharaMotionViewer/Lv_CMV_Evn.Lv_CMV_Evn_C`, a kind of `LevelScriptActor`.

```lua
ChangePostProcess(IsOn: boolean)
SwitchPosrProcess()
GetPostProcess() -> PostProcessVolume: PostProcessVolume
```

### WB_CMV_C

`/Game/Level/Debug/CharaMotionViewer/UI/WB_CMV.WB_CMV_C`, a kind of `UserWidget`.

```lua
Init()
SetUp_DevilList(DevilName: list of text) -> DevilName: list of text
SetUp_MotionList(motionData: list of st_CMV_MotionData) -> motionData: list of st_CMV_MotionData
CallKeyMove(IsUp: boolean, IsJump: boolean)
GetListWidget() -> ListWB: WB_CMV_List_C
CallKeyAction() -> m_MotionID: E_CHARA_MOTION_ID, Index: integer, Step: eCMV_UI_Step
CallKeyCnacel()
CallChangeLoop(IsOn: boolean)
ChangeInfo_AnimInstance(IsView: boolean)
ChangeInfo_MotionTable(IsView: boolean)
ClearMotionList()
SetUp_Category()
SetUp_DeadEffList()
GetDeadEffectName(Type: E_BTL_DEAD_EFFECT) -> Name: text
SetVisibilityInfo(InfoType: eCMV_UI_Info, Visibility: ESlateVisibility)
GetInfoText(InfoType: eCMV_UI_Info) -> RichText: AtRichText
ChangeName_ScaleType(isNkmScale: boolean)
```

### WB_CMV_List_C

`/Game/Level/Debug/CharaMotionViewer/UI/WB_CMV_List.WB_CMV_List_C`, a kind of `UserWidget`.

```lua
ClearList()
SetUpList(ListTexts: list of text) -> ListTexts: list of text
GetListWidget(Index: integer) -> AsWB CMV List Parts: WB_CMV_ListParts_C
SettingScrollBar(UIData Max Index: integer, ViewMax: integer)
CallKeyMove(IsUp: boolean, IsJump: boolean) -> Index: integer
UpListCursor(Index: integer)
UpDataListView()
GetListName(Index: integer) -> Output: text
CallKeyAction() -> m_CursorIndex: integer
CallListUp()
CallListDown()
```

### WB_CMV_ListParts_C

`/Game/Level/Debug/CharaMotionViewer/UI/WB_CMV_ListParts.WB_CMV_ListParts_C`, a kind of `UserWidget`.

```lua
SetText(InText: text)
ChangeCursor(isOn: boolean)
```

### DebugBattleLevel_C

`/Game/Level/Debug/DebugBattle/DebugBattleLevel.DebugBattleLevel_C`, a kind of `LevelScriptActor`.

```lua
LoadSystemData()
EncountStart(inEncID: integer, InPartyName: integer, mode: integer)
CallDebugBattle(inEncID: integer, InPartyName: integer, mode: integer)
GetSlopeAngle() -> retAngle: number
PlayerPause(Pause: boolean)
GetBattleFieldOffsetTrans(BattleFIeldID: integer) -> OffsetTrans: Transform
Is Invalid All Level(Levels: list of LevelStreamingDynamic) -> Levels: list of LevelStreamingDynamic, Invalid: boolean
```

### C_MakeBattleActor_C

`/Game/Level/Debug/DebugBattle/SafeBattleTest/C_MakeBattleActor.C_MakeBattleActor_C`, a kind of `Actor`.

```lua
Evt_SpawnSymbol()
Test()
```

### D_MakeBattleActor_C

`/Game/Level/Debug/DebugBattle/SafeBattleTest/D_MakeBattleActor.D_MakeBattleActor_C`, a kind of `Actor`.

```lua
Evt_SpawnSymbol()
Test()
```

### WB_CallDebugBattle_C

`/Game/Level/Debug/DebugBattle/WB_CallDebugBattle.WB_CallDebugBattle_C`, a kind of `UserWidget`.

```lua
DevInfo_1() -> text
DevInfo_2() -> text
DevInfo_3() -> text
DevInfo_4() -> text
DevInfo_5() -> text
DevInfo_6() -> text
DevInfo_7() -> text
DevInfo_8() -> text
DevInfo_9() -> text
DevInfo_10() -> text
CalcEnemyPartyText(IDR: integer) -> text
OnMouseButtonDown_0(MyGeometry: Geometry, MouseEvent: PointerEvent) -> EventReply, MouseEvent: PointerEvent
Get_DebugPartyName_Text_0() -> text
GetText_0() -> text
Get_PlayeName_Text_0() -> text
Get_PlayerLevel_Text_0() -> text
SetDebugPartyName()
Get_NkmName1_Text() -> text
Get_NkmLevel1_Text() -> text
Get_NkmName2_Text() -> text
Get_NkmLevel2_Text() -> text
Get_NkmName3_Text() -> text
Get_NkmLevel3_Text() -> text
Get_EncountPageCurrent() -> text
GetPageID() -> retValue: integer
GetVisibility_0() -> ESlateVisibility
Get_DevilInfo_ColorAndOpacity_0() -> SlateColor
Get_DevilInfo_ColorAndOpacity_1() -> SlateColor
Get_DevilInfo_ColorAndOpacity_2() -> SlateColor
Get_DevilInfo_ColorAndOpacity_3() -> SlateColor
Get_DevilInfo_ColorAndOpacity_4() -> SlateColor
Get_DevilInfo_ColorAndOpacity_5() -> SlateColor
Get_DevilInfo_ColorAndOpacity_6() -> SlateColor
Get_DevilInfo_ColorAndOpacity_7() -> SlateColor
Get_DevilInfo_ColorAndOpacity_8() -> SlateColor
Get_DevilInfo_ColorAndOpacity_9() -> SlateColor
IsFinished() -> retValue: boolean
GetResult() -> retEncID: integer, retPartyIndex: integer, mode: integer
GetbIsEnabled_0() -> boolean
GetbIsEnabled_1() -> boolean
GetbIsEnabled_2() -> boolean
GetbIsEnabled_3() -> boolean
GetbIsEnabled_4() -> boolean
GetbIsEnabled_5() -> boolean
GetbIsEnabled_6() -> boolean
GetbIsEnabled_7() -> boolean
GetbIsEnabled_8() -> boolean
GetbIsEnabled_9() -> boolean
GetbIsEnabled_10() -> boolean
GetbIsEnabled_11() -> boolean
GetDebugPartyIndex() -> text
GetColorAndOpacity_0() -> SlateColor
GetColorAndOpacity_1() -> SlateColor
PadInput()
ModeInit()
GetText_1() -> text
Get_Slope_Mode_Text_0() -> text
ArrowColor()
Init(mode: integer, page: integer, IDCursor: integer, PartyIndex: integer, slopeMode: integer)
GetIFInfo() -> mode: integer, page: integer, cursor: integer, partyIndex: integer, slopeMode: integer, IsManualParty: boolean, IsUseSaveData: boolean, PartyList: DataTable, DebugPartyListIndex: integer, IsUseCurrentParty: boolean
ApplyBattleField()
PadInput_SelectBattleField()
GetBattleFieldData() -> BattleFieldID: integer, MapID: integer, AreaUD: integer
StartBattleFieldSelect()
EndBattleFieldSelect()
LoadEncount2Data()
GetEncountArray(IDR: integer) -> M Enemy IDs: list of integer
FindBattleField() -> FieldID: integer
GetDebugPartyList() -> DataTable: DataTable
SetDebugPartyMax()
Get_DebugPartyListName_Text_0() -> text
Get_TextBlock_FormName_Text_0() -> text
FormChange()
GetDebugPartyData() -> DebugParty: DebugParty_t, Valid: boolean
```

### WB_DebugBattleEditParty_C

`/Game/Level/Debug/DebugBattle/WB_DebugBattleEditParty.WB_DebugBattleEditParty_C`, a kind of `UserWidget`.

```lua
Get_NkmName_0_ColorAndOpacity_0() -> SlateColor
Get_NkmName_0_ColorAndOpacity_1() -> SlateColor
Get_NkmName_0_ColorAndOpacity_2() -> SlateColor
Input()
Get_NkmName_0_Text_0() -> text
Get_NkmName_0_Text_1() -> text
Get_NkmName_0_Text_2() -> text
StartSelect()
IsSelect() -> retValue: boolean
IsFinished() -> m_IsFinished: boolean, m_IsCanceled: boolean
Clear()
```

### WB_DebugBattleSaveData_C

`/Game/Level/Debug/DebugBattle/WB_DebugBattleSaveData.WB_DebugBattleSaveData_C`, a kind of `UserWidget`.

```lua
SetUseNo(SlotNo: integer)
IsFinished() -> Finished: boolean
ApplyCharaName()
GetCharaNameTextBox(Index: integer) -> TextBox: EditableTextBox
```

### WB_DebugEncountInfo_C

`/Game/Level/Debug/DebugBattle/WB_DebugEncountInfo.WB_DebugEncountInfo_C`, a kind of `UserWidget`.

```lua
SetEncountInfo(encountID: integer)
```

### WB_DebugNumber_C

`/Game/Level/Debug/DebugBattle/WB_DebugNumber.WB_DebugNumber_C`, a kind of `UserWidget`.

```lua
ShowPartyIndex()
Setup(work: BattleMain_C, index: integer)
SetPos()
HidePartyIndex()
```

### WB_DebugNumberIndex_C

`/Game/Level/Debug/DebugBattle/WB_DebugNumberIndex.WB_DebugNumberIndex_C`, a kind of `UserWidget`.

```lua
Setting(Param: integer)
Setting_Param(Param: integer)
Setting_ImgNumber(Num: integer, ImgNum: Image)
CreateImgData()
CalcNumPos(Num: integer) -> UVPos: Vector2D
```

### LV_DebugEventSubMovie_C

`/Game/Level/Debug/DebugEvent/LV_DebugEventSubMovie.LV_DebugEventSubMovie_C`, a kind of `LevelScriptActor`.

```lua
MovieStart()
```

### LV_EventMovieDebug_C

`/Game/Level/Debug/DebugEvent/LV_EventMovieDebug.LV_EventMovieDebug_C`, a kind of `LevelScriptActor`.

```lua
ActPadEvt_Utl_Action_K2Node_ActionPadEvent_0(Key: Key)
```

### LV_EventView_C

`/Game/Level/Debug/DebugEvent/LV_EventView.LV_EventView_C`, a kind of `LevelScriptActor`.

```lua
Reset()
NameList()
CheckOldNewRoute(TableIndex: integer) -> Success: boolean
```

### LV_TestEventCharacter_C

`/Game/Level/Debug/DebugEvent/LV_TestEventCharacter.LV_TestEventCharacter_C`, a kind of `LevelScriptActor`.

```lua
ActPadEvt_Evt_Dbg_1_K2Node_ActionPadEvent_0(Key: Key)
NormalPrint1()
NormalPrint2()
DebugPrint1()
DebugPrint2()
```

### LV_TestEventCheckFont_C

`/Game/Level/Debug/DebugEvent/LV_TestEventCheckFont.LV_TestEventCheckFont_C`, a kind of `LevelScriptActor`.

```lua
ActPadEvt_Utl_Action_K2Node_ActionPadEvent_0(Key: Key)
```

### LV_TestEventPPV_C

`/Game/Level/Debug/DebugEvent/LV_TestEventPPV.LV_TestEventPPV_C`, a kind of `LevelScriptActor`.

```lua
PlaySequence(Seq: LevelSequenceActor)
```

### LV_DebugLoadingTest_C

`/Game/Level/Debug/DebugLoading/LV_DebugLoadingTest.LV_DebugLoadingTest_C`, a kind of `LevelScriptActor`.

```lua
showSwitch()
setLeft()
setRight()
setDevilId(inIndex: integer)
```

### WB_DebugLoadingTest_C

`/Game/Level/Debug/DebugLoading/WB_DebugLoadingTest.WB_DebugLoadingTest_C`, a kind of `UserWidget`.

```lua
setDevilId(inIndex: integer)
```

### BPL_DebugParty_C

`/Game/Level/Debug/DebugParty/BPL_DebugParty.BPL_DebugParty_C`, a kind of `BlueprintFunctionLibrary`.

```lua
MakeupDebugParty(index: integer, DebugPartyList: DataTable)
```

### WB_DebugParty_C

`/Game/Level/Debug/DebugParty/WB_DebugParty.WB_DebugParty_C`, a kind of `UserWidget`.

```lua
GetText_0() -> text
GetText_1() -> text
HeroSkill_0() -> text
HeroSkill_1() -> text
HeroSkill_2() -> text
HeroSkill_3() -> text
HeroSkill_4() -> text
HeroSkill_5() -> text
HeroSkill_6() -> text
HeroSkill_7() -> text
Auto_0() -> text
Auto_1() -> text
Auto_2() -> text
Auto_3() -> text
Aishou_0() -> text
Aishou_1() -> text
Aishou_2() -> text
Aishou_3() -> text
Aishou_4() -> text
Aishou_5() -> text
Aishou_6() -> text
Aishou_7() -> text
Aishou_8() -> text
Aishou_9() -> text
Aishou_10() -> text
Aishou_11() -> text
Aishou_12() -> text
Aishou_13() -> text
Aishou_14() -> text
Aishou_15() -> text
Aishou_16() -> text
Aishou_17() -> text
Aishou_18() -> text
Aishou_19() -> text
Aishou_20() -> text
Tekisei_0() -> text
Tekisei_1() -> text
Tekisei_2() -> text
Tekisei_3() -> text
Tekisei_4() -> text
Tekisei_5() -> text
Tekisei_6() -> text
Tekisei_7() -> text
Tekisei_8() -> text
Tekisei_9() -> text
Tekisei_10() -> text
Tekisei_11() -> text
Nkm_0() -> text
Nkm_1() -> text
Nkm_2() -> text
Nkm_3() -> text
Nkm_4() -> text
Nkm_5() -> text
Nkm_6() -> text
Nkm_7() -> text
Nkm_8() -> text
Nkm_9() -> text
Nkm_10() -> text
Nkm_11() -> text
Nkm_12() -> text
Nkm_13() -> text
Nkm_14() -> text
Nkm_15() -> text
Nkm_16() -> text
Nkm_17() -> text
Nkm_18() -> text
Nkm_19() -> text
Nkm_20() -> text
Nkm_21() -> text
Nkm_22() -> text
Nkm_23() -> text
Item_0() -> text
Item_1() -> text
Item_2() -> text
Item_3() -> text
Item_4() -> text
Item_5() -> text
Item_6() -> text
Item_7() -> text
Item_8() -> text
Item_9() -> text
Item_10() -> text
Item_11() -> text
Item_12() -> text
Item_13() -> text
Item_14() -> text
Item_15() -> text
SetSelect(index: integer)
Param_Pow() -> text
Param_Mgi() -> text
Param_Vit() -> text
Param_Agi() -> text
Param_Luc() -> text
Param_Tekisei() -> text
Nkm_24() -> text
Nkm_25() -> text
Nkm_26() -> text
Nkm_27() -> text
```

### WB_DebugPartySetOK_C

`/Game/Level/Debug/DebugParty/WB_DebugPartySetOK.WB_DebugPartySetOK_C`, a kind of `UserWidget`.

```lua
GetText_0() -> text
SetTitle(m_Title: name)
```

### Lv_KamuiWindowTest_C

`/Game/Level/Debug/KamuiWindowTest/Lv_KamuiWindowTest.Lv_KamuiWindowTest_C`, a kind of `LevelScriptActor`.

```lua
OnClosedKamuiWIndow()
SwitchTestCamera(OnKamuiCamera: boolean)
```

### LV_SoftwareKeyboardTest_C

`/Game/Level/Debug/SoftwareKeyboardTest/LV_SoftwareKeyboardTest.LV_SoftwareKeyboardTest_C`, a kind of `LevelScriptActor`.

```lua
private_AfterNameEntry()
ActPadEvt_Utl_Cancel_K2Node_ActionPadEvent_0(Key: Key)
ActPadEvt_Utl_Action_K2Node_ActionPadEvent_1(Key: Key)
GetKeyboardText(MessageLabel: name) -> text
```

### LV_DevilVoiceTest_C

`/Game/Level/Debug/VoiceDebug/LV_DevilVoiceTest.LV_DevilVoiceTest_C`, a kind of `LevelScriptActor`.

```lua
ActPadEvt_Dbg_CursorSkipLarge_K2Node_ActionPadEvent_0(Key: Key)
ActPadEvt_Dbg_CursorSkipLarge_K2Node_ActionPadEvent_1(Key: Key)
ActPadEvt_Dbg_CursorSkip_K2Node_ActionPadEvent_2(Key: Key)
ActPadEvt_Dbg_CursorSkip_K2Node_ActionPadEvent_3(Key: Key)
ActPadEvt_Dbg_MenuLeft_K2Node_ActionPadEvent_4(Key: Key)
ActPadEvt_Dbg_MenuLeft_K2Node_ActionPadEvent_5(Key: Key)
ActPadEvt_Dbg_MenuRight_K2Node_ActionPadEvent_6(Key: Key)
ActPadEvt_Dbg_MenuRight_K2Node_ActionPadEvent_7(Key: Key)
ActPadEvt_Dbg_MenuUp_K2Node_ActionPadEvent_8(Key: Key)
ActPadEvt_Dbg_MenuUp_K2Node_ActionPadEvent_9(Key: Key)
ActPadEvt_Dbg_MenuDown_K2Node_ActionPadEvent_10(Key: Key)
ActPadEvt_Dbg_MenuDown_K2Node_ActionPadEvent_11(Key: Key)
```

### WBP_DevilVoiceTest_C

`/Game/Level/Debug/VoiceDebug/WBP_DevilVoiceTest.WBP_DevilVoiceTest_C`, a kind of `UserWidget`.

```lua
Play()
VoiceType_Dec()
VoiceType_Inc()
DevilId_IncPage()
DevilId_DecPage()
DevilId_DecCursor()
DevilId_IncCursor()
Get_DevilIdCursor_Text() -> text
Get_DevilIdList_Text() -> text
Get_VoiceTypeCursor1_Text() -> text
Get_VoiceTypeCursor2_Text() -> text
PlayVoice()
```

### DebugBtlAITempView

`/Script/Project.DebugBtlAITempView`, a kind of `Object`.

```lua
Sort_Data(IsDown: boolean) -> Data: list of DebugBtlAITempViewData
Sort()
GetValueData_Index(Index: integer) -> list of DebugBtlAITempViewData
GetValueData() -> list of DebugBtlAITempViewData
GetFlagData_Index(Index: integer) -> list of DebugBtlAITempViewData
GetFlagData() -> list of DebugBtlAITempViewData
ClearAllData()
AddValueData(Data: DebugBtlAITempViewData)
AddFlagData(Data: DebugBtlAITempViewData)
```

### DebugFuncBaseObj

`/Script/Project.DebugFuncBaseObj`, a kind of `Object`.

```lua
UpdateAlwaysFunc(itemPathName: name) -> boolean
SetIsFuncAlways(isAlways: boolean)
SetIsDebugMenuKeyLock(isLock: boolean)
ReceiveDestroyed()
IsFuncAlways() -> boolean
IsDebugMenuKeyLock() -> boolean
Initialize() -> boolean
ExecFuncAlways() -> boolean
ExecFunc(itemPathName: name) -> boolean
CheckAddMenu() -> boolean
```

### DebugMenuNameChangeBaseObj

`/Script/Project.DebugMenuNameChangeBaseObj`, a kind of `Object`.

```lua
ReceiveInitialize()
ReceiveDestroyed()
GetDispName(Param: integer) -> text
```

### MapGimmickDebug

`/Script/Project.MapGimmickDebug`, a kind of `Object`.

```lua
UpdateCullDistanceVolumes(Actor: Actor)
GetTrueCMDD(Actor: Actor) -> number
GetLevelPathNames() -> list of string
GetLevelNames() -> list of string
GetAllActor_FromSave() -> list of Actor
CheckEditor() -> boolean
```

### PlayerCheatManager

`/Script/Project.PlayerCheatManager`, a kind of `CheatManager`.

```lua
SlomoUp()
SlomoReset()
SlomoFast()
SlomoDown()
PreloadTestM061()
PlayerWalk() -> boolean
PlayerGhost() -> boolean
PlayerFly() -> boolean
IsDebugFlyMovement() -> boolean
GetDebugGazeEnabled() -> boolean
DebugMenu()
```

### ProjectDebugManager

`/Script/Project.ProjectDebugManager`, a kind of `Object`.

```lua
DebugDrawFlagChange()
```

### UniteLvUpTestObj

`/Script/Project.UniteLvUpTestObj`, a kind of `Object`.

```lua
SetParamMax(abiType: E_ABILITY_TYPE)
ResultLvUp(Exp: integer)
ResetRndNum()
GetNkmData() -> NkmData
CreateResultDevilData(DevilID: integer, Exp: integer)
```
