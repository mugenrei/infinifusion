---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Figures that break
---@class smtvv.devil_dm_asset_table
---@field FindMDAsset GameFunction
---@field GetDevilDMAssetID GameFunction
smtvv.devil_dm_asset_table = {}

---Gives the mesh a demon breaks into.
---@param EnemyID integer the kind of demon, by its number
---@return string AssetData
function smtvv.devil_dm_asset_table.FindMDAsset(EnemyID) end

---Gives the mesh a demon breaks into, and whether it has one.
---@param DevilID integer the kind of demon, by its number
---@return string DM
---@return boolean isValid
function smtvv.devil_dm_asset_table.GetDevilDMAssetID(DevilID) end
