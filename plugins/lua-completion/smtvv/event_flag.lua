---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Event flags
---@class smtvv.event_flag
---@field CheckEventFlag GameFunction
---@field CheckEventFlagValue GameFunction
---@field ClearAllEventFlag GameFunction
---@field NameToValue GameFunction
---@field SetEventFlag GameFunction
---@field SetEventFlagValue GameFunction
---@field ValueToName GameFunction
smtvv.event_flag = {}

---Tells whether a flag is set.
---@param Name string the flag's name, as in [the list](https://mugenrei.com/infinifusion/#/ids/flags)
---@return boolean
function smtvv.event_flag.CheckEventFlag(Name) end

---Tells whether a flag is set, by its number.
---@param flag integer the flag's number; 0 and below are never set
---@return boolean
function smtvv.event_flag.CheckEventFlagValue(flag) end

---Clears every flag. The game's debug starts use it before they set their own.
function smtvv.event_flag.ClearAllEventFlag() end

---Gives a flag's number.
---@param flagName string the flag's name
---@return integer
function smtvv.event_flag.NameToValue(flagName) end

---Sets or clears a flag.
---@param Name string the flag's name, as in [the list](https://mugenrei.com/infinifusion/#/ids/flags)
---@param sw boolean true sets it, false clears it
function smtvv.event_flag.SetEventFlag(Name, sw) end

---Sets or clears a flag, by its number.
---@param flag integer the flag's number
---@param sw boolean true sets it, false clears it
function smtvv.event_flag.SetEventFlagValue(flag, sw) end

---Gives a flag's name.
---@param flagValue integer the flag's number
---@return string
function smtvv.event_flag.ValueToName(flagValue) end
