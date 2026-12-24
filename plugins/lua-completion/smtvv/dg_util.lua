---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Numbers for things in dungeons
---@class smtvv.dg_util
---@field BPL_DG_CalcDataId_ChangeArea GameFunction
---@field BPL_DG_CalcDataId_class GameFunction
---@field BPL_DG_CalcDataId_class2 GameFunction
---@field BPL_DG_CalcDataId_class3 GameFunction
---@field BPL_DG_CalcDataId_m035_obj GameFunction
---@field BPL_DG_CalcDataId_Time GameFunction
smtvv.dg_util = {}

---Gives a way to another area its number.
---@param Actor string the way
function smtvv.dg_util.BPL_DG_CalcDataId_ChangeArea(Actor) end

---Gives a thing its number among those of a class.
---@param Actor string the thing
---@param Class string the class
function smtvv.dg_util.BPL_DG_CalcDataId_class(Actor, Class) end

---Gives a thing its number among those of two classes.
---@param Actor string the thing
---@param Class string the first class
---@param Class2 string the second class
function smtvv.dg_util.BPL_DG_CalcDataId_class2(Actor, Class, Class2) end

---Gives a thing its number among those of three classes.
---@param Actor string the thing
---@param Class string the first class
---@param Class2 string the second class
---@param Class3 string the third class
function smtvv.dg_util.BPL_DG_CalcDataId_class3(Actor, Class, Class2, Class3) end

---Gives a thing of map 35 its number.
---@param Actor string the thing
function smtvv.dg_util.BPL_DG_CalcDataId_m035_obj(Actor) end

---Gives a switch for time its number.
---@param Actor string the switch
function smtvv.dg_util.BPL_DG_CalcDataId_Time(Actor) end
