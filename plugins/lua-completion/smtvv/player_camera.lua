---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---The camera behind the player
---@class smtvv.player_camera
---@field ForceImmediateCameraHeightAdjust GameFunction
---@field GetDefaultPlayerCameraFOV GameFunction
---@field GetPlayerCamera GameFunction
---@field GetPlayerSpringArm GameFunction
---@field ["Immediate Temp Toggle Dither State"] GameFunction
---@field ReapplyDitherState GameFunction
---@field ResetPlayerCameraRotation GameFunction
---@field SendDiscardPlayerSpringArmLagRequest GameFunction
---@field ["Set View Target with Blend Curve"] GameFunction
---@field ["Set View Target with Blend Quartanion"] GameFunction
---@field SetPlayerCameraRotation GameFunction
---@field TryForceUpdatePlayerCameraCache GameFunction
smtvv.player_camera = {}

---Puts the camera at its height at once instead of softly.
function smtvv.player_camera.ForceImmediateCameraHeightAdjust() end

---Tells the camera's usual angle: 60 degrees.
---@return number DefaultFOV
function smtvv.player_camera.GetDefaultPlayerCameraFOV() end

---Gives the player's camera, or `nil`.
---@return string PlayerCamera
function smtvv.player_camera.GetPlayerCamera() end

---Gives the arm that holds the camera behind the player. Its length is the distance.
---@return string PlayerSpringArmComponent
function smtvv.player_camera.GetPlayerSpringArm() end

---Stops things before the camera from fading, or lets them fade again.
---@param ForceDitherOff boolean true stops it
smtvv.player_camera["Immediate Temp Toggle Dither State"] = function(ForceDitherOff) end

---Lets things before the camera fade again by the usual rule.
function smtvv.player_camera.ReapplyDitherState() end

---Turns the camera behind the player, as after a scene.
---@param UseDelay boolean true lets it follow softly
function smtvv.player_camera.ResetPlayerCameraRotation(UseDelay) end

---Lets the camera catch up with the player at once instead of softly.
---@return boolean Success
function smtvv.player_camera.SendDiscardPlayerSpringArmLagRequest() end

---Moves the view softly to something else, along a curve.
---@param PlayerController string
---@param NewViewTarget string what is looked at from now on
---@param BlendTime number the seconds
---@param BlendCurve string the curve
---@param bForceOverwrite boolean true ends a move that still runs
smtvv.player_camera["Set View Target with Blend Curve"] = function(PlayerController, NewViewTarget, BlendTime, BlendCurve, bForceOverwrite) end

---Moves the view softly to something else, on the shortest turn.
---@param PlayerController string
---@param NewViewTarget string what is looked at from now on
---@param BlendTime number the seconds
---@param BlendFunc EViewTargetBlendFunction the way it speeds up and slows down
---@param BlendExp number how strongly
---@param bLockOutgoing boolean true keeps the old view still meanwhile
---@param bForceOverwrite boolean true ends a move that still runs
smtvv.player_camera["Set View Target with Blend Quartanion"] = function(PlayerController, NewViewTarget, BlendTime, BlendFunc, BlendExp, bLockOutgoing, bForceOverwrite) end

---Turns the camera.
---@param UseDelay boolean true lets it follow softly
---@param NewRotation table the direction
function smtvv.player_camera.SetPlayerCameraRotation(UseDelay, NewRotation) end

---Works out the camera's place again within this frame.
function smtvv.player_camera.TryForceUpdatePlayerCameraCache() end
