---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Unreal's `TileMapBlueprintLibrary`
---@class unreal.tile_map
---@field BreakTile GameFunction
---@field GetTileTransform GameFunction
---@field GetTileUserData GameFunction
---@field MakeTile GameFunction
unreal.tile_map = {}

---@param Tile table
---@return integer TileIndex
---@return string TileSet
---@return boolean bFlipH
---@return boolean bFlipV
---@return boolean bFlipD
function unreal.tile_map.BreakTile(Tile) end

---@param Tile table
---@return table
function unreal.tile_map.GetTileTransform(Tile) end

---@param Tile table
---@return string
function unreal.tile_map.GetTileUserData(Tile) end

---@param TileIndex integer
---@param TileSet string
---@param bFlipH boolean
---@param bFlipV boolean
---@param bFlipD boolean
---@return table
function unreal.tile_map.MakeTile(TileIndex, TileSet, bFlipH, bFlipV, bFlipD) end
