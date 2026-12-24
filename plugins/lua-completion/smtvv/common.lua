---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Shared helpers
---@class smtvv.common
---@field ApplyNahobinoOpen GameFunction
---@field Flatten GameFunction
---@field GetDistance GameFunction
---@field GetMapCommon GameFunction
---@field GetMapUICtrl GameFunction
---@field HayataroPartyIn GameFunction
---@field IsPlayer GameFunction
---@field MaouPartyIn GameFunction
---@field RemoveHayataro GameFunction
---@field RotMaskXY GameFunction
---@field SetPlayerIgnoreLookInput GameFunction
---@field SetPlayerIgnoreMoveInput GameFunction
---@field SetPlayerLevelFlat GameFunction
---@field TraceGround GameFunction
smtvv.common = {}

---Makes the player the Nahobino, as the story's start does: the event flag and the first Miracle.
function smtvv.common.ApplyNahobinoOpen() end

---Gives a direction without its height, with the length 1.
---@param InVec table the direction
---@return table
function smtvv.common.Flatten(InVec) end

---Tells how far two places are from each other on the ground, without their height.
---@param From table the first place
---@param To table the second place
---@return number
function smtvv.common.GetDistance(From, To) end

---Gives the object that runs the map, a `MapCommonCtrl`, or `nil`.
---@return string rerutn
function smtvv.common.GetMapCommon() end

---Gives the object that runs the map's windows, or `nil`.
---@return string MapUICtrl
function smtvv.common.GetMapUICtrl() end

---Puts Hayataro into the party.
---@return boolean isEntry
---@return boolean isBattleIn
function smtvv.common.HayataroPartyIn() end

---Tells whether the player steers a figure.
---@param Actor string the figure
---@return boolean
function smtvv.common.IsPlayer(Actor) end

---Puts a demon into the party that comes by itself, as the story does.
---@param devilID integer the kind of demon, by its number
function smtvv.common.MaouPartyIn(devilID) end

---Takes Hayataro out of the party.
function smtvv.common.RemoveHayataro() end

---Gives a rotation with only its turn to the side.
---@param Rotation table the rotation
---@return table
function smtvv.common.RotMaskXY(Rotation) end

---Stops the player from turning the camera, or lets them again.
---@param Ignore boolean true stops them
function smtvv.common.SetPlayerIgnoreLookInput(Ignore) end

---Stops the player from walking, or lets them again.
---@param Ignore boolean true stops them
function smtvv.common.SetPlayerIgnoreMoveInput(Ignore) end

---Sets the player's experience to what their level needs.
function smtvv.common.SetPlayerLevelFlat() end

---Looks for the ground from a place on.
---@param Base table where it starts
---@param Direction table which way, such as `{X = 0, Y = 0, Z = -1}`
---@param Length number how far at most
---@param Radius number how thick the ray is; 0 for a thin one
---@param DrawDebugType EDrawDebugTrace `"None"`
---@return boolean Hit
---@return table Location
---@return table Normal
---@return EPhysicalSurface Surface
function smtvv.common.TraceGround(Base, Direction, Length, Radius, DrawDebugType) end
