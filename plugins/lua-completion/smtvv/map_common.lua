---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Changing the map
---@class smtvv.map_common
---@field GetPersistentName_Common GameFunction
---@field LoadMapData GameFunction
---@field MapChange GameFunction
---@field MapEffectSupport GameFunction
---@field MapFlagCh GameFunction
---@field MapOpen GameFunction
---@field SaveMapData GameFunction
---@field SetDevelopmentAreaID GameFunction
---@field SetPlayer GameFunction
---@field SetPlayerDef GameFunction
---@field SetPlayerDefPos GameFunction
---@field SetPlayerEvent GameFunction
---@field SpawnSymbol_EncID GameFunction
---@field SpawnSymbol_Event GameFunction
---@field SymbolLookPlayer GameFunction
smtvv.map_common = {}

---Tells the name of a map's main level, or "None".
---@param MapID integer the map's number, such as 60 (Minato) or 61
---@return string PersistentName
function smtvv.map_common.GetPersistentName_Common(MapID) end

---Writes a text on the screen. A help for the makers.
function smtvv.map_common.LoadMapData() end

---Moves the player to a place on any map, with the game's loading screen.
---@param map_id integer the map's number, such as 60 (Minato) or 61
---@param area_id integer the area's number on that map, from 0
---@param m_WarpPoint integer the place's number on that map
---@param FromEvent_ integer the number of the story event it comes from, or 0
---@param OtherMapReturn_ integer 0 in most of the game's calls
function smtvv.map_common.MapChange(map_id, area_id, m_WarpPoint, FromEvent_, OtherMapReturn_) end

---Gives an effect the light and colours of the place, as for the dust under the feet.
---@param ターゲット string
function smtvv.map_common.MapEffectSupport(ターゲット) end

---Tells whether the story is between two flags: the first is set and the second is not.
---@param StFlag string the first flag's name
---@param EnFlag string the second flag's name
---@return boolean OK
function smtvv.map_common.MapFlagCh(StFlag, EnFlag) end

---Opens a map's level without what `MapChange` does around it.
---@param map_id integer the map's number
---@param area_id integer not used by the game's calls: 0
function smtvv.map_common.MapOpen(map_id, area_id) end

---Writes the player's place into a text on the screen. A help for the makers.
function smtvv.map_common.SaveMapData() end

---Tells the game which area a map opened by itself is. The makers' levels use it.
---@param AreaID integer the area's number on that map, from 0
function smtvv.map_common.SetDevelopmentAreaID(AreaID) end

---Gives the player's keys to a figure on the map.
---@param InPawn string the figure
function smtvv.map_common.SetPlayer(InPawn) end

---Gives the player's keys to a figure on the map, as at the start.
---@param InPawn string the figure
function smtvv.map_common.SetPlayerDef(InPawn) end

---Puts the player where the map starts.
---@param FirstPos string a place that counts instead, or `nil`
function smtvv.map_common.SetPlayerDefPos(FirstPos) end

---Gives the player's keys to a figure while the story is between two flags.
---@param StFlag string the first flag's name
---@param EnFlag string the second flag's name
---@param InPawn string the figure
function smtvv.map_common.SetPlayerEvent(StFlag, EnFlag, InPawn) end

---Works out the demon that stands for a battle: which one, its figure, its size.
---@param in_encount_id integer the battle's number
---@return integer[] EnemyIdList
---@return integer Encount_Id
---@return string ClassAssetID
---@return integer SymbolID
function smtvv.map_common.SpawnSymbol_EncID(in_encount_id) end

---Works out the demon that stands for the battle of a story event: which one, its figure, its size.
---@param id integer the event's number
---@return integer[] EnemyIdList
---@return integer Encount_Id
---@return string ClassAssetID
---@return integer SymbolID
---@return boolean IsAfterEvent
---@return integer M_After_Event_ID
function smtvv.map_common.SpawnSymbol_Event(id) end

---Turns a demon's part to the player.
---@param ターゲット string
---@param ターゲット1 string
---@return table
function smtvv.map_common.SymbolLookPlayer(ターゲット, ターゲット1) end
