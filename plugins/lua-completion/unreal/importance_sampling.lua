---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Unreal's `ImportanceSamplingLibrary`
---@class unreal.importance_sampling
---@field BreakImportanceTexture GameFunction
---@field ImportanceSample GameFunction
---@field MakeImportanceTexture GameFunction
---@field NextSobolCell2D GameFunction
---@field NextSobolCell3D GameFunction
---@field NextSobolFloat GameFunction
---@field RandomSobolCell2D GameFunction
---@field RandomSobolCell3D GameFunction
---@field RandomSobolFloat GameFunction
unreal.importance_sampling = {}

---@param ImportanceTexture table
---@return string Texture
---@return EImportanceWeight WeightingFunc
function unreal.importance_sampling.BreakImportanceTexture(ImportanceTexture) end

---@param Texture table
---@param Rand table
---@param Samples integer
---@param Intensity number
---@return table SamplePosition
---@return table SampleColor
---@return number SampleIntensity
---@return number SampleSize
function unreal.importance_sampling.ImportanceSample(Texture, Rand, Samples, Intensity) end

---@param Texture string
---@param WeightingFunc EImportanceWeight
---@return table
function unreal.importance_sampling.MakeImportanceTexture(Texture, WeightingFunc) end

---@param Index integer
---@param NumCells integer
---@param PreviousValue table
---@return table
function unreal.importance_sampling.NextSobolCell2D(Index, NumCells, PreviousValue) end

---@param Index integer
---@param NumCells integer
---@param PreviousValue table
---@return table
function unreal.importance_sampling.NextSobolCell3D(Index, NumCells, PreviousValue) end

---@param Index integer
---@param Dimension integer
---@param PreviousValue number
---@return number
function unreal.importance_sampling.NextSobolFloat(Index, Dimension, PreviousValue) end

---@param Index integer
---@param NumCells integer
---@param Cell table
---@param Seed table
---@return table
function unreal.importance_sampling.RandomSobolCell2D(Index, NumCells, Cell, Seed) end

---@param Index integer
---@param NumCells integer
---@param Cell table
---@param Seed table
---@return table
function unreal.importance_sampling.RandomSobolCell3D(Index, NumCells, Cell, Seed) end

---@param Index integer
---@param Dimension integer
---@param Seed number
---@return number
function unreal.importance_sampling.RandomSobolFloat(Index, Dimension, Seed) end
