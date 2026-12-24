---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---The staff roll, by its table
---@class smtvv.staff_roll_ctrl
---@field CalcSpeedFromTime GameFunction
---@field CalcStartDataId GameFunction
---@field CalcTimeFromSpeed GameFunction
---@field GetAddLength GameFunction
---@field GetIntervalValue GameFunction
---@field GetLengthFromRate GameFunction
---@field GetOrganizationName GameFunction
---@field GetPersonName GameFunction
---@field GetPositionName GameFunction
---@field GetRateFromLength GameFunction
---@field GetStaffRollData GameFunction
---@field GetStaffRollDataMax GameFunction
---@field GetStaffRollLength GameFunction
---@field GetTextureRef GameFunction
smtvv.staff_roll_ctrl = {}

---Tells how fast it must run to take a time.
---@param FullTime number the seconds
---@return number Speed
function smtvv.staff_roll_ctrl.CalcSpeedFromTime(FullTime) end

---Tells the first line that is seen at a length.
---@param StartLength number the length
---@param WindowHeight number the height of the screen
---@return integer StartId
function smtvv.staff_roll_ctrl.CalcStartDataId(StartLength, WindowHeight) end

---Tells how many seconds it takes at a speed.
---@param Speed number the speed
---@return number FullTime
function smtvv.staff_roll_ctrl.CalcTimeFromSpeed(Speed) end

---Tells how much a line adds to the whole length.
---@param Id integer
---@param RevLength number what is taken off
---@return number Length
function smtvv.staff_roll_ctrl.GetAddLength(Id, RevLength) end

---Tells the space below a line.
---@param Id integer
---@return number Interval
function smtvv.staff_roll_ctrl.GetIntervalValue(Id) end

---Turns a part of the way into a length.
---@param Rate number the part, 0 to 1
---@return number Length
function smtvv.staff_roll_ctrl.GetLengthFromRate(Rate) end

---Gives a line's company or part.
---@param Id integer
---@return string OrganizationName
function smtvv.staff_roll_ctrl.GetOrganizationName(Id) end

---Gives a line's two names.
---@param Id integer
---@return string PersonName_1
---@return string PersonName_2
function smtvv.staff_roll_ctrl.GetPersonName(Id) end

---Gives a line's title.
---@param Id integer
---@return string PositionName
function smtvv.staff_roll_ctrl.GetPositionName(Id) end

---Turns a length into a part of the way, 0 to 1.
---@param Length number the length
---@return number Rate
function smtvv.staff_roll_ctrl.GetRateFromLength(Length) end

---Gives a line.
---@param Id integer
---@return table RetData
function smtvv.staff_roll_ctrl.GetStaffRollData(Id) end

---Tells how many lines there are.
---@return integer RetMax
function smtvv.staff_roll_ctrl.GetStaffRollDataMax() end

---Tells the whole length.
---@return number Length
function smtvv.staff_roll_ctrl.GetStaffRollLength() end

---Gives a line's picture, or `nil`.
---@param Id integer
---@return string TextureRef
function smtvv.staff_roll_ctrl.GetTextureRef(Id) end
