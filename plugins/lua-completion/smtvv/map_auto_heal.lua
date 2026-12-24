---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Healing on the map with one button
---@class smtvv.map_auto_heal
---@field BPL_CheckNeedAutoHeal GameFunction
---@field BPL_ProcMapAutoHeal GameFunction
smtvv.map_auto_heal = {}

---Tells whether somebody in the party needs healing.
---@return boolean
function smtvv.map_auto_heal.BPL_CheckNeedAutoHeal() end

---Heals the party with the party's own skills, and takes the MP.
---@param Log boolean true writes it into the makers' log
---@return boolean outUseHeal
---@return boolean outHaveRebornSkill
---@return boolean outHaveHPSkill
---@return table[] outResult
function smtvv.map_auto_heal.BPL_ProcMapAutoHeal(Log) end
