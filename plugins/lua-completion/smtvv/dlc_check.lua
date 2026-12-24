---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Add-ons and what the game does with them
---@class smtvv.dlc_check
---@field BPL_DlcAnnouncer_GetDelegateCheckActor GameFunction
---@field BPL_DlcAnnouncer_IsActiveAnnounceTask GameFunction
---@field BPL_DlcAnnouncer_StartTask_DlcReflectAndAnnounce GameFunction
---@field BPL_DlcAnnouncer_StartTask_OnlyAnnounce GameFunction
---@field BPL_DlcAnnouncer_StartTask_OnlyDlcReflect GameFunction
---@field GetDlcCheck GameFunction
---@field UpdateDlcEventFlag GameFunction
smtvv.dlc_check = {}

---Gives the object that tells when this is over.
---@return string OutActor
function smtvv.dlc_check.BPL_DlcAnnouncer_GetDelegateCheckActor() end

---Tells whether the player is being told right now.
---@return boolean IsActiveTask
function smtvv.dlc_check.BPL_DlcAnnouncer_IsActiveAnnounceTask() end

---Looks for add-ons again and tells the player what is new or gone.
---@param IsBoot boolean true while the game starts
function smtvv.dlc_check.BPL_DlcAnnouncer_StartTask_DlcReflectAndAnnounce(IsBoot) end

---Tells the player what is new or gone.
function smtvv.dlc_check.BPL_DlcAnnouncer_StartTask_OnlyAnnounce() end

---Looks for add-ons again and tells the player nothing.
---@param IsBoot boolean true while the game starts
function smtvv.dlc_check.BPL_DlcAnnouncer_StartTask_OnlyDlcReflect(IsBoot) end

---Gives the game's table of add-ons, a `DlcTableData`.
---@return string output
function smtvv.dlc_check.GetDlcCheck() end

---Sets the event flag of every add-on by whether it is there.
function smtvv.dlc_check.UpdateDlcEventFlag() end
