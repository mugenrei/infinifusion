---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---The title screen
---@class smtvv.title
---@field CheckDisplayCopyrightFromPlatform GameFunction
---@field CheckEnableConvertSaveData GameFunction
---@field EnableCountUpNoInputTime GameFunction
---@field GetActivityTargetSaveDataType GameFunction
---@field GetGamertag GameFunction
---@field GetTitleTopSelection GameFunction
---@field IsActivityStart GameFunction
---@field IsRequestedTitleMovie GameFunction
---@field SetRequestTitleMovie GameFunction
---@field UseGamertag GameFunction
---@field UsePCTitle GameFunction
smtvv.title = {}

---Tells whether a page of the copyright notes is for this platform.
---@param order integer the page, from 0
---@return boolean
function smtvv.title.CheckDisplayCopyrightFromPlatform(order) end

---Always gives false in the retail game.
---@return boolean
function smtvv.title.CheckEnableConvertSaveData() end

---Tells whether the title counts the time without a key, after which the film plays.
---@return boolean
function smtvv.title.EnableCountUpNoInputTime() end

---Tells which story the platform's activity cards ask for. A PC has none: always the first.
---@return E_OldNewRoute
function smtvv.title.GetActivityTargetSaveDataType() end

---Gives an Xbox player's name. Empty on a PC.
---@param inFontData table the letters the game can show
---@param modern boolean true for the new kind of names
---@param modernSuffix boolean true with the number behind it
---@param repCharforGarbledChar string what stands for a letter it cannot show
---@return string
function smtvv.title.GetGamertag(inFontData, modern, modernSuffix, repCharforGarbledChar) end

---Lists the choices of the title screen: new game, load, options and so on.
---@param enableConvert boolean true adds the choice to take over the save of the first game
---@return E_TITLE_TOP_SELECTION[] retSelection
function smtvv.title.GetTitleTopSelection(enableConvert) end

---Always gives false in the retail game.
---@return boolean
function smtvv.title.IsActivityStart() end

---Tells whether the film plays before the title.
---@return boolean
function smtvv.title.IsRequestedTitleMovie() end

---Sets whether the film plays before the title.
---@param useFirstMovie boolean true for yes
function smtvv.title.SetRequestTitleMovie(useFirstMovie) end

---Always gives false in the retail game.
---@return boolean
function smtvv.title.UseGamertag() end

---Tells whether the title is the one for a PC. Always yes on a PC.
---@return boolean
function smtvv.title.UsePCTitle() end
