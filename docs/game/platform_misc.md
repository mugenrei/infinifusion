# Window, monitors and frame rate

`smtvv.platform_misc`, the game's `ProjectPlatformMiscFunctionLibrary`.

The settings of a PC's window. The game's own options menu uses them in its code.

| Function | What it does |
| --- | --- |
| [`CurrentPlatformIsSwitch`](#currentplatformisswitch) | Always gives false in the retail game. |
| [`CurrentPlatformIsWindows`](#currentplatformiswindows) | Always gives true in the retail game. |
| [`GetCurrentMonitorIndex`](#getcurrentmonitorindex) | Tells which monitor the game is on, from 0. |
| [`GetCurrentResolution`](#getcurrentresolution) | Tells the size of the picture. |
| [`GetCurrentWindowState`](#getcurrentwindowstate) | Gives the window's monitor, place, size and mode together. |
| [`GetGameVersionString`](#getgameversionstring) | Tells the game's version as Steam's settings have it: "1.0.0.0", whatever the update. |
| [`GetLowSpecDefaultResolusion`](#getlowspecdefaultresolusion) | Tells the size the game takes on a weak computer. |
| [`GetMainMonitorIndex`](#getmainmonitorindex) | Tells which monitor is the main one, from 0. |
| [`GetMaxFPS`](#getmaxfps) | Tells how many pictures a second the game makes at most; 0 for no limit. |
| [`GetMaxFpsList`](#getmaxfpslist) | Lists the limits the options menu offers: 30, 60, 90, 120, 144 and none. |
| [`GetMonitorNativeResolution`](#getmonitornativeresolution) | Tells the size a monitor is made for. |
| [`GetMonitorResolution`](#getmonitorresolution) | Tells the size a monitor is set to. |
| [`GetMonitorSupportedResolutions`](#getmonitorsupportedresolutions) | Lists the sizes a monitor can show. |
| [`GetNumMonitors`](#getnummonitors) | Tells how many monitors there are. |
| [`GetVSyncEnabled`](#getvsyncenabled) | Tells whether the pictures wait for the monitor. |
| [`GetWindowMode`](#getwindowmode) | Tells whether the game runs in a window, borderless or fullscreen. |
| [`IsBootOnLowSpecPC`](#isbootonlowspecpc) | Tells whether the game took this computer for a weak one when it started. |
| [`IsSupportedFullscreen`](#issupportedfullscreen) | Tells whether fullscreen works on a monitor. |
| [`IsWorkInProgress`](#isworkinprogress) | Always gives false in the retail game. |
| [`RestoreWindowState`](#restorewindowstate) | Puts the window back as `GetCurrentWindowState` gave it. |
| [`RunBenchmark`](#runbenchmark) | Measures how fast the computer is, as at the first start. |
| [`SetMaxFps`](#setmaxfps) | Sets how many pictures a second the game makes at most. |
| [`SetPresenceForLocalPlayer`](#setpresenceforlocalplayer) | Sets the line friends see. It does nothing on a PC. |
| [`SetVSyncEnable`](#setvsyncenable) | Sets whether the pictures wait for the monitor. |
| [`SetWindowSettings`](#setwindowsettings) | Sets the window's monitor, mode and size. |

### CurrentPlatformIsSwitch

Always gives false in the retail game.

```lua
smtvv.platform_misc.CurrentPlatformIsSwitch() -> boolean
```

**Gives** boolean

In the game: `CurrentPlatformIsSwitch()` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code.*

### CurrentPlatformIsWindows

Always gives true in the retail game.

```lua
smtvv.platform_misc.CurrentPlatformIsWindows() -> boolean
```

**Gives** boolean

In the game: `CurrentPlatformIsWindows()` gave `true` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_FreeCameraController`.

*Read in its code.*

### GetCurrentMonitorIndex

Tells which monitor the game is on, from 0.

```lua
smtvv.platform_misc.GetCurrentMonitorIndex() -> integer
```

**Gives** integer

In the game: `GetCurrentMonitorIndex()` gave `0` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetCurrentResolution

Tells the size of the picture.

```lua
smtvv.platform_misc.GetCurrentResolution() -> IntPoint
```

**Gives** [IntPoint](engine/values.md#intpoint)

```lua
local size = smtvv.platform_misc.GetCurrentResolution()
infinifusion.log(size.X, size.Y)
```

In the game: `GetCurrentResolution()` gave `{X = 3440, Y = 1440}` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetCurrentWindowState

Gives the window's monitor, place, size and mode together.

```lua
smtvv.platform_misc.GetCurrentWindowState() -> ProjectWindowState
```

**Gives** [ProjectWindowState](structs.md#projectwindowstate)

In the game: `GetCurrentWindowState()` gave `{MonitorIndex = 0, Position = {X = 0, Y = 0}, Resolution = {X = 3440, Y = 1440}, WindowMode = "Fullscreen", …` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetGameVersionString

Tells the game's version as Steam's settings have it: "1.0.0.0", whatever the update.

```lua
smtvv.platform_misc.GetGameVersionString() -> string
```

**Gives** string

In the game: `GetGameVersionString()` gave `"1.0.0.0"` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetLowSpecDefaultResolusion

Tells the size the game takes on a weak computer.

```lua
smtvv.platform_misc.GetLowSpecDefaultResolusion() -> IntPoint
```

**Gives** [IntPoint](engine/values.md#intpoint)

In the game: `GetLowSpecDefaultResolusion()` gave `{X = 1280, Y = 720}` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetMainMonitorIndex

Tells which monitor is the main one, from 0.

```lua
smtvv.platform_misc.GetMainMonitorIndex() -> integer
```

**Gives** integer

In the game: `GetMainMonitorIndex()` gave `0` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetMaxFPS

Tells how many pictures a second the game makes at most; 0 for no limit.

```lua
smtvv.platform_misc.GetMaxFPS() -> integer
```

**Gives** integer

In the game: `GetMaxFPS()` gave `60` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetMaxFpsList

Lists the limits the options menu offers: 30, 60, 90, 120, 144 and none.

```lua
smtvv.platform_misc.GetMaxFpsList() -> list of integer
```

**Gives** list of integer

In the game: `GetMaxFpsList()` gave `{30, 60, 90, 120, 144, 0}` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetMonitorNativeResolution

Tells the size a monitor is made for.

```lua
smtvv.platform_misc.GetMonitorNativeResolution(MonitorIndex: integer) -> IntPoint
```

| Takes | Type | |
| --- | --- | --- |
| `MonitorIndex` | integer | which monitor, from 0 |

**Gives** [IntPoint](engine/values.md#intpoint)

In the game: `GetMonitorNativeResolution(1)` gave `{X = 3440, Y = 1440}` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetMonitorResolution

Tells the size a monitor is set to.

```lua
smtvv.platform_misc.GetMonitorResolution(MonitorIndex: integer) -> IntPoint
```

| Takes | Type | |
| --- | --- | --- |
| `MonitorIndex` | integer | which monitor, from 0 |

**Gives** [IntPoint](engine/values.md#intpoint)

In the game: `GetMonitorResolution(1)` gave `{X = 0, Y = 0}` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetMonitorSupportedResolutions

Lists the sizes a monitor can show.

```lua
smtvv.platform_misc.GetMonitorSupportedResolutions(MonitorIndex: integer) -> OutResolutions: list of IntPoint
```

| Takes | Type | |
| --- | --- | --- |
| `MonitorIndex` | integer | which monitor, from 0 |

**Gives** `OutResolutions` (list of [IntPoint](engine/values.md#intpoint))

In the game: `GetMonitorSupportedResolutions(1)` gave `{{X = 3440, Y = 1440}}` on the map and in a battle

**Called by** no Blueprint of the game.

*Seen in the running game.*

### GetNumMonitors

Tells how many monitors there are.

```lua
smtvv.platform_misc.GetNumMonitors() -> integer
```

**Gives** integer

In the game: `GetNumMonitors()` gave `1` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetVSyncEnabled

Tells whether the pictures wait for the monitor.

```lua
smtvv.platform_misc.GetVSyncEnabled() -> boolean
```

**Gives** boolean

In the game: `GetVSyncEnabled()` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetWindowMode

Tells whether the game runs in a window, borderless or fullscreen.

```lua
smtvv.platform_misc.GetWindowMode() -> EWindowsWindowMode
```

**Gives** [EWindowsWindowMode](enums.md#ewindowswindowmode)

In the game: `GetWindowMode()` gave `"Fullscreen"` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### IsBootOnLowSpecPC

Tells whether the game took this computer for a weak one when it started.

```lua
smtvv.platform_misc.IsBootOnLowSpecPC() -> boolean
```

**Gives** boolean

In the game: `IsBootOnLowSpecPC()` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### IsSupportedFullscreen

Tells whether fullscreen works on a monitor.

```lua
smtvv.platform_misc.IsSupportedFullscreen(MonitorIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `MonitorIndex` | integer | which monitor, from 0 |

**Gives** boolean

In the game: `IsSupportedFullscreen(1)` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### IsWorkInProgress

Always gives false in the retail game.

```lua
smtvv.platform_misc.IsWorkInProgress() -> boolean
```

**Gives** boolean

In the game: `IsWorkInProgress()` gave `false` on the map and in a battle

**Called by** 6 functions of the game's Blueprints, in `BP_OptionCtrl_2`.

*Read in its code.*

### RestoreWindowState

Puts the window back as `GetCurrentWindowState` gave it.

```lua
smtvv.platform_misc.RestoreWindowState(InState: ProjectWindowState)
```

| Takes | Type | |
| --- | --- | --- |
| `InState` | [ProjectWindowState](structs.md#projectwindowstate) | monitor, place, size and mode |

**Called by** no Blueprint of the game.

*Read in its code.*

### RunBenchmark

Measures how fast the computer is, as at the first start.

```lua
smtvv.platform_misc.RunBenchmark()
```

> [!WARNING]
> The game stands still meanwhile.

**Called by** 1 function of the game's Blueprints, in `BP_PlatformDebug_Benchmark`.

*From the game's own Blueprints that use it.*

### SetMaxFps

Sets how many pictures a second the game makes at most.

```lua
smtvv.platform_misc.SetMaxFps(NewMaxFPS: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `NewMaxFPS` | integer | how many; 0 for no limit |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetPresenceForLocalPlayer

Sets the line friends see. It does nothing on a PC.

```lua
smtvv.platform_misc.SetPresenceForLocalPlayer(StatusStr: string)
```

| Takes | Type | |
| --- | --- | --- |
| `StatusStr` | string | the line |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetVSyncEnable

Sets whether the pictures wait for the monitor.

```lua
smtvv.platform_misc.SetVSyncEnable(bEnable: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `bEnable` | boolean | true for waiting |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetWindowSettings

Sets the window's monitor, mode and size.

```lua
smtvv.platform_misc.SetWindowSettings(MonitorIndex: integer, InMode: EWindowsWindowMode, InResolution: IntPoint)
```

| Takes | Type | |
| --- | --- | --- |
| `MonitorIndex` | integer | which monitor, from 0 |
| `InMode` | [EWindowsWindowMode](enums.md#ewindowswindowmode) | window, borderless or fullscreen |
| `InResolution` | [IntPoint](engine/values.md#intpoint) | the size |

**Called by** no Blueprint of the game.

*Read in its code.*
