---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Quest lines on the map
---@class smtvv.mission_info
---@field ProcMissionInfo GameFunction
---@field ProcTimeAttackInfo GameFunction
smtvv.mission_info = {}

---Shows what is new about the quests, such as "report back", at the edge of the screen.
function smtvv.mission_info.ProcMissionInfo() end

---Shows what is new about quests against the clock.
function smtvv.mission_info.ProcTimeAttackInfo() end
