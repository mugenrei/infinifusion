---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---The demons on the map
---@class smtvv.map_symbol_mover
---@field ActSymbolWhenPause_FromOutside GameFunction
---@field Check_SymbolReturnBug GameFunction
---@field DestroyMapSymbolAll GameFunction
---@field DestroyMapSymbolAll_NotRespawn GameFunction
---@field DiscoverySymbol_FromOutside GameFunction
---@field EndTimeAttack_ForEncountArea GameFunction
---@field GetMapSymbolParam GameFunction
---@field GiveUpSymbol_FromOutside GameFunction
---@field RebornSymbol_FromOutside GameFunction
---@field RecalcFlag_ForMapSymbols GameFunction
---@field ReSpawnMapSymbolAll GameFunction
---@field ReturnSymbol_FromOutside GameFunction
---@field SetEncountAreaManagerTickEnable GameFunction
---@field SpawnSymbol_FromOutside GameFunction
---@field StartTimeAttack_ForEncountArea GameFunction
---@field StopSpawnMapSymbol_FromIndex GameFunction
smtvv.map_symbol_mover = {}

---Lets the demons of a place move even while the map stands still.
---@param OutsideID integer the place's outside number, which it has on the map
function smtvv.map_symbol_mover.ActSymbolWhenPause_FromOutside(OutsideID) end

---Always false in the retail game.
---@return boolean BugCheck
function smtvv.map_symbol_mover.Check_SymbolReturnBug() end

---Takes all demons off the map, as before a scene of the story.
function smtvv.map_symbol_mover.DestroyMapSymbolAll() end

---Takes all demons off the map, and lets none come back by themselves.
function smtvv.map_symbol_mover.DestroyMapSymbolAll_NotRespawn() end

---Lets the demons of a place notice the player.
---@param OutsideID integer the place's outside number, which it has on the map
function smtvv.map_symbol_mover.DiscoverySymbol_FromOutside(OutsideID) end

---Ends the demons of a quest against the clock.
---@param MissionID integer the quest's number, as in [the list](https://mugenrei.com/infinifusion/#/ids/missions)
function smtvv.map_symbol_mover.EndTimeAttack_ForEncountArea(MissionID) end

---Tells how a kind of demon walks on the map: its speeds, how far it sees, when it attacks.
---@param DevilId integer the kind of demon, by its number
---@return table Param
function smtvv.map_symbol_mover.GetMapSymbolParam(DevilId) end

---Lets the demons of a place lose sight of the player.
---@param OutsideID integer the place's outside number, which it has on the map
function smtvv.map_symbol_mover.GiveUpSymbol_FromOutside(OutsideID) end

---Lets the demons of a place come back after they were beaten.
---@param OutsideID integer the place's outside number, which it has on the map
function smtvv.map_symbol_mover.RebornSymbol_FromOutside(OutsideID) end

---Lets every place look again at the event flags that decide which demons are there.
function smtvv.map_symbol_mover.RecalcFlag_ForMapSymbols() end

---Puts the demons on the map again, except where the last battle was.
function smtvv.map_symbol_mover.ReSpawnMapSymbolAll() end

---Lets the demons of a place walk back to where they came from.
---@param OutsideID integer the place's outside number, which it has on the map
function smtvv.map_symbol_mover.ReturnSymbol_FromOutside(OutsideID) end

---Lets the places with demons work or rest. While they rest no demon appears.
---@param Enable boolean true lets them work
function smtvv.map_symbol_mover.SetEncountAreaManagerTickEnable(Enable) end

---Lets the demons of a place appear.
---@param OutsideID integer the place's outside number, which it has on the map
function smtvv.map_symbol_mover.SpawnSymbol_FromOutside(OutsideID) end

---Starts the demons of a quest against the clock.
---@param MissionID integer the quest's number, as in [the list](https://mugenrei.com/infinifusion/#/ids/missions)
function smtvv.map_symbol_mover.StartTimeAttack_ForEncountArea(MissionID) end

---Lets no more demons appear at a place.
---@param Index integer the place's number
function smtvv.map_symbol_mover.StopSpawnMapSymbol_FromIndex(Index) end
