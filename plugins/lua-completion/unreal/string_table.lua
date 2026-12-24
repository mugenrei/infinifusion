---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Unreal's `KismetStringTableLibrary`
---@class unreal.string_table
---@field GetKeysFromStringTable GameFunction
---@field GetMetaDataIdsFromStringTableEntry GameFunction
---@field GetRegisteredStringTables GameFunction
---@field GetTableEntryMetaData GameFunction
---@field GetTableEntrySourceString GameFunction
---@field GetTableNamespace GameFunction
---@field IsRegisteredTableEntry GameFunction
---@field IsRegisteredTableId GameFunction
unreal.string_table = {}

---@param tableID string
---@return string[]
function unreal.string_table.GetKeysFromStringTable(tableID) end

---@param tableID string
---@param Key string
---@return string[]
function unreal.string_table.GetMetaDataIdsFromStringTableEntry(tableID, Key) end

---@return string[]
function unreal.string_table.GetRegisteredStringTables() end

---@param tableID string
---@param Key string
---@param MetaDataId string
---@return string
function unreal.string_table.GetTableEntryMetaData(tableID, Key, MetaDataId) end

---@param tableID string
---@param Key string
---@return string
function unreal.string_table.GetTableEntrySourceString(tableID, Key) end

---@param tableID string
---@return string
function unreal.string_table.GetTableNamespace(tableID) end

---@param tableID string
---@param Key string
---@return boolean
function unreal.string_table.IsRegisteredTableEntry(tableID, Key) end

---@param tableID string
---@return boolean
function unreal.string_table.IsRegisteredTableId(tableID) end
