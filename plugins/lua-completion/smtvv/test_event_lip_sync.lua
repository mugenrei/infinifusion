---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Sharpness of textures
---@class smtvv.test_event_lip_sync
---@field ClampLODGroup GameFunction
---@field Debug_RecreateSamplerStates GameFunction
---@field GetAssetClass GameFunction
---@field GetLODBias GameFunction
---@field GetTextureGroupName GameFunction
---@field LogTextureLODInfo GameFunction
---@field SetLODBias GameFunction
smtvv.test_event_lip_sync = {}

---Turns a number that is not a group's into the first or the last.
---@param LODGroup integer the number
---@return integer
function smtvv.test_event_lip_sync.ClampLODGroup(LODGroup) end

---Makes a group's textures sharper or softer at once.
---@param LODGroup TextureGroup the group
---@param MipMapBias number the steps; negative for sharper
function smtvv.test_event_lip_sync.Debug_RecreateSamplerStates(LODGroup, MipMapBias) end

---Always gives nothing in the retail game.
---@param Object string not used
---@return string
function smtvv.test_event_lip_sync.GetAssetClass(Object) end

---Tells how many steps a group's textures are made smaller.
---@param LODGroup integer the group's number, 0 to 48
---@return integer
function smtvv.test_event_lip_sync.GetLODBias(LODGroup) end

---Tells a group's name, such as "WorldNormalMap".
---@param LODGroup integer the group's number, 0 to 48
---@return string
function smtvv.test_event_lip_sync.GetTextureGroupName(LODGroup) end

---Writes every group into the makers' log.
function smtvv.test_event_lip_sync.LogTextureLODInfo() end

---Sets how many steps a group's textures are made smaller. It counts for textures loaded from then on.
---@param LODGroup integer the group's number, 0 to 48
---@param LODBias integer the steps; negative for sharper
function smtvv.test_event_lip_sync.SetLODBias(LODGroup, LODBias) end
