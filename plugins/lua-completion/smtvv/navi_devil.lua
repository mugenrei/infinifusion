---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---The demon navigator on the map
---@class smtvv.navi_devil
---@field ChangeNaviDevil_FromPawn GameFunction
---@field ChangeNaviDevilScale GameFunction
---@field DestroyNaviDevil GameFunction
---@field DestroyNaviDevil_BeforeEvent GameFunction
---@field IsLargeNaviDevil GameFunction
---@field IsPatch103NaviDevil GameFunction
---@field LotNaviGimmickExist GameFunction
---@field RespawnNaviDevil_AfterEvent GameFunction
---@field SetVisibility_NaviEffect GameFunction
---@field SetVisibilityNaviDevil GameFunction
---@field SpawnNaviDevil GameFunction
---@field UpdateNaviMinimapIcon GameFunction
---@field WarpNaviDevilBasePosition GameFunction
smtvv.navi_devil = {}

---Makes a demon that stands on the map the demon navigator.
---@param Pawn string the demon's figure
---@param NaviDevil E_NAVI_DEVIL which one it is
function smtvv.navi_devil.ChangeNaviDevil_FromPawn(Pawn, NaviDevil) end

---Gives a figure the size a demon navigator has.
---@param Pawn string the figure
---@param NaviType E_NAVI_DEVIL which demon navigator
function smtvv.navi_devil.ChangeNaviDevilScale(Pawn, NaviType) end

---Takes the demon navigator away.
function smtvv.navi_devil.DestroyNaviDevil() end

---Takes the demon navigator away before a scene.
function smtvv.navi_devil.DestroyNaviDevil_BeforeEvent() end

---Tells whether a demon navigator is one of the large ones.
---@param NaviDevil E_NAVI_DEVIL which one
---@return boolean Large
function smtvv.navi_devil.IsLargeNaviDevil(NaviDevil) end

---Tells whether a demon navigator came with the game's update 1.03.
---@param NaviDevil E_NAVI_DEVIL which one
---@return boolean DLC
function smtvv.navi_devil.IsPatch103NaviDevil(NaviDevil) end

---Draws again which hidden places are there.
function smtvv.navi_devil.LotNaviGimmickExist() end

---Brings the demon navigator back after a scene.
function smtvv.navi_devil.RespawnNaviDevil_AfterEvent() end

---Shows or hides the light of the demon navigator.
---@param Visible boolean true shows it
function smtvv.navi_devil.SetVisibility_NaviEffect(Visible) end

---Shows or hides the demon navigator, as around a scene.
---@param Visible boolean true shows it
function smtvv.navi_devil.SetVisibilityNaviDevil(Visible) end

---Lets a demon navigator appear, instead of the one that is there.
---@param NaviDevil E_NAVI_DEVIL which one, such as `"E_NAVI_DEVIL_DEV059_PIXIE"`
function smtvv.navi_devil.SpawnNaviDevil(NaviDevil) end

---Shows or hides a demon navigator's sign on the minimap.
---@param Navi E_NAVI_DEVIL which one
---@param FlagSwitch boolean true shows it
---@param NaviNotChange boolean true in all of the game's calls
function smtvv.navi_devil.UpdateNaviMinimapIcon(Navi, FlagSwitch, NaviNotChange) end

---Puts the demon navigator next to the player at once.
---@param CalcOnGround boolean true looks for the ground there
function smtvv.navi_devil.WarpNaviDevilBasePosition(CalcOnGround) end
