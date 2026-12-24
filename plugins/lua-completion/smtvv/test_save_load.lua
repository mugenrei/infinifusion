---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Left from tests of saving
---@class smtvv.test_save_load
---@field LoadGamePlatformUI GameFunction
---@field LoadTest GameFunction
---@field SaveGamePlatformUI GameFunction
---@field SaveTest GameFunction
smtvv.test_save_load = {}

---Always gives false in the retail game.
---@return boolean
function smtvv.test_save_load.LoadGamePlatformUI() end

---A help for the makers; it does nothing in the retail game.
---@param bAttemptToUseUI boolean
function smtvv.test_save_load.LoadTest(bAttemptToUseUI) end

---Always gives false in the retail game.
---@return boolean
function smtvv.test_save_load.SaveGamePlatformUI() end

---Saves. A test of the makers.
---@param ListIndex integer the slot
---@return boolean
function smtvv.test_save_load.SaveTest(ListIndex) end
