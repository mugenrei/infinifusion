---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Unreal's `AchievementBlueprintLibrary`
---@class unreal.achievement
---@field GetCachedAchievementDescription GameFunction
---@field GetCachedAchievementProgress GameFunction
unreal.achievement = {}

---@param PlayerController string
---@param AchievementID string
---@return boolean bFoundID
---@return string Title
---@return string LockedDescription
---@return string UnlockedDescription
---@return boolean bHidden
function unreal.achievement.GetCachedAchievementDescription(PlayerController, AchievementID) end

---@param PlayerController string
---@param AchievementID string
---@return boolean bFoundID
---@return number Progress
function unreal.achievement.GetCachedAchievementProgress(PlayerController, AchievementID) end
