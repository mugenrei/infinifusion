---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Abscesses on the map
---@class smtvv.magatsuka
---@field ChangeBGM_MagatsukaOrMap GameFunction
---@field MagatsukaFound_To_OtherScene GameFunction
---@field OtherScene_To_MagatsukaFound GameFunction
---@field RecalcMagatsukaGaze GameFunction
---@field ReleaseMagatsukaGaze GameFunction
---@field ShowMagatsukaAll GameFunction
smtvv.magatsuka = {}

---Plays the music of an Abscess or of the map, by whether one is near.
---@param FadeType EFadeType how the music changes
function smtvv.magatsuka.ChangeBGM_MagatsukaOrMap(FadeType) end

---Lets the look of a found Abscess rest, as when the menu opens.
function smtvv.magatsuka.MagatsukaFound_To_OtherScene() end

---Brings the look of a found Abscess back, as when the menu closes.
function smtvv.magatsuka.OtherScene_To_MagatsukaFound() end

---Lets Abscesses look for the player.
---@param Actors string[] the Abscesses
---@return string[] Actors
function smtvv.magatsuka.RecalcMagatsukaGaze(Actors) end

---Lets Abscesses lose the player.
---@param Actors string[] the Abscesses
---@return string[] Actors
function smtvv.magatsuka.ReleaseMagatsukaGaze(Actors) end

---Shows or hides Abscesses.
---@param Actors string[] the Abscesses
---@param Show boolean true shows them
---@return string[] Actors
function smtvv.magatsuka.ShowMagatsukaAll(Actors, Show) end
