---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Which figure the player is
---@class smtvv.player_manager
---@field GetActivePlayer GameFunction
---@field GetPlayer GameFunction
---@field IsActive GameFunction
---@field PlayerChange GameFunction
---@field PlayerCharaActive GameFunction
---@field PlayerCharaDeactive GameFunction
---@field PlayerCharaReActive GameFunction
---@field SaveTokyoPlayer GameFunction
---@field SetController GameFunction
---@field TokyoPlayerCh GameFunction
smtvv.player_manager = {}

---Gives the figure the player is now, and which of the four it is.
---@return string Player
---@return E_PLAYER_MANAGER_TYPE E_Type
function smtvv.player_manager.GetActivePlayer() end

---Gives one of the four figures, or `nil`.
---@param Selection E_PLAYER_MANAGER_TYPE which of the four
---@return string AsPlayer_Base
function smtvv.player_manager.GetPlayer(Selection) end

---Tells whether one of the four figures is shown.
---@param PlayerType E_PLAYER_MANAGER_TYPE which of the four
---@return boolean IsActive
function smtvv.player_manager.IsActive(PlayerType) end

---Makes the player another of the four figures.
---@param Select E_PLAYER_MANAGER_TYPE which of the four
---@param IsBattle boolean true during a battle
function smtvv.player_manager.PlayerChange(Select, IsBattle) end

---Shows one of the four figures at a place.
---@param Selection E_PLAYER_MANAGER_TYPE which of the four
---@param NewTransform table the place
---@return string Ret
function smtvv.player_manager.PlayerCharaActive(Selection, NewTransform) end

---Puts one of the four figures away.
---@param Selection E_PLAYER_MANAGER_TYPE which of the four
---@return string Ret
function smtvv.player_manager.PlayerCharaDeactive(Selection) end

---Shows one of the four figures where it was put away.
---@param PlayerType E_PLAYER_MANAGER_TYPE which of the four
function smtvv.player_manager.PlayerCharaReActive(PlayerType) end

---Remembers where the player stands on the map of Tokyo.
function smtvv.player_manager.SaveTokyoPlayer() end

---Gives the player's keys to one of the four figures.
---@param type E_PLAYER_MANAGER_TYPE which of the four
function smtvv.player_manager.SetController(type) end

---Makes the player another of the four figures on the map of Tokyo.
---@param Select E_PLAYER_MANAGER_TYPE which of the four
---@param TokyoReturn boolean true when they come back to it
---@param IsBtl boolean true during a battle
function smtvv.player_manager.TokyoPlayerCh(Select, TokyoReturn, IsBtl) end
