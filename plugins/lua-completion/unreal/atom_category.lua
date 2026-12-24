---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Unreal's `AtomCategory`
---@class unreal.atom_category
---@field GetAttachedAisacInfoById GameFunction
---@field GetAttachedAisacInfoByName GameFunction
---@field GetCurrentAisacControlValueById GameFunction
---@field GetCurrentAisacControlValueByName GameFunction
---@field GetNumAttachedAisacsById GameFunction
---@field GetNumAttachedAisacsByName GameFunction
---@field GetVolumeByName GameFunction
---@field IsPausedByName GameFunction
---@field PauseByName GameFunction
---@field ResetAllAisacControlById GameFunction
---@field ResetAllAisacControlByName GameFunction
---@field SetAisacControlByName GameFunction
---@field SetVolumeByName GameFunction
---@field StopByName GameFunction
unreal.atom_category = {}

---@param CategoryId integer
---@param AisacAttachedIndex integer
---@return boolean IsSuccess
---@return table AisacInfo
function unreal.atom_category.GetAttachedAisacInfoById(CategoryId, AisacAttachedIndex) end

---@param CategoryName string
---@param AisacAttachedIndex integer
---@return boolean IsSuccess
---@return table AisacInfo
function unreal.atom_category.GetAttachedAisacInfoByName(CategoryName, AisacAttachedIndex) end

---@param CategoryId integer
---@param AisacControlId integer
---@return number
function unreal.atom_category.GetCurrentAisacControlValueById(CategoryId, AisacControlId) end

---@param CategoryName string
---@param AisacControlName string
---@return number
function unreal.atom_category.GetCurrentAisacControlValueByName(CategoryName, AisacControlName) end

---@param CategoryId integer
---@return integer
function unreal.atom_category.GetNumAttachedAisacsById(CategoryId) end

---@param CategoryName string
---@return integer
function unreal.atom_category.GetNumAttachedAisacsByName(CategoryName) end

---@param CategoryName string
---@return number
function unreal.atom_category.GetVolumeByName(CategoryName) end

---@param CategoryName string
---@return boolean
function unreal.atom_category.IsPausedByName(CategoryName) end

---@param CategoryName string
---@param bPause boolean
function unreal.atom_category.PauseByName(CategoryName, bPause) end

---@param CategoryId integer
---@return boolean
function unreal.atom_category.ResetAllAisacControlById(CategoryId) end

---@param CategoryName string
---@return boolean
function unreal.atom_category.ResetAllAisacControlByName(CategoryName) end

---@param CategoryName string
---@param AisacName string
---@param Value number
function unreal.atom_category.SetAisacControlByName(CategoryName, AisacName, Value) end

---@param CategoryName string
---@param Volume number
function unreal.atom_category.SetVolumeByName(CategoryName, Volume) end

---@param CategoryName string
function unreal.atom_category.StopByName(CategoryName) end
