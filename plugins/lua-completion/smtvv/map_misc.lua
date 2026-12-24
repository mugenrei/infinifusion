---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Fog, colours and shapes
---@class smtvv.map_misc
---@field ColorHSVInterp GameFunction
---@field CreateRandomSeedFromString GameFunction
---@field PrintFogVerbose GameFunction
---@field SetSecondFogData GameFunction
---@field SetShapeComponentColor GameFunction
smtvv.map_misc = {}

---Mixes two colours by their hue, so that the way between does not go grey.
---@param ColorA table the first
---@param ColorB table the second
---@param Alpha number how much of the second, 0 to 1
---@return table
function smtvv.map_misc.ColorHSVInterp(ColorA, ColorB, Alpha) end

---Makes a number out of a text: always the same for the same text.
---@param Str string the text
---@return integer
function smtvv.map_misc.CreateRandomSeedFromString(Str) end

---A help for the makers; it does nothing in the retail game.
---@param inString string
---@param bVeryVerbose boolean
function smtvv.map_misc.PrintFogVerbose(inString, bVeryVerbose) end

---Sets the second layer of a fog.
---@param target string the fog
---@param FogDensity number how thick
---@param FogHeightFalloff number how quickly it gets thinner upwards
---@param FogHeightOffset number how high it lies
function smtvv.map_misc.SetSecondFogData(target, FogDensity, FogHeightFalloff, FogHeightOffset) end

---Sets the colour of an invisible shape's lines, which only the makers see.
---@param ShapeComponent string the shape
---@param Color table the colour
function smtvv.map_misc.SetShapeComponentColor(ShapeComponent, Color) end
