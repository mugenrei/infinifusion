---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Unreal's `AIBlueprintHelperLibrary`
---@class unreal.ai_blueprint_helper
---@field CreateMoveToProxyObject GameFunction
---@field GetAIController GameFunction
---@field GetBlackboard GameFunction
---@field GetCurrentPath GameFunction
---@field GetCurrentPathIndex GameFunction
---@field GetCurrentPathPoints GameFunction
---@field GetNextNavLinkIndex GameFunction
---@field IsValidAIDirection GameFunction
---@field IsValidAILocation GameFunction
---@field IsValidAIRotation GameFunction
---@field LockAIResourcesWithAnimation GameFunction
---@field SendAIMessage GameFunction
---@field SimpleMoveToActor GameFunction
---@field SimpleMoveToLocation GameFunction
---@field SpawnAIFromClass GameFunction
---@field UnlockAIResourcesWithAnimation GameFunction
unreal.ai_blueprint_helper = {}

---@param Pawn string
---@param Destination table
---@param TargetActor string
---@param AcceptanceRadius number
---@param bStopOnOverlap boolean
---@return string
function unreal.ai_blueprint_helper.CreateMoveToProxyObject(Pawn, Destination, TargetActor, AcceptanceRadius, bStopOnOverlap) end

---@param ControlledActor string
---@return string
function unreal.ai_blueprint_helper.GetAIController(ControlledActor) end

---@param target string
---@return string
function unreal.ai_blueprint_helper.GetBlackboard(target) end

---@param Controller string
---@return string
function unreal.ai_blueprint_helper.GetCurrentPath(Controller) end

---@param Controller string
---@return integer
function unreal.ai_blueprint_helper.GetCurrentPathIndex(Controller) end

---@param Controller string
---@return table[]
function unreal.ai_blueprint_helper.GetCurrentPathPoints(Controller) end

---@param Controller string
---@return integer
function unreal.ai_blueprint_helper.GetNextNavLinkIndex(Controller) end

---@param DirectionVector table
---@return boolean
function unreal.ai_blueprint_helper.IsValidAIDirection(DirectionVector) end

---@param Location table
---@return boolean
function unreal.ai_blueprint_helper.IsValidAILocation(Location) end

---@param Rotation table
---@return boolean
function unreal.ai_blueprint_helper.IsValidAIRotation(Rotation) end

---@param AnimInstance string
---@param bLockMovement boolean
---@param LockAILogic boolean
function unreal.ai_blueprint_helper.LockAIResourcesWithAnimation(AnimInstance, bLockMovement, LockAILogic) end

---@param target string
---@param Message string
---@param MessageSource string
---@param bSuccess boolean
function unreal.ai_blueprint_helper.SendAIMessage(target, Message, MessageSource, bSuccess) end

---@param Controller string
---@param Goal string
function unreal.ai_blueprint_helper.SimpleMoveToActor(Controller, Goal) end

---@param Controller string
---@param Goal table
function unreal.ai_blueprint_helper.SimpleMoveToLocation(Controller, Goal) end

---@param PawnClass string
---@param BehaviorTree string
---@param Location table
---@param Rotation table
---@param bNoCollisionFail boolean
---@param Owner string
---@return string
function unreal.ai_blueprint_helper.SpawnAIFromClass(PawnClass, BehaviorTree, Location, Rotation, bNoCollisionFail, Owner) end

---@param AnimInstance string
---@param bUnlockMovement boolean
---@param UnlockAILogic boolean
function unreal.ai_blueprint_helper.UnlockAIResourcesWithAnimation(AnimInstance, bUnlockMovement, UnlockAILogic) end
