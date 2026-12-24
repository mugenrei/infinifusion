---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Achievements
---@class smtvv.achievement
---@field AchievementIntervalChange_Normal GameFunction
---@field AchievementIntervalChange_Priority GameFunction
---@field InstallAchievement GameFunction
---@field LockAllAchievements GameFunction
---@field OutputLogConvertTrophyData GameFunction
---@field OutputLogSaveTrophyData GameFunction
---@field RestoreAchievementFromDemoData GameFunction
---@field UnlockAchievement GameFunction
---@field UnlockAchievement_Delay GameFunction
---@field UpdateLatestConvertTrophyData GameFunction
smtvv.achievement = {}

---Sets how long the game waits between two achievements.
---@param _interval number the seconds
function smtvv.achievement.AchievementIntervalChange_Normal(_interval) end

---Sets how long the game waits between two achievements that go before others.
---@param _interval number the seconds
function smtvv.achievement.AchievementIntervalChange_Priority(_interval) end

---Reads the platform's list of achievements when the game starts.
function smtvv.achievement.InstallAchievement() end

---Takes all achievements away again. The makers' menu uses it.
function smtvv.achievement.LockAllAchievements() end

---A help for the makers; it does nothing in the retail game but read the save.
function smtvv.achievement.OutputLogConvertTrophyData() end

---A help for the makers; it does nothing in the retail game but read the save.
function smtvv.achievement.OutputLogSaveTrophyData() end

---Unlocks the achievements a loaded save has earned already.
function smtvv.achievement.RestoreAchievementFromDemoData() end

---Unlocks an achievement.
---@param _flag EAchievementFlag its number
---@param _priority boolean true before others that wait
function smtvv.achievement.UnlockAchievement(_flag, _priority) end

---Unlocks an achievement after a while.
---@param _flag EAchievementFlag its number
---@param _priority boolean true before others that wait
---@param _delay number the seconds
function smtvv.achievement.UnlockAchievement_Delay(_flag, _priority, _delay) end

---A help for the makers; it does nothing in the retail game.
function smtvv.achievement.UpdateLatestConvertTrophyData() end
