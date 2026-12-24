---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Music of battles
---@class smtvv.battle_bgm
---@field ChoiceBattleBGM GameFunction
---@field GetBattleBGM GameFunction
---@field GetBattleBGMID GameFunction
---@field IsDungeonBattleBGM GameFunction
smtvv.battle_bgm = {}

---Gives the music for a battle as the game plays it, by the place and the story.
---@param BGMID integer the music's number, or 0
---@param BGM_Type BattleBGMType which part of it
---@return string Out
---@return boolean valid
function smtvv.battle_bgm.ChoiceBattleBGM(BGMID, BGM_Type) end

---Gives a music from the table.
---@param BGM_ID integer its number
---@param BGM_Type BattleBGMType which part of it
---@return string Out
---@return boolean Valid
function smtvv.battle_bgm.GetBattleBGM(BGM_ID, BGM_Type) end

---Tells the number of a battle's music; 0 for the usual one.
---@param EncountID integer the battle's number
---@param isEvent boolean true for a battle of the story
---@return integer BGM_ID
function smtvv.battle_bgm.GetBattleBGMID(EncountID, isEvent) end

---Tells whether a music is for dungeons.
---@param BGM_ID integer its number
---@return boolean ForDungeon
function smtvv.battle_bgm.IsDungeonBattleBGM(BGM_ID) end
