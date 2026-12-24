---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Places for units on the battlefield
---@class smtvv.battle_place_in_fileld_lib
---@field BattleNewPlaceInField GameFunction
---@field BattleNewPlaceInFieldFree GameFunction
---@field BattlePlaceInFieldGetInfo GameFunction
---@field BattlePlaceInFieldGetPostIndex GameFunction
---@field BattlePlaceInFieldSetPost GameFunction
smtvv.battle_place_in_fileld_lib = {}

---Finds a place for every unit on a battlefield of a kind.
---@param Type E_BTL_FIELD_TYPE the kind of battlefield
---@param unitArray table[] the units and the squares each needs
---@return boolean pFinished
---@return boolean pSuccess
---@return integer[] pResult
function smtvv.battle_place_in_fileld_lib.BattleNewPlaceInField(Type, unitArray) end

---Finds a place for every unit on a grid of a size.
---@param fieldGrid_X integer the squares from left to right
---@param fieldGrid_Y integer the squares from front to back
---@param unitArray table[] the units and the squares each needs
---@param isReplace boolean true may move units to make room
---@return boolean pFinished
---@return boolean pSuccess
---@return integer[] pResult
function smtvv.battle_place_in_fileld_lib.BattleNewPlaceInFieldFree(fieldGrid_X, fieldGrid_Y, unitArray, isReplace) end

---Tells how many squares a unit needs, and how tall it is.
---@param place table the unit
---@return integer vertical
---@return integer horizontal
---@return integer tall
function smtvv.battle_place_in_fileld_lib.BattlePlaceInFieldGetInfo(place) end

---Lists the squares a unit takes when it stands on one.
---@param fieldGrid_X integer the squares from left to right
---@param fieldGrid_Y integer the squares from front to back
---@param place table the unit
---@param postIndex integer the square's number
---@return integer
---@return integer[] pResult
function smtvv.battle_place_in_fileld_lib.BattlePlaceInFieldGetPostIndex(fieldGrid_X, fieldGrid_Y, place, postIndex) end

---Puts a unit onto a square.
---@param fieldGrid_X integer the squares from left to right
---@param fieldGrid_Y integer the squares from front to back
---@param place table the unit
---@param postIndex integer the square's number
---@return boolean
---@return integer[] pResult
function smtvv.battle_place_in_fileld_lib.BattlePlaceInFieldSetPost(fieldGrid_X, fieldGrid_Y, place, postIndex) end
