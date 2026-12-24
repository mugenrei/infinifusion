---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---The skill search window
---@class smtvv.skill_search_sort_window
---@field BPL_SkillSearchWindow_CheckInputAndUpdate GameFunction
---@field BPL_SkillSearchWindow_CheckMouseWheel GameFunction
---@field BPL_SkillSearchWindow_Close GameFunction
---@field BPL_SkillSearchWindow_DecideCurrentSlot GameFunction
---@field BPL_SkillSearchWindow_GetCurrentListNum GameFunction
---@field BPL_SkillSearchWindow_GetCurrentTabIdx GameFunction
---@field BPL_SkillSearchWindow_GetCursorIdx GameFunction
---@field BPL_SkillSearchWindow_GetDecideSkillID GameFunction
---@field BPL_SkillSearchWindow_GetScrollOffset GameFunction
---@field BPL_SkillSearchWindow_IsActiveWindow GameFunction
---@field BPL_SkillSearchWindow_IsEnableMouseWheel GameFunction
---@field BPL_SkillSearchWindow_MoveCursor_Down GameFunction
---@field BPL_SkillSearchWindow_MoveCursor_Up GameFunction
---@field BPL_SkillSearchWindow_MovePage_Down GameFunction
---@field BPL_SkillSearchWindow_MovePage_Up GameFunction
---@field BPL_SkillSearchWindow_Open GameFunction
---@field BPL_SkillSearchWindow_ResetSearchSkillID GameFunction
---@field BPL_SkillSearchWindow_ScrollList GameFunction
---@field BPL_SkillSearchWindow_SetCursorAndOffset GameFunction
---@field BPL_SkillSearchWindow_TabChange GameFunction
---@field BPL_SkillSearchWindow_TabChange_ByIndex GameFunction
smtvv.skill_search_sort_window = {}

---Runs the window for a frame. It has to run every frame while it is open.
---@return boolean IsDecideSkill
---@return boolean IsPressedClose
function smtvv.skill_search_sort_window.BPL_SkillSearchWindow_CheckInputAndUpdate() end

---Scrolls as the player turns the mouse wheel.
---@param IsPlaySE boolean true plays the sound
function smtvv.skill_search_sort_window.BPL_SkillSearchWindow_CheckMouseWheel(IsPlaySE) end

---Closes the window.
---@param IsSkipAnimation boolean true closes it at once
function smtvv.skill_search_sort_window.BPL_SkillSearchWindow_Close(IsSkipAnimation) end

---Chooses the skill the cursor is on.
---@param IsPlaySE boolean true plays the sound
---@return integer DecidedSkillID
function smtvv.skill_search_sort_window.BPL_SkillSearchWindow_DecideCurrentSlot(IsPlaySE) end

---Tells how many skills the open tab has.
---@return integer SkillListNum
function smtvv.skill_search_sort_window.BPL_SkillSearchWindow_GetCurrentListNum() end

---Tells which element's tab is open, from 0.
---@return integer TabIdx
function smtvv.skill_search_sort_window.BPL_SkillSearchWindow_GetCurrentTabIdx() end

---Tells the line the cursor is on, from 0.
---@return integer CursorIdx
function smtvv.skill_search_sort_window.BPL_SkillSearchWindow_GetCursorIdx() end

---Tells the skill that was chosen, or 0.
---@return integer SkillID
function smtvv.skill_search_sort_window.BPL_SkillSearchWindow_GetDecideSkillID() end

---Tells how many lines the list is scrolled.
---@return integer ScrollOffset
function smtvv.skill_search_sort_window.BPL_SkillSearchWindow_GetScrollOffset() end

---Tells whether the window is open and takes the player's keys.
---@return boolean IsActive
function smtvv.skill_search_sort_window.BPL_SkillSearchWindow_IsActiveWindow() end

---Tells whether the mouse wheel scrolls the window now.
---@return boolean IsEnable
function smtvv.skill_search_sort_window.BPL_SkillSearchWindow_IsEnableMouseWheel() end

---Moves the cursor down.
---@param IsPlaySE boolean true plays the sound
function smtvv.skill_search_sort_window.BPL_SkillSearchWindow_MoveCursor_Down(IsPlaySE) end

---Moves the cursor up.
---@param IsPlaySE boolean true plays the sound
function smtvv.skill_search_sort_window.BPL_SkillSearchWindow_MoveCursor_Up(IsPlaySE) end

---Moves the cursor down by a page.
---@param IsPlaySE boolean true plays the sound
function smtvv.skill_search_sort_window.BPL_SkillSearchWindow_MovePage_Down(IsPlaySE) end

---Moves the cursor up by a page.
---@param IsPlaySE boolean true plays the sound
function smtvv.skill_search_sort_window.BPL_SkillSearchWindow_MovePage_Up(IsPlaySE) end

---Opens the window.
---@param IsSkipAnimation boolean true opens it at once
function smtvv.skill_search_sort_window.BPL_SkillSearchWindow_Open(IsSkipAnimation) end

---Forgets the skill that was chosen.
function smtvv.skill_search_sort_window.BPL_SkillSearchWindow_ResetSearchSkillID() end

---Scrolls the list.
---@param InScrollNum integer by how many lines; negative for up
---@param IsPlaySE boolean true plays the sound
function smtvv.skill_search_sort_window.BPL_SkillSearchWindow_ScrollList(InScrollNum, IsPlaySE) end

---Puts the cursor on a line and scrolls the list.
---@param InCursorIdx integer the line, from 0
---@param InScrollOffset integer how many lines it is scrolled
---@param IsISkipListIn boolean true shows the list at once
---@param IsPlaySE boolean true plays the sound
function smtvv.skill_search_sort_window.BPL_SkillSearchWindow_SetCursorAndOffset(InCursorIdx, InScrollOffset, IsISkipListIn, IsPlaySE) end

---Goes to the next or the previous element.
---@param InChangeDirection E_CATEGORY_CURSOR_MOVE_DIRECTION which way
function smtvv.skill_search_sort_window.BPL_SkillSearchWindow_TabChange(InChangeDirection) end

---Goes to an element.
---@param InElementIndex integer its tab, from 0
function smtvv.skill_search_sort_window.BPL_SkillSearchWindow_TabChange_ByIndex(InElementIndex) end
