# Blueprints: UI / Map

What the map draws.

How to call or watch them is under [the game's classes](../classes.md).

### WB_MapSiegeAreaName_C

The name of an area under attack.

`/Game/Blueprints/UI/Map/AreaName/WB_MapSiegeAreaName.WB_MapSiegeAreaName_C`, a kind of `UserWidget`.

```lua
EndAnim()
```

### BPI_MapUICtrl_C

Answered by `BP_MapUICtrl`.

`/Game/Blueprints/UI/Map/BPI_MapUICtrl.BPI_MapUICtrl_C`, a kind of `Interface`.

```lua
GetSavingWidget() -> Widget: WB_Saving_C
BPI_GetCurAreaName() -> AreaName: text
BPI_BeginSiegeAreaNameUI()
BPI_EndSiegeAreaNameUI()
BPI_ShowSiegeAreaNameUI(Text: text)
BPI_AddAreaNameData(AreaNameData: AreaNameData)
BPI_RemoveAreaNameData(AreaNameData: AreaNameData)
BPI_ShowMapUI(Immediate: boolean)
BPI_HideMapUI()
BPI_OpenMinimapMask(MinimapMaskId: integer)
BPI_CreateMapUI()
BPI_ChangeMinimapArea(AreaID: integer)
BPI_ResetFootprint()
BPI_RefreshMinimapMaskOpenFlag()
BPI_StartMinimapFocusAction(WorldLocation: Vector, Time: number, UseCustomZoom: boolean, CustomZoom: number) -> EventTarget: WB_Minimap_C
BPI_StartMinimapFocusActionLocation(StartLocation: Vector, EndLocation: Vector, Time: number, UseCustomZoom: boolean, CustomZoom: number) -> EventTarget: WB_Minimap_C
BPI_EndMinimapFocusAction() -> Dummy: boolean
BPI_ShowMinimap(Immediate: boolean)
BPI_HideMinimap()
BPI_InitMapUI()
BPI_ShowAreaName()
BPI_HideAreaName()
BPI_ChangeMinimapIdBlocking(MapId: integer, AreaId: integer, ChangeType: E_MINIMAP_CHANGE_TYPE)
BPI_GetMapInfoWinCtrl() -> Ctrl: Actor
BPI_GetMapMakkaWinCtrl() -> Ctrl: Actor
BPI_ShowMapCharaPanel(Immediate: boolean)
BPI_HideMapCharaPanel()
BPI_MapUIPrintLog()
BPI_ShowMap3DIcon()
BPI_HideMap3DIcon()
BPI_GetCurAutomapName() -> AreaName: text
BPI_StartMinimapRyuketsu() -> Dummy: boolean
BPI_EndMinimapRyuketsu() -> Dummy: boolean
BPI_ChangeMinimapIdAsync(MapId: integer, AreaId: integer, ChangeType: E_MINIMAP_CHANGE_TYPE)
BPI_IsMinimapIdChanging() -> IsChanging: boolean
BPI_SetMinimapIconSize(Size: number) -> Dummy: boolean
BPI_AutoCheckShowMapCharaPanel(ShowDuration: number) -> dummy: boolean
BPI_SetMinimapHidden() -> dummy: boolean
BPI_SetFogGridOpenRadius(radius: number) -> dummy: boolean
BPI_ShowFogGridTexture(IsShow: boolean) -> dummy: boolean
BPI_ShowMinimapInPause()
BPI_ShowAreaNameWithType(LocationType: E_LOCATION_WINDOW_TYPE)
BPI_ToTopCamera() -> dummy: boolean
BPI_FromTopCamera() -> dummy: boolean
BPI_UpdateTopCameraIcon(CameraLocation: Vector, CameraRotate: Rotator, HeroLocation: Vector, HeroRotate: Rotator) -> dummy: boolean
BPI_ShowTopCameraIcon() -> dummy: boolean
BPI_HideTopCameraIcon() -> dummy: boolean
BPI_StartMinimapFocusTarget(MapId: integer, AreaId: integer, StartLocation: Vector, EndLocation: Vector, Time: number, UseCustomZoom: boolean, CustomZoom: number) -> EventTarget: WB_Minimap_C
BPI_StartMinimapFocusMission(MissionId: integer, IsMessageWindow: boolean) -> EventTarget: WB_Minimap_C
BPI_EndMinimapFocusMission() -> dummy: boolean
BPI_AllMapUpdateRender() -> dummy: boolean
BPI_MinimapOnOffEffectIcon(Icon: E_MINIMAP_POI_ICON) -> dummy: boolean
BPI_MinimapOnOffEffectAll() -> dummy: boolean
BPI_ShowMapMagatsuhiGauge(Immediately: boolean, IsManualGauge: boolean, ManualGauge: integer)
BPI_HideMapMagatsuhiGauge()
BPI_AutoCheckShowMapMagatsuhiGauge(ShowDuration: number, Immediately: boolean, IsManualGauge: boolean, ManualGauge: integer) -> Dummy: boolean
BPI_StartMinimapFocusMissionUI(MissionId: integer) -> EventTarget: WB_Minimap_C
BPI_SetMinimapBGLocationCenter(BGCenter: Vector) -> dummy: boolean
BPI_GetCameraAngle() -> CameraAngle: number
BPI_GetCurAreaNameLabel() -> Label: name
BPI_MinimapOnOffEffectRyuketsu() -> Dummy: boolean
BPI_StartMinimapFocusMissionReport(MissionId: integer) -> EventTarget: WB_Minimap_C
BPI_StartCoasterLineMinimap(MinimapDataId: integer) -> Dummy: boolean
BPI_FinishCoasterLineMinimap() -> Dummy: boolean
```

### BP_MapUICtrl_C

Runs it, and draws it.

`/Game/Blueprints/UI/Map/BP_MapUICtrl.BP_MapUICtrl_C`, a kind of `MapActorCore_C`.

```lua
FindAreaName_TopPrio() -> AreaNameData: AreaNameData
GetAreaName(Label: name) -> Text: text
TickMoveAutoUI(DeltaSeconds: number)
ResetMoveAutoUI()
HideMoveAutoUIMinimap()
HideMoveAutoUICharaPanel()
HideMoveAutoUIOther()
HideMoveAutoUILocation()
ShowMoveAutoUIMinimap()
ShowMoveAutoUICharaPanel(Immediate: boolean)
ShowMoveAutoUIOther()
ShowMoveAutoUILocation()
CheckLocationWindowForbidden() -> Forbidden: boolean
MoveAutoUIIsPlayerStopped() -> Stopped: boolean
DestroyMapCharaPanelNumbers()
ReleaseMinimapTexture()
TickMoveAutoUIForceCharaPanel(DeltaSeconds: number)
MapUIAddToWidgetPrio()
ShowMoveAutoUIMagatsuhi(Immediately: boolean, IsManualGauge: boolean, ManualGauge: integer)
HideMoveAutoUIMagatsuhi()
TickMoveAutoUIForceMagatsuhiGauge(DeltaSeconds: number)
```

### BPI_Map3DIconOwner_C

An icon in the world, over what it belongs to. Answered by `BP_EventAreaActor`.

`/Game/Blueprints/UI/Map/Minimap/BPI_Map3DIconOwner.BPI_Map3DIconOwner_C`, a kind of `Interface`.

```lua
BPI_Map3DIconGetWorldLocation() -> WorldLocation: Vector
BPI_Map3DIconGetShouldBeRendered() -> ShouldBeRendered: boolean, Unknown: boolean
```

### WB_MinimapCoasterLIne_C

The line of a magatsu rail.

`/Game/Blueprints/UI/Map/Minimap/CoasterLine/WB_MinimapCoasterLIne.WB_MinimapCoasterLIne_C`, a kind of `UserWidget`.

```lua
StartCoasterLineAllMode()
FinishCoasterLineAllMode()
StartCoasterLineMinimapMode()
FinishCoasterLineMinimapMode()
SetMiniAlpha(Alpha: number)
SetAllAlpha(Alpha: number)
```

### WB_MapIconHelpList_C

What each icon stands for.

`/Game/Blueprints/UI/Map/Minimap/IconHelp/WB_MapIconHelpList.WB_MapIconHelpList_C`, a kind of `WB_FacilityListBase_C`.

```lua
SetupList(EntryList: list of MinimapIconHelpEntry, selectIndex: integer, bSkipInAnim: boolean) -> EntryList: list of MinimapIconHelpEntry
UpdateUiInfo(ForceReset: boolean)
UiToDataIndex(UiIndex: integer) -> DataIndex: integer
DataToUiIndex(DataIndex: integer) -> UiIndex: integer
ClearList()
PlayAnimListIn()
PlayAnimListOut()
GetSelectData() -> OutEntry: MinimapIconHelpEntry
GetEntryNnum() -> Num: integer
ToggleIconHideSelected()
OnHover(ListIndex: integer)
OnClick(ListIndex: integer)
ToggleIconHideByIndex(DataIndex: integer)
ExecuteActionByIndex(DataIndex: integer)
ExecuteActionSelected()
CreateOnOffEffect(Icon: E_MINIMAP_POI_ICON)
CreateOnOffEffectAll()
IsWheelArea() -> Inside: boolean
DispUp() -> NewSelect: integer
DispDown() -> NewSelect: integer
IsMouseInputEnabled() -> IsEnable: boolean
EnableMouseInput()
DisableMouseInput()
```

### WB_MapIconHelpOne_C

What each icon stands for.

`/Game/Blueprints/UI/Map/Minimap/IconHelp/WB_MapIconHelpOne.WB_MapIconHelpOne_C`, a kind of `UserWidget`.

```lua
GetPOIIcon() -> POIIcon: E_MINIMAP_POI_ICON
UpdateSelectInfo(bInSelect: boolean)
PlayAnimSlotIn()
PlayAnimSlotLoop()
PlayAnimSlotOut()
CheckSelect() -> IsSelect: boolean
SetupItemData(bSelect: boolean, bSkipInAnim: boolean, Entry: MinimapIconHelpEntry, Parent: WB_MapIconHelpList_C, ListIndex: integer)
GetIconUV(POIIcon: E_MINIMAP_POI_ICON) -> OutU: number, OutV: number
SetupIcon(POIIcon: E_MINIMAP_POI_ICON)
UpdateInfo()
ClearInfo()
PlayAnimSlotContinue()
InitAnim()
IsInitialState() -> InitialState: boolean
UpdateIconHide()
GetText() -> Text: text
```

### WB_MapIconHelpWindow_C

What each icon stands for.

`/Game/Blueprints/UI/Map/Minimap/IconHelp/WB_MapIconHelpWindow.WB_MapIconHelpWindow_C`, a kind of `UserWidget`.

```lua
scrollPageDown(IsTrigger: boolean)
scrollPageUp(IsTrigger: boolean)
scrollUp(IsTrigger: boolean)
scrollDown(IsTrigger: boolean)
open(SsPos: SsPlayerWidget)
close()
initScrollBarPosition(SsPos: SsPlayerWidget) -> SsPos: SsPlayerWidget
checkShowScrollBar()
isShowScrollBar() -> boolean
updateScrollBar()
SetHelpMessage()
UpdateTitle(SsPos: SsPlayerWidget) -> SsPos: SsPlayerWidget
UpdateBG(SsPos: SsPlayerWidget) -> SsPos: SsPlayerWidget
ListIn(SsPos: SsPlayerWidget) -> SsPos: SsPlayerWidget
ListOut()
ExecuteActionSelected()
ScollBarScrolledByMouse(Position: number)
BindEvents()
OnListSelectionChanged()
UnbindEvents()
UpdateMouseWheel()
IsMouseWheelArea() -> inside: boolean
EnableMouseInput()
DisableMouseInput()
CheckMouseInputEnabled() -> Enabled: boolean
```

### WB_PopUpIcon_C

A sign over somebody's head.

`/Game/Blueprints/UI/Map/Minimap/PopUpIcon/WB_PopUpIcon.WB_PopUpIcon_C`, a kind of `UserWidget`.

```lua
CreateData()
UpdateImage()
UpdateBuffer()
```

### WB_PopUpSs_C

A sign over somebody's head.

`/Game/Blueprints/UI/Map/Minimap/PopUpIcon/popup_eff/WB_PopUpSs.WB_PopUpSs_C`, a kind of `UserWidget`.

```lua
Start(IconType: E_POP_UP_ICON_TYPE, ListIndex: integer)
Stop()
SetRenderSize(SizeX: number, SizeY: number)
SetMaterialReplacement(MinimapMode: E_MINIMAP_MODE)
SetEntry(Entry: PopUpIconEntry) -> Entry: PopUpIconEntry
Kill()
GetAnimPackName(IconType: E_POP_UP_ICON_TYPE) -> IconType: E_POP_UP_ICON_TYPE, OutName: name
CheckIsStarted() -> IsStarted: boolean
```

### WB_Map3DICon_C

An icon in the world, over what it belongs to.

`/Game/Blueprints/UI/Map/Minimap/WB_Map3DICon.WB_Map3DICon_C`, a kind of `UserWidget`.

```lua
CreateData()
UpdateImage()
UpdateBuffer()
```

### WB_Minimap_C

The map in the corner and the large one, and one icon.

`/Game/Blueprints/UI/Map/Minimap/WB_Minimap.WB_Minimap_C`, a kind of `UserWidget`.

```lua
AnimInTitle()
Evt_FocusAfterMove()
FocusAfterLoad(Texture: MinimapBGTextureEntry)
Evt_MapSelectDecide(Cursor: integer)
Evt_FocusMapAreaStart()
Evt_MapSelectToParent()
Evt_SetTextureAfterLoad(MapId: integer, AreaId: integer, ChangeType: E_MINIMAP_CHANGE_TYPE, TextureEntry: MinimapBGTextureEntry)
Evt_RyuketsuStart()
Evt_FocusActionStart()
Evt_AllToMini()
Evt_AllMapStart()
Evt_LoadMinimapTextureAsync(MapId: integer, AreaId: integer, ChangeType: E_MINIMAP_CHANGE_TYPE)
SetMinimapTexture(MinimapTexture: MinimapBGTextureEntry)
IncrementZoom(InRate: number)
SetMinimapModeCommon(MinimapMode: E_MINIMAP_MODE)
GetMinimapMode() -> MinimapMode: E_MINIMAP_MODE
ProcessInput(DeltaTime: number)
ShowMinimap(Immediate: boolean)
SetAllCenterLocation(CenterLocation: Vector)
WorldToTexCoordOffset(WorldLocation: Vector, Zoom: number, Dimensions: Vector) -> TexCoordOffset: Vector
TexCoordOffsetToWorld(TexCoordOffset: Vector, Zoom: number, Dimensions: Vector) -> WorldLocation: Vector
StartFocusAction(WorldLocation: Vector, Time: number, UseCustomZoom: boolean, CustomZoom: number)
Update Focus Action(DeltaTime: number)
IncFocusStep()
LoadMinimapTextureBlocking(MapId: integer, AreaId: integer) -> BGTexture: MinimapBGTextureEntry
OnChangeShowingId(ChangeType: E_MINIMAP_CHANGE_TYPE)
PrintLog()
GetAllTexcoordToScreenUV() -> TexToScreen: Vector
GetAllTexToScreen(UV: Vector) -> ScreenPosition: Vector
ClampAllTexcoord()
GetAllScreenToTex(Screen: Vector) -> UV: Vector
ClampAllZoom()
UpdateAreaTable()
InitZoom(ChangeType: E_MINIMAP_CHANGE_TYPE)
InitScroll()
SetWidgetPosition()
ProcessInput_All(DeltaTime: number)
ProcessInput_MapSelect()
ProcessInput_AllMode()
EndMapSelect()
ProcessInput_IconHelp() -> bDicsion: boolean, Index: integer, bClose: boolean
EndIconHelp()
UpdateHelpMessage()
EndAllMode()
ShowAllmap()
HideAllmap(HideBG: boolean)
UpdateMaterialParam()
StartRyuketsu()
IsTextureChanging() -> IsChanging: boolean
HideAWindow()
HideMinimap()
EndRyuketsu()
EndFocusAction()
HideMiniOverlay()
ShowMiniOverlay()
UpdateMiniAnim(DeltaTime: number)
StartShowMinimapAnim()
StartHideMinimapAnim()
ProcessInput_MiniMode()
UpdateMapSelectSelection(MapId: integer, AreaId: integer)
SetHidden()
UpdateFogGridTexture()
GetFogGridTexture() -> OutTexture: Texture
InitFogGridTexture()
UpdateByPlayerMovement(DeltaTime: number)
ProcessInput_NextArea()
UpdateButtonHelp()
SaveZoom(ChangeType: E_MINIMAP_CHANGE_TYPE)
UpdateButtonHelpReserve()
ShowMinimapAnimContinue()
StartFocusActionLocation(StartLocation: Vector, EndLocation: Vector, Time: number, UseCustomZoom: boolean, CustomZoom: number)
ShowMinimapImmediate()
ProcessLockInputHold()
CalcCurrentHoldInput() -> HoldFlags: integer
StartHoldInputLock()
ResetHoldInputLock()
UpdateHoldInputLock()
SetFieldDrawOff()
SetFieldDrawOn()
UpdateMinimap(DeltaTime: number)
UpdateAllmap()
UpdateTick(InDeltaTime: number)
ShowMapSelecter()
StartFocusActionMapArea(MapId: integer, AreaId: integer, StartLocation: Vector, EndLocation: Vector, Time: number, UseCustomZoom: boolean, CustomZoom: number, IsCampUI: boolean)
StartFocusMission(MissionId: integer, IsMessageWindow: boolean, IsCampUI: boolean)
EndFocusMission()
CreateOnOffEffectIcon(Icon: E_MINIMAP_POI_ICON)
CreateOnOffEffectAll()
ApplyMiniAnimToOverlay()
SetMinimapAnimHidden()
PlayAnimAllInImageOnly()
SetFocusStep(Step: integer)
SetBGLocationCenter(LocationOffset: Vector)
MouseCheck_SortWindow(MouseEventType: E_SORTWINDOW_MOUSE_EVENT_TYPE, InSelectLstIdx: integer, InSelectSlotIdx: integer, InListScrollOffset: integer)
GetCameraAngle() -> CameraAngle: number
SetTopCameraMode(TopCameraMode: boolean)
CheckUseAlternateMapAreaId(MapId: integer, AreaId: integer) -> UseAlternate: boolean
GetAlternateMapAreaId(MapId: integer, AreaId: integer) -> AlternateExist: boolean, OutMapId: integer, OutAreaId: integer
CreateOnOffEffectRyuketsu()
ShowMinimapButtonHelp()
UpdateButtonHelpActiveColor()
StartFocusMissionReport(MissionId: integer, IsMessageWindow: boolean, IsCampUI: boolean)
ProcessInput_CoasterLine() -> bDicsion: boolean, Index: integer, bClose: boolean
StartCoasterLineAllMode()
FinishCoasterLineAllMode()
GetCoasterLineAllMode() -> CoasterLineMode: boolean
StartCoasterLineMinimap(MinimapDataId: integer)
FinishCoasterLineMinimap()
ProcessInputReset()
CanUseCoasterLineAllMode() -> CanUse: boolean
ProcessInput_Landmark()
StartLandmarkMode()
EndLandmarkMode()
UpdateLandmarkAnimation()
ShowMinimapButtonHelp_Normal()
ShowMinimapButtonHelp_Landmark()
IsSlowMoveInput() -> SlowMove: boolean
ProcessInput_AllZoomScroll(InDeltaTime: number)
UpdateMouseDrag()
GetMousePosition() -> MousePosition: Vector2D, Success: boolean
StartMouseDrag()
FinishMouseDrag()
```

### WB_MinimapPointOfInterest_C

The map in the corner and the large one, and one icon.

`/Game/Blueprints/UI/Map/Minimap/WB_MinimapPointofInterest.WB_MinimapPointOfInterest_C`, a kind of `UserWidget`.

```lua
Update(Mode: E_MINIMAP_MODE, Dimensions: Vector, CanvasSize: Vector, CanvasLocation: Vector, CenterLocation: Vector, Zoom: number, CameraAngle: number)
InitPlayer()
UpdatePlayer(InMinimapMode: E_MINIMAP_MODE, Dimensions: Vector, CanvasSize: Vector, Zoom: number, CanvasLocation: Vector, CenterLocation: Vector, InCameraAngle: number)
InitFootprint()
UpdateFootprintImage(Image: Image, Entry: MinimapFootprintEntry) -> Image: Image
InitImage()
UpdateFootprint()
SetIconSize(Size: number)
SetAlpha(InAlpha: number)
ShouldRotateMinimap(MinimapMode: E_MINIMAP_MODE) -> RotateMinimap: boolean
GetCameraAngle() -> Angle: number
```

### WB_MinimapRadar_C

The part that shows demons.

`/Game/Blueprints/UI/Map/Minimap/WB_MinimapRadar.WB_MinimapRadar_C`, a kind of `UserWidget`.

```lua
CreateData()
SetMinimapMode(MinimapMode: E_MINIMAP_MODE)
UpdateEntries(MinimapMode: E_MINIMAP_MODE)
Hide()
```

### WB_TopCameraIcon_C

An icon in the view from above.

`/Game/Blueprints/UI/Map/Minimap/WB_TopCameraIcon.WB_TopCameraIcon_C`, a kind of `UserWidget`.

```lua
CreateData()
UpdateImage()
UpdateBuffer(CameraLocation: Vector, CameraRotate: Rotator, HeroLocation: Vector, HeroRotate: Rotator)
InitPlayer()
UpdatePlayer()
RequestImage() -> Image: Image
UpdatePlayerImage()
```

### WB_MinimapOnOffList_C

Showing and hiding kinds of icons.

`/Game/Blueprints/UI/Map/Minimap/radar/WB_MinimapOnOffList.WB_MinimapOnOffList_C`, a kind of `UserWidget`.

```lua
CreateData()
Hide()
CreateOnOffEffectIcon(Icon: E_MINIMAP_POI_ICON)
RingBufferRequest() -> Index: integer
CreateOnOffEffectAll()
CreateOnOffEffectRyuketsu()
```

### WB_MinimapOnOffEffect_C

Showing and hiding kinds of icons.

`/Game/Blueprints/UI/Map/Minimap/radar/map_radar/WB_MinimapOnOffEffect.WB_MinimapOnOffEffect_C`, a kind of `UserWidget`.

```lua
StartAnim()
```

### WB_Ryuketsu_C

The menu of a Leyline Fount, its first use, and its way to travel.

`/Game/Blueprints/UI/Map/Ryuketsu/WB_Ryuketsu.WB_Ryuketsu_C`, a kind of `WB_RyuketsuBase_C`.

```lua
OnSsEndPlay_(AnimPackName: name, AnimationName: name, AnimPackIndex: integer, AnimationIndex: integer)
SpawnMsgWindow()
TopMenu_Text()
_SsEndPlay(AnimPackName: name, AnimationName: name, AnimPackIndex: integer, AnimationIndex: integer)
ChangeTopMenu()
Tick_TopMenu()
ChangeGarden()
ChangeIconView()
Tick_Garden()
Move_Middle()
Move_Large()
FT_MouseInputEvent(MouseEventType: E_SORTWINDOW_MOUSE_EVENT_TYPE, SelectListIdx: integer, SelectSlotIdx: integer, ListScrollOffset: integer)
BlackCurtainEnd_ForGarden(AnimPackName: name, AnimationName: name, AnimPackIndex: integer, AnimationIndex: integer)
FT_BindMouseInputEvent()
Decide_Middle()
Decide_Large()
WarpEnd_ForGarden(Actor: Actor, EndPlayReason: EEndPlayReason)
StartBlack(prio: E_WIDGET_PRIO, Exec: boolean)
EndBlack(Exec: boolean)
Evt_HideEnd()
ChangeCure()
Tick_Cure()
ChangeAreaName(Text: text)
EvtDis_ReadyEnd_()
OnDestroyed_(DestroyedActor: Actor)
Evt_FadeOutEnd_Enter()
Evt_FadeOutEnd_Exit()
Change_Shop()
CallShopEnd(DestroyedActor: Actor)
SsEndPlay_Shop(AnimPackName: name, AnimationName: name, AnimPackIndex: integer, AnimationIndex: integer)
DeleteRyuketsuRadar()
ChangeRyuketsuRadar(RyuketsuID: integer)
Tick_LoadingAllMap()
CloseAllMap()
ChangeAllMap(MapID: integer, AreaID: integer)
OpenAllMap(MapID: integer, AreaID: integer)
OnEndPlay_イベント_0(Actor: Actor, EndPlayReason: EEndPlayReason)
ChangeSave()
Tick_Save()
ChangeFastTravel()
Warp(ID: integer)
Tick_FastTravel()
OnEndPlay_イベント_1(Actor: Actor, EndPlayReason: EEndPlayReason)
SsEndPlay_Jakyo(AnimPackName: name, AnimationName: name, AnimPackIndex: integer, AnimationIndex: integer)
Evt_UniteEnd(DestroyedActor: Actor)
Evt_CampRestart()
ChangeJakyo()
resetFadeOut()
UpdateTopMenu()
InitWarplList()
GetWarpName(label: name) -> text
DecideRyuketsuName()
InitWarpMidListUI(List: list of RyuketsuFastM_ST) -> List: list of RyuketsuFastM_ST
InitWarpLargeListUI()
MakeTopMenu()
GetCurrentCursorRyuketsu() -> MapID: integer, AreaID: integer, MinimapAreaID: integer, RyuketsuID: integer, Text: text
ConvertAreaID_MapToMinimap(MapID: integer, AreaID: integer) -> Out_AreaID: integer
GetCursorRyuketsu(Cursor: integer) -> MapID: integer, AreaID: integer, MinimapAreaID: integer, RyuketsuID: integer, Text: text
CalcRyuketsuListSelect()
GetAccessRyuketsuIndex() -> Index: integer
GetWarpPointPos() -> Location: Vector, Rotation: Rotator
CalcFirstKeyLoct()
PadCheck_FTSlotCursor() -> MovedCursor: boolean
CheckMouseWheel_ForFT() -> Up: boolean, Down: boolean
UpdateRyuketsuWarpBtnHelp()
```

### WB_RyuketsuBase_C

The menu of a Leyline Fount, its first use, and its way to travel.

`/Game/Blueprints/UI/Map/Ryuketsu/WB_RyuketsuBase.WB_RyuketsuBase_C`, a kind of `UserWidget`.

```lua
TickFromComp(DeltaSec: number)
```

### WB_RyuketsuFirst_C

The menu of a Leyline Fount, its first use, and its way to travel.

`/Game/Blueprints/UI/Map/Ryuketsu/WB_RyuketsuFirst.WB_RyuketsuFirst_C`, a kind of `UserWidget`.

```lua
Evt_EndAnim()
```

### WB_Ryuketsu_Black_C

The menu of a Leyline Fount, its first use, and its way to travel.

`/Game/Blueprints/UI/Map/Ryuketsu/WB_Ryuketsu_Black.WB_Ryuketsu_Black_C`, a kind of `UserWidget`.

```lua
StartExec()
AnimIn()
_EndAnimOut(AnimPackName: name, AnimationName: name, AnimPackIndex: integer, AnimationIndex: integer)
AnimOut()
_EndAnimIn(AnimPackName: name, AnimationName: name, AnimPackIndex: integer, AnimationIndex: integer)
```

### WB_Ryuketsu_FT_C

The menu of a Leyline Fount, its first use, and its way to travel.

`/Game/Blueprints/UI/Map/Ryuketsu/WB_Ryuketsu_FT.WB_Ryuketsu_FT_C`, a kind of `UserWidget`.

```lua
HideTitle()
ShowTitle()
TitleSlideOut()
_OnSSEndPlay2(AnimPackName: name, AnimationName: name, AnimPackIndex: integer, AnimationIndex: integer)
TitleSlideIn()
_SSEndPlay(AnimPackName: name, AnimationName: name, AnimPackIndex: integer, AnimationIndex: integer)
CheckAnimFinish() -> Finish: boolean
```

### WB_TokyoMapUI_C

The large map of Tokyo: its icons and the names of its places.

`/Game/Blueprints/UI/Map/Tokyo/WB_TokyoMapUI.WB_TokyoMapUI_C`, a kind of `WB_TokyoMapUIBase_C`.

```lua
GetPosTop_FromPlaceList(List: list of TokyoMap_UIInfo) -> List: list of TokyoMap_UIInfo, PlaceData: TokyoMap_UIInfo, Index: integer
Update2DUIPos()
CreatePlaceActors()
OverlapChangePlace(Name: text)
CreateMapPlaceList()
CreateMapPlaceUI()
CreateTargetList()
UpdateTargetIcon()
DeleteMapPlaceUI()
ShowMapPlaceUI()
Update2DUIPos_Event()
ShowButtonHelp(SkipAnimation: boolean)
```

### WB_TokyoMapUIBase_C

The large map of Tokyo: its icons and the names of its places.

`/Game/Blueprints/UI/Map/Tokyo/WB_TokyoMapUIBase.WB_TokyoMapUIBase_C`, a kind of `UserWidget`.

```lua
StartView(first: boolean) -> NewParam: boolean
EndView() -> NewParam: boolean
ShowAllPlace()
ShowAllTarget()
Create()
ShowPlaceNameByDataId(DataId: integer) -> NoUse: boolean
HidePlaceNameByDataId(DataId: integer) -> NoUse: boolean
PlaceNameShow()
PlaceNameHide()
```

### WB_TokyoMap_Icon_C

The large map of Tokyo: its icons and the names of its places.

`/Game/Blueprints/UI/Map/Tokyo/WB_TokyoMap_Icon.WB_TokyoMap_Icon_C`, a kind of `UserWidget`.

```lua
SetTalkIcon()
SetTalkOffIcon()
UpdatePosition()
SetInactiveFlag(InactiveFlagName: name)
Update()
GetPriority() -> Priority: integer
SetIconType(IconType: E_TOKYO_ICON_TYPE)
SetMissionId(MissionId: integer)
UpdateIcon()
```

### WB_TokyoMap_PlaceWindow_C

The large map of Tokyo: its icons and the names of its places.

`/Game/Blueprints/UI/Map/Tokyo/WB_TokyoMap_PlaceWindow.WB_TokyoMap_PlaceWindow_C`, a kind of `UserWidget`.

```lua
SetPlaceName(PlaceName: text)
GetActorIndex() -> ActorIndex: integer
ShowTargetIcon(IsShow: boolean)
HidePlaceName()
ShowPlaceName()
UpdateVisibility()
HideManual()
ShowManual()
```

### WB_TokyoMap_PlaceWindow_00_C

The large map of Tokyo: its icons and the names of its places.

`/Game/Blueprints/UI/Map/Tokyo/WB_TokyoMap_PlaceWindow_00.WB_TokyoMap_PlaceWindow_00_C`, a kind of `UserWidget`.

```lua
SetPlaceName(InText: text) -> CanvasSize: number
ShowTarget(IsShow: boolean)
```

### WB_MapUI_C

Runs it, and draws it.

`/Game/Blueprints/UI/Map/WB_MapUI.WB_MapUI_C`, a kind of `UserWidget`.

```lua
Show()
ShowMinimap(Immediate: boolean)
Init()
HideMinimap()
Show3DIcon()
Hide3DIcon()
ProcessInput_Minimap()
UpdateDebugFogGridTexture()
TickMinimap(InDeltaTime: number)
UpdateTopCamera(CameraLocation: Vector, CameraRotate: Rotator, HeroLocation: Vector, HeroRotate: Rotator)
SetTopCameraMode(IsTopCamera: boolean)
IsMinimapFocusAction() -> FocusAction: boolean
```
