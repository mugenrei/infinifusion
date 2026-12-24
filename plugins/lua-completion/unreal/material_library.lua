---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Unreal's `KismetMaterialLibrary`
---@class unreal.material_library
---@field CreateDynamicMaterialInstance GameFunction
---@field GetScalarParameterValue GameFunction
---@field GetVectorParameterValue GameFunction
---@field SetScalarParameterValue GameFunction
---@field SetVectorParameterValue GameFunction
unreal.material_library = {}

---A changeable copy of a material that is on nothing yet; `SetMaterial` puts it somewhere. `CreationFlags` is `"None"`.
---@param Parent string
---@param OptionalName string
---@param CreationFlags EMIDCreationFlags
---@return string
function unreal.material_library.CreateDynamicMaterialInstance(Parent, OptionalName, CreationFlags) end

---A number or colour many materials share, in a *parameter collection*, such as the wind.
---@param Collection string
---@param ParameterName string
---@return number
function unreal.material_library.GetScalarParameterValue(Collection, ParameterName) end

---A number or colour many materials share, in a *parameter collection*, such as the wind.
---@param Collection string
---@param ParameterName string
---@return table
function unreal.material_library.GetVectorParameterValue(Collection, ParameterName) end

---A number or colour many materials share, in a *parameter collection*, such as the wind.
---@param Collection string
---@param ParameterName string
---@param ParameterValue number
function unreal.material_library.SetScalarParameterValue(Collection, ParameterName, ParameterValue) end

---A number or colour many materials share, in a *parameter collection*, such as the wind.
---@param Collection string
---@param ParameterName string
---@param ParameterValue table
function unreal.material_library.SetVectorParameterValue(Collection, ParameterName, ParameterValue) end
