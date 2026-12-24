---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Pieces in chests
---@class smtvv.piece_data
---@field AddPieceHaveNum GameFunction
---@field GetPieceData GameFunction
---@field GetPieceHaveFlag GameFunction
---@field GetPieceHaveNum GameFunction
---@field GetPieceMajorType GameFunction
---@field GetPieceType GameFunction
---@field SetPieceHaveFlag GameFunction
---@field SetPieceHaveNum GameFunction
---@field SpawnMovePieceActor GameFunction
smtvv.piece_data = {}

---Adds pieces of an item. Ten make a whole one.
---@param ItemId integer the item's number
---@param Add integer how many
---@return integer changeItemNum
---@return integer nextPieceNum
function smtvv.piece_data.AddPieceHaveNum(ItemId, Add) end

---Gives what a piece is: its kind, the item and how many.
---@param ID integer the piece's number
---@return table
function smtvv.piece_data.GetPieceData(ID) end

---Tells whether the party ever got a piece of an item.
---@param ItemId integer the item's number
---@return boolean
function smtvv.piece_data.GetPieceHaveFlag(ItemId) end

---Tells how many pieces of an item the party has.
---@param ItemId integer the item's number
---@return integer
function smtvv.piece_data.GetPieceHaveNum(ItemId) end

---Tells whether a piece is kept or works at once.
---@param ID integer the piece's number
---@return E_PIECE_MAJOR_TYPE
function smtvv.piece_data.GetPieceMajorType(ID) end

---Tells what kind of thing a piece is.
---@param ID integer the piece's number
---@return E_PIECE_TYPE
function smtvv.piece_data.GetPieceType(ID) end

---Notes whether the party ever got a piece of an item.
---@param ItemId integer the item's number
---@param flag boolean true notes it, false forgets it
function smtvv.piece_data.SetPieceHaveFlag(ItemId, flag) end

---Sets how many pieces of an item the party has.
---@param ItemId integer the item's number
---@param Num integer how many
function smtvv.piece_data.SetPieceHaveNum(ItemId, Num) end

---Puts one of the pieces that fly to the player into the world.
---@param pClass string the Blueprint of the piece
---@param Transform table
---@return string
function smtvv.piece_data.SpawnMovePieceActor(pClass, Transform) end
