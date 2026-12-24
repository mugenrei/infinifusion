---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---What a skill or item can be used for
---@class smtvv.async_lib
---@field CheckAddGaugeSkill GameFunction
---@field CheckAidClearSkill GameFunction
---@field CheckAnalyzeSkill GameFunction
---@field CheckBstCureSkill GameFunction
---@field CheckBstSkill GameFunction
---@field CheckChargeSkill GameFunction
---@field CheckDamageCutSkill GameFunction
---@field CheckHPCureItem GameFunction
---@field CheckHPCureSkill GameFunction
---@field CheckKajyandaSkill GameFunction
---@field CheckKarnSkill GameFunction
---@field CheckMPCureItem GameFunction
---@field CheckMPCureSkill GameFunction
---@field CheckPass GameFunction
---@field CheckPressIcon GameFunction
---@field CheckPrevTurnAvoid GameFunction
---@field CheckProvokeSkill GameFunction
---@field CheckRecomeSkill GameFunction
---@field GetAddMagatsuhiSkillId GameFunction
---@field GetBarrierType GameFunction
---@field GetRecoveryHPUpRate GameFunction
---@field GetSkillBarrierCount GameFunction
---@field IsUsedAddGaugeSkill GameFunction
---@field IsUsedAidClearSkill GameFunction
---@field IsUsedAnalyzeSkill GameFunction
---@field IsUsedBstCureSkill GameFunction
---@field IsUsedBstSkill GameFunction
---@field IsUsedChargeSkill GameFunction
---@field IsUsedDamageCutSkill GameFunction
---@field IsUsedHPCureItem GameFunction
---@field IsUsedHPCureSkill GameFunction
---@field IsUsedItem GameFunction
---@field IsUsedKajyandaSkill GameFunction
---@field IsUsedKajyandaSkillCommon GameFunction
---@field IsUsedKarnSkill GameFunction
---@field IsUsedMPCureItem GameFunction
---@field IsUsedMPCureSkill GameFunction
---@field IsUsedPass GameFunction
---@field IsUsedPressIcon GameFunction
---@field IsUsedPrevTurnAvoid GameFunction
---@field IsUsedProvokeSkill GameFunction
---@field IsUsedRecomeSkill GameFunction
---@field IsUsedSkill GameFunction
---@field IsUsedSkillStock GameFunction
---@field IsUseItemCommand GameFunction
---@field IsUseItemCommandMainWork GameFunction
---@field IsUseItemTargetSelect GameFunction
---@field IsUseSkillCommand GameFunction
---@field IsUseSkillTargetSelect GameFunction
---@field SettleCriticalFunc GameFunction
---@field SettleCriticalSkill GameFunction
smtvv.async_lib = {}

---Tells whether a skill fills the Magatsuhi gauge.
---@param skill table the skill's data, as `skill_data` gives it
---@return boolean
function smtvv.async_lib.CheckAddGaugeSkill(skill) end

---Tells whether a skill takes raised stats and barriers away.
---@param skill table the skill's data, as `skill_data` gives it
---@return boolean
function smtvv.async_lib.CheckAidClearSkill(skill) end

---Tells whether a skill analyses an enemy.
---@param skill table the skill's data, as `skill_data` gives it
---@return boolean
function smtvv.async_lib.CheckAnalyzeSkill(skill) end

---Tells whether a skill cures ailments.
---@param skill table the skill's data, as `skill_data` gives it
---@param Player table who acts, a unit of the battle
---@return boolean
function smtvv.async_lib.CheckBstCureSkill(skill, Player) end

---Tells whether a skill only causes an ailment.
---@param skill table the skill's data, as `skill_data` gives it
---@return boolean
function smtvv.async_lib.CheckBstSkill(skill) end

---Tells whether a skill charges the next attack.
---@param skill table the skill's data, as `skill_data` gives it
---@return boolean
function smtvv.async_lib.CheckChargeSkill(skill) end

---Tells whether a skill lowers the damage taken.
---@param skill table the skill's data, as `skill_data` gives it
---@return boolean
function smtvv.async_lib.CheckDamageCutSkill(skill) end

---Tells whether an item heals HP.
---@param Item table the item's data, as `item_data` gives it
---@return boolean
function smtvv.async_lib.CheckHPCureItem(Item) end

---Tells whether a skill heals HP.
---@param skill table the skill's data, as `skill_data` gives it
---@return boolean
function smtvv.async_lib.CheckHPCureSkill(skill) end

---Tells whether a skill raises or lowers stats in battle (such as Tarukaja or Tarunda).
---@param skill table the skill's data, as `skill_data` gives it
---@return boolean
function smtvv.async_lib.CheckKajyandaSkill(skill) end

---Tells whether a skill sets up a barrier (such as Makarakarn).
---@param skill table the skill's data, as `skill_data` gives it
---@return boolean
function smtvv.async_lib.CheckKarnSkill(skill) end

---Tells whether an item gives MP back.
---@param Item table the item's data, as `item_data` gives it
---@return boolean
function smtvv.async_lib.CheckMPCureItem(Item) end

---Tells whether a skill gives MP back.
---@param skill table the skill's data, as `skill_data` gives it
---@return boolean
function smtvv.async_lib.CheckMPCureSkill(skill) end

---Tells whether a skill passes the turn on.
---@param skill table the skill's data, as `skill_data` gives it
---@return boolean
function smtvv.async_lib.CheckPass(skill) end

---Tells whether a skill changes the press turn icons.
---@param skill table the skill's data, as `skill_data` gives it
---@return boolean
function smtvv.async_lib.CheckPressIcon(skill) end

---Tells whether a skill needs an attack to have missed the user in the turn before.
---@param skill table the skill's data, as `skill_data` gives it
---@return boolean
function smtvv.async_lib.CheckPrevTurnAvoid(skill) end

---Tells whether a skill draws the enemies' attacks.
---@param skill table the skill's data, as `skill_data` gives it
---@return boolean
function smtvv.async_lib.CheckProvokeSkill(skill) end

---Tells whether a skill revives.
---@param skill table the skill's data, as `skill_data` gives it
---@return boolean
function smtvv.async_lib.CheckRecomeSkill(skill) end

---Lists the Magatsuhi skills a unit can use now, by its race and the party. The flag `sflag0011_MagatsuhiGaugeLock` empties the list.
---@param Player table who acts, a unit of the battle
---@param partyAll table[] everybody on that side
---@return integer[]
function smtvv.async_lib.GetAddMagatsuhiSkillId(Player, partyAll) end

---Tells which of a unit's counters a barrier uses.
---@param barrier integer 2 for blocking, 4 for draining, any other for repelling
---@param attr E_ATTRIBUTE_TYPE the element
---@return E_BTL_CNT
function smtvv.async_lib.GetBarrierType(barrier, attr) end

---Tells by how much a skill's healing is raised, in percent: the highest that counts of its own, a state's and the Nahobino's.
---@param skill table the skill's data, as `skill_data` gives it
---@param Player table who acts, a unit of the battle
---@param party table whom it is meant for, a unit of the battle
---@return integer
function smtvv.async_lib.GetRecoveryHPUpRate(skill, Player, party) end

---Tells how many turns a skill's barrier holds.
---@param skill table the skill's data, as `skill_data` gives it
---@param Player table who acts, a unit of the battle
---@param party table whom it is meant for, a unit of the battle
---@return integer
function smtvv.async_lib.GetSkillBarrierCount(skill, Player, party) end

---Tells whether filling the Magatsuhi gauge would do anything: it is not full, and it is that side's turn to fill it.
---@param mainWork string the battle, a `BattleMain`
---@param skill table the skill's data, as `skill_data` gives it
---@param PlayerUpliftingGauge integer
---@return boolean
function smtvv.async_lib.IsUsedAddGaugeSkill(mainWork, skill, PlayerUpliftingGauge) end

---Tells whether taking raised stats and barriers away would do anything: the target has some.
---@param skill table the skill's data, as `skill_data` gives it
---@param Player table who acts, a unit of the battle
---@param party table whom it is meant for, a unit of the battle
---@return boolean
function smtvv.async_lib.IsUsedAidClearSkill(skill, Player, party) end

---Tells whether analysing would do anything: the target is not known yet.
---@param skill table the skill's data, as `skill_data` gives it
---@param party table whom it is meant for, a unit of the battle
---@return boolean
function smtvv.async_lib.IsUsedAnalyzeSkill(skill, party) end

---Tells whether curing would do anything: the target has an ailment and stands.
---@param skill table the skill's data, as `skill_data` gives it
---@param party table whom it is meant for, a unit of the battle
---@return boolean
function smtvv.async_lib.IsUsedBstCureSkill(skill, party) end

---Tells whether an ailment would do anything: the target does not have it yet.
---@param skill table the skill's data, as `skill_data` gives it
---@param party table whom it is meant for, a unit of the battle
---@return boolean
function smtvv.async_lib.IsUsedBstSkill(skill, party) end

---Tells whether charging would do anything: the target is not charged yet.
---@param skill table the skill's data, as `skill_data` gives it
---@param party table whom it is meant for, a unit of the battle
---@return boolean
function smtvv.async_lib.IsUsedChargeSkill(skill, party) end

---Tells whether lowering damage would do anything: it is not lowered yet.
---@param skill table the skill's data, as `skill_data` gives it
---@param party table whom it is meant for, a unit of the battle
---@return boolean
function smtvv.async_lib.IsUsedDamageCutSkill(skill, party) end

---Tells whether a healing item would do anything: the HP are not full.
---@param skill table the skill's data, as `skill_data` gives it
---@param Player table who acts, a unit of the battle
---@param party table whom it is meant for, a unit of the battle
---@return boolean
function smtvv.async_lib.IsUsedHPCureItem(skill, Player, party) end

---Tells whether healing would do anything: the HP are not full.
---@param skill table the skill's data, as `skill_data` gives it
---@param Player table who acts, a unit of the battle
---@param party table whom it is meant for, a unit of the battle
---@return boolean
function smtvv.async_lib.IsUsedHPCureSkill(skill, Player, party) end

---Tells whether an item would do anything to somebody.
---@param Item table the item's data, as `item_data` gives it
---@param Player table who acts, a unit of the battle
---@param party table whom it is meant for, a unit of the battle
---@return boolean
function smtvv.async_lib.IsUsedItem(Item, Player, party) end

---Tells whether changing stats would do anything: they are not at their end yet.
---@param skill table the skill's data, as `skill_data` gives it
---@param Player table who acts, a unit of the battle
---@param party table whom it is meant for, a unit of the battle
---@return boolean
function smtvv.async_lib.IsUsedKajyandaSkill(skill, Player, party) end

---Tells the same for one stat.
---@param Player table who acts, a unit of the battle
---@param party table whom it is meant for, a unit of the battle
---@param kajyanndaValue integer how many steps up or down
---@param kajyanndaTurn integer for how many turns
---@param kajyandaType E_BTL_CNT the stat's counter
---@param kajyandaTurnType E_BTL_CNT the counter of its turns
---@return boolean
function smtvv.async_lib.IsUsedKajyandaSkillCommon(Player, party, kajyanndaValue, kajyanndaTurn, kajyandaType, kajyandaTurnType) end

---Tells whether a barrier would do anything: the target has none like it.
---@param skill table the skill's data, as `skill_data` gives it
---@param Player table who acts, a unit of the battle
---@param party table whom it is meant for, a unit of the battle
---@return boolean
function smtvv.async_lib.IsUsedKarnSkill(skill, Player, party) end

---Tells whether an item that gives MP would do anything: they are not full.
---@param skill table the skill's data, as `skill_data` gives it
---@param Player table who acts, a unit of the battle
---@param party table whom it is meant for, a unit of the battle
---@return boolean
function smtvv.async_lib.IsUsedMPCureItem(skill, Player, party) end

---Tells whether giving MP would do anything: they are not full.
---@param skill table the skill's data, as `skill_data` gives it
---@param party table whom it is meant for, a unit of the battle
---@return boolean
function smtvv.async_lib.IsUsedMPCureSkill(skill, party) end

---Tells whether passing the turn on would do anything.
---@param mainWork string the battle, a `BattleMain`
---@param skill table the skill's data, as `skill_data` gives it
---@param Player table who acts, a unit of the battle
---@return boolean
function smtvv.async_lib.IsUsedPass(mainWork, skill, Player) end

---Always true.
---@param mainWork string the battle, a `BattleMain`
---@param skill table the skill's data, as `skill_data` gives it
---@param Player table who acts, a unit of the battle
---@return boolean
function smtvv.async_lib.IsUsedPressIcon(mainWork, skill, Player) end

---Tells whether an attack missed the user in the turn before.
---@param skill table the skill's data, as `skill_data` gives it
---@param Player table who acts, a unit of the battle
---@return boolean
function smtvv.async_lib.IsUsedPrevTurnAvoid(skill, Player) end

---Tells whether drawing the attacks would do anything: less than three turns are left of it.
---@param skill table the skill's data, as `skill_data` gives it
---@param party table whom it is meant for, a unit of the battle
---@return boolean
function smtvv.async_lib.IsUsedProvokeSkill(skill, party) end

---Tells whether reviving would do anything: the target has fallen.
---@param skill table the skill's data, as `skill_data` gives it
---@param party table whom it is meant for, a unit of the battle
---@return boolean
function smtvv.async_lib.IsUsedRecomeSkill(skill, party) end

---Tells whether a skill would do anything to somebody, by asking all the questions below that belong to it.
---@param mainWork string the battle, a `BattleMain`
---@param skill table the skill's data, as `skill_data` gives it
---@param Player table who acts, a unit of the battle
---@param party table whom it is meant for, a unit of the battle
---@return boolean
function smtvv.async_lib.IsUsedSkill(mainWork, skill, Player, party) end

---Tells whether a skill would do anything to a demon in the stock.
---@param skill table the skill's data, as `skill_data` gives it
---@param Player table who acts, a unit of the battle
---@param party table whom it is meant for, a unit of the battle
---@return boolean
function smtvv.async_lib.IsUsedSkillStock(skill, Player, party) end

---Tells whether an item can be chosen now: it would do something to somebody.
---@param mainWork string the battle, a `BattleMain`
---@param Item table the item's data, as `item_data` gives it
---@param Player table who acts, a unit of the battle
---@param partyAll table[] everybody on that side
---@param isEscape boolean true when the player may flee from this battle
---@param isUse boolean
---@return boolean
function smtvv.async_lib.IsUseItemCommand(mainWork, Item, Player, partyAll, isEscape, isUse) end

---Tells whether an item can be chosen now: it would do something to somebody.
---@param mainWork string the battle, a `BattleMain`
---@param Item table the item's data, as `item_data` gives it
---@param Player table who acts, a unit of the battle
---@param isEscape boolean true when the player may flee from this battle
---@param isUse boolean
---@return boolean
function smtvv.async_lib.IsUseItemCommandMainWork(mainWork, Item, Player, isEscape, isUse) end

---Tells whether an item may be aimed at somebody.
---@param mainWork string the battle, a `BattleMain`
---@param Item table the item's data, as `item_data` gives it
---@param user table who acts, a unit of the battle
---@param target table whom it is meant for, a unit of the battle
---@param isUse boolean what is given back when nothing speaks against it
---@return boolean
function smtvv.async_lib.IsUseItemTargetSelect(mainWork, Item, user, target, isUse) end

---Tells whether a skill can be chosen now: it would do something to somebody.
---@param mainWork string the battle, a `BattleMain`
---@param skill table the skill's data, as `skill_data` gives it
---@param Player table who acts, a unit of the battle
---@param partyAll table[] everybody on that side
---@param isEscape boolean true when the player may flee from this battle
---@return boolean
function smtvv.async_lib.IsUseSkillCommand(mainWork, skill, Player, partyAll, isEscape) end

---Tells whether a skill may be aimed at somebody.
---@param mainWork string the battle, a `BattleMain`
---@param skill table the skill's data, as `skill_data` gives it
---@param user table who acts, a unit of the battle
---@param target table whom it is meant for, a unit of the battle
---@param isUse boolean what is given back when nothing speaks against it
---@return boolean
function smtvv.async_lib.IsUseSkillTargetSelect(mainWork, skill, user, target, isUse) end

---Works out for the skill menu, for every skill of a fighter: what it costs, whether it can be used now, and whether it is sure to win a Press Turn icon with some enemy. A weakness counts only once it is known.
---@param BattleMain string the battle, a `BattleMain`
---@param Player table who acts, a unit of the battle
---@param Enemy table[]
---@param partyAll table[] everybody on that side
---@return table[] result
---@return boolean bFinished
function smtvv.async_lib.SettleCriticalFunc(BattleMain, Player, Enemy, partyAll) end

---Tells whether an attack is sure to win a Press Turn icon: it hits a weakness, or it is sure to be critical.
---@param Player table who uses it
---@param Enemy table whom it hits
---@param SkillId integer the skill's number; -1 for the ordinary attack
---@return boolean
function smtvv.async_lib.SettleCriticalSkill(Player, Enemy, SkillId) end
