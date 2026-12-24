---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Activity cards
---@class smtvv.activity
---@field ActivityAvailabilityChange GameFunction
---@field ActivityEnd GameFunction
---@field ActivityResume GameFunction
---@field ActivityStart GameFunction
---@field ActivityTerminate GameFunction
---@field ConvertActivityId GameFunction
---@field FinishActivity GameFunction
---@field GetActivityCardType GameFunction
---@field GetProgressActivityID GameFunction
---@field InstallActivity GameFunction
---@field IsActivityRequest GameFunction
---@field LoadActivity GameFunction
---@field MakeCompletedTasksList GameFunction
---@field ResetActivities GameFunction
---@field ResetActivityAvailability GameFunction
---@field ResetActivityRequest GameFunction
---@field SetActivityFromId GameFunction
---@field SetActivityFromMapEvent GameFunction
---@field StartActivity GameFunction
smtvv.activity = {}

---A help for the makers; it does nothing in the retail game.
---@param ActivityId string
---@param Enable boolean
function smtvv.activity.ActivityAvailabilityChange(ActivityId, Enable) end

---Ends an activity by its name. It does nothing on a PC.
---@param ActivityId string the name
function smtvv.activity.ActivityEnd(ActivityId) end

---A help for the makers; it does nothing in the retail game.
---@param ActivityId string
---@param inProgressTask string
---@param inCompletedTasks string[]
function smtvv.activity.ActivityResume(ActivityId, inProgressTask, inCompletedTasks) end

---Starts an activity by its name. It does nothing on a PC.
---@param ActivityId string the name
function smtvv.activity.ActivityStart(ActivityId) end

---A help for the makers; it does nothing in the retail game.
function smtvv.activity.ActivityTerminate() end

---Gives the platform's name of an activity, such as "Act001".
---@param _actType EActivityType the activity
---@param _actTask EActivityTaskID its part
---@return string
function smtvv.activity.ConvertActivityId(_actType, _actTask) end

---A help for the makers; it does nothing in the retail game.
---@param _activityType EActivityType
function smtvv.activity.FinishActivity(_activityType) end

---Always gives 0 in the retail game.
---@return EActivityType
function smtvv.activity.GetActivityCardType() end

---Always gives 32 in the retail game.
---@return EActivityTaskID
function smtvv.activity.GetProgressActivityID() end

---Reads the table of activities when the game starts.
---@param _table string the table
function smtvv.activity.InstallActivity(_table) end

---Always gives false in the retail game.
---@return boolean
function smtvv.activity.IsActivityRequest() end

---A help for the makers; it does nothing in the retail game.
---@param _actType EActivityType
---@param _actTask EActivityTaskID
function smtvv.activity.LoadActivity(_actType, _actTask) end

---Lists the names of an activity's parts up to one.
---@param _actType EActivityType the activity
---@param _actTask EActivityTaskID the part
---@return string[]
function smtvv.activity.MakeCompletedTasksList(_actType, _actTask) end

---A help for the makers; it does nothing in the retail game.
function smtvv.activity.ResetActivities() end

---A help for the makers; it does nothing in the retail game.
---@param _activityType EActivityType
function smtvv.activity.ResetActivityAvailability(_activityType) end

---A help for the makers; it does nothing in the retail game.
function smtvv.activity.ResetActivityRequest() end

---A help for the makers; it does nothing in the retail game.
---@param _activity EActivityType
---@param _task EActivityTaskID
function smtvv.activity.SetActivityFromId(_activity, _task) end

---Sets the activity that belongs to an event of the story. It does nothing on a PC.
---@param _mapEventID integer the story event's number
function smtvv.activity.SetActivityFromMapEvent(_mapEventID) end

---A help for the makers; it does nothing in the retail game.
---@param _activityType EActivityType
function smtvv.activity.StartActivity(_activityType) end
