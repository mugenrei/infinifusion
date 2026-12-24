---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---The party
---@class smtvv.party_data
---@field AddHeroStatFlag GameFunction
---@field AddNkmBst GameFunction
---@field AddNkmBstOne GameFunction
---@field AddNkmDeffenceAishou GameFunction
---@field AddNkmExp GameFunction
---@field AddNkmHP GameFunction
---@field AddNkmMP GameFunction
---@field AddPartyMakka GameFunction
---@field AddPartySkillSource GameFunction
---@field AddPlayerAbility GameFunction
---@field AddPlayerBst GameFunction
---@field AddPlayerBstOne GameFunction
---@field AddPlayerDeffenceAishou GameFunction
---@field AddPlayerExp GameFunction
---@field AddPlayerHP GameFunction
---@field AddPlayerMAGGauge GameFunction
---@field AddPlayerMP GameFunction
---@field AddUpliftingGauge GameFunction
---@field CalcPlayerBuildSkillTekisei GameFunction
---@field CalcPlayerDevilBuildSkillTekisei GameFunction
---@field CanBeCorrectedSkillTekiseiForPlayer GameFunction
---@field CanBeCorrectedSkillTekiseiForPlayerDevil GameFunction
---@field ChangeBtlNkmIndexArray GameFunction
---@field ChangeNkmIndexArray GameFunction
---@field CheckHeroStatFlag GameFunction
---@field CheckNkmBst GameFunction
---@field CheckNkmBstOne GameFunction
---@field CheckNkmSkillSlotNum GameFunction
---@field CheckPartyAllCure GameFunction
---@field CheckPlayerBst GameFunction
---@field CheckPlayerBstOne GameFunction
---@field CheckPrimeMinisterNahobino GameFunction
---@field ClearNkmBattleUnit GameFunction
---@field ClearPlayerSkill GameFunction
---@field ClearShiseijoBackupData GameFunction
---@field ClearStockNkmIndex GameFunction
---@field Const_GetNkmEntryMax GameFunction
---@field DebugNkmSetBonusDevilFlag GameFunction
---@field DebugNkmSetLevel GameFunction
---@field DebugNkmSetParameter GameFunction
---@field DebugPlayerSetLevel GameFunction
---@field DeleteNkmBst GameFunction
---@field DeleteNkmBstOne GameFunction
---@field DeletePlayerBst GameFunction
---@field DeletePlayerBstOne GameFunction
---@field DelHeroStatFlag GameFunction
---@field EntryMaouBlank GameFunction
---@field EntryNkmBlank GameFunction
---@field EntryNkmBlankForFusion GameFunction
---@field GetBonusDevilSkillSlotNum GameFunction
---@field GetBtlNkmIndexArray GameFunction
---@field GetEntryNkmMax GameFunction
---@field GetEntryNkmNum GameFunction
---@field GetGlobalEntryId GameFunction
---@field GetGuestNum GameFunction
---@field GetGuestSkillSlotNum GameFunction
---@field GetHeroStatFlag GameFunction
---@field GetLevelMax GameFunction
---@field GetMainHero GameFunction
---@field GetMultiMagatsuhiSkillList GameFunction
---@field GetMultiMagatsuhiSkillUsageNkmIndexArray GameFunction
---@field GetNkmAbility GameFunction
---@field GetNkmAbilityDataByAbilityName GameFunction
---@field GetNkmAddGetSkill GameFunction
---@field GetNkmAllSkillList GameFunction
---@field GetNkmAutoSkillList GameFunction
---@field GetNkmAutoSkillSlot GameFunction
---@field GetNkmBattleUnitList GameFunction
---@field GetNkmBattleUnitNum GameFunction
---@field GetNkmBtlEntryCnt GameFunction
---@field GetNkmData GameFunction
---@field GetNkmDefenceAishou GameFunction
---@field GetNkmdUpLevel GameFunction
---@field GetNkmEntryListArray GameFunction
---@field GetNkmFriendshipLv GameFunction
---@field GetNkmHP GameFunction
---@field GetNkmIndexByAttrType GameFunction
---@field GetNkmIndexByAttrTypeArray GameFunction
---@field GetNkmIndexByDevilID GameFunction
---@field GetNkmIndexByEntryList GameFunction
---@field GetNkmLevel GameFunction
---@field GetNkmMP GameFunction
---@field GetNkmNextExp GameFunction
---@field GetNkmNextExp_Level GameFunction
---@field GetNkmSkillCost_NkmIndex GameFunction
---@field GetNkmSkillList GameFunction
---@field GetNkmSkillSlot GameFunction
---@field GetNkmSkillSlotNum GameFunction
---@field GetNkmSkillTekisei GameFunction
---@field GetNkmSkillValidNum GameFunction
---@field GetNkmUniqueSkillId GameFunction
---@field GetPartnerBattleUnitList GameFunction
---@field GetPartnerData GameFunction
---@field GetPartyMakka GameFunction
---@field GetPartyMakkaMax GameFunction
---@field GetPartySkillSource GameFunction
---@field GetPlayerAbilityDataByAbilityName GameFunction
---@field GetPlayerAddGetSkill GameFunction
---@field GetPlayerAddGetSkillArray GameFunction
---@field GetPlayerAutoSkillSlot GameFunction
---@field GetPlayerBuildSkillTekiseiMax GameFunction
---@field GetPlayerData GameFunction
---@field GetPlayerDevilBuildSkillTekiseiMax GameFunction
---@field GetPlayerDevilIndexAfterBattle GameFunction
---@field GetPlayerDevilSkillTekisei GameFunction
---@field GetPlayerHP GameFunction
---@field GetPlayerLevel GameFunction
---@field GetPlayerMAGGauge GameFunction
---@field GetPlayerMAGGaugeMax GameFunction
---@field GetPlayerMAGGaugeStockNum GameFunction
---@field GetPlayerMP GameFunction
---@field GetPlayerNextExp GameFunction
---@field GetPlayerNextExp_Level GameFunction
---@field GetPlayerPanelPositionInBattle GameFunction
---@field GetPlayerSkillCost GameFunction
---@field GetPlayerSkillSlot GameFunction
---@field GetPlayerSkillSlotNum GameFunction
---@field GetPlayerSkillTekisei GameFunction
---@field GetPlayerSkillValidNum GameFunction
---@field GetPlayerUnionLevel GameFunction
---@field GetPlayerUniqueSkillId GameFunction
---@field GetPlayerUpLevel GameFunction
---@field GetPriorityOfDefenceAishou GameFunction
---@field GetReassignablePlayerParamPoint GameFunction
---@field GetScenarioDevilSkillSlotNum GameFunction
---@field GetShiseijoWinCount GameFunction
---@field GetShiseijyoNum GameFunction
---@field GetSkillTekiseiLimitByCategory GameFunction
---@field GetSkillTekiseiParameter GameFunction
---@field getSotrWindowIndex GameFunction
---@field getSotrWindowOrder GameFunction
---@field GetStockMax GameFunction
---@field GetStockMaxEnum GameFunction
---@field GetStockNkmIndex GameFunction
---@field GetUniquSkillInfoReductionRelicCollectionTime GameFunction
---@field GetUpliftingGauge GameFunction
---@field IncShiseijoWinCount GameFunction
---@field IsAogamiExist GameFunction
---@field IsBonusDevil GameFunction
---@field IsBoyExist GameFunction
---@field IsDouble GameFunction
---@field IsEnableMultiMagatsuhiSkillByDevilIdList GameFunction
---@field IsEnableMultiMagatsuhiSkillByPartyData GameFunction
---@field IsEntryNkm GameFunction
---@field IsExistShiseijoBackupData GameFunction
---@field IsGuest GameFunction
---@field IsNahobino GameFunction
---@field IsScenarioSkillSlotDevil GameFunction
---@field IsScenarioSkillSlotNkm GameFunction
---@field IsShiseijyoTao GameFunction
---@field IsShiseijyoTaoByNkmIndex GameFunction
---@field IsShiseijyoYoko GameFunction
---@field IsShiseijyoYokoByNkmIndex GameFunction
---@field IsValidNkmEntryList GameFunction
---@field LoadGuestParameter GameFunction
---@field MakeupPartnerData GameFunction
---@field NkmAddBtlEntryCnt GameFunction
---@field NkmDataClearAll GameFunction
---@field NkmDataInit GameFunction
---@field NkmDataSetGlobalFlag GameFunction
---@field NkmGetAbilityBlank GameFunction
---@field NkmGetAbilityBlankNoApply GameFunction
---@field NkmGrowUp GameFunction
---@field NkmIndexIsValid GameFunction
---@field NkmIsBattleUnit GameFunction
---@field NkmIsHaveSkill GameFunction
---@field NkmIsUseableSkill GameFunction
---@field NkmParamBuildUp GameFunction
---@field NkmSetBtlEntryCnt GameFunction
---@field NkmSetFriendshipLv GameFunction
---@field NkmSkillGet GameFunction
---@field OffsetGuestLevel GameFunction
---@field PartnerDataSetGlobalFlag GameFunction
---@field PartnerIsBattleUnit GameFunction
---@field PartyAllCure GameFunction
---@field PayerForceSpecifiedLevel GameFunction
---@field PlayerGetAbilityBlank GameFunction
---@field PlayerGetAbilityBlankNoApply GameFunction
---@field PlayerGrowUp GameFunction
---@field PlayerGrowUp_Param GameFunction
---@field PlayerIsHaveSkill GameFunction
---@field PlayerIsUseableSkill GameFunction
---@field PlayerLevelExpSync GameFunction
---@field PlayerParamBuildUp GameFunction
---@field PlayerParamPointUp GameFunction
---@field PlayerSetLevelOne GameFunction
---@field PlayerSkillGet GameFunction
---@field ReBuildGlobalEntryId GameFunction
---@field RemoveNkm GameFunction
---@field RemoveNkmByDevilID GameFunction
---@field RemoveNkmFixedBattleIndex GameFunction
---@field RemoveNkmInCamp GameFunction
---@field ResetGlobalEntryId GameFunction
---@field ResetPartyUniqueSkill GameFunction
---@field ResetPlayerGrowUp_Param GameFunction
---@field ResetSetPlayerDevilIndexAfterBattle GameFunction
---@field ReturnStockNkm GameFunction
---@field SaveGuestParameter GameFunction
---@field SaveGuestParameterbyNkmData GameFunction
---@field SaveShiseijoParameterAll GameFunction
---@field SetMainHero GameFunction
---@field SetNkmBattleUnit GameFunction
---@field SetNkmBattleUnitBlank GameFunction
---@field SetNkmBst GameFunction
---@field SetNkmDeffenceAishou GameFunction
---@field SetNkmHPMP GameFunction
---@field SetNkmSkill GameFunction
---@field SetNkmSkillTekisei GameFunction
---@field SetPartnerBattleUnit GameFunction
---@field SetPartyMakka GameFunction
---@field SetPlayerAbility GameFunction
---@field SetPlayerBst GameFunction
---@field SetPlayerBuildSkillTekisei GameFunction
---@field SetPlayerDeffenceAishou GameFunction
---@field SetPlayerDevilBuildSkillTekisei GameFunction
---@field SetPlayerDevilIndexAfterBattle GameFunction
---@field SetPlayerHPMP GameFunction
---@field SetPlayerMAGGauge GameFunction
---@field SetPlayerMAGGaugeStockNum GameFunction
---@field SetPlayerName GameFunction
---@field SetPlayerPanelPositionInBattle GameFunction
---@field SetPlayerSkill GameFunction
---@field SetPlayerSkillTekisei GameFunction
---@field SetPlayerUnionLevel GameFunction
---@field SetShiseijoWinCount GameFunction
---@field setSotrWindowIndex GameFunction
---@field setSotrWindowOrder GameFunction
---@field SetStockMax GameFunction
---@field SetStockNkmIndex GameFunction
---@field SortEntryNkmList GameFunction
---@field SummonBattleNkm GameFunction
---@field UpdateBtlNkmIndexArray GameFunction
---@field UpdateNkmParam GameFunction
---@field UpdatePlayerParam GameFunction
smtvv.party_data = {}

---Sets the mark that the human or Aogami exists.
---@param stat E_HERO_STAT
function smtvv.party_data.AddHeroStatFlag(stat) end

---Gives a demon several ailments at once.
---@param NkmIndex integer the demon's place in the party's data, 0 to 29
---@param bst integer a sum of bits, one for each `E_BAD_STATUS`
function smtvv.party_data.AddNkmBst(NkmIndex, bst) end

---Gives a demon an ailment.
---@param NkmIndex integer the demon's place in the party's data, 0 to 29
---@param bst E_BAD_STATUS
function smtvv.party_data.AddNkmBstOne(NkmIndex, bst) end

---Adds to a demon's resistance number, not below 0. More means it takes more damage.
---@param NkmIndex integer the demon's place in the party's data, 0 to 29
---@param Type E_ATTRIBUTE_TYPE
---@param Value integer
function smtvv.party_data.AddNkmDeffenceAishou(NkmIndex, Type, Value) end

---Adds to a demon's experience.
---@param NkmIndex integer the demon's place in the party's data, 0 to 29
---@param getExp integer
function smtvv.party_data.AddNkmExp(NkmIndex, getExp) end

---Adds to a demon's HP, from 0 up to its highest; a negative number takes away.
---@param NkmIndex integer the demon's place in the party's data, 0 to 29
---@param Value integer
function smtvv.party_data.AddNkmHP(NkmIndex, Value) end

---Adds to a demon's MP, from 0 up to its highest; a negative number takes away.
---@param NkmIndex integer the demon's place in the party's data, 0 to 29
---@param Value integer
function smtvv.party_data.AddNkmMP(NkmIndex, Value) end

---Gives the party Macca, up to 99,999,999; a negative number takes it away, down to 0.
---@param Makka integer
function smtvv.party_data.AddPartyMakka(Makka) end

---Adds to the skill source the party has, a currency this version of the game does not show; a negative number takes away.
---@param Source integer
function smtvv.party_data.AddPartySkillSource(Source) end

---Adds to one of a player form's five own stats and works them all out again.
---@param playerType E_PLAYER_TYPE the Nahobino, the human or Aogami
---@param Type E_PARAM_TYPE
---@param Value integer
function smtvv.party_data.AddPlayerAbility(playerType, Type, Value) end

---Gives a player form several ailments at once.
---@param playerType E_PLAYER_TYPE the Nahobino, the human or Aogami
---@param bst integer a sum of bits, one for each `E_BAD_STATUS`
function smtvv.party_data.AddPlayerBst(playerType, bst) end

---Gives a player form an ailment.
---@param playerType E_PLAYER_TYPE the Nahobino, the human or Aogami
---@param bst E_BAD_STATUS
function smtvv.party_data.AddPlayerBstOne(playerType, bst) end

---Adds to a player form's resistance number, not below 0. More means it takes more damage.
---@param playerType E_PLAYER_TYPE the Nahobino, the human or Aogami
---@param Type E_ATTRIBUTE_TYPE
---@param Value integer
function smtvv.party_data.AddPlayerDeffenceAishou(playerType, Type, Value) end

---Adds to a player form's experience.
---@param playerType E_PLAYER_TYPE the Nahobino, the human or Aogami
---@param getExp integer
function smtvv.party_data.AddPlayerExp(playerType, getExp) end

---Adds to a player form's HP, from 0 up to the highest; a negative number takes away.
---@param playerType E_PLAYER_TYPE the Nahobino, the human or Aogami
---@param Value integer
function smtvv.party_data.AddPlayerHP(playerType, Value) end

---Adds to the MAG gauge, within its limits.
---@param Value integer
function smtvv.party_data.AddPlayerMAGGauge(Value) end

---Adds to a player form's MP, up to the highest; a negative number takes away.
---@param playerType E_PLAYER_TYPE the Nahobino, the human or Aogami
---@param Value integer
function smtvv.party_data.AddPlayerMP(playerType, Value) end

---Adds to the Magatsuhi gauge, from 0 to 100; a negative number takes away.
---@param Add integer
function smtvv.party_data.AddUpliftingGauge(Add) end

---Adds to a skill potential a player form has gained.
---@param playerType E_PLAYER_TYPE the Nahobino, the human or Aogami
---@param Type E_SKILL_TEKISEI_CATEGORY
---@param Value integer how much; the limit of 9, or 5 for support and healing, holds
function smtvv.party_data.CalcPlayerBuildSkillTekisei(playerType, Type, Value) end

---Adds to a skill potential a demon has gained.
---@param nakamaIndex integer the demon's place in the party's data, 0 to 29
---@param Type E_SKILL_TEKISEI_CATEGORY
---@param Value integer how much; the limit of 9, or 5 for support and healing, holds
function smtvv.party_data.CalcPlayerDevilBuildSkillTekisei(nakamaIndex, Type, Value) end

---Tells whether a player form's potential can still be raised.
---@param playerType E_PLAYER_TYPE the Nahobino, the human or Aogami
---@param Type E_SKILL_TEKISEI_CATEGORY
---@param Value integer
---@return boolean
function smtvv.party_data.CanBeCorrectedSkillTekiseiForPlayer(playerType, Type, Value) end

---Tells whether a demon's potential can still be raised.
---@param InNkmIndex integer the demon's place in the party's data, 0 to 29
---@param InType E_SKILL_TEKISEI_CATEGORY
---@param InValue integer
---@return boolean
function smtvv.party_data.CanBeCorrectedSkillTekiseiForPlayerDevil(InNkmIndex, InType, InValue) end

---Sets the three battle places.
---@param indexArray integer[] the `NkmIndex` of up to three demons
function smtvv.party_data.ChangeBtlNkmIndexArray(indexArray) end

---Puts the stock in a new order.
---@param indexArray integer[] the `NkmIndex` of each demon in the order wanted
function smtvv.party_data.ChangeNkmIndexArray(indexArray) end

---Tells whether the human or Aogami exists.
---@param stat E_HERO_STAT
---@return boolean
function smtvv.party_data.CheckHeroStatFlag(stat) end

---Tells whether a demon has any of several ailments.
---@param NkmIndex integer the demon's place in the party's data, 0 to 29
---@param bst integer a sum of bits, one for each `E_BAD_STATUS`
---@return boolean
function smtvv.party_data.CheckNkmBst(NkmIndex, bst) end

---Tells whether a demon has an ailment. `"E_BAD_STATUS_DEAD"` asks whether it has fallen.
---@param NkmIndex integer the demon's place in the party's data, 0 to 29
---@param bst E_BAD_STATUS
---@return boolean
function smtvv.party_data.CheckNkmBstOne(NkmIndex, bst) end

---Tells how many skill slots a demon has in the end: by itself, by the Miracles, or all eight for guests and bonus demons.
---@param InNkmIndex integer the demon's place in the party's data, 0 to 29
---@return integer
function smtvv.party_data.CheckNkmSkillSlotNum(InNkmIndex) end

---Tells whether somebody in the party needs healing. The Leyline Fount asks it before it offers to heal.
---@return boolean
function smtvv.party_data.CheckPartyAllCure() end

---Tells whether a player form has any of several ailments.
---@param playerType E_PLAYER_TYPE the Nahobino, the human or Aogami
---@param bst integer a sum of bits, one for each `E_BAD_STATUS`
---@return boolean
function smtvv.party_data.CheckPlayerBst(playerType, bst) end

---Tells whether a player form has an ailment.
---@param playerType E_PLAYER_TYPE the Nahobino, the human or Aogami
---@param bst E_BAD_STATUS
---@return boolean
function smtvv.party_data.CheckPlayerBstOne(playerType, bst) end

---Tells whether the prime minister's Nahobino fights instead of the player's: the flag `lot` is set.
---@return boolean
function smtvv.party_data.CheckPrimeMinisterNahobino() end

---Takes every demon out of the battle places.
function smtvv.party_data.ClearNkmBattleUnit() end

---Empties a skill slot of a player form.
---@param playerType E_PLAYER_TYPE the Nahobino, the human or Aogami
---@param skillSlot integer 0 to 7
function smtvv.party_data.ClearPlayerSkill(playerType, skillSlot) end

---Forgets the copy that was kept of Tao or Yoko.
---@param shiseijo E_SHISEIJO
function smtvv.party_data.ClearShiseijoBackupData(shiseijo) end

---Empties the stock's order.
---@return boolean
function smtvv.party_data.ClearStockNkmIndex() end

---Tells how many demons there is room for at most: 30.
---@return integer
function smtvv.party_data.Const_GetNkmEntryMax() end

---Does nothing in this version of the game.
---@param NkmIndex integer the demon's place in the party's data, 0 to 29
---@param Val integer
---@return boolean
function smtvv.party_data.DebugNkmSetBonusDevilFlag(NkmIndex, Val) end

---Puts a demon at a level, up or down.
---@param NkmIndex integer the demon's place in the party's data, 0 to 29
---@param Level integer the level
---@param takeOver_skill boolean true keeps its skills
---@param takeOver_tekisei boolean true keeps its potentials
---@param takeOver_param boolean true keeps the stats it gained
---@return boolean
function smtvv.party_data.DebugNkmSetLevel(NkmIndex, Level, takeOver_skill, takeOver_tekisei, takeOver_param) end

---Makes a demon's stat a given number, by changing the part it gained.
---@param NkmIndex integer the demon's place in the party's data, 0 to 29
---@param Type E_ABILITY_TYPE
---@param Val integer the stat it should have, up to 999
---@return boolean
function smtvv.party_data.DebugNkmSetParameter(NkmIndex, Type, Val) end

---Puts a player form at a level, up or down.
---@param plyType E_PLAYER_TYPE
---@param Level integer the level
---@param takeOver_skill boolean true keeps its skills
---@param takeOver_tekisei boolean true keeps its potentials
---@param takeOver_param boolean true keeps the stats it gained
---@return boolean
function smtvv.party_data.DebugPlayerSetLevel(plyType, Level, takeOver_skill, takeOver_tekisei, takeOver_param) end

---Heals several ailments of a demon at once.
---@param NkmIndex integer the demon's place in the party's data, 0 to 29
---@param bst integer a sum of bits, one for each `E_BAD_STATUS`
function smtvv.party_data.DeleteNkmBst(NkmIndex, bst) end

---Heals one ailment of a demon. `"E_BAD_STATUS_DEAD"` lets it stand up again.
---@param NkmIndex integer the demon's place in the party's data, 0 to 29
---@param bst E_BAD_STATUS
function smtvv.party_data.DeleteNkmBstOne(NkmIndex, bst) end

---Heals several ailments of a player form at once.
---@param playerType E_PLAYER_TYPE the Nahobino, the human or Aogami
---@param bst integer a sum of bits, one for each `E_BAD_STATUS`
function smtvv.party_data.DeletePlayerBst(playerType, bst) end

---Heals one ailment of a player form.
---@param playerType E_PLAYER_TYPE the Nahobino, the human or Aogami
---@param bst E_BAD_STATUS
function smtvv.party_data.DeletePlayerBstOne(playerType, bst) end

---Clears the mark that the human or Aogami exists.
---@param stat E_HERO_STAT
function smtvv.party_data.DelHeroStatFlag(stat) end

---Adds a demon as `EntryNkmBlank` does, enters it in the Compendium and sets the flag its fusion waits for.
---@param DevilID integer the kind of demon, by its number
---@return integer
function smtvv.party_data.EntryMaouBlank(DevilID) end

---Adds a demon of a kind to the party, in the first empty place. The story uses it when somebody joins.
---@param DevilID integer the kind of demon, by its number
---@return integer
function smtvv.party_data.EntryNkmBlank(DevilID) end

---Adds the demon a fusion made, in the first empty place.
---@param DevilID integer the kind of demon, by its number
---@param bOpenAnalyze boolean true also shows everything about it in the Compendium
---@param isOriginalSummon boolean false, as the game does it
---@return integer
function smtvv.party_data.EntryNkmBlankForFusion(DevilID, bOpenAnalyze, isOriginalSummon) end

---Tells how many skill slots a bonus demon has: 8.
---@return integer
function smtvv.party_data.GetBonusDevilSkillSlotNum() end

---Lists the three battle places: an `NkmIndex` each, or 255 for an empty one.
---@return integer[]
function smtvv.party_data.GetBtlNkmIndexArray() end

---Tells how many demons fit into the stock now.
---@return integer
function smtvv.party_data.GetEntryNkmMax() end

---Counts the demons in the party.
---@return integer
function smtvv.party_data.GetEntryNkmNum() end

---Gives the next number for a demon that joins.
---@return integer
function smtvv.party_data.GetGlobalEntryId() end

---Counts the guests in the party.
---@return integer
function smtvv.party_data.GetGuestNum() end

---Counts the slots a guest needs for the skills they have.
---@param InNkmIndex integer the demon's place in the party's data, 0 to 29
---@return integer
function smtvv.party_data.GetGuestSkillSlotNum(InNkmIndex) end

---Gives the two marks of who exists as a sum: 1 for the human, 2 for Aogami.
---@return integer
function smtvv.party_data.GetHeroStatFlag() end

---Tells the highest level there is now: 99, or 150 once the party has the Miracle for it (145).
---@return integer
function smtvv.party_data.GetLevelMax() end

---Tells who the player is: the human, Aogami or the Nahobino (`"E_HERO_KIND_UNITE"`).
---@return E_HERO_KIND
function smtvv.party_data.GetMainHero() end

---Lists the Magatsuhi skills for several demons that a kind takes part in.
---@param InDevilId integer the kind of demon, by its number
---@return boolean
---@return integer[] OutSkillList
function smtvv.party_data.GetMultiMagatsuhiSkillList(InDevilId) end

---Lists the party's demons that take part in a Magatsuhi skill for several.
---@param SkillId integer the skill's number
---@return integer[]
function smtvv.party_data.GetMultiMagatsuhiSkillUsageNkmIndexArray(SkillId) end

---Gives a demon's final stats with its highest HP and MP.
---@param Data table from `GetNkmData`
---@param IsNahobino boolean false for a demon
---@return table
function smtvv.party_data.GetNkmAbility(Data, IsNahobino) end

---Tells one of a demon's final stats, or its highest HP or MP.
---@param InNkmIndex integer the demon's place in the party's data, 0 to 29
---@param InType E_ABILITYNAME_TYPE
---@return integer
function smtvv.party_data.GetNkmAbilityDataByAbilityName(InNkmIndex, InType) end

---Tells the skill a demon learns by itself at a level, or 0.
---@param NkmIndex integer the demon's place in the party's data, 0 to 29
---@param nkmLevel integer
---@return integer
function smtvv.party_data.GetNkmAddGetSkill(NkmIndex, nkmLevel) end

---Lists a demon's skills, automatic ones at the end.
---@param Data table from `GetNkmData`
---@param IsNahobino boolean false for a demon
---@return integer[]
function smtvv.party_data.GetNkmAllSkillList(Data, IsNahobino) end

---Lists a demon's automatic skills; 0 is an empty slot.
---@param Data table from `GetNkmData`
---@param IsNahobino boolean false for a demon
---@return integer[]
function smtvv.party_data.GetNkmAutoSkillList(Data, IsNahobino) end

---Tells how many slots a demon has for automatic skills.
---@param NkmIndex integer the demon's place in the party's data, 0 to 29
---@return integer
function smtvv.party_data.GetNkmAutoSkillSlot(NkmIndex) end

---Lists the three battle places: an `NkmIndex` each, or 255 for an empty one.
---@return integer[]
function smtvv.party_data.GetNkmBattleUnitList() end

---Counts the demons in the battle party.
---@return integer
function smtvv.party_data.GetNkmBattleUnitNum() end

---Tells the count of battles a demon fought in, 0 to 100, which its loyalty comes from.
---@param NkmIndex integer the demon's place in the party's data, 0 to 29
---@return integer
function smtvv.party_data.GetNkmBtlEntryCnt(NkmIndex) end

---Gives everything about a demon: its kind (`m_Id`), level, HP, stats, skills, resistances, potentials.
---@param NkmIndex integer the demon's place in the party's data, 0 to 29
---@return table
function smtvv.party_data.GetNkmData(NkmIndex) end

---Lists a demon's 28 resistances in the order of `E_ATTRIBUTE_TYPE`: 100 is normal, 125 weak, 50 resists, 0 blocks, 999 repels, 1000 drains.
---@param Data table from `GetNkmData`
---@param IsNahobino boolean false for a demon
---@return integer[]
function smtvv.party_data.GetNkmDefenceAishou(Data, IsNahobino) end

---Tells how many levels a demon's experience is enough for right now.
---@param NkmIndex integer the demon's place in the party's data, 0 to 29
---@return integer
function smtvv.party_data.GetNkmdUpLevel(NkmIndex) end

---Lists the stock in its order: 30 numbers, each an `NkmIndex` or 255 for an empty place.
---@return integer[]
function smtvv.party_data.GetNkmEntryListArray() end

---Tells a demon's loyalty.
---@param NkmIndex integer the demon's place in the party's data, 0 to 29
---@return integer
function smtvv.party_data.GetNkmFriendshipLv(NkmIndex) end

---Tells a demon's HP.
---@param NkmIndex integer the demon's place in the party's data, 0 to 29
---@return integer
function smtvv.party_data.GetNkmHP(NkmIndex) end

---Finds the first demon in the party with two traits.
---@param Attr1 integer 1 neutral, 2 light, 3 dark (read off the demons of each race)
---@param Attr2 integer 1 neutral, 4 law, 5 chaos (read off the demons of each race)
---@return integer
function smtvv.party_data.GetNkmIndexByAttrType(Attr1, Attr2) end

---Lists the party's demons with two traits.
---@param Attr1 integer 1 neutral, 2 light, 3 dark (read off the demons of each race)
---@param Attr2 integer 1 neutral, 4 law, 5 chaos (read off the demons of each race)
---@return integer[]
function smtvv.party_data.GetNkmIndexByAttrTypeArray(Attr1, Attr2) end

---Finds the demon of a kind in the party.
---@param DevilID integer the kind of demon, by its number
---@return integer
function smtvv.party_data.GetNkmIndexByDevilID(DevilID) end

---Tells which demon is at a place of the stock's order.
---@param entryIndex integer the place in the order, from 0
---@return integer
function smtvv.party_data.GetNkmIndexByEntryList(entryIndex) end

---Tells a demon's level.
---@param NkmIndex integer the demon's place in the party's data, 0 to 29
---@return integer
function smtvv.party_data.GetNkmLevel(NkmIndex) end

---Tells a demon's MP.
---@param NkmIndex integer the demon's place in the party's data, 0 to 29
---@return integer
function smtvv.party_data.GetNkmMP(NkmIndex) end

---Tells how much experience a demon needs from its level to the next.
---@param NkmIndex integer the demon's place in the party's data, 0 to 29
---@return integer
function smtvv.party_data.GetNkmNextExp(NkmIndex) end

---Tells how much experience a demon needs from a level to the next. [What a level costs](https://mugenrei.com/infinifusion/#/game/rules/level-up?id=what-a-level-costs).
---@param NkmIndex integer the demon's place in the party's data, 0 to 29
---@param Level integer the level
---@return integer
function smtvv.party_data.GetNkmNextExp_Level(NkmIndex, Level) end

---Tells the MP a skill costs a demon, with its potentials.
---@param NkmIndex integer the demon's place in the party's data, 0 to 29
---@param SkillId integer the skill's number
---@return integer
function smtvv.party_data.GetNkmSkillCost_NkmIndex(NkmIndex, SkillId) end

---Lists a demon's eight skill slots; 0 is an empty one.
---@param Data table from `GetNkmData`
---@param IsNahobino boolean false for a demon
---@return integer[]
function smtvv.party_data.GetNkmSkillList(Data, IsNahobino) end

---Tells how many skill slots a demon has by itself.
---@param NkmIndex integer the demon's place in the party's data, 0 to 29
---@return integer
function smtvv.party_data.GetNkmSkillSlot(NkmIndex) end

---Tells how many skill slots the Miracles give demons: 4 to 8 (Miracles 51 to 54).
---@return integer
function smtvv.party_data.GetNkmSkillSlotNum() end

---Lists a demon's twelve potentials in the order of `E_SKILL_TEKISEI_CATEGORY`.
---@param Data table from `GetNkmData`
---@param IsNahobino boolean false for a demon
---@return integer[]
function smtvv.party_data.GetNkmSkillTekisei(Data, IsNahobino) end

---Answers 1 whatever the demon knows.
---@param NkmIndex integer the demon's place in the party's data, 0 to 29
---@return integer
function smtvv.party_data.GetNkmSkillValidNum(NkmIndex) end

---Tells a demon's innate skill.
---@param InNkmIndex integer the demon's place in the party's data, 0 to 29
---@return integer
function smtvv.party_data.GetNkmUniqueSkillId(InNkmIndex) end

---Lists the partners who are in the battle.
---@return E_PARTNER_ID[]
function smtvv.party_data.GetPartnerBattleUnitList() end

---Gives everything about a partner, a person who fights beside the party.
---@param partnerID E_PARTNER_ID
---@return table
function smtvv.party_data.GetPartnerData(partnerID) end

---Tells how much Macca the party has.
---@return integer
function smtvv.party_data.GetPartyMakka() end

---Tells the most Macca the party can have: 99,999,999.
---@return integer
function smtvv.party_data.GetPartyMakkaMax() end

---Tells how much skill source the party has, a currency this version of the game does not show.
---@return integer
function smtvv.party_data.GetPartySkillSource() end

---Tells one of the Nahobino's final stats, or their highest HP or MP.
---@param InType E_ABILITYNAME_TYPE
---@return integer
function smtvv.party_data.GetPlayerAbilityDataByAbilityName(InType) end

---Tells the skill a player form learns by itself at a level, or 0.
---@param playerType E_PLAYER_TYPE the Nahobino, the human or Aogami
---@param playerLevel integer
---@return integer
function smtvv.party_data.GetPlayerAddGetSkill(playerType, playerLevel) end

---Lists the skills a player form learns by itself at a level.
---@param playerType E_PLAYER_TYPE the Nahobino, the human or Aogami
---@param Level integer the level
---@return table[]
function smtvv.party_data.GetPlayerAddGetSkillArray(playerType, Level) end

---Tells how many slots a player form has for automatic skills, at least 1.
---@param playerType E_PLAYER_TYPE the Nahobino, the human or Aogami
---@return integer
function smtvv.party_data.GetPlayerAutoSkillSlot(playerType) end

---Tells how much more a player form can gain in a potential.
---@param InType integer 1 for the limit itself, 0 for what is left up to it
---@param playerType E_PLAYER_TYPE the Nahobino, the human or Aogami
---@param Type E_SKILL_TEKISEI_CATEGORY
---@return integer
function smtvv.party_data.GetPlayerBuildSkillTekiseiMax(InType, playerType, Type) end

---Gives everything about a player form: level, HP, stats, skills, resistances, potentials, names.
---@param playerType E_PLAYER_TYPE the Nahobino, the human or Aogami
---@return table
function smtvv.party_data.GetPlayerData(playerType) end

---Tells how much more a demon can gain in a potential.
---@param InNkmIndex integer the demon's place in the party's data, 0 to 29
---@param InType integer 1 for the limit itself, 0 for what is left up to it
---@param Type E_SKILL_TEKISEI_CATEGORY
---@return integer
function smtvv.party_data.GetPlayerDevilBuildSkillTekiseiMax(InNkmIndex, InType, Type) end

---Tells which demon is at one of the three battle places.
---@param args32Index integer the battle place, 0 to 2
---@return integer
function smtvv.party_data.GetPlayerDevilIndexAfterBattle(args32Index) end

---Tells a skill potential of a demon.
---@param nakamaIndex integer the demon's place in the party's data, 0 to 29
---@param Type E_SKILL_TEKISEI_CATEGORY
---@param InKind integer 1 for the whole potential, 0 for the gained part
---@return integer
function smtvv.party_data.GetPlayerDevilSkillTekisei(nakamaIndex, Type, InKind) end

---Tells a player form's HP.
---@param playerType E_PLAYER_TYPE the Nahobino, the human or Aogami
---@return integer
function smtvv.party_data.GetPlayerHP(playerType) end

---Tells a player form's level.
---@param playerType E_PLAYER_TYPE the Nahobino, the human or Aogami
---@return integer
function smtvv.party_data.GetPlayerLevel(playerType) end

---Tells the MAG gauge's value.
---@return integer
function smtvv.party_data.GetPlayerMAGGauge() end

---Tells the MAG gauge's highest value, 100 for each bar.
---@return integer
function smtvv.party_data.GetPlayerMAGGaugeMax() end

---Tells how many full bars the MAG gauge holds.
---@return integer
function smtvv.party_data.GetPlayerMAGGaugeStockNum() end

---Tells a player form's MP.
---@param playerType E_PLAYER_TYPE the Nahobino, the human or Aogami
---@return integer
function smtvv.party_data.GetPlayerMP(playerType) end

---Tells how much experience a player form needs from its level to the next; 0 at the highest.
---@param playerType E_PLAYER_TYPE the Nahobino, the human or Aogami
---@return integer
function smtvv.party_data.GetPlayerNextExp(playerType) end

---Tells how much experience the Nahobino needs from a level to the next. [What a level costs](https://mugenrei.com/infinifusion/#/game/rules/level-up?id=what-a-level-costs).
---@param Level integer the level
---@return integer
function smtvv.party_data.GetPlayerNextExp_Level(Level) end

---Tells the place of the Nahobino's panel among the four in a battle.
---@return integer
function smtvv.party_data.GetPlayerPanelPositionInBattle() end

---Tells the MP a skill costs a player form, with its potentials.
---@param playerType E_PLAYER_TYPE the Nahobino, the human or Aogami
---@param SkillId integer the skill's number
---@return integer
function smtvv.party_data.GetPlayerSkillCost(playerType, SkillId) end

---Tells how many skill slots a player form's data has, at least 4.
---@param playerType E_PLAYER_TYPE the Nahobino, the human or Aogami
---@return integer
function smtvv.party_data.GetPlayerSkillSlot(playerType) end

---Tells how many skill slots the Miracles give the Nahobino: 4 to 8 (Miracles 61 to 64).
---@return integer
function smtvv.party_data.GetPlayerSkillSlotNum() end

---Tells a skill potential of the Nahobino.
---@param Type E_SKILL_TEKISEI_CATEGORY
---@param InKind integer 1 for the whole potential, 0 for the gained part
---@return integer
function smtvv.party_data.GetPlayerSkillTekisei(Type, InKind) end

---Counts the skills a player form knows.
---@param playerType E_PLAYER_TYPE the Nahobino, the human or Aogami
---@return integer
function smtvv.party_data.GetPlayerSkillValidNum(playerType) end

---Tells the Nahobino's union level.
---@return integer
function smtvv.party_data.GetPlayerUnionLevel() end

---Tells the Nahobino's innate skill.
---@return integer
function smtvv.party_data.GetPlayerUniqueSkillId() end

---Tells how many levels a player form's experience is enough for right now.
---@param Type E_PLAYER_TYPE
---@return integer
function smtvv.party_data.GetPlayerUpLevel(Type) end

---Turns a kind's resistance to an element into a number to sort by: blocking, draining and repelling come first.
---@param InDevilId integer the kind of demon, by its number
---@param InType integer the element, as the number of `E_ATTRIBUTE_TYPE`
---@return integer
function smtvv.party_data.GetPriorityOfDefenceAishou(InDevilId, InType) end

---Tells how many stat points the Nahobino would get back.
---@return integer
function smtvv.party_data.GetReassignablePlayerParamPoint() end

---Tells how many skill slots Tao and Yoko have: 8.
---@return integer
function smtvv.party_data.GetScenarioDevilSkillSlotNum() end

---Tells how many battles Tao or Yoko won with the party.
---@param shiseijo E_SHISEIJO
---@return integer
function smtvv.party_data.GetShiseijoWinCount(shiseijo) end

---Counts Tao and Yoko in the party.
---@return integer
function smtvv.party_data.GetShiseijyoNum() end

---Tells how far a potential goes: 9, or 5 for support and healing.
---@param InCategory E_SKILL_TEKISEI_CATEGORY
---@param InLimitType integer 1 for the highest, 0 for the lowest (-9 or -5)
---@return integer
function smtvv.party_data.GetSkillTekiseiLimitByCategory(InCategory, InLimitType) end

---Tells how strong a skill gets through a potential, in percent.
---@param SkillTekisei integer[] all twelve potentials, as `GetNkmSkillTekisei` gives them; with fewer it answers 100
---@param SkillId integer the skill's number
---@param eCategory E_SKILL_TEKISEI_CATEGORY
---@param eEftType integer which of the potential's effects is asked for (strength, cost, …)
---@return integer
function smtvv.party_data.GetSkillTekiseiParameter(SkillTekisei, SkillId, eCategory, eEftType) end

---Tells which order is chosen in a sort window.
---@param Type integer which sort window
---@return integer
function smtvv.party_data.getSotrWindowIndex(Type) end

---Tells whether a sort window orders upwards or downwards.
---@param sortType integer which sort window
---@return integer
function smtvv.party_data.getSotrWindowOrder(sortType) end

---Tells how many demons fit into the stock now. The Miracles of the Divine Garrison raise it.
---@return integer
function smtvv.party_data.GetStockMax() end

---Tells how many demons there is room for at most: 30.
---@return integer
function smtvv.party_data.GetStockMaxEnum() end

---Tells which demon is at a place of the stock's order.
---@param InIndex integer the place in the order, from 0
---@return integer
function smtvv.party_data.GetStockNkmIndex(InIndex) end

---Tells how many fighting demons have the innate skill that shortens the wait for relics, and how much it shortens it.
---@return integer OutCharaNum
---@return integer OutSkillValue
function smtvv.party_data.GetUniquSkillInfoReductionRelicCollectionTime() end

---Tells how full the Magatsuhi gauge is.
---@return integer
function smtvv.party_data.GetUpliftingGauge() end

---Adds one to the battles Tao or Yoko won with the party, up to 999.
---@param shiseijo E_SHISEIJO
function smtvv.party_data.IncShiseijoWinCount(shiseijo) end

---Tells whether Aogami is there: the flag `sflag0003_no_exist_aogami` is not set.
---@return boolean
function smtvv.party_data.IsAogamiExist() end

---Tells whether a demon is one of the bonus demons, which have all eight skill slots.
---@param NkmIndex integer the demon's place in the party's data, 0 to 29
---@return boolean
function smtvv.party_data.IsBonusDevil(NkmIndex) end

---Tells whether the human is there: the flag `sflag0002_no_exist_boy` is not set.
---@return boolean
function smtvv.party_data.IsBoyExist() end

---Tells whether the player is the human with Aogami beside them, still two people.
---@return boolean
function smtvv.party_data.IsDouble() end

---Tells whether a list of kinds has everyone a Magatsuhi skill needs. True for a skill that needs nobody.
---@param SkillId integer the skill's number
---@param devilIdList integer[] the kinds that are there
---@param useDevilId integer the kind that would use it
---@return boolean
function smtvv.party_data.IsEnableMultiMagatsuhiSkillByDevilIdList(SkillId, devilIdList, useDevilId) end

---Tells whether the demons that must be together for a Magatsuhi skill are fighting. True for a skill that needs nobody.
---@param SkillId integer the skill's number
---@param useDevilId integer the kind that would use it
---@param checkDead boolean true also asks that they are alive
---@return boolean
function smtvv.party_data.IsEnableMultiMagatsuhiSkillByPartyData(SkillId, useDevilId, checkDead) end

---Tells whether the party has a demon of a kind.
---@param DevilID integer the kind of demon, by its number
---@return boolean
function smtvv.party_data.IsEntryNkm(DevilID) end

---Tells whether a copy of Tao or Yoko was kept.
---@param shiseijo E_SHISEIJO
---@return boolean
function smtvv.party_data.IsExistShiseijoBackupData(shiseijo) end

---Tells whether a demon in the party is a guest of the story, such as Yoko or Hayataro.
---@param NkmIndex integer the demon's place in the party's data, 0 to 29
---@return boolean
function smtvv.party_data.IsGuest(NkmIndex) end

---Tells whether the player is the Nahobino now, and not the human or Aogami.
---@return boolean
function smtvv.party_data.IsNahobino() end

---Tells whether a kind is Tao or Yoko, who have all eight skill slots.
---@param DevilID integer the kind of demon, by its number
---@return boolean
function smtvv.party_data.IsScenarioSkillSlotDevil(DevilID) end

---Tells whether a demon in the party is Tao or Yoko, who have all eight skill slots.
---@param NkmIndex integer the demon's place in the party's data, 0 to 29
---@return boolean
function smtvv.party_data.IsScenarioSkillSlotNkm(NkmIndex) end

---Tells whether a kind is Tao Isonokami in her demon form (365).
---@param InDevilId integer the kind of demon, by its number
---@return boolean
function smtvv.party_data.IsShiseijyoTao(InDevilId) end

---Tells whether a demon in the party is Tao Isonokami in her demon form (kind 365).
---@param NkmIndex integer the demon's place in the party's data, 0 to 29
---@return boolean
function smtvv.party_data.IsShiseijyoTaoByNkmIndex(NkmIndex) end

---Tells whether a kind is Yoko Hiromine in her demon form (366).
---@param InDevilId integer the kind of demon, by its number
---@return boolean
function smtvv.party_data.IsShiseijyoYoko(InDevilId) end

---Tells whether a demon in the party is Yoko Hiromine in her demon form (kind 366).
---@param NkmIndex integer the demon's place in the party's data, 0 to 29
---@return boolean
function smtvv.party_data.IsShiseijyoYokoByNkmIndex(NkmIndex) end

---Tells whether a place in the stock's order has a demon.
---@param entryIndex integer the place in the order, from 0
---@return boolean
function smtvv.party_data.IsValidNkmEntryList(entryIndex) end

---Gives back the copy that was kept of a guest.
---@param DevilID integer the kind of demon, by its number
---@return boolean
---@return table outGuestData
function smtvv.party_data.LoadGuestParameter(DevilID) end

---Makes the data of the two partners. The game does it as it starts.
function smtvv.party_data.MakeupPartnerData() end

---Adds to the count of battles a demon fought in, which its loyalty comes from. At most 100.
---@param NkmIndex integer the demon's place in the party's data, 0 to 29
---@param Add integer
function smtvv.party_data.NkmAddBtlEntryCnt(NkmIndex, Add) end

---Empties the whole party. The game's debug starts of a quest do this first.
function smtvv.party_data.NkmDataClearAll() end

---Fills a place with a new demon of a kind: its level, stats and skills as the game has them.
---@param NkmIndex integer the demon's place in the party's data, 0 to 29
---@param DevilID integer the kind of demon, by its number
---@param initType E_NKM_INIT_TYPE `"E_NKM_INIT_TYPE_FIRST_INIT"` for a new demon, `"E_NKM_INIT_TYPE_NKM_BOOK"` for one from the Compendium, `"E_NKM_INIT_TYPE_CLEAR"` to empty the place
---@param isOriginalSummon boolean false, as the game does it
function smtvv.party_data.NkmDataInit(NkmIndex, DevilID, initType, isOriginalSummon) end

---Sets or clears one of a demon's marks. Mark 2 is "fights".
---@param NkmIndex integer the demon's place in the party's data, 0 to 29
---@param Value integer
---@param sw boolean
function smtvv.party_data.NkmDataSetGlobalFlag(NkmIndex, Value, sw) end

---Tells how far a stat of a demon is from 999, with what its skills add.
---@param NkmIndex integer the demon's place in the party's data, 0 to 29
---@param Type E_ABILITY_TYPE
---@return integer
function smtvv.party_data.NkmGetAbilityBlank(NkmIndex, Type) end

---Tells how far a stat of a demon is from 999, counting only its own and what it gained.
---@param NkmIndex integer the demon's place in the party's data, 0 to 29
---@param Type E_ABILITY_TYPE
---@return integer
function smtvv.party_data.NkmGetAbilityBlankNoApply(NkmIndex, Type) end

---Raises a demon's level, with the stats of the new levels.
---@param NkmIndex integer the demon's place in the party's data, 0 to 29
---@param lvUp integer how many levels
function smtvv.party_data.NkmGrowUp(NkmIndex, lvUp) end

---Tells whether a number can be a demon's place: 0 to 29.
---@param NkmIndex integer the demon's place in the party's data, 0 to 29
---@return boolean
function smtvv.party_data.NkmIndexIsValid(NkmIndex) end

---Tells whether a demon is in the battle party.
---@param NkmIndex integer the demon's place in the party's data, 0 to 29
---@return boolean
function smtvv.party_data.NkmIsBattleUnit(NkmIndex) end

---Tells whether a demon knows a skill.
---@param NkmIndex integer the demon's place in the party's data, 0 to 29
---@param SkillId integer the skill's number
---@return boolean
function smtvv.party_data.NkmIsHaveSkill(NkmIndex, SkillId) end

---Tells whether a demon may use a skill at all. Another kind's own skill is not for it.
---@param NkmIndex integer the demon's place in the party's data, 0 to 29
---@param SkillId integer the skill's number
---@return boolean
function smtvv.party_data.NkmIsUseableSkill(NkmIndex, SkillId) end

---Raises one stat of a demon, as an Incense does.
---@param NkmIndex integer the demon's place in the party's data, 0 to 29
---@param Type E_ABILITY_TYPE
---@param Point integer how much; the stat stops at 999
---@return boolean
function smtvv.party_data.NkmParamBuildUp(NkmIndex, Type, Point) end

---Sets the count of battles a demon fought in, which its loyalty comes from. At most 100.
---@param NkmIndex integer the demon's place in the party's data, 0 to 29
---@param Val integer
function smtvv.party_data.NkmSetBtlEntryCnt(NkmIndex, Val) end

---It would set a demon's loyalty, but it does nothing in the retail game. Loyalty comes from the battles fought.
---@param NkmIndex integer the demon's place in the party's data, 0 to 29
---@param Level integer the level
function smtvv.party_data.NkmSetFriendshipLv(NkmIndex, Level) end

---Teaches a demon a skill, in the first slot that is free.
---@param NkmIndex integer the demon's place in the party's data, 0 to 29
---@param SkillId integer the skill's number
---@param learnType E_LEARN_SKILL_TYPE
---@return boolean
function smtvv.party_data.NkmSkillGet(NkmIndex, SkillId, learnType) end

---Gives a guest's data back at the level it would have now: a guest who comes back has levelled with the Nahobino.
---@param NkmIndex integer the demon's place in the party's data, 0 to 29
---@return table NkmData
function smtvv.party_data.OffsetGuestLevel(NkmIndex) end

---Sets or clears one of a partner's marks.
---@param partnerID E_PARTNER_ID
---@param Value integer
---@param sw boolean
function smtvv.party_data.PartnerDataSetGlobalFlag(partnerID, Value, sw) end

---Tells whether a partner (a person who fights beside the party) is in the battle.
---@param partnerID E_PARTNER_ID
---@return boolean
function smtvv.party_data.PartnerIsBattleUnit(partnerID) end

---Heals everyone in the party: full HP and MP, no ailments, the fallen stand up. The Leyline Founts and the story use it.
function smtvv.party_data.PartyAllCure() end

---Puts a player form at a level, from level 1 up, as if it had gained each one.
---@param playerType E_PLAYER_TYPE the Nahobino, the human or Aogami
---@param Level integer the level
---@param isAutoParamUp boolean true also spends the stat points of the levels
function smtvv.party_data.PayerForceSpecifiedLevel(playerType, Level, isAutoParamUp) end

---Tells how far a stat of a player form is from 999, with what its skills add.
---@param playerType E_PLAYER_TYPE the Nahobino, the human or Aogami
---@param Type E_ABILITY_TYPE
---@return integer
function smtvv.party_data.PlayerGetAbilityBlank(playerType, Type) end

---Tells how far a stat of a player form is from 999, counting only its own and what it gained.
---@param playerType E_PLAYER_TYPE the Nahobino, the human or Aogami
---@param Type E_ABILITY_TYPE
---@return integer
function smtvv.party_data.PlayerGetAbilityBlankNoApply(playerType, Type) end

---Raises a player form's level.
---@param playerType E_PLAYER_TYPE the Nahobino, the human or Aogami
---@param lvUp integer how many levels
---@param isAutoParamUp boolean true also spends the stat points of the new levels
function smtvv.party_data.PlayerGrowUp(playerType, lvUp, isAutoParamUp) end

---Adds to a player form's own stats and works them out again.
---@param playerType E_PLAYER_TYPE the Nahobino, the human or Aogami
---@param addAbil table how much to add to each stat
function smtvv.party_data.PlayerGrowUp_Param(playerType, addAbil) end

---Tells whether a player form knows a skill.
---@param playerType E_PLAYER_TYPE the Nahobino, the human or Aogami
---@param SkillId integer the skill's number
---@return boolean
function smtvv.party_data.PlayerIsHaveSkill(playerType, SkillId) end

---Tells whether a player form may use a skill at all. A demon's own skill is not for them.
---@param playerType E_PLAYER_TYPE the Nahobino, the human or Aogami
---@param SkillId integer the skill's number
---@return boolean
function smtvv.party_data.PlayerIsUseableSkill(playerType, SkillId) end

---Sets the experience of the player's forms to what their level needs.
function smtvv.party_data.PlayerLevelExpSync() end

---Raises one stat of a player form without spending points, as a Balm does.
---@param playerType E_PLAYER_TYPE the Nahobino, the human or Aogami
---@param Type E_ABILITY_TYPE
---@param Point integer how much; the stat stops at 999
---@return boolean
function smtvv.party_data.PlayerParamBuildUp(playerType, Type, Point) end

---Spends a player form's free stat points on one stat.
---@param playerType E_PLAYER_TYPE the Nahobino, the human or Aogami
---@param Type E_ABILITY_TYPE
---@param Point integer how many; the stat stops at 999
---@return boolean
function smtvv.party_data.PlayerParamPointUp(playerType, Type, Point) end

---Puts a player form back to level 1 with the stats of that level and no experience.
---@param playerType E_PLAYER_TYPE the Nahobino, the human or Aogami
function smtvv.party_data.PlayerSetLevelOne(playerType) end

---Teaches a player form a skill, in the first slot that is free.
---@param playerType E_PLAYER_TYPE the Nahobino, the human or Aogami
---@param SkillId integer the skill's number
---@param learnType E_LEARN_SKILL_TYPE
---@return boolean
function smtvv.party_data.PlayerSkillGet(playerType, SkillId, learnType) end

---Numbers the party's demons again in the order they joined.
---@return boolean
function smtvv.party_data.ReBuildGlobalEntryId() end

---Removes a demon from the party for good.
---@param NkmIndex integer the demon's place in the party's data, 0 to 29
function smtvv.party_data.RemoveNkm(NkmIndex) end

---Removes the demon of a kind from the party for good. The story uses it when a guest leaves.
---@param DevilID integer the kind of demon, by its number
function smtvv.party_data.RemoveNkmByDevilID(DevilID) end

---Removes a demon for good and leaves its battle place empty, without moving the others.
---@param NkmIndex integer the demon's place in the party's data, 0 to 29
function smtvv.party_data.RemoveNkmFixedBattleIndex(NkmIndex) end

---Removes a demon from the party for good, as dismissing it in the menu does.
---@param NkmIndex integer the demon's place in the party's data, 0 to 29
---@return boolean
function smtvv.party_data.RemoveNkmInCamp(NkmIndex) end

---Starts the numbers `GetGlobalEntryId` gives at 0 again.
---@return boolean
function smtvv.party_data.ResetGlobalEntryId() end

---Gives every demon the innate skill of its kind again.
function smtvv.party_data.ResetPartyUniqueSkill() end

---Gives the Nahobino back the stat points they spent: their stats become those of their level.
function smtvv.party_data.ResetPlayerGrowUp_Param() end

---Empties one of the three battle places and takes the mark from its demon.
---@param args32Index integer the battle place, 0 to 2
---@param args32NakamaIndex integer the demon there, or -1
function smtvv.party_data.ResetSetPlayerDevilIndexAfterBattle(args32Index, args32NakamaIndex) end

---Takes a demon out of the battle places and back to the stock.
---@param InNkmIndex integer the demon's place in the party's data, 0 to 29
---@return boolean
function smtvv.party_data.ReturnStockNkm(InNkmIndex) end

---Keeps a copy of a guest in the party, so the guest comes back with the same level and skills.
---@param NkmIndex integer the demon's place in the party's data, 0 to 29
function smtvv.party_data.SaveGuestParameter(NkmIndex) end

---Keeps a copy of a guest's data, so the guest comes back with the same level and skills.
---@param NkmData table
function smtvv.party_data.SaveGuestParameterbyNkmData(NkmData) end

---Keeps a copy of Tao and Yoko as they are, for when they come back. The game does it as it starts a new save.
function smtvv.party_data.SaveShiseijoParameterAll() end

---Changes who the player is: the human, Aogami or the Nahobino.
---@param mainHero E_HERO_KIND
function smtvv.party_data.SetMainHero(mainHero) end

---Marks a demon as fighting or not. Three can fight.
---@param NkmIndex integer the demon's place in the party's data, 0 to 29
---@param sw boolean true marks it, false takes the mark away
---@return boolean
function smtvv.party_data.SetNkmBattleUnit(NkmIndex, sw) end

---Puts a demon in the first empty battle place, or takes it out of the battle places.
---@param NkmIndex integer the demon's place in the party's data, 0 to 29
---@param sw boolean true puts it in, false takes it out
---@return boolean
function smtvv.party_data.SetNkmBattleUnitBlank(NkmIndex, sw) end

---Sets all of a demon's ailments at once.
---@param NkmIndex integer the demon's place in the party's data, 0 to 29
---@param bst integer a sum of bits, one for each `E_BAD_STATUS`; 0 is healthy
function smtvv.party_data.SetNkmBst(NkmIndex, bst) end

---Sets how well a demon resists an element.
---@param NkmIndex integer the demon's place in the party's data, 0 to 29
---@param Type E_ATTRIBUTE_TYPE
---@param Value integer 100 is normal, 125 weak, 50 resists, 0 blocks (see `GetNkmDefenceAishou`)
function smtvv.party_data.SetNkmDeffenceAishou(NkmIndex, Type, Value) end

---Sets a demon's HP and MP.
---@param NkmIndex integer the demon's place in the party's data, 0 to 29
---@param Hp integer
---@param Mp integer
function smtvv.party_data.SetNkmHPMP(NkmIndex, Hp, Mp) end

---Puts a skill in one of a demon's skill slots.
---@param NkmIndex integer the demon's place in the party's data, 0 to 29
---@param skillSlot integer 0 to 7; from 8 on nothing happens
---@param SkillId integer the skill's number
---@param learnType E_LEARN_SKILL_TYPE `"E_LEARN_SKILL_DEFAULT"`, as the game does it
function smtvv.party_data.SetNkmSkill(NkmIndex, skillSlot, SkillId, learnType) end

---Sets a demon's own skill potential.
---@param NkmIndex integer the demon's place in the party's data, 0 to 29
---@param Type E_SKILL_TEKISEI_CATEGORY
---@param Value integer -9 to 9, or -5 to 5 for support and healing; anything else changes nothing
function smtvv.party_data.SetNkmSkillTekisei(NkmIndex, Type, Value) end

---Marks a partner (a person who fights beside the party) as fighting or not.
---@param partnerID E_PARTNER_ID
---@param sw boolean true marks them, false takes the mark away
function smtvv.party_data.SetPartnerBattleUnit(partnerID, sw) end

---Sets the party's Macca.
---@param Makka integer
function smtvv.party_data.SetPartyMakka(Makka) end

---Sets one of a player form's five own stats.
---@param playerType E_PLAYER_TYPE the Nahobino, the human or Aogami
---@param Type E_PARAM_TYPE
---@param Value integer
function smtvv.party_data.SetPlayerAbility(playerType, Type, Value) end

---Sets all of a player form's ailments at once.
---@param playerType E_PLAYER_TYPE the Nahobino, the human or Aogami
---@param bst integer a sum of bits, one for each `E_BAD_STATUS`; 0 is healthy
function smtvv.party_data.SetPlayerBst(playerType, bst) end

---Sets a skill potential a player form has gained; more than the limit is cut.
---@param playerType E_PLAYER_TYPE the Nahobino, the human or Aogami
---@param Type E_SKILL_TEKISEI_CATEGORY
---@param Value integer -9 to 9, or -5 to 5 for support and healing
function smtvv.party_data.SetPlayerBuildSkillTekisei(playerType, Type, Value) end

---Sets how well a player form resists an element.
---@param playerType E_PLAYER_TYPE the Nahobino, the human or Aogami
---@param Type E_ATTRIBUTE_TYPE
---@param Value integer 100 is normal, 125 weak, 50 resists, 0 blocks (see `GetNkmDefenceAishou`)
function smtvv.party_data.SetPlayerDeffenceAishou(playerType, Type, Value) end

---Sets a skill potential a demon has gained.
---@param nakamaIndex integer the demon's place in the party's data, 0 to 29
---@param Type E_SKILL_TEKISEI_CATEGORY
---@param Value integer -9 to 9, or -5 to 5 for support and healing; more is cut to that
function smtvv.party_data.SetPlayerDevilBuildSkillTekisei(nakamaIndex, Type, Value) end

---Puts a demon at one of the three battle places and marks it as fighting.
---@param args32Index integer the battle place, 0 to 2
---@param args32NakamaIndex integer the demon's place in the party's data, 0 to 29
function smtvv.party_data.SetPlayerDevilIndexAfterBattle(args32Index, args32NakamaIndex) end

---Sets a player form's HP and MP.
---@param playerType E_PLAYER_TYPE the Nahobino, the human or Aogami
---@param Hp integer
---@param Mp integer
function smtvv.party_data.SetPlayerHPMP(playerType, Hp, Mp) end

---Sets the MAG gauge, from 0 to 100 for each bar it holds.
---@param Value integer
function smtvv.party_data.SetPlayerMAGGauge(Value) end

---Sets how many full bars the MAG gauge holds, at most 4.
---@param Value integer
function smtvv.party_data.SetPlayerMAGGaugeStockNum(Value) end

---Sets a player form's name.
---@param playerType E_PLAYER_TYPE the Nahobino, the human or Aogami
---@param Name string
function smtvv.party_data.SetPlayerName(playerType, Name) end

---Sets the place of the Nahobino's panel among the four in a battle.
---@param args32Index integer
function smtvv.party_data.SetPlayerPanelPositionInBattle(args32Index) end

---Puts a skill in a skill slot of a player form.
---@param playerType E_PLAYER_TYPE the Nahobino, the human or Aogami
---@param skillSlot integer 0 to 7
---@param SkillId integer the skill's number
---@param learnType E_LEARN_SKILL_TYPE `"E_LEARN_SKILL_DEFAULT"`, as the game does it
function smtvv.party_data.SetPlayerSkill(playerType, skillSlot, SkillId, learnType) end

---Sets a skill potential a player form has gained.
---@param playerType E_PLAYER_TYPE the Nahobino, the human or Aogami
---@param Type E_SKILL_TEKISEI_CATEGORY
---@param Value integer -9 to 9, or -5 to 5 for support and healing; anything else changes nothing
function smtvv.party_data.SetPlayerSkillTekisei(playerType, Type, Value) end

---Sets the Nahobino's union level, at most 4.
---@param Value integer
function smtvv.party_data.SetPlayerUnionLevel(Value) end

---Sets how many battles Tao or Yoko won with the party, from 0 to 999.
---@param shiseijo E_SHISEIJO
---@param Value integer
function smtvv.party_data.SetShiseijoWinCount(shiseijo, Value) end

---Remembers which order is chosen in a sort window.
---@param Type integer which sort window
---@param Index integer the chosen line
function smtvv.party_data.setSotrWindowIndex(Type, Index) end

---Remembers whether a sort window orders upwards or downwards.
---@param sprtType integer which sort window
---@param order integer
function smtvv.party_data.setSotrWindowOrder(sprtType, order) end

---Sets how many demons the stock holds.
---@param InStockMax integer how many; the game never has more than 30
---@return boolean
function smtvv.party_data.SetStockMax(InStockMax) end

---Puts a demon at a place of the stock's order.
---@param InIndex integer the place in the order, from 0
---@param InNkmIndex integer the demon's place in the party's data, 0 to 29
---@return boolean
function smtvv.party_data.SetStockNkmIndex(InIndex, InNkmIndex) end

---Closes the gaps in the order of the stock: demons move up into empty places.
function smtvv.party_data.SortEntryNkmList() end

---Marks a demon as fighting, so it takes a battle place.
---@param InNkmIndex integer the demon's place in the party's data, 0 to 29
---@return boolean
function smtvv.party_data.SummonBattleNkm(InNkmIndex) end

---Fills the three battle places again with the demons that are marked as fighting.
function smtvv.party_data.UpdateBtlNkmIndexArray() end

---Works out a demon's stats again: its own, what it gained and what its skills add.
---@param NkmIndex integer the demon's place in the party's data, 0 to 29
function smtvv.party_data.UpdateNkmParam(NkmIndex) end

---Works out a player form's stats again: its own, what it gained and what its skills add.
---@param playerType E_PLAYER_TYPE the Nahobino, the human or Aogami
function smtvv.party_data.UpdatePlayerParam(playerType) end
