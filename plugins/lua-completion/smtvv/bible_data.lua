---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---The Demon Compendium
---@class smtvv.bible_data
---@field CheckBibleEntry GameFunction
---@field CompareNkmAndBible GameFunction
---@field EntryBible_ByNkmIndex GameFunction
---@field EntryBibleAll GameFunction
---@field EntryBibleFirst_ByNkmIndex GameFunction
---@field GetBibleData GameFunction
---@field GetBibleDataDirect GameFunction
---@field GetBibleEntryNum GameFunction
---@field GetBibleMax GameFunction
---@field InitBible GameFunction
---@field InitBibleAll GameFunction
---@field IsAbleBibleEntry GameFunction
---@field SetBibleData GameFunction
---@field SetBibleEntryFlag GameFunction
smtvv.bible_data = {}

---Tells whether a demon is in the Compendium.
---@param DevilID integer the kind of demon, by its number
---@return boolean
function smtvv.bible_data.CheckBibleEntry(DevilID) end

---Tells whether a demon of the party is just as in the Compendium.
---@param NkmIndex integer the demon's place in the party's data, 0 to 29
---@return boolean
function smtvv.bible_data.CompareNkmAndBible(NkmIndex) end

---Enters a demon of the party as it is now.
---@param NkmIndex integer the demon's place in the party's data, 0 to 29
function smtvv.bible_data.EntryBible_ByNkmIndex(NkmIndex) end

---Enters every demon of the party as it is now.
function smtvv.bible_data.EntryBibleAll() end

---Enters a demon of the party if it is not in the Compendium.
---@param NkmIndex integer the demon's place in the party's data, 0 to 29
---@return boolean
function smtvv.bible_data.EntryBibleFirst_ByNkmIndex(NkmIndex) end

---Gives a copy of how a demon is in the Compendium.
---@param DevilID integer the kind of demon, by its number
---@return table
function smtvv.bible_data.GetBibleData(DevilID) end

---Gives how a demon is in the Compendium.
---@param DevilID integer the kind of demon, by its number
---@return table
function smtvv.bible_data.GetBibleDataDirect(DevilID) end

---Tells how many demons the Compendium has.
---@return integer
function smtvv.bible_data.GetBibleEntryNum() end

---Always 1201: one more than the highest number of a demon.
---@return integer
function smtvv.bible_data.GetBibleMax() end

---Sets a demon's entry back to how the game made it.
---@param DevilID integer the kind of demon, by its number
function smtvv.bible_data.InitBible(DevilID) end

---Empties the Compendium.
function smtvv.bible_data.InitBibleAll() end

---Tells whether a kind of demon can be in the Compendium.
---@param DevilID integer the kind of demon, by its number
---@return boolean
function smtvv.bible_data.IsAbleBibleEntry(DevilID) end

---Changes how a demon is in the Compendium.
---@param DevilID integer the kind of demon, by its number
---@param Data table the new entry, in the form `GetBibleData` gives it
function smtvv.bible_data.SetBibleData(DevilID, Data) end

---Sets whether a demon counts as entered.
---@param DevilID integer the kind of demon, by its number
---@param IsEntry boolean true for entered
function smtvv.bible_data.SetBibleEntryFlag(DevilID, IsEntry) end
