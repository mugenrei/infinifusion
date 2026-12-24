---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Left from a test of the console's keyboard
---@class smtvv.test_software_keyboard
---@field GetText GameFunction
---@field IsEndSoftwareKeyboardTest GameFunction
---@field SoftwareKeyboardTest GameFunction
smtvv.test_software_keyboard = {}

---Gives what was typed in the test. Empty here.
---@return string
function smtvv.test_software_keyboard.GetText() end

---Always gives true in the retail game.
---@return boolean
function smtvv.test_software_keyboard.IsEndSoftwareKeyboardTest() end

---Opens the console's keyboard. A test of the makers.
function smtvv.test_software_keyboard.SoftwareKeyboardTest() end
