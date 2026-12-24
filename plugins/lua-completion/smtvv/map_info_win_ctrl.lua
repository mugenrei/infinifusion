---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Messages on the map
---@class smtvv.map_info_win_ctrl
---@field CancelMissionMapInfo GameFunction
---@field ClearMapInfo GameFunction
---@field NextMapMiitsuWindow GameFunction
---@field OpenMapInfo GameFunction
---@field OpenMapInfo_AndMakkaWindow GameFunction
---@field OpenMapInfo_RemoveSameInfo GameFunction
---@field OpenMapItemEraseInfo GameFunction
---@field OpenMapItemGetInfo GameFunction
---@field OpenMapItemGetInfo_Mission GameFunction
---@field OpenMapItemNotGetInfo GameFunction
---@field OpenMapMakkaWindow GameFunction
---@field OpenMapMiitsuWindow GameFunction
---@field OpenMapMiitsuWindow_ManualNext GameFunction
---@field OpenWaitingMapInfo GameFunction
---@field SetLock_MapInfo_MapMakkaWin GameFunction
smtvv.map_info_win_ctrl = {}

---Takes the lines of a quest away.
---@param MissionID integer the quest's number, as in [the list](https://mugenrei.com/infinifusion/#/ids/missions)
function smtvv.map_info_win_ctrl.CancelMissionMapInfo(MissionID) end

---Takes a line away.
---@param Label string the message's label
function smtvv.map_info_win_ctrl.ClearMapInfo(Label) end

---Lets the waiting counter of Glory go up.
function smtvv.map_info_win_ctrl.NextMapMiitsuWindow() end

---Shows a line.
---@param Label string the message's label in `SystemMess`, such as "SYS_MESS_MIMAN_FOUND_INFO"
---@param TagParam integer[] the numbers that go into the message
---@param OpenSE string the sound, or `nil`
---@return integer[] TagParam
function smtvv.map_info_win_ctrl.OpenMapInfo(Label, TagParam, OpenSE) end

---Shows the line about found Macca and the counter going up. It only shows it.
---@param PrevMakka integer the Macca before
---@param AddMakka integer what is added
function smtvv.map_info_win_ctrl.OpenMapInfo_AndMakkaWindow(PrevMakka, AddMakka) end

---Shows a line, and takes away one with the same number that is still there.
---@param Label string the message's label in `SystemMess`, such as "SYS_MESS_START_ESTOMA"
---@param TagParam integer[] the numbers that go into the message
---@param OpenSE string the sound, or `nil`
---@param RemoveID integer the line's number, from the one who shows it
---@return integer[] TagParam
function smtvv.map_info_win_ctrl.OpenMapInfo_RemoveSameInfo(Label, TagParam, OpenSE, RemoveID) end

---Shows that an item is gone.
---@param ItemID integer the item's number
---@param Num integer how many
function smtvv.map_info_win_ctrl.OpenMapItemEraseInfo(ItemID, Num) end

---Shows that the player got an item. It only shows it: the item comes from [`item_data`](https://mugenrei.com/infinifusion/#/game/item_data).
---@param ItemID integer the item's number
---@param Num integer how many
function smtvv.map_info_win_ctrl.OpenMapItemGetInfo(ItemID, Num) end

---Shows that the player got an item of a quest.
---@param ItemID integer the item's number
---@param Num integer how many
---@param MissionID integer the quest's number, as in [the list](https://mugenrei.com/infinifusion/#/ids/missions)
function smtvv.map_info_win_ctrl.OpenMapItemGetInfo_Mission(ItemID, Num, MissionID) end

---Shows that the player cannot carry more of an item.
---@param ItemID integer the item's number
---@param Num integer how many
function smtvv.map_info_win_ctrl.OpenMapItemNotGetInfo(ItemID, Num) end

---Shows the counter of Macca going up. It only shows it.
---@param PrevMakka integer the Macca before
---@param AddMakka integer what is added
function smtvv.map_info_win_ctrl.OpenMapMakkaWindow(PrevMakka, AddMakka) end

---Shows the counter of Glory going up. It only shows it.
---@param PrevMiitsu integer the Glory before
---@param AddMiitsu integer what is added
function smtvv.map_info_win_ctrl.OpenMapMiitsuWindow(PrevMiitsu, AddMiitsu) end

---Shows the counter of Glory and waits before it goes up.
---@param PrevMiitsu integer the Glory before
---@param AddMiitsu integer what is added
function smtvv.map_info_win_ctrl.OpenMapMiitsuWindow_ManualNext(PrevMiitsu, AddMiitsu) end

---Shows the lines that had to wait, such as during a scene.
function smtvv.map_info_win_ctrl.OpenWaitingMapInfo() end

---Holds back the lines and counters, as during a scene.
---@param Lock boolean true holds them back
---@param ReturnAreaName boolean true shows the place's name again afterwards
function smtvv.map_info_win_ctrl.SetLock_MapInfo_MapMakkaWin(Lock, ReturnAreaName) end
