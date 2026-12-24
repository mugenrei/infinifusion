---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Fusion and the Compendium
---@class smtvv.unite_ctrl_data
---@field AdjustUniteDevilCost GameFunction
---@field CalcAccidentSkill GameFunction
---@field CalcDevilCost_ByBibleData GameFunction
---@field CalcDevilCost_ByDevilData GameFunction
---@field CalcDevilCost_ByPartyData GameFunction
---@field CalcUniteAddExp GameFunction
---@field CalcUniteAddExpByList GameFunction
---@field CalcUniteBonusParam GameFunction
---@field CalcUniteBonusParamByList GameFunction
---@field CheckAnyNewUniteSpFlag GameFunction
---@field CheckNewUniteSpFlag GameFunction
---@field CheckNewUniteTutorialFlag GameFunction
---@field CheckUniteBibleEntry GameFunction
---@field CheckUniteKamuiOpenAnnounce GameFunction
---@field ClearNewUniteMenuFlag GameFunction
---@field ClearUniteKamuiOpenAnnounceFlag GameFunction
---@field ClearUniteSpOpenAnnounceFlag GameFunction
---@field GetBibleEntryRate GameFunction
---@field GetNkmData_ByBibleData GameFunction
---@field GetNkmData_ByDevilData GameFunction
---@field GetNkmData_ByPartyData GameFunction
---@field GetSkillRank GameFunction
---@field GetUniteBgBlurStrength GameFunction
---@field GetUniteCtrlData GameFunction
---@field GetUniteDevilLevel GameFunction
---@field GetUniteDoubleResult GameFunction
---@field GetUniteLevel GameFunction
---@field GetUniteSpOpenAnnounceList GameFunction
---@field InitUniteDataCtrl GameFunction
---@field IsAbleUniteInheritSkill GameFunction
---@field IsAbleUniteSozaiDevil GameFunction
---@field IsDispUniteUtsusemiNewIcon GameFunction
---@field IsDynamicResolution GameFunction
---@field IsOpenBible GameFunction
---@field IsOpenUnite GameFunction
---@field IsOpenUniteSp GameFunction
---@field IsOpenUniteTutorialType GameFunction
---@field IsOverwriteDefaultSkill GameFunction
---@field IsOverwriteDefenceAishou GameFunction
---@field LotUniteAccident GameFunction
---@field LotUniteAccidentDevilFromID GameFunction
---@field ReadUniteCombineTable GameFunction
---@field SetNewUniteSpFlag GameFunction
---@field SetNewUniteTutorialFlag GameFunction
---@field SummonBibleData GameFunction
---@field SummonDevilData GameFunction
---@field UninitUniteDataCtrl GameFunction
---@field UniteDebug_Accident GameFunction
---@field UniteDebug_CheckBibleAllOpen GameFunction
---@field UniteDebug_CheckLevelUnlimited GameFunction
---@field UniteDebug_InitBibleData GameFunction
---@field UniteDebug_InitDebugFlag GameFunction
---@field UniteDebug_NearlyCompletedBible GameFunction
---@field UniteDebug_NoCost GameFunction
---@field UniteDebug_NonAccident GameFunction
---@field UniteDebug_SetBonusDevilData GameFunction
---@field UniteDebug_UpdateDebugFlag GameFunction
---@field UniteDebug_UpdateDebugHpMpLogFlag GameFunction
---@field UniteDebug_UseDebugSearch GameFunction
---@field UpdateUniteKamuiOpenAnnounce GameFunction
---@field UpdateUniteSpOpenAnnounce GameFunction
---@field WriteNkmData_ByBibleData GameFunction
smtvv.unite_ctrl_data = {}

---Gives a cost back as it is; the makers' version can make it 0.
---@param InCost integer the cost
---@return integer
function smtvv.unite_ctrl_data.AdjustUniteDevilCost(InCost) end

---Draws the skills the demon of an accident gets.
---@param ResultDevil integer the kind of demon the fusion would have made
---@param accidentDevil integer the kind of demon the accident makes
---@param srcDevilList integer[] the kinds of demon that were fused
---@return integer[] OutSkillList
function smtvv.unite_ctrl_data.CalcAccidentSkill(ResultDevil, accidentDevil, srcDevilList) end

---Tells what it costs to summon a demon as it is in the Compendium.
---@param DevilID integer the kind of demon, by its number
---@return integer
function smtvv.unite_ctrl_data.CalcDevilCost_ByBibleData(DevilID) end

---Tells what it costs to summon a demon as the game made it.
---@param DevilID integer the kind of demon, by its number
---@return integer
function smtvv.unite_ctrl_data.CalcDevilCost_ByDevilData(DevilID) end

---Tells what a demon in the party is worth. [The price](https://mugenrei.com/infinifusion/#/game/rules/fusion?id=the-price).
---@param DevilID integer the kind of demon, by its number
---@return integer
function smtvv.unite_ctrl_data.CalcDevilCost_ByPartyData(DevilID) end

---Tells the experience a demon gets on top because of the demons it is made from.
---@param ResultDevil integer the kind of demon that is made
---@param sourceDevil1 integer
---@param sourceDevil2 integer
---@param sourceDevil3 integer
---@param sourceDevil4 integer
---@return integer
function smtvv.unite_ctrl_data.CalcUniteAddExp(ResultDevil, sourceDevil1, sourceDevil2, sourceDevil3, sourceDevil4) end

---Tells the experience a demon gets on top because of the demons it is made from.
---@param ResultDevil integer the kind of demon that is made
---@param sourceList integer[] the kinds of demon it is made from
---@return integer
function smtvv.unite_ctrl_data.CalcUniteAddExpByList(ResultDevil, sourceList) end

---Tells the stats a demon gets on top because of the demons it is made from.
---@param ResultDevil integer the kind of demon that is made
---@param sourceDevil1 integer
---@param sourceDevil2 integer
---@param sourceDevil3 integer
---@param sourceDevil4 integer
---@return table
function smtvv.unite_ctrl_data.CalcUniteBonusParam(ResultDevil, sourceDevil1, sourceDevil2, sourceDevil3, sourceDevil4) end

---Tells the stats a demon gets on top because of the demons it is made from.
---@param ResultDevil integer the kind of demon that is made
---@param sourceList integer[] the kinds of demon it is made from
---@return table
function smtvv.unite_ctrl_data.CalcUniteBonusParamByList(ResultDevil, sourceList) end

---Tells whether any special fusion has a "new" sign.
---@return boolean
function smtvv.unite_ctrl_data.CheckAnyNewUniteSpFlag() end

---Tells whether a special fusion was already looked at, so that it has no "new" sign.
---@param DevilID integer the kind of demon, by its number
---@return boolean
function smtvv.unite_ctrl_data.CheckNewUniteSpFlag(DevilID) end

---Tells whether a page of the fusion's own tutorials was read.
---@param Type E_TUTORIAL_WINDOW_MESSAGE_TYPE the page
---@return boolean
function smtvv.unite_ctrl_data.CheckNewUniteTutorialFlag(Type) end

---Tells whether a kind of demon is in the Compendium.
---@param DevilID integer the kind of demon, by its number
---@return boolean
function smtvv.unite_ctrl_data.CheckUniteBibleEntry(DevilID) end

---Tells whether new demons can be fused because of a Miracle and that still has to be announced.
---@return boolean
function smtvv.unite_ctrl_data.CheckUniteKamuiOpenAnnounce() end

---Gives all lines of the fusion menu their "new" signs back.
function smtvv.unite_ctrl_data.ClearNewUniteMenuFlag() end

---Forgets which fusions a Miracle opened were announced.
function smtvv.unite_ctrl_data.ClearUniteKamuiOpenAnnounceFlag() end

---Forgets which special fusions were announced.
function smtvv.unite_ctrl_data.ClearUniteSpOpenAnnounceFlag() end

---Tells how much of the Compendium is filled, in percent.
---@return integer
function smtvv.unite_ctrl_data.GetBibleEntryRate() end

---Gives a demon as it is in the Compendium.
---@param DevilID integer the kind of demon, by its number
---@return table NkmData
function smtvv.unite_ctrl_data.GetNkmData_ByBibleData(DevilID) end

---Gives a demon as the game made it.
---@param DevilID integer the kind of demon, by its number
---@return table NkmData
function smtvv.unite_ctrl_data.GetNkmData_ByDevilData(DevilID) end

---Gives a demon as it is in the party.
---@param DevilID integer the kind of demon, by its number
---@return table NkmData
function smtvv.unite_ctrl_data.GetNkmData_ByPartyData(DevilID) end

---Tells a skill's rank, which decides how likely it is inherited and drawn.
---@param SkillId integer the skill's number
---@return integer
function smtvv.unite_ctrl_data.GetSkillRank(SkillId) end

---Gives the strength of the blur behind the fusion window back as it is.
---@param InBlurStrength number the strength
---@return number
function smtvv.unite_ctrl_data.GetUniteBgBlurStrength(InBlurStrength) end

---Gives what the fusion window worked out. The game describes none of its fields, so a mod cannot read it.
---@return table
function smtvv.unite_ctrl_data.GetUniteCtrlData() end

---Tells a kind of demon's level: the one in the party, the game's own or the one in the Compendium.
---@param DevilID integer the kind of demon, by its number
---@param nkmType E_UNITE_NKM_TYPE which of them
---@return integer
function smtvv.unite_ctrl_data.GetUniteDevilLevel(DevilID, nkmType) end

---Tells what two demons become when they are fused.
---@param DevilId1 integer the first demon's kind
---@param DevilId2 integer the second demon's kind
---@return integer
function smtvv.unite_ctrl_data.GetUniteDoubleResult(DevilId1, DevilId2) end

---Tells the highest level a demon may have to be fused or summoned: the player's.
---@return integer
function smtvv.unite_ctrl_data.GetUniteLevel() end

---Lists the special fusions that became possible and still have to be announced.
---@return integer[] devilIdList
---@return integer[] indexList
function smtvv.unite_ctrl_data.GetUniteSpOpenAnnounceList() end

---Reads the tables of the fusion window. The window does it as it opens.
function smtvv.unite_ctrl_data.InitUniteDataCtrl() end

---Tells whether a demon can inherit a skill when it is made by fusion.
---@param ResultDevilId integer the kind of demon that is made
---@param SkillId integer the skill's number
---@return boolean
function smtvv.unite_ctrl_data.IsAbleUniteInheritSkill(ResultDevilId, SkillId) end

---Tells whether a kind of demon can be used for a fusion.
---@param DevilID integer the kind of demon, by its number
---@return boolean
function smtvv.unite_ctrl_data.IsAbleUniteSozaiDevil(DevilID) end

---Tells whether "Essence Fusion" has a "new" sign.
---@return boolean
function smtvv.unite_ctrl_data.IsDispUniteUtsusemiNewIcon() end

---A help for the makers: always false in the retail game.
---@return boolean
function smtvv.unite_ctrl_data.IsDynamicResolution() end

---Tells whether the Compendium is offered yet, by the story's flag.
---@return boolean
function smtvv.unite_ctrl_data.IsOpenBible() end

---Tells whether the fusion of two demons is offered yet, by the story's flag.
---@return boolean
function smtvv.unite_ctrl_data.IsOpenUnite() end

---Tells whether any special fusion is offered yet.
---@return boolean
function smtvv.unite_ctrl_data.IsOpenUniteSp() end

---Tells whether a page of the fusion's own tutorials is listed yet.
---@param Type E_TUTORIAL_WINDOW_MESSAGE_TYPE the page
---@return boolean
function smtvv.unite_ctrl_data.IsOpenUniteTutorialType(Type) end

---Tells whether the player may replace a demon's innate skill with that of an Essence, by a Miracle.
---@return boolean
function smtvv.unite_ctrl_data.IsOverwriteDefaultSkill() end

---Tells whether the player may replace a demon's resistances with those of an Essence, by a Miracle.
---@return boolean
function smtvv.unite_ctrl_data.IsOverwriteDefenceAishou() end

---Draws whether a fusion of two demons ends in an accident. [The chances](https://mugenrei.com/infinifusion/#/game/rules/fusion?id=accidents).
---@param InSourceDevil1 integer the first demon's kind
---@param InSourceDevil2 integer the second demon's kind
---@return boolean
function smtvv.unite_ctrl_data.LotUniteAccident(InSourceDevil1, InSourceDevil2) end

---Draws which demon an accident makes instead. [How](https://mugenrei.com/infinifusion/#/game/rules/fusion?id=which-demon-comes-out).
---@param ResultDevil integer the kind of demon the fusion would have made
---@return integer
function smtvv.unite_ctrl_data.LotUniteAccidentDevilFromID(ResultDevil) end

---Reads the fusion table, so that `GetUniteDoubleResult` works. The fusion window does it as it opens.
---@param pUniteAsset string `/Game/Blueprints/Gamedata/BinTable/Unite/UniteCombineTable`
---@return boolean
function smtvv.unite_ctrl_data.ReadUniteCombineTable(pUniteAsset) end

---Notes that a special fusion was looked at, so that it has no "new" sign.
---@param DevilID integer the kind of demon, by its number
function smtvv.unite_ctrl_data.SetNewUniteSpFlag(DevilID) end

---Notes that a page of the fusion's own tutorials was read.
---@param Type E_TUTORIAL_WINDOW_MESSAGE_TYPE the page
function smtvv.unite_ctrl_data.SetNewUniteTutorialFlag(Type) end

---Puts a demon into the party as it is in the Compendium.
---@param DevilID integer the kind of demon, by its number
function smtvv.unite_ctrl_data.SummonBibleData(DevilID) end

---Puts a demon into the party as the game made it.
---@param DevilID integer the kind of demon, by its number
function smtvv.unite_ctrl_data.SummonDevilData(DevilID) end

---The fusion window calls it as it closes, but it does nothing in the retail game.
function smtvv.unite_ctrl_data.UninitUniteDataCtrl() end

---A help for the makers: always false in the retail game.
---@return boolean
function smtvv.unite_ctrl_data.UniteDebug_Accident() end

---A help for the makers: always false in the retail game.
---@return boolean
function smtvv.unite_ctrl_data.UniteDebug_CheckBibleAllOpen() end

---A help for the makers: always false in the retail game.
---@return boolean
function smtvv.unite_ctrl_data.UniteDebug_CheckLevelUnlimited() end

---A help for the makers; it does nothing in the retail game.
function smtvv.unite_ctrl_data.UniteDebug_InitBibleData() end

---A help for the makers; it does nothing in the retail game.
function smtvv.unite_ctrl_data.UniteDebug_InitDebugFlag() end

---A help for the makers; it does nothing in the retail game.
function smtvv.unite_ctrl_data.UniteDebug_NearlyCompletedBible() end

---A help for the makers: always false in the retail game.
---@return boolean
function smtvv.unite_ctrl_data.UniteDebug_NoCost() end

---A help for the makers: always false in the retail game.
---@return boolean
function smtvv.unite_ctrl_data.UniteDebug_NonAccident() end

---A help for the makers; it does nothing in the retail game.
function smtvv.unite_ctrl_data.UniteDebug_SetBonusDevilData() end

---A help for the makers; it does nothing in the retail game.
---@param flagno integer not used
function smtvv.unite_ctrl_data.UniteDebug_UpdateDebugFlag(flagno) end

---A help for the makers; it does nothing in the retail game.
function smtvv.unite_ctrl_data.UniteDebug_UpdateDebugHpMpLogFlag() end

---A help for the makers: always false in the retail game.
---@return boolean
function smtvv.unite_ctrl_data.UniteDebug_UseDebugSearch() end

---Notes that the fusions a Miracle opened were announced.
function smtvv.unite_ctrl_data.UpdateUniteKamuiOpenAnnounce() end

---Notes that the new special fusions were announced.
function smtvv.unite_ctrl_data.UpdateUniteSpOpenAnnounce() end

---Makes a demon of the party the way it is in the Compendium.
---@param NkmIndex integer the demon's place in the party's data, 0 to 29
function smtvv.unite_ctrl_data.WriteNkmData_ByBibleData(NkmIndex) end
