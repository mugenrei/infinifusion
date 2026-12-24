---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Signs of keys and buttons
---@class smtvv.button_help_data
---@field GetActionMappingIconType_ByRichTextTag GameFunction
---@field GetBtnHelpKeyList_ByMappingEnum GameFunction
---@field GetBtnHelpMaxNum GameFunction
---@field GetBtnHelpSortOrder_ByMappingEnum GameFunction
---@field GetBtnHelpTexUV_ByMappingEnum GameFunction
---@field GetBtnIconWidgetSize_ByRichTextTag GameFunction
---@field GetButtonHelpMessage GameFunction
---@field GetExternalFontTexUV_ByMappingEnum GameFunction
---@field GetKeyboardHelpSsPlayerFrame GameFunction
---@field GetKeyboardHelpText_ByMappingEnum GameFunction
---@field GetKeyboardHelpText_ByRichTextTag GameFunction
---@field GetKeyboardIconDispNum_ByRichTextTag GameFunction
---@field GetKeyboardIconTextFont GameFunction
---@field GetKeyboardIconTexUV GameFunction
---@field GetMouseIconType_ByFKey GameFunction
---@field GetMouseIconType_ByRichTextTag GameFunction
---@field GetPadBtnTexture_ByOptionSetting GameFunction
---@field GetPadBtnTexturePath_ByOptionSetting GameFunction
---@field IsAxisMapping_ByMappingEnum GameFunction
---@field IsExternalFontKey GameFunction
---@field IsKeyboardIconDraw_ByRichTextTag GameFunction
---@field OnClickedBtnHelpFunc GameFunction
smtvv.button_help_data = {}

---Tells what a tag of a text stands for.
---@param InTagName string the tag in the text
---@return E_BTN_HELP_MAPPING_KEY_TYPE
function smtvv.button_help_data.GetActionMappingIconType_ByRichTextTag(InTagName) end

---Lists the keys of something in the button help.
---@param InMappingType E_BTN_HELP_MAPPING_KEY_TYPE what in the button help
---@param IsGamePad boolean true for the controller, false for keyboard and mouse
---@return table[]
function smtvv.button_help_data.GetBtnHelpKeyList_ByMappingEnum(InMappingType, IsGamePad) end

---Tells how many buttons fit: 12 in the flat button help, 3 in the upright one.
---@param InDirection E_BTN_HELP_DIR
---@return integer
function smtvv.button_help_data.GetBtnHelpMaxNum(InDirection) end

---Tells where something stands in the button help.
---@param InDirection E_BTN_HELP_DIR the flat button help or the upright one
---@param InMappingType E_BTN_HELP_MAPPING_KEY_TYPE what in the button help
---@return integer
function smtvv.button_help_data.GetBtnHelpSortOrder_ByMappingEnum(InDirection, InMappingType) end

---Tells which part of the picture stands for something in the button help.
---@param InMappingType E_BTN_HELP_MAPPING_KEY_TYPE what in the button help
---@return table
function smtvv.button_help_data.GetBtnHelpTexUV_ByMappingEnum(InMappingType) end

---Tells how large the sign for a tag of a text is.
---@param InTagName string the tag in the text
---@param IsGamePad boolean true for the controller, false for keyboard and mouse
---@param InIconSize integer how large the sign is
---@return table
function smtvv.button_help_data.GetBtnIconWidgetSize_ByRichTextTag(InTagName, IsGamePad, InIconSize) end

---Gives one of the button help's words in the player's language, such as "Confirm".
---@param InMsgtype E_BTN_HELP_MSG_TYPE
---@return string
function smtvv.button_help_data.GetButtonHelpMessage(InMsgtype) end

---Tells which part of the picture stands for a key that is drawn with a letter.
---@param InKey table the key
---@return table
function smtvv.button_help_data.GetExternalFontTexUV_ByMappingEnum(InKey) end

---Tells which frames of the drawn window show the keys of a tag.
---@param InTagName string the tag in the text
---@param InIconSize integer the size of the sign: 32, 36 or 40
---@return integer[]
function smtvv.button_help_data.GetKeyboardHelpSsPlayerFrame(InTagName, InIconSize) end

---Lists the letters or words of the keys for something in the button help.
---@param InMappingType E_BTN_HELP_MAPPING_KEY_TYPE what in the button help
---@return string[]
function smtvv.button_help_data.GetKeyboardHelpText_ByMappingEnum(InMappingType) end

---Lists the letters or words of the keys for a tag of a text.
---@param InTagName string the tag in the text
---@return string[]
function smtvv.button_help_data.GetKeyboardHelpText_ByRichTextTag(InTagName) end

---Tells how many keys a tag of a text shows.
---@param InTagName string the tag in the text
---@return integer
function smtvv.button_help_data.GetKeyboardIconDispNum_ByRichTextTag(InTagName) end

---Gives the font of a key's letter.
---@param InIconSize integer the size of the sign: 32, 36 or 40
---@return table
function smtvv.button_help_data.GetKeyboardIconTextFont(InIconSize) end

---Tells which parts of the picture make up a key of a size.
---@param InIconSize E_BTN_ICON_SIZE how large the sign is
---@return integer[]
function smtvv.button_help_data.GetKeyboardIconTexUV(InIconSize) end

---Tells which picture of the mouse stands for a key.
---@param InKey table the key
---@return E_BTN_HELP_MOUSE_ICON_TYPE
function smtvv.button_help_data.GetMouseIconType_ByFKey(InKey) end

---Tells which picture of the mouse stands for a tag of a text.
---@param InTagName string the tag in the text
---@return E_BTN_HELP_MOUSE_ICON_TYPE
function smtvv.button_help_data.GetMouseIconType_ByRichTextTag(InTagName) end

---Gives the picture with the signs of a controller, by the option "Button Icon Settings".
---@param InIconType E_OPTION_CONTENT_BUTTON_ICON_TYPE which signs
---@param InIconSize E_BTN_ICON_SIZE how large the sign is
---@return string
function smtvv.button_help_data.GetPadBtnTexture_ByOptionSetting(InIconType, InIconSize) end

---Gives the path of the picture with the signs of a controller, by the option "Button Icon Settings".
---@param InIconType E_OPTION_CONTENT_BUTTON_ICON_TYPE which signs
---@param InIconSize E_BTN_ICON_SIZE how large the sign is
---@return string
function smtvv.button_help_data.GetPadBtnTexturePath_ByOptionSetting(InIconType, InIconSize) end

---Tells whether something in the button help is an axis and not an action.
---@param InMappingType E_BTN_HELP_MAPPING_KEY_TYPE what in the button help
---@return boolean
function smtvv.button_help_data.IsAxisMapping_ByMappingEnum(InMappingType) end

---Tells whether a key's sign is drawn with a letter and not a picture.
---@param InKey table the key
---@return boolean
function smtvv.button_help_data.IsExternalFontKey(InKey) end

---Tells whether a tag of a text shows a key now and not a controller's button.
---@param InTagName string the tag in the text
---@return boolean
function smtvv.button_help_data.IsKeyboardIconDraw_ByRichTextTag(InTagName) end

---Does what a button of the button help stands for, after a click on it.
---@param InMappingType E_BTN_HELP_MAPPING_KEY_TYPE what in the button help
---@param InIconIdx integer which of its signs was clicked, from 0
---@return boolean
function smtvv.button_help_data.OnClickedBtnHelpFunc(InMappingType, InIconIdx) end
