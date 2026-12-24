---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---The map and what was found on it
---@class smtvv.map_data
---@field AddAogamiDebrisGetCounter GameFunction
---@field AddMapSymbolParamIndex GameFunction
---@field AddNaviDevilGimmickCheckCounter GameFunction
---@field AddRelicGetCounter GameFunction
---@field AddWaitingMapInfo GameFunction
---@field CheckAogamiDebrisFlag GameFunction
---@field CheckAogamiDebrisGetIcon GameFunction
---@field CheckCoasterOpenFlag GameFunction
---@field CheckCoasterOpenFlag_ByMinimapID GameFunction
---@field CheckMapSymbolDeadFlag GameFunction
---@field CheckMimanFlag GameFunction
---@field CheckMimanPositionFlag GameFunction
---@field CheckMimanPositionFlagAll GameFunction
---@field CheckNaviDevilGimmickExist GameFunction
---@field CheckNaviDevilGimmickUniqueSaveID GameFunction
---@field CheckRelicFlag GameFunction
---@field CheckRelicGetIcon GameFunction
---@field CheckRelicOnceFlag GameFunction
---@field CheckRyuketsuOpen GameFunction
---@field CheckShinseiFlag GameFunction
---@field ClearMapSymbolActors GameFunction
---@field ClearMapSymbolParamIndex GameFunction
---@field ClearTimeAttackEncountAreaKillFlag GameFunction
---@field ClearWaitingMapInfo GameFunction
---@field CurrentLevelIsCustom GameFunction
---@field GetAllMagatsukaState GameFunction
---@field GetAllTakaraBreakFlag GameFunction
---@field GetAllTakaraFlag GameFunction
---@field GetAogamiDebrisGetCounter GameFunction
---@field GetAogamiDebrisTimer GameFunction
---@field GetAreaID GameFunction
---@field GetBridgeNextAreaID GameFunction
---@field GetBridgeNextMapID GameFunction
---@field GetCoasterMinimapID_FromSaveID GameFunction
---@field GetCoasterSaveID_FromMinimapID GameFunction
---@field GetCurrentNaviDevil GameFunction
---@field GetCurrentNaviDevilID GameFunction
---@field GetDebugMenuPath_ChangeMimanNum GameFunction
---@field GetLastRyuketsuTableIndex GameFunction
---@field GetMagatsukaBrokenNum GameFunction
---@field GetMagatsukaState GameFunction
---@field GetMapData GameFunction
---@field GetMapID GameFunction
---@field GetMapSymbolActors GameFunction
---@field GetMapSymbolParamIndex GameFunction
---@field GetMapSymbolSpawners GameFunction
---@field GetMimanFoundNum GameFunction
---@field GetMimanFoundNum_FromMap GameFunction
---@field GetMinimapLandmark GameFunction
---@field GetMinimapMaskOpenFlag GameFunction
---@field GetNaviDevilEnum_FromDevilID GameFunction
---@field GetNaviDevilGimmickCheckCounter GameFunction
---@field GetNaviDevilID_FromEnum GameFunction
---@field GetNearbySymbolAfterBattle GameFunction
---@field GetNearbySymbolCounter GameFunction
---@field GetOtherCoasterMinimapID GameFunction
---@field GetRelicGetCounter GameFunction
---@field GetRelicSaveMax GameFunction
---@field GetRelicTimer GameFunction
---@field GetRyuketsuMinimapIconHideFlag GameFunction
---@field GetShinseiGetNum GameFunction
---@field GetTakaraBreakFlag GameFunction
---@field GetTakaraFlag GameFunction
---@field GetTakaraFlagMax GameFunction
---@field GetTimeAttackEncountAreaKillFlags GameFunction
---@field GetTimeAttackEncountAreaRandomSeed GameFunction
---@field GetTopCameraHeight GameFunction
---@field GetWaitingMapInfo GameFunction
---@field InitMapData GameFunction
---@field InitNaviDevilGimmickUniqueSaveID GameFunction
---@field RegisterMapSymbolActors GameFunction
---@field RegisterMapSymbolSpawner GameFunction
---@field RemoveWaitingMapInfo GameFunction
---@field ResetAogamiDebrisGetCounter GameFunction
---@field ResetMinimapLandmark GameFunction
---@field ResetNaviDevilGimmickCheckCounter GameFunction
---@field ResetRelicGetCounter GameFunction
---@field ResetRotatorCount GameFunction
---@field Ryuketsu_AutoOpenAndClose GameFunction
---@field SaveMapData_CPP GameFunction
---@field SetAllMapData GameFunction
---@field SetAogamiDebrisFlag GameFunction
---@field SetAogamiDebrisFlagAll GameFunction
---@field SetAogamiDebrisGetIcon GameFunction
---@field SetAogamiDebrisGetIconUpdate GameFunction
---@field SetAogamiDebrisTimer GameFunction
---@field SetAogamiDebrisTimerAllZero GameFunction
---@field SetAreaID GameFunction
---@field SetBridgeNextAreaID GameFunction
---@field SetBridgeNextMapID GameFunction
---@field SetCoasterOpenFlag GameFunction
---@field SetCoasterOpenFlagAll GameFunction
---@field SetCurrentLevelCustom GameFunction
---@field SetCurrentNaviDevil GameFunction
---@field SetLastRyuketsuTableIndex GameFunction
---@field SetMagatsukaState GameFunction
---@field SetMapID GameFunction
---@field SetMapSymbolDeadFlag GameFunction
---@field SetMapSymbolDeadFlagAll GameFunction
---@field SetMimanFlag GameFunction
---@field SetMimanFlagAll GameFunction
---@field SetMimanPositionFlag GameFunction
---@field SetMinimapLandmark GameFunction
---@field SetMinimapMaskOpenFlag GameFunction
---@field SetMinimapMaskOpenFlagAll GameFunction
---@field SetNaviDevilGimmickExist GameFunction
---@field SetNaviDevilGimmickExistAll GameFunction
---@field SetNaviDevilGimmickUniqueSaveID GameFunction
---@field SetNearbySymbolAfterBattle GameFunction
---@field SetNearbySymbolCounter GameFunction
---@field SetPlayerPosForSave GameFunction
---@field SetRelicFlag GameFunction
---@field SetRelicFlagAll GameFunction
---@field SetRelicGetIcon GameFunction
---@field SetRelicGetIconUpdate GameFunction
---@field SetRelicOnceFlag GameFunction
---@field SetRelicOnceFlagAll GameFunction
---@field SetRelicTableIndex GameFunction
---@field SetRelicTimer GameFunction
---@field SetRelicTimerAllZero GameFunction
---@field SetRyuketsuMinimapIconHideFlag GameFunction
---@field SetRyuketsuOpen GameFunction
---@field SetRyuketsuOpenAll GameFunction
---@field SetRyuketsuSaveAccess GameFunction
---@field SetShinseiFlag GameFunction
---@field SetShinseiFlagAll GameFunction
---@field SetTakaraBreakFlag GameFunction
---@field SetTakaraFlag GameFunction
---@field SetTimeAttackEncountAreaKillFlag GameFunction
---@field SetTimeAttackEncountAreaRandomSeed GameFunction
---@field SetTopCameraHeight GameFunction
---@field SetWaitingMapInfo GameFunction
---@field UnregisterMapSymbolActors GameFunction
---@field UnregisterMapSymbolSpawner GameFunction
---@field UpdateAogamiDebrisTimer GameFunction
---@field UpdateRelicTimer GameFunction
smtvv.map_data = {}

---Counts one more time the player used an Aogami husk.
function smtvv.map_data.AddAogamiDebrisGetCounter() end

---Remembers which row of the behaviour table a kind of demon uses on the map.
---@param DevilID integer the kind of demon, by its number
---@param Index integer the row
function smtvv.map_data.AddMapSymbolParamIndex(DevilID, Index) end

---Counts one more thing a demon navigator found.
function smtvv.map_data.AddNaviDevilGimmickCheckCounter() end

---Counts one more time the player took relics.
function smtvv.map_data.AddRelicGetCounter() end

---Adds a note to those that wait to be shown at the edge of the screen.
---@param Info table
function smtvv.map_data.AddWaitingMapInfo(Info) end

---Tells whether an Aogami husk is empty until its time is over.
---@param tableIndex integer the husk's number (`aogami_debris_data`)
---@return boolean
function smtvv.map_data.CheckAogamiDebrisFlag(tableIndex) end

---Tells whether the map marks an Aogami husk as used.
---@param tableIndex integer the husk's number (`aogami_debris_data`)
---@return boolean
function smtvv.map_data.CheckAogamiDebrisGetIcon(tableIndex) end

---Tells whether a rail is open at one of its ends.
---@param ID integer the rail's number in the save (`coaster_data`)
---@param startGimmick boolean true for its start, false for its end
---@return boolean
function smtvv.map_data.CheckCoasterOpenFlag(ID, startGimmick) end

---Tells whether a rail is open, by the number its end has on the minimap.
---@param minimapID integer the number the minimap's data has for it
---@return boolean
function smtvv.map_data.CheckCoasterOpenFlag_ByMinimapID(minimapID) end

---Tells whether a demon that stands on the map only once was defeated.
---@param ID integer the encounter's number in the save, from 1
---@return boolean
function smtvv.map_data.CheckMapSymbolDeadFlag(ID) end

---Tells whether a Miman was found.
---@param ID integer the Miman's number in the save (`miman_data`), up to 255
---@return boolean
function smtvv.map_data.CheckMimanFlag(ID) end

---Tells whether the map shows a group of Miman that somebody told the player about.
---@param category integer the group's number, 0 to 127
---@return boolean
function smtvv.map_data.CheckMimanPositionFlag(category) end

---Lists for each group of Miman whether the map shows them.
---@return boolean[]
function smtvv.map_data.CheckMimanPositionFlagAll() end

---Tells whether a place a demon navigator can find something at is there now.
---@param ID integer the place's number
---@return boolean
function smtvv.map_data.CheckNaviDevilGimmickExist(ID) end

---Tells whether something a demon navigator finds only once was found.
---@param SaveId integer the number the place has in the save
---@return boolean
function smtvv.map_data.CheckNaviDevilGimmickUniqueSaveID(SaveId) end

---Tells whether a relic place is empty until its time is over.
---@param ID integer the place's number in the save (`relic_data`), up to 1,023
---@return boolean
function smtvv.map_data.CheckRelicFlag(ID) end

---Tells whether the map marks a relic place as used.
---@param SaveId integer the number the place has in the save
---@return boolean
function smtvv.map_data.CheckRelicGetIcon(SaveId) end

---Tells whether a relic place was ever used.
---@param ID integer the place's number in the save
---@return boolean
function smtvv.map_data.CheckRelicOnceFlag(ID) end

---Tells whether a Leyline Fount is open to warp to.
---@param ID integer the Fount's number (`ryuketsu_data`)
---@return boolean
function smtvv.map_data.CheckRyuketsuOpen(ID) end

---Tells whether an Amalgam (shinsei) was used up.
---@param ID integer the place's number in the save (`shinsei_data`), up to 255
---@return boolean
function smtvv.map_data.CheckShinseiFlag(ID) end

---Empties the list of the demons on the map.
function smtvv.map_data.ClearMapSymbolActors() end

---Forgets the rows it remembered, so they are looked up again.
function smtvv.map_data.ClearMapSymbolParamIndex() end

---Forgets who was beaten in a timed battle.
function smtvv.map_data.ClearTimeAttackEncountAreaKillFlag() end

---Takes all notes that wait.
function smtvv.map_data.ClearWaitingMapInfo() end

---Tells whether the current level is not one of the game's own.
---@return boolean
function smtvv.map_data.CurrentLevelIsCustom() end

---Lists the state of every Abscess.
---@return E_MAGATSUKA_STATE[]
function smtvv.map_data.GetAllMagatsukaState() end

---Gives the marks of all broken chests: one number holds eight of them.
---@param ID integer not used
---@return integer[]
function smtvv.map_data.GetAllTakaraBreakFlag(ID) end

---Gives the marks of all opened chests: one number holds eight of them.
---@param ID integer not used
---@return integer[]
function smtvv.map_data.GetAllTakaraFlag(ID) end

---Tells how often the player used an Aogami husk.
---@return integer
function smtvv.map_data.GetAogamiDebrisGetCounter() end

---Tells how long an Aogami husk still needs until it can be used again.
---@param tableIndex integer the husk's number (`aogami_debris_data`)
---@return number
function smtvv.map_data.GetAogamiDebrisTimer(tableIndex) end

---Tells the area of the map the player is in.
---@return integer
function smtvv.map_data.GetAreaID() end

---Tells the area that follows after a level that only leads from one to the next.
---@return integer
function smtvv.map_data.GetBridgeNextAreaID() end

---Tells the map that follows after a level that only leads from one to the next; 0 when there is none.
---@return integer
function smtvv.map_data.GetBridgeNextMapID() end

---Tells the number a rail's end has on the minimap: twice the rail's, one more for its end.
---@param SaveId integer the number the place has in the save
---@param startGimmick boolean true for its start, false for its end
---@return integer
function smtvv.map_data.GetCoasterMinimapID_FromSaveID(SaveId, startGimmick) end

---Tells the rail's number behind the number its end has on the minimap.
---@param minimapID integer the number the minimap's data has for it
---@return integer
function smtvv.map_data.GetCoasterSaveID_FromMinimapID(minimapID) end

---Tells which demon is the player's demon navigator now.
---@return E_NAVI_DEVIL
function smtvv.map_data.GetCurrentNaviDevil() end

---Tells which kind of demon guides the player on the map now, or 0.
---@return integer
function smtvv.map_data.GetCurrentNaviDevilID() end

---Gives the name of a line in the makers' debug menu.
---@return string
function smtvv.map_data.GetDebugMenuPath_ChangeMimanNum() end

---Tells the Leyline Fount the player used last, where a Traport leads.
---@return integer
function smtvv.map_data.GetLastRyuketsuTableIndex() end

---Counts the Abscesses that were destroyed, without 81 to 83.
---@return integer
function smtvv.map_data.GetMagatsukaBrokenNum() end

---Tells whether an Abscess still stands (`ACT`) or was destroyed (`STOP`).
---@param ID integer the Abscess's number
---@return E_MAGATSUKA_STATE
function smtvv.map_data.GetMagatsukaState(ID) end

---Gives everything the save remembers of the maps, as one table.
---@return table
function smtvv.map_data.GetMapData() end

---Tells the map the player is on, such as 60 or 61.
---@return integer
function smtvv.map_data.GetMapID() end

---Lists the demons that walk on the map around the player.
---@return string[]
function smtvv.map_data.GetMapSymbolActors() end

---Tells which row of the behaviour table a kind of demon uses on the map, or -1 while it was not looked up.
---@param DevilID integer the kind of demon, by its number
---@return integer
function smtvv.map_data.GetMapSymbolParamIndex(DevilID) end

---Lists the places on the map that let demons appear.
---@return string[]
function smtvv.map_data.GetMapSymbolSpawners() end

---Counts the Miman that were found.
---@return integer
function smtvv.map_data.GetMimanFoundNum() end

---Counts the Miman that were found on a map.
---@param mapId integer the map's number, such as 60 (Minato) or 61
---@return integer
function smtvv.map_data.GetMimanFoundNum_FromMap(mapId) end

---Gives the marker the player set on the map: its map, area and place.
---@return table
function smtvv.map_data.GetMinimapLandmark() end

---Tells whether a covered part of the minimap was uncovered.
---@param minimapMaskID integer the number of the covered part, 0 to 511
---@return boolean
function smtvv.map_data.GetMinimapMaskOpenFlag(minimapMaskID) end

---Tells the demon navigator's name of a kind of demon, or `"E_NAVI_DEVIL_NONE"`.
---@param DevilID integer the kind of demon, by its number
---@return E_NAVI_DEVIL
function smtvv.map_data.GetNaviDevilEnum_FromDevilID(DevilID) end

---Tells how often a demon navigator found something.
---@return integer
function smtvv.map_data.GetNaviDevilGimmickCheckCounter() end

---Tells the kind of demon behind a demon navigator's name.
---@param naviDevil E_NAVI_DEVIL
---@return integer
function smtvv.map_data.GetNaviDevilID_FromEnum(naviDevil) end

---Tells whether a battle with a demon that appeared next to the player just ended.
---@param pGameInst string the game instance
---@return boolean
function smtvv.map_data.GetNearbySymbolAfterBattle(pGameInst) end

---Tells how long the player has been waiting for a demon to appear next to them.
---@param pGameInst string the game instance
---@return number
function smtvv.map_data.GetNearbySymbolCounter(pGameInst) end

---Tells the minimap number of a rail's other end.
---@param minimapID integer the number the minimap's data has for it
---@return integer
function smtvv.map_data.GetOtherCoasterMinimapID(minimapID) end

---Tells how often the player took relics.
---@return integer
function smtvv.map_data.GetRelicGetCounter() end

---Tells how many relic places there is room for in the save: 1,024.
---@return integer
function smtvv.map_data.GetRelicSaveMax() end

---Tells how long a relic place still needs until it is full again.
---@param ID integer the place's number in the save
---@return number
function smtvv.map_data.GetRelicTimer(ID) end

---Tells whether the warp window hides the other icons of the map.
---@return boolean
function smtvv.map_data.GetRyuketsuMinimapIconHideFlag() end

---Counts the Amalgams that were used up.
---@return integer
function smtvv.map_data.GetShinseiGetNum() end

---Tells whether a chest was broken open.
---@param ID integer the chest's number in the save
---@return boolean
function smtvv.map_data.GetTakaraBreakFlag(ID) end

---Tells whether a chest was opened.
---@param ID integer the chest's number in the save (`takara_data.GetTakaraDataId`), up to 1,023
---@return boolean
function smtvv.map_data.GetTakaraFlag(ID) end

---Tells how many chests there is room for in the save: 1,024.
---@return integer
function smtvv.map_data.GetTakaraFlagMax() end

---Lists which demons of an area were beaten in the running timed battle.
---@param SaveId integer the number the place has in the save
---@return boolean[]
function smtvv.map_data.GetTimeAttackEncountAreaKillFlags(SaveId) end

---Tells the number an area draws its demons with during a timed battle, so that they stay the same.
---@param SaveId integer the number the place has in the save
---@return integer
function smtvv.map_data.GetTimeAttackEncountAreaRandomSeed(SaveId) end

---Tells how high the camera of the "look from above" view is.
---@return number
function smtvv.map_data.GetTopCameraHeight() end

---Lists the notes that wait to be shown at the edge of the screen on the map.
---@return table[]
function smtvv.map_data.GetWaitingMapInfo() end

---Sets everything the save remembers of the maps to the start of a new game. The game does it as it starts.
function smtvv.map_data.InitMapData() end

---Forgets everything a demon navigator finds only once.
function smtvv.map_data.InitNaviDevilGimmickUniqueSaveID() end

---Adds a demon to the list of those on the map. Every one does it as it appears.
---@param pActor string
function smtvv.map_data.RegisterMapSymbolActors(pActor) end

---Adds a place to the list of those that let demons appear.
---@param pActor string
function smtvv.map_data.RegisterMapSymbolSpawner(pActor) end

---Takes a note from those that wait.
---@param Index integer its place in the list, from 0
---@return boolean
function smtvv.map_data.RemoveWaitingMapInfo(Index) end

---Sets the count of Aogami husks used to 0.
function smtvv.map_data.ResetAogamiDebrisGetCounter() end

---Takes the player's marker from the map.
function smtvv.map_data.ResetMinimapLandmark() end

---Sets the count of things a demon navigator found to 0.
function smtvv.map_data.ResetNaviDevilGimmickCheckCounter() end

---Sets the count of relics taken to 0.
function smtvv.map_data.ResetRelicGetCounter() end

---Turns the rotating rooms of the temple back. A Traport does it.
function smtvv.map_data.ResetRotatorCount() end

---Opens and closes the Leyline Founts that a flag of the story opens or closes.
function smtvv.map_data.Ryuketsu_AutoOpenAndClose() end

---Puts the player's position into the data that is about to be saved.
function smtvv.map_data.SaveMapData_CPP() end

---Replaces everything the save remembers of the maps.
---@param Data table a whole table as `GetMapData` gives it
function smtvv.map_data.SetAllMapData(Data) end

---Notes whether an Aogami husk is empty.
---@param tableIndex integer the husk's number (`aogami_debris_data`)
---@param flag boolean true for empty
function smtvv.map_data.SetAogamiDebrisFlag(tableIndex, flag) end

---Notes for all Aogami husks whether they are empty.
---@param flag boolean true for empty
function smtvv.map_data.SetAogamiDebrisFlagAll(flag) end

---Sets whether the map marks an Aogami husk as used.
---@param tableIndex integer the husk's number (`aogami_debris_data`)
---@param flag boolean true marks it
function smtvv.map_data.SetAogamiDebrisGetIcon(tableIndex, flag) end

---Notes that an Aogami husk's mark on the map has to be drawn again.
---@param tableIndex integer the husk's number (`aogami_debris_data`)
---@param flag boolean true for drawn again
function smtvv.map_data.SetAogamiDebrisGetIconUpdate(tableIndex, flag) end

---Sets how long an Aogami husk still needs until it can be used again.
---@param tableIndex integer the husk's number (`aogami_debris_data`)
---@param Timer number the seconds until it is there again
function smtvv.map_data.SetAogamiDebrisTimer(tableIndex, Timer) end

---Lets every Aogami husk be used again at once.
function smtvv.map_data.SetAogamiDebrisTimerAllZero() end

---Notes which area of the map the player is in.
---@param area_id integer the area's number
function smtvv.map_data.SetAreaID(area_id) end

---Notes the area that follows after a level that only leads from one to the next.
---@param area_id integer the area's number
function smtvv.map_data.SetBridgeNextAreaID(area_id) end

---Notes the map that follows after a level that only leads from one to the next.
---@param map_id integer the map's number
function smtvv.map_data.SetBridgeNextMapID(map_id) end

---Opens or closes a rail at one of its ends.
---@param ID integer the rail's number in the save (`coaster_data`)
---@param startGimmick boolean true for its start, false for its end
---@param flag boolean true opens it
function smtvv.map_data.SetCoasterOpenFlag(ID, startGimmick, flag) end

---Opens or closes every rail.
---@param flag boolean true opens them
function smtvv.map_data.SetCoasterOpenFlagAll(flag) end

---Notes that the current level is not one of the game's own.
---@param Enable boolean
function smtvv.map_data.SetCurrentLevelCustom(Enable) end

---Notes which demon guides the player on the map.
---@param naviDevil E_NAVI_DEVIL
function smtvv.map_data.SetCurrentNaviDevil(naviDevil) end

---Notes the Leyline Fount the player used last, where a Traport leads.
---@param tableIndex integer the Fount's number (`ryuketsu_data`)
function smtvv.map_data.SetLastRyuketsuTableIndex(tableIndex) end

---Notes whether an Abscess still stands or was destroyed.
---@param ID integer the Abscess's number
---@param State E_MAGATSUKA_STATE
function smtvv.map_data.SetMagatsukaState(ID, State) end

---Notes which map the player is on.
---@param map_id integer the map's number
function smtvv.map_data.SetMapID(map_id) end

---Notes whether a demon that stands on the map only once was defeated. False brings it back.
---@param ID integer the encounter's number in the save, from 1
---@param sw boolean true for defeated
function smtvv.map_data.SetMapSymbolDeadFlag(ID, sw) end

---Notes for all demons that stand on the map only once whether they were defeated.
---@param sw boolean true for defeated
function smtvv.map_data.SetMapSymbolDeadFlagAll(sw) end

---Notes whether a Miman was found.
---@param ID integer the Miman's number in the save
---@param flag boolean true for found
function smtvv.map_data.SetMimanFlag(ID, flag) end

---Notes for every Miman whether it was found.
---@param flag boolean true for found
function smtvv.map_data.SetMimanFlagAll(flag) end

---Shows or hides a group of Miman on the map.
---@param category integer the group's number, 0 to 127
---@param Open boolean true shows them
function smtvv.map_data.SetMimanPositionFlag(category, Open) end

---Sets the player's marker on the map.
---@param mapId integer the map's number, such as 60 (Minato) or 61
---@param AreaId integer the area's number on that map, from 0
---@param LocationX number the place on the map, sideways
---@param LocationY number the place on the map, up and down
function smtvv.map_data.SetMinimapLandmark(mapId, AreaId, LocationX, LocationY) end

---Uncovers or covers a part of the minimap.
---@param minimapMaskID integer the number of the covered part, 0 to 511
---@param flag boolean true uncovers it
---@return boolean
function smtvv.map_data.SetMinimapMaskOpenFlag(minimapMaskID, flag) end

---Uncovers or covers the whole minimap.
---@param flag boolean true uncovers it
function smtvv.map_data.SetMinimapMaskOpenFlagAll(flag) end

---Sets whether a place a demon navigator can find something at is there.
---@param ID integer the place's number
---@param exist boolean true for there
function smtvv.map_data.SetNaviDevilGimmickExist(ID, exist) end

---Sets for all places a demon navigator can find something at whether they are there.
---@param exist boolean true for there
function smtvv.map_data.SetNaviDevilGimmickExistAll(exist) end

---Notes whether something a demon navigator finds only once was found.
---@param SaveId integer the number the place has in the save
---@param flag boolean true for found
function smtvv.map_data.SetNaviDevilGimmickUniqueSaveID(SaveId, flag) end

---Notes whether a battle with a demon that appeared next to the player just ended.
---@param pGameInst string the game instance
---@param flag boolean
function smtvv.map_data.SetNearbySymbolAfterBattle(pGameInst, flag) end

---Sets how long the player has been waiting for a demon to appear next to them.
---@param pGameInst string the game instance
---@param counter number the seconds
function smtvv.map_data.SetNearbySymbolCounter(pGameInst, counter) end

---Notes the position the player has when the save is loaded.
---@param PlayerPos table
function smtvv.map_data.SetPlayerPosForSave(PlayerPos) end

---Notes whether a relic place is empty.
---@param ID integer the place's number in the save
---@param flag boolean true for empty
function smtvv.map_data.SetRelicFlag(ID, flag) end

---Notes for all relic places whether they are empty.
---@param flag boolean true for empty
function smtvv.map_data.SetRelicFlagAll(flag) end

---Sets whether the map marks a relic place as used.
---@param SaveId integer the number the place has in the save
---@param flag boolean true marks it
function smtvv.map_data.SetRelicGetIcon(SaveId, flag) end

---Notes that a relic place's mark on the map has to be drawn again.
---@param SaveId integer the number the place has in the save
---@param flag boolean true for drawn again
function smtvv.map_data.SetRelicGetIconUpdate(SaveId, flag) end

---Notes whether a relic place was ever used.
---@param ID integer the place's number in the save
---@param flag boolean true for used
function smtvv.map_data.SetRelicOnceFlag(ID, flag) end

---Notes for all relic places whether they were ever used.
---@param flag boolean true for used
function smtvv.map_data.SetRelicOnceFlagAll(flag) end

---Notes which row of the relic table a place in the save belongs to.
---@param SaveId integer the number the place has in the save
---@param mapId integer the map's number, such as 60 (Minato) or 61
---@param Index integer the place's number on that map
function smtvv.map_data.SetRelicTableIndex(SaveId, mapId, Index) end

---Sets how long a relic place still needs until it is full again.
---@param ID integer the place's number in the save
---@param Timer number the seconds until it is there again
function smtvv.map_data.SetRelicTimer(ID, Timer) end

---Lets every relic place be full again at once.
function smtvv.map_data.SetRelicTimerAllZero() end

---Hides or shows the other icons of the map in the warp window.
---@param IsHide boolean true hides them
function smtvv.map_data.SetRyuketsuMinimapIconHideFlag(IsHide) end

---Opens or closes a Leyline Fount for warping.
---@param ID integer the Fount's number (`ryuketsu_data`)
---@param Open boolean true opens it
function smtvv.map_data.SetRyuketsuOpen(ID, Open) end

---Opens or closes every Leyline Fount.
---@param Open boolean true opens them
function smtvv.map_data.SetRyuketsuOpenAll(Open) end

---Notes that the player saves at a Leyline Fount, and where they stand.
---@param access boolean true while they do
---@param warpPos table
function smtvv.map_data.SetRyuketsuSaveAccess(access, warpPos) end

---Notes whether an Amalgam was used up.
---@param ID integer the place's number in the save
---@param flag boolean true for used
function smtvv.map_data.SetShinseiFlag(ID, flag) end

---Notes for all Amalgams whether they were used up.
---@param flag boolean true for used
function smtvv.map_data.SetShinseiFlagAll(flag) end

---Notes whether a chest was broken open.
---@param ID integer the chest's number in the save
---@param flag boolean true for broken
function smtvv.map_data.SetTakaraBreakFlag(ID, flag) end

---Notes whether a chest was opened. False makes it give its things again.
---@param ID integer the chest's number in the save
---@param flag boolean true for opened
function smtvv.map_data.SetTakaraFlag(ID, flag) end

---Notes that a demon of an area was beaten in the running timed battle.
---@param SaveId integer the number the place has in the save
---@param Index integer the demon's place in the area, 0 to 31
---@param kill boolean true for beaten
function smtvv.map_data.SetTimeAttackEncountAreaKillFlag(SaveId, Index, kill) end

---Sets the number an area draws its demons with during a timed battle.
---@param SaveId integer the number the place has in the save
---@param Seed integer any number
function smtvv.map_data.SetTimeAttackEncountAreaRandomSeed(SaveId, Seed) end

---Sets how high the camera of the "look from above" view is.
---@param Height number the height in Unreal units (centimetres); 14,000 at first
function smtvv.map_data.SetTopCameraHeight(Height) end

---Replaces the notes that wait to be shown at the edge of the screen.
---@param Info table[]
function smtvv.map_data.SetWaitingMapInfo(Info) end

---Takes a demon from the list of those on the map.
---@param pActor string
function smtvv.map_data.UnregisterMapSymbolActors(pActor) end

---Takes a place from the list of those that let demons appear.
---@param pActor string
function smtvv.map_data.UnregisterMapSymbolSpawner(pActor) end

---Lets time pass for the Aogami husks. The game does it every frame.
---@param deltaSec number how many seconds
---@param bMapPause boolean true while the map stands still
function smtvv.map_data.UpdateAogamiDebrisTimer(deltaSec, bMapPause) end

---Lets time pass for the relic places. The game does it every frame.
---@param deltaSec number how many seconds
---@param bMapPause boolean true while the map stands still
function smtvv.map_data.UpdateRelicTimer(deltaSec, bMapPause) end
