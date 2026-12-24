---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Bones as the figure was made
---@class smtvv.skinned_mesh
---@field GetComposedRefPoseTransform GameFunction
---@field GetMaxDistanceFactor GameFunction
---@field GetRefPoseTransform GameFunction
smtvv.skinned_mesh = {}

---Gives a bone's place in the whole figure, as the figure was made.
---@param target string the figure's mesh
---@param BoneName string the bone
---@return table
function smtvv.skinned_mesh.GetComposedRefPoseTransform(target, BoneName) end

---Tells how large a figure is on the screen, by which it is drawn more simply.
---@param Component string the figure's mesh
---@return number
function smtvv.skinned_mesh.GetMaxDistanceFactor(Component) end

---Gives a bone's place against the one above it, as the figure was made.
---@param target string the figure's mesh
---@param BoneName string the bone
---@return table
function smtvv.skinned_mesh.GetRefPoseTransform(target, BoneName) end
