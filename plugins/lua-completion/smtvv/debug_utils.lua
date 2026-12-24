---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---The makers' tools
---@class smtvv.debug_utils
---@field ClipboardCopy GameFunction
---@field ClipboardPaste GameFunction
---@field DebugFirstInit GameFunction
---@field DisableProjectDebugCamera GameFunction
---@field eDebugFlag_FromString GameFunction
---@field EnableProjectDebugCamera GameFunction
---@field GetCollisionProfileNames GameFunction
---@field ProjectConsoleCommand GameFunction
---@field ProjectDebugCameraGet GameFunction
---@field ProjectDebugCameraGetTransform GameFunction
---@field ProjectDebugCameraIsEnabled GameFunction
---@field ProjectDebugCameraSetDisplay GameFunction
---@field ProjectDebugFlagGet GameFunction
---@field ProjectDebugFlagSet GameFunction
---@field ProjectDebugFlagToggle GameFunction
---@field ProjectDebugGetLevelStatus GameFunction
---@field ProjectDebugToggleLevelLoad GameFunction
---@field ProjectDebugToggleVolumetricLightmap GameFunction
---@field SaveStatsInfo GameFunction
---@field ScreenCapture GameFunction
---@field Screenshot GameFunction
smtvv.debug_utils = {}

---A help for the makers; it does nothing in the retail game.
---@param Str string
function smtvv.debug_utils.ClipboardCopy(Str) end

---A help for the makers; it does nothing in the retail game.
---@return string Dest
function smtvv.debug_utils.ClipboardPaste() end

---Always gives false in the retail game.
---@return boolean
function smtvv.debug_utils.DebugFirstInit() end

---A help for the makers; it does nothing in the retail game.
function smtvv.debug_utils.DisableProjectDebugCamera() end

---Always gives 0 in the retail game.
---@param enumString string
---@return eDebugFlag
function smtvv.debug_utils.eDebugFlag_FromString(enumString) end

---A help for the makers; it does nothing in the retail game.
---@param Location table
---@param Rotation table
---@param Transform table
function smtvv.debug_utils.EnableProjectDebugCamera(Location, Rotation, Transform) end

---Lists the names of the ways things can touch, such as "Ragdoll" and "InvisibleWall".
---@return string[] CollisionProfileNames
function smtvv.debug_utils.GetCollisionProfileNames() end

---Runs a command of Unreal's console.
---@param ConsoleCommand string the command, such as "viewmode lit"
function smtvv.debug_utils.ProjectConsoleCommand(ConsoleCommand) end

---Always gives 0 in the retail game.
---@return string
function smtvv.debug_utils.ProjectDebugCameraGet() end

---Gives the place of the makers' camera, which does not move in the retail game.
---@return table
function smtvv.debug_utils.ProjectDebugCameraGetTransform() end

---Always gives false in the retail game.
---@return boolean
function smtvv.debug_utils.ProjectDebugCameraIsEnabled() end

---A help for the makers; it does nothing in the retail game.
---@param bEnabled boolean
function smtvv.debug_utils.ProjectDebugCameraSetDisplay(bEnabled) end

---Always gives false in the retail game.
---@param debugFlag eDebugFlag
---@return boolean
function smtvv.debug_utils.ProjectDebugFlagGet(debugFlag) end

---Always gives false in the retail game.
---@param debugFlag eDebugFlag
---@param Value boolean
---@return boolean
function smtvv.debug_utils.ProjectDebugFlagSet(debugFlag, Value) end

---Always gives false in the retail game.
---@param debugFlag eDebugFlag
---@return boolean
function smtvv.debug_utils.ProjectDebugFlagToggle(debugFlag) end

---Tells how far a level is loaded. The makers' menu asked it.
---@param DebugMenuPath string the level's line in the makers' menu
---@return table
function smtvv.debug_utils.ProjectDebugGetLevelStatus(DebugMenuPath) end

---Loads a level or lets it go. The makers' menu used it.
---@param DebugMenuPath string the level's line in the makers' menu
---@return table
function smtvv.debug_utils.ProjectDebugToggleLevelLoad(DebugMenuPath) end

---Turns a level's stored light in the air on or off. The makers' menu used it.
---@param DebugMenuPath string the level's line in the makers' menu
---@return table
function smtvv.debug_utils.ProjectDebugToggleVolumetricLightmap(DebugMenuPath) end

---A help for the makers; it does nothing in the retail game.
---@param DirectoryPath string
---@param StatsGroupName string
function smtvv.debug_utils.SaveStatsInfo(DirectoryPath, StatsGroupName) end

---Always gives false in the retail game.
---@param ScreenWidth integer
---@param ScreenHeight integer
---@param Filename string
---@param bAddDateTime boolean
---@param bNotFileCompress boolean
---@return boolean
function smtvv.debug_utils.ScreenCapture(ScreenWidth, ScreenHeight, Filename, bAddDateTime, bNotFileCompress) end

---A help for the makers; it does nothing in the retail game.
---@param DirectoryPath string
---@param Filename string
---@param bAddDateTimeToFileName boolean
---@param bShowUI boolean
function smtvv.debug_utils.Screenshot(DirectoryPath, Filename, bAddDateTimeToFileName, bShowUI) end
