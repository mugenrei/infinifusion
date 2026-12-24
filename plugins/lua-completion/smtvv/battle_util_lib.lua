---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---More small questions
---@class smtvv.battle_util_lib
---@field ClearBstCountAll GameFunction
---@field GetBadStatus GameFunction
---@field GetMagatsuhiGauge GameFunction
---@field IsBossRushChallengeMode GameFunction
---@field MakeBstArray GameFunction
---@field SetMagatsuhiDevils GameFunction
smtvv.battle_util_lib = {}

---A help for the makers; it does nothing in the retail game.
function smtvv.battle_util_lib.ClearBstCountAll() end

---Tells which ailment counts when somebody has several.
---@param inBst integer the ailments, one bit for each
---@return E_BAD_STATUS
function smtvv.battle_util_lib.GetBadStatus(inBst) end

---Tells how full the Magatsuhi gauge is, 0 to 100.
---@return integer
function smtvv.battle_util_lib.GetMagatsuhiGauge() end

---Tells whether this is a battle in the virtual trainer's Challenge Mode. The enemies' choices ask for it.
---@return boolean
function smtvv.battle_util_lib.IsBossRushChallengeMode() end

---Turns ailments into a list of them.
---@param inBst integer the ailments, one bit for each
---@return E_BAD_STATUS[]
function smtvv.battle_util_lib.MakeBstArray(inBst) end

---Draws which enemies of an ordinary battle are Magatsuhi demons: [the chances](https://mugenrei.com/infinifusion/#/game/rules/battle?id=magatsuhi-demons).
---@param DescData table the battle's description
---@param UseData integer 0 in all of the game's calls
---@return table DescData
function smtvv.battle_util_lib.SetMagatsuhiDevils(DescData, UseData) end
