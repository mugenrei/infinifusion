---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---The story's events
---@class smtvv.map_event_data
---@field GetMapEventData GameFunction
---@field GetMapEventDataFromMapEventId GameFunction
---@field GetMapEventDataNum GameFunction
---@field GetMapEventIdFromIndex GameFunction
---@field GetMapEventNext GameFunction
---@field IsMapEventActivateFlags GameFunction
---@field IsMapEventActivateFlagsFromData GameFunction
---@field SetMapEventAfterFlag GameFunction
---@field SetMapEventEndFlag GameFunction
---@field SetMapEventStartFlags GameFunction
smtvv.map_event_data = {}

---Gives an event's data by its row.
---@param ID integer the row, 0 to 700
---@return table
function smtvv.map_event_data.GetMapEventData(ID) end

---Gives an event's data by its number.
---@param _mapEventID integer the story event's number
---@return table
function smtvv.map_event_data.GetMapEventDataFromMapEventId(_mapEventID) end

---Tells how many events there are: 701.
---@return integer
function smtvv.map_event_data.GetMapEventDataNum() end

---Tells the number of the event in a row.
---@param _mapEventID integer the row, 0 to 700
---@return integer
function smtvv.map_event_data.GetMapEventIdFromIndex(_mapEventID) end

---Tells the event that follows on one, and the map, area and place where it is.
---@param _nowMapEventId integer the story event's number
---@return integer nextMapId
---@return integer nextAreaId
---@return integer nextWarpPoint
---@return integer _nextMapEventId
function smtvv.map_event_data.GetMapEventNext(_nowMapEventId) end

---Tells whether an event can happen now: the event flags it needs are set and those it must not find are not.
---@param _mapEventID integer the story event's number
---@return boolean
function smtvv.map_event_data.IsMapEventActivateFlags(_mapEventID) end

---Tells whether an event can happen now, by its data.
---@param MapEventData table the event's data
---@return boolean
function smtvv.map_event_data.IsMapEventActivateFlagsFromData(MapEventData) end

---Sets the flag of what comes after an event.
---@param _mapEventID integer the story event's number
---@param Value boolean true for set
function smtvv.map_event_data.SetMapEventAfterFlag(_mapEventID, Value) end

---Sets that an event is over.
---@param _mapEventID integer the story event's number
---@param Value boolean true for over
function smtvv.map_event_data.SetMapEventEndFlag(_mapEventID, Value) end

---Sets the event flags an event needs, so that it can happen.
---@param _mapEventID integer the story event's number
---@param Value boolean true for set
function smtvv.map_event_data.SetMapEventStartFlags(_mapEventID, Value) end
