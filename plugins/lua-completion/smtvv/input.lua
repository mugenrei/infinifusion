---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Keyboards
---@class smtvv.input
---@field CheckConnect_PsGamepad GameFunction
---@field ConvertButton_ForGamepad GameFunction
---@field GetKeyboardLanguage GameFunction
---@field GetKeyName_KeyboardLanguage GameFunction
smtvv.input = {}

---Tells whether a controller of a PlayStation is there.
---@param isLog boolean true also gives a text for the makers
---@return boolean
---@return string outLog
function smtvv.input.CheckConnect_PsGamepad(isLog) end

---Gives a key back as it is in the retail game.
---@param prevKey table the key
---@return table
function smtvv.input.ConvertButton_ForGamepad(prevKey) end

---Tells the language of the player's keyboard, such as `"E_English"`.
---@return E_KeyboardLanguage
function smtvv.input.GetKeyboardLanguage() end

---Gives what is written on a key of the player's keyboard.
---@param Key table the key
---@return string
function smtvv.input.GetKeyName_KeyboardLanguage(Key) end
