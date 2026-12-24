---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Unreal's `AtomSpectrumAnalyzer`
---@class unreal.atom_spectrum_analyzer
---@field CreateDspSpectra GameFunction
---@field GetLevels GameFunction
---@field GetLevelsDB GameFunction
unreal.atom_spectrum_analyzer = {}

---@param asr_rack string
---@param bus_name string
---@param num_bands integer
function unreal.atom_spectrum_analyzer.CreateDspSpectra(asr_rack, bus_name, num_bands) end

---@return number[] spectra
function unreal.atom_spectrum_analyzer.GetLevels() end

---@param display_range number
---@return number[] spectra
function unreal.atom_spectrum_analyzer.GetLevelsDB(display_range) end
