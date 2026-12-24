---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---What a battle brought
---@class smtvv.result_data
---@field CreateInitializedJoinData GameFunction
---@field ExistPushedResultMainActor GameFunction
---@field GetBattleResultEnable GameFunction
---@field OverrideBtlCntInResultData GameFunction
---@field PopResultMainActor GameFunction
---@field PushResultMainActor GameFunction
---@field ResultDataClear GameFunction
---@field SetBattleResultEnable GameFunction
---@field StackResultData GameFunction
---@field TestFuncAddEnemyExpData GameFunction
---@field TestFuncDropItemRandomGet GameFunction
smtvv.result_data = {}

---Makes a list for all 30 demons that tells who gets experience.
---@param joinData RESULT_JOINDATA the same value for all
---@return RESULT_JOINDATA[]
function smtvv.result_data.CreateInitializedJoinData(joinData) end

---Tells whether an object that shows the result is remembered.
---@return boolean
function smtvv.result_data.ExistPushedResultMainActor() end

---Tells whether a result waits to be shown.
---@return boolean
function smtvv.result_data.GetBattleResultEnable() end

---Sets how many battles in a row the result counts.
---@param newBtlCnt integer how many
function smtvv.result_data.OverrideBtlCntInResultData(newBtlCnt) end

---Gives the object that shows the result, and forgets it.
---@return string
function smtvv.result_data.PopResultMainActor() end

---Remembers the object that shows the result.
---@param Actor string the object
function smtvv.result_data.PushResultMainActor(Actor) end

---Empties the result.
function smtvv.result_data.ResultDataClear() end

---Sets whether a result waits to be shown.
---@param Enable boolean true for yes
function smtvv.result_data.SetBattleResultEnable(Enable) end

---Adds experience, items and Macca to the result.
---@param inResultData table what is added
---@return table inResultData
---@return boolean Success
function smtvv.result_data.StackResultData(inResultData) end

---Adds the experience of an enemy to the result. The makers' test uses it.
---@param enemyLv integer the enemy's level
---@param Exp integer its experience
function smtvv.result_data.TestFuncAddEnemyExpData(enemyLv, Exp) end

---Adds items by chance to the result. The makers' test uses it.
---@param getNum integer how many
function smtvv.result_data.TestFuncDropItemRandomGet(getNum) end
