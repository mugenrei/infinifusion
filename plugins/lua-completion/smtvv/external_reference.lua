---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---The battle that runs now
---@class smtvv.external_reference
---@field BPL_BattleCameraDestroy GameFunction
---@field BPL_BattleDestroy GameFunction
---@field BPL_GetBattleApplyResultData GameFunction
---@field BPL_GetBattleFinishedState GameFunction
---@field BPL_GetBattleMapOutChara GameFunction
---@field BPL_GetBIBattleMain GameFunction
---@field BPL_IsBattleExcuting GameFunction
---@field BPL_IsBattleFinished GameFunction
smtvv.external_reference = {}

---Ends the battle's camera.
function smtvv.external_reference.BPL_BattleCameraDestroy() end

---Ends the battle's objects.
function smtvv.external_reference.BPL_BattleDestroy() end

---Tells how the battle ended and how many followed at once. Items, Macca and experience stay empty; `BtlApllyResultData` says where they are.
---@return table retValue
function smtvv.external_reference.BPL_GetBattleApplyResultData() end

---Tells how the battle ended, and which save was chosen when it was lost.
---@return E_BTL_FINISHED_STATE retValue
---@return integer saveSlot
function smtvv.external_reference.BPL_GetBattleFinishedState() end

---Lists the figures that leave the battle for the map.
---@return table retValue
function smtvv.external_reference.BPL_GetBattleMapOutChara() end

---Gives the battle that runs, a `BattleMain`, and whether there is one.
---@return string retValue
---@return boolean success
function smtvv.external_reference.BPL_GetBIBattleMain() end

---Tells whether a battle runs.
---@return boolean retValue
function smtvv.external_reference.BPL_IsBattleExcuting() end

---Tells whether the battle is over.
---@return boolean retValue
function smtvv.external_reference.BPL_IsBattleFinished() end
