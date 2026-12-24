---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Battles of the story and the virtual trainer
---@class smtvv.event_encount_data
---@field ClearBossRushChallengeMode GameFunction
---@field ClearBossRushOneDataAll GameFunction
---@field GetBossRushChallengeModeLevel GameFunction
---@field GetEventEncountDataNum GameFunction
---@field GetEvtEncountData GameFunction
---@field IsFirstClearBossRushOriginalMode GameFunction
---@field IsUnlockBossRush GameFunction
smtvv.event_encount_data = {}

---Sets a battle's enemies back to level 100 in Challenge Mode.
---@param eventEncountId integer the battle's number
function smtvv.event_encount_data.ClearBossRushChallengeMode(eventEncountId) end

---Forgets everything that was won in the virtual trainer. The makers' menu uses it.
function smtvv.event_encount_data.ClearBossRushOneDataAll() end

---Tells the level a battle's enemies have next in Challenge Mode: 100, 200 and so on up to 999.
---@param eventEncountId integer the battle's number
---@return integer
function smtvv.event_encount_data.GetBossRushChallengeModeLevel(eventEncountId) end

---Tells how many battles of the story there are: 253.
---@return integer
function smtvv.event_encount_data.GetEventEncountDataNum() end

---Gives a battle of the story: its place, its music, whether the player can flee, and what follows.
---@param encount_id integer the battle's number
---@return table
function smtvv.event_encount_data.GetEvtEncountData(encount_id) end

---Tells whether a battle was won exactly once in the standard mode of the virtual trainer. A Godborn game counts its own wins.
---@param eventEncountId integer the battle's number
---@return boolean
function smtvv.event_encount_data.IsFirstClearBossRushOriginalMode(eventEncountId) end

---Tells whether the virtual trainer offers a battle. Always yes in the retail game.
---@param eventEncountId integer the battle's number
---@return boolean
function smtvv.event_encount_data.IsUnlockBossRush(eventEncountId) end
