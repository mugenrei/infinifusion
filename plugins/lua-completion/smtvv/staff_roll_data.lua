---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---The staff roll's text
---@class smtvv.staff_roll_data
---@field CalcMovieTime GameFunction
---@field CalcSpeed GameFunction
---@field CalcStartDataNo GameFunction
---@field GetAddLength GameFunction
---@field GetLeftName GameFunction
---@field GetLineSpace GameFunction
---@field GetNowLength GameFunction
---@field GetNowPosition GameFunction
---@field GetOrganizationName GameFunction
---@field GetRightName GameFunction
---@field GetStaffRollData GameFunction
---@field GetStaffRollDataMax GameFunction
---@field GetStaffRollLength GameFunction
---@field GetTexture GameFunction
---@field GetTitleName GameFunction
smtvv.staff_roll_data = {}

---Tells how many seconds it takes at a speed.
---@param speed number the speed
---@return number
function smtvv.staff_roll_data.CalcMovieTime(speed) end

---Tells how fast it must run to take a time.
---@param sec number the seconds
---@return number
function smtvv.staff_roll_data.CalcSpeed(sec) end

---Tells the first line that is seen at a part of the way, or -1.
---@param Position number the part, 0 to 1
---@param Height number the height of the screen
---@return integer
function smtvv.staff_roll_data.CalcStartDataNo(Position, Height) end

---Tells how much a line adds to the whole length.
---@param ID integer
---@return number
function smtvv.staff_roll_data.GetAddLength(ID) end

---Gives a line's left name.
---@param ID integer
---@return string
function smtvv.staff_roll_data.GetLeftName(ID) end

---Tells the space below a line.
---@param ID integer
---@return number
function smtvv.staff_roll_data.GetLineSpace(ID) end

---Turns a part of the way into a length.
---@param Position number the part, 0 to 1
---@return number
function smtvv.staff_roll_data.GetNowLength(Position) end

---Turns a length into a part of the way.
---@param Length number the length
---@return number
function smtvv.staff_roll_data.GetNowPosition(Length) end

---Gives a line's company or part.
---@param ID integer
---@return string
function smtvv.staff_roll_data.GetOrganizationName(ID) end

---Gives a line's right name.
---@param ID integer
---@return string
function smtvv.staff_roll_data.GetRightName(ID) end

---Gives a line: title, company, the two names, the space below, a picture.
---@param ID integer
---@return table
function smtvv.staff_roll_data.GetStaffRollData(ID) end

---Tells how many lines there are: 911.
---@return integer
function smtvv.staff_roll_data.GetStaffRollDataMax() end

---Tells the whole length.
---@return number
function smtvv.staff_roll_data.GetStaffRollLength() end

---Gives a line's picture, or `nil`.
---@param ID integer
---@return string
function smtvv.staff_roll_data.GetTexture(ID) end

---Gives a line's title.
---@param ID integer
---@return string
function smtvv.staff_roll_data.GetTitleName(ID) end
