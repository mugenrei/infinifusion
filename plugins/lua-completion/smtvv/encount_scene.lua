---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---The way into a battle
---@class smtvv.encount_scene
---@field BPL_GetEncountScene GameFunction
---@field BPL_ReadyEncountSceneFade GameFunction
smtvv.encount_scene = {}

---Gives the object that shows the way into a battle.
---@return string Actor
function smtvv.encount_scene.BPL_GetEncountScene() end

---Tells whether the screen is ready for the battle.
---@return boolean Ready
function smtvv.encount_scene.BPL_ReadyEncountSceneFade() end
