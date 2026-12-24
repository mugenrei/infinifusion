---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---The makers' healing
---@class smtvv.camp_debug
---@field CampDebug_AddNkmHp GameFunction
---@field CampDebug_AddNkmMp GameFunction
---@field CampDebug_AddPlayerHp GameFunction
---@field CampDebug_AddPlayerMp GameFunction
---@field CampDebug_AllCure GameFunction
smtvv.camp_debug = {}

---Adds to a demon's HP.
---@param NkmIndex integer the demon's place in the party's data, 0 to 29
---@param Add integer how many; negative takes away
function smtvv.camp_debug.CampDebug_AddNkmHp(NkmIndex, Add) end

---Adds to a demon's MP.
---@param NkmIndex integer the demon's place in the party's data, 0 to 29
---@param Add integer how many; negative takes away
function smtvv.camp_debug.CampDebug_AddNkmMp(NkmIndex, Add) end

---Adds to the player's HP.
---@param Add integer how many; negative takes away
function smtvv.camp_debug.CampDebug_AddPlayerHp(Add) end

---Adds to the player's MP.
---@param Add integer how many; negative takes away
function smtvv.camp_debug.CampDebug_AddPlayerMp(Add) end

---Heals the player and all demons.
function smtvv.camp_debug.CampDebug_AllCure() end
