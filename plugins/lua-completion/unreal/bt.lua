---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Unreal's `BTFunctionLibrary`
---@class unreal.bt
---@field ClearBlackboardValue GameFunction
---@field ClearBlackboardValueAsVector GameFunction
---@field GetBlackboardValueAsActor GameFunction
---@field GetBlackboardValueAsBool GameFunction
---@field GetBlackboardValueAsClass GameFunction
---@field GetBlackboardValueAsEnum GameFunction
---@field GetBlackboardValueAsFloat GameFunction
---@field GetBlackboardValueAsInt GameFunction
---@field GetBlackboardValueAsName GameFunction
---@field GetBlackboardValueAsObject GameFunction
---@field GetBlackboardValueAsRotator GameFunction
---@field GetBlackboardValueAsString GameFunction
---@field GetBlackboardValueAsVector GameFunction
---@field GetOwnerComponent GameFunction
---@field GetOwnersBlackboard GameFunction
---@field SetBlackboardValueAsBool GameFunction
---@field SetBlackboardValueAsClass GameFunction
---@field SetBlackboardValueAsEnum GameFunction
---@field SetBlackboardValueAsFloat GameFunction
---@field SetBlackboardValueAsInt GameFunction
---@field SetBlackboardValueAsName GameFunction
---@field SetBlackboardValueAsObject GameFunction
---@field SetBlackboardValueAsRotator GameFunction
---@field SetBlackboardValueAsString GameFunction
---@field SetBlackboardValueAsVector GameFunction
---@field StartUsingExternalEvent GameFunction
---@field StopUsingExternalEvent GameFunction
unreal.bt = {}

---@param NodeOwner string
---@param Key table
function unreal.bt.ClearBlackboardValue(NodeOwner, Key) end

---@param NodeOwner string
---@param Key table
function unreal.bt.ClearBlackboardValueAsVector(NodeOwner, Key) end

---@param NodeOwner string
---@param Key table
---@return string
function unreal.bt.GetBlackboardValueAsActor(NodeOwner, Key) end

---@param NodeOwner string
---@param Key table
---@return boolean
function unreal.bt.GetBlackboardValueAsBool(NodeOwner, Key) end

---@param NodeOwner string
---@param Key table
---@return string
function unreal.bt.GetBlackboardValueAsClass(NodeOwner, Key) end

---@param NodeOwner string
---@param Key table
---@return integer
function unreal.bt.GetBlackboardValueAsEnum(NodeOwner, Key) end

---@param NodeOwner string
---@param Key table
---@return number
function unreal.bt.GetBlackboardValueAsFloat(NodeOwner, Key) end

---@param NodeOwner string
---@param Key table
---@return integer
function unreal.bt.GetBlackboardValueAsInt(NodeOwner, Key) end

---@param NodeOwner string
---@param Key table
---@return string
function unreal.bt.GetBlackboardValueAsName(NodeOwner, Key) end

---@param NodeOwner string
---@param Key table
---@return string
function unreal.bt.GetBlackboardValueAsObject(NodeOwner, Key) end

---@param NodeOwner string
---@param Key table
---@return table
function unreal.bt.GetBlackboardValueAsRotator(NodeOwner, Key) end

---@param NodeOwner string
---@param Key table
---@return string
function unreal.bt.GetBlackboardValueAsString(NodeOwner, Key) end

---@param NodeOwner string
---@param Key table
---@return table
function unreal.bt.GetBlackboardValueAsVector(NodeOwner, Key) end

---@param NodeOwner string
---@return string
function unreal.bt.GetOwnerComponent(NodeOwner) end

---@param NodeOwner string
---@return string
function unreal.bt.GetOwnersBlackboard(NodeOwner) end

---@param NodeOwner string
---@param Key table
---@param Value boolean
function unreal.bt.SetBlackboardValueAsBool(NodeOwner, Key, Value) end

---@param NodeOwner string
---@param Key table
---@param Value string
function unreal.bt.SetBlackboardValueAsClass(NodeOwner, Key, Value) end

---@param NodeOwner string
---@param Key table
---@param Value integer
function unreal.bt.SetBlackboardValueAsEnum(NodeOwner, Key, Value) end

---@param NodeOwner string
---@param Key table
---@param Value number
function unreal.bt.SetBlackboardValueAsFloat(NodeOwner, Key, Value) end

---@param NodeOwner string
---@param Key table
---@param Value integer
function unreal.bt.SetBlackboardValueAsInt(NodeOwner, Key, Value) end

---@param NodeOwner string
---@param Key table
---@param Value string
function unreal.bt.SetBlackboardValueAsName(NodeOwner, Key, Value) end

---@param NodeOwner string
---@param Key table
---@param Value string
function unreal.bt.SetBlackboardValueAsObject(NodeOwner, Key, Value) end

---@param NodeOwner string
---@param Key table
---@param Value table
function unreal.bt.SetBlackboardValueAsRotator(NodeOwner, Key, Value) end

---@param NodeOwner string
---@param Key table
---@param Value string
function unreal.bt.SetBlackboardValueAsString(NodeOwner, Key, Value) end

---@param NodeOwner string
---@param Key table
---@param Value table
function unreal.bt.SetBlackboardValueAsVector(NodeOwner, Key, Value) end

---@param NodeOwner string
---@param OwningActor string
function unreal.bt.StartUsingExternalEvent(NodeOwner, OwningActor) end

---@param NodeOwner string
function unreal.bt.StopUsingExternalEvent(NodeOwner) end
