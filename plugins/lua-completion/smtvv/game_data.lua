---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---The game as a whole
---@class smtvv.game_data
---@field AddMoonAge GameFunction
---@field ClearTotalGameTime GameFunction
---@field Get_Debug_DLC_ClearAnnounceFlag GameFunction
---@field GetBtnHelpIconModeTick GameFunction
---@field GetBtnHelpInitIconMode GameFunction
---@field GetCampHelpAllOnFlag GameFunction
---@field GetCampUtsusemiSortAscendingType GameFunction
---@field GetCampUtsusemiSortType GameFunction
---@field GetCampWheelValue GameFunction
---@field GetIconHelpStatus GameFunction
---@field GetMoonAge GameFunction
---@field GetNeedDlcCheckAndAnnounceFlag GameFunction
---@field GetOldNewRoute GameFunction
---@field GetReleaseAllBuyItemFlag GameFunction
---@field GetTotalGameTime GameFunction
---@field GetUIListAnimationFadeType GameFunction
---@field GetUtsusemiSortSkillId GameFunction
---@field GetUtsusemiSortUnusedFlag GameFunction
---@field InitCreationNewGame GameFunction
---@field InitializeUtsusemiSortSkillBuffer GameFunction
---@field InitializeUtsusemiSortSkillBuffer_AllAttr GameFunction
---@field InitNewGame GameFunction
---@field InitReincarnationNewGame GameFunction
---@field InitRenewalNewGame GameFunction
---@field IsBootingIconHelp GameFunction
---@field IsCampHelpNewIconFlag GameFunction
---@field IsCampHelpOpened GameFunction
---@field IsCampHelpOpenedByIndex GameFunction
---@field IsCampMenuNewIconOpened GameFunction
---@field ResetUtsusemiSortSkillBuffer GameFunction
---@field ResetUtsusemiSortSkillBuffer_AllAttr GameFunction
---@field RestoreActivityIDfromGameData GameFunction
---@field Set_Debug_DLC_ClearAnnounceFlag GameFunction
---@field SetBtnHelpIconModeTick GameFunction
---@field SetBtnHelpInitIconMode GameFunction
---@field SetCampHelpAllClosed GameFunction
---@field SetCampHelpAllOnFlag GameFunction
---@field SetCampHelpAllOpened GameFunction
---@field SetCampHelpClosedByIndex GameFunction
---@field SetCampHelpNewIconFlag GameFunction
---@field SetCampHelpOpened GameFunction
---@field SetCampHelpOpenedByIndex GameFunction
---@field SetCampMenuNewIconFlag GameFunction
---@field SetCampUtsusemiSortAscendingType GameFunction
---@field SetCampUtsusemiSortType GameFunction
---@field SetCampWheelValue GameFunction
---@field SetIconHelpStatus GameFunction
---@field SetMoonAge GameFunction
---@field SetNeedDlcCheckAndAnnounceFlag GameFunction
---@field SetOldNewRoute GameFunction
---@field SetOldNewRouteFromEventFlag GameFunction
---@field SetReleaseAllBuyItemFlag GameFunction
---@field SetUIListAnimationFadeType GameFunction
---@field SetUtsusemiSortSkillBuffer GameFunction
---@field SetUtsusemiSortSkillId GameFunction
---@field SetUtsusemiSortUnusedFlag GameFunction
---@field StoreActivityIDtoGameData GameFunction
---@field UpdateTotalGameTime GameFunction
---@field UtsusemiSortSkillBufferSort GameFunction
smtvv.game_data = {}

---Lets the moon go on by some steps. After 16 it starts again.
---@param addValue integer how many steps
function smtvv.game_data.AddMoonAge(addValue) end

---Sets the time played to 0.
function smtvv.game_data.ClearTotalGameTime() end

---A help for the makers: always false in the retail game.
---@return boolean
function smtvv.game_data.Get_Debug_DLC_ClearAnnounceFlag() end

---Tells whether the button help follows what the player uses.
---@return boolean
function smtvv.game_data.GetBtnHelpIconModeTick() end

---Tells whether the button help starts with the signs of a controller.
---@return boolean
function smtvv.game_data.GetBtnHelpInitIconMode() end

---Tells whether the menu lists all pages of the tutorials, seen or not.
---@return boolean
function smtvv.game_data.GetCampHelpAllOnFlag() end

---Tells whether the Essences in the menu are sorted upwards.
---@return boolean
function smtvv.game_data.GetCampUtsusemiSortAscendingType() end

---Tells how the Essences in the menu are sorted.
---@return integer
function smtvv.game_data.GetCampUtsusemiSortType() end

---Tells how far the mouse wheel has turned in the menu.
---@return number
function smtvv.game_data.GetCampWheelValue() end

---Tells how far the window that explains icons is: 0 closed, 1 asked for, 2 open, 3 closing.
---@return integer
function smtvv.game_data.GetIconHelpStatus() end

---Tells the age of the moon, from the new moon (`SILENT`) over `HALF` and `FULL` and back (`_REV`).
---@return E_MOON_AGE
function smtvv.game_data.GetMoonAge() end

---Tells whether the add-ons still have to be looked up and announced.
---@return boolean
function smtvv.game_data.GetNeedDlcCheckAndAnnounceFlag() end

---Tells the route of the story: Canon of Creation (`E_OldRoute`), Canon of Vengeance (`E_NewRoute`) or still before the choice (`E_CommonRoute`).
---@return E_OldNewRoute
function smtvv.game_data.GetOldNewRoute() end

---A help for the makers: always false in the retail game.
---@return boolean
function smtvv.game_data.GetReleaseAllBuyItemFlag() end

---Tells how long this save was played.
---@return integer
function smtvv.game_data.GetTotalGameTime() end

---Tells how the lines of a list in the windows appear.
---@return integer
function smtvv.game_data.GetUIListAnimationFadeType() end

---Tells the skill the Essences are searched for, or 0.
---@return integer
function smtvv.game_data.GetUtsusemiSortSkillId() end

---Tells whether the search for Essences shows only unused ones.
---@return boolean
function smtvv.game_data.GetUtsusemiSortUnusedFlag() end

---Sets everything to the start of a Godborn game: it keeps what a Reborn game keeps, and the enemies are much stronger.
function smtvv.game_data.InitCreationNewGame() end

---Makes room for the skills of one element in the sorting of Essences.
---@param InPriority integer the element's number
---@return boolean
function smtvv.game_data.InitializeUtsusemiSortSkillBuffer(InPriority) end

---Makes room for the skills of every element in the sorting of Essences. The game does it as it starts.
---@return boolean
function smtvv.game_data.InitializeUtsusemiSortSkillBuffer_AllAttr() end

---Sets everything to the start of a new game.
function smtvv.game_data.InitNewGame() end

---Sets everything to the start of a Reborn game, which keeps the levels, party, items, Macca and Glory.
function smtvv.game_data.InitReincarnationNewGame() end

---Sets everything to the start of a Newborn game, which keeps little: the Compendium, what is known about enemies, some Miracles.
function smtvv.game_data.InitRenewalNewGame() end

---Tells whether the window that explains icons is open.
---@return boolean
function smtvv.game_data.IsBootingIconHelp() end

---Tells whether a page of the tutorials was read in the menu, so that it has no "new" sign.
---@param InMessageId integer the page's number
---@return boolean
function smtvv.game_data.IsCampHelpNewIconFlag(InMessageId) end

---Tells whether a page of the tutorials was seen, so that the menu lists it.
---@param InMessageId integer the page's number
---@return boolean
function smtvv.game_data.IsCampHelpOpened(InMessageId) end

---Tells whether a page of the tutorials was seen, by its row in the table.
---@param InIndex integer the row, from 0
---@return boolean
function smtvv.game_data.IsCampHelpOpenedByIndex(InIndex) end

---Tells whether a line of the menu was opened once, so that it has no "new" sign.
---@param InMenuIndex integer the line's place in the menu, from 0
---@return boolean
function smtvv.game_data.IsCampMenuNewIconOpened(InMenuIndex) end

---Empties the skills of one element in the sorting of Essences.
---@param InPriority integer the element's number
---@return boolean
function smtvv.game_data.ResetUtsusemiSortSkillBuffer(InPriority) end

---Empties the skills of every element in the sorting of Essences.
---@return boolean
function smtvv.game_data.ResetUtsusemiSortSkillBuffer_AllAttr() end

---Takes the PlayStation's current activity from the save. On Windows it does nothing, but the game calls it at the end of loading a save, so `on` tells a mod that one is loaded.
function smtvv.game_data.RestoreActivityIDfromGameData() end

---A help for the makers: it always sets false in the retail game.
---@param InParam boolean not used
---@return boolean
function smtvv.game_data.Set_Debug_DLC_ClearAnnounceFlag(InParam) end

---A help for the makers; it does nothing in the retail game.
---@param IsActiveTick boolean not used
---@return boolean
function smtvv.game_data.SetBtnHelpIconModeTick(IsActiveTick) end

---Chooses whether the button help starts with the signs of a controller.
---@param IsGamePad boolean true for a controller, false for a keyboard
---@return boolean
function smtvv.game_data.SetBtnHelpInitIconMode(IsGamePad) end

---Lets the menu list only the pages of the tutorials that were seen.
---@return boolean
function smtvv.game_data.SetCampHelpAllClosed() end

---Lets the menu list all pages of the tutorials, seen or not.
---@param inFlag boolean true lists them all
---@return boolean
function smtvv.game_data.SetCampHelpAllOnFlag(inFlag) end

---Lets the menu list all pages of the tutorials.
---@return boolean
function smtvv.game_data.SetCampHelpAllOpened() end

---Notes that a page of the tutorials was not seen, by its row in the table.
---@param InIndex integer the row, from 0
---@return boolean
function smtvv.game_data.SetCampHelpClosedByIndex(InIndex) end

---Notes whether a page of the tutorials was read in the menu.
---@param InMessageId integer the page's number
---@param inFlag boolean true for read
---@return boolean
function smtvv.game_data.SetCampHelpNewIconFlag(InMessageId, inFlag) end

---Notes that a page of the tutorials was seen, so that the menu lists it.
---@param InMessageId integer the page's number
---@return boolean
function smtvv.game_data.SetCampHelpOpened(InMessageId) end

---Notes that a page of the tutorials was seen, by its row in the table.
---@param InIndex integer the row, from 0
---@return boolean
function smtvv.game_data.SetCampHelpOpenedByIndex(InIndex) end

---Notes that a line of the menu was opened, so that it has no "new" sign.
---@param InMenuIndex integer the line's place in the menu, from 0
---@return boolean
function smtvv.game_data.SetCampMenuNewIconFlag(InMenuIndex) end

---Chooses whether the Essences in the menu are sorted upwards.
---@param InAscendingType boolean true for upwards
---@return boolean
function smtvv.game_data.SetCampUtsusemiSortAscendingType(InAscendingType) end

---Chooses how the Essences in the menu are sorted.
---@param InSortKind integer the number of the sorting
---@return boolean
function smtvv.game_data.SetCampUtsusemiSortType(InSortKind) end

---Sets how far the mouse wheel has turned in the menu.
---@param InValue number how far
---@return boolean
function smtvv.game_data.SetCampWheelValue(InValue) end

---Sets how far the window that explains icons is.
---@param InStatus integer 0 closes it, 1 asks for it
---@return boolean
function smtvv.game_data.SetIconHelpStatus(InStatus) end

---Sets the age of the moon and starts its step anew.
---@param moonAge E_MOON_AGE
function smtvv.game_data.SetMoonAge(moonAge) end

---Notes that the add-ons were looked up and announced. In the retail game it always notes this, whatever it is given.
---@param IsNeed boolean not used
---@param IsForce boolean not used
---@return boolean
function smtvv.game_data.SetNeedDlcCheckAndAnnounceFlag(IsNeed, IsForce) end

---Notes the route of the story.
---@param inOldNewRoute E_OldNewRoute
function smtvv.game_data.SetOldNewRoute(inOldNewRoute) end

---Notes the route of the story as its flags say.
function smtvv.game_data.SetOldNewRouteFromEventFlag() end

---A help for the makers; it does nothing in the retail game.
---@param IsRelease boolean not used
---@return boolean
function smtvv.game_data.SetReleaseAllBuyItemFlag(IsRelease) end

---Chooses how the lines of a list in the windows appear.
---@param InType integer the number of the way
---@return boolean
function smtvv.game_data.SetUIListAnimationFadeType(InType) end

---Collects a demon's skills for the sorting of Essences by skill.
---@param InDevilId integer the kind of demon, by its number
---@return integer
function smtvv.game_data.SetUtsusemiSortSkillBuffer(InDevilId) end

---Chooses the skill the Essences are searched for.
---@param InSkillId integer the skill's number
---@return boolean
function smtvv.game_data.SetUtsusemiSortSkillId(InSkillId) end

---Chooses whether the search for Essences shows only unused ones.
---@param inFlag boolean true for unused ones only
---@return boolean
function smtvv.game_data.SetUtsusemiSortUnusedFlag(inFlag) end

---Notes the PlayStation's current activity in the save.
function smtvv.game_data.StoreActivityIDtoGameData() end

---Adds to the time played, up to 9,999 hours.
---@param DeltaTime number the seconds
function smtvv.game_data.UpdateTotalGameTime(DeltaTime) end

---Sorts the collected skills of one element.
---@param InSortKind integer by what
---@param InSortType integer upwards or downwards
---@param InPriority integer the element's number
---@return boolean
function smtvv.game_data.UtsusemiSortSkillBufferSort(InSortKind, InSortType, InPriority) end
