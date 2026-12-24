---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---The tutorial window
---@class smtvv.tutorial_window_ctrl2
---@field BPL_TutorialWIndow2_CheckInputAndUpdateScroll GameFunction
---@field BPL_TutorialWIndow2_Close GameFunction
---@field BPL_TutorialWIndow2_GetAnimState GameFunction
---@field BPL_TutorialWIndow2_GetScrollState GameFunction
---@field BPL_TutorialWIndow2_IsClickedByMouse GameFunction
---@field BPL_TutorialWIndow2_IsNeedAmuletTutorial GameFunction
---@field BPL_TutorialWIndow2_Move_Bottom GameFunction
---@field BPL_TutorialWIndow2_Move_Top GameFunction
---@field BPL_TutorialWIndow2_Open GameFunction
---@field BPL_TutorialWIndow2_Page_Down GameFunction
---@field BPL_TutorialWIndow2_Page_Up GameFunction
---@field BPL_TutorialWIndow2_Scroll_Down GameFunction
---@field BPL_TutorialWIndow2_Scroll_Up GameFunction
---@field BPL_TutorialWIndow2_SetInfo_AmuletMsg GameFunction
---@field BPL_TutorialWIndow2_SetInfo_ApplyDLC GameFunction
---@field BPL_TutorialWIndow2_SetInfo_BenefitDevil GameFunction
---@field BPL_TutorialWIndow2_SetInfo_BenefitItem GameFunction
---@field BPL_TutorialWIndow2_SetInfo_IconHelp GameFunction
---@field BPL_TutorialWIndow2_SetInfo_InvalidDLC GameFunction
---@field BPL_TutorialWIndow2_SetInfo_MimanReward GameFunction
---@field BPL_TutorialWIndow2_SetInfo_PresetPattern GameFunction
---@field BPL_TutorialWIndow2_SetInfo_ReleasedKamui GameFunction
---@field BPL_TutorialWIndow2_SetMainText_byID GameFunction
---@field BPL_TutorialWIndow2_SetMainText_byLabel GameFunction
---@field BPL_TutorialWIndow2_SetScrollOffset GameFunction
---@field BPL_TutorialWIndow2_SetTextJustification GameFunction
---@field BPL_TutorialWIndow2_SetTitle_byID GameFunction
---@field BPL_TutorialWIndow2_SetTitle_byLabel GameFunction
smtvv.tutorial_window_ctrl2 = {}

---Lets the player scroll the text. It has to run every frame while the window is open.
---@param IsPlaySE boolean true plays the sound
function smtvv.tutorial_window_ctrl2.BPL_TutorialWIndow2_CheckInputAndUpdateScroll(IsPlaySE) end

---Closes the window.
---@param IsPlaySE boolean true plays the sound
---@param IsSkipAnimation boolean true closes it at once
function smtvv.tutorial_window_ctrl2.BPL_TutorialWIndow2_Close(IsPlaySE, IsSkipAnimation) end

---Tells whether the window is closed, opening, open or closing.
---@return E_TutorialWindow_WidgetState AnimState
function smtvv.tutorial_window_ctrl2.BPL_TutorialWIndow2_GetAnimState() end

---Tells whether the text is too long for the window, and how far it is scrolled, 0 to 1.
---@return boolean IsRequiredScroll
---@return number ScrollPosRate
function smtvv.tutorial_window_ctrl2.BPL_TutorialWIndow2_GetScrollState() end

---Tells whether the player clicked the window's button.
---@return boolean IsClicked
function smtvv.tutorial_window_ctrl2.BPL_TutorialWIndow2_IsClickedByMouse() end

---Tells whether a new Talisman still has to be explained.
---@param NowGetAmuletType E_AmuletTutorial_MsgType which Talisman
---@return boolean IsNeedTutorial
---@return boolean IsReifu
function smtvv.tutorial_window_ctrl2.BPL_TutorialWIndow2_IsNeedAmuletTutorial(NowGetAmuletType) end

---Scrolls to the end.
---@param IsPlaySE boolean true plays the sound
function smtvv.tutorial_window_ctrl2.BPL_TutorialWIndow2_Move_Bottom(IsPlaySE) end

---Scrolls to the start.
---@param IsPlaySE boolean true plays the sound
function smtvv.tutorial_window_ctrl2.BPL_TutorialWIndow2_Move_Top(IsPlaySE) end

---Opens the window.
---@param InWidgetPrio E_WIDGET_PRIO how far in front it is; the game uses 19 and 27
---@param IsPlaySE boolean true plays the sound
---@param IsSkipAnimation boolean true opens it at once
---@param IsDrawBlackCurtain boolean true makes the rest of the screen darker
---@param IsEscClose boolean true lets the Escape key close it
function smtvv.tutorial_window_ctrl2.BPL_TutorialWIndow2_Open(InWidgetPrio, IsPlaySE, IsSkipAnimation, IsDrawBlackCurtain, IsEscClose) end

---Scrolls down by a page.
---@param IsPlaySE boolean true plays the sound
function smtvv.tutorial_window_ctrl2.BPL_TutorialWIndow2_Page_Down(IsPlaySE) end

---Scrolls up by a page.
---@param IsPlaySE boolean true plays the sound
function smtvv.tutorial_window_ctrl2.BPL_TutorialWIndow2_Page_Up(IsPlaySE) end

---Scrolls down by a line.
---@param IsPlaySE boolean true plays the sound
function smtvv.tutorial_window_ctrl2.BPL_TutorialWIndow2_Scroll_Down(IsPlaySE) end

---Scrolls up by a line.
---@param IsPlaySE boolean true plays the sound
function smtvv.tutorial_window_ctrl2.BPL_TutorialWIndow2_Scroll_Up(IsPlaySE) end

---Sets title and text to the ones for a new Talisman.
---@param InAmuletType E_AmuletTutorial_MsgType which Talisman
function smtvv.tutorial_window_ctrl2.BPL_TutorialWIndow2_SetInfo_AmuletMsg(InAmuletType) end

---Sets title and text to the add-ons that are new.
---@param InContentsMsgLabel string[] the labels of their lines
function smtvv.tutorial_window_ctrl2.BPL_TutorialWIndow2_SetInfo_ApplyDLC(InContentsMsgLabel) end

---Sets title and text to the demons a finished game gives.
---@param InTitleLabel string the title's label
---@param InDevilMsgList table the demons
function smtvv.tutorial_window_ctrl2.BPL_TutorialWIndow2_SetInfo_BenefitDevil(InTitleLabel, InDevilMsgList) end

---Sets title and text to the items a finished game gives.
---@param InTitleLabel string the title's label
---@param InItemMsgList table the items
function smtvv.tutorial_window_ctrl2.BPL_TutorialWIndow2_SetInfo_BenefitItem(InTitleLabel, InItemMsgList) end

---Sets title and text to the ones that explain the icons.
function smtvv.tutorial_window_ctrl2.BPL_TutorialWIndow2_SetInfo_IconHelp() end

---Sets title and text to the add-ons that are gone.
---@param InContentsMsgLabel string[] the labels of their lines
function smtvv.tutorial_window_ctrl2.BPL_TutorialWIndow2_SetInfo_InvalidDLC(InContentsMsgLabel) end

---Sets title and text to the rewards for the Miman.
function smtvv.tutorial_window_ctrl2.BPL_TutorialWIndow2_SetInfo_MimanReward() end

---Sets title and text to one of the game's tutorials.
---@param InEnumPattern E_TUTORIAL_WINDOW_MESSAGE_TYPE which one
function smtvv.tutorial_window_ctrl2.BPL_TutorialWIndow2_SetInfo_PresetPattern(InEnumPattern) end

---Sets title and text to the list of Miracles that can be learned now.
---@param IsOpenedByEvent boolean true when the story opened them
---@param InEventMsgLabel string the label of the line above them, or "None"
---@param InOpenedKamuiID integer[] the Miracles' numbers, as in [the list](https://mugenrei.com/infinifusion/#/ids/miracles)
function smtvv.tutorial_window_ctrl2.BPL_TutorialWIndow2_SetInfo_ReleasedKamui(IsOpenedByEvent, InEventMsgLabel, InOpenedKamuiID) end

---Sets the text from a message file.
---@param InMessageAsset string the message file, such as `TutorialWindow`
---@param InMessageID integer the message's number in it
function smtvv.tutorial_window_ctrl2.BPL_TutorialWIndow2_SetMainText_byID(InMessageAsset, InMessageID) end

---Sets the text from a message file.
---@param InMessageAsset string the message file, such as `TutorialWindow`
---@param InMessageLabel string the message's label, such as "E_TUTORIAL_WINDOW_MOONQUEST_MSG"
function smtvv.tutorial_window_ctrl2.BPL_TutorialWIndow2_SetMainText_byLabel(InMessageAsset, InMessageLabel) end

---Scrolls to a line.
---@param InScrollOffset integer the line, from 0
---@param IsPlaySE boolean true plays the sound
function smtvv.tutorial_window_ctrl2.BPL_TutorialWIndow2_SetScrollOffset(InScrollOffset, IsPlaySE) end

---Sets whether the text stands left, in the middle or right.
---@param InJustification ETextJustify
function smtvv.tutorial_window_ctrl2.BPL_TutorialWIndow2_SetTextJustification(InJustification) end

---Sets the title from a message file.
---@param InMessageAsset string the message file, such as `TutorialWindow`
---@param InMessageID integer the message's number in it
function smtvv.tutorial_window_ctrl2.BPL_TutorialWIndow2_SetTitle_byID(InMessageAsset, InMessageID) end

---Sets the title from a message file.
---@param InMessageAsset string the message file, such as `TutorialWindow`
---@param InMessageLabel string the message's label, such as "E_TUTORIAL_WINDOW_MOONQUEST_TITLE"
function smtvv.tutorial_window_ctrl2.BPL_TutorialWIndow2_SetTitle_byLabel(InMessageAsset, InMessageLabel) end
