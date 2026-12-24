---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Turning to look at something
---@class smtvv.battle_rotation_utilities
---@field ["Find Look at Rotation with UpVec"] GameFunction
---@field ["Find Look at Rotation with UpVec Fix"] GameFunction
---@field ["Find Look at Rotation ZOnly"] GameFunction
---@field ["RInterp To UpVec Considered"] GameFunction
---@field ["RInterp To with UpVec"] GameFunction
---@field ["RInterp To with UpVec Fix"] GameFunction
---@field RotateTransformByAxisAndDeg GameFunction
smtvv.battle_rotation_utilities = {}

---Gives the rotation that looks from one place to another.
---@param Start table the place it looks from
---@param Target table the place it looks at
---@param UpVec table which way is up
---@return table
smtvv.battle_rotation_utilities["Find Look at Rotation with UpVec"] = function(Start, Target, UpVec) end

---Gives the rotation that looks from one place to another, and keeps "up" exact.
---@param Start table the place it looks from
---@param Target table the place it looks at
---@param UpVec table which way is up
---@return table
smtvv.battle_rotation_utilities["Find Look at Rotation with UpVec Fix"] = function(Start, Target, UpVec) end

---Gives the rotation that looks from one place to another, turning only to the side if wanted.
---@param Start table the place it looks from
---@param Target table the place it looks at
---@param UpVec table which way is up
---@param ZOnly boolean true turns only to the side
---@return table
smtvv.battle_rotation_utilities["Find Look at Rotation ZOnly"] = function(Start, Target, UpVec, ZOnly) end

---Turns a step from one rotation to another, with "up" turning along.
---@param Current table the rotation now
---@param Target table the rotation it goes to
---@param Delta_Time number the seconds since the last step
---@param Interp_Speed number how fast
---@return table Return_Value
smtvv.battle_rotation_utilities["RInterp To UpVec Considered"] = function(Current, Target, Delta_Time, Interp_Speed) end

---Turns a step from one rotation to another.
---@param Current table the rotation now
---@param Target table the rotation it goes to
---@param Delta_Time number the seconds since the last step
---@param Interp_Speed number how fast
---@param Up_Vec table which way is up
---@return table Return_Value
smtvv.battle_rotation_utilities["RInterp To with UpVec"] = function(Current, Target, Delta_Time, Interp_Speed, Up_Vec) end

---Turns a step from one rotation to another, and keeps "up" exact.
---@param Current table the rotation now
---@param Target table the rotation it goes to
---@param Delta_Time number the seconds since the last step
---@param Interp_Speed number how fast
---@param Up_Vec table which way is up
---@return table Return_Value
smtvv.battle_rotation_utilities["RInterp To with UpVec Fix"] = function(Current, Target, Delta_Time, Interp_Speed, Up_Vec) end

---Turns a place around an axis.
---@param InTrans table the place
---@param Axis table the axis
---@param Deg number the degrees
---@return table RotatedTrans
function smtvv.battle_rotation_utilities.RotateTransformByAxisAndDeg(InTrans, Axis, Deg) end
