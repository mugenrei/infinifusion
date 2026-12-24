---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Timed quests and the virtual trainer
---@class smtvv.event_script
---@field BPL_CheckRemoteDevil GameFunction
---@field BPL_CountClearedBossRush_ChallengeMode GameFunction
---@field BPL_CountClearedBossRush_OriginalMode GameFunction
---@field BPL_IsAllBossRushClear_ChallengeMode GameFunction
---@field BPL_IsAllBossRushClear_OriginalMode GameFunction
---@field EventTextSetTag GameFunction
---@field FinishTimeAttackMission GameFunction
---@field SpeakingFunction GameFunction
---@field StartTimeAttackMission GameFunction
smtvv.event_script = {}

---Tells whether the player walks as a demon now, as in some quests.
---@return boolean isPlaying
function smtvv.event_script.BPL_CheckRemoteDevil() end

---Counts the battles of the virtual trainer that were won in Challenge Mode.
---@return integer clearedCount
function smtvv.event_script.BPL_CountClearedBossRush_ChallengeMode() end

---Counts the battles of the virtual trainer that were won in the standard mode.
---@return integer clearedCount
function smtvv.event_script.BPL_CountClearedBossRush_OriginalMode() end

---Tells whether every battle of the virtual trainer was won in Challenge Mode.
---@return boolean isClear
function smtvv.event_script.BPL_IsAllBossRushClear_ChallengeMode() end

---Tells whether every battle of the virtual trainer was won in the standard mode.
---@return boolean isClear
function smtvv.event_script.BPL_IsAllBossRushClear_OriginalMode() end

---Sets a number the messages of the scene can show.
---@param TagIndex integer which of the numbers, from 0
---@param Value integer the number
function smtvv.event_script.EventTextSetTag(TagIndex, Value) end

---Ends a timed quest: its time, its flag and its music.
---@param MissionId integer the quest's number, as in [the list](https://mugenrei.com/infinifusion/#/ids/missions)
---@return boolean dummy
function smtvv.event_script.FinishTimeAttackMission(MissionId) end

---Lets a character's mouth move, or stops it.
---@param Actor string the character
---@param Enable boolean true lets it move
function smtvv.event_script.SpeakingFunction(Actor, Enable) end

---Starts a timed quest: its time, its flag and its music.
---@param MissionId integer the quest's number, as in [the list](https://mugenrei.com/infinifusion/#/ids/missions)
---@return boolean dummy
function smtvv.event_script.StartTimeAttackMission(MissionId) end
