---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Unreal's `TurnBasedBlueprintLibrary`
---@class unreal.turn_based
---@field GetIsMyTurn GameFunction
---@field GetMyPlayerIndex GameFunction
---@field GetPlayerDisplayName GameFunction
---@field RegisterTurnBasedMatchInterfaceObject GameFunction
unreal.turn_based = {}

---@param PlayerController string
---@param MatchID string
---@return boolean bIsMyTurn
function unreal.turn_based.GetIsMyTurn(PlayerController, MatchID) end

---@param PlayerController string
---@param MatchID string
---@return integer PlayerIndex
function unreal.turn_based.GetMyPlayerIndex(PlayerController, MatchID) end

---@param PlayerController string
---@param MatchID string
---@param PlayerIndex integer
---@return string PlayerDisplayName
function unreal.turn_based.GetPlayerDisplayName(PlayerController, MatchID, PlayerIndex) end

---@param PlayerController string
---@param Object string
function unreal.turn_based.RegisterTurnBasedMatchInterfaceObject(PlayerController, Object) end
