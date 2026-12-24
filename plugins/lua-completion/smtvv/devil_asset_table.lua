---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---The demons' figures
---@class smtvv.devil_asset_table
---@field FindAssetData GameFunction
---@field GetDevilAssetClassData GameFunction
---@field GetDevilAssetTableInstance GameFunction
---@field GetDevilPostData GameFunction
smtvv.devil_asset_table = {}

---Gives a demon's row in the table.
---@param EnemyID integer the kind of demon, by its number
---@return table AssetData
function smtvv.devil_asset_table.FindAssetData(EnemyID) end

---Tells the class of a demon's figure on the map and in battle.
---@param EnemyID integer the kind of demon, by its number
---@return string ClassAssetID
---@return string PlayerBaseAssetID
function smtvv.devil_asset_table.GetDevilAssetClassData(EnemyID) end

---Gives the object that holds the table.
---@return string Instance
---@return boolean isValid
function smtvv.devil_asset_table.GetDevilAssetTableInstance() end

---Tells how much room a demon needs in battle: the squares it takes, and how tall it is.
---@param EnemyID integer the kind of demon, by its number
---@return table PostData
function smtvv.devil_asset_table.GetDevilPostData(EnemyID) end
