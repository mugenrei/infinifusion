---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Skills
---@class smtvv.skill_data
---@field GetMagatsuhiSkillIdByGroupId GameFunction
---@field GetMagatsuhiSkillIdByPlayer GameFunction
---@field GetMultiDevilMagatsuhiSkillData GameFunction
---@field GetMultiDevilMagatsuhiSkillNkmNum GameFunction
---@field GetSkillAutoEruptData GameFunction
---@field GetSkillAutoEruptExtraEffectValue GameFunction
---@field GetSkillBaseData GameFunction
---@field GetSkillEffectName GameFunction
---@field GetSkillExtraEffectValue GameFunction
---@field GetSkillHelp GameFunction
---@field GetSkillIconIdBySkillId GameFunction
---@field GetSkillIconPriority GameFunction
---@field GetSkillIdMax GameFunction
---@field GetSkillInfoMessData GameFunction
---@field GetSkillInfoMessText GameFunction
---@field GetSkillName GameFunction
---@field GetSkillTekiseiCategory GameFunction
---@field GetSkillUniqueType GameFunction
---@field GetSkillUniqueValue GameFunction
---@field GetUtsusemiSortSkillIdPriority GameFunction
---@field IsItPossibletoDisplayToCost GameFunction
---@field IsMagatsuhiSkill GameFunction
---@field IsSkillAutoEruptUnique GameFunction
---@field SkillAutoEruptGetExtraEffects GameFunction
---@field SkillAutoEruptGetValue_Attr GameFunction
---@field SkillAutoEruptGetValue_BstRate GameFunction
---@field SkillAutoEruptGetValue_ClenchingType GameFunction
---@field SkillAutoEruptGetValue_EruptType GameFunction
---@field SkillAutoEruptGetValue_Kantuu GameFunction
---@field SkillAutoEruptIsHaveExtraEffect GameFunction
---@field SkillBaseDataGetValue_AbsorbHpRate GameFunction
---@field SkillBaseDataGetValue_AbsorbMpRate GameFunction
---@field SkillBaseDataGetValue_Area GameFunction
---@field SkillBaseDataGetValue_AtkAttr GameFunction
---@field SkillBaseDataGetValue_AtkAttrTArray GameFunction
---@field SkillBaseDataGetValue_AtkNum GameFunction
---@field SkillBaseDataGetValue_AtkNumMax GameFunction
---@field SkillBaseDataGetValue_AtkVal GameFunction
---@field SkillBaseDataGetValue_Bst GameFunction
---@field SkillBaseDataGetValue_BstRate GameFunction
---@field SkillBaseDataGetValue_CriticalRate GameFunction
---@field SkillBaseDataGetValue_DeadEffect GameFunction
---@field SkillBaseDataGetValue_Icon GameFunction
---@field SkillBaseDataGetValue_ID GameFunction
---@field SkillBaseDataGetValue_IsDummy GameFunction
---@field SkillBaseDataGetValue_IsEnableShowSkillName GameFunction
---@field SkillBaseDataGetValue_IsEnableSkip GameFunction
---@field SkillBaseDataGetValue_IsKantuu GameFunction
---@field SkillBaseDataGetValue_IsMagatsuhiSkill GameFunction
---@field SkillBaseDataGetValue_Keishou GameFunction
---@field SkillBaseDataGetValue_LibCost GameFunction
---@field SkillBaseDataGetValue_LibEntry GameFunction
---@field SkillBaseDataGetValue_Limited GameFunction
---@field SkillBaseDataGetValue_Maka GameFunction
---@field SkillBaseDataGetValue_MasterCost GameFunction
---@field SkillBaseDataGetValue_MP GameFunction
---@field SkillBaseDataGetValue_NameSortID GameFunction
---@field SkillBaseDataGetValue_Raku GameFunction
---@field SkillBaseDataGetValue_Rank GameFunction
---@field SkillBaseDataGetValue_Rate GameFunction
---@field SkillBaseDataGetValue_RecBst GameFunction
---@field SkillBaseDataGetValue_RecRate GameFunction
---@field SkillBaseDataGetValue_RecType GameFunction
---@field SkillBaseDataGetValue_RecVal GameFunction
---@field SkillBaseDataGetValue_SkillSource GameFunction
---@field SkillBaseDataGetValue_Suku GameFunction
---@field SkillBaseDataGetValue_Taru GameFunction
---@field SkillBaseDataGetValue_TekiseiCategory GameFunction
---@field SkillBaseDataGetValue_TekiseiType GameFunction
---@field SkillBaseDataGetValue_TekiseiTypeArray GameFunction
---@field SkillBaseDataGetValue_Type GameFunction
---@field SkillBaseDataGetValue_UseScene GameFunction
---@field SkillBaseDataIsAIDSkill GameFunction
---@field SkillBaseDataIsHaveExtraEffect GameFunction
---@field SkillBaseDataIsRecome GameFunction
---@field SkillBaseDataIsRecoveryType GameFunction
---@field SkillBaseDataIsTargetAll GameFunction
---@field SkillBstToNormalBst GameFunction
---@field SkillGetNKMWhisperVal GameFunction
---@field SkillGetWhisperVal GameFunction
---@field SkillIDGetKind GameFunction
---@field SkillIsMasicalAttack GameFunction
---@field SkillIsPhysicalAttack GameFunction
---@field SkillIsUseCamp GameFunction
---@field SkillMasterIsMasterOn GameFunction
smtvv.skill_data = {}

---Tells the Magatsuhi skill of a race at a place.
---@param InGroupId integer the race's number
---@param InIndex integer the place, from 0
---@return integer
function smtvv.skill_data.GetMagatsuhiSkillIdByGroupId(InGroupId, InIndex) end

---Tells the Magatsuhi skill of the Nahobino at a place.
---@param InIndex integer the place, from 0
---@return integer
function smtvv.skill_data.GetMagatsuhiSkillIdByPlayer(InIndex) end

---Gives what a Magatsuhi skill for several demons asks for: the kinds, their traits, a Talisman.
---@param SkillId integer the skill's number
---@return table
function smtvv.skill_data.GetMultiDevilMagatsuhiSkillData(SkillId) end

---Tells how many demons a Magatsuhi skill for several needs; 0 for any other skill.
---@param SkillId integer the skill's number
---@return integer
function smtvv.skill_data.GetMultiDevilMagatsuhiSkillNkmNum(SkillId) end

---Gives everything about an automatic skill: the stats, resistances and chances it changes.
---@param ID integer the skill's number, 400 to 800
---@return table
function smtvv.skill_data.GetSkillAutoEruptData(ID) end

---Tells the number an automatic skill's extra effect works with.
---@param pData table from `GetSkillAutoEruptData`
---@param Type E_AUTO_SKILL_EXTRA_EFFECT
---@return integer
function smtvv.skill_data.GetSkillAutoEruptExtraEffectValue(pData, Type) end

---Gives everything about a skill that is used: MP, power, element, target, hits, ailments, effects.
---@param ID integer the skill's number
---@return table
function smtvv.skill_data.GetSkillBaseData(ID) end

---Gives the name of the effect the game shows when a skill is used, such as `sk_403`.
---@param ID integer the skill's number
---@return string
function smtvv.skill_data.GetSkillEffectName(ID) end

---Tells the number an extra effect works with, such as 180 percent for `"E_SKILL_EXTRA_EFFECT_BATKX2"`.
---@param Type E_SKILL_EXTRA_EFFECT
---@return integer
function smtvv.skill_data.GetSkillExtraEffectValue(Type) end

---Gives a skill's explanation in the player's language.
---@param ID integer the skill's number
---@return string
function smtvv.skill_data.GetSkillHelp(ID) end

---Tells which icon a skill has; automatic skills have 12.
---@param InSkillId integer the skill's number
---@return integer
function smtvv.skill_data.GetSkillIconIdBySkillId(InSkillId) end

---Gives the number lists sort skills by their icon with.
---@param InSkillId integer the skill's number
---@return integer
function smtvv.skill_data.GetSkillIconPriority(InSkillId) end

---Tells the highest skill number: 950, or more when a mod added skills.
---@return integer
function smtvv.skill_data.GetSkillIdMax() end

---Gives when and how a skill's message shows in battle.
---@param ID integer the skill's number
---@return table
function smtvv.skill_data.GetSkillInfoMessData(ID) end

---Gives a message a skill shows in battle, such as "Attack greatly up!".
---@param MessageID integer the message's number
---@param isMaster boolean true for the other list, which mastered skills use
---@return string
function smtvv.skill_data.GetSkillInfoMessText(MessageID, isMaster) end

---Gives a skill's name in the player's language.
---@param ID integer the skill's number
---@return string
function smtvv.skill_data.GetSkillName(ID) end

---Tells which potential counts for a skill.
---@param SkillId integer the skill's number
---@return E_SKILL_TEKISEI_CATEGORY
function smtvv.skill_data.GetSkillTekiseiCategory(SkillId) end

---Tells whose a skill is: everybody's, one kind of demon's, the player's, …
---@param ID integer the skill's number
---@return E_SKILL_UNIQUE_TYPE
function smtvv.skill_data.GetSkillUniqueType(ID) end

---Tells the kind of demon a skill belongs to, or -1.
---@param ID integer the skill's number
---@return integer
function smtvv.skill_data.GetSkillUniqueValue(ID) end

---Gives the number the Essence window sorts skills with.
---@param InSkillId integer the skill's number
---@return integer
function smtvv.skill_data.GetUtsusemiSortSkillIdPriority(InSkillId) end

---Tells whether a list shows an MP cost for a skill: not for automatic and Magatsuhi skills.
---@param InSkillId integer the skill's number
---@return boolean
function smtvv.skill_data.IsItPossibletoDisplayToCost(InSkillId) end

---Tells whether a skill is a Magatsuhi skill.
---@param InSkillId integer the skill's number
---@return boolean
function smtvv.skill_data.IsMagatsuhiSkill(InSkillId) end

---Tells whether an automatic skill is somebody's innate skill.
---@param ID integer the skill's number
---@return boolean
function smtvv.skill_data.IsSkillAutoEruptUnique(ID) end

---Lists the extra effects of an automatic skill.
---@param pData table from `GetSkillAutoEruptData`
---@return E_AUTO_SKILL_EXTRA_EFFECT[] list
function smtvv.skill_data.SkillAutoEruptGetExtraEffects(pData) end

---Reads `m_Attr` from an automatic skill's data: the element it works on.
---@param pData table from `GetSkillAutoEruptData`
---@return E_ATTRIBUTE_TYPE
function smtvv.skill_data.SkillAutoEruptGetValue_Attr(pData) end

---Reads `m_BstRate` from an automatic skill's data: by how much it raises the chance of ailments.
---@param pData table from `GetSkillAutoEruptData`
---@return integer
function smtvv.skill_data.SkillAutoEruptGetValue_BstRate(pData) end

---Reads `m_ClenchingType` from an automatic skill's data: how it survives a deadly hit.
---@param pData table from `GetSkillAutoEruptData`
---@return integer
function smtvv.skill_data.SkillAutoEruptGetValue_ClenchingType(pData) end

---Reads `m_EruptType` from an automatic skill's data: what it does to an element (resist, block, repel, drain, strengthen).
---@param pData table from `GetSkillAutoEruptData`
---@return E_AUTO_SKILL_EFT_TYPE
function smtvv.skill_data.SkillAutoEruptGetValue_EruptType(pData) end

---Reads `m_Kantuu` from an automatic skill's data: whether it makes attacks pierce.
---@param pData table from `GetSkillAutoEruptData`
---@return integer
function smtvv.skill_data.SkillAutoEruptGetValue_Kantuu(pData) end

---Tells whether an automatic skill has an extra effect.
---@param pData table from `GetSkillAutoEruptData`
---@param Value E_AUTO_SKILL_EXTRA_EFFECT
---@return boolean
function smtvv.skill_data.SkillAutoEruptIsHaveExtraEffect(pData, Value) end

---Reads `m_AbsorbHPRate` from a skill's data: the part of the damage it gives back as HP, in percent.
---@param pData table from `GetSkillBaseData`
---@return integer
function smtvv.skill_data.SkillBaseDataGetValue_AbsorbHpRate(pData) end

---Reads `m_AbsorbMPRate` from a skill's data: the part of the damage it gives back as MP, in percent.
---@param pData table from `GetSkillBaseData`
---@return integer
function smtvv.skill_data.SkillBaseDataGetValue_AbsorbMpRate(pData) end

---Reads `m_Target` from a skill's data: whom it can hit.
---@param pData table from `GetSkillBaseData`
---@return E_SKILL_TARGET
function smtvv.skill_data.SkillBaseDataGetValue_Area(pData) end

---Reads `m_AtkAttr` from a skill's data: its first element.
---@param pData table from `GetSkillBaseData`
---@return E_ATTRIBUTE_TYPE
function smtvv.skill_data.SkillBaseDataGetValue_AtkAttr(pData) end

---Reads `m_AtkAttr` from a skill's data: its elements.
---@param pData table from `GetSkillBaseData`
---@return E_ATTRIBUTE_TYPE[]
function smtvv.skill_data.SkillBaseDataGetValue_AtkAttrTArray(pData) end

---Reads `m_AtkNum` from a skill's data: how often it hits at least.
---@param pData table from `GetSkillBaseData`
---@return integer
function smtvv.skill_data.SkillBaseDataGetValue_AtkNum(pData) end

---Reads `m_AtkNumMax` from a skill's data: how often it hits at most.
---@param pData table from `GetSkillBaseData`
---@return integer
function smtvv.skill_data.SkillBaseDataGetValue_AtkNumMax(pData) end

---Reads `m_AtkVal` from a skill's data: its power.
---@param pData table from `GetSkillBaseData`
---@return number
function smtvv.skill_data.SkillBaseDataGetValue_AtkVal(pData) end

---Reads `m_Bst` from a skill's data: the ailments it causes, as a sum of bits.
---@param pData table from `GetSkillBaseData`
---@return integer
function smtvv.skill_data.SkillBaseDataGetValue_Bst(pData) end

---Reads `m_BstRate` from a skill's data: the chance of its ailment in percent.
---@param pData table from `GetSkillBaseData`
---@return integer
function smtvv.skill_data.SkillBaseDataGetValue_BstRate(pData) end

---Reads `m_CriticalRate` from a skill's data: its critical rate in percent.
---@param pData table from `GetSkillBaseData`
---@return integer
function smtvv.skill_data.SkillBaseDataGetValue_CriticalRate(pData) end

---Reads `m_DeadEffect` from a skill's data: how somebody it defeats falls.
---@param pData table from `GetSkillBaseData`
---@return integer
function smtvv.skill_data.SkillBaseDataGetValue_DeadEffect(pData) end

---Reads `m_Icon` from a skill's data: its icon.
---@param pData table from `GetSkillBaseData`
---@return integer
function smtvv.skill_data.SkillBaseDataGetValue_Icon(pData) end

---Reads `m_Id` from a skill's data: its number.
---@param pData table from `GetSkillBaseData`
---@return integer
function smtvv.skill_data.SkillBaseDataGetValue_ID(pData) end

---Reads `m_Id` from a skill's data: whether it is an unused entry.
---@param pData table from `GetSkillBaseData`
---@return boolean
function smtvv.skill_data.SkillBaseDataGetValue_IsDummy(pData) end

---Reads `m_EnableShowSkillName` from a skill's data: whether its name is shown when it is used.
---@param pData table from `GetSkillBaseData`
---@return boolean
function smtvv.skill_data.SkillBaseDataGetValue_IsEnableShowSkillName(pData) end

---Reads `m_EnableSkip` from a skill's data: whether its animation can be skipped.
---@param pData table from `GetSkillBaseData`
---@return boolean
function smtvv.skill_data.SkillBaseDataGetValue_IsEnableSkip(pData) end

---Reads `m_Kantuu` from a skill's data: whether it pierces.
---@param pData table from `GetSkillBaseData`
---@return boolean
function smtvv.skill_data.SkillBaseDataGetValue_IsKantuu(pData) end

---Reads `m_IsMagatsuhiSkill` from a skill's data: whether it is a Magatsuhi skill.
---@param pData table from `GetSkillBaseData`
---@return boolean
function smtvv.skill_data.SkillBaseDataGetValue_IsMagatsuhiSkill(pData) end

---Reads `m_Keishou` from a skill's data: whether fusion can hand it on.
---@param pData table from `GetSkillBaseData`
---@return integer
function smtvv.skill_data.SkillBaseDataGetValue_Keishou(pData) end

---Reads `m_LibCost` from a skill's data: its cost in the Compendium.
---@param pData table from `GetSkillBaseData`
---@return integer
function smtvv.skill_data.SkillBaseDataGetValue_LibCost(pData) end

---Reads `m_LibEntry` from a skill's data: whether it is entered in the Compendium.
---@param pData table from `GetSkillBaseData`
---@return integer
function smtvv.skill_data.SkillBaseDataGetValue_LibEntry(pData) end

---Reads `m_Limited` from a skill's data: who can use it, by its number in `E_SKILL_LIMITED`: 0, everybody, in every skill of the game.
---@param pData table from `GetSkillBaseData`
---@return E_SKILL_LIMITED
function smtvv.skill_data.SkillBaseDataGetValue_Limited(pData) end

---Reads `m_Maka` from a skill's data: by how many steps it changes magic.
---@param pData table from `GetSkillBaseData`
---@return integer
function smtvv.skill_data.SkillBaseDataGetValue_Maka(pData) end

---Reads `m_MasterCost` from a skill's data: what mastering it costs.
---@param pData table from `GetSkillBaseData`
---@return integer
function smtvv.skill_data.SkillBaseDataGetValue_MasterCost(pData) end

---Reads `m_MP` from a skill's data: its MP cost before potentials.
---@param pData table from `GetSkillBaseData`
---@return integer
function smtvv.skill_data.SkillBaseDataGetValue_MP(pData) end

---Reads `m_NameSortId` from a skill's data: its place by name.
---@param pData table from `GetSkillBaseData`
---@return integer
function smtvv.skill_data.SkillBaseDataGetValue_NameSortID(pData) end

---Reads `m_Raku` from a skill's data: by how many steps it changes the defence.
---@param pData table from `GetSkillBaseData`
---@return integer
function smtvv.skill_data.SkillBaseDataGetValue_Raku(pData) end

---Reads `m_Rank` from a skill's data: its rank.
---@param pData table from `GetSkillBaseData`
---@return integer
function smtvv.skill_data.SkillBaseDataGetValue_Rank(pData) end

---Reads `m_HitRate` from a skill's data: its accuracy in percent.
---@param pData table from `GetSkillBaseData`
---@return integer
function smtvv.skill_data.SkillBaseDataGetValue_Rate(pData) end

---Reads `m_RecBst` from a skill's data: what it cures: an ailment's number in [E_BAD_STATUS](https://mugenrei.com/infinifusion/#/game/enums?id=e_bad_status), 1 brings back who has fallen, 100 cures poison, confusion, charm, sleep, seal and mirage, 103 those and the fallen.
---@param pData table from `GetSkillBaseData`
---@return integer
function smtvv.skill_data.SkillBaseDataGetValue_RecBst(pData) end

---Reads `m_RecRate` from a skill's data: the part of the HP it heals, in percent.
---@param pData table from `GetSkillBaseData`
---@return integer
function smtvv.skill_data.SkillBaseDataGetValue_RecRate(pData) end

---Reads `m_RecVal` from a skill's data: how it heals: fully (4000), by a rate or by its power.
---@param pData table from `GetSkillBaseData`
---@return E_SKILL_REC_TYPE
function smtvv.skill_data.SkillBaseDataGetValue_RecType(pData) end

---Reads `m_RecVal` from a skill's data: how much it heals.
---@param pData table from `GetSkillBaseData`
---@return integer
function smtvv.skill_data.SkillBaseDataGetValue_RecVal(pData) end

---Reads `m_GetSkillSource` from a skill's data: what it costs in skill source.
---@param pData table from `GetSkillBaseData`
---@return integer
function smtvv.skill_data.SkillBaseDataGetValue_SkillSource(pData) end

---Reads `m_Suku` from a skill's data: by how many steps it changes accuracy and evasion.
---@param pData table from `GetSkillBaseData`
---@return integer
function smtvv.skill_data.SkillBaseDataGetValue_Suku(pData) end

---Reads `m_Taru` from a skill's data: by how many steps it changes the attack.
---@param pData table from `GetSkillBaseData`
---@return integer
function smtvv.skill_data.SkillBaseDataGetValue_Taru(pData) end

---Reads `m_TekiseiCategory` from a skill's data: the potential that counts for it.
---@param pData table from `GetSkillBaseData`
---@return E_SKILL_TEKISEI_CATEGORY
function smtvv.skill_data.SkillBaseDataGetValue_TekiseiCategory(pData) end

---Reads `m_TekiseiType` from a skill's data: the first effect its potential has.
---@param pData table from `GetSkillBaseData`
---@return E_SKILL_TEKISEI_TYPE
function smtvv.skill_data.SkillBaseDataGetValue_TekiseiType(pData) end

---Reads `m_TekiseiType` from a skill's data: which effects its potential has.
---@param pData table from `GetSkillBaseData`
---@return integer[]
function smtvv.skill_data.SkillBaseDataGetValue_TekiseiTypeArray(pData) end

---Reads `m_SkillType` from a skill's data: physical, magical, healing, support, ….
---@param pData table from `GetSkillBaseData`
---@return E_SKILL_TYPE
function smtvv.skill_data.SkillBaseDataGetValue_Type(pData) end

---Reads `m_UseScene` from a skill's data: where it can be used.
---@param pData table from `GetSkillBaseData`
---@return E_SKILL_ENABLE_SCENE
function smtvv.skill_data.SkillBaseDataGetValue_UseScene(pData) end

---Tells whether a skill supports: it raises or lowers stats or puts up a shield.
---@param pData table from `GetSkillBaseData`
---@return boolean
function smtvv.skill_data.SkillBaseDataIsAIDSkill(pData) end

---Tells whether a skill has an extra effect.
---@param pData table from `GetSkillBaseData`
---@param Type E_SKILL_EXTRA_EFFECT
---@return boolean
function smtvv.skill_data.SkillBaseDataIsHaveExtraEffect(pData, Type) end

---Tells whether a skill brings the fallen back.
---@param pData table from `GetSkillBaseData`
---@return boolean
function smtvv.skill_data.SkillBaseDataIsRecome(pData) end

---Tells whether a skill heals or supports.
---@param pData table from `GetSkillBaseData`
---@return boolean
function smtvv.skill_data.SkillBaseDataIsRecoveryType(pData) end

---Tells whether a skill hits everyone on a side.
---@param pData table from `GetSkillBaseData`
---@return boolean
function smtvv.skill_data.SkillBaseDataIsTargetAll(pData) end

---Always gives 0 in this version of the game.
---@param skillBst integer
---@return integer
function smtvv.skill_data.SkillBstToNormalBst(skillBst) end

---Always gives 0 in this version of the game.
---@param pData table the attack
---@param whisperCount integer
---@param valType E_SKILL_WHISPER_VAL_TYPE
---@return integer
function smtvv.skill_data.SkillGetNKMWhisperVal(pData, whisperCount, valType) end

---Always gives 0 in this version of the game.
---@param pData table the attack
---@param whisperCount integer
---@param valType E_SKILL_WHISPER_VAL_TYPE
---@return integer
function smtvv.skill_data.SkillGetWhisperVal(pData, whisperCount, valType) end

---Tells whether a number is a skill that is used, an automatic one or none.
---@param ID integer the skill's number
---@return E_SKILL_KIND
function smtvv.skill_data.SkillIDGetKind(ID) end

---Tells whether a skill is a magical attack.
---@param ID integer the skill's number
---@return boolean
function smtvv.skill_data.SkillIsMasicalAttack(ID) end

---Tells whether a skill is a physical attack.
---@param ID integer the skill's number
---@return boolean
function smtvv.skill_data.SkillIsPhysicalAttack(ID) end

---Tells whether a skill can be used outside a battle.
---@param InSkillId integer the skill's number
---@return boolean
function smtvv.skill_data.SkillIsUseCamp(InSkillId) end

---Tells whether the mark "mastered" of a skill is set. The camp's lists show an icon for it.
---@param ID integer the skill's number
---@return boolean
function smtvv.skill_data.SkillMasterIsMasterOn(ID) end
