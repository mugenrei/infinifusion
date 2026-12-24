---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Moving things on the map
---@class smtvv.move_piece
---@field HideMovePieceAll GameFunction
---@field ShowAgainMovePieceAll GameFunction
smtvv.move_piece = {}

---Hides the things that move on the map, as before a scene.
function smtvv.move_piece.HideMovePieceAll() end

---Shows them again.
function smtvv.move_piece.ShowAgainMovePieceAll() end
