---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Unreal's `BlueprintPlatformLibrary`
---@class unreal.platform
---@field CancelLocalNotification GameFunction
---@field CancelLocalNotificationById GameFunction
---@field ClearAllLocalNotifications GameFunction
---@field GetDeviceOrientation GameFunction
---@field GetLaunchNotification GameFunction
---@field ScheduleLocalNotificationAtTime GameFunction
---@field ScheduleLocalNotificationBadgeAtTime GameFunction
---@field ScheduleLocalNotificationBadgeFromNow GameFunction
---@field ScheduleLocalNotificationFromNow GameFunction
unreal.platform = {}

---@param ActivationEvent string
function unreal.platform.CancelLocalNotification(ActivationEvent) end

---@param NotificationId integer
function unreal.platform.CancelLocalNotificationById(NotificationId) end

function unreal.platform.ClearAllLocalNotifications() end

---@return EScreenOrientation
function unreal.platform.GetDeviceOrientation() end

---@return boolean NotificationLaunchedApp
---@return string ActivationEvent
---@return integer FireDate
function unreal.platform.GetLaunchNotification() end

---@param FireDateTime table
---@param LocalTime boolean
---@param Title string
---@param Body string
---@param Action string
---@param ActivationEvent string
---@return integer
function unreal.platform.ScheduleLocalNotificationAtTime(FireDateTime, LocalTime, Title, Body, Action, ActivationEvent) end

---@param FireDateTime table
---@param LocalTime boolean
---@param ActivationEvent string
---@return integer
function unreal.platform.ScheduleLocalNotificationBadgeAtTime(FireDateTime, LocalTime, ActivationEvent) end

---@param inSecondsFromNow integer
---@param ActivationEvent string
function unreal.platform.ScheduleLocalNotificationBadgeFromNow(inSecondsFromNow, ActivationEvent) end

---@param inSecondsFromNow integer
---@param Title string
---@param Body string
---@param Action string
---@param ActivationEvent string
---@return integer
function unreal.platform.ScheduleLocalNotificationFromNow(inSecondsFromNow, Title, Body, Action, ActivationEvent) end
