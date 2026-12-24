---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Options
---@class smtvv.system_data
---@field ApplySystemDefaultValue GameFunction
---@field ClearDLCAnnoucedFlag GameFunction
---@field DebugOverrideMouseInputScale GameFunction
---@field GetAmbientOcclusionType GameFunction
---@field GetAntialiasingType GameFunction
---@field GetAutoBattleActionType GameFunction
---@field GetAutoBattleType GameFunction
---@field GetBattleCursorPositionType GameFunction
---@field GetBattleItemSortType GameFunction
---@field GetBattleTempo GameFunction
---@field GetBGMVolume GameFunction
---@field GetBrightness GameFunction
---@field GetButtonIconType GameFunction
---@field GetCameraAutoCentering GameFunction
---@field GetCameraCtrlSpeed GameFunction
---@field GetCameraReverseLR GameFunction
---@field GetCameraReverseUD GameFunction
---@field GetCameraSpeed GameFunction
---@field GetCametaInputLR GameFunction
---@field GetControllerVibration GameFunction
---@field GetDecideControlType GameFunction
---@field GetDifficulty GameFunction
---@field GetDisplayBrightness GameFunction
---@field GetDisplaySelection GameFunction
---@field GetEnvVolume GameFunction
---@field GetEstomaConfirm GameFunction
---@field GetExperienceTricks GameFunction
---@field GetFieldPushLStickType GameFunction
---@field GetFieldPushRStickType GameFunction
---@field GetFontSizeOffset GameFunction
---@field GetFOVType GameFunction
---@field GetFrameRateType GameFunction
---@field GetL10NName GameFunction
---@field GetLastSelectSlotIndex GameFunction
---@field GetLoadGamePause GameFunction
---@field GetLuciferDefeated GameFunction
---@field GetMakkaTricks GameFunction
---@field GetMasterVolume GameFunction
---@field GetMessageAutoMaintain GameFunction
---@field GetMessageSpeedType GameFunction
---@field GetMotionBlurType GameFunction
---@field GetMouseSensitivity GameFunction
---@field GetMoveDisplayMinimap GameFunction
---@field GetMoveDisplayOther GameFunction
---@field GetMoveDisplayPanel GameFunction
---@field GetMoveMagatsuhiGauge GameFunction
---@field GetMovieSubtitleType GameFunction
---@field GetMoviewSkipType GameFunction
---@field GetNearbyObjectVisibility GameFunction
---@field GetResolution GameFunction
---@field GetRotateMiniMapType GameFunction
---@field GetScreenMode GameFunction
---@field GetSEVolume GameFunction
---@field GetSkillDisplayPanelType GameFunction
---@field GetSkillShorteningType GameFunction
---@field GetSkillSpeedAuto GameFunction
---@field GetSkillSpeedDecide GameFunction
---@field GetSkillSpeedNormal GameFunction
---@field GetSkippingSkillDirection GameFunction
---@field GetStickSensitivity GameFunction
---@field GetStrictTricks GameFunction
---@field GetVoiceLanguage GameFunction
---@field GetVoiceVolume GameFunction
---@field GetVSyncType GameFunction
---@field GetWeakAutoBattle GameFunction
---@field IsAnnoucedDLC GameFunction
---@field OverrideOptionSettingByDisableDLC GameFunction
---@field OverrideOptionSettingByEnableDLC GameFunction
---@field RecordDLCAnnounced GameFunction
---@field RefrectOptionSettingsInMainGame GameFunction
---@field RefrectWindowsOptionSettingsInMainGame GameFunction
---@field SetAmbientOcclusionShowFlagInGame GameFunction
---@field SetAntiAliasingShowFlagInGame GameFunction
---@field SetAutoBattleType GameFunction
---@field SetBattleCursorPositionType GameFunction
---@field SetBattleTempo GameFunction
---@field SetBGMVolume GameFunction
---@field SetCameraAutoCentering GameFunction
---@field SetCameraCtrlSpeed GameFunction
---@field SetCameraReverseLR GameFunction
---@field SetCameraReverseUD GameFunction
---@field SetCameraSpeed GameFunction
---@field SetCametaInputLR GameFunction
---@field SetControllerVibration GameFunction
---@field SetDifficulty GameFunction
---@field SetEnvVolume GameFunction
---@field setExperienceTricks GameFunction
---@field SetFontSizeOffset GameFunction
---@field setLastSelectSlotIndex GameFunction
---@field SetLuciferDefeated GameFunction
---@field setMakkaTricks GameFunction
---@field SetMasterVolume GameFunction
---@field setMessageSpeedType GameFunction
---@field SetMotionBlurShowFlagInGame GameFunction
---@field setMoveDisplayMinimap GameFunction
---@field setMoveDisplayOther GameFunction
---@field setMoveDisplayPanel GameFunction
---@field SetSEVolume GameFunction
---@field SetSkillDisplayPanelType GameFunction
---@field SetSkillShorteningType GameFunction
---@field setStrictTricks GameFunction
---@field SetVoiceLanguage GameFunction
---@field SetVoiceVolume GameFunction
smtvv.system_data = {}

---Sets all options to what they are at first.
function smtvv.system_data.ApplySystemDefaultValue() end

---A help for the makers; it does nothing in the retail game.
function smtvv.system_data.ClearDLCAnnoucedFlag() end

---A help for the makers; it does nothing in the retail game.
---@param Settings number
function smtvv.system_data.DebugOverrideMouseInputScale(Settings) end

---Tells whether ambient occlusion is on.
---@return E_OPTION_COMMON_SELECT_TYPE
function smtvv.system_data.GetAmbientOcclusionType() end

---Tells whether anti-aliasing is on.
---@return E_OPTION_COMMON_SELECT_TYPE
function smtvv.system_data.GetAntialiasingType() end

---Tells the option "Type of Auto-Battle": skills, plain attacks or ask.
---@return E_OPTION_CONTENT_BATTLE_ACTION_TYPE
function smtvv.system_data.GetAutoBattleActionType() end

---Tells the option "Auto-Battle Confirmation".
---@return E_OPTION_COMMON_SELECT_TYPE
function smtvv.system_data.GetAutoBattleType() end

---Tells the option "Battle Cursor Memory".
---@return E_OPTION_COMMON_SELECT_TYPE
function smtvv.system_data.GetBattleCursorPositionType() end

---Tells the option "Battle Item Sorting".
---@return E_OPTION_CONTENT_ITEM_PRIORITIZE_TYPE
function smtvv.system_data.GetBattleItemSortType() end

---Tells how much faster than usual the battle runs right now, 0 to 10.
---@return integer
function smtvv.system_data.GetBattleTempo() end

---Tells the volume of the music.
---@return number
function smtvv.system_data.GetBGMVolume() end

---Tells the brightness of the map.
---@return integer
function smtvv.system_data.GetBrightness() end

---Tells the option "Button Icon Settings".
---@return E_OPTION_CONTENT_BUTTON_ICON_TYPE
function smtvv.system_data.GetButtonIconType() end

---Tells whether the camera goes back behind the player by itself: 1 or 0.
---@return integer
function smtvv.system_data.GetCameraAutoCentering() end

---Tells the option "Camera Speed": 0 (very slow) to 5 (fastest), 2 is standard.
---@return integer
function smtvv.system_data.GetCameraCtrlSpeed() end

---Tells whether the camera turns the other way left and right: 1 or 0.
---@return integer
function smtvv.system_data.GetCameraReverseLR() end

---Tells whether the camera turns the other way up and down: 1 or 0.
---@return integer
function smtvv.system_data.GetCameraReverseUD() end

---Tells how fast the camera turns, 1 for the usual speed.
---@return number
function smtvv.system_data.GetCameraSpeed() end

---Tells the option "Horizontal Camera Controls".
---@return integer
function smtvv.system_data.GetCametaInputLR() end

---Tells whether the controller shakes: 1 or 0.
---@return integer
function smtvv.system_data.GetControllerVibration() end

---Tells the option "Confirm Action Settings": which button confirms.
---@return E_OPTION_CONTENT_CONTROL_TYPE
function smtvv.system_data.GetDecideControlType() end

---Tells the difficulty of the game: Safety (`EASY`), Casual (`NORMAL`), Normal (`HARD`) or Hard (`VERYHARD`).
---@return E_GAME_DIFFICULTY
function smtvv.system_data.GetDifficulty() end

---Tells the brightness of the whole picture.
---@return integer
function smtvv.system_data.GetDisplayBrightness() end

---Tells which monitor the game is on, from 0.
---@return integer
function smtvv.system_data.GetDisplaySelection() end

---Tells the volume of the surroundings.
---@return number
function smtvv.system_data.GetEnvVolume() end

---Tells the option "Estoma Field Confirmation".
---@return E_OPTION_COMMON_SELECT_TYPE
function smtvv.system_data.GetEstomaConfirm() end

---Tells the option "Mitama Appearance (EXP)": how often Kushi and Ara Mitama appear.
---@return integer
function smtvv.system_data.GetExperienceTricks() end

---Tells what pushing the left stick does on the map.
---@return E_OPTION_CONTENT_STICK_PUSH_TYPE
function smtvv.system_data.GetFieldPushLStickType() end

---Tells what pushing the right stick does on the map.
---@return E_OPTION_CONTENT_STICK_PUSH_TYPE
function smtvv.system_data.GetFieldPushRStickType() end

---Tells how much larger the texts of the messages are than usual.
---@return number
function smtvv.system_data.GetFontSizeOffset() end

---Tells the option "Camera Angle": narrow, standard or wide.
---@return E_OPTION_CONTENT_FOV_TYPE
function smtvv.system_data.GetFOVType() end

---Tells the option for the frame rate.
---@return E_OPTION_CONTENT_FRAME_RATE_TYPE
function smtvv.system_data.GetFrameRateType() end

---Tells the language of the game's texts, such as "en".
---@return string
function smtvv.system_data.GetL10NName() end

---Tells which slot of the save window was used last.
---@return integer
function smtvv.system_data.GetLastSelectSlotIndex() end

---Tells the option "Pause When Resuming Game".
---@return E_OPTION_COMMON_SELECT_TYPE
function smtvv.system_data.GetLoadGamePause() end

---Tells whether the player ever beat Lucifer, in any save.
---@return boolean
function smtvv.system_data.GetLuciferDefeated() end

---Tells the option "Mitama Appearance (Macca)": how often Saki Mitama appear.
---@return integer
function smtvv.system_data.GetMakkaTricks() end

---Tells the volume of everything.
---@return number
function smtvv.system_data.GetMasterVolume() end

---Tells the option that keeps Auto-Advance on after an event.
---@return E_OPTION_COMMON_SELECT_TYPE
function smtvv.system_data.GetMessageAutoMaintain() end

---Tells the option "Message Speed": Slow (`STANDARD`), Normal (`FAST`), Fast (`SWIFT`) or Instant (`IMMEDIATE`).
---@return E_OPTION_MESSAGE_SPEED_TYPE
function smtvv.system_data.GetMessageSpeedType() end

---Tells whether motion blur is on.
---@return E_OPTION_COMMON_SELECT_TYPE
function smtvv.system_data.GetMotionBlurType() end

---Tells the option "Mouse Sensitivity", 0 to 10.
---@return integer
function smtvv.system_data.GetMouseSensitivity() end

---Tells the option "Minimap Display": shown, hidden or hidden while moving.
---@return E_OPTION_COMMON_SELECT_TYPE
function smtvv.system_data.GetMoveDisplayMinimap() end

---Tells the option "Help Text Display": shown, hidden or hidden while moving.
---@return E_OPTION_COMMON_SELECT_TYPE
function smtvv.system_data.GetMoveDisplayOther() end

---Tells the option "Party Panels Display in the Field": shown, hidden or hidden while moving.
---@return E_OPTION_COMMON_SELECT_TYPE
function smtvv.system_data.GetMoveDisplayPanel() end

---Tells the option "Magatsuhi Gauge Display": shown, hidden or hidden while moving.
---@return E_OPTION_COMMON_SELECT_TYPE
function smtvv.system_data.GetMoveMagatsuhiGauge() end

---Tells the option "Subtitle Display".
---@return E_OPTION_COMMON_SELECT_TYPE
function smtvv.system_data.GetMovieSubtitleType() end

---Tells the option "Skip Event Settings": which button skips movies.
---@return E_OPTION_CONTENT_CONTROL_TYPE
function smtvv.system_data.GetMoviewSkipType() end

---Tells the option "Obstacle Opacity": whether things in front of the camera become transparent.
---@return E_OPTION_COMMON_SELECT_TYPE
function smtvv.system_data.GetNearbyObjectVisibility() end

---Tells the resolution the player chose for a kind of screen.
---@param screenType E_OPTION_CONTENT_SCREEN_MODE which kind of screen
---@return table
function smtvv.system_data.GetResolution(screenType) end

---Tells the option "Minimap Rotation".
---@return E_OPTION_COMMON_SELECT_TYPE
function smtvv.system_data.GetRotateMiniMapType() end

---Tells whether the game fills the screen, has a window or a window without a border.
---@return E_OPTION_CONTENT_SCREEN_MODE
function smtvv.system_data.GetScreenMode() end

---Tells the volume of the sound effects.
---@return number
function smtvv.system_data.GetSEVolume() end

---Tells the option "Party Panels Display During Skills".
---@return E_OPTION_COMMON_SELECT_TYPE
function smtvv.system_data.GetSkillDisplayPanelType() end

---Tells how skills are skipped, the way an older version of the game had it.
---@return E_OPTION_BATTLE_PRODUCTION_TYPE
function smtvv.system_data.GetSkillShorteningType() end

---Tells the option "Skill Animation Speed (Auto-Battle)".
---@return E_OPTION_CONTENT_SPEED_TYPE
function smtvv.system_data.GetSkillSpeedAuto() end

---Tells how fast a skill plays while the Confirm button is pressed.
---@return E_OPTION_CONTENT_SPEED_TYPE
function smtvv.system_data.GetSkillSpeedDecide() end

---Tells the option "Skill Animation Speed (Normal)".
---@return E_OPTION_CONTENT_SPEED_TYPE
function smtvv.system_data.GetSkillSpeedNormal() end

---Tells the option "Skip Skill Animations Using Confirm".
---@return E_OPTION_COMMON_SELECT_TYPE
function smtvv.system_data.GetSkippingSkillDirection() end

---Tells the option for how strongly the sticks work, 0 to 10.
---@return integer
function smtvv.system_data.GetStickSensitivity() end

---Tells the option "Mitama Appearance (Glory)": how often Nigi Mitama appear.
---@return integer
function smtvv.system_data.GetStrictTricks() end

---Tells the language of the voices, by its number in `E_OPTION_CONTENT_LANGUAGE_TYPE`: 0 for Japanese, 1 for English.
---@return integer
function smtvv.system_data.GetVoiceLanguage() end

---Tells the volume of the voices.
---@return number
function smtvv.system_data.GetVoiceVolume() end

---Tells whether V-Sync is on.
---@return E_OPTION_COMMON_SELECT_TYPE
function smtvv.system_data.GetVSyncType() end

---Tells the option "Type of Auto-Battle" the way an older version of the game had it.
---@return E_OPTION_COMMON_SELECT_TYPE
function smtvv.system_data.GetWeakAutoBattle() end

---Tells whether an add-on was already announced to the player.
---@param Index integer the add-on's number
---@return boolean
function smtvv.system_data.IsAnnoucedDLC(Index) end

---Changes the options back when an add-on is gone.
---@param dlcTag string the add-on's name
---@return boolean changed
function smtvv.system_data.OverrideOptionSettingByDisableDLC(dlcTag) end

---Changes the options an add-on changes when it is new.
---@param dlcTag string the add-on's name
---@return boolean changed
function smtvv.system_data.OverrideOptionSettingByEnableDLC(dlcTag) end

---Notes that all installed add-ons were announced.
function smtvv.system_data.RecordDLCAnnounced() end

---Makes the running game follow the options, as the options window does when it closes.
function smtvv.system_data.RefrectOptionSettingsInMainGame() end

---Makes the running game follow the options only Windows has: resolution, screen, V-Sync, frame rate.
---@param Boot boolean true while the game starts
function smtvv.system_data.RefrectWindowsOptionSettingsInMainGame(Boot) end

---Turns ambient occlusion off for a scene or back to what the player chose.
---@param NewFlag boolean false turns it off
function smtvv.system_data.SetAmbientOcclusionShowFlagInGame(NewFlag) end

---Turns anti-aliasing off for a scene or back to what the player chose.
---@param NewFlag boolean false turns it off
function smtvv.system_data.SetAntiAliasingShowFlagInGame(NewFlag) end

---Chooses the option "Auto-Battle Confirmation".
---@param Type E_OPTION_COMMON_SELECT_TYPE
function smtvv.system_data.SetAutoBattleType(Type) end

---Chooses the option "Battle Cursor Memory".
---@param Type E_OPTION_COMMON_SELECT_TYPE
function smtvv.system_data.SetBattleCursorPositionType(Type) end

---Sets how much faster than usual the battle runs.
---@param Value integer 0 to 10
function smtvv.system_data.SetBattleTempo(Value) end

---Chooses the volume of the music.
---@param Volume number 0 to 1
function smtvv.system_data.SetBGMVolume(Volume) end

---Chooses whether the camera goes back behind the player by itself.
---@param is_auto integer 1 or 0
function smtvv.system_data.SetCameraAutoCentering(is_auto) end

---Chooses the option "Camera Speed" and the speed that belongs to it.
---@param Type integer 0 (very slow) to 5 (fastest), 2 is standard
function smtvv.system_data.SetCameraCtrlSpeed(Type) end

---Chooses whether the camera turns the other way left and right.
---@param reverse integer 1 or 0
function smtvv.system_data.SetCameraReverseLR(reverse) end

---Chooses whether the camera turns the other way up and down.
---@param reverse integer 1 or 0
function smtvv.system_data.SetCameraReverseUD(reverse) end

---Chooses how fast the camera turns.
---@param speed number 1 for the usual speed
function smtvv.system_data.SetCameraSpeed(speed) end

---Chooses the option "Horizontal Camera Controls".
---@param Type integer
function smtvv.system_data.SetCametaInputLR(Type) end

---Chooses whether the controller shakes.
---@param is_vib integer 1 or 0
function smtvv.system_data.SetControllerVibration(is_vib) end

---Changes the difficulty of the game at once.
---@param diff E_GAME_DIFFICULTY such as `"E_GAME_NORMAL"`, which players know as Casual
function smtvv.system_data.SetDifficulty(diff) end

---Chooses the volume of the surroundings.
---@param Volume number 0 to 1
function smtvv.system_data.SetEnvVolume(Volume) end

---Chooses the option "Mitama Appearance (EXP)".
---@param Type integer the option's number
function smtvv.system_data.setExperienceTricks(Type) end

---Chooses how much larger the texts of the messages are than usual.
---@param Size number 0 for the usual size
function smtvv.system_data.SetFontSizeOffset(Size) end

---Notes which slot of the save window was used last.
---@param Index integer the slot
function smtvv.system_data.setLastSelectSlotIndex(Index) end

---Notes whether the player ever beat Lucifer.
---@param flag boolean true for beaten
function smtvv.system_data.SetLuciferDefeated(flag) end

---Chooses the option "Mitama Appearance (Macca)".
---@param Type integer the option's number
function smtvv.system_data.setMakkaTricks(Type) end

---Chooses the volume of everything.
---@param Volume number 0 to 1
function smtvv.system_data.SetMasterVolume(Volume) end

---Chooses the option "Message Speed".
---@param tyep E_OPTION_MESSAGE_SPEED_TYPE
function smtvv.system_data.setMessageSpeedType(tyep) end

---Turns motion blur off for a scene or back to what the player chose.
---@param NewFlag boolean false turns it off
function smtvv.system_data.SetMotionBlurShowFlagInGame(NewFlag) end

---Chooses the option "Minimap Display".
---@param Type E_OPTION_COMMON_SELECT_TYPE
function smtvv.system_data.setMoveDisplayMinimap(Type) end

---Chooses the option "Help Text Display".
---@param Type E_OPTION_COMMON_SELECT_TYPE
function smtvv.system_data.setMoveDisplayOther(Type) end

---Chooses the option "Party Panels Display in the Field".
---@param Type E_OPTION_COMMON_SELECT_TYPE
function smtvv.system_data.setMoveDisplayPanel(Type) end

---Chooses the volume of the sound effects.
---@param Volume number 0 to 1
function smtvv.system_data.SetSEVolume(Volume) end

---Chooses the option "Party Panels Display During Skills".
---@param Type E_OPTION_COMMON_SELECT_TYPE
function smtvv.system_data.SetSkillDisplayPanelType(Type) end

---Chooses how skills are skipped, the way an older version of the game had it.
---@param Type E_OPTION_BATTLE_PRODUCTION_TYPE
function smtvv.system_data.SetSkillShorteningType(Type) end

---Chooses the option "Mitama Appearance (Glory)".
---@param Type integer the option's number
function smtvv.system_data.setStrictTricks(Type) end

---Chooses the language of the voices.
---@param Language integer 0 for Japanese, 1 for English
function smtvv.system_data.SetVoiceLanguage(Language) end

---Chooses the volume of the voices.
---@param Volume number 0 to 1
function smtvv.system_data.SetVoiceVolume(Volume) end
