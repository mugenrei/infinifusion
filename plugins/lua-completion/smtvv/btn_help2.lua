---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---The button help
---@class smtvv.btn_help2
---@field BtnHelp_AddWidgetToNormalViewport GameFunction
---@field BtnHelp_CancelReserveColors GameFunction
---@field BtnHelp_Change GameFunction
---@field BtnHelp_Change_Manual GameFunction
---@field BtnHelp_Close GameFunction
---@field BtnHelp_Close_All GameFunction
---@field BtnHelp_GetActiveColor_byEnum GameFunction
---@field BtnHelp_GetAnimState GameFunction
---@field BtnHelp_GetTextByEnum GameFunction
---@field BtnHelp_GetVisibility GameFunction
---@field BtnHelp_Open GameFunction
---@field BtnHelp_Open_AsChildOfCanvas GameFunction
---@field BtnHelp_SetActiveColor_byEnum GameFunction
---@field BtnHelp_SetActiveColor_byIdx GameFunction
---@field BtnHelp_SetActiveColor_Reserve GameFunction
---@field BtnHelp_SetActiveColors_All GameFunction
---@field BtnHelp_SetActiveColors_byEnum GameFunction
---@field BtnHelp_SetActiveColors_byIdx GameFunction
---@field BtnHelp_SetActiveColors_Reserve GameFunction
---@field BtnHelp_SetHoldEffect_All GameFunction
---@field BtnHelp_SetHoldEffect_byEnum GameFunction
---@field BtnHelp_SetHoldEffect_byIdx GameFunction
---@field BtnHelp_SetIconMode GameFunction
---@field BtnHelp_SetInfo_Manual GameFunction
---@field BtnHelp_SetInfo_Preset GameFunction
---@field BtnHelp_SetPosType GameFunction
---@field BtnHelp_SetVisibility GameFunction
---@field BtnHelp_SkipAnim GameFunction
smtvv.btn_help2 = {}

---Puts the button help straight onto the screen, without the game's order of windows.
---@param InDirectionType E_BTN_HELP_DIR 0 for the flat button help, 1 for the upright one
function smtvv.btn_help2.BtnHelp_AddWidgetToNormalViewport(InDirectionType) end

---Forgets the colours kept for the next change.
---@param InDirectionType E_BTN_HELP_DIR 0 for the flat button help, 1 for the upright one
function smtvv.btn_help2.BtnHelp_CancelReserveColors(InDirectionType) end

---Shows other buttons, from one of the game's sets.
---@param InDirectionType E_BTN_HELP_DIR 0 for the flat button help, 1 for the upright one
---@param InPositionType E_BTN_HELP_POS_TYPE where on the screen
---@param InHelpPattern E_BTN_HELP_SET which set
---@param CloseOtherHelp boolean true hides the other button help
---@param SkipAnimation boolean true changes at once
---@param ResetNowColor boolean true gives the buttons shown now their usual colour
---@param ResetReserveColor boolean true forgets the colours kept for the next ones
---@param ResetHoldEffect boolean
function smtvv.btn_help2.BtnHelp_Change(InDirectionType, InPositionType, InHelpPattern, CloseOtherHelp, SkipAnimation, ResetNowColor, ResetReserveColor, ResetHoldEffect) end

---Shows other buttons, from a list.
---@param InDirectionType E_BTN_HELP_DIR 0 for the flat button help, 1 for the upright one
---@param InPositionType E_BTN_HELP_POS_TYPE where on the screen
---@param InHelpInfo table[] the buttons and their words
---@param CloseOtherHelp boolean true hides the other button help
---@param SkipAnimation boolean true changes at once
---@param ResetNowColor boolean true gives the buttons shown now their usual colour
---@param ResetReserveColor boolean true forgets the colours kept for the next ones
---@param ResetHoldEffect boolean
---@return table[] InHelpInfo
function smtvv.btn_help2.BtnHelp_Change_Manual(InDirectionType, InPositionType, InHelpInfo, CloseOtherHelp, SkipAnimation, ResetNowColor, ResetReserveColor, ResetHoldEffect) end

---Hides the button help.
---@param InDirectionType E_BTN_HELP_DIR 0 for the flat button help, 1 for the upright one
---@param SkipAnimation boolean true hides it at once
function smtvv.btn_help2.BtnHelp_Close(InDirectionType, SkipAnimation) end

---Hides both button helps.
---@param SkipAnimation boolean true hides them at once
function smtvv.btn_help2.BtnHelp_Close_All(SkipAnimation) end

---Tells whether the button of an action is bright.
---@param InDirectionType E_BTN_HELP_DIR 0 for the flat button help, 1 for the upright one
---@param InTargetMapping E_BTN_HELP_MAPPING_KEY_TYPE the action
---@return boolean IsActive
function smtvv.btn_help2.BtnHelp_GetActiveColor_byEnum(InDirectionType, InTargetMapping) end

---Tells whether the button help is hidden, coming, shown or going.
---@param InDirectionType E_BTN_HELP_DIR 0 for the flat button help, 1 for the upright one
---@return E_BTN_HELP_UI_STATE AnimState
function smtvv.btn_help2.BtnHelp_GetAnimState(InDirectionType) end

---Gives one of the button help's words in the player's language, such as "Confirm".
---@param InMsgEnum E_BTN_HELP_MSG_TYPE which word
---@return string HelpText
function smtvv.btn_help2.BtnHelp_GetTextByEnum(InMsgEnum) end

---Tells whether the button help is shown.
---@param InDirectionType E_BTN_HELP_DIR 0 for the flat button help, 1 for the upright one
---@return boolean IsVisible
function smtvv.btn_help2.BtnHelp_GetVisibility(InDirectionType) end

---Shows the button help.
---@param InDirectionType E_BTN_HELP_DIR 0 for the flat button help, 1 for the upright one
---@param InPositionType E_BTN_HELP_POS_TYPE where on the screen
---@param SkipAnimation boolean true shows it at once
function smtvv.btn_help2.BtnHelp_Open(InDirectionType, InPositionType, SkipAnimation) end

---Shows the button help inside another window.
---@param InDirectionType E_BTN_HELP_DIR 0 for the flat button help, 1 for the upright one
---@param InPositionType E_BTN_HELP_POS_TYPE where on the screen
---@param SkipAnimation boolean true shows it at once
---@param InCanvasPanel string the part of the window it goes into
---@return string InCanvasPanel
function smtvv.btn_help2.BtnHelp_Open_AsChildOfCanvas(InDirectionType, InPositionType, SkipAnimation, InCanvasPanel) end

---Makes the button of an action bright or grey.
---@param InDirectionType E_BTN_HELP_DIR 0 for the flat button help, 1 for the upright one
---@param InTargetMapping E_BTN_HELP_MAPPING_KEY_TYPE the action
---@param IsActiveColor boolean true for bright
function smtvv.btn_help2.BtnHelp_SetActiveColor_byEnum(InDirectionType, InTargetMapping, IsActiveColor) end

---Makes a button bright or grey.
---@param InDirectionType E_BTN_HELP_DIR 0 for the flat button help, 1 for the upright one
---@param InBtnHelpIndex integer its place in the row, from 0
---@param IsActiveColor boolean true for bright
function smtvv.btn_help2.BtnHelp_SetActiveColor_byIdx(InDirectionType, InBtnHelpIndex, IsActiveColor) end

---Keeps a button's colour for the next change of the buttons.
---@param InDirectionType E_BTN_HELP_DIR 0 for the flat button help, 1 for the upright one
---@param InBtnHelpIndex integer its place in the row, from 0
---@param IsActiveColor boolean true for bright
function smtvv.btn_help2.BtnHelp_SetActiveColor_Reserve(InDirectionType, InBtnHelpIndex, IsActiveColor) end

---Makes all buttons bright or grey.
---@param InDirectionType E_BTN_HELP_DIR 0 for the flat button help, 1 for the upright one
---@param IsActive boolean true for bright
function smtvv.btn_help2.BtnHelp_SetActiveColors_All(InDirectionType, IsActive) end

---Makes the buttons of several actions bright or grey.
---@param InDirectionType E_BTN_HELP_DIR 0 for the flat button help, 1 for the upright one
---@param InActiveColorInfo table[] for each the action and whether it is bright
function smtvv.btn_help2.BtnHelp_SetActiveColors_byEnum(InDirectionType, InActiveColorInfo) end

---Makes several buttons bright or grey.
---@param InDirectionType E_BTN_HELP_DIR 0 for the flat button help, 1 for the upright one
---@param InActiveColorInfo table[] for each its place in the row and whether it is bright
---@return table[] InActiveColorInfo
function smtvv.btn_help2.BtnHelp_SetActiveColors_byIdx(InDirectionType, InActiveColorInfo) end

---Keeps several buttons' colours for the next change of the buttons.
---@param InDirectionType E_BTN_HELP_DIR 0 for the flat button help, 1 for the upright one
---@param InReserveColorInfo table[] for each its place in the row and whether it is bright
---@return table[] InReserveColorInfo
function smtvv.btn_help2.BtnHelp_SetActiveColors_Reserve(InDirectionType, InReserveColorInfo) end

---Lets all buttons look pressed, or not.
---@param InDirectionType E_BTN_HELP_DIR 0 for the flat button help, 1 for the upright one
---@param IsHold boolean true for pressed
function smtvv.btn_help2.BtnHelp_SetHoldEffect_All(InDirectionType, IsHold) end

---Lets the button of an action look pressed, or not.
---@param InDirectionType E_BTN_HELP_DIR 0 for the flat button help, 1 for the upright one
---@param TargetMapping E_BTN_HELP_MAPPING_KEY_TYPE the action
---@param IsHold boolean true for pressed
function smtvv.btn_help2.BtnHelp_SetHoldEffect_byEnum(InDirectionType, TargetMapping, IsHold) end

---Lets a button look pressed, or not.
---@param InDirectionType E_BTN_HELP_DIR 0 for the flat button help, 1 for the upright one
---@param HelpIndex integer its place in the row, from 0
---@param IsHold boolean true for pressed
function smtvv.btn_help2.BtnHelp_SetHoldEffect_byIdx(InDirectionType, HelpIndex, IsHold) end

---Chooses whether the signs are those of a controller or of a keyboard.
---@param IsGamePad boolean true for a controller
function smtvv.btn_help2.BtnHelp_SetIconMode(IsGamePad) end

---Sets the buttons from a list, before they are shown.
---@param InDirectionType E_BTN_HELP_DIR 0 for the flat button help, 1 for the upright one
---@param InHelpInfo table[] the buttons and their words
function smtvv.btn_help2.BtnHelp_SetInfo_Manual(InDirectionType, InHelpInfo) end

---Sets the buttons to one of the game's sets, before they are shown.
---@param InDirectionType E_BTN_HELP_DIR 0 for the flat button help, 1 for the upright one
---@param InHelpPattern E_BTN_HELP_SET which set
function smtvv.btn_help2.BtnHelp_SetInfo_Preset(InDirectionType, InHelpPattern) end

---Sets where the button help is.
---@param InDirectionType E_BTN_HELP_DIR 0 for the flat button help, 1 for the upright one
---@param InPositionType E_BTN_HELP_POS_TYPE where on the screen
function smtvv.btn_help2.BtnHelp_SetPosType(InDirectionType, InPositionType) end

---Shows or hides the button help, and keeps its buttons.
---@param InDirectionType E_BTN_HELP_DIR 0 for the flat button help, 1 for the upright one
---@param IsVisible boolean true shows it
function smtvv.btn_help2.BtnHelp_SetVisibility(InDirectionType, IsVisible) end

---Ends the coming or going of the button help at once.
---@param InDirectionType E_BTN_HELP_DIR 0 for the flat button help, 1 for the upright one
function smtvv.btn_help2.BtnHelp_SkipAnim(InDirectionType) end
