---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Helpers for figures
---@class smtvv.chara_util
---@field FindOriginalDevilIByRawMap GameFunction
---@field GetCalcIKLevel GameFunction
---@field GetLODLevel GameFunction
---@field GetSyncGroupPosition GameFunction
---@field LoadDevilAssetTableRawData GameFunction
---@field PickUpStatus_inner GameFunction
---@field PickUpSurfaceStatus_inner GameFunction
---@field SetUpState_inner GameFunction
smtvv.chara_util = {}

---Tells the demon whose figure a kind of demon uses.
---@param DevilID integer the kind of demon, by its number
---@param RawMap table the table, as `LoadDevilAssetTableRawData` gives it
---@return integer
function smtvv.chara_util.FindOriginalDevilIByRawMap(DevilID, RawMap) end

---Tells how exactly a figure's feet follow the ground, by how simply it is drawn.
---@param Mesh string the figure's mesh
---@return integer
function smtvv.chara_util.GetCalcIKLevel(Mesh) end

---Tells how simply a figure is drawn now: 0 for in full, 3 without a figure.
---@param Mesh string the figure's mesh
---@return integer
function smtvv.chara_util.GetLODLevel(Mesh) end

---Tells where animations that run together are, between which two marks.
---@param AnimInstance string the figure's animation
---@param GroupName string the group's name
---@return string OutPreviousMarkerName
---@return string OutNextMarkerName
---@return number OutPositionBetweenMarkers
function smtvv.chara_util.GetSyncGroupPosition(AnimInstance, GroupName) end

---Reads the table of the demons' figures.
---@param DataTable string the table
---@param OutMap table what is there already
---@return boolean
---@return table OutMap
function smtvv.chara_util.LoadDevilAssetTableRawData(DataTable, OutMap) end

---Turns ailments into a list of them.
---@param State integer the ailments, one bit for each
---@return E_BAD_STATUS[]
function smtvv.chara_util.PickUpStatus_inner(State) end

---Tells which ailment is shown on a figure's surface when it has several.
---@param State integer the ailments, one bit for each
---@param BeforeStatus E_BAD_STATUS the one shown until now
---@return E_BAD_STATUS ret
---@return boolean IsNeedResetMaterial
function smtvv.chara_util.PickUpSurfaceStatus_inner(State, BeforeStatus) end

---Turns a list of ailments into one number, with one bit for each.
---@param BadStatus E_BAD_STATUS[] the ailments
---@return integer
function smtvv.chara_util.SetUpState_inner(BadStatus) end
