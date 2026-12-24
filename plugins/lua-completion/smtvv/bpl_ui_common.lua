---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Lists, numbers and the mouse in menus
---@class smtvv.bpl_ui_common
---@field CalcUseSkillListAnimation GameFunction
---@field GetCursorIndexAtBothEnds GameFunction
---@field GetMouseOvered GameFunction
---@field GetMouseWheelParameter GameFunction
---@field GetNumberItemParam GameFunction
---@field GetNumberParam GameFunction
---@field GetPlayerId GameFunction
---@field IsInsideRectAngle GameFunction
---@field IsNumberDisplay GameFunction
---@field ResetParameterAvailabelFlag GameFunction
---@field SortMouseGetParameter GameFunction
---@field SortMouseIsParameterAvailabel GameFunction
---@field SortMouseLockSortMouse GameFunction
---@field SortMouseSetParameter GameFunction
---@field SortMouseSetParameterAddElement GameFunction
---@field SortMouseUnlockSortMouse GameFunction
---@field StartUseSkillListAnimation GameFunction
---@field StopUseSkillListAnimation GameFunction
smtvv.bpl_ui_common = {}

---Goes on showing a list line by line, one every 1/30 second.
---@param InData table where it is
---@param InDeltaTime number the seconds since the last time
---@return integer
---@return table InData
function smtvv.bpl_ui_common.CalcUseSkillListAnimation(InData, InDeltaTime) end

---Tells how far a list's cursor jumps from one end to the other.
---@param InType integer 0 or 1, for up or down
---@param InIndex integer the cursor's line
---@param InCompareIndex integer the last line
---@return integer
function smtvv.bpl_ui_common.GetCursorIndexAtBothEnds(InType, InIndex, InCompareIndex) end

---Tells whether the pointer is over a part of a window.
---@param Widget string the part
---@return boolean
function smtvv.bpl_ui_common.GetMouseOvered(Widget) end

---Turns how the mouse wheel was turned into a step in a list: 1 for down, -1 for up.
---@param InParameter number how far it was turned
---@return integer
function smtvv.bpl_ui_common.GetMouseWheelParameter(InParameter) end

---Fills digits with a sign, as for "?????".
---@param InMax integer how many
---@param InDigits integer how many digits there are
---@param InItemNo integer the sign's number
---@param inArray integer[] the list they go into
---@return boolean
---@return integer[] inArray
function smtvv.bpl_ui_common.GetNumberItemParam(InMax, InDigits, InItemNo, inArray) end

---Splits a number into digits.
---@param InNumber integer the number
---@param InDigits integer how many digits
---@param inArray integer[] the list they go into
---@return boolean
---@return integer[] inArray
function smtvv.bpl_ui_common.GetNumberParam(InNumber, InDigits, inArray) end

---Gives a number for the player's figure, by an event flag: 368, or 370 in the game it was tried in. What the two mean is not known.
---@return integer
function smtvv.bpl_ui_common.GetPlayerId() end

---Tells whether a point is inside a rectangle.
---@param InRectPosX number the rectangle's middle, from left to right
---@param InRectPosY number the rectangle's middle, from top to bottom
---@param InRectSizeX number its width
---@param InRectSizeY number its height
---@param InPosX number the point, from left to right
---@param InPosY number the point, from top to bottom
---@return boolean
function smtvv.bpl_ui_common.IsInsideRectAngle(InRectPosX, InRectPosY, InRectSizeX, InRectSizeY, InPosX, InPosY) end

---Tells whether a digit of a number is shown, or left out as a zero in front.
---@param InNumber integer the digit
---@param InIndex integer its place
---@param InEndIndex integer the last place
---@param InZeroSpace boolean true leaves zeros in front out
---@param InCheckSpace boolean true when a digit before it is shown
---@return boolean
function smtvv.bpl_ui_common.IsNumberDisplay(InNumber, InIndex, InEndIndex, InZeroSpace, InCheckSpace) end

---Forgets what was remembered.
---@param InData table
---@return boolean
---@return table InData
function smtvv.bpl_ui_common.ResetParameterAvailabelFlag(InData) end

---Gives what was remembered.
---@param InData table
---@param InType integer 0 the line, 1 its place, 2 how far the list is scrolled, 3 the tab
---@return integer
---@return table InData
function smtvv.bpl_ui_common.SortMouseGetParameter(InData, InType) end

---Tells whether something is remembered.
---@param InData table
---@return boolean
---@return table InData
function smtvv.bpl_ui_common.SortMouseIsParameterAvailabel(InData) end

---Lets the mouse choose nothing for now.
---@param InData table
---@return boolean
---@return table InData
function smtvv.bpl_ui_common.SortMouseLockSortMouse(InData) end

---Remembers the line the mouse chose, for the next frame.
---@param InData table
---@param InIndex integer the line's number
---@param InDispIndex integer its place on the screen
---@param InOffsetIndex integer how far the list is scrolled
---@return boolean
---@return table InData
function smtvv.bpl_ui_common.SortMouseSetParameter(InData, InIndex, InDispIndex, InOffsetIndex) end

---Remembers the line and the tab the mouse chose, for the next frame.
---@param InData table
---@param InIndex integer the line's number
---@param InDispIndex integer its place on the screen
---@param InOffsetIndex integer how far the list is scrolled
---@param InElementIndex integer the tab
---@return boolean
---@return table InData
function smtvv.bpl_ui_common.SortMouseSetParameterAddElement(InData, InIndex, InDispIndex, InOffsetIndex, InElementIndex) end

---Lets the mouse choose again.
---@param InData table
---@return boolean
---@return table InData
function smtvv.bpl_ui_common.SortMouseUnlockSortMouse(InData) end

---Starts showing a list line by line.
---@param InData table where it is
---@param InDisplayMax integer how many lines
---@return boolean
---@return table InData
function smtvv.bpl_ui_common.StartUseSkillListAnimation(InData, InDisplayMax) end

---Ends showing a list line by line.
---@param InData table where it is
---@return boolean
---@return table InData
function smtvv.bpl_ui_common.StopUseSkillListAnimation(InData) end
