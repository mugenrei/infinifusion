---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Quests
---@class smtvv.mission_data
---@field AddMissionGeneralCount GameFunction
---@field AddMissionHuntCount GameFunction
---@field ChangeMissionNewIcon GameFunction
---@field CheckMissionComplete GameFunction
---@field CheckMissionCompleteCond GameFunction
---@field CheckMissionEntry GameFunction
---@field CheckMissionEntryCond GameFunction
---@field CheckMissionNewIcon GameFunction
---@field CheckTimeAttackReportable GameFunction
---@field CheckViewMissionCompleteInfo GameFunction
---@field CompleteMission GameFunction
---@field EntryMission GameFunction
---@field FinishTimeAttackMission_CPP GameFunction
---@field GetCenterOfVisibleTargetIcons GameFunction
---@field GetCreationModeExp GameFunction
---@field GetIconLocationForReport GameFunction
---@field GetMissionClientName GameFunction
---@field GetMissionClientNameMsg GameFunction
---@field GetMissionData GameFunction
---@field GetMissionDataMax GameFunction
---@field GetMissionExplainMsg GameFunction
---@field GetMissionExplainText GameFunction
---@field GetMissionGeneralCount GameFunction
---@field GetMissionHelpMessage GameFunction
---@field GetMissionHuntCount GameFunction
---@field GetMissionIdMax GameFunction
---@field GetMissionInfoTagMessage GameFunction
---@field GetMissionMajorTypeText GameFunction
---@field GetMissionNakamaDevilId GameFunction
---@field GetMissionName GameFunction
---@field GetMissionNameMsg GameFunction
---@field GetMissionRewardMsg GameFunction
---@field GetMissionState GameFunction
---@field GetMissionTargetIcon GameFunction
---@field GetMissionTargetIconAll GameFunction
---@field GetMissionTypeText GameFunction
---@field GetMissionVisibleTargetIconNum GameFunction
---@field GetTimeAttackEnemyGroupList GameFunction
---@field GetTimeAttackEnemyList GameFunction
---@field GetTimeAttackState GameFunction
---@field InitMissionData GameFunction
---@field IsInOtherTimeAttack GameFunction
---@field IsInTimeAttack GameFunction
---@field IsLogUpdated GameFunction
---@field IsRyuketsuWarpLockedByMission GameFunction
---@field MakeReportableList GameFunction
---@field MakeTimeAttackInfoList GameFunction
---@field MakeUpdateInfoList GameFunction
---@field OnMovedToOtherMapInTimeAttack GameFunction
---@field RegisterRadarToTargetIconAll GameFunction
---@field RemoveRadarFromTargetIconAll GameFunction
---@field SetIsLogUpdated GameFunction
---@field SetMissionCompleteInfo GameFunction
---@field SetMissionGeneralCount GameFunction
---@field ShowMissionTargetIcon GameFunction
---@field ShowMissionTargetIconAll GameFunction
---@field StartTimeAttackMission_CPP GameFunction
---@field TimeAttackMissionUpdateMoonAge GameFunction
---@field TimeAttackReachedGoal GameFunction
---@field UpdateCompleteFlags GameFunction
smtvv.mission_data = {}

---Adds to one of a quest's counters.
---@param MissionId integer the quest's number, as in [the list](https://mugenrei.com/infinifusion/#/ids/missions)
---@param countIndex integer which condition, 0 to 3
---@param Add integer how many; negative takes away
function smtvv.mission_data.AddMissionGeneralCount(MissionId, countIndex, Add) end

---Counts beaten demons for every running quest that asks for that kind.
---@param DevilID integer the kind of demon, by its number
---@param Add integer how many
function smtvv.mission_data.AddMissionHuntCount(DevilID, Add) end

---Gives a quest its "new" sign or takes it away.
---@param MissionId integer the quest's number, as in [the list](https://mugenrei.com/infinifusion/#/ids/missions)
---@param isView boolean true for seen, so without the sign
function smtvv.mission_data.ChangeMissionNewIcon(MissionId, isView) end

---Tells whether the player finished a quest.
---@param MissionId integer the quest's number, as in [the list](https://mugenrei.com/infinifusion/#/ids/missions)
---@return boolean
function smtvv.mission_data.CheckMissionComplete(MissionId) end

---Tells whether everything a quest asks for is done, so that it can be reported.
---@param MissionId integer the quest's number, as in [the list](https://mugenrei.com/infinifusion/#/ids/missions)
---@param checkEntryComplete boolean true also asks that the player has it and did not finish it, as the game does
---@return boolean
function smtvv.mission_data.CheckMissionCompleteCond(MissionId, checkEntryComplete) end

---Tells whether the player has a quest right now: taken on and not finished.
---@param MissionId integer the quest's number, as in [the list](https://mugenrei.com/infinifusion/#/ids/missions)
---@return boolean
function smtvv.mission_data.CheckMissionEntry(MissionId) end

---Tells whether a quest can be taken on: what has to happen first has happened.
---@param MissionId integer the quest's number, as in [the list](https://mugenrei.com/infinifusion/#/ids/missions)
---@return boolean
function smtvv.mission_data.CheckMissionEntryCond(MissionId) end

---Tells whether a quest has a "new" sign.
---@param MissionId integer the quest's number, as in [the list](https://mugenrei.com/infinifusion/#/ids/missions)
---@return boolean
function smtvv.mission_data.CheckMissionNewIcon(MissionId) end

---Tells whether a timed quest is over and can be reported.
---@param MissionId integer the quest's number, as in [the list](https://mugenrei.com/infinifusion/#/ids/missions)
---@return boolean
---@return boolean outSuccess
function smtvv.mission_data.CheckTimeAttackReportable(MissionId) end

---Tells whether "can be reported" still has to be shown for a quest.
---@param MissionId integer the quest's number, as in [the list](https://mugenrei.com/infinifusion/#/ids/missions)
---@return boolean
function smtvv.mission_data.CheckViewMissionCompleteInfo(MissionId) end

---Marks a quest as finished and sets the flags it sets at its end.
---@param MissionId integer the quest's number, as in [the list](https://mugenrei.com/infinifusion/#/ids/missions)
function smtvv.mission_data.CompleteMission(MissionId) end

---Lets the player take on a quest, with its message and its marks on the map.
---@param MissionId integer the quest's number, as in [the list](https://mugenrei.com/infinifusion/#/ids/missions)
function smtvv.mission_data.EntryMission(MissionId) end

---Ends a timed quest's time and forgets its count.
---@param MissionId integer the quest's number, as in [the list](https://mugenrei.com/infinifusion/#/ids/missions)
function smtvv.mission_data.FinishTimeAttackMission_CPP(MissionId) end

---Tells the middle between a quest's marks, and how far to zoom to see them all.
---@param MissionId integer the quest's number, as in [the list](https://mugenrei.com/infinifusion/#/ids/missions)
---@param isMessageWindow boolean true leaves room for the message window
---@return integer OutNum
---@return integer OutMapId
---@return integer OutAreaId
---@return table OutLocation
---@return number outZoom
function smtvv.mission_data.GetCenterOfVisibleTargetIcons(MissionId, isMessageWindow) end

---Tells the experience a quest gives. In a Godborn game it follows a table of its own.
---@param MissionId integer the quest's number, as in [the list](https://mugenrei.com/infinifusion/#/ids/missions)
---@return integer
function smtvv.mission_data.GetCreationModeExp(MissionId) end

---Tells where on the map a quest is reported.
---@param MissionId integer the quest's number, as in [the list](https://mugenrei.com/infinifusion/#/ids/missions)
---@return boolean
---@return integer OutMapId
---@return integer OutAreaId
---@return table OutLocation
---@return number outZoom
function smtvv.mission_data.GetIconLocationForReport(MissionId) end

---Gives the name of who asks for a quest in the player's language.
---@param MissionId integer the quest's number, as in [the list](https://mugenrei.com/infinifusion/#/ids/missions)
---@return string
function smtvv.mission_data.GetMissionClientName(MissionId) end

---Gives the name of who asks for a quest as a message.
---@param MissionId integer the quest's number, as in [the list](https://mugenrei.com/infinifusion/#/ids/missions)
---@return table
function smtvv.mission_data.GetMissionClientNameMsg(MissionId) end

---Gives everything about a quest: its flags, conditions, rewards, experience, marks on the map.
---@param ID integer the quest's number, as in [the list](https://mugenrei.com/infinifusion/#/ids/missions)
---@return table
function smtvv.mission_data.GetMissionData(ID) end

---Tells how many quests the game's table has: 224.
---@return integer
function smtvv.mission_data.GetMissionDataMax() end

---Gives a quest's description as a message.
---@param MissionId integer the quest's number, as in [the list](https://mugenrei.com/infinifusion/#/ids/missions)
---@return table
function smtvv.mission_data.GetMissionExplainMsg(MissionId) end

---Gives a quest's description in the player's language.
---@param MissionId integer the quest's number, as in [the list](https://mugenrei.com/infinifusion/#/ids/missions)
---@return string
function smtvv.mission_data.GetMissionExplainText(MissionId) end

---Tells one of a quest's counters: how many of something were found or done.
---@param MissionId integer the quest's number, as in [the list](https://mugenrei.com/infinifusion/#/ids/missions)
---@param countIndex integer which condition, 0 to 3
---@return integer
function smtvv.mission_data.GetMissionGeneralCount(MissionId, countIndex) end

---Gives the line that tells what to do next in a quest, with the texts to put into it.
---@param MissionId integer the quest's number, as in [the list](https://mugenrei.com/infinifusion/#/ids/missions)
---@return table
---@return string outPlaceText1
---@return string outPlaceText2
---@return string outPlaceText3
function smtvv.mission_data.GetMissionHelpMessage(MissionId) end

---Tells how many of a kind of demon were beaten for a quest.
---@param MissionId integer the quest's number, as in [the list](https://mugenrei.com/infinifusion/#/ids/missions)
---@param DevilID integer the kind of demon, by its number
---@return integer
function smtvv.mission_data.GetMissionHuntCount(MissionId, DevilID) end

---Tells how many quests there is room for in the save: 256.
---@return integer
function smtvv.mission_data.GetMissionIdMax() end

---Gives one of a quest's texts as a message.
---@param MissionId integer the quest's number, as in [the list](https://mugenrei.com/infinifusion/#/ids/missions)
---@param infoText E_MISSION_INFO_TEXT which text: name, client, reward, description, help
---@return table
function smtvv.mission_data.GetMissionInfoTagMessage(MissionId, infoText) end

---Gives the makers' word for main and side quests, in Japanese.
---@param Type E_MISSION_MAJOR_TYPE
---@return string
function smtvv.mission_data.GetMissionMajorTypeText(Type) end

---Tells the kind of demon a quest wants to be shown, or -1.
---@param MissionId integer the quest's number, as in [the list](https://mugenrei.com/infinifusion/#/ids/missions)
---@return integer
function smtvv.mission_data.GetMissionNakamaDevilId(MissionId) end

---Gives a quest's name in the player's language.
---@param MissionId integer the quest's number, as in [the list](https://mugenrei.com/infinifusion/#/ids/missions)
---@return string
function smtvv.mission_data.GetMissionName(MissionId) end

---Gives a quest's name as a message, the form the game's windows take.
---@param MissionId integer the quest's number, as in [the list](https://mugenrei.com/infinifusion/#/ids/missions)
---@return table
function smtvv.mission_data.GetMissionNameMsg(MissionId) end

---Gives a quest's reward as a message, with the numbers of what is in it.
---@param MissionId integer the quest's number, as in [the list](https://mugenrei.com/infinifusion/#/ids/missions)
---@return table
---@return integer outTag1
---@return integer outTag2
function smtvv.mission_data.GetMissionRewardMsg(MissionId) end

---Tells where a quest stands: not open yet, can be taken on, running, can be reported or finished.
---@param MissionId integer the quest's number, as in [the list](https://mugenrei.com/infinifusion/#/ids/missions)
---@return E_MISSION_STATE
function smtvv.mission_data.GetMissionState(MissionId) end

---Gives one of a quest's marks on the map: its map, area and which object.
---@param MissionId integer the quest's number, as in [the list](https://mugenrei.com/infinifusion/#/ids/missions)
---@param iconIndex integer which mark, from 0
---@return table
function smtvv.mission_data.GetMissionTargetIcon(MissionId, iconIndex) end

---Lists a quest's marks on the map.
---@param MissionId integer the quest's number, as in [the list](https://mugenrei.com/infinifusion/#/ids/missions)
---@return table[]
function smtvv.mission_data.GetMissionTargetIconAll(MissionId) end

---Gives the makers' word for a type of quest, in Japanese.
---@param Type E_MISSION_TYPE
---@return string
function smtvv.mission_data.GetMissionTypeText(Type) end

---Counts a quest's marks that the map shows now.
---@param MissionId integer the quest's number, as in [the list](https://mugenrei.com/infinifusion/#/ids/missions)
---@return integer
function smtvv.mission_data.GetMissionVisibleTargetIconNum(MissionId) end

---Lists the races the running timed quests ask for.
---@return E_GROUP_ID[]
function smtvv.mission_data.GetTimeAttackEnemyGroupList() end

---Lists the kinds of demon the running timed quests ask for.
---@return integer[]
function smtvv.mission_data.GetTimeAttackEnemyList() end

---Tells where a timed quest stands: no time running, running, over, reached.
---@param MissionId integer the quest's number, as in [the list](https://mugenrei.com/infinifusion/#/ids/missions)
---@return E_TIME_ATTACK_MISSION_STATE
function smtvv.mission_data.GetTimeAttackState(MissionId) end

---The game calls it as it starts, but it does nothing in the retail game.
function smtvv.mission_data.InitMissionData() end

---Tells whether another timed quest's time is running.
---@param myMissionId integer the quest that asks, or -1
---@return boolean
---@return integer outOtherMissionId
function smtvv.mission_data.IsInOtherTimeAttack(myMissionId) end

---Tells whether a timed quest's time is running.
---@param MissionId integer the quest's number, as in [the list](https://mugenrei.com/infinifusion/#/ids/missions)
---@return boolean
function smtvv.mission_data.IsInTimeAttack(MissionId) end

---Tells whether a quest's text in the log is marked as changed.
---@param MissionId integer the quest's number, as in [the list](https://mugenrei.com/infinifusion/#/ids/missions)
---@return boolean
function smtvv.mission_data.IsLogUpdated(MissionId) end

---Tells whether a running quest forbids to warp from a Leyline Fount.
---@return boolean
function smtvv.mission_data.IsRyuketsuWarpLockedByMission() end

---Lists the quests that can be reported and for which that still has to be shown.
---@return integer[]
function smtvv.mission_data.MakeReportableList() end

---Lists the running timed quests with what is left to do and the time.
---@return table[]
function smtvv.mission_data.MakeTimeAttackInfoList() end

---Lists what is new in the quests and still has to be shown.
---@return table[]
function smtvv.mission_data.MakeUpdateInfoList() end

---Ends a timed quest because the player left its map.
---@param MissionId integer the quest's number, as in [the list](https://mugenrei.com/infinifusion/#/ids/missions)
function smtvv.mission_data.OnMovedToOtherMapInTimeAttack(MissionId) end

---Lets a quest's marks on the map send out rings, as when it is chosen in the log.
---@param MissionId integer the quest's number, as in [the list](https://mugenrei.com/infinifusion/#/ids/missions)
function smtvv.mission_data.RegisterRadarToTargetIconAll(MissionId) end

---Ends the rings around a quest's marks on the map.
---@param MissionId integer the quest's number, as in [the list](https://mugenrei.com/infinifusion/#/ids/missions)
function smtvv.mission_data.RemoveRadarFromTargetIconAll(MissionId) end

---Marks a quest's text in the log as changed, or takes the mark away.
---@param MissionId integer the quest's number, as in [the list](https://mugenrei.com/infinifusion/#/ids/missions)
---@param IsLogUpdated boolean true marks it
function smtvv.mission_data.SetIsLogUpdated(MissionId, IsLogUpdated) end

---Notes that "can be reported" was shown for a quest.
---@param MissionId integer the quest's number, as in [the list](https://mugenrei.com/infinifusion/#/ids/missions)
function smtvv.mission_data.SetMissionCompleteInfo(MissionId) end

---Sets one of a quest's counters.
---@param MissionId integer the quest's number, as in [the list](https://mugenrei.com/infinifusion/#/ids/missions)
---@param countIndex integer which condition, 0 to 3
---@param Value integer
function smtvv.mission_data.SetMissionGeneralCount(MissionId, countIndex, Value) end

---Shows one of a quest's marks on the map.
---@param MissionId integer the quest's number, as in [the list](https://mugenrei.com/infinifusion/#/ids/missions)
---@param iconIndex integer which mark, from 0
function smtvv.mission_data.ShowMissionTargetIcon(MissionId, iconIndex) end

---Shows all of a quest's marks on the map.
---@param MissionId integer the quest's number, as in [the list](https://mugenrei.com/infinifusion/#/ids/missions)
function smtvv.mission_data.ShowMissionTargetIconAll(MissionId) end

---Starts a timed quest's time.
---@param MissionId integer the quest's number, as in [the list](https://mugenrei.com/infinifusion/#/ids/missions)
function smtvv.mission_data.StartTimeAttackMission_CPP(MissionId) end

---Lets time pass for the timed quests: the moon's age is their clock.
---@param Add integer by how many ages the moon changed
---@return boolean
function smtvv.mission_data.TimeAttackMissionUpdateMoonAge(Add) end

---Notes that a timed quest's goal was reached.
---@param MissionId integer the quest's number, as in [the list](https://mugenrei.com/infinifusion/#/ids/missions)
function smtvv.mission_data.TimeAttackReachedGoal(MissionId) end

---Sets the flag of each of a quest's conditions that is done.
---@param MissionId integer the quest's number, as in [the list](https://mugenrei.com/infinifusion/#/ids/missions)
function smtvv.mission_data.UpdateCompleteFlags(MissionId) end
