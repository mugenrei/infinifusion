---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Saving and loading
---@class smtvv.save_load
---@field BindSaveGameInfo GameFunction
---@field Check GameFunction
---@field CheckAsync GameFunction
---@field CheckSystemAsync GameFunction
---@field debugLoadSlot GameFunction
---@field debugResaveAll GameFunction
---@field debugSaveExist GameFunction
---@field debugSetClearAlignment GameFunction
---@field debugSetClearRound GameFunction
---@field debugSetGameStartMode GameFunction
---@field Delete GameFunction
---@field DeleteAsync GameFunction
---@field DeleteLoadAllSaveDataHeaderTask GameFunction
---@field GetCheckResult GameFunction
---@field GetDeleteResult GameFunction
---@field GetLoadAllSaveDataHeaderResult GameFunction
---@field GetLoadResult GameFunction
---@field GetMaxDateTimeSlotIndex GameFunction
---@field GetMinDateTimeAutoSaveIndex GameFunction
---@field GetSaveFileIndex GameFunction
---@field GetSaveLoadHeaderDataArray GameFunction
---@field GetSaveResult GameFunction
---@field isAnySlotSaveData GameFunction
---@field IsCompletePrepareGettingSaveName GameFunction
---@field Load GameFunction
---@field LoadAllSaveDataHeader GameFunction
---@field LoadAllSaveDataHeaderAsync GameFunction
---@field LoadAsync GameFunction
---@field LoadSystemAsync GameFunction
---@field Save GameFunction
---@field SaveAsync GameFunction
---@field SaveLoadAsyncTaskDelete GameFunction
---@field SaveSystemAsync GameFunction
---@field WaitCheckAsync GameFunction
---@field WaitDeleteAsync GameFunction
---@field WaitLoadAllSaveDataHeaderAsync GameFunction
---@field WaitLoadAsync GameFunction
---@field WaitSaveAsync GameFunction
smtvv.save_load = {}

---Lets the PlayStation show a save's title and place. The game does it as it starts.
function smtvv.save_load.BindSaveGameInfo() end

---Tells whether a slot holds a save that can be read.
---@param ListIndex integer the slot
---@return E_SaveExistsResult
function smtvv.save_load.Check(ListIndex) end

---Starts to look in the background whether a slot holds a save.
---@param ListIndex integer the slot
function smtvv.save_load.CheckAsync(ListIndex) end

---Starts to look in the background whether there is a file of the options.
function smtvv.save_load.CheckSystemAsync() end

---Loads a save file by its name.
---@param SaveName string the file's name without its ending
---@return boolean
function smtvv.save_load.debugLoadSlot(SaveName) end

---A help for the makers: loads every save and saves it again.
function smtvv.save_load.debugResaveAll() end

---Tells whether there is a save file with a name.
---@param SaveName string the file's name without its ending
---@return E_SaveExistsResult
function smtvv.save_load.debugSaveExist(SaveName) end

---Notes whether an ending was reached.
---@param Alignment E_ALIGNMENT
---@param flag boolean true for reached
function smtvv.save_load.debugSetClearAlignment(Alignment, flag) end

---Sets how often the game was finished.
---@param Count integer how often
function smtvv.save_load.debugSetClearRound(Count) end

---Sets how this game was started (new, Newborn, Reborn, Godborn), with its flag.
---@param startMode E_GAME_START_MODE
function smtvv.save_load.debugSetGameStartMode(startMode) end

---Deletes a slot and waits for it.
---@param ListIndex integer the slot
---@return boolean
function smtvv.save_load.Delete(ListIndex) end

---Starts to delete a slot in the background.
---@param ListIndex integer the slot
function smtvv.save_load.DeleteAsync(ListIndex) end

---Clears up after reading what the save window shows.
function smtvv.save_load.DeleteLoadAllSaveDataHeaderTask() end

---Tells what the last look in the background found.
---@return E_SaveExistsResult
function smtvv.save_load.GetCheckResult() end

---Tells whether the last delete in the background worked.
---@return boolean
function smtvv.save_load.GetDeleteResult() end

---Tells whether reading what the save window shows worked.
---@return boolean
function smtvv.save_load.GetLoadAllSaveDataHeaderResult() end

---Tells whether the last load in the background worked.
---@return boolean
function smtvv.save_load.GetLoadResult() end

---Tells the slot that was saved last.
---@return integer
function smtvv.save_load.GetMaxDateTimeSlotIndex() end

---Tells which of the automatic slots is the oldest and is used next, 0 to 2.
---@return integer
function smtvv.save_load.GetMinDateTimeAutoSaveIndex() end

---Tells the slot behind the name of a save file, or -1.
---@param Filename string such as "GameSave01"
---@return integer
function smtvv.save_load.GetSaveFileIndex(Filename) end

---Lists what the save window shows of every slot, as it was read last.
---@return table[]
function smtvv.save_load.GetSaveLoadHeaderDataArray() end

---Tells whether the last save in the background worked.
---@return boolean
function smtvv.save_load.GetSaveResult() end

---Tells whether any slot holds a save.
---@return boolean
function smtvv.save_load.isAnySlotSaveData() end

---Always true in the retail game.
---@return boolean
function smtvv.save_load.IsCompletePrepareGettingSaveName() end

---Loads a slot into the game's data and waits for it.
---@param ListIndex integer the slot
---@return boolean
function smtvv.save_load.Load(ListIndex) end

---Reads what the save window shows of every slot: names, levels, time, place.
---@param SaveListType E_SaveListType
---@return boolean
function smtvv.save_load.LoadAllSaveDataHeader(SaveListType) end

---Starts to read what the save window shows of every slot, in the background.
---@param SaveListType E_SaveListType
function smtvv.save_load.LoadAllSaveDataHeaderAsync(SaveListType) end

---Starts to load a slot in the background.
---@param ListIndex integer the slot
function smtvv.save_load.LoadAsync(ListIndex) end

---Starts to load the options in the background.
function smtvv.save_load.LoadSystemAsync() end

---Saves the game to a slot and waits for it.
---@param ListIndex integer the slot
---@return boolean
function smtvv.save_load.Save(ListIndex) end

---Starts to save the game to a slot in the background.
---@param ListIndex integer the slot
function smtvv.save_load.SaveAsync(ListIndex) end

---Clears up after a save, load or look in the background.
function smtvv.save_load.SaveLoadAsyncTaskDelete() end

---Starts to save the options in the background.
function smtvv.save_load.SaveSystemAsync() end

---Tells whether looking in the background is done.
---@return boolean
function smtvv.save_load.WaitCheckAsync() end

---Tells whether deleting in the background is done.
---@return boolean
function smtvv.save_load.WaitDeleteAsync() end

---Tells whether reading what the save window shows is done.
---@return boolean
function smtvv.save_load.WaitLoadAllSaveDataHeaderAsync() end

---Tells whether loading in the background is done.
---@return boolean
function smtvv.save_load.WaitLoadAsync() end

---Tells whether saving in the background is done.
---@return boolean
function smtvv.save_load.WaitSaveAsync() end
