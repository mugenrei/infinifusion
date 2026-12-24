# Options

`smtvv.system_data`, the game's `BPL_SystemData`.

What the player chose in the options, and a few things that belong to the save as a whole. A setter only writes the choice down; `RefrectOptionSettingsInMainGame` makes the game follow the ones it does not look up by itself.

| Function | What it does |
| --- | --- |
| [`ApplySystemDefaultValue`](#applysystemdefaultvalue) | Sets all options to what they are at first. |
| [`ClearDLCAnnoucedFlag`](#cleardlcannoucedflag) | A help for the makers; it does nothing in the retail game. |
| [`DebugOverrideMouseInputScale`](#debugoverridemouseinputscale) | A help for the makers; it does nothing in the retail game. |
| [`GetAmbientOcclusionType`](#getambientocclusiontype) | Tells whether ambient occlusion is on. |
| [`GetAntialiasingType`](#getantialiasingtype) | Tells whether anti-aliasing is on. |
| [`GetAutoBattleActionType`](#getautobattleactiontype) | Tells the option "Type of Auto-Battle": skills, plain attacks or ask. |
| [`GetAutoBattleType`](#getautobattletype) | Tells the option "Auto-Battle Confirmation". |
| [`GetBattleCursorPositionType`](#getbattlecursorpositiontype) | Tells the option "Battle Cursor Memory". |
| [`GetBattleItemSortType`](#getbattleitemsorttype) | Tells the option "Battle Item Sorting". |
| [`GetBattleTempo`](#getbattletempo) | Tells how much faster than usual the battle runs right now, 0 to 10. |
| [`GetBGMVolume`](#getbgmvolume) | Tells the volume of the music. |
| [`GetBrightness`](#getbrightness) | Tells the brightness of the map. |
| [`GetButtonIconType`](#getbuttonicontype) | Tells the option "Button Icon Settings". |
| [`GetCameraAutoCentering`](#getcameraautocentering) | Tells whether the camera goes back behind the player by itself: 1 or 0. |
| [`GetCameraCtrlSpeed`](#getcameractrlspeed) | Tells the option "Camera Speed": 0 (very slow) to 5 (fastest), 2 is standard. |
| [`GetCameraReverseLR`](#getcamerareverselr) | Tells whether the camera turns the other way left and right: 1 or 0. |
| [`GetCameraReverseUD`](#getcamerareverseud) | Tells whether the camera turns the other way up and down: 1 or 0. |
| [`GetCameraSpeed`](#getcameraspeed) | Tells how fast the camera turns, 1 for the usual speed. |
| [`GetCametaInputLR`](#getcametainputlr) | Tells the option "Horizontal Camera Controls". |
| [`GetControllerVibration`](#getcontrollervibration) | Tells whether the controller shakes: 1 or 0. |
| [`GetDecideControlType`](#getdecidecontroltype) | Tells the option "Confirm Action Settings": which button confirms. |
| [`GetDifficulty`](#getdifficulty) | Tells the difficulty of the game: Safety (`EASY`), Casual (`NORMAL`), Normal (`HARD`) or Hard (`VERYHARD`). |
| [`GetDisplayBrightness`](#getdisplaybrightness) | Tells the brightness of the whole picture. |
| [`GetDisplaySelection`](#getdisplayselection) | Tells which monitor the game is on, from 0. |
| [`GetEnvVolume`](#getenvvolume) | Tells the volume of the surroundings. |
| [`GetEstomaConfirm`](#getestomaconfirm) | Tells the option "Estoma Field Confirmation". |
| [`GetExperienceTricks`](#getexperiencetricks) | Tells the option "Mitama Appearance (EXP)": how often Kushi and Ara Mitama appear. |
| [`GetFieldPushLStickType`](#getfieldpushlsticktype) | Tells what pushing the left stick does on the map. |
| [`GetFieldPushRStickType`](#getfieldpushrsticktype) | Tells what pushing the right stick does on the map. |
| [`GetFontSizeOffset`](#getfontsizeoffset) | Tells how much larger the texts of the messages are than usual. |
| [`GetFOVType`](#getfovtype) | Tells the option "Camera Angle": narrow, standard or wide. |
| [`GetFrameRateType`](#getframeratetype) | Tells the option for the frame rate. |
| [`GetL10NName`](#getl10nname) | Tells the language of the game's texts, such as "en". |
| [`GetLastSelectSlotIndex`](#getlastselectslotindex) | Tells which slot of the save window was used last. |
| [`GetLoadGamePause`](#getloadgamepause) | Tells the option "Pause When Resuming Game". |
| [`GetLuciferDefeated`](#getluciferdefeated) | Tells whether the player ever beat Lucifer, in any save. |
| [`GetMakkaTricks`](#getmakkatricks) | Tells the option "Mitama Appearance (Macca)": how often Saki Mitama appear. |
| [`GetMasterVolume`](#getmastervolume) | Tells the volume of everything. |
| [`GetMessageAutoMaintain`](#getmessageautomaintain) | Tells the option that keeps Auto-Advance on after an event. |
| [`GetMessageSpeedType`](#getmessagespeedtype) | Tells the option "Message Speed": Slow (`STANDARD`), Normal (`FAST`), Fast (`SWIFT`) or Instant (`IMMEDIATE`). |
| [`GetMotionBlurType`](#getmotionblurtype) | Tells whether motion blur is on. |
| [`GetMouseSensitivity`](#getmousesensitivity) | Tells the option "Mouse Sensitivity", 0 to 10. |
| [`GetMoveDisplayMinimap`](#getmovedisplayminimap) | Tells the option "Minimap Display": shown, hidden or hidden while moving. |
| [`GetMoveDisplayOther`](#getmovedisplayother) | Tells the option "Help Text Display": shown, hidden or hidden while moving. |
| [`GetMoveDisplayPanel`](#getmovedisplaypanel) | Tells the option "Party Panels Display in the Field": shown, hidden or hidden while moving. |
| [`GetMoveMagatsuhiGauge`](#getmovemagatsuhigauge) | Tells the option "Magatsuhi Gauge Display": shown, hidden or hidden while moving. |
| [`GetMovieSubtitleType`](#getmoviesubtitletype) | Tells the option "Subtitle Display". |
| [`GetMoviewSkipType`](#getmoviewskiptype) | Tells the option "Skip Event Settings": which button skips movies. |
| [`GetNearbyObjectVisibility`](#getnearbyobjectvisibility) | Tells the option "Obstacle Opacity": whether things in front of the camera become transparent. |
| [`GetResolution`](#getresolution) | Tells the resolution the player chose for a kind of screen. |
| [`GetRotateMiniMapType`](#getrotateminimaptype) | Tells the option "Minimap Rotation". |
| [`GetScreenMode`](#getscreenmode) | Tells whether the game fills the screen, has a window or a window without a border. |
| [`GetSEVolume`](#getsevolume) | Tells the volume of the sound effects. |
| [`GetSkillDisplayPanelType`](#getskilldisplaypaneltype) | Tells the option "Party Panels Display During Skills". |
| [`GetSkillShorteningType`](#getskillshorteningtype) | Tells how skills are skipped, the way an older version of the game had it. |
| [`GetSkillSpeedAuto`](#getskillspeedauto) | Tells the option "Skill Animation Speed (Auto-Battle)". |
| [`GetSkillSpeedDecide`](#getskillspeeddecide) | Tells how fast a skill plays while the Confirm button is pressed. |
| [`GetSkillSpeedNormal`](#getskillspeednormal) | Tells the option "Skill Animation Speed (Normal)". |
| [`GetSkippingSkillDirection`](#getskippingskilldirection) | Tells the option "Skip Skill Animations Using Confirm". |
| [`GetStickSensitivity`](#getsticksensitivity) | Tells the option for how strongly the sticks work, 0 to 10. |
| [`GetStrictTricks`](#getstricttricks) | Tells the option "Mitama Appearance (Glory)": how often Nigi Mitama appear. |
| [`GetVoiceLanguage`](#getvoicelanguage) | Tells the language of the voices, by its number in `E_OPTION_CONTENT_LANGUAGE_TYPE`: 0 for Japanese, 1 for English. |
| [`GetVoiceVolume`](#getvoicevolume) | Tells the volume of the voices. |
| [`GetVSyncType`](#getvsynctype) | Tells whether V-Sync is on. |
| [`GetWeakAutoBattle`](#getweakautobattle) | Tells the option "Type of Auto-Battle" the way an older version of the game had it. |
| [`IsAnnoucedDLC`](#isannouceddlc) | Tells whether an add-on was already announced to the player. |
| [`OverrideOptionSettingByDisableDLC`](#overrideoptionsettingbydisabledlc) | Changes the options back when an add-on is gone. |
| [`OverrideOptionSettingByEnableDLC`](#overrideoptionsettingbyenabledlc) | Changes the options an add-on changes when it is new. |
| [`RecordDLCAnnounced`](#recorddlcannounced) | Notes that all installed add-ons were announced. |
| [`RefrectOptionSettingsInMainGame`](#refrectoptionsettingsinmaingame) | Makes the running game follow the options, as the options window does when it closes. |
| [`RefrectWindowsOptionSettingsInMainGame`](#refrectwindowsoptionsettingsinmaingame) | Makes the running game follow the options only Windows has: resolution, screen, V-Sync, frame rate. |
| [`SetAmbientOcclusionShowFlagInGame`](#setambientocclusionshowflagingame) | Turns ambient occlusion off for a scene or back to what the player chose. |
| [`SetAntiAliasingShowFlagInGame`](#setantialiasingshowflagingame) | Turns anti-aliasing off for a scene or back to what the player chose. |
| [`SetAutoBattleType`](#setautobattletype) | Chooses the option "Auto-Battle Confirmation". |
| [`SetBattleCursorPositionType`](#setbattlecursorpositiontype) | Chooses the option "Battle Cursor Memory". |
| [`SetBattleTempo`](#setbattletempo) | Sets how much faster than usual the battle runs. |
| [`SetBGMVolume`](#setbgmvolume) | Chooses the volume of the music. |
| [`SetCameraAutoCentering`](#setcameraautocentering) | Chooses whether the camera goes back behind the player by itself. |
| [`SetCameraCtrlSpeed`](#setcameractrlspeed) | Chooses the option "Camera Speed" and the speed that belongs to it. |
| [`SetCameraReverseLR`](#setcamerareverselr) | Chooses whether the camera turns the other way left and right. |
| [`SetCameraReverseUD`](#setcamerareverseud) | Chooses whether the camera turns the other way up and down. |
| [`SetCameraSpeed`](#setcameraspeed) | Chooses how fast the camera turns. |
| [`SetCametaInputLR`](#setcametainputlr) | Chooses the option "Horizontal Camera Controls". |
| [`SetControllerVibration`](#setcontrollervibration) | Chooses whether the controller shakes. |
| [`SetDifficulty`](#setdifficulty) | Changes the difficulty of the game at once. |
| [`SetEnvVolume`](#setenvvolume) | Chooses the volume of the surroundings. |
| [`setExperienceTricks`](#setexperiencetricks) | Chooses the option "Mitama Appearance (EXP)". |
| [`SetFontSizeOffset`](#setfontsizeoffset) | Chooses how much larger the texts of the messages are than usual. |
| [`setLastSelectSlotIndex`](#setlastselectslotindex) | Notes which slot of the save window was used last. |
| [`SetLuciferDefeated`](#setluciferdefeated) | Notes whether the player ever beat Lucifer. |
| [`setMakkaTricks`](#setmakkatricks) | Chooses the option "Mitama Appearance (Macca)". |
| [`SetMasterVolume`](#setmastervolume) | Chooses the volume of everything. |
| [`setMessageSpeedType`](#setmessagespeedtype) | Chooses the option "Message Speed". |
| [`SetMotionBlurShowFlagInGame`](#setmotionblurshowflagingame) | Turns motion blur off for a scene or back to what the player chose. |
| [`setMoveDisplayMinimap`](#setmovedisplayminimap) | Chooses the option "Minimap Display". |
| [`setMoveDisplayOther`](#setmovedisplayother) | Chooses the option "Help Text Display". |
| [`setMoveDisplayPanel`](#setmovedisplaypanel) | Chooses the option "Party Panels Display in the Field". |
| [`SetSEVolume`](#setsevolume) | Chooses the volume of the sound effects. |
| [`SetSkillDisplayPanelType`](#setskilldisplaypaneltype) | Chooses the option "Party Panels Display During Skills". |
| [`SetSkillShorteningType`](#setskillshorteningtype) | Chooses how skills are skipped, the way an older version of the game had it. |
| [`setStrictTricks`](#setstricttricks) | Chooses the option "Mitama Appearance (Glory)". |
| [`SetVoiceLanguage`](#setvoicelanguage) | Chooses the language of the voices. |
| [`SetVoiceVolume`](#setvoicevolume) | Chooses the volume of the voices. |

### ApplySystemDefaultValue

Sets all options to what they are at first.

```lua
smtvv.system_data.ApplySystemDefaultValue()
```

**Called by** 1 function of the game's Blueprints, in `BP_BootCtrl`.

*From the game's own Blueprints that use it.*

### ClearDLCAnnoucedFlag

A help for the makers; it does nothing in the retail game.

```lua
smtvv.system_data.ClearDLCAnnoucedFlag()
```

**Called by** 1 function of the game's Blueprints, in `BP_DebugSysSaveLoad`.

*Read in its code. From the game's own Blueprints that use it.*

### DebugOverrideMouseInputScale

A help for the makers; it does nothing in the retail game.

```lua
smtvv.system_data.DebugOverrideMouseInputScale(Settings: number)
```

| Takes | Type | |
| --- | --- | --- |
| `Settings` | number |  |

**Called by** no Blueprint of the game.

*Read in its code.*

### GetAmbientOcclusionType

Tells whether ambient occlusion is on.

```lua
smtvv.system_data.GetAmbientOcclusionType() -> E_OPTION_COMMON_SELECT_TYPE
```

**Gives** [E_OPTION_COMMON_SELECT_TYPE](enums.md#e_option_common_select_type)

In the game: `GetAmbientOcclusionType()` gave `"E_OPTION_COMMON_SELECT_TYPE_DO"` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetAntialiasingType

Tells whether anti-aliasing is on.

```lua
smtvv.system_data.GetAntialiasingType() -> E_OPTION_COMMON_SELECT_TYPE
```

**Gives** [E_OPTION_COMMON_SELECT_TYPE](enums.md#e_option_common_select_type)

In the game: `GetAntialiasingType()` gave `"E_OPTION_COMMON_SELECT_TYPE_DO"` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetAutoBattleActionType

Tells the option "Type of Auto-Battle": skills, plain attacks or ask.

```lua
smtvv.system_data.GetAutoBattleActionType() -> E_OPTION_CONTENT_BATTLE_ACTION_TYPE
```

**Gives** [E_OPTION_CONTENT_BATTLE_ACTION_TYPE](enums.md#e_option_content_battle_action_type)

In the game: `GetAutoBattleActionType()` gave `"E_OPTION_CONTENT_BATTLE_ACTION_TYPE_SELECT_AT_START"` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BattleCommand`.

*Read in its code. From the game's own Blueprints that use it. From the texts the game shows. Seen in the running game.*

### GetAutoBattleType

Tells the option "Auto-Battle Confirmation".

```lua
smtvv.system_data.GetAutoBattleType() -> E_OPTION_COMMON_SELECT_TYPE
```

**Gives** [E_OPTION_COMMON_SELECT_TYPE](enums.md#e_option_common_select_type)

In the game: `GetAutoBattleType()` gave `"E_OPTION_COMMON_SELECT_TYPE_DO"` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BattleCommand`.

*Read in its code. From the game's own Blueprints that use it. From the texts the game shows. Seen in the running game.*

### GetBattleCursorPositionType

Tells the option "Battle Cursor Memory".

```lua
smtvv.system_data.GetBattleCursorPositionType() -> E_OPTION_COMMON_SELECT_TYPE
```

**Gives** [E_OPTION_COMMON_SELECT_TYPE](enums.md#e_option_common_select_type)

In the game: `GetBattleCursorPositionType()` gave `"E_OPTION_COMMON_SELECT_TYPE_DONOT"` on the map and in a battle

**Called by** 6 functions of the game's Blueprints, in `BattleCommand`.

*From the game's own Blueprints that use it. From the texts the game shows. Seen in the running game.*

### GetBattleItemSortType

Tells the option "Battle Item Sorting".

```lua
smtvv.system_data.GetBattleItemSortType() -> E_OPTION_CONTENT_ITEM_PRIORITIZE_TYPE
```

**Gives** [E_OPTION_CONTENT_ITEM_PRIORITIZE_TYPE](enums.md#e_option_content_item_prioritize_type)

In the game: `GetBattleItemSortType()` gave `"E_OPTION_CONTENT_ITEM_PRIORITIZE_TYPE_HEAL"` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `BattleCommand`.

*Read in its code. From the game's own Blueprints that use it. From the texts the game shows. Seen in the running game.*

### GetBattleTempo

Tells how much faster than usual the battle runs right now, 0 to 10.

```lua
smtvv.system_data.GetBattleTempo() -> integer
```

**Gives** integer

In the game: `GetBattleTempo()` gave `0` on the map and in a battle

**Called by** 8 functions of the game's Blueprints, among them `BattleSkillActionBase`, `BattleAutoBattleCtrl`, `BattleCamera`, `BattleCharAction`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetBGMVolume

Tells the volume of the music.

```lua
smtvv.system_data.GetBGMVolume() -> number
```

**Gives** 0 to 1

In the game: `GetBGMVolume()` gave `0.1` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `WB_Option_GamePlay`, `Lv_LevelBoot`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetBrightness

Tells the brightness of the map.

```lua
smtvv.system_data.GetBrightness() -> integer
```

**Gives** integer

In the game: `GetBrightness()` gave `5` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BPC_OptionFieldBrightnessCtrl`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetButtonIconType

Tells the option "Button Icon Settings".

```lua
smtvv.system_data.GetButtonIconType() -> E_OPTION_CONTENT_BUTTON_ICON_TYPE
```

**Gives** [E_OPTION_CONTENT_BUTTON_ICON_TYPE](enums.md#e_option_content_button_icon_type)

In the game: `GetButtonIconType()` gave `"E_OPTION_CONTENT_BUTTON_ICON_TYPE_DEFAULT"` on the map and in a battle

**Called by** 4 functions of the game's Blueprints, in `WB_BtnIcon2`, `WB_CommonHelpWindow`, `BP_TutorialWindowCtrl2`.

*From the game's own Blueprints that use it. From the texts the game shows. Seen in the running game.*

### GetCameraAutoCentering

Tells whether the camera goes back behind the player by itself: 1 or 0.

```lua
smtvv.system_data.GetCameraAutoCentering() -> integer
```

**Gives** integer

In the game: `GetCameraAutoCentering()` gave `1` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `WB_Option_GamePlay`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetCameraCtrlSpeed

Tells the option "Camera Speed": 0 (very slow) to 5 (fastest), 2 is standard.

```lua
smtvv.system_data.GetCameraCtrlSpeed() -> integer
```

**Gives** integer

In the game: `GetCameraCtrlSpeed()` gave `2` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. From the texts the game shows. Seen in the running game.*

### GetCameraReverseLR

Tells whether the camera turns the other way left and right: 1 or 0.

```lua
smtvv.system_data.GetCameraReverseLR() -> integer
```

**Gives** integer

In the game: `GetCameraReverseLR()` gave `0` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `WB_Option_GamePlay`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetCameraReverseUD

Tells whether the camera turns the other way up and down: 1 or 0.

```lua
smtvv.system_data.GetCameraReverseUD() -> integer
```

**Gives** integer

In the game: `GetCameraReverseUD()` gave `0` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `WB_Option_GamePlay`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetCameraSpeed

Tells how fast the camera turns, 1 for the usual speed.

```lua
smtvv.system_data.GetCameraSpeed() -> number
```

**Gives** number

In the game: `GetCameraSpeed()` gave `1` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `WB_Option_GamePlay`.

**See** [`GetCameraCtrlSpeed`](#getcameractrlspeed)

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetCametaInputLR

Tells the option "Horizontal Camera Controls".

```lua
smtvv.system_data.GetCametaInputLR() -> integer
```

**Gives** integer

In the game: `GetCametaInputLR()` gave `0` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. From the texts the game shows. Seen in the running game.*

### GetControllerVibration

Tells whether the controller shakes: 1 or 0.

```lua
smtvv.system_data.GetControllerVibration() -> integer
```

**Gives** integer

In the game: `GetControllerVibration()` gave `1` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `WB_Option_GamePlay`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetDecideControlType

Tells the option "Confirm Action Settings": which button confirms.

```lua
smtvv.system_data.GetDecideControlType() -> E_OPTION_CONTENT_CONTROL_TYPE
```

**Gives** [E_OPTION_CONTENT_CONTROL_TYPE](enums.md#e_option_content_control_type)

In the game: `GetDecideControlType()` gave `"E_OPTION_CONTENT_CONTROL_TYPE_A"` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. From the texts the game shows. Seen in the running game.*

### GetDifficulty

Tells the difficulty of the game: Safety (`EASY`), Casual (`NORMAL`), Normal (`HARD`) or Hard (`VERYHARD`).

```lua
smtvv.system_data.GetDifficulty() -> E_GAME_DIFFICULTY
```

**Gives** such as `"E_GAME_HARD"`, which players know as Normal

> [!WARNING]
> The makers' words are one step off the ones the player reads.

In the game: `GetDifficulty()` gave `"E_GAME_VERYHARD"` on the map and in a battle

**Called by** 7 functions of the game's Blueprints, among them `BattleAICommand`, `BPL_BattleDebug`, `MM_M030_AddVirtualTrainer`, `MM_M107_EM1825_Direct`.

*Read in its code. From the game's own Blueprints that use it. From the texts the game shows. Seen in the running game.*

### GetDisplayBrightness

Tells the brightness of the whole picture.

```lua
smtvv.system_data.GetDisplayBrightness() -> integer
```

**Gives** integer

In the game: `GetDisplayBrightness()` gave `5` on the map and in a battle

**Called by** 3 functions of the game's Blueprints, in `BP_BootCtrl`, `BP_OptionCtrl_2`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetDisplaySelection

Tells which monitor the game is on, from 0.

```lua
smtvv.system_data.GetDisplaySelection() -> integer
```

**Gives** integer

In the game: `GetDisplaySelection()` gave `0` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetEnvVolume

Tells the volume of the surroundings.

```lua
smtvv.system_data.GetEnvVolume() -> number
```

**Gives** 0 to 1

In the game: `GetEnvVolume()` gave `1` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `WB_Option_GamePlay`, `Lv_LevelBoot`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetEstomaConfirm

Tells the option "Estoma Field Confirmation".

```lua
smtvv.system_data.GetEstomaConfirm() -> E_OPTION_COMMON_SELECT_TYPE
```

**Gives** [E_OPTION_COMMON_SELECT_TYPE](enums.md#e_option_common_select_type)

In the game: `GetEstomaConfirm()` gave `"E_OPTION_COMMON_SELECT_TYPE_DO"` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_EstomaCtrl`.

*Read in its code. From the game's own Blueprints that use it. From the texts the game shows. Seen in the running game.*

### GetExperienceTricks

Tells the option "Mitama Appearance (EXP)": how often Kushi and Ara Mitama appear.

```lua
smtvv.system_data.GetExperienceTricks() -> integer
```

**Gives** integer

In the game: `GetExperienceTricks()` gave `0` on the map and in a battle

**Called by** 5 functions of the game's Blueprints, in `BPL_MapDebug`, `BP_MapDebug_MitamaSymbolFlag`, `BP_EncountAreaBase`, `BP_EventNaviDevil`.

*From the game's own Blueprints that use it. From the texts the game shows. Seen in the running game.*

### GetFieldPushLStickType

Tells what pushing the left stick does on the map.

```lua
smtvv.system_data.GetFieldPushLStickType() -> E_OPTION_CONTENT_STICK_PUSH_TYPE
```

**Gives** [E_OPTION_CONTENT_STICK_PUSH_TYPE](enums.md#e_option_content_stick_push_type)

In the game: `GetFieldPushLStickType()` gave `"E_OPTION_CONTENT_STICK_PUSH_TYPE_AUTO_DASH"` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetFieldPushRStickType

Tells what pushing the right stick does on the map.

```lua
smtvv.system_data.GetFieldPushRStickType() -> E_OPTION_CONTENT_STICK_PUSH_TYPE
```

**Gives** [E_OPTION_CONTENT_STICK_PUSH_TYPE](enums.md#e_option_content_stick_push_type)

In the game: `GetFieldPushRStickType()` gave `"E_OPTION_CONTENT_STICK_PUSH_TYPE_CAMERA_RESET"` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetFontSizeOffset

Tells how much larger the texts of the messages are than usual.

```lua
smtvv.system_data.GetFontSizeOffset() -> number
```

**Gives** number

In the game: `GetFontSizeOffset()` gave `0` on the map and in a battle

**Called by** 3 functions of the game's Blueprints, in `WB_Message_Normal`, `WB_Message_System`, `WB_Option_GamePlay`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetFOVType

Tells the option "Camera Angle": narrow, standard or wide.

```lua
smtvv.system_data.GetFOVType() -> E_OPTION_CONTENT_FOV_TYPE
```

**Gives** [E_OPTION_CONTENT_FOV_TYPE](enums.md#e_option_content_fov_type)

In the game: `GetFOVType()` gave `"E_OPTION_CONTENT_FOV_TYPE_STANDARD"` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `PlayerBase`, `ProjectPlayerCameraManager`.

*Read in its code. From the game's own Blueprints that use it. From the texts the game shows. Seen in the running game.*

### GetFrameRateType

Tells the option for the frame rate.

```lua
smtvv.system_data.GetFrameRateType() -> E_OPTION_CONTENT_FRAME_RATE_TYPE
```

**Gives** [E_OPTION_CONTENT_FRAME_RATE_TYPE](enums.md#e_option_content_frame_rate_type)

In the game: `GetFrameRateType()` gave `"E_OPTION_CONTENT_FRAME_RATE_TYPE_60"` on the map and in a battle

**Called by** no Blueprint of the game.

*Seen in the running game.*

### GetL10NName

Tells the language of the game's texts, such as "en".

```lua
smtvv.system_data.GetL10NName() -> string
```

**Gives** string

In the game: `GetL10NName()` gave `"en"` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetLastSelectSlotIndex

Tells which slot of the save window was used last.

```lua
smtvv.system_data.GetLastSelectSlotIndex() -> integer
```

**Gives** integer

In the game: `GetLastSelectSlotIndex()` gave `10` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetLoadGamePause

Tells the option "Pause When Resuming Game".

```lua
smtvv.system_data.GetLoadGamePause() -> E_OPTION_COMMON_SELECT_TYPE
```

**Gives** [E_OPTION_COMMON_SELECT_TYPE](enums.md#e_option_common_select_type)

In the game: `GetLoadGamePause()` gave `"E_OPTION_COMMON_SELECT_TYPE_DO"` on the map and in a battle

**Called by** 3 functions of the game's Blueprints, in `MapCommonCtrl`, `BP_EncountGimmick_RoomGuardian`, `BP_EncountAreaBase`.

*Read in its code. From the game's own Blueprints that use it. From the texts the game shows. Seen in the running game.*

### GetLuciferDefeated

Tells whether the player ever beat Lucifer, in any save.

```lua
smtvv.system_data.GetLuciferDefeated() -> boolean
```

**Gives** boolean

In the game: `GetLuciferDefeated()` gave `true` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `BPL_SaveLoadDebug`, `MM_M064_EM2400`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetMakkaTricks

Tells the option "Mitama Appearance (Macca)": how often Saki Mitama appear.

```lua
smtvv.system_data.GetMakkaTricks() -> integer
```

**Gives** integer

In the game: `GetMakkaTricks()` gave `0` on the map and in a battle

**Called by** 5 functions of the game's Blueprints, in `BPL_MapDebug`, `BP_MapDebug_MitamaSymbolFlag`, `BP_EncountAreaBase`, `BP_EventNaviDevil`.

*From the game's own Blueprints that use it. From the texts the game shows. Seen in the running game.*

### GetMasterVolume

Tells the volume of everything.

```lua
smtvv.system_data.GetMasterVolume() -> number
```

**Gives** 0 to 1

In the game: `GetMasterVolume()` gave `1` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `WB_Option_GamePlay`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetMessageAutoMaintain

Tells the option that keeps Auto-Advance on after an event.

```lua
smtvv.system_data.GetMessageAutoMaintain() -> E_OPTION_COMMON_SELECT_TYPE
```

**Gives** [E_OPTION_COMMON_SELECT_TYPE](enums.md#e_option_common_select_type)

In the game: `GetMessageAutoMaintain()` gave `"E_OPTION_COMMON_SELECT_TYPE_DONOT"` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `MapCommonCtrl`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetMessageSpeedType

Tells the option "Message Speed": Slow (`STANDARD`), Normal (`FAST`), Fast (`SWIFT`) or Instant (`IMMEDIATE`).

```lua
smtvv.system_data.GetMessageSpeedType() -> E_OPTION_MESSAGE_SPEED_TYPE
```

**Gives** [E_OPTION_MESSAGE_SPEED_TYPE](enums.md#e_option_message_speed_type)

In the game: `GetMessageSpeedType()` gave `"E_OPTION_SPEED_TYPE_STANDARD"` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `WB_MsgWindow`.

*Read in its code. From the game's own Blueprints that use it. From the texts the game shows. Seen in the running game.*

### GetMotionBlurType

Tells whether motion blur is on.

```lua
smtvv.system_data.GetMotionBlurType() -> E_OPTION_COMMON_SELECT_TYPE
```

**Gives** [E_OPTION_COMMON_SELECT_TYPE](enums.md#e_option_common_select_type)

In the game: `GetMotionBlurType()` gave `"E_OPTION_COMMON_SELECT_TYPE_DO"` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetMouseSensitivity

Tells the option "Mouse Sensitivity", 0 to 10.

```lua
smtvv.system_data.GetMouseSensitivity() -> integer
```

**Gives** integer

In the game: `GetMouseSensitivity()` gave `5` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. From the texts the game shows. Seen in the running game.*

### GetMoveDisplayMinimap

Tells the option "Minimap Display": shown, hidden or hidden while moving.

```lua
smtvv.system_data.GetMoveDisplayMinimap() -> E_OPTION_COMMON_SELECT_TYPE
```

**Gives** [E_OPTION_COMMON_SELECT_TYPE](enums.md#e_option_common_select_type)

In the game: `GetMoveDisplayMinimap()` gave `"E_OPTION_COMMON_SELECT_TYPE_DONOT"` on the map and in a battle

**Called by** 5 functions of the game's Blueprints, in `MM_M0082_E0171_First`, `BP_MapUICtrl`.

*From the game's own Blueprints that use it. From the texts the game shows. Seen in the running game.*

### GetMoveDisplayOther

Tells the option "Help Text Display": shown, hidden or hidden while moving.

```lua
smtvv.system_data.GetMoveDisplayOther() -> E_OPTION_COMMON_SELECT_TYPE
```

**Gives** [E_OPTION_COMMON_SELECT_TYPE](enums.md#e_option_common_select_type)

In the game: `GetMoveDisplayOther()` gave `"E_OPTION_COMMON_SELECT_TYPE_DONOT"` on the map and in a battle

**Called by** 11 functions of the game's Blueprints, among them `MapCommonCtrl`, `BP_MapMakkaWinCtrl`, `BP_MapUICtrl`, `WB_Minimap`.

*Read in its code. From the game's own Blueprints that use it. From the texts the game shows. Seen in the running game.*

### GetMoveDisplayPanel

Tells the option "Party Panels Display in the Field": shown, hidden or hidden while moving.

```lua
smtvv.system_data.GetMoveDisplayPanel() -> E_OPTION_COMMON_SELECT_TYPE
```

**Gives** [E_OPTION_COMMON_SELECT_TYPE](enums.md#e_option_common_select_type)

In the game: `GetMoveDisplayPanel()` gave `"E_OPTION_COMMON_SELECT_TYPE_DONOT"` on the map and in a battle

**Called by** 8 functions of the game's Blueprints, among them `BP_Gimic_Chest_Piece`, `MEC_MapRelic`, `BP_MapAutoHeal`, `BP_MapTaoHeal`.

*From the game's own Blueprints that use it. From the texts the game shows. Seen in the running game.*

### GetMoveMagatsuhiGauge

Tells the option "Magatsuhi Gauge Display": shown, hidden or hidden while moving.

```lua
smtvv.system_data.GetMoveMagatsuhiGauge() -> E_OPTION_COMMON_SELECT_TYPE
```

**Gives** [E_OPTION_COMMON_SELECT_TYPE](enums.md#e_option_common_select_type)

In the game: `GetMoveMagatsuhiGauge()` gave `"E_OPTION_COMMON_SELECT_TYPE_DONOT"` on the map and in a battle

**Called by** 3 functions of the game's Blueprints, in `BP_MapUICtrl`.

*Read in its code. From the game's own Blueprints that use it. From the texts the game shows. Seen in the running game.*

### GetMovieSubtitleType

Tells the option "Subtitle Display".

```lua
smtvv.system_data.GetMovieSubtitleType() -> E_OPTION_COMMON_SELECT_TYPE
```

**Gives** [E_OPTION_COMMON_SELECT_TYPE](enums.md#e_option_common_select_type)

In the game: `GetMovieSubtitleType()` gave `"E_OPTION_COMMON_SELECT_TYPE_DO"` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_EventBase`.

*Read in its code. From the game's own Blueprints that use it. From the texts the game shows. Seen in the running game.*

### GetMoviewSkipType

Tells the option "Skip Event Settings": which button skips movies.

```lua
smtvv.system_data.GetMoviewSkipType() -> E_OPTION_CONTENT_CONTROL_TYPE
```

**Gives** [E_OPTION_CONTENT_CONTROL_TYPE](enums.md#e_option_content_control_type)

In the game: `GetMoviewSkipType()` gave `"E_OPTION_CONTENT_CONTROL_TYPE_A"` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. From the texts the game shows. Seen in the running game.*

### GetNearbyObjectVisibility

Tells the option "Obstacle Opacity": whether things in front of the camera become transparent.

```lua
smtvv.system_data.GetNearbyObjectVisibility() -> E_OPTION_COMMON_SELECT_TYPE
```

**Gives** [E_OPTION_COMMON_SELECT_TYPE](enums.md#e_option_common_select_type)

In the game: `GetNearbyObjectVisibility()` gave `"E_OPTION_COMMON_SELECT_TYPE_DO"` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. From the texts the game shows. Seen in the running game.*

### GetResolution

Tells the resolution the player chose for a kind of screen.

```lua
smtvv.system_data.GetResolution(screenType: E_OPTION_CONTENT_SCREEN_MODE) -> IntPoint
```

| Takes | Type | |
| --- | --- | --- |
| `screenType` | [E_OPTION_CONTENT_SCREEN_MODE](enums.md#e_option_content_screen_mode) | which kind of screen |

**Gives** [IntPoint](engine/values.md#intpoint)

In the game: `GetResolution("E_OPTION_CONTENT_SCREEN_MODE_FULL_SCREEN")` gave `{X = 1920, Y = 1080}` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetRotateMiniMapType

Tells the option "Minimap Rotation".

```lua
smtvv.system_data.GetRotateMiniMapType() -> E_OPTION_COMMON_SELECT_TYPE
```

**Gives** [E_OPTION_COMMON_SELECT_TYPE](enums.md#e_option_common_select_type)

In the game: `GetRotateMiniMapType()` gave `"E_OPTION_COMMON_SELECT_TYPE_DO"` on the map and in a battle

**Called by** 3 functions of the game's Blueprints, in `BP_MapTopCamera`, `WB_Minimap`, `WB_MinimapPointOfInterest`.

*Read in its code. From the game's own Blueprints that use it. From the texts the game shows. Seen in the running game.*

### GetScreenMode

Tells whether the game fills the screen, has a window or a window without a border.

```lua
smtvv.system_data.GetScreenMode() -> E_OPTION_CONTENT_SCREEN_MODE
```

**Gives** [E_OPTION_CONTENT_SCREEN_MODE](enums.md#e_option_content_screen_mode)

In the game: `GetScreenMode()` gave `"E_OPTION_CONTENT_SCREEN_MODE_BORDERLESS"` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetSEVolume

Tells the volume of the sound effects.

```lua
smtvv.system_data.GetSEVolume() -> number
```

**Gives** 0 to 1

In the game: `GetSEVolume()` gave `1` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `WB_Option_GamePlay`, `Lv_LevelBoot`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetSkillDisplayPanelType

Tells the option "Party Panels Display During Skills".

```lua
smtvv.system_data.GetSkillDisplayPanelType() -> E_OPTION_COMMON_SELECT_TYPE
```

**Gives** [E_OPTION_COMMON_SELECT_TYPE](enums.md#e_option_common_select_type)

In the game: `GetSkillDisplayPanelType()` gave `"E_OPTION_COMMON_SELECT_TYPE_DO"` on the map and in a battle

**Called by** 14 functions of the game's Blueprints, in `BattleEventBase`, `BattleCharAction`, `BattleMain`, `BP_BattleCharaPanelCtrl`.

*From the game's own Blueprints that use it. From the texts the game shows. Seen in the running game.*

### GetSkillShorteningType

Tells how skills are skipped, the way an older version of the game had it.

```lua
smtvv.system_data.GetSkillShorteningType() -> E_OPTION_BATTLE_PRODUCTION_TYPE
```

**Gives** [E_OPTION_BATTLE_PRODUCTION_TYPE](enums.md#e_option_battle_production_type)

In the game: `GetSkillShorteningType()` gave `"E_OPTION_BATTLE_PRODUCTION_TYPE_A_BUTTON"` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetSkillSpeedAuto

Tells the option "Skill Animation Speed (Auto-Battle)".

```lua
smtvv.system_data.GetSkillSpeedAuto() -> E_OPTION_CONTENT_SPEED_TYPE
```

**Gives** [E_OPTION_CONTENT_SPEED_TYPE](enums.md#e_option_content_speed_type)

In the game: `GetSkillSpeedAuto()` gave `"E_OPTION_CONTENT_SPEED_TYPE_X4"` on the map and in a battle

**Called by** 3 functions of the game's Blueprints, in `sk_820`, `BattleAutoBattleCtrl`, `BattleCharAction`.

*Read in its code. From the game's own Blueprints that use it. From the texts the game shows. Seen in the running game.*

### GetSkillSpeedDecide

Tells how fast a skill plays while the Confirm button is pressed.

```lua
smtvv.system_data.GetSkillSpeedDecide() -> E_OPTION_CONTENT_SPEED_TYPE
```

**Gives** [E_OPTION_CONTENT_SPEED_TYPE](enums.md#e_option_content_speed_type)

In the game: `GetSkillSpeedDecide()` gave `"E_OPTION_CONTENT_SPEED_TYPE_SKIP"` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BattleCharAction`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetSkillSpeedNormal

Tells the option "Skill Animation Speed (Normal)".

```lua
smtvv.system_data.GetSkillSpeedNormal() -> E_OPTION_CONTENT_SPEED_TYPE
```

**Gives** [E_OPTION_CONTENT_SPEED_TYPE](enums.md#e_option_content_speed_type)

In the game: `GetSkillSpeedNormal()` gave `"E_OPTION_CONTENT_SPEED_TYPE_X1"` on the map and in a battle

**Called by** 3 functions of the game's Blueprints, in `sk_820`, `BattleCharAction`, `BattleMain`.

*Read in its code. From the game's own Blueprints that use it. From the texts the game shows. Seen in the running game.*

### GetSkippingSkillDirection

Tells the option "Skip Skill Animations Using Confirm".

```lua
smtvv.system_data.GetSkippingSkillDirection() -> E_OPTION_COMMON_SELECT_TYPE
```

**Gives** [E_OPTION_COMMON_SELECT_TYPE](enums.md#e_option_common_select_type)

In the game: `GetSkippingSkillDirection()` gave `"E_OPTION_COMMON_SELECT_TYPE_DO"` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. From the texts the game shows. Seen in the running game.*

### GetStickSensitivity

Tells the option for how strongly the sticks work, 0 to 10.

```lua
smtvv.system_data.GetStickSensitivity() -> integer
```

**Gives** integer

In the game: `GetStickSensitivity()` gave `5` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetStrictTricks

Tells the option "Mitama Appearance (Glory)": how often Nigi Mitama appear.

```lua
smtvv.system_data.GetStrictTricks() -> integer
```

**Gives** integer

In the game: `GetStrictTricks()` gave `0` on the map and in a battle

**Called by** 5 functions of the game's Blueprints, in `BPL_MapDebug`, `BP_MapDebug_MitamaSymbolFlag`, `BP_EncountAreaBase`, `BP_EventNaviDevil`.

*From the game's own Blueprints that use it. From the texts the game shows. Seen in the running game.*

### GetVoiceLanguage

Tells the language of the voices, by its number in `E_OPTION_CONTENT_LANGUAGE_TYPE`: 0 for Japanese, 1 for English.

```lua
smtvv.system_data.GetVoiceLanguage() -> integer
```

**Gives** integer

In the game: `GetVoiceLanguage()` gave `0` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `BP_DLCAnnouncer`, `BP_EventBase`.

*From the game's own Blueprints that use it. From the texts the game shows. Seen in the running game.*

### GetVoiceVolume

Tells the volume of the voices.

```lua
smtvv.system_data.GetVoiceVolume() -> number
```

**Gives** 0 to 1

In the game: `GetVoiceVolume()` gave `1` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `WB_Option_GamePlay`, `Lv_LevelBoot`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetVSyncType

Tells whether V-Sync is on.

```lua
smtvv.system_data.GetVSyncType() -> E_OPTION_COMMON_SELECT_TYPE
```

**Gives** [E_OPTION_COMMON_SELECT_TYPE](enums.md#e_option_common_select_type)

In the game: `GetVSyncType()` gave `"E_OPTION_COMMON_SELECT_TYPE_DONOT"` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetWeakAutoBattle

Tells the option "Type of Auto-Battle" the way an older version of the game had it.

```lua
smtvv.system_data.GetWeakAutoBattle() -> E_OPTION_COMMON_SELECT_TYPE
```

**Gives** [E_OPTION_COMMON_SELECT_TYPE](enums.md#e_option_common_select_type)

> [!WARNING]
> It gives 255 when the player is asked at the start of a battle.

In the game: `GetWeakAutoBattle()` gave `255` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. From the texts the game shows. Seen in the running game.*

### IsAnnoucedDLC

Tells whether an add-on was already announced to the player.

```lua
smtvv.system_data.IsAnnoucedDLC(Index: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Index` | integer | the add-on's number |

**Gives** boolean

In the game: `IsAnnoucedDLC(1)` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### OverrideOptionSettingByDisableDLC

Changes the options back when an add-on is gone.

```lua
smtvv.system_data.OverrideOptionSettingByDisableDLC(dlcTag: name) -> changed: boolean
```

| Takes | Type | |
| --- | --- | --- |
| `dlcTag` | name | the add-on's name |

**Gives** `changed` (boolean)

**Called by** 1 function of the game's Blueprints, in `BP_DLCAnnouncer`.

*Read in its code. From the game's own Blueprints that use it.*

### OverrideOptionSettingByEnableDLC

Changes the options an add-on changes when it is new.

```lua
smtvv.system_data.OverrideOptionSettingByEnableDLC(dlcTag: name) -> changed: boolean
```

| Takes | Type | |
| --- | --- | --- |
| `dlcTag` | name | the add-on's name |

**Gives** `changed` (boolean)

**Called by** 1 function of the game's Blueprints, in `BP_DLCAnnouncer`.

*Read in its code. From the game's own Blueprints that use it.*

### RecordDLCAnnounced

Notes that all installed add-ons were announced.

```lua
smtvv.system_data.RecordDLCAnnounced()
```

**Called by** 1 function of the game's Blueprints, in `BP_DLCAnnouncer`.

*Read in its code. From the game's own Blueprints that use it.*

### RefrectOptionSettingsInMainGame

Makes the running game follow the options, as the options window does when it closes.

```lua
smtvv.system_data.RefrectOptionSettingsInMainGame()
```

**Called by** 3 functions of the game's Blueprints, in `BP_BootCtrl`, `BP_OptionCtrl_2`.

*From the game's own Blueprints that use it.*

### RefrectWindowsOptionSettingsInMainGame

Makes the running game follow the options only Windows has: resolution, screen, V-Sync, frame rate.

```lua
smtvv.system_data.RefrectWindowsOptionSettingsInMainGame(Boot: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `Boot` | boolean | true while the game starts |

**Called by** 3 functions of the game's Blueprints, in `BP_BootCtrl`, `BP_OptionCtrl_2`.

*Read in its code. From the game's own Blueprints that use it.*

### SetAmbientOcclusionShowFlagInGame

Turns ambient occlusion off for a scene or back to what the player chose.

```lua
smtvv.system_data.SetAmbientOcclusionShowFlagInGame(NewFlag: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `NewFlag` | boolean | false turns it off |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetAntiAliasingShowFlagInGame

Turns anti-aliasing off for a scene or back to what the player chose.

```lua
smtvv.system_data.SetAntiAliasingShowFlagInGame(NewFlag: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `NewFlag` | boolean | false turns it off |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetAutoBattleType

Chooses the option "Auto-Battle Confirmation".

```lua
smtvv.system_data.SetAutoBattleType(Type: E_OPTION_COMMON_SELECT_TYPE)
```

| Takes | Type | |
| --- | --- | --- |
| `Type` | [E_OPTION_COMMON_SELECT_TYPE](enums.md#e_option_common_select_type) |  |

**Called by** no Blueprint of the game.

*Read in its code. From the texts the game shows.*

### SetBattleCursorPositionType

Chooses the option "Battle Cursor Memory".

```lua
smtvv.system_data.SetBattleCursorPositionType(Type: E_OPTION_COMMON_SELECT_TYPE)
```

| Takes | Type | |
| --- | --- | --- |
| `Type` | [E_OPTION_COMMON_SELECT_TYPE](enums.md#e_option_common_select_type) |  |

**Called by** no Blueprint of the game.

*Read in its code. From the texts the game shows.*

### SetBattleTempo

Sets how much faster than usual the battle runs.

```lua
smtvv.system_data.SetBattleTempo(Value: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `Value` | integer | 0 to 10 |

> [!WARNING]
> The battle sets it itself for each skill, from the options for the speed.

**Called by** 9 functions of the game's Blueprints, in `BattleAutoBattleCtrl`, `BattleCharAction`, `BattleMain`, `BP_BattleDebug_BattleTempo`.

*Read in its code. From the game's own Blueprints that use it.*

### SetBGMVolume

Chooses the volume of the music.

```lua
smtvv.system_data.SetBGMVolume(Volume: number)
```

| Takes | Type | |
| --- | --- | --- |
| `Volume` | number | 0 to 1 |

**Called by** 1 function of the game's Blueprints, in `WB_Option_GamePlay`.

*Read in its code. From the game's own Blueprints that use it.*

### SetCameraAutoCentering

Chooses whether the camera goes back behind the player by itself.

```lua
smtvv.system_data.SetCameraAutoCentering(is_auto: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `is_auto` | integer | 1 or 0 |

**Called by** 1 function of the game's Blueprints, in `WB_Option_GamePlay`.

*Read in its code. From the game's own Blueprints that use it.*

### SetCameraCtrlSpeed

Chooses the option "Camera Speed" and the speed that belongs to it.

```lua
smtvv.system_data.SetCameraCtrlSpeed(Type: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `Type` | integer | 0 (very slow) to 5 (fastest), 2 is standard |

**Called by** no Blueprint of the game.

*Read in its code. From the texts the game shows.*

### SetCameraReverseLR

Chooses whether the camera turns the other way left and right.

```lua
smtvv.system_data.SetCameraReverseLR(reverse: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `reverse` | integer | 1 or 0 |

**Called by** 1 function of the game's Blueprints, in `WB_Option_GamePlay`.

*Read in its code. From the game's own Blueprints that use it.*

### SetCameraReverseUD

Chooses whether the camera turns the other way up and down.

```lua
smtvv.system_data.SetCameraReverseUD(reverse: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `reverse` | integer | 1 or 0 |

**Called by** 1 function of the game's Blueprints, in `WB_Option_GamePlay`.

*Read in its code. From the game's own Blueprints that use it.*

### SetCameraSpeed

Chooses how fast the camera turns.

```lua
smtvv.system_data.SetCameraSpeed(speed: number)
```

| Takes | Type | |
| --- | --- | --- |
| `speed` | number | 1 for the usual speed |

**Called by** 2 functions of the game's Blueprints, in `BP_Console_CameraSpeedSelect`, `WB_Option_GamePlay`.

*Read in its code. From the game's own Blueprints that use it.*

### SetCametaInputLR

Chooses the option "Horizontal Camera Controls".

```lua
smtvv.system_data.SetCametaInputLR(Type: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `Type` | integer |  |

**Called by** no Blueprint of the game.

*Read in its code. From the texts the game shows.*

### SetControllerVibration

Chooses whether the controller shakes.

```lua
smtvv.system_data.SetControllerVibration(is_vib: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `is_vib` | integer | 1 or 0 |

**Called by** 1 function of the game's Blueprints, in `WB_Option_GamePlay`.

*Read in its code. From the game's own Blueprints that use it.*

### SetDifficulty

Changes the difficulty of the game at once.

```lua
smtvv.system_data.SetDifficulty(diff: E_GAME_DIFFICULTY)
```

| Takes | Type | |
| --- | --- | --- |
| `diff` | [E_GAME_DIFFICULTY](enums.md#e_game_difficulty) | such as `"E_GAME_NORMAL"`, which players know as Casual |

**Called by** 4 functions of the game's Blueprints, in `BP_BattleDebugDifficulty`, `BP_SaveLoadCtrl_2`, `WB_Option_GamePlay`, `LV_Title`.

*Read in its code. From the game's own Blueprints that use it.*

### SetEnvVolume

Chooses the volume of the surroundings.

```lua
smtvv.system_data.SetEnvVolume(Volume: number)
```

| Takes | Type | |
| --- | --- | --- |
| `Volume` | number | 0 to 1 |

**Called by** 1 function of the game's Blueprints, in `WB_Option_GamePlay`.

*Read in its code. From the game's own Blueprints that use it.*

### setExperienceTricks

Chooses the option "Mitama Appearance (EXP)".

```lua
smtvv.system_data.setExperienceTricks(Type: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `Type` | integer | the option's number |

**Called by** 1 function of the game's Blueprints, in `BP_MapDebug_MitamaSymbolFlag`.

*Read in its code. From the game's own Blueprints that use it. From the texts the game shows.*

### SetFontSizeOffset

Chooses how much larger the texts of the messages are than usual.

```lua
smtvv.system_data.SetFontSizeOffset(Size: number)
```

| Takes | Type | |
| --- | --- | --- |
| `Size` | number | 0 for the usual size |

**Called by** 1 function of the game's Blueprints, in `WB_Option_GamePlay`.

*Read in its code. From the game's own Blueprints that use it.*

### setLastSelectSlotIndex

Notes which slot of the save window was used last.

```lua
smtvv.system_data.setLastSelectSlotIndex(Index: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `Index` | integer | the slot |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetLuciferDefeated

Notes whether the player ever beat Lucifer.

```lua
smtvv.system_data.SetLuciferDefeated(flag: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `flag` | boolean | true for beaten |

**Called by** 1 function of the game's Blueprints, in `BP_DebugDefeatedLuciferFlag`.

*Read in its code. From the game's own Blueprints that use it.*

### setMakkaTricks

Chooses the option "Mitama Appearance (Macca)".

```lua
smtvv.system_data.setMakkaTricks(Type: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `Type` | integer | the option's number |

**Called by** 1 function of the game's Blueprints, in `BP_MapDebug_MitamaSymbolFlag`.

*Read in its code. From the game's own Blueprints that use it. From the texts the game shows.*

### SetMasterVolume

Chooses the volume of everything.

```lua
smtvv.system_data.SetMasterVolume(Volume: number)
```

| Takes | Type | |
| --- | --- | --- |
| `Volume` | number | 0 to 1 |

**Called by** 1 function of the game's Blueprints, in `WB_Option_GamePlay`.

*Read in its code. From the game's own Blueprints that use it.*

### setMessageSpeedType

Chooses the option "Message Speed".

```lua
smtvv.system_data.setMessageSpeedType(tyep: E_OPTION_MESSAGE_SPEED_TYPE)
```

| Takes | Type | |
| --- | --- | --- |
| `tyep` | [E_OPTION_MESSAGE_SPEED_TYPE](enums.md#e_option_message_speed_type) |  |

**Called by** no Blueprint of the game.

*Read in its code. From the texts the game shows.*

### SetMotionBlurShowFlagInGame

Turns motion blur off for a scene or back to what the player chose.

```lua
smtvv.system_data.SetMotionBlurShowFlagInGame(NewFlag: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `NewFlag` | boolean | false turns it off |

**Called by** 80 functions of the game's Blueprints, among them `BP_EventBase`, `MM_M060_E0762`, `MM_M060_E0778`, `MM_M060_E0790`.

*Read in its code. From the game's own Blueprints that use it.*

### setMoveDisplayMinimap

Chooses the option "Minimap Display".

```lua
smtvv.system_data.setMoveDisplayMinimap(Type: E_OPTION_COMMON_SELECT_TYPE)
```

| Takes | Type | |
| --- | --- | --- |
| `Type` | [E_OPTION_COMMON_SELECT_TYPE](enums.md#e_option_common_select_type) |  |

**Called by** no Blueprint of the game.

*Read in its code. From the texts the game shows.*

### setMoveDisplayOther

Chooses the option "Help Text Display".

```lua
smtvv.system_data.setMoveDisplayOther(Type: E_OPTION_COMMON_SELECT_TYPE)
```

| Takes | Type | |
| --- | --- | --- |
| `Type` | [E_OPTION_COMMON_SELECT_TYPE](enums.md#e_option_common_select_type) |  |

**Called by** no Blueprint of the game.

*Read in its code. From the texts the game shows.*

### setMoveDisplayPanel

Chooses the option "Party Panels Display in the Field".

```lua
smtvv.system_data.setMoveDisplayPanel(Type: E_OPTION_COMMON_SELECT_TYPE)
```

| Takes | Type | |
| --- | --- | --- |
| `Type` | [E_OPTION_COMMON_SELECT_TYPE](enums.md#e_option_common_select_type) |  |

**Called by** no Blueprint of the game.

*Read in its code. From the texts the game shows.*

### SetSEVolume

Chooses the volume of the sound effects.

```lua
smtvv.system_data.SetSEVolume(Volume: number)
```

| Takes | Type | |
| --- | --- | --- |
| `Volume` | number | 0 to 1 |

**Called by** 1 function of the game's Blueprints, in `WB_Option_GamePlay`.

*Read in its code. From the game's own Blueprints that use it.*

### SetSkillDisplayPanelType

Chooses the option "Party Panels Display During Skills".

```lua
smtvv.system_data.SetSkillDisplayPanelType(Type: E_OPTION_COMMON_SELECT_TYPE)
```

| Takes | Type | |
| --- | --- | --- |
| `Type` | [E_OPTION_COMMON_SELECT_TYPE](enums.md#e_option_common_select_type) |  |

**Called by** no Blueprint of the game.

*Read in its code. From the texts the game shows.*

### SetSkillShorteningType

Chooses how skills are skipped, the way an older version of the game had it.

```lua
smtvv.system_data.SetSkillShorteningType(Type: E_OPTION_BATTLE_PRODUCTION_TYPE)
```

| Takes | Type | |
| --- | --- | --- |
| `Type` | [E_OPTION_BATTLE_PRODUCTION_TYPE](enums.md#e_option_battle_production_type) |  |

**Called by** no Blueprint of the game.

*Read in its code.*

### setStrictTricks

Chooses the option "Mitama Appearance (Glory)".

```lua
smtvv.system_data.setStrictTricks(Type: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `Type` | integer | the option's number |

**Called by** 1 function of the game's Blueprints, in `BP_MapDebug_MitamaSymbolFlag`.

*Read in its code. From the game's own Blueprints that use it. From the texts the game shows.*

### SetVoiceLanguage

Chooses the language of the voices.

```lua
smtvv.system_data.SetVoiceLanguage(Language: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `Language` | integer | 0 for Japanese, 1 for English |

> [!WARNING]
> The title menu lets the player change it, the running game does not.

**Called by** no Blueprint of the game.

*Read in its code.*

### SetVoiceVolume

Chooses the volume of the voices.

```lua
smtvv.system_data.SetVoiceVolume(Volume: number)
```

| Takes | Type | |
| --- | --- | --- |
| `Volume` | number | 0 to 1 |

**Called by** 1 function of the game's Blueprints, in `WB_Option_GamePlay`.

*Read in its code. From the game's own Blueprints that use it.*
