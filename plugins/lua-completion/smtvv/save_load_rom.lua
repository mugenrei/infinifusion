---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Saves that came with the makers' game
---@class smtvv.save_load_rom
---@field SaveLoadROM_Load GameFunction
---@field SaveLoadROM_LoadObject GameFunction
smtvv.save_load_rom = {}

---Loads a save that is an asset of the game.
---@param pAsset string the asset
function smtvv.save_load_rom.SaveLoadROM_Load(pAsset) end

---Loads a save that is an asset of the game. The makers' menu used it.
---@param pObject string the asset
function smtvv.save_load_rom.SaveLoadROM_LoadObject(pObject) end
