---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Records
---@class smtvv.record
---@field AddRecordCounter GameFunction
---@field ChangeRecordMaxCounter GameFunction
---@field DestroyRecordDataTable GameFunction
---@field GetRecordCounter GameFunction
---@field GetRecordData GameFunction
---@field GetRecordDataMax GameFunction
---@field GetRecordName GameFunction
---@field GetRecordUnitName GameFunction
---@field GetRecordValueText GameFunction
---@field MakeUpRecordDataTable GameFunction
---@field SetRecordCounter GameFunction
smtvv.record = {}

---Counts up.
---@param ID E_RECORD_ID which one
---@param Add integer by how much
function smtvv.record.AddRecordCounter(ID, Add) end

---Sets a counter if the value is higher than it.
---@param ID E_RECORD_ID which one
---@param Value integer the value
function smtvv.record.ChangeRecordMaxCounter(ID, Value) end

---Lets the table of the counters go.
---@param pTable string the table
function smtvv.record.DestroyRecordDataTable(pTable) end

---Tells a counter.
---@param ID E_RECORD_ID which one, such as `"E_RECORD_PLAY_TIME"`
---@return integer
function smtvv.record.GetRecordCounter(ID) end

---Tells how a counter is shown. Empty without its table.
---@param ID E_RECORD_ID which one
---@return table
function smtvv.record.GetRecordData(ID) end

---Tells how many counters the table has: 0 without it.
---@return integer
function smtvv.record.GetRecordDataMax() end

---Gives a counter's name: a placeholder in the retail game.
---@param ID E_RECORD_ID which one
---@return string
function smtvv.record.GetRecordName(ID) end

---Gives a counter's unit: a placeholder in the retail game.
---@param ID E_RECORD_ID which one
---@return string
function smtvv.record.GetRecordUnitName(ID) end

---Gives a counter as text: a placeholder in the retail game.
---@param ID E_RECORD_ID which one
---@return string
function smtvv.record.GetRecordValueText(ID) end

---Loads the table of the counters.
---@param pAsset string the table
---@param pRecordName string the message file with their names
---@return string
function smtvv.record.MakeUpRecordDataTable(pAsset, pRecordName) end

---Sets a counter.
---@param ID E_RECORD_ID which one
---@param Value integer the new value
function smtvv.record.SetRecordCounter(ID, Value) end
