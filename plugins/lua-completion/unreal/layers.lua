---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Unreal's `LayersBlueprintLibrary`
---@class unreal.layers
---@field AddActorToLayer GameFunction
---@field GetActors GameFunction
---@field RemoveActorFromLayer GameFunction
unreal.layers = {}

---@param InActor string
---@param Layer table
function unreal.layers.AddActorToLayer(InActor, Layer) end

---@param ActorLayer table
---@return string[]
function unreal.layers.GetActors(ActorLayer) end

---@param InActor string
---@param Layer table
function unreal.layers.RemoveActorFromLayer(InActor, Layer) end
