---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Loading of levels
---@class smtvv.project_level
---@field EProjectStreamingStatusToString GameFunction
---@field ProjectGetSubLevelStatusArray GameFunction
---@field ProjectHideAllSubLevels GameFunction
---@field ProjectLevelFlushLevelStreaming GameFunction
---@field ProjectLevelIsReady GameFunction
---@field ProjectLevelStatusPrint GameFunction
---@field ProjectLevelUseBridgeLevelForSameLevelChange GameFunction
---@field ProjectLevelWaitLightMapStream GameFunction
---@field ProjectPrintLightmapInfo GameFunction
---@field ProjectPropagateLightingScenarioChange GameFunction
---@field ProjectSetSubLevelStatus GameFunction
smtvv.project_level = {}

---Gives the name of how far a level is loaded.
---@param status EProjectStreamingStatus how far
---@return string
function smtvv.project_level.EProjectStreamingStatusToString(status) end

---Lists the smaller levels of the map and how far each is loaded.
---@return table[]
function smtvv.project_level.ProjectGetSubLevelStatusArray() end

---Hides all smaller levels.
---@param isForceUpdate boolean true at once
function smtvv.project_level.ProjectHideAllSubLevels(isForceUpdate) end

---Loads everything that is wanted, and lets the game stand still until it is there.
---@param isVisibilityOnly boolean true only shows and hides what is loaded
function smtvv.project_level.ProjectLevelFlushLevelStreaming(isVisibilityOnly) end

---Tells whether all levels the map wants are there.
---@param UpdateIfNotReady boolean true goes on loading if not
---@return boolean
function smtvv.project_level.ProjectLevelIsReady(UpdateIfNotReady) end

---A help for the makers; it does nothing in the retail game.
function smtvv.project_level.ProjectLevelStatusPrint() end

---Always gives false in the retail game.
---@param PrevMapId integer
---@param PrevAreaId integer
---@param nextMapId integer
---@param nextAreaId integer
---@return boolean
function smtvv.project_level.ProjectLevelUseBridgeLevelForSameLevelChange(PrevMapId, PrevAreaId, nextMapId, nextAreaId) end

---A help for the makers; it does nothing in the retail game.
function smtvv.project_level.ProjectLevelWaitLightMapStream() end

---Writes what the stored light needs into the makers' log.
function smtvv.project_level.ProjectPrintLightmapInfo() end

---Puts the light of the level that counts now onto everything, as after a battle's place was loaded.
function smtvv.project_level.ProjectPropagateLightingScenarioChange() end

---Loads, shows or hides smaller levels as a list says.
---@param SubLevelStatusArray table[] the list, in the form `ProjectGetSubLevelStatusArray` gives it
---@param isForceUpdate boolean true at once
function smtvv.project_level.ProjectSetSubLevelStatus(SubLevelStatusArray, isForceUpdate) end
