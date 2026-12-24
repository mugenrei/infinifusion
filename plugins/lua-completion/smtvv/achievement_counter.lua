---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Counters for achievements
---@class smtvv.achievement_counter
---@field AddUtsusemiUnionCounter GameFunction
---@field CountUpUtsusemiUnionCount GameFunction
---@field GetCurrentBattleCounter GameFunction
---@field GetCurrentTalkCounter GameFunction
---@field GetDevilStatueFlagCount GameFunction
---@field GetLearningGodParameterCounter GameFunction
---@field GetSubQuestClearCounter GameFunction
---@field GetUtsusemiUnionCounter GameFunction
---@field SetBunreiKillCounter GameFunction
---@field SetMissEtcCounter GameFunction
---@field SetPaidMoneyCounter GameFunction
---@field SetScoutSuccessCounter GameFunction
---@field SetUseMagatsuhiCounter GameFunction
---@field SetWeakCounter GameFunction
smtvv.achievement_counter = {}

---Counts an Essence more.
---@return integer _utsusemiCounter
function smtvv.achievement_counter.AddUtsusemiUnionCounter() end

---Counts an Essence more.
function smtvv.achievement_counter.CountUpUtsusemiUnionCount() end

---Tells four counters of the battle: demons beaten with the skill's help the makers call "bunrei", hits on a weakness, attacks that missed, were blocked, repelled or drained, and Magatsuhi skills used.
---@return integer _bunreiKill
---@return integer _weak
---@return integer _missBlockRefAbs
---@return integer _useMagatsuhi
function smtvv.achievement_counter.GetCurrentBattleCounter() end

---Tells how many demons joined by talking and how much Macca was paid to demons.
---@return integer _ScoutSuccess
---@return integer _PaidMoney
function smtvv.achievement_counter.GetCurrentTalkCounter() end

---Tells how many petrified demons gave their power to the player's demons.
---@return integer
function smtvv.achievement_counter.GetDevilStatueFlagCount() end

---Tells how many Miracles are learned.
---@return integer
function smtvv.achievement_counter.GetLearningGodParameterCounter() end

---Tells how many side quests are done.
---@return integer
function smtvv.achievement_counter.GetSubQuestClearCounter() end

---Tells how often an Essence was used.
---@return integer
function smtvv.achievement_counter.GetUtsusemiUnionCounter() end

---Sets a counter; see `GetCurrentBattleCounter`.
---@param _killCount integer the new value
function smtvv.achievement_counter.SetBunreiKillCounter(_killCount) end

---Sets the counter of attacks that missed, were blocked, repelled or drained.
---@param _missEtcCount integer the new value
function smtvv.achievement_counter.SetMissEtcCounter(_missEtcCount) end

---Sets the counter of Macca paid to demons.
---@param _paidMoneyCount integer the new value
function smtvv.achievement_counter.SetPaidMoneyCounter(_paidMoneyCount) end

---Sets the counter of demons that joined by talking.
---@param _scoutSuccessCount integer the new value
function smtvv.achievement_counter.SetScoutSuccessCounter(_scoutSuccessCount) end

---Sets the counter of Magatsuhi skills used.
---@param _useMagatsuhiCount integer the new value
function smtvv.achievement_counter.SetUseMagatsuhiCounter(_useMagatsuhiCount) end

---Sets the counter of hits on a weakness.
---@param _weakCount integer the new value
function smtvv.achievement_counter.SetWeakCounter(_weakCount) end
