---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---The makers' switches for talks
---@class smtvv.talk_debug
---@field eTalkDebugFlag_FromString GameFunction
---@field TalkDebugFlagGet GameFunction
---@field TalkDebugFlagSet GameFunction
---@field TalkDebugFlagToggle GameFunction
---@field TalkDebugMoonTemperStatusGet GameFunction
---@field TalkDebugMoonTemperStatusSet GameFunction
---@field TalkDebugSafetyUniqueSkillDevilIdGet GameFunction
---@field TalkDebugSafetyUniqueSkillDevilIdSet GameFunction
---@field TalkDebugWantHPMPRankGet GameFunction
---@field TalkDebugWantHPMPRankSet GameFunction
---@field TalkDebugWantReacGet GameFunction
---@field TalkDebugWantReacSet GameFunction
---@field TalkDebugWantReduceUniqueSkillDevilIdGet GameFunction
---@field TalkDebugWantReduceUniqueSkillDevilIdSet GameFunction
smtvv.talk_debug = {}

---Always `"None"` in the retail game.
---@param enumString string not used
---@return eTalkDebugFlag
function smtvv.talk_debug.eTalkDebugFlag_FromString(enumString) end

---Always gives false in the retail game.
---@param debugFlag eTalkDebugFlag
---@return boolean
function smtvv.talk_debug.TalkDebugFlagGet(debugFlag) end

---Always gives false in the retail game.
---@param debugFlag eTalkDebugFlag
---@param Value boolean
---@return boolean
function smtvv.talk_debug.TalkDebugFlagSet(debugFlag, Value) end

---Always gives false in the retail game.
---@param debugFlag eTalkDebugFlag
---@return boolean
function smtvv.talk_debug.TalkDebugFlagToggle(debugFlag) end

---Always `"INVALID"` in the retail game.
---@return E_TALK_MOON_TEMPER_STATUS
function smtvv.talk_debug.TalkDebugMoonTemperStatusGet() end

---Always gives 0 in the retail game.
---@param status E_TALK_MOON_TEMPER_STATUS
---@return E_TALK_MOON_TEMPER_STATUS
function smtvv.talk_debug.TalkDebugMoonTemperStatusSet(status) end

---Always 0 in the retail game.
---@return integer
function smtvv.talk_debug.TalkDebugSafetyUniqueSkillDevilIdGet() end

---A help for the makers; it does nothing in the retail game.
---@param DevilID integer the kind of demon, by its number
function smtvv.talk_debug.TalkDebugSafetyUniqueSkillDevilIdSet(DevilID) end

---Always 0 in the retail game.
---@return integer
function smtvv.talk_debug.TalkDebugWantHPMPRankGet() end

---A help for the makers; it does nothing in the retail game.
---@param rank integer
function smtvv.talk_debug.TalkDebugWantHPMPRankSet(rank) end

---Always `"WANT_REAC_INVALID"` in the retail game.
---@return E_TALK_WANT_REAC
function smtvv.talk_debug.TalkDebugWantReacGet() end

---A help for the makers; it does nothing in the retail game.
---@param wantReac E_TALK_WANT_REAC
function smtvv.talk_debug.TalkDebugWantReacSet(wantReac) end

---Always 0 in the retail game.
---@return integer
function smtvv.talk_debug.TalkDebugWantReduceUniqueSkillDevilIdGet() end

---A help for the makers; it does nothing in the retail game.
---@param DevilID integer the kind of demon, by its number
function smtvv.talk_debug.TalkDebugWantReduceUniqueSkillDevilIdSet(DevilID) end
