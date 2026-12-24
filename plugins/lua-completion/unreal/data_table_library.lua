---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Unreal's `DataTableFunctionLibrary`
---@class unreal.data_table_library
---@field DoesDataTableRowExist GameFunction
---@field EvaluateCurveTableRow GameFunction
---@field GetDataTableColumnAsString GameFunction
---@field GetDataTableRowFromName GameFunction
---@field GetDataTableRowNames GameFunction
unreal.data_table_library = {}

---@param Table string
---@param RowName string
---@return boolean
function unreal.data_table_library.DoesDataTableRowExist(Table, RowName) end

---@param CurveTable string
---@param RowName string
---@param InXY number
---@param ContextString string
---@return EEvaluateCurveTableResult outResult
---@return number OutXY
function unreal.data_table_library.EvaluateCurveTableRow(CurveTable, RowName, InXY, ContextString) end

---@param DataTable string
---@param PropertyName string
---@return string[]
function unreal.data_table_library.GetDataTableColumnAsString(DataTable, PropertyName) end

---One row. Not for a script: it gives a value of any type.
---@param Table string
---@param RowName string
---@return boolean
---@return table OutRow
function unreal.data_table_library.GetDataTableRowFromName(Table, RowName) end

---The names of all rows.
---@param Table string
---@return string[] OutRowNames
function unreal.data_table_library.GetDataTableRowNames(Table) end
