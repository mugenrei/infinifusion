---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Window, monitors and frame rate
---@class smtvv.platform_misc
---@field CurrentPlatformIsSwitch GameFunction
---@field CurrentPlatformIsWindows GameFunction
---@field GetCurrentMonitorIndex GameFunction
---@field GetCurrentResolution GameFunction
---@field GetCurrentWindowState GameFunction
---@field GetGameVersionString GameFunction
---@field GetLowSpecDefaultResolusion GameFunction
---@field GetMainMonitorIndex GameFunction
---@field GetMaxFPS GameFunction
---@field GetMaxFpsList GameFunction
---@field GetMonitorNativeResolution GameFunction
---@field GetMonitorResolution GameFunction
---@field GetMonitorSupportedResolutions GameFunction
---@field GetNumMonitors GameFunction
---@field GetVSyncEnabled GameFunction
---@field GetWindowMode GameFunction
---@field IsBootOnLowSpecPC GameFunction
---@field IsSupportedFullscreen GameFunction
---@field IsWorkInProgress GameFunction
---@field RestoreWindowState GameFunction
---@field RunBenchmark GameFunction
---@field SetMaxFps GameFunction
---@field SetPresenceForLocalPlayer GameFunction
---@field SetVSyncEnable GameFunction
---@field SetWindowSettings GameFunction
smtvv.platform_misc = {}

---Always gives false in the retail game.
---@return boolean
function smtvv.platform_misc.CurrentPlatformIsSwitch() end

---Always gives true in the retail game.
---@return boolean
function smtvv.platform_misc.CurrentPlatformIsWindows() end

---Tells which monitor the game is on, from 0.
---@return integer
function smtvv.platform_misc.GetCurrentMonitorIndex() end

---Tells the size of the picture.
---@return table
function smtvv.platform_misc.GetCurrentResolution() end

---Gives the window's monitor, place, size and mode together.
---@return table
function smtvv.platform_misc.GetCurrentWindowState() end

---Tells the game's version as Steam's settings have it: "1.0.0.0", whatever the update.
---@return string
function smtvv.platform_misc.GetGameVersionString() end

---Tells the size the game takes on a weak computer.
---@return table
function smtvv.platform_misc.GetLowSpecDefaultResolusion() end

---Tells which monitor is the main one, from 0.
---@return integer
function smtvv.platform_misc.GetMainMonitorIndex() end

---Tells how many pictures a second the game makes at most; 0 for no limit.
---@return integer
function smtvv.platform_misc.GetMaxFPS() end

---Lists the limits the options menu offers: 30, 60, 90, 120, 144 and none.
---@return integer[]
function smtvv.platform_misc.GetMaxFpsList() end

---Tells the size a monitor is made for.
---@param MonitorIndex integer which monitor, from 0
---@return table
function smtvv.platform_misc.GetMonitorNativeResolution(MonitorIndex) end

---Tells the size a monitor is set to.
---@param MonitorIndex integer which monitor, from 0
---@return table
function smtvv.platform_misc.GetMonitorResolution(MonitorIndex) end

---Lists the sizes a monitor can show.
---@param MonitorIndex integer which monitor, from 0
---@return table[] OutResolutions
function smtvv.platform_misc.GetMonitorSupportedResolutions(MonitorIndex) end

---Tells how many monitors there are.
---@return integer
function smtvv.platform_misc.GetNumMonitors() end

---Tells whether the pictures wait for the monitor.
---@return boolean
function smtvv.platform_misc.GetVSyncEnabled() end

---Tells whether the game runs in a window, borderless or fullscreen.
---@return EWindowsWindowMode
function smtvv.platform_misc.GetWindowMode() end

---Tells whether the game took this computer for a weak one when it started.
---@return boolean
function smtvv.platform_misc.IsBootOnLowSpecPC() end

---Tells whether fullscreen works on a monitor.
---@param MonitorIndex integer which monitor, from 0
---@return boolean
function smtvv.platform_misc.IsSupportedFullscreen(MonitorIndex) end

---Always gives false in the retail game.
---@return boolean
function smtvv.platform_misc.IsWorkInProgress() end

---Puts the window back as `GetCurrentWindowState` gave it.
---@param InState table monitor, place, size and mode
function smtvv.platform_misc.RestoreWindowState(InState) end

---Measures how fast the computer is, as at the first start.
function smtvv.platform_misc.RunBenchmark() end

---Sets how many pictures a second the game makes at most.
---@param NewMaxFPS integer how many; 0 for no limit
function smtvv.platform_misc.SetMaxFps(NewMaxFPS) end

---Sets the line friends see. It does nothing on a PC.
---@param StatusStr string the line
function smtvv.platform_misc.SetPresenceForLocalPlayer(StatusStr) end

---Sets whether the pictures wait for the monitor.
---@param bEnable boolean true for waiting
function smtvv.platform_misc.SetVSyncEnable(bEnable) end

---Sets the window's monitor, mode and size.
---@param MonitorIndex integer which monitor, from 0
---@param InMode EWindowsWindowMode window, borderless or fullscreen
---@param InResolution table the size
function smtvv.platform_misc.SetWindowSettings(MonitorIndex, InMode, InResolution) end
