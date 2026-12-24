---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---The sort window
---@class smtvv.sort_window2
---@field BPL_SortWindow2_CheckInputCursor GameFunction
---@field BPL_SortWindow2_CheckMouseWheel GameFunction
---@field BPL_SortWindow2_Close GameFunction
---@field BPL_SortWindow2_GetAnimState GameFunction
---@field BPL_SortWindow2_GetAppliedSetting GameFunction
---@field BPL_SortWindow2_GetCtrlActor GameFunction
---@field BPL_SortWindow2_GetCursorIdx GameFunction
---@field BPL_SortWindow2_GetDecideSlot GameFunction
---@field BPL_SortWindow2_GetListNum GameFunction
---@field BPL_SortWindow2_GetScrollOffset GameFunction
---@field BPL_SortWindow2_HideDecideSlot GameFunction
---@field BPL_SortWindow2_IsEnableMouseWheel GameFunction
---@field BPL_SortWindow2_MoveBottom GameFunction
---@field BPL_SortWindow2_MoveCursor_Down GameFunction
---@field BPL_SortWindow2_MoveCursor_Up GameFunction
---@field BPL_SortWindow2_MovePage_Down GameFunction
---@field BPL_SortWindow2_MovePage_Up GameFunction
---@field BPL_SortWindow2_MoveTop GameFunction
---@field BPL_SortWindow2_Open GameFunction
---@field BPL_SortWindow2_ScrollList GameFunction
---@field BPL_SortWindow2_SetCursorAndOffsetIdx GameFunction
---@field BPL_SortWindow2_SetCursorAndOffsetPattern GameFunction
---@field BPL_SortWindow2_SetDecideSlot GameFunction
---@field BPL_SortWindow2_SetMouseHitVisibility GameFunction
---@field BPL_SortWindow2_SetScrollOffsetPattern GameFunction
smtvv.sort_window2 = {}

---Moves the cursor as the player presses. It has to run every frame while the window is open.
---@param IsPlaySE boolean true plays the sound
function smtvv.sort_window2.BPL_SortWindow2_CheckInputCursor(IsPlaySE) end

---Scrolls as the player turns the mouse wheel. It has to run every frame while the window is open.
---@param IsPlaySE boolean true plays the sound
function smtvv.sort_window2.BPL_SortWindow2_CheckMouseWheel(IsPlaySE) end

---Closes the window.
---@param IsSkipAnimation boolean true closes it at once
function smtvv.sort_window2.BPL_SortWindow2_Close(IsSkipAnimation) end

---Tells whether the window is closed, opening, open or closing.
---@return E_SORTWINDOW_ANIM_STATE AnimState
function smtvv.sort_window2.BPL_SortWindow2_GetAnimState() end

---Tells how a list is sorted now, and whether upwards or downwards.
---@param InSortScene E_SORT_WINDOW_SORT_TYPE which list
---@return integer AppliedSetting
---@return E_SORT_WINDOW_SORT_ORDER AppliedOrder
function smtvv.sort_window2.BPL_SortWindow2_GetAppliedSetting(InSortScene) end

---Gives the object that runs the window.
---@return string SortWindowCtrl
function smtvv.sort_window2.BPL_SortWindow2_GetCtrlActor() end

---Tells the line the cursor is on, from 0, or -1.
---@return integer ListIndex
function smtvv.sort_window2.BPL_SortWindow2_GetCursorIdx() end

---Tells the line that is chosen, or -1.
---@return integer ListIndex
function smtvv.sort_window2.BPL_SortWindow2_GetDecideSlot() end

---Tells how many lines the window has.
---@return integer ListNum
function smtvv.sort_window2.BPL_SortWindow2_GetListNum() end

---Tells how many lines the list is scrolled.
---@return integer ScrollOffset
function smtvv.sort_window2.BPL_SortWindow2_GetScrollOffset() end

---Hides the mark on the chosen line.
function smtvv.sort_window2.BPL_SortWindow2_HideDecideSlot() end

---Tells whether the mouse wheel scrolls the window now.
---@return boolean IsEnable
function smtvv.sort_window2.BPL_SortWindow2_IsEnableMouseWheel() end

---Moves the cursor to the last line.
---@param IsPlaySE boolean true plays the sound
function smtvv.sort_window2.BPL_SortWindow2_MoveBottom(IsPlaySE) end

---Moves the cursor down.
---@param IsPlaySE boolean true plays the sound
function smtvv.sort_window2.BPL_SortWindow2_MoveCursor_Down(IsPlaySE) end

---Moves the cursor up.
---@param IsPlaySE boolean true plays the sound
function smtvv.sort_window2.BPL_SortWindow2_MoveCursor_Up(IsPlaySE) end

---Moves the cursor down by a page.
---@param IsPlaySE boolean true plays the sound
function smtvv.sort_window2.BPL_SortWindow2_MovePage_Down(IsPlaySE) end

---Moves the cursor up by a page.
---@param IsPlaySE boolean true plays the sound
function smtvv.sort_window2.BPL_SortWindow2_MovePage_Up(IsPlaySE) end

---Moves the cursor to the first line.
---@param IsPlaySE boolean true plays the sound
function smtvv.sort_window2.BPL_SortWindow2_MoveTop(IsPlaySE) end

---Opens the window for a list.
---@param InSortScene E_SORT_WINDOW_SORT_TYPE which list
---@param InPosType E_SORTWINDOW_POS_TYPE where on the screen
---@param IsSkipAnimation boolean true opens it at once
---@param IsAutoSetupCursor boolean true puts the cursor on the sorting in use
---@param IsAutoSetupDecideSlot boolean true marks the sorting in use
function smtvv.sort_window2.BPL_SortWindow2_Open(InSortScene, InPosType, IsSkipAnimation, IsAutoSetupCursor, IsAutoSetupDecideSlot) end

---Scrolls the list.
---@param InScrollNum integer by how many lines; negative for up
---@param IsPlaySE boolean true plays the sound
function smtvv.sort_window2.BPL_SortWindow2_ScrollList(InScrollNum, IsPlaySE) end

---Puts the cursor on a line and scrolls the list.
---@param InListIndex integer the line, from 0
---@param InScrollOffset integer how many lines it is scrolled
---@param IsInitSetting boolean true while the window opens
---@param IsPlaySE boolean true plays the sound
function smtvv.sort_window2.BPL_SortWindow2_SetCursorAndOffsetIdx(InListIndex, InScrollOffset, IsInitSetting, IsPlaySE) end

---Puts the cursor on a line and scrolls the list by a rule.
---@param InListIndex integer the line, from 0
---@param InScrollOffsetPattern E_SORTWINDOW_SCROLL_OFFSET_PATTERN the rule
---@param IsInitSetting boolean true while the window opens
---@param IsPlaySE boolean true plays the sound
function smtvv.sort_window2.BPL_SortWindow2_SetCursorAndOffsetPattern(InListIndex, InScrollOffsetPattern, IsInitSetting, IsPlaySE) end

---Chooses a line, as the player's Confirm does.
---@param InListIndex integer the line, from 0, or -1 for none
---@param IsSave_SortSetting boolean true remembers how the list is sorted
---@param IsSave_SortOrder boolean true remembers whether upwards or downwards
---@param IsPlaySE boolean true plays the sound
function smtvv.sort_window2.BPL_SortWindow2_SetDecideSlot(InListIndex, IsSave_SortSetting, IsSave_SortOrder, IsPlaySE) end

---Lets the mouse reach the window, or not.
---@param EnableMouseHit boolean true lets it
function smtvv.sort_window2.BPL_SortWindow2_SetMouseHitVisibility(EnableMouseHit) end

---Scrolls the list by a rule.
---@param InOffssetPattern E_SORTWINDOW_SCROLL_OFFSET_PATTERN the rule
function smtvv.sort_window2.BPL_SortWindow2_SetScrollOffsetPattern(InOffssetPattern) end
