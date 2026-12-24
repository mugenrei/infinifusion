---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Saves as loose files
---@class smtvv.pc_save
---@field PCSave_DeleteExecute GameFunction
---@field PCSave_Execute GameFunction
---@field PCSave_LoadExecute GameFunction
---@field PCSave_OverwriteExecute GameFunction
---@field PCSave_PickupFilePath GameFunction
---@field PCSave_ResaveAllInDirectory GameFunction
smtvv.pc_save = {}

---Deletes a file.
---@param Name string the file's name
---@param slotNo integer 0 in the makers' menu
---@return boolean
function smtvv.pc_save.PCSave_DeleteExecute(Name, slotNo) end

---Saves into a new file.
---@param overrideName string the file's name, or "" for one from the date
---@param slotNo integer 0 in the makers' menu
function smtvv.pc_save.PCSave_Execute(overrideName, slotNo) end

---Loads a file.
---@param Name string the file's name
---@param slotNo integer 0 in the makers' menu
---@return boolean LoadedGameData
function smtvv.pc_save.PCSave_LoadExecute(Name, slotNo) end

---Saves into a file that is there.
---@param Filename string the file's name
---@param slotNo integer 0 in the makers' menu
function smtvv.pc_save.PCSave_OverwriteExecute(Filename, slotNo) end

---Lists the files. Always gives an empty list in the retail game.
---@return string[]
function smtvv.pc_save.PCSave_PickupFilePath() end

---A help for the makers; it does nothing in the retail game.
function smtvv.pc_save.PCSave_ResaveAllInDirectory() end
