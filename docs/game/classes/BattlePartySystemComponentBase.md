# Everybody in the battle

`/Script/Project.BattlePartySystemComponentBase`, a kind of `BattleActorComponentBase`.

The battle keeps its fighters here, each in a place with a number. Nearly every other function of the battle asks for that number:

| Place | Who |
| --- | --- |
| 0 to 4 | The player's side on the field |
| 5 to 53 | The enemies |
| 54 to 59 | Guests who fight along |
| 70 to 109 | The player's demons in the stock |

It is the part `BattlePartySystem` of the battle's actor, `BattleMain`:

```lua
local world = unreal.class("/Script/Engine.GameplayStatics")
local BATTLE = "/Game/Blueprints/Battle/FrameWork/Actors/BattleMain.BattleMain_C"

infinifusion.tick.on(function()
    local battle = world.GetAllActorsOfClass(BATTLE)[1]
    if not battle then return end
    local party = unreal.object.get(battle, "BattlePartySystem")
    for _, place in ipairs(unreal.object.call(party, "GetSideIsInFieldList", "E_BTL_SIDE_ENEMY")) do
        infinifusion.log(place, unreal.object.call(party, "GetNowHP", place), "HP")
    end
end)
```

A number without a fighter does nothing, or gives 0. The class `BattlePartySystem_C` has these functions and more of its own, whose names begin with `BI_`.

| Function | What it does |
| --- | --- |
| [`AddAidCounter`](#addaidcounter) | Adds to one of a fighter's counters, within what that counter can be. |
| [`AddBadStatusRecCounter`](#addbadstatusreccounter) | Counts, for each ailment given, that a fighter had it once more. |
| [`AddBadStatusTurnCounter`](#addbadstatusturncounter) | Counts one more turn for each ailment a fighter has. |
| [`AddBossFlag`](#addbossflag) | Gives a fighter a boss's rule. |
| [`AddCureHPValue`](#addcurehpvalue) | Adds to the healing that waits for a fighter. |
| [`AddCureMPValue`](#addcurempvalue) | Adds to the MP that wait for a fighter. |
| [`AddFlag`](#addflag) | Gives a fighter a mark. |
| [`AddFlag2`](#addflag2) | Gives a fighter a mark of the second kind. |
| [`AddFlag2All`](#addflag2all) | Gives everybody a mark of the second kind. |
| [`AddFlag2SideAll`](#addflag2sideall) | Gives everybody of a side a mark of the second kind. |
| [`AddFlagAll`](#addflagall) | Gives everybody a mark. |
| [`AddFlagSideAll`](#addflagsideall) | Gives everybody of a side a mark. |
| [`AddHPMP`](#addhpmp) | Adds HP or MP to a fighter; a negative number takes away. It stays between 0 and the maximum. An enemy's MP never changes this way. |
| [`AddIsInFieldList`](#addisinfieldlist) | Adds a fighter to those of a side who are on the field. |
| [`AddMagatsuhiDevilSkillTable`](#addmagatsuhidevilskilltable) | Adds a skill to those of Magatsuhi demons. |
| [`AddOrder`](#addorder) | Lets a fighter who came later act in this turn too. |
| [`AddOrderArray`](#addorderarray) | Lets several fighters who came later act in this turn too. |
| [`AddPrevTurnInfoMinusDamageNum`](#addprevturninfominusdamagenum) | Raises the number `m_MinusDamageNum` of `GetPrevTurnInfo`: how often a fighter was hit in a weakness this turn. |
| [`ApplyBarrierSkillIncludedDefenceAishou`](#applybarrierskillincludeddefenceaishou) | Works out again a fighter's affinities with their shields, as the player is shown them. Call it after DebugSetAishou. |
| [`ApplyBossFlag`](#applybossflag) | Gives an enemy the boss's rules of its record. |
| [`ApplyCure`](#applycure) | Gives a fighter HP and MP and takes ailments from them. |
| [`ApplyDamage`](#applydamage) | Takes HP and MP from a fighter and gives them ailments, as an attack does. It counts as being hit. |
| [`ApplyRenzokuBattle`](#applyrenzokubattle) | Gets everybody ready for the next battle in a row. |
| [`ApplySkillAidCounter`](#applyskillaidcounter) | Gives a fighter what a skill does beside its damage: raised and lowered stats, shields, charges. |
| [`ApplySkillAidCounterCore`](#applyskillaidcountercore) | Does what `ApplySkillAidCounter` does, for a skill you give with all its data. |
| [`BstDamageKuishibari`](#bstdamagekuishibari) | Lets a fighter live on after deadly damage from an ailment, if a skill or an item allows it. |
| [`CalcAishouSuitableTargetSelect`](#calcaishousuitabletargetselect) | Tells which of several elements works best on a target. |
| [`CalcMoonAgeTurn`](#calcmoonageturn) | Lets the skills that wait for a new moon come one turn closer, for everybody. |
| [`CheckBadStatus`](#checkbadstatus) | Tells whether a fighter has an ailment. `"E_BAD_STATUS_DEAD"` asks whether they have fallen. |
| [`CheckBadStatusActEnd`](#checkbadstatusactend) | Tells which ailment keeps a fighter from acting. |
| [`CheckBadStatusAny`](#checkbadstatusany) | Tells whether a fighter has any ailment, or has fallen. |
| [`CheckBadStatusNaturalyCure`](#checkbadstatusnaturalycure) | Tells which ailments a fighter gets over by themselves now, by chance. |
| [`CheckBossFlag`](#checkbossflag) | Tells whether a boss has a rule of its own, such as "cannot be aimed at" or "does not fall at 0 HP". |
| [`CheckBossFlagMember`](#checkbossflagmember) | Tells whether somebody of a side has a boss's rule. |
| [`CheckEnemyLoseBattleEnd`](#checkenemylosebattleend) | Tells whether the player has won: no enemy that matters is left. |
| [`CheckFlag`](#checkflag) | Tells whether a fighter has a mark, such as "the protagonist", "in the stock" or "guards". |
| [`CheckFlag2`](#checkflag2) | Tells whether a fighter has a mark of the second kind, such as "was hit" or "a guest". |
| [`CheckHiddenTarget`](#checkhiddentarget) | Lets a boss be chosen as a target again when none of the others who shielded it is left. While some are, it notes for the boss how many, and how their attack bonuses change it. |
| [`CheckMagatsuhiDevil`](#checkmagatsuhidevil) | Tells whether a fighter is a Magatsuhi demon, an enemy in a cloud of Magatsuhi. |
| [`CheckMitama`](#checkmitama) | Tells whether a fighter is an enemy of the family Mitama. |
| [`CheckNowMagatsuhiSkill`](#checknowmagatsuhiskill) | Tells whether a Magatsuhi skill still works for a fighter. |
| [`CheckReqCureBadStatus`](#checkreqcurebadstatus) | Tells whether an ailment is about to be cured. |
| [`CheckUniqueSkillKantuu`](#checkuniqueskillkantuu) | Tells whether an attack would go through the target's resistance. |
| [`CheckUseKuiSkill`](#checkusekuiskill) | Tells whether a fighter would live on after a deadly hit, and with which skill or item. |
| [`CheckUseMagatsuhiSkill`](#checkusemagatsuhiskill) | Tells whether a fighter can use a Magatsuhi skill. |
| [`ChkENTargetAllArray`](#chkentargetallarray) | Tells whether the enemies used something against the whole party in the last turns. |
| [`ChkUseSkill`](#chkuseskill) | Tells whether a skill was used in the last turns. |
| [`ClampHP`](#clamphp) | Brings HP beyond the maximum back to the maximum. |
| [`ClearActionParamAll`](#clearactionparamall) | Sets back what everybody on the field keeps for one action only. |
| [`ClearAid`](#clearaid) | Sets a fighter's raised and lowered stats back. |
| [`ClearAidCounter`](#clearaidcounter) | Sets one of a fighter's counters to 0. |
| [`ClearBarrierAidCounter`](#clearbarrieraidcounter) | Ends a fighter's shields. |
| [`ClearBstCount`](#clearbstcount) | Sets a fighter's counters of ailments to 0. |
| [`ClearBstCountAll`](#clearbstcountall) | Sets everybody's counters of ailments to 0. |
| [`ClearCharData`](#clearchardata) | Empties a fighter's stats and skills. |
| [`ClearCharmSkillID`](#clearcharmskillid) | Forgets which skill a charmed fighter was made to use. |
| [`ClearCounter`](#clearcounter) | Forgets the passive that made a fighter strike back. |
| [`ClearEnemyPartyDataAll`](#clearenemypartydataall) | Empties all places of the enemies. |
| [`ClearIsInFieldList`](#clearisinfieldlist) | Takes everybody of a side from the field's list. |
| [`ClearMagatsuhiSkillCounter`](#clearmagatsuhiskillcounter) | Sets the counters of Magatsuhi skills to 0 for a fighter. |
| [`ClearMitamaAnalyzeData`](#clearmitamaanalyzedata) | Forgets what the player has found out about a Mitama in this battle. |
| [`ClearMitamaAnalyzeDataAll`](#clearmitamaanalyzedataall) | Forgets what the player has found out about all Mitama in this battle. |
| [`ClearNowCommand`](#clearnowcommand) | Forgets what a fighter was about to do. |
| [`ClearParty`](#clearparty) | Empties a place. |
| [`ClearPartyData`](#clearpartydata) | Empties a fighter's stats and skills. |
| [`ClearPrevTurnInfo`](#clearprevturninfo) | Starts a new turn for `GetPrevTurnInfo`: every turn moves one back. |
| [`ClearRenzokuSkillParam`](#clearrenzokuskillparam) | Ends what a skill that is used several times in a row has counted. |
| [`ClearReqCureBadStatus`](#clearreqcurebadstatus) | Notes that no ailment is about to be cured any more. |
| [`ClearSavedUserHP`](#clearsaveduserhp) | Forgets the HP that `SaveUserHP` remembered. |
| [`ClearSlipDamage`](#clearslipdamage) | Ends the damage a fighter takes each turn. |
| [`ConditionMapUpdate`](#conditionmapupdate) | Works out again which signs a fighter shows. |
| [`ConstPartyMax`](#constpartymax) | Tells how many places there are: 110. |
| [`ConstStockNum`](#conststocknum) | Tells how many places the stock has: 40. |
| [`ConstStockStart`](#conststockstart) | Tells the first place of the stock: 70. |
| [`ControlParameterBattleEndByStock`](#controlparameterbattleendbystock) | Brings the demons in the stock back to the party's data at the end of a battle: HP, MP, and on a loss at least 1 HP. |
| [`CopyMitamaAnalyzeData`](#copymitamaanalyzedata) | Gives a fighter what the player has found out about another one. |
| [`CureHPMPAutoSkill`](#curehpmpautoskill) | Gives a fighter the HP and MP that their passives restore. |
| [`DebugSetAishou`](#debugsetaishou) | Sets a fighter's affinity to an element. |
| [`DebugSetAutoSkill`](#debugsetautoskill) | A help for the makers; it does nothing in the retail game. |
| [`DebugSetLevel`](#debugsetlevel) | Sets a fighter's level for this battle. Their stats stay. |
| [`DebugSetParamter`](#debugsetparamter) | Sets one of a fighter's stats for this battle. |
| [`DebugSetSkill`](#debugsetskill) | Puts a skill in one of a fighter's slots for this battle. |
| [`DebugSetTekisei`](#debugsettekisei) | Sets one of a fighter's potentials. |
| [`DebugSetUniqueLevel`](#debugsetuniquelevel) | Gives a fighter an Innate Skill for this battle. |
| [`DelBadStatusTurnCounter`](#delbadstatusturncounter) | Sets the turn counters of all ailments a fighter does not have to a new start. |
| [`DelBossFlag`](#delbossflag) | Takes a boss's rule from a fighter. |
| [`DelBossFlagPartyList`](#delbossflagpartylist) | Takes several boss's rules from everybody. |
| [`DelFlag`](#delflag) | Takes a mark from a fighter. |
| [`DelFlag2`](#delflag2) | Takes a mark of the second kind from a fighter. |
| [`DelFlag2All`](#delflag2all) | Takes a mark of the second kind from everybody. |
| [`DelFlag2SideAll`](#delflag2sideall) | Takes a mark of the second kind from everybody of a side. |
| [`DelFlagAll`](#delflagall) | Takes a mark from everybody. |
| [`DelFlagSideAll`](#delflagsideall) | Takes a mark from everybody of a side. |
| [`DelIsInFieldList`](#delisinfieldlist) | Takes a fighter from those of a side who are on the field. |
| [`DownRecovery`](#downrecovery) | Lets a boss who lies on the ground get up again, and ends the rules that held until then. |
| [`EscapeFailedForPlayer`](#escapefailedforplayer) | A help for the makers; it does nothing in the retail game. |
| [`ExecuteActEnd`](#executeactend) | Notes that a fighter has acted. |
| [`ExpendActionCycle`](#expendactioncycle) | Uses up a fighter's turn: they can act no more and are not the next. Then it does the same as `CheckHiddenTarget`. |
| [`GetActCharmSkill`](#getactcharmskill) | Draws what a charmed fighter does for the other side: one of its healing skills, and one that raises stats, Tetrakarn or Makarakarn. A stat that is at its highest for everyone there is left out. |
| [`GetActEndByBadStatus`](#getactendbybadstatus) | Tells which ailment ended a fighter's turn. |
| [`GetActList`](#getactlist) | Lists who acts now: one place. |
| [`GetActPassNum`](#getactpassnum) | Tells how much others have done since a fighter last acted. |
| [`GetAidCounter`](#getaidcounter) | Tells one of a fighter's counters: how far a stat is raised, how many turns a shield stays … |
| [`GetAllIsInFieldList`](#getallisinfieldlist) | Lists the places of everybody on the field, the player's side first. |
| [`GetAllIsInFieldPartyData`](#getallisinfieldpartydata) | Lists the data of everybody on the field. |
| [`GetAllIsLogicList`](#getallislogiclist) | Lists the places of everybody the battle counts with. |
| [`GetAllIsTargetList`](#getallistargetlist) | Lists the places of everybody who can be attacked now. |
| [`GetAllOfBattleUnitList`](#getallofbattleunitlist) | Lists the actor of every place from 0 to 109. |
| [`GetAutoSkillExtraEffectRate`](#getautoskillextraeffectrate) | Multiplies what a fighter's passives give for an effect. |
| [`GetAutoSkillExtraEffectValue`](#getautoskillextraeffectvalue) | Adds up what a fighter's passives give for an effect. |
| [`GetAutoSkillIncludedDefenceAishou`](#getautoskillincludeddefenceaishou) | Lists a fighter's affinities with what their passives change. |
| [`GetBadStatus`](#getbadstatus) | Tells all of a fighter's ailments as one number, with a bit for each. |
| [`GetBadStatusCounter`](#getbadstatuscounter) | Tells how many turns a fighter has had an ailment. |
| [`GetBadStatusDamage`](#getbadstatusdamage) | Tells the HP an ailment costs a fighter now. |
| [`GetBadStatusMPDamage`](#getbadstatusmpdamage) | Tells the MP an ailment costs a fighter now. |
| [`GetBarrierSkillIncludedDefenceAishou`](#getbarrierskillincludeddefenceaishou) | Lists a fighter's affinities with what their shields change. |
| [`GetBattleEnemyNumber`](#getbattleenemynumber) | Counts the enemies on the field. |
| [`GetBattleEnemyPartyIndexByIndex`](#getbattleenemypartyindexbyindex) | Tells the place of an enemy by its rank on the field. |
| [`GetBattlePartyIndexByNkmIndex`](#getbattlepartyindexbynkmindex) | Tells the place of a demon of the player's in the battle. |
| [`GetBossRushChallengeModeAnalyzeData`](#getbossrushchallengemodeanalyzedata) | Tells what the player has found out about an enemy of the Challenge Mode in this battle. |
| [`GetBtlCharaData`](#getbtlcharadata) | Gives a fighter's stats, skills and affinities in the battle, a copy. |
| [`GetBtlPartyData`](#getbtlpartydata) | Gives all of a fighter's data in the battle, a copy. |
| [`GetCanActList`](#getcanactlist) | Lists those in the order of this turn who can still act. |
| [`GetCharaID`](#getcharaid) | Tells which kind of demon a fighter is, by its number. The Nahobino is 0. |
| [`GetCharaTypeDetail`](#getcharatypedetail) | Tells what a fighter is: the Nahobino, a demon, an enemy, a guest … |
| [`GetCharmSkillID`](#getcharmskillid) | Tells which skill a charmed fighter was made to use. |
| [`GetConditonMapList`](#getconditonmaplist) | Lists the counters whose signs a fighter shows. |
| [`GetCounterSkill`](#getcounterskill) | Tells the skill a fighter strikes back with. |
| [`GetCureHPValue`](#getcurehpvalue) | Tells the healing that waits for a fighter. |
| [`GetCureMPValue`](#getcurempvalue) | Tells the MP that wait for a fighter. |
| [`GetEnableFirstPartyIndex`](#getenablefirstpartyindex) | Tells the first place somebody is in. |
| [`GetEnemyPartyIndexWithDevilID`](#getenemypartyindexwithdevilid) | Tells the place of the first enemy of a kind. |
| [`GetEnemyPartyIndexWithDevilIDOrRootID`](#getenemypartyindexwithdevilidorrootid) | Tells the place of the first enemy of a kind, or of one that was that kind before it changed. |
| [`GetEnemyUpliftingPartyIndex`](#getenemyupliftingpartyindex) | Tells the place of an enemy on the field, drawn by chance. |
| [`GetGlobalActNum`](#getglobalactnum) | Counts what all fighters have done in this battle. |
| [`GetGodSkillDownAidType`](#getgodskilldownaidtype) | Tells which stat of the enemies a Miracle lowered at the last change of demons. |
| [`GetGodSkillUpAidType`](#getgodskillupaidtype) | Tells which stat a Miracle raised at the last change of demons. |
| [`GetHeroData`](#getherodata) | Gives the protagonist's data in the battle. |
| [`GetHeroIndex`](#getheroindex) | Tells the protagonist's place, 0 in most battles. |
| [`GetHitOffset`](#gethitoffset) | Tells the number that `SetHitOffset` set. |
| [`GetHomeTargetLocation`](#gethometargetlocation) | Tells the point of a fighter that others aim at. |
| [`GetHomeTransform`](#gethometransform) | Tells where a fighter stands when they do nothing. |
| [`GetHPRatio`](#gethpratio) | Tells the share of HP a fighter has left, 0 to 1. |
| [`GetHPUpValue`](#gethpupvalue) | Tells how many HP the next healing gives beyond the maximum. |
| [`GetHPUpValueUI`](#gethpupvalueui) | Tells how many HP beyond the maximum the screen shows. |
| [`GetIndexSide`](#getindexside) | Tells whether a place is one of the enemies'. Every other place, a guest's too, counts as the player's. |
| [`GetKuiLevel`](#getkuilevel) | Tells how a fighter just lived on. |
| [`GetKuishibariCureHP`](#getkuishibaricurehp) | Tells how many HP a fighter gets when they live on. |
| [`GetLevel`](#getlevel) | Tells a fighter's level. |
| [`GetMagatsuhiDevilAnalyzeData`](#getmagatsuhidevilanalyzedata) | Tells what the player has found out about a Magatsuhi demon in this battle. |
| [`GetMagatsuhiDevilDropItemID`](#getmagatsuhidevildropitemid) | Lists the items a Magatsuhi demon can drop. |
| [`GetMagatsuhiDevilMagatsuhiSkill`](#getmagatsuhidevilmagatsuhiskill) | Lists the Magatsuhi skills among the skills of a Magatsuhi demon. |
| [`GetMagatsuhiSkill`](#getmagatsuhiskill) | Lists the Magatsuhi skills a fighter can use now. The flag `sflag0011_MagatsuhiGaugeLock` empties the list. |
| [`GetMaxHP`](#getmaxhp) | Tells a fighter's maximum HP. |
| [`GetMaxMP`](#getmaxmp) | Tells a fighter's maximum MP. |
| [`GetMitamaAnalyzeData`](#getmitamaanalyzedata) | Tells what the player has found out about a Mitama in this battle. |
| [`GetMPRatio`](#getmpratio) | Tells the share of MP a fighter has left, 0 to 1. |
| [`GetNowActNum`](#getnowactnum) | Tells how often a fighter has acted in this battle. |
| [`GetNowCommand`](#getnowcommand) | Tells what a fighter is about to do. |
| [`GetNowHP`](#getnowhp) | Tells a fighter's HP. |
| [`GetNowMP`](#getnowmp) | Tells a fighter's MP. |
| [`GetOrderList`](#getorderlist) | Lists the places in the order they act this turn, 110 of them; -1 is nobody. |
| [`GetPartnerList`](#getpartnerlist) | Lists the places of the guests on the field. |
| [`GetPartyBlankIndex`](#getpartyblankindex) | Tells the first free place for somebody. |
| [`GetPartyName`](#getpartyname) | Tells a fighter's name. |
| [`GetPlayerOrder`](#getplayerorder) | Tells how manieth a fighter is in the order of this turn, from 0. |
| [`GetPrevCommand`](#getprevcommand) | Tells what a fighter did before. |
| [`GetPrevCommandTurn`](#getprevcommandturn) | Lists what a fighter did in the last turns. |
| [`GetPrevHPRatio`](#getprevhpratio) | Tells the share of HP a fighter had when it was last remembered, 0 before the first time. |
| [`GetPrevTurnInfo`](#getprevturninfo) | Tells what happened to a fighter in an earlier turn: with which elements their own attacks were repelled, drained or blocked, which elements hit them, and which of those hit a weakness. |
| [`GetReqCureBadStatus`](#getreqcurebadstatus) | Tells which ailments are about to be cured. |
| [`GetSavedUserHP`](#getsaveduserhp) | Tells the HP that `SaveUserHP` remembered. |
| [`GetSide`](#getside) | Tells which side a fighter is on, by who they are. |
| [`GetSideActList_ToDie`](#getsideactlist_todie) | Lists the places of a side's fighters who are on the field or fell to the last attack. |
| [`GetSideFromIndex`](#getsidefromindex) | Tells which side a place belongs to, whether somebody is there or not. A guest's place belongs to none: `"E_BTL_SIDE_INVALID"`. |
| [`GetSideIsBossFlagList`](#getsideisbossflaglist) | Lists the places of a side's fighters with a boss mark, as `CheckBossFlag` knows them. |
| [`GetSideIsInFieldList`](#getsideisinfieldlist) | Lists the places of everybody of a side who is on the field. |
| [`GetSideIsInFieldPartyData`](#getsideisinfieldpartydata) | Lists the data of everybody of a side who is on the field. |
| [`GetSideIsStat2List`](#getsideisstat2list) | Lists the places of a side's fighters with a mark of `CheckFlag2`. |
| [`GetSideIsStatList`](#getsideisstatlist) | Lists the places of a side's fighters with a mark of `CheckFlag`. |
| [`GetSideIsTargetList`](#getsideistargetlist) | Lists the places of everybody of a side who can be attacked now. |
| [`GetSideListCondition`](#getsidelistcondition) | Lists the places of a side by conditions, the stock too. |
| [`GetSideListDevilIDList`](#getsidelistdevilidlist) | Lists which kinds of demons a side has on the field. |
| [`GetSkillCost`](#getskillcost) | Tells the MP a skill costs a fighter now. |
| [`GetSkillCostCore`](#getskillcostcore) | Tells the MP a skill costs a fighter by their skills and potentials, without what the battle changes. |
| [`GetSkillTekisei`](#getskilltekisei) | Tells a fighter's potential for a skill. |
| [`GetSlipDamage`](#getslipdamage) | Lists the damage a fighter takes each turn. |
| [`GetStartPartyIndexWhenPlayerTargetSelect`](#getstartpartyindexwhenplayertargetselect) | Tells whom the marker stands on first when the player chooses a target. |
| [`GetStealMagatsuhiSkill`](#getstealmagatsuhiskill) | Tells which Magatsuhi skill a fighter has stolen. |
| [`GetTekiseiValue`](#gettekiseivalue) | Tells one of a fighter's potentials. |
| [`GetUnit`](#getunit) | Gives a fighter's actor, the figure on the field. |
| [`GetUnitAveLocation`](#getunitavelocation) | Tells the middle of a side on the field. |
| [`GetVirtualActOrder`](#getvirtualactorder) | A help for the makers; in the retail game it lists -1 sixteen times. |
| [`HeroIsNahobino`](#heroisnahobino) | Tells whether the protagonist fights as the Nahobino. |
| [`IsBossRushChallengeModeEnemy`](#isbossrushchallengemodeenemy) | Tells whether a fighter is an enemy of the Boss Rush's Challenge Mode. |
| [`IsCurrentCommandUseGodSkillSummon`](#iscurrentcommandusegodskillsummon) | Tells whether whoever acts now calls a demon with a skill. |
| [`IsDead`](#isdead) | Tells whether a fighter has fallen. An empty place counts as fallen. |
| [`IsDown`](#isdown) | Tells whether a boss lies on the ground. |
| [`IsElectrification`](#iselectrification) | Tells whether a fighter is charged with electricity, as some bosses are. |
| [`IsExist`](#isexist) | Tells whether somebody is in a place. |
| [`IsExistInParty`](#isexistinparty) | Tells whether a character is on the player's side in this battle. |
| [`IsGuest`](#isguest) | Tells whether a fighter is a guest. |
| [`IsHaveAutoSkillExtraEffect`](#ishaveautoskillextraeffect) | Tells whether a passive of the fighter has an effect. |
| [`IsHeroIndex`](#isheroindex) | Tells whether a fighter is the protagonist. |
| [`IsInField`](#isinfield) | Tells whether a fighter stands on the field: there, not fallen and gone, not in the stock. |
| [`IsPhisicsTaisei`](#isphisicstaisei) | Tells whether a fighter resists an element, that is takes 1 to 99 % of it. |
| [`IsUplifting`](#isuplifting) | Tells whether a fighter's side has used a Magatsuhi skill whose effect lasts. |
| [`IsValidIndex`](#isvalidindex) | Tells whether a number can be a place: 0 to 109. |
| [`LoopCycle`](#loopcycle) | Moves the battle's clocks on; one that runs out does its work and starts again. |
| [`MakeUpBattlePartyEnemy`](#makeupbattlepartyenemy) | Fills a place with an enemy. |
| [`MakeUpBattlePartyNkm`](#makeupbattlepartynkm) | Fills a place with a demon of the player's. |
| [`MakeUpBattlePartyPlayer`](#makeupbattlepartyplayer) | Fills a place with one of the protagonist's forms. |
| [`MakeUpCycle`](#makeupcycle) | Starts one of the battle's clocks. |
| [`MakeUpEnemySideBattlePartyData`](#makeupenemysidebattlepartydata) | Fills the enemies' places at the start of a battle. |
| [`MakeUpPlayerSideBattlePartyData`](#makeupplayersidebattlepartydata) | Fills the player's places from the party's data at the start of a battle. |
| [`MaxSkillTekisei`](#maxskilltekisei) | Sets all of a fighter's potentials to the highest. |
| [`ModeChange`](#modechange) | Turns an enemy into another kind, as bosses do between their forms. |
| [`NkmStockIn`](#nkmstockin) | Sends a demon of the player's from the field into the stock. |
| [`OnBattleNkmNum`](#onbattlenkmnum) | Counts the player's demons on the field. |
| [`OpenAnalyze`](#openanalyze) | Shows the player everything about an enemy, as after an analysis. |
| [`OverwriteBadStatus`](#overwritebadstatus) | Sets all of a fighter's ailments at once. |
| [`OverwriteCharge`](#overwritecharge) | Ends every charge of a fighter that cannot go together with a new one. |
| [`Replace`](#replace) | Lets two change places, or sends one back to the stock. |
| [`ReqCureBadStatus`](#reqcurebadstatus) | Draws which ailments a fighter gets over by themselves, and notes them for curing. |
| [`ReqCureBadStatusSide`](#reqcurebadstatusside) | Does what `ReqCureBadStatus` does, for the side whose turn it is. |
| [`ResetSkillTekisei`](#resetskilltekisei) | Sets a fighter's potentials back. |
| [`ReturnEnemy`](#returnenemy) | Sends the enemies that were called during the battle away. |
| [`SaveNowHP`](#savenowhp) | Remembers a fighter's HP for `GetPrevHPRatio`. |
| [`SaveNowHPAll`](#savenowhpall) | Remembers everybody's HP for `GetPrevHPRatio`. |
| [`SaveUserHP`](#saveuserhp) | Remembers the HP of whoever uses a skill. |
| [`SetActEndByBadStatus`](#setactendbybadstatus) | Notes which ailment ended a fighter's turn. |
| [`SetAidCounter`](#setaidcounter) | Sets one of a fighter's counters, within what that counter can be. |
| [`SetAidCounterByGodParamterAid`](#setaidcounterbygodparamteraid) | Raises or lowers a stat as the Miracles Enhanced Summon and Dread do, and lets it last as long as a skill's. |
| [`SetAidCounterMin`](#setaidcountermin) | Sets one of a fighter's counters to the lowest it can be. |
| [`SetBadStatus`](#setbadstatus) | Gives a fighter several ailments or takes them away. |
| [`SetBadStatusOne`](#setbadstatusone) | Gives a fighter an ailment or takes it away. Someone who guards stops when they fall asleep, are charmed or confused. |
| [`SetBAtkExtendValue`](#setbatkextendvalue) | Sets a number that changes a fighter's normal attack. |
| [`SetCharmSkillID`](#setcharmskillid) | Notes which skill a charmed fighter is made to use. |
| [`SetChkENTargetAllArray`](#setchkentargetallarray) | Notes that the enemies used something against the whole party this turn. |
| [`SetCounterAutoSkill`](#setcounterautoskill) | Notes the passive that makes a fighter strike back. |
| [`SetCounterSkill`](#setcounterskill) | Sets the skill a fighter strikes back with. |
| [`SetCureHPValue`](#setcurehpvalue) | Sets the healing that waits for a fighter. |
| [`SetCureMPValue`](#setcurempvalue) | Sets the MP that wait for a fighter. |
| [`SetDeadParam`](#setdeadparam) | Lets a fighter fall: 0 HP, every counter, command and ailment gone, and a demon of the player's is noted as fallen in the party's data. |
| [`SetDown`](#setdown) | Notes that a boss lies on the ground, or not. |
| [`SetElectrification`](#setelectrification) | Charges a fighter with electricity, or not. |
| [`SetEnemyBattleIn`](#setenemybattlein) | Puts an enemy into a free place. |
| [`SetHitOffset`](#sethitoffset) | Sets a number that changes how well a fighter hits. |
| [`SetHomeTransform`](#sethometransform) | Sets where a fighter stands when they do nothing. |
| [`SetHPMP`](#sethpmp) | Sets a fighter's HP or MP. |
| [`SetHPUpValue`](#sethpupvalue) | Sets how many HP the next healing gives beyond the maximum. |
| [`SetHPUpValueUI`](#sethpupvalueui) | Sets how many HP beyond the maximum the screen shows. |
| [`SetKuiLevel`](#setkuilevel) | Notes how a fighter just lived on. |
| [`SetKuiStop`](#setkuistop) | Notes that a fighter lived on after a deadly hit, for what is shown. |
| [`SetMagatsuhiDevilParamRate`](#setmagatsuhidevilparamrate) | Sets what a Magatsuhi demon is worth. |
| [`SetMagatsuhiDevilParamRateTable`](#setmagatsuhidevilparamratetable) | Sets the table with what a Magatsuhi demon is worth: its HP, stats, experience, Macca and items in percent. |
| [`SetMagatsuhiDevilSkillTable`](#setmagatsuhidevilskilltable) | Sets the table with the skills of Magatsuhi demons. |
| [`SetMitamaAnalyzeData`](#setmitamaanalyzedata) | Makes room to note what the player finds out about a Mitama in this battle. |
| [`SetNewPartyIn`](#setnewpartyin) | Lets an enemy who was won over join the player: on the field if fewer than three demons are there, else in the stock. |
| [`SetNextOrder`](#setnextorder) | Goes on to the next one in the order. |
| [`SetNowCommand`](#setnowcommand) | Sets what a fighter is about to do. |
| [`SetNowCommandSetAttack`](#setnowcommandsetattack) | Lets a fighter attack next. |
| [`SetNowCommandSetSkill`](#setnowcommandsetskill) | Lets a fighter use a skill next. |
| [`SetNowCommandTarget`](#setnowcommandtarget) | Sets whom a fighter is about to do it to. |
| [`SetNowCommandVarious`](#setnowcommandvarious) | Sets the kind of a fighter's next command and, for a skill, its number. |
| [`SetOrder`](#setorder) | Draws up the order of a turn, by agility. |
| [`SetPoisonDamageRate`](#setpoisondamagerate) | Sets the share of HP that poison takes from a fighter. |
| [`SetPrevCommand`](#setprevcommand) | Notes a fighter's command among what they did before. |
| [`SetPrevTurnInfoAbsAttr`](#setprevturninfoabsattr) | Notes for `GetPrevTurnInfo` that a fighter's attack with an element was drained this turn. |
| [`SetPrevTurnInfoAttrDamaged`](#setprevturninfoattrdamaged) | Notes for `GetPrevTurnInfo` that an element hit a fighter this turn. |
| [`SetPrevTurnInfoBlockAttr`](#setprevturninfoblockattr) | Notes for `GetPrevTurnInfo` that a fighter's attack with an element was blocked this turn. |
| [`SetPrevTurnInfoRefAttr`](#setprevturninforefattr) | Notes for `GetPrevTurnInfo` that a fighter's attack with an element was repelled this turn. |
| [`SetPrevTurnInfoWeakDamaged`](#setprevturninfoweakdamaged) | Notes for `GetPrevTurnInfo` that an element hit a fighter's weakness this turn. |
| [`SetReqCureBadStatus`](#setreqcurebadstatus) | Sets which ailments are about to be cured. |
| [`SetStealSkillTable`](#setstealskilltable) | Sets the table with the chances to steal a Magatsuhi skill. |
| [`SetUniqueSkillParty`](#setuniqueskillparty) | Remembers a copy of a fighter, for their Innate Skill. |
| [`SetUnit`](#setunit) | Sets a fighter's actor, the figure on the field. |
| [`SetUplifting`](#setuplifting) | Notes that a fighter's side has used a Magatsuhi skill whose effect lasts, or not. |
| [`SetUseSkill`](#setuseskill) | Notes that a skill was used now. |
| [`SharedBossHPRate`](#sharedbosshprate) | Gives bosses that share their HP the same share of HP. |
| [`SharedBossHPRatePartyIndex`](#sharedbosshpratepartyindex) | Gives bosses that share their HP the share this one has. |
| [`SortOrder`](#sortorder) | Sorts the order of this turn from a point on. |
| [`TakeOverDefenceAishou`](#takeoverdefenceaishou) | Shares what the player knows of an enemy's affinities with the kind in its `m_DefenceAishouRootDevilID`, and the other way round, where the two are the same. |
| [`UniqueSkill_ChangeTest`](#uniqueskill_changetest) | A test of the makers: lets one fighter turn into the kind of another. |
| [`UniqueSkill_SkillTekisei`](#uniqueskill_skilltekisei) | Works out what Innate Skills change in everybody's potentials. |
| [`UpdateActionAfter`](#updateactionafter) | Cleans up after a fighter has acted: moves the command among what they did before. |
| [`UpdateAid`](#updateaid) | Lets a fighter's raised and lowered stats get one turn older, and ends those with no turns left. |
| [`UpdateAidCycle`](#updateaidcycle) | Lets everybody's raised and lowered stats get one turn older. |
| [`UpdateBarrier`](#updatebarrier) | Lets a fighter's shields get one turn older, and ends those whose turns are over. |
| [`UpdateBossAishou`](#updatebossaishou) | Gives every enemy that changed its kind the affinities it should have now. |
| [`UpdateBossAishouTurnStart`](#updatebossaishouturnstart) | Makes enemies with the innate effect `E_UNIQUE_WEAK_TO_ABS` drain in this turn the elements that hit their weakness in the last one. |
| [`UpdateBossShareOpenAishou`](#updatebossshareopenaishou) | Shows the player for all parts of a boss what is known of one. |
| [`UpdateChkENTargetAllArray`](#updatechkentargetallarray) | Moves what `ChkENTargetAllArray` knows one turn back. |
| [`UpdateIsInFieldList`](#updateisinfieldlist) | Works out again who of a side is on the field. |
| [`UpdateOrder`](#updateorder) | Strikes those who fell or left out of the order of this turn: their places in `m_OrderList` become -1. |
| [`UpdateSlipCycle`](#updateslipcycle) | Works out how much poison takes from each one who is poisoned, and notes it in the counter `E_BTL_CNT_SLIP_DAM_2`. Nobody loses HP here. |
| [`UpdateUnitAveLocation`](#updateunitavelocation) | Works out the middle of both sides again. |
| [`UpdateUseSkillArray`](#updateuseskillarray) | Moves the skills the enemies used one turn back; it remembers 10 turns. |

### AddAidCounter

Adds to one of a fighter's counters, within what that counter can be.

```lua
AddAidCounter(partyIndex: integer, Type: E_BTL_CNT, Point: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `Type` | [E_BTL_CNT](../enums.md#e_btl_cnt) | which counter |
| `Point` | integer | how much; a negative number takes away |

**Called by** 1 function of the game's Blueprints, in `BattleActionTaskFactory`.

*Read in its code.*

### AddBadStatusRecCounter

Counts, for each ailment given, that a fighter had it once more.

```lua
AddBadStatusRecCounter(partyIndex: integer, status: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `status` | integer | the ailments, a bit for each |

**Called by** no Blueprint of the game.

*Read in its code.*

### AddBadStatusTurnCounter

Counts one more turn for each ailment a fighter has.

```lua
AddBadStatusTurnCounter(partyIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Called by** no Blueprint of the game.

*Read in its code.*

### AddBossFlag

Gives a fighter a boss's rule.

```lua
AddBossFlag(partyIndex: integer, inFlag: E_BTL_BOSS_FLAG)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `inFlag` | [E_BTL_BOSS_FLAG](../enums.md#e_btl_boss_flag) | the rule |

**Called by** no Blueprint of the game.

*Read in its code.*

### AddCureHPValue

Adds to the healing that waits for a fighter.

```lua
AddCureHPValue(partyIndex: integer, addValue: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `addValue` | integer | how many HP |

**Called by** no Blueprint of the game.

*Read in its code.*

### AddCureMPValue

Adds to the MP that wait for a fighter.

```lua
AddCureMPValue(partyIndex: integer, addValue: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `addValue` | integer | how many MP |

**Called by** no Blueprint of the game.

*Read in its code.*

### AddFlag

Gives a fighter a mark.

```lua
AddFlag(partyIndex: integer, inFlag: E_BTL_PARTY_STAT)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `inFlag` | [E_BTL_PARTY_STAT](../enums.md#e_btl_party_stat) | the mark |

**Called by** 4 functions of the game's Blueprints, in `BattleMain`, `BattlePartySystem`.

*Read in its code.*

### AddFlag2

Gives a fighter a mark of the second kind.

```lua
AddFlag2(partyIndex: integer, inFlag: E_BTL_PARTY_STAT2)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `inFlag` | [E_BTL_PARTY_STAT2](../enums.md#e_btl_party_stat2) | the mark |

**Called by** 7 functions of the game's Blueprints, in `BattleActionTaskFactory`, `BattleMain`, `BattlePartySystem`.

*Read in its code.*

### AddFlag2All

Gives everybody a mark of the second kind.

```lua
AddFlag2All(inFlag: E_BTL_PARTY_STAT2)
```

| Takes | Type | |
| --- | --- | --- |
| `inFlag` | [E_BTL_PARTY_STAT2](../enums.md#e_btl_party_stat2) | the mark |

**Called by** no Blueprint of the game.

*Read in its code.*

### AddFlag2SideAll

Gives everybody of a side a mark of the second kind.

```lua
AddFlag2SideAll(side: E_BTL_SIDE, inFlag: E_BTL_PARTY_STAT2)
```

| Takes | Type | |
| --- | --- | --- |
| `side` | [E_BTL_SIDE](../enums.md#e_btl_side) | `"E_BTL_SIDE_PLAYER"` or `"E_BTL_SIDE_ENEMY"` |
| `inFlag` | [E_BTL_PARTY_STAT2](../enums.md#e_btl_party_stat2) | the mark |

**Called by** no Blueprint of the game.

*Read in its code.*

### AddFlagAll

Gives everybody a mark.

```lua
AddFlagAll(inFlag: E_BTL_PARTY_STAT)
```

| Takes | Type | |
| --- | --- | --- |
| `inFlag` | [E_BTL_PARTY_STAT](../enums.md#e_btl_party_stat) | the mark |

**Called by** no Blueprint of the game.

*Read in its code.*

### AddFlagSideAll

Gives everybody of a side a mark.

```lua
AddFlagSideAll(side: E_BTL_SIDE, inFlag: E_BTL_PARTY_STAT)
```

| Takes | Type | |
| --- | --- | --- |
| `side` | [E_BTL_SIDE](../enums.md#e_btl_side) | `"E_BTL_SIDE_PLAYER"` or `"E_BTL_SIDE_ENEMY"` |
| `inFlag` | [E_BTL_PARTY_STAT](../enums.md#e_btl_party_stat) | the mark |

**Called by** no Blueprint of the game.

*Read in its code.*

### AddHPMP

Adds HP or MP to a fighter; a negative number takes away. It stays between 0 and the maximum. An enemy's MP never changes this way.

```lua
AddHPMP(partyIndex: integer, InValue: integer, isHP: boolean, isIgnoreDebugFlag: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `InValue` | integer | how much |
| `isHP` | boolean | true for HP, false for MP |
| `isIgnoreDebugFlag` | boolean | true also when the makers' tests keep HP as they are; the game gives false |

**Called by** 1 function of the game's Blueprints, in `BattlePartySystem`.

*Read in its code.*

### AddIsInFieldList

Adds a fighter to those of a side who are on the field.

```lua
AddIsInFieldList(side: E_BTL_SIDE, partyIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `side` | [E_BTL_SIDE](../enums.md#e_btl_side) | `"E_BTL_SIDE_PLAYER"` or `"E_BTL_SIDE_ENEMY"` |
| `partyIndex` | integer | the fighter's place in the battle |

**Called by** 1 function of the game's Blueprints, in `BattlePartySystem`.

*Read in its code. From the game's own Blueprints that use it.*

### AddMagatsuhiDevilSkillTable

Adds a skill to those of Magatsuhi demons.

```lua
AddMagatsuhiDevilSkillTable(MagatsuhiDevilSkillTableRow: MagatsuhiDevilSkillRow)
```

| Takes | Type | |
| --- | --- | --- |
| `MagatsuhiDevilSkillTableRow` | [MagatsuhiDevilSkillRow](../structs.md#magatsuhidevilskillrow) | the skill |

**Called by** no Blueprint of the game.

*Read in its code.*

### AddOrder

Lets a fighter who came later act in this turn too.

```lua
AddOrder(partyIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Called by** no Blueprint of the game.

*Read in its code.*

### AddOrderArray

Lets several fighters who came later act in this turn too.

```lua
AddOrderArray(partyIndexArray: list of integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndexArray` | list of integer | their places |

**Called by** no Blueprint of the game.

*Read in its code.*

### AddPrevTurnInfoMinusDamageNum

Raises the number `m_MinusDamageNum` of `GetPrevTurnInfo`: how often a fighter was hit in a weakness this turn.

```lua
AddPrevTurnInfoMinusDamageNum(partyIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Called by** no Blueprint of the game.

*Read in its code.*

### ApplyBarrierSkillIncludedDefenceAishou

Works out again a fighter's affinities with their shields, as the player is shown them. Call it after DebugSetAishou.

```lua
ApplyBarrierSkillIncludedDefenceAishou(partyIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Called by** no Blueprint of the game.

*Read in its code.*

### ApplyBossFlag

Gives an enemy the boss's rules of its record.

```lua
ApplyBossFlag(partyIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Called by** no Blueprint of the game.

*Read in its code.*

### ApplyCure

Gives a fighter HP and MP and takes ailments from them.

```lua
ApplyCure(partyIndex: integer, hpCure: integer, mpCure: integer, bst: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `hpCure` | integer | how many HP |
| `mpCure` | integer | how many MP |
| `bst` | integer | the ailments, a bit for each |

**Called by** no Blueprint of the game.

*Read in its code.*

### ApplyDamage

Takes HP and MP from a fighter and gives them ailments, as an attack does. It counts as being hit.

```lua
ApplyDamage(partyIndex: integer, hpDamage: integer, mpDamage: integer, bst: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `hpDamage` | integer | how many HP |
| `mpDamage` | integer | how many MP |
| `bst` | integer | the ailments, a bit for each |

**Called by** no Blueprint of the game.

*Read in its code.*

### ApplyRenzokuBattle

Gets everybody ready for the next battle in a row.

```lua
ApplyRenzokuBattle()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### ApplySkillAidCounter

Gives a fighter what a skill does beside its damage: raised and lowered stats, shields, charges.

```lua
ApplySkillAidCounter(partyIndex: integer, SkillId: integer, srcPartyIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `SkillId` | integer | the skill's number |
| `srcPartyIndex` | integer | who uses the skill |

**Called by** no Blueprint of the game.

*Read in its code.*

### ApplySkillAidCounterCore

Does what `ApplySkillAidCounter` does, for a skill you give with all its data.

```lua
ApplySkillAidCounterCore(partyIndex: integer, Data: SkillBaseData, srcPartyIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `Data` | [SkillBaseData](../structs.md#skillbasedata) | the skill |
| `srcPartyIndex` | integer | who uses the skill |

**Called by** no Blueprint of the game.

*Read in its code.*

### BstDamageKuishibari

Lets a fighter live on after deadly damage from an ailment, if a skill or an item allows it.

```lua
BstDamageKuishibari(partyIndex: integer) -> E_KUISHIBARI_LEVEL
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** how they live on, or `"E_KUISHIBARI_LEVEL_NONE"`

**Called by** 1 function of the game's Blueprints, in `BattleActionTaskFactory`.

*Read in its code. From the game's own Blueprints that use it.*

### CalcAishouSuitableTargetSelect

Tells which of several elements works best on a target.

```lua
CalcAishouSuitableTargetSelect(srcPartyIndex: integer, dstPartyIndex: integer, aishouArray: list of E_ATTRIBUTE_TYPE) -> E_ATTRIBUTE_TYPE
```

| Takes | Type | |
| --- | --- | --- |
| `srcPartyIndex` | integer | the attacker's place |
| `dstPartyIndex` | integer | the target's place |
| `aishouArray` | list of [E_ATTRIBUTE_TYPE](../enums.md#e_attribute_type) | the elements |

**Gives** [E_ATTRIBUTE_TYPE](../enums.md#e_attribute_type)

**Called by** 1 function of the game's Blueprints, in `BattlePartySystem`.

*From the game's own Blueprints that use it.*

### CalcMoonAgeTurn

Lets the skills that wait for a new moon come one turn closer, for everybody.

```lua
CalcMoonAgeTurn()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### CheckBadStatus

Tells whether a fighter has an ailment. `"E_BAD_STATUS_DEAD"` asks whether they have fallen.

```lua
CheckBadStatus(partyIndex: integer, status: E_BAD_STATUS) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `status` | [E_BAD_STATUS](../enums.md#e_bad_status) | the ailment |

**Gives** boolean

**Called by** 10 functions of the game's Blueprints, in `BattleActionTaskFactory`, `BattleMain`, `BattlePartySystem`.

*Read in its code. Seen in the running game.*

### CheckBadStatusActEnd

Tells which ailment keeps a fighter from acting.

```lua
CheckBadStatusActEnd(partyIndex: integer) -> E_BAD_STATUS
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** [E_BAD_STATUS](../enums.md#e_bad_status)

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### CheckBadStatusAny

Tells whether a fighter has any ailment, or has fallen.

```lua
CheckBadStatusAny(partyIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### CheckBadStatusNaturalyCure

Tells which ailments a fighter gets over by themselves now, by chance.

```lua
CheckBadStatusNaturalyCure(partyIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** the ailments, a bit for each

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### CheckBossFlag

Tells whether a boss has a rule of its own, such as "cannot be aimed at" or "does not fall at 0 HP".

```lua
CheckBossFlag(partyIndex: integer, inFlag: E_BTL_BOSS_FLAG) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `inFlag` | [E_BTL_BOSS_FLAG](../enums.md#e_btl_boss_flag) | the rule |

**Gives** boolean

**Called by** 4 functions of the game's Blueprints, in `BattleActionTaskFactory`, `BattlePartySystem`, `BattleTargetSelect`.

*Read in its code. Seen in the running game.*

### CheckBossFlagMember

Tells whether somebody of a side has a boss's rule.

```lua
CheckBossFlagMember(side: E_BTL_SIDE, flag: E_BTL_BOSS_FLAG) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `side` | [E_BTL_SIDE](../enums.md#e_btl_side) | `"E_BTL_SIDE_PLAYER"` or `"E_BTL_SIDE_ENEMY"` |
| `flag` | [E_BTL_BOSS_FLAG](../enums.md#e_btl_boss_flag) | the rule |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### CheckEnemyLoseBattleEnd

Tells whether the player has won: no enemy that matters is left.

```lua
CheckEnemyLoseBattleEnd() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BattlePartySystem`.

*From the game's own Blueprints that use it.*

### CheckFlag

Tells whether a fighter has a mark, such as "the protagonist", "in the stock" or "guards".

```lua
CheckFlag(partyIndex: integer, inFlag: E_BTL_PARTY_STAT) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `inFlag` | [E_BTL_PARTY_STAT](../enums.md#e_btl_party_stat) | the mark |

**Gives** boolean

**Called by** 11 functions of the game's Blueprints, in `BattlePartySystem`.

**See** [`AddFlag`](#addflag), [`CheckFlag2`](#checkflag2)

*Read in its code. Seen in the running game.*

### CheckFlag2

Tells whether a fighter has a mark of the second kind, such as "was hit" or "a guest".

```lua
CheckFlag2(partyIndex: integer, inFlag: E_BTL_PARTY_STAT2) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `inFlag` | [E_BTL_PARTY_STAT2](../enums.md#e_btl_party_stat2) | the mark |

**Gives** boolean

**Called by** 9 functions of the game's Blueprints, in `BattleMain`, `BattlePartySystem`, `BattleTargetSelect`.

**See** [`AddFlag2`](#addflag2), [`CheckFlag`](#checkflag)

*Read in its code. Seen in the running game.*

### CheckHiddenTarget

Lets a boss be chosen as a target again when none of the others who shielded it is left. While some are, it notes for the boss how many, and how their attack bonuses change it.

```lua
CheckHiddenTarget()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### CheckMagatsuhiDevil

Tells whether a fighter is a Magatsuhi demon, an enemy in a cloud of Magatsuhi.

```lua
CheckMagatsuhiDevil(partyIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BattlePartySystem`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### CheckMitama

Tells whether a fighter is an enemy of the family Mitama.

```lua
CheckMitama(partyIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BattlePartySystem`.

*Read in its code. From the game's own Blueprints that use it.*

### CheckNowMagatsuhiSkill

Tells whether a Magatsuhi skill still works for a fighter.

```lua
CheckNowMagatsuhiSkill(partyIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### CheckReqCureBadStatus

Tells whether an ailment is about to be cured.

```lua
CheckReqCureBadStatus(partyIndex: integer, status: E_BAD_STATUS) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `status` | [E_BAD_STATUS](../enums.md#e_bad_status) | the ailment |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### CheckUniqueSkillKantuu

Tells whether an attack would go through the target's resistance.

```lua
CheckUniqueSkillKantuu(srcIndex: integer, dstIndex: integer, isKantuu: boolean, isForceNormalAttack: boolean) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `srcIndex` | integer | the attacker's place |
| `dstIndex` | integer | the target's place |
| `isKantuu` | boolean | true if the skill pierces anyway |
| `isForceNormalAttack` | boolean | true for a normal attack, whatever the attacker is about to do |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BattlePartySystem`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### CheckUseKuiSkill

Tells whether a fighter would live on after a deadly hit, and with which skill or item.

```lua
CheckUseKuiSkill(partyIndex: integer) -> E_KUISHIBARI_LEVEL
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** [E_KUISHIBARI_LEVEL](../enums.md#e_kuishibari_level)

**Called by** no Blueprint of the game.

**See** [`BstDamageKuishibari`](#bstdamagekuishibari)

*Read in its code.*

### CheckUseMagatsuhiSkill

Tells whether a fighter can use a Magatsuhi skill.

```lua
CheckUseMagatsuhiSkill(partyIndex: integer, SkillId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `SkillId` | integer | the skill's number |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### ChkENTargetAllArray

Tells whether the enemies used something against the whole party in the last turns.

```lua
ChkENTargetAllArray(Turn: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Turn` | integer | how many turns back |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### ChkUseSkill

Tells whether a skill was used in the last turns.

```lua
ChkUseSkill(Turn: integer, SkillId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Turn` | integer | how many turns, this one counted |
| `SkillId` | integer | the skill's number |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### ClampHP

Brings HP beyond the maximum back to the maximum.

```lua
ClampHP(partyIndex: integer, battleAfter: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `battleAfter` | boolean | true to write the player's HP and MP into the party's data too |

**Called by** no Blueprint of the game.

*Read in its code.*

### ClearActionParamAll

Sets back what everybody on the field keeps for one action only.

```lua
ClearActionParamAll()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### ClearAid

Sets a fighter's raised and lowered stats back.

```lua
ClearAid(partyIndex: integer, is_magatsuhi_skill: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `is_magatsuhi_skill` | boolean | true to end only what is raised |

**Called by** no Blueprint of the game.

*Read in its code.*

### ClearAidCounter

Sets one of a fighter's counters to 0.

```lua
ClearAidCounter(partyIndex: integer, Type: E_BTL_CNT)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `Type` | [E_BTL_CNT](../enums.md#e_btl_cnt) | which counter |

**Called by** no Blueprint of the game.

*Read in its code.*

### ClearBarrierAidCounter

Ends a fighter's shields.

```lua
ClearBarrierAidCounter(partyIndex: integer, isKarnClear: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `isKarnClear` | boolean | true to end the shields that reflect too |

**Called by** no Blueprint of the game.

*Read in its code.*

### ClearBstCount

Sets a fighter's counters of ailments to 0.

```lua
ClearBstCount(partyIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Called by** no Blueprint of the game.

*Read in its code.*

### ClearBstCountAll

Sets everybody's counters of ailments to 0.

```lua
ClearBstCountAll()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### ClearCharData

Empties a fighter's stats and skills.

```lua
ClearCharData(partyIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Called by** no Blueprint of the game.

*Read in its code.*

### ClearCharmSkillID

Forgets which skill a charmed fighter was made to use.

```lua
ClearCharmSkillID(partyIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Called by** 1 function of the game's Blueprints, in `BattleActionTaskFactory`.

*Read in its code. From the game's own Blueprints that use it.*

### ClearCounter

Forgets the passive that made a fighter strike back.

```lua
ClearCounter(partyIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Called by** no Blueprint of the game.

*Read in its code.*

### ClearEnemyPartyDataAll

Empties all places of the enemies.

```lua
ClearEnemyPartyDataAll()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### ClearIsInFieldList

Takes everybody of a side from the field's list.

```lua
ClearIsInFieldList(side: E_BTL_SIDE)
```

| Takes | Type | |
| --- | --- | --- |
| `side` | [E_BTL_SIDE](../enums.md#e_btl_side) | `"E_BTL_SIDE_PLAYER"` or `"E_BTL_SIDE_ENEMY"` |

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*Read in its code. From the game's own Blueprints that use it.*

### ClearMagatsuhiSkillCounter

Sets the counters of Magatsuhi skills to 0 for a fighter.

```lua
ClearMagatsuhiSkillCounter(partyIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Called by** no Blueprint of the game.

*Read in its code.*

### ClearMitamaAnalyzeData

Forgets what the player has found out about a Mitama in this battle.

```lua
ClearMitamaAnalyzeData(partyIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Called by** no Blueprint of the game.

*Read in its code.*

### ClearMitamaAnalyzeDataAll

Forgets what the player has found out about all Mitama in this battle.

```lua
ClearMitamaAnalyzeDataAll()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### ClearNowCommand

Forgets what a fighter was about to do.

```lua
ClearNowCommand(partyIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Called by** 1 function of the game's Blueprints, in `BattlePartySystem`.

*Read in its code. From the game's own Blueprints that use it.*

### ClearParty

Empties a place.

```lua
ClearParty(targetIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `targetIndex` | integer | the place |

**Called by** 3 functions of the game's Blueprints, in `BattleMain`, `BattlePartySystem`.

*Read in its code. From the game's own Blueprints that use it.*

### ClearPartyData

Empties a fighter's stats and skills.

```lua
ClearPartyData(partyIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Called by** no Blueprint of the game.

*Read in its code.*

### ClearPrevTurnInfo

Starts a new turn for `GetPrevTurnInfo`: every turn moves one back.

```lua
ClearPrevTurnInfo(partyIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Called by** no Blueprint of the game.

*Read in its code.*

### ClearRenzokuSkillParam

Ends what a skill that is used several times in a row has counted.

```lua
ClearRenzokuSkillParam()
```

**Called by** 2 functions of the game's Blueprints, in `BattleCharAction`.

*From the game's own Blueprints that use it.*

### ClearReqCureBadStatus

Notes that no ailment is about to be cured any more.

```lua
ClearReqCureBadStatus(partyIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Called by** 2 functions of the game's Blueprints, in `BattleMain`.

*Read in its code. From the game's own Blueprints that use it.*

### ClearSavedUserHP

Forgets the HP that `SaveUserHP` remembered.

```lua
ClearSavedUserHP()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### ClearSlipDamage

Ends the damage a fighter takes each turn.

```lua
ClearSlipDamage(partyIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Called by** no Blueprint of the game.

*Read in its code.*

### ConditionMapUpdate

Works out again which signs a fighter shows.

```lua
ConditionMapUpdate(partyIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Called by** no Blueprint of the game.

*Read in its code.*

### ConstPartyMax

Tells how many places there are: 110.

```lua
ConstPartyMax() -> integer
```

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### ConstStockNum

Tells how many places the stock has: 40.

```lua
ConstStockNum() -> integer
```

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### ConstStockStart

Tells the first place of the stock: 70.

```lua
ConstStockStart() -> integer
```

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### ControlParameterBattleEndByStock

Brings the demons in the stock back to the party's data at the end of a battle: HP, MP, and on a loss at least 1 HP.

```lua
ControlParameterBattleEndByStock()
```

**Called by** 2 functions of the game's Blueprints, in `BattleMain`.

*Read in its code. From the game's own Blueprints that use it.*

### CopyMitamaAnalyzeData

Gives a fighter what the player has found out about another one.

```lua
CopyMitamaAnalyzeData(partyIndex: integer, AnalyzeData: AnalyzeData)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `AnalyzeData` | [AnalyzeData](../structs.md#analyzedata) | what is known |

**Called by** no Blueprint of the game.

*Read in its code.*

### CureHPMPAutoSkill

Gives a fighter the HP and MP that their passives restore.

```lua
CureHPMPAutoSkill(partyIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Called by** no Blueprint of the game.

*Read in its code.*

### DebugSetAishou

Sets a fighter's affinity to an element.

```lua
DebugSetAishou(partyIndex: integer, attr: E_ATTRIBUTE_TYPE, InValue: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `attr` | [E_ATTRIBUTE_TYPE](../enums.md#e_attribute_type) | the element |
| `InValue` | integer | the percent of damage taken, such as 125 for weak, 50 for resist, 0 for block |

**Called by** 1 function of the game's Blueprints, in `BattlePartySystem`.

*Read in its code. From the game's own Blueprints that use it.*

### DebugSetAutoSkill

A help for the makers; it does nothing in the retail game.

```lua
DebugSetAutoSkill(partyIndex: integer, Slot: integer, SkillId: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `Slot` | integer |  |
| `SkillId` | integer | the skill's number |

**Called by** 1 function of the game's Blueprints, in `BattlePartySystem`.

*Read in its code.*

### DebugSetLevel

Sets a fighter's level for this battle. Their stats stay.

```lua
DebugSetLevel(partyIndex: integer, Level: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `Level` | integer | the level |

**Called by** 1 function of the game's Blueprints, in `BattlePartySystem`.

*Read in its code. From the game's own Blueprints that use it.*

### DebugSetParamter

Sets one of a fighter's stats for this battle.

```lua
DebugSetParamter(partyIndex: integer, Type: E_ABILITY_TYPE, Value: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `Type` | [E_ABILITY_TYPE](../enums.md#e_ability_type) | which stat |
| `Value` | integer | the new number |

**Called by** 1 function of the game's Blueprints, in `BattlePartySystem`.

*Read in its code. From the game's own Blueprints that use it.*

### DebugSetSkill

Puts a skill in one of a fighter's slots for this battle.

```lua
DebugSetSkill(partyIndex: integer, Slot: integer, SkillId: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `Slot` | integer | the slot, from 0 |
| `SkillId` | integer | the skill's number |

**Called by** 1 function of the game's Blueprints, in `BattlePartySystem`.

*Read in its code. From the game's own Blueprints that use it.*

### DebugSetTekisei

Sets one of a fighter's potentials.

```lua
DebugSetTekisei(partyIndex: integer, Tekisei: E_SKILL_TEKISEI_CATEGORY, InValue: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `Tekisei` | [E_SKILL_TEKISEI_CATEGORY](../enums.md#e_skill_tekisei_category) | which potential |
| `InValue` | integer | the new number |

```lua
unreal.object.call(party, "DebugSetTekisei", 5, "E_SKILL_TEKISEI_CATEGORY_FIRE", 9)
```

**Called by** 1 function of the game's Blueprints, in `BattlePartySystem`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### DebugSetUniqueLevel

Gives a fighter an Innate Skill for this battle.

```lua
DebugSetUniqueLevel(partyIndex: integer, SkillId: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `SkillId` | integer | the skill's number, a passive one from 400 on |

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*Read in its code. From the game's own Blueprints that use it.*

### DelBadStatusTurnCounter

Sets the turn counters of all ailments a fighter does not have to a new start.

```lua
DelBadStatusTurnCounter(partyIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Called by** 1 function of the game's Blueprints, in `BattlePartySystem`.

*Read in its code. From the game's own Blueprints that use it.*

### DelBossFlag

Takes a boss's rule from a fighter.

```lua
DelBossFlag(partyIndex: integer, inFlag: E_BTL_BOSS_FLAG)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `inFlag` | [E_BTL_BOSS_FLAG](../enums.md#e_btl_boss_flag) | the rule |

**Called by** no Blueprint of the game.

*Read in its code.*

### DelBossFlagPartyList

Takes several boss's rules from everybody.

```lua
DelBossFlagPartyList(flagArray: list of E_BTL_BOSS_FLAG)
```

| Takes | Type | |
| --- | --- | --- |
| `flagArray` | list of [E_BTL_BOSS_FLAG](../enums.md#e_btl_boss_flag) | the rules |

**Called by** no Blueprint of the game.

*Read in its code.*

### DelFlag

Takes a mark from a fighter.

```lua
DelFlag(partyIndex: integer, inFlag: E_BTL_PARTY_STAT)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `inFlag` | [E_BTL_PARTY_STAT](../enums.md#e_btl_party_stat) | the mark |

**Called by** 3 functions of the game's Blueprints, in `BattlePartySystem`.

*Read in its code.*

### DelFlag2

Takes a mark of the second kind from a fighter.

```lua
DelFlag2(partyIndex: integer, inFlag: E_BTL_PARTY_STAT2)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `inFlag` | [E_BTL_PARTY_STAT2](../enums.md#e_btl_party_stat2) | the mark |

**Called by** 4 functions of the game's Blueprints, in `BattlePartySystem`.

*From the game's own Blueprints that use it.*

### DelFlag2All

Takes a mark of the second kind from everybody.

```lua
DelFlag2All(inFlag: E_BTL_PARTY_STAT2)
```

| Takes | Type | |
| --- | --- | --- |
| `inFlag` | [E_BTL_PARTY_STAT2](../enums.md#e_btl_party_stat2) | the mark |

**Called by** no Blueprint of the game.

*Read in its code.*

### DelFlag2SideAll

Takes a mark of the second kind from everybody of a side.

```lua
DelFlag2SideAll(side: E_BTL_SIDE, inFlag: E_BTL_PARTY_STAT2)
```

| Takes | Type | |
| --- | --- | --- |
| `side` | [E_BTL_SIDE](../enums.md#e_btl_side) | `"E_BTL_SIDE_PLAYER"` or `"E_BTL_SIDE_ENEMY"` |
| `inFlag` | [E_BTL_PARTY_STAT2](../enums.md#e_btl_party_stat2) | the mark |

**Called by** no Blueprint of the game.

*Read in its code.*

### DelFlagAll

Takes a mark from everybody.

```lua
DelFlagAll(inFlag: E_BTL_PARTY_STAT)
```

| Takes | Type | |
| --- | --- | --- |
| `inFlag` | [E_BTL_PARTY_STAT](../enums.md#e_btl_party_stat) | the mark |

**Called by** no Blueprint of the game.

*Read in its code.*

### DelFlagSideAll

Takes a mark from everybody of a side.

```lua
DelFlagSideAll(side: E_BTL_SIDE, inFlag: E_BTL_PARTY_STAT)
```

| Takes | Type | |
| --- | --- | --- |
| `side` | [E_BTL_SIDE](../enums.md#e_btl_side) | `"E_BTL_SIDE_PLAYER"` or `"E_BTL_SIDE_ENEMY"` |
| `inFlag` | [E_BTL_PARTY_STAT](../enums.md#e_btl_party_stat) | the mark |

**Called by** no Blueprint of the game.

*Read in its code.*

### DelIsInFieldList

Takes a fighter from those of a side who are on the field.

```lua
DelIsInFieldList(side: E_BTL_SIDE, partyIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `side` | [E_BTL_SIDE](../enums.md#e_btl_side) | `"E_BTL_SIDE_PLAYER"` or `"E_BTL_SIDE_ENEMY"` |
| `partyIndex` | integer | the fighter's place in the battle |

**Called by** 1 function of the game's Blueprints, in `BattlePartySystem`.

*From the game's own Blueprints that use it.*

### DownRecovery

Lets a boss who lies on the ground get up again, and ends the rules that held until then.

```lua
DownRecovery(partyIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Called by** no Blueprint of the game.

*Read in its code.*

### EscapeFailedForPlayer

A help for the makers; it does nothing in the retail game.

```lua
EscapeFailedForPlayer()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### ExecuteActEnd

Notes that a fighter has acted.

```lua
ExecuteActEnd(partyIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Called by** no Blueprint of the game.

*Read in its code.*

### ExpendActionCycle

Uses up a fighter's turn: they can act no more and are not the next. Then it does the same as `CheckHiddenTarget`.

```lua
ExpendActionCycle(partyIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Called by** no Blueprint of the game.

*Read in its code.*

### GetActCharmSkill

Draws what a charmed fighter does for the other side: one of its healing skills, and one that raises stats, Tetrakarn or Makarakarn. A stat that is at its highest for everyone there is left out.

```lua
GetActCharmSkill(partyIndex: integer) -> repair: integer, repairIndex: list of integer, aid: integer, aidIndex: list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** `repair` (integer), `repairIndex` (list of integer), `aid` (integer), `aidIndex` (list of integer)

**Called by** no Blueprint of the game.

*Read in its code. From the game's own Blueprints that use it.*

### GetActEndByBadStatus

Tells which ailment ended a fighter's turn.

```lua
GetActEndByBadStatus(partyIndex: integer) -> E_BAD_STATUS
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** [E_BAD_STATUS](../enums.md#e_bad_status)

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetActList

Lists who acts now: one place.

```lua
GetActList() -> list of integer
```

**Gives** list of integer

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*Read in its code. Seen in the running game.*

### GetActPassNum

Tells how much others have done since a fighter last acted.

```lua
GetActPassNum(partyIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetAidCounter

Tells one of a fighter's counters: how far a stat is raised, how many turns a shield stays …

```lua
GetAidCounter(partyIndex: integer, Type: E_BTL_CNT) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `Type` | [E_BTL_CNT](../enums.md#e_btl_cnt) | which counter |

**Gives** integer

**Called by** 8 functions of the game's Blueprints, in `BattleEventSystem`, `BattleMain`, `BattlePartySystem`.

**See** [`SetAidCounter`](#setaidcounter)

*Read in its code. Seen in the running game.*

### GetAllIsInFieldList

Lists the places of everybody on the field, the player's side first.

```lua
GetAllIsInFieldList() -> list of integer
```

**Gives** list of integer

**Called by** 7 functions of the game's Blueprints, in `BattleMain`, `BattlePartySystem`, `BattleTargetSelect`.

*Read in its code. Seen in the running game.*

### GetAllIsInFieldPartyData

Lists the data of everybody on the field.

```lua
GetAllIsInFieldPartyData(isTargetOnly: boolean) -> list of BtlParty
```

| Takes | Type | |
| --- | --- | --- |
| `isTargetOnly` | boolean | true for those who can be attacked only |

**Gives** list of [BtlParty](../structs.md#btlparty)

**Called by** 1 function of the game's Blueprints, in `BattlePartySystem`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetAllIsLogicList

Lists the places of everybody the battle counts with.

```lua
GetAllIsLogicList() -> list of integer
```

**Gives** list of integer

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetAllIsTargetList

Lists the places of everybody who can be attacked now.

```lua
GetAllIsTargetList() -> list of integer
```

**Gives** list of integer

**Called by** 7 functions of the game's Blueprints, in `BattlePartySystem`, `BattleTargetSelect`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetAllOfBattleUnitList

Lists the actor of every place from 0 to 109.

```lua
GetAllOfBattleUnitList() -> list of Actor
```

**Gives** list of Actor

> [!WARNING]
> Empty places have no actor. Before you use one, ask `IsExist` for its place, which is its number in the list minus 1.

**Called by** 1 function of the game's Blueprints, in `BattlePartySystem`.

*Read in its code. From the game's own Blueprints that use it.*

### GetAutoSkillExtraEffectRate

Multiplies what a fighter's passives give for an effect.

```lua
GetAutoSkillExtraEffectRate(partyIndex: integer, Value: E_AUTO_SKILL_EXTRA_EFFECT, is_large: boolean) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `Value` | [E_AUTO_SKILL_EXTRA_EFFECT](../enums.md#e_auto_skill_extra_effect) | the effect |
| `is_large` | boolean | true for the largest one instead of the product |

**Gives** number

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetAutoSkillExtraEffectValue

Adds up what a fighter's passives give for an effect.

```lua
GetAutoSkillExtraEffectValue(partyIndex: integer, Value: E_AUTO_SKILL_EXTRA_EFFECT, is_large: boolean) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `Value` | [E_AUTO_SKILL_EXTRA_EFFECT](../enums.md#e_auto_skill_extra_effect) | the effect |
| `is_large` | boolean | true for the largest one instead of the sum |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetAutoSkillIncludedDefenceAishou

Lists a fighter's affinities with what their passives change.

```lua
GetAutoSkillIncludedDefenceAishou(partyIndex: integer) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** list of integer

**Called by** no Blueprint of the game.

*Read in its code.*

### GetBadStatus

Tells all of a fighter's ailments as one number, with a bit for each.

```lua
GetBadStatus(partyIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** integer

**Called by** 4 functions of the game's Blueprints, in `BattleMain`, `BattlePartySystem`.

**See** [`CheckBadStatus`](#checkbadstatus)

*Read in its code. Seen in the running game.*

### GetBadStatusCounter

Tells how many turns a fighter has had an ailment.

```lua
GetBadStatusCounter(partyIndex: integer, status: E_BAD_STATUS) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `status` | [E_BAD_STATUS](../enums.md#e_bad_status) | the ailment |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetBadStatusDamage

Tells the HP an ailment costs a fighter now.

```lua
GetBadStatusDamage(partyIndex: integer, status: E_BAD_STATUS) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `status` | [E_BAD_STATUS](../enums.md#e_bad_status) | the ailment |

**Gives** integer

**Called by** 2 functions of the game's Blueprints, in `BattleMain`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetBadStatusMPDamage

Tells the MP an ailment costs a fighter now.

```lua
GetBadStatusMPDamage(partyIndex: integer, status: E_BAD_STATUS) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `status` | [E_BAD_STATUS](../enums.md#e_bad_status) | the ailment |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetBarrierSkillIncludedDefenceAishou

Lists a fighter's affinities with what their shields change.

```lua
GetBarrierSkillIncludedDefenceAishou(partyIndex: integer) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** list of integer

**Called by** no Blueprint of the game.

*Read in its code.*

### GetBattleEnemyNumber

Counts the enemies on the field.

```lua
GetBattleEnemyNumber() -> integer
```

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BattlePartySystem`.

*Read in its code. From the game's own Blueprints that use it.*

### GetBattleEnemyPartyIndexByIndex

Tells the place of an enemy by its rank on the field.

```lua
GetBattleEnemyPartyIndexByIndex(InIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | 0 for the first enemy, 1 for the second … |

**Gives** the place, or -1

**Called by** 1 function of the game's Blueprints, in `BattlePartySystem`.

*Read in its code. From the game's own Blueprints that use it.*

### GetBattlePartyIndexByNkmIndex

Tells the place of a demon of the player's in the battle.

```lua
GetBattlePartyIndexByNkmIndex(InNkmIndex: integer, InPlayerIndex: integer, InType: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InNkmIndex` | integer | the demon's place in the party's data, from 0; -1 for the protagonist |
| `InPlayerIndex` | integer | for the protagonist, their place in the battle |
| `InType` | integer | 0 for the field, 1 for the stock |

**Gives** the place, or -1

**Called by** 2 functions of the game's Blueprints, in `BattleMain`, `BattlePartySystem`.

*Read in its code. From the game's own Blueprints that use it.*

### GetBossRushChallengeModeAnalyzeData

Tells what the player has found out about an enemy of the Challenge Mode in this battle.

```lua
GetBossRushChallengeModeAnalyzeData(partyIndex: integer) -> AnalyzeData
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** [AnalyzeData](../structs.md#analyzedata)

**Called by** 1 function of the game's Blueprints, in `BattlePartySystem`.

*From the game's own Blueprints that use it.*

### GetBtlCharaData

Gives a fighter's stats, skills and affinities in the battle, a copy.

```lua
GetBtlCharaData(partyIndex: integer) -> BtlCharData
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** [BtlCharData](../structs.md#btlchardata)

**Called by** 9 functions of the game's Blueprints, in `BattleActionTaskFactory`, `BattleEventSystem`, `BattleMain`, `BattlePartySystem`.

*Read in its code. Seen in the running game.*

### GetBtlPartyData

Gives all of a fighter's data in the battle, a copy.

```lua
GetBtlPartyData(partyIndex: integer) -> BtlParty
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** [BtlParty](../structs.md#btlparty)

**Called by** 12 functions of the game's Blueprints, in `BattleActionTaskFactory`, `BattleMain`, `BattlePartySystem`, `BattleResult`.

**See** [`GetBtlCharaData`](#getbtlcharadata)

*Read in its code. Seen in the running game.*

### GetCanActList

Lists those in the order of this turn who can still act.

```lua
GetCanActList() -> list of integer
```

**Gives** list of integer

**Called by** 3 functions of the game's Blueprints, in `BattleMain`, `BattlePartySystem`.

*Read in its code. Seen in the running game.*

### GetCharaID

Tells which kind of demon a fighter is, by its number. The Nahobino is 0.

```lua
GetCharaID(partyIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** integer

**Called by** 8 functions of the game's Blueprints, in `BattleActionTaskFactory`, `BattleMain`, `BattlePartySystem`.

*Read in its code. Seen in the running game.*

### GetCharaTypeDetail

Tells what a fighter is: the Nahobino, a demon, an enemy, a guest …

```lua
GetCharaTypeDetail(partyIndex: integer) -> E_BTL_CHAR_TYPE
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** [E_BTL_CHAR_TYPE](../enums.md#e_btl_char_type)

**Called by** 5 functions of the game's Blueprints, in `BattlePartySystem`.

*Read in its code. Seen in the running game.*

### GetCharmSkillID

Tells which skill a charmed fighter was made to use.

```lua
GetCharmSkillID(partyIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** the skill's number, or -1

**Called by** 1 function of the game's Blueprints, in `BattleActionTaskFactory`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetConditonMapList

Lists the counters whose signs a fighter shows.

```lua
GetConditonMapList(partyIndex: integer) -> list of E_BTL_CNT
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** list of [E_BTL_CNT](../enums.md#e_btl_cnt)

**Called by** no Blueprint of the game.

*Read in its code.*

### GetCounterSkill

Tells the skill a fighter strikes back with.

```lua
GetCounterSkill(partyIndex: integer, IsElectrification: boolean, isUniqueSkillCounter: boolean, isAvoidCounter: boolean) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `IsElectrification` | boolean |  |
| `isUniqueSkillCounter` | boolean |  |
| `isAvoidCounter` | boolean |  |

**Gives** the skill's number, or -1

**Called by** no Blueprint of the game.

*Read in its code.*

### GetCureHPValue

Tells the healing that waits for a fighter.

```lua
GetCureHPValue(partyIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### GetCureMPValue

Tells the MP that wait for a fighter.

```lua
GetCureMPValue(partyIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### GetEnableFirstPartyIndex

Tells the first place somebody is in.

```lua
GetEnableFirstPartyIndex() -> integer
```

**Gives** the place, or -1

**Called by** 1 function of the game's Blueprints, in `BattlePartySystem`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetEnemyPartyIndexWithDevilID

Tells the place of the first enemy of a kind.

```lua
GetEnemyPartyIndexWithDevilID(DevilID: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |

**Gives** the place, or -1

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetEnemyPartyIndexWithDevilIDOrRootID

Tells the place of the first enemy of a kind, or of one that was that kind before it changed.

```lua
GetEnemyPartyIndexWithDevilIDOrRootID(DevilID: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |

**Gives** the place, or -1

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetEnemyUpliftingPartyIndex

Tells the place of an enemy on the field, drawn by chance.

```lua
GetEnemyUpliftingPartyIndex() -> integer
```

**Gives** the place, or -1

**Called by** no Blueprint of the game.

*Read in its code.*

### GetGlobalActNum

Counts what all fighters have done in this battle.

```lua
GetGlobalActNum() -> integer
```

**Gives** integer

**Called by** no Blueprint of the game.

*Seen in the running game.*

### GetGodSkillDownAidType

Tells which stat of the enemies a Miracle lowered at the last change of demons.

```lua
GetGodSkillDownAidType() -> E_BTL_CNT
```

**Gives** the counter, or `"E_BTL_CNT_INVALID"`

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetGodSkillUpAidType

Tells which stat a Miracle raised at the last change of demons.

```lua
GetGodSkillUpAidType() -> E_BTL_CNT
```

**Gives** the counter, or `"E_BTL_CNT_INVALID"`

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetHeroData

Gives the protagonist's data in the battle.

```lua
GetHeroData() -> BtlParty
```

**Gives** [BtlParty](../structs.md#btlparty)

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetHeroIndex

Tells the protagonist's place, 0 in most battles.

```lua
GetHeroIndex() -> integer
```

**Gives** integer

**Called by** 14 functions of the game's Blueprints, in `BattleActionTaskFactory`, `BattleMain`, `BattlePartySystem`, `BattleTargetSelect`.

*Read in its code. Seen in the running game.*

### GetHitOffset

Tells the number that `SetHitOffset` set.

```lua
GetHitOffset(partyIndex: integer) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** number

**Called by** no Blueprint of the game.

*Read in its code.*

### GetHomeTargetLocation

Tells the point of a fighter that others aim at.

```lua
GetHomeTargetLocation(partyIndex: integer) -> Vector
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** [Vector](../engine/values.md#vector)

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetHomeTransform

Tells where a fighter stands when they do nothing.

```lua
GetHomeTransform(partyIndex: integer) -> Transform
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** [Transform](../engine/values.md#transform)

**Called by** 6 functions of the game's Blueprints, in `BattleMain`, `BattlePartySystem`.

*Read in its code. Seen in the running game.*

### GetHPRatio

Tells the share of HP a fighter has left, 0 to 1.

```lua
GetHPRatio(partyIndex: integer) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** number

**Called by** 2 functions of the game's Blueprints, in `BattleEventSystem`, `BattlePartySystem`.

*Read in its code. Seen in the running game.*

### GetHPUpValue

Tells how many HP the next healing gives beyond the maximum.

```lua
GetHPUpValue(partyIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### GetHPUpValueUI

Tells how many HP beyond the maximum the screen shows.

```lua
GetHPUpValueUI(partyIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### GetIndexSide

Tells whether a place is one of the enemies'. Every other place, a guest's too, counts as the player's.

```lua
GetIndexSide(partyIndex: integer) -> E_BTL_SIDE
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** [E_BTL_SIDE](../enums.md#e_btl_side)

**Called by** no Blueprint of the game.

**See** [`GetSideFromIndex`](#getsidefromindex)

*Read in its code. Seen in the running game.*

### GetKuiLevel

Tells how a fighter just lived on.

```lua
GetKuiLevel(partyIndex: integer) -> E_KUISHIBARI_LEVEL
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** [E_KUISHIBARI_LEVEL](../enums.md#e_kuishibari_level)

**Called by** no Blueprint of the game.

*Read in its code.*

### GetKuishibariCureHP

Tells how many HP a fighter gets when they live on.

```lua
GetKuishibariCureHP(partyIndex: integer, Level: E_KUISHIBARI_LEVEL) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `Level` | [E_KUISHIBARI_LEVEL](../enums.md#e_kuishibari_level) | how they live on |

**Gives** the maximum HP for the kinds that heal fully, else 0

**Called by** 2 functions of the game's Blueprints, in `BattleActionTaskFactory`, `BattlePartySystem`.

*Read in its code. From the game's own Blueprints that use it.*

### GetLevel

Tells a fighter's level.

```lua
GetLevel(partyIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetMagatsuhiDevilAnalyzeData

Tells what the player has found out about a Magatsuhi demon in this battle.

```lua
GetMagatsuhiDevilAnalyzeData(partyIndex: integer) -> AnalyzeData
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** [AnalyzeData](../structs.md#analyzedata)

**Called by** 1 function of the game's Blueprints, in `BattlePartySystem`.

*From the game's own Blueprints that use it.*

### GetMagatsuhiDevilDropItemID

Lists the items a Magatsuhi demon can drop.

```lua
GetMagatsuhiDevilDropItemID(partyIndex: integer) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** list of integer

**Called by** 1 function of the game's Blueprints, in `BattlePartySystem`.

*Read in its code. From the game's own Blueprints that use it.*

### GetMagatsuhiDevilMagatsuhiSkill

Lists the Magatsuhi skills among the skills of a Magatsuhi demon.

```lua
GetMagatsuhiDevilMagatsuhiSkill(partyIndex: integer) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** list of integer

**Called by** 1 function of the game's Blueprints, in `BattlePartySystem`.

*Read in its code. From the game's own Blueprints that use it.*

### GetMagatsuhiSkill

Lists the Magatsuhi skills a fighter can use now. The flag `sflag0011_MagatsuhiGaugeLock` empties the list.

```lua
GetMagatsuhiSkill(partyIndex: integer, checkMultiSkill: boolean) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `checkMultiSkill` | boolean | true for those too that need several demons |

**Gives** list of integer

**Called by** no Blueprint of the game.

*Read in its code.*

### GetMaxHP

Tells a fighter's maximum HP.

```lua
GetMaxHP(partyIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** integer

**Called by** 5 functions of the game's Blueprints, in `BattleActionTaskFactory`, `BattlePartySystem`.

*Read in its code. Seen in the running game.*

### GetMaxMP

Tells a fighter's maximum MP.

```lua
GetMaxMP(partyIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BattlePartySystem`.

*Read in its code. Seen in the running game.*

### GetMitamaAnalyzeData

Tells what the player has found out about a Mitama in this battle.

```lua
GetMitamaAnalyzeData(partyIndex: integer) -> AnalyzeData
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** [AnalyzeData](../structs.md#analyzedata)

**Called by** 1 function of the game's Blueprints, in `BattlePartySystem`.

*From the game's own Blueprints that use it.*

### GetMPRatio

Tells the share of MP a fighter has left, 0 to 1.

```lua
GetMPRatio(partyIndex: integer) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** number

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetNowActNum

Tells how often a fighter has acted in this battle.

```lua
GetNowActNum(partyIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetNowCommand

Tells what a fighter is about to do.

```lua
GetNowCommand(partyIndex: integer) -> BtlCommand
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** [BtlCommand](../structs.md#btlcommand)

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetNowHP

Tells a fighter's HP.

```lua
GetNowHP(partyIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** integer

**Called by** 10 functions of the game's Blueprints, in `BattleActionTaskFactory`, `BattleMain`, `BattlePartySystem`.

**See** [`GetMaxHP`](#getmaxhp), [`SetHPMP`](#sethpmp)

*Read in its code. Seen in the running game.*

### GetNowMP

Tells a fighter's MP.

```lua
GetNowMP(partyIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** integer

**Called by** 2 functions of the game's Blueprints, in `BattleMain`, `BattlePartySystem`.

*Read in its code. Seen in the running game.*

### GetOrderList

Lists the places in the order they act this turn, 110 of them; -1 is nobody.

```lua
GetOrderList() -> list of integer
```

**Gives** list of integer

**Called by** no Blueprint of the game.

*Seen in the running game.*

### GetPartnerList

Lists the places of the guests on the field.

```lua
GetPartnerList() -> list of integer
```

**Gives** list of integer

**Called by** 1 function of the game's Blueprints, in `BattlePartySystem`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetPartyBlankIndex

Tells the first free place for somebody.

```lua
GetPartyBlankIndex(Type: E_BTL_CHAR_TYPE, isStock: boolean, isReader: boolean) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `Type` | [E_BTL_CHAR_TYPE](../enums.md#e_btl_char_type) | what they are |
| `isStock` | boolean | true for a place in the stock |
| `isReader` | boolean | not used |

**Gives** the place, or -1

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*Read in its code. Seen in the running game.*

### GetPartyName

Tells a fighter's name.

```lua
GetPartyName(partyIndex: integer) -> text
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** text

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetPlayerOrder

Tells how manieth a fighter is in the order of this turn, from 0.

```lua
GetPlayerOrder(PlayerIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `PlayerIndex` | integer | the fighter's place |

**Gives** the number, or -1 for someone of the other side

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetPrevCommand

Tells what a fighter did before.

```lua
GetPrevCommand(partyIndex: integer, commandIndex: integer) -> BtlCommand
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `commandIndex` | integer | 0 for the last time, 1 for the time before … |

**Gives** [BtlCommand](../structs.md#btlcommand)

> [!WARNING]
> A number beyond what is remembered gives nonsense.

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetPrevCommandTurn

Lists what a fighter did in the last turns.

```lua
GetPrevCommandTurn(partyIndex: integer, Turn: integer) -> list of BtlCommand
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `Turn` | integer | how far back: 0 for this turn, 1 for the one before too … |

**Gives** list of [BtlCommand](../structs.md#btlcommand)

**Called by** no Blueprint of the game.

*Read in its code.*

### GetPrevHPRatio

Tells the share of HP a fighter had when it was last remembered, 0 before the first time.

```lua
GetPrevHPRatio(partyIndex: integer) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** number

**Called by** 1 function of the game's Blueprints, in `BattlePartySystem`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetPrevTurnInfo

Tells what happened to a fighter in an earlier turn: with which elements their own attacks were repelled, drained or blocked, which elements hit them, and which of those hit a weakness.

```lua
GetPrevTurnInfo(partyIndex: integer, turnIndex: integer) -> BtlPrevTurnInfo
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `turnIndex` | integer | 0 for this turn, 1 for the one before … |

**Gives** [BtlPrevTurnInfo](../structs.md#btlprevturninfo)

**Called by** no Blueprint of the game.

*Read in its code.*

### GetReqCureBadStatus

Tells which ailments are about to be cured.

```lua
GetReqCureBadStatus(partyIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** the ailments, a bit for each

**Called by** 2 functions of the game's Blueprints, in `BattleMain`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetSavedUserHP

Tells the HP that `SaveUserHP` remembered.

```lua
GetSavedUserHP() -> integer
```

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### GetSide

Tells which side a fighter is on, by who they are.

```lua
GetSide(partyIndex: integer) -> E_BTL_SIDE
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** [E_BTL_SIDE](../enums.md#e_btl_side)

**Called by** 5 functions of the game's Blueprints, in `BattleActionTaskFactory`, `BattleMain`, `BattlePartySystem`.

**See** [`GetSideFromIndex`](#getsidefromindex)

*Read in its code. Seen in the running game.*

### GetSideActList_ToDie

Lists the places of a side's fighters who are on the field or fell to the last attack.

```lua
GetSideActList_ToDie(side: E_BTL_SIDE) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `side` | [E_BTL_SIDE](../enums.md#e_btl_side) | `"E_BTL_SIDE_PLAYER"` or `"E_BTL_SIDE_ENEMY"` |

**Gives** list of integer

**Called by** 2 functions of the game's Blueprints, in `BattleMain`, `BattlePartySystem`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetSideFromIndex

Tells which side a place belongs to, whether somebody is there or not. A guest's place belongs to none: `"E_BTL_SIDE_INVALID"`.

```lua
GetSideFromIndex(partyIndex: integer) -> E_BTL_SIDE
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** [E_BTL_SIDE](../enums.md#e_btl_side)

**Called by** 3 functions of the game's Blueprints, in `BattleMain`, `BattlePartySystem`, `BattleTargetSelect`.

*Read in its code. Seen in the running game.*

### GetSideIsBossFlagList

Lists the places of a side's fighters with a boss mark, as `CheckBossFlag` knows them.

```lua
GetSideIsBossFlagList(side: E_BTL_SIDE, flag: E_BTL_BOSS_FLAG) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `side` | [E_BTL_SIDE](../enums.md#e_btl_side) | `"E_BTL_SIDE_PLAYER"` or `"E_BTL_SIDE_ENEMY"` |
| `flag` | [E_BTL_BOSS_FLAG](../enums.md#e_btl_boss_flag) | the mark |

**Gives** list of integer

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetSideIsInFieldList

Lists the places of everybody of a side who is on the field.

```lua
GetSideIsInFieldList(side: E_BTL_SIDE) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `side` | [E_BTL_SIDE](../enums.md#e_btl_side) | `"E_BTL_SIDE_PLAYER"` or `"E_BTL_SIDE_ENEMY"` |

**Gives** list of integer

```lua
local enemies = unreal.object.call(party, "GetSideIsInFieldList", "E_BTL_SIDE_ENEMY")
```

**Called by** 20 functions of the game's Blueprints, in `BattleActionTaskFactory`, `BattleMain`, `BattlePartySystem`, `BattleResult`.

*Read in its code. Seen in the running game.*

### GetSideIsInFieldPartyData

Lists the data of everybody of a side who is on the field.

```lua
GetSideIsInFieldPartyData(side: E_BTL_SIDE) -> list of BtlParty
```

| Takes | Type | |
| --- | --- | --- |
| `side` | [E_BTL_SIDE](../enums.md#e_btl_side) | `"E_BTL_SIDE_PLAYER"` or `"E_BTL_SIDE_ENEMY"` |

**Gives** list of [BtlParty](../structs.md#btlparty)

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetSideIsStat2List

Lists the places of a side's fighters with a mark of `CheckFlag2`.

```lua
GetSideIsStat2List(side: E_BTL_SIDE, stat: E_BTL_PARTY_STAT2) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `side` | [E_BTL_SIDE](../enums.md#e_btl_side) | `"E_BTL_SIDE_PLAYER"` or `"E_BTL_SIDE_ENEMY"` |
| `stat` | [E_BTL_PARTY_STAT2](../enums.md#e_btl_party_stat2) | the mark |

**Gives** list of integer

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*Read in its code. Seen in the running game.*

### GetSideIsStatList

Lists the places of a side's fighters with a mark of `CheckFlag`.

```lua
GetSideIsStatList(side: E_BTL_SIDE, stat: E_BTL_PARTY_STAT) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `side` | [E_BTL_SIDE](../enums.md#e_btl_side) | `"E_BTL_SIDE_PLAYER"` or `"E_BTL_SIDE_ENEMY"` |
| `stat` | [E_BTL_PARTY_STAT](../enums.md#e_btl_party_stat) | the mark |

**Gives** list of integer

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetSideIsTargetList

Lists the places of everybody of a side who can be attacked now.

```lua
GetSideIsTargetList(side: E_BTL_SIDE) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `side` | [E_BTL_SIDE](../enums.md#e_btl_side) | `"E_BTL_SIDE_PLAYER"` or `"E_BTL_SIDE_ENEMY"` |

**Gives** list of integer

**Called by** 14 functions of the game's Blueprints, in `BattleMain`, `BattlePartySystem`, `BattleTargetSelect`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetSideListCondition

Lists the places of a side by conditions, the stock too.

```lua
GetSideListCondition(side: E_BTL_SIDE, IsInField: boolean, isHitTarget: boolean, isDmgChara: boolean) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `side` | [E_BTL_SIDE](../enums.md#e_btl_side) | `"E_BTL_SIDE_PLAYER"` or `"E_BTL_SIDE_ENEMY"` |
| `IsInField` | boolean | true for those on the field only |
| `isHitTarget` | boolean | true for those that the last attack hit only |
| `isDmgChara` | boolean | true for those that took damage only |

**Gives** list of integer

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetSideListDevilIDList

Lists which kinds of demons a side has on the field.

```lua
GetSideListDevilIDList(side: E_BTL_SIDE) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `side` | [E_BTL_SIDE](../enums.md#e_btl_side) | `"E_BTL_SIDE_PLAYER"` or `"E_BTL_SIDE_ENEMY"` |

**Gives** list of integer

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetSkillCost

Tells the MP a skill costs a fighter now.

```lua
GetSkillCost(partyIndex: integer, SkillId: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `SkillId` | integer | the skill's number |

**Gives** integer

**Called by** no Blueprint of the game.

**See** [`GetSkillCostCore`](#getskillcostcore)

*Read in its code.*

### GetSkillCostCore

Tells the MP a skill costs a fighter by their skills and potentials, without what the battle changes.

```lua
GetSkillCostCore(partyIndex: integer, SkillId: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `SkillId` | integer | the skill's number |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### GetSkillTekisei

Tells a fighter's potential for a skill.

```lua
GetSkillTekisei(partyIndex: integer, SkillId: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `SkillId` | integer | the skill's number |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BattleActionTaskFactory`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetSlipDamage

Lists the damage a fighter takes each turn.

```lua
GetSlipDamage(partyIndex: integer) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** list of integer

**Called by** no Blueprint of the game.

*Read in its code.*

### GetStartPartyIndexWhenPlayerTargetSelect

Tells whom the marker stands on first when the player chooses a target.

```lua
GetStartPartyIndexWhenPlayerTargetSelect(ActorPartyIndex: integer, SkillId: integer, ItemId: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `ActorPartyIndex` | integer | the place of whoever acts |
| `SkillId` | integer | the skill's number |
| `ItemId` | integer | the item's number |

**Gives** the place, or -1

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### GetStealMagatsuhiSkill

Tells which Magatsuhi skill a fighter has stolen.

```lua
GetStealMagatsuhiSkill(partyIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** the skill's number, or 0

**Called by** 1 function of the game's Blueprints, in `BattlePartySystem`.

*Read in its code. From the game's own Blueprints that use it.*

### GetTekiseiValue

Tells one of a fighter's potentials.

```lua
GetTekiseiValue(partyIndex: integer, categ: E_SKILL_TEKISEI_CATEGORY) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `categ` | [E_SKILL_TEKISEI_CATEGORY](../enums.md#e_skill_tekisei_category) | which potential |

**Gives** -9 to 9, or -9 for `"E_SKILL_TEKISEI_CATEGORY_INVALID"`

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetUnit

Gives a fighter's actor, the figure on the field.

```lua
GetUnit(partyIndex: integer) -> Actor
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** Actor

**Called by** 3 functions of the game's Blueprints, in `BattlePartySystem`.

**See** [`GetBtlPartyData`](#getbtlpartydata)

*Read in its code. Seen in the running game.*

### GetUnitAveLocation

Tells the middle of a side on the field.

```lua
GetUnitAveLocation(side: E_BTL_SIDE, SocketName: name) -> Vector
```

| Takes | Type | |
| --- | --- | --- |
| `side` | [E_BTL_SIDE](../enums.md#e_btl_side) | `"E_BTL_SIDE_PLAYER"` or `"E_BTL_SIDE_ENEMY"` |
| `SocketName` | name | which point of the bodies to take; `"None"` for where they stand |

**Gives** [Vector](../engine/values.md#vector)

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetVirtualActOrder

A help for the makers; in the retail game it lists -1 sixteen times.

```lua
GetVirtualActOrder(partyIndex: integer) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** list of integer

**Called by** no Blueprint of the game.

*Read in its code.*

### HeroIsNahobino

Tells whether the protagonist fights as the Nahobino.

```lua
HeroIsNahobino() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### IsBossRushChallengeModeEnemy

Tells whether a fighter is an enemy of the Boss Rush's Challenge Mode.

```lua
IsBossRushChallengeModeEnemy(partyIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BattlePartySystem`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### IsCurrentCommandUseGodSkillSummon

Tells whether whoever acts now calls a demon with a skill.

```lua
IsCurrentCommandUseGodSkillSummon() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### IsDead

Tells whether a fighter has fallen. An empty place counts as fallen.

```lua
IsDead(partyIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BattlePartySystem`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### IsDown

Tells whether a boss lies on the ground.

```lua
IsDown(partyIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** boolean

**Called by** 3 functions of the game's Blueprints, in `BattleEventSystem`, `BattlePartySystem`.

*Read in its code. Seen in the running game.*

### IsElectrification

Tells whether a fighter is charged with electricity, as some bosses are.

```lua
IsElectrification(partyIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BattlePartySystem`.

*Read in its code. Seen in the running game.*

### IsExist

Tells whether somebody is in a place.

```lua
IsExist(partyIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** boolean

**Called by** 14 functions of the game's Blueprints, in `BattleMain`, `BattlePartySystem`, `BattleResult`.

*Read in its code. Seen in the running game.*

### IsExistInParty

Tells whether a character is on the player's side in this battle.

```lua
IsExistInParty(CharaID: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `CharaID` | integer | the kind of demon, by its number |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BattlePartySystem`.

*Read in its code. From the game's own Blueprints that use it.*

### IsGuest

Tells whether a fighter is a guest.

```lua
IsGuest(partyIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BattlePartySystem`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### IsHaveAutoSkillExtraEffect

Tells whether a passive of the fighter has an effect.

```lua
IsHaveAutoSkillExtraEffect(partyIndex: integer, Value: E_AUTO_SKILL_EXTRA_EFFECT) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `Value` | [E_AUTO_SKILL_EXTRA_EFFECT](../enums.md#e_auto_skill_extra_effect) | the effect |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### IsHeroIndex

Tells whether a fighter is the protagonist.

```lua
IsHeroIndex(party_index: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `party_index` | integer |  |

**Gives** boolean

**Called by** 2 functions of the game's Blueprints, in `BattleActionTaskFactory`, `BattleMain`.

*Read in its code. Seen in the running game.*

### IsInField

Tells whether a fighter stands on the field: there, not fallen and gone, not in the stock.

```lua
IsInField(partyIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** boolean

**Called by** 6 functions of the game's Blueprints, in `BattlePartySystem`, `BattleResult`, `BattleTargetSelect`, `WB_DebugNumber`.

*Read in its code. Seen in the running game.*

### IsPhisicsTaisei

Tells whether a fighter resists an element, that is takes 1 to 99 % of it.

```lua
IsPhisicsTaisei(partyIndex: integer, attr: E_ATTRIBUTE_TYPE) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `attr` | [E_ATTRIBUTE_TYPE](../enums.md#e_attribute_type) | the element |

**Gives** boolean

> [!WARNING]
> It answers only for physical; for every other element it says false.

**Called by** 1 function of the game's Blueprints, in `BattlePartySystem`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### IsUplifting

Tells whether a fighter's side has used a Magatsuhi skill whose effect lasts.

```lua
IsUplifting(partyIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** boolean

**Called by** 2 functions of the game's Blueprints, in `BattlePartySystem`.

*Read in its code. Seen in the running game.*

### IsValidIndex

Tells whether a number can be a place: 0 to 109.

```lua
IsValidIndex(partyIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** boolean

**Called by** 3 functions of the game's Blueprints, in `BattlePartySystem`.

*Read in its code. Seen in the running game.*

### LoopCycle

Moves the battle's clocks on; one that runs out does its work and starts again.

```lua
LoopCycle(addTime: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `addTime` | integer | how far |

**Called by** no Blueprint of the game.

*Read in its code.*

### MakeUpBattlePartyEnemy

Fills a place with an enemy.

```lua
MakeUpBattlePartyEnemy(enemyID: integer, partyIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `enemyID` | integer | the kind of demon, by its number |
| `partyIndex` | integer | the fighter's place in the battle |

**Called by** no Blueprint of the game.

*Read in its code.*

### MakeUpBattlePartyNkm

Fills a place with a demon of the player's.

```lua
MakeUpBattlePartyNkm(DevilID: integer, partyIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |
| `partyIndex` | integer | the fighter's place in the battle |

**Called by** no Blueprint of the game.

*Read in its code.*

### MakeUpBattlePartyPlayer

Fills a place with one of the protagonist's forms.

```lua
MakeUpBattlePartyPlayer(Type: E_PLAYER_TYPE, partyIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `Type` | [E_PLAYER_TYPE](../enums.md#e_player_type) | which form |
| `partyIndex` | integer | the fighter's place in the battle |

**Called by** no Blueprint of the game.

*Read in its code.*

### MakeUpCycle

Starts one of the battle's clocks.

```lua
MakeUpCycle(cycleType: E_BTL_CYCLE_TYPE)
```

| Takes | Type | |
| --- | --- | --- |
| `cycleType` | [E_BTL_CYCLE_TYPE](../enums.md#e_btl_cycle_type) | which clock |

**Called by** no Blueprint of the game.

*Read in its code.*

### MakeUpEnemySideBattlePartyData

Fills the enemies' places at the start of a battle.

```lua
MakeUpEnemySideBattlePartyData(Data: BtlEncData)
```

| Takes | Type | |
| --- | --- | --- |
| `Data` | [BtlEncData](../structs.md#btlencdata) | the battle's data with its enemies |

**Called by** 1 function of the game's Blueprints, in `BattlePartySystem`.

*From the game's own Blueprints that use it.*

### MakeUpPlayerSideBattlePartyData

Fills the player's places from the party's data at the start of a battle.

```lua
MakeUpPlayerSideBattlePartyData()
```

**Called by** 1 function of the game's Blueprints, in `BattlePartySystem`.

*Read in its code. From the game's own Blueprints that use it.*

### MaxSkillTekisei

Sets all of a fighter's potentials to the highest.

```lua
MaxSkillTekisei(partyIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Called by** no Blueprint of the game.

*Read in its code.*

### ModeChange

Turns an enemy into another kind, as bosses do between their forms.

```lua
ModeChange(partyIndex: integer, afterDevilID: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `afterDevilID` | integer | what it becomes, by its number |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BattlePartySystem`.

*Read in its code. From the game's own Blueprints that use it.*

### NkmStockIn

Sends a demon of the player's from the field into the stock.

```lua
NkmStockIn(partyIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Gives** its new place, or -1 if there is none

**Called by** 1 function of the game's Blueprints, in `BattlePartySystem`.

*Read in its code. From the game's own Blueprints that use it.*

### OnBattleNkmNum

Counts the player's demons on the field.

```lua
OnBattleNkmNum() -> integer
```

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### OpenAnalyze

Shows the player everything about an enemy, as after an analysis.

```lua
OpenAnalyze(party: BtlParty)
```

| Takes | Type | |
| --- | --- | --- |
| `party` | [BtlParty](../structs.md#btlparty) | the enemy's data |

**Called by** no Blueprint of the game.

*Read in its code.*

### OverwriteBadStatus

Sets all of a fighter's ailments at once.

```lua
OverwriteBadStatus(partyIndex: integer, status: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `status` | integer | the ailments, a bit for each; 0 for none |

**Called by** 2 functions of the game's Blueprints, in `BattleMain`.

*Read in its code. From the game's own Blueprints that use it.*

### OverwriteCharge

Ends every charge of a fighter that cannot go together with a new one.

```lua
OverwriteCharge(partyIndex: integer, aid_type: E_BTL_CNT) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `aid_type` | [E_BTL_CNT](../enums.md#e_btl_cnt) | the new charge |

**Gives** whether it is a charge at all

**Called by** no Blueprint of the game.

*Read in its code.*

### Replace

Lets two change places, or sends one back to the stock.

```lua
Replace(partyIndexA: integer, partyIndexB: integer, Type: E_SUMMON_TYPE)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndexA` | integer | the place of the one |
| `partyIndexB` | integer | the place of the other |
| `Type` | [E_SUMMON_TYPE](../enums.md#e_summon_type) | a change, a return or a call |

> [!WARNING]
> It changes only the data. `BI_Replace` of `BattlePartySystem_C` is what the battle uses.

**Called by** 1 function of the game's Blueprints, in `BattlePartySystem`.

*Read in its code. From the game's own Blueprints that use it.*

### ReqCureBadStatus

Draws which ailments a fighter gets over by themselves, and notes them for curing.

```lua
ReqCureBadStatus(partyIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Called by** no Blueprint of the game.

*Read in its code.*

### ReqCureBadStatusSide

Does what `ReqCureBadStatus` does, for the side whose turn it is.

```lua
ReqCureBadStatusSide()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### ResetSkillTekisei

Sets a fighter's potentials back.

```lua
ResetSkillTekisei(partyIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Called by** no Blueprint of the game.

*Read in its code.*

### ReturnEnemy

Sends the enemies that were called during the battle away.

```lua
ReturnEnemy()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### SaveNowHP

Remembers a fighter's HP for `GetPrevHPRatio`.

```lua
SaveNowHP(partyIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Called by** 1 function of the game's Blueprints, in `BattleActionTaskFactory`.

*Read in its code. From the game's own Blueprints that use it.*

### SaveNowHPAll

Remembers everybody's HP for `GetPrevHPRatio`.

```lua
SaveNowHPAll()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### SaveUserHP

Remembers the HP of whoever uses a skill.

```lua
SaveUserHP(partyIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetActEndByBadStatus

Notes which ailment ended a fighter's turn.

```lua
SetActEndByBadStatus(partyIndex: integer, isActEnd: boolean, status: E_BAD_STATUS)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `isActEnd` | boolean | not used |
| `status` | [E_BAD_STATUS](../enums.md#e_bad_status) | the ailment |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetAidCounter

Sets one of a fighter's counters, within what that counter can be.

```lua
SetAidCounter(partyIndex: integer, Type: E_BTL_CNT, Point: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `Type` | [E_BTL_CNT](../enums.md#e_btl_cnt) | which counter |
| `Point` | integer | the new number |

**Called by** 4 functions of the game's Blueprints, in `BattleActionTaskFactory`, `BattleMain`.

*Read in its code.*

### SetAidCounterByGodParamterAid

Raises or lowers a stat as the Miracles Enhanced Summon and Dread do, and lets it last as long as a skill's.

```lua
SetAidCounterByGodParamterAid(partyIndex: integer, Type: E_BTL_CNT, Point: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `Type` | [E_BTL_CNT](../enums.md#e_btl_cnt) | which stat |
| `Point` | integer | how far |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetAidCounterMin

Sets one of a fighter's counters to the lowest it can be.

```lua
SetAidCounterMin(partyIndex: integer, Type: E_BTL_CNT)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `Type` | [E_BTL_CNT](../enums.md#e_btl_cnt) | which counter |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetBadStatus

Gives a fighter several ailments or takes them away.

```lua
SetBadStatus(partyIndex: integer, status: integer, sw: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `status` | integer | the ailments, a bit for each |
| `sw` | boolean | true to give them, false to take them |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetBadStatusOne

Gives a fighter an ailment or takes it away. Someone who guards stops when they fall asleep, are charmed or confused.

```lua
SetBadStatusOne(partyIndex: integer, status: E_BAD_STATUS, sw: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `status` | [E_BAD_STATUS](../enums.md#e_bad_status) | the ailment |
| `sw` | boolean | true to give it, false to take it |

**Called by** 4 functions of the game's Blueprints, in `BattleMain`, `BattlePartySystem`.

**See** [`CheckBadStatus`](#checkbadstatus)

*Read in its code.*

### SetBAtkExtendValue

Sets a number that changes a fighter's normal attack.

```lua
SetBAtkExtendValue(partyIndex: integer, Value: number)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `Value` | number | the number |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetCharmSkillID

Notes which skill a charmed fighter is made to use.

```lua
SetCharmSkillID(partyIndex: integer, SkillId: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `SkillId` | integer | the skill's number |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetChkENTargetAllArray

Notes that the enemies used something against the whole party this turn.

```lua
SetChkENTargetAllArray(isUse: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `isUse` | boolean | true or false |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetCounterAutoSkill

Notes the passive that makes a fighter strike back.

```lua
SetCounterAutoSkill(partyIndex: integer, SkillId: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `SkillId` | integer | the skill's number |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetCounterSkill

Sets the skill a fighter strikes back with.

```lua
SetCounterSkill(partyIndex: integer, SkillId: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `SkillId` | integer | the skill's number |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetCureHPValue

Sets the healing that waits for a fighter.

```lua
SetCureHPValue(partyIndex: integer, HPValue: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `HPValue` | integer | how many HP |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetCureMPValue

Sets the MP that wait for a fighter.

```lua
SetCureMPValue(partyIndex: integer, MPValue: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `MPValue` | integer | how many MP |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetDeadParam

Lets a fighter fall: 0 HP, every counter, command and ailment gone, and a demon of the player's is noted as fallen in the party's data.

```lua
SetDeadParam(partyIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

> [!WARNING]
> It changes only the data. The falling itself is shown by the battle.

**Called by** 3 functions of the game's Blueprints, in `BattleMain`, `BattlePartySystem`.

*Read in its code. From the game's own Blueprints that use it.*

### SetDown

Notes that a boss lies on the ground, or not.

```lua
SetDown(partyIndex: integer, Down: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `Down` | boolean | true or false |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetElectrification

Charges a fighter with electricity, or not.

```lua
SetElectrification(partyIndex: integer, Electrification: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `Electrification` | boolean | true or false |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetEnemyBattleIn

Puts an enemy into a free place.

```lua
SetEnemyBattleIn(targetIndex: integer, DevilID: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `targetIndex` | integer | the place |
| `DevilID` | integer | the kind of demon, by its number |

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*Read in its code. From the game's own Blueprints that use it.*

### SetHitOffset

Sets a number that changes how well a fighter hits.

```lua
SetHitOffset(partyIndex: integer, Offset: number)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `Offset` | number | the number |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetHomeTransform

Sets where a fighter stands when they do nothing.

```lua
SetHomeTransform(partyIndex: integer, Transform: Transform)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `Transform` | [Transform](../engine/values.md#transform) | the place, the direction and the size |

**Called by** 5 functions of the game's Blueprints, in `BattleMain`, `BattlePartySystem`.

*Read in its code. From the game's own Blueprints that use it.*

### SetHPMP

Sets a fighter's HP or MP.

```lua
SetHPMP(partyIndex: integer, InValue: integer, isHP: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `InValue` | integer | the new number |
| `isHP` | boolean | true for HP, false for MP |

> [!WARNING]
> Nothing keeps it below the maximum. With 0 HP the fighter does not fall until the game looks at them again.

```lua
unreal.object.call(party, "SetHPMP", 0, 999, true)
```

**Called by** 3 functions of the game's Blueprints, in `BattleMain`, `BattlePartySystem`.

**See** [`AddHPMP`](#addhpmp)

*Read in its code. Seen in the running game.*

### SetHPUpValue

Sets how many HP the next healing gives beyond the maximum.

```lua
SetHPUpValue(partyIndex: integer, hpUpValue: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `hpUpValue` | integer | how many HP |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetHPUpValueUI

Sets how many HP beyond the maximum the screen shows.

```lua
SetHPUpValueUI(partyIndex: integer, hpUpValue: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `hpUpValue` | integer | how many HP |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetKuiLevel

Notes how a fighter just lived on.

```lua
SetKuiLevel(partyIndex: integer, Level: E_KUISHIBARI_LEVEL)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `Level` | [E_KUISHIBARI_LEVEL](../enums.md#e_kuishibari_level) | how |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetKuiStop

Notes that a fighter lived on after a deadly hit, for what is shown.

```lua
SetKuiStop(partyIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetMagatsuhiDevilParamRate

Sets what a Magatsuhi demon is worth.

```lua
SetMagatsuhiDevilParamRate(MagatsuhiDevilParamRateRow: MagatsuhiDevilParamRateRow)
```

| Takes | Type | |
| --- | --- | --- |
| `MagatsuhiDevilParamRateRow` | [MagatsuhiDevilParamRateRow](../structs.md#magatsuhidevilparamraterow) | the percents |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetMagatsuhiDevilParamRateTable

Sets the table with what a Magatsuhi demon is worth: its HP, stats, experience, Macca and items in percent.

```lua
SetMagatsuhiDevilParamRateTable(DataTable: DataTable)
```

| Takes | Type | |
| --- | --- | --- |
| `DataTable` | DataTable | the table, `FMagatsuhiDevilParamRateTable` |

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*Read in its code. From the game's own Blueprints that use it.*

### SetMagatsuhiDevilSkillTable

Sets the table with the skills of Magatsuhi demons.

```lua
SetMagatsuhiDevilSkillTable(DataTable: DataTable)
```

| Takes | Type | |
| --- | --- | --- |
| `DataTable` | DataTable | the table, `FMagatsuhiDevilSkillTable` |

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*From the game's own Blueprints that use it.*

### SetMitamaAnalyzeData

Makes room to note what the player finds out about a Mitama in this battle.

```lua
SetMitamaAnalyzeData(partyIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetNewPartyIn

Lets an enemy who was won over join the player: on the field if fewer than three demons are there, else in the stock.

```lua
SetNewPartyIn(oldPartyIndex: integer) -> retValue: integer, DevilID: integer, newEntryIndex: integer
```

| Takes | Type | |
| --- | --- | --- |
| `oldPartyIndex` | integer | the enemy's place |

**Gives** `retValue` 1 for the field, 0 for the stock, -1 if it failed; the demon's number and its new place

**Called by** 1 function of the game's Blueprints, in `BattlePartySystem`.

*Read in its code. From the game's own Blueprints that use it.*

### SetNextOrder

Goes on to the next one in the order.

```lua
SetNextOrder()
```

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*Read in its code. From the game's own Blueprints that use it.*

### SetNowCommand

Sets what a fighter is about to do.

```lua
SetNowCommand(partyIndex: integer, Data: BtlCommand)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `Data` | [BtlCommand](../structs.md#btlcommand) | the command |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetNowCommandSetAttack

Lets a fighter attack next.

```lua
SetNowCommandSetAttack(partyIndex: integer, target: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `target` | integer | the target's place |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### SetNowCommandSetSkill

Lets a fighter use a skill next.

```lua
SetNowCommandSetSkill(partyIndex: integer, SkillId: integer, target: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `SkillId` | integer | the skill's number |
| `target` | integer | the target's place |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### SetNowCommandTarget

Sets whom a fighter is about to do it to.

```lua
SetNowCommandTarget(partyIndex: integer, target: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `target` | integer | the target's place |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetNowCommandVarious

Sets the kind of a fighter's next command and, for a skill, its number.

```lua
SetNowCommandVarious(comm_type: E_BTL_COMM_TYPE, partyIndex: integer, n1: integer, n2: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `comm_type` | [E_BTL_COMM_TYPE](../enums.md#e_btl_comm_type) | the kind of command |
| `partyIndex` | integer | the fighter's place in the battle |
| `n1` | integer | for a skill, its number |
| `n2` | integer | not used |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetOrder

Draws up the order of a turn, by agility.

```lua
SetOrder()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### SetPoisonDamageRate

Sets the share of HP that poison takes from a fighter.

```lua
SetPoisonDamageRate(partyIndex: integer, rate: number)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `rate` | number | the share |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetPrevCommand

Notes a fighter's command among what they did before.

```lua
SetPrevCommand(partyIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetPrevTurnInfoAbsAttr

Notes for `GetPrevTurnInfo` that a fighter's attack with an element was drained this turn.

```lua
SetPrevTurnInfoAbsAttr(partyIndex: integer, attr: E_ATTRIBUTE_TYPE, sw: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `attr` | [E_ATTRIBUTE_TYPE](../enums.md#e_attribute_type) | the element |
| `sw` | boolean | true or false |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetPrevTurnInfoAttrDamaged

Notes for `GetPrevTurnInfo` that an element hit a fighter this turn.

```lua
SetPrevTurnInfoAttrDamaged(partyIndex: integer, attr: E_ATTRIBUTE_TYPE, sw: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `attr` | [E_ATTRIBUTE_TYPE](../enums.md#e_attribute_type) | the element |
| `sw` | boolean | true or false |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetPrevTurnInfoBlockAttr

Notes for `GetPrevTurnInfo` that a fighter's attack with an element was blocked this turn.

```lua
SetPrevTurnInfoBlockAttr(partyIndex: integer, attr: E_ATTRIBUTE_TYPE, sw: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `attr` | [E_ATTRIBUTE_TYPE](../enums.md#e_attribute_type) | the element |
| `sw` | boolean | true or false |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetPrevTurnInfoRefAttr

Notes for `GetPrevTurnInfo` that a fighter's attack with an element was repelled this turn.

```lua
SetPrevTurnInfoRefAttr(partyIndex: integer, attr: E_ATTRIBUTE_TYPE, sw: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `attr` | [E_ATTRIBUTE_TYPE](../enums.md#e_attribute_type) | the element |
| `sw` | boolean | true or false |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetPrevTurnInfoWeakDamaged

Notes for `GetPrevTurnInfo` that an element hit a fighter's weakness this turn.

```lua
SetPrevTurnInfoWeakDamaged(partyIndex: integer, attr: E_ATTRIBUTE_TYPE, sw: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `attr` | [E_ATTRIBUTE_TYPE](../enums.md#e_attribute_type) | the element |
| `sw` | boolean | true or false |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetReqCureBadStatus

Sets which ailments are about to be cured.

```lua
SetReqCureBadStatus(partyIndex: integer, status: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `status` | integer | the ailments, a bit for each |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetStealSkillTable

Sets the table with the chances to steal a Magatsuhi skill.

```lua
SetStealSkillTable(DataTable: DataTable)
```

| Takes | Type | |
| --- | --- | --- |
| `DataTable` | DataTable | the table |

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*From the game's own Blueprints that use it.*

### SetUniqueSkillParty

Remembers a copy of a fighter, for their Innate Skill.

```lua
SetUniqueSkillParty(partyIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetUnit

Sets a fighter's actor, the figure on the field.

```lua
SetUnit(partyIndex: integer, pActor: Actor)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `pActor` | Actor | the actor |

**Called by** 4 functions of the game's Blueprints, in `BattlePartySystem`.

*From the game's own Blueprints that use it.*

### SetUplifting

Notes that a fighter's side has used a Magatsuhi skill whose effect lasts, or not.

```lua
SetUplifting(partyIndex: integer, Uplifting: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `Uplifting` | boolean | true or false |

**Called by** 2 functions of the game's Blueprints, in `BattleMain`.

*Read in its code. From the game's own Blueprints that use it.*

### SetUseSkill

Notes that a skill was used now.

```lua
SetUseSkill(SkillId: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `SkillId` | integer | the skill's number |

**Called by** no Blueprint of the game.

*Read in its code.*

### SharedBossHPRate

Gives bosses that share their HP the same share of HP.

```lua
SharedBossHPRate()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### SharedBossHPRatePartyIndex

Gives bosses that share their HP the share this one has.

```lua
SharedBossHPRatePartyIndex(partyIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Called by** no Blueprint of the game.

*Read in its code.*

### SortOrder

Sorts the order of this turn from a point on.

```lua
SortOrder(Start: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `Start` | integer | from where on |

**Called by** no Blueprint of the game.

*Read in its code.*

### TakeOverDefenceAishou

Shares what the player knows of an enemy's affinities with the kind in its `m_DefenceAishouRootDevilID`, and the other way round, where the two are the same.

```lua
TakeOverDefenceAishou()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### UniqueSkill_ChangeTest

A test of the makers: lets one fighter turn into the kind of another.

```lua
UniqueSkill_ChangeTest(srcIndex: integer, dstIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `srcIndex` | integer | who changes |
| `dstIndex` | integer | whose kind they take |

**Called by** 1 function of the game's Blueprints, in `BattlePartySystem`.

*From the game's own Blueprints that use it.*

### UniqueSkill_SkillTekisei

Works out what Innate Skills change in everybody's potentials.

```lua
UniqueSkill_SkillTekisei()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### UpdateActionAfter

Cleans up after a fighter has acted: moves the command among what they did before.

```lua
UpdateActionAfter(partyIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*Read in its code. From the game's own Blueprints that use it.*

### UpdateAid

Lets a fighter's raised and lowered stats get one turn older, and ends those with no turns left.

```lua
UpdateAid(partyIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Called by** no Blueprint of the game.

*Read in its code.*

### UpdateAidCycle

Lets everybody's raised and lowered stats get one turn older.

```lua
UpdateAidCycle()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### UpdateBarrier

Lets a fighter's shields get one turn older, and ends those whose turns are over.

```lua
UpdateBarrier(partyIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Called by** no Blueprint of the game.

*Read in its code.*

### UpdateBossAishou

Gives every enemy that changed its kind the affinities it should have now.

```lua
UpdateBossAishou() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*Read in its code. From the game's own Blueprints that use it.*

### UpdateBossAishouTurnStart

Makes enemies with the innate effect `E_UNIQUE_WEAK_TO_ABS` drain in this turn the elements that hit their weakness in the last one.

```lua
UpdateBossAishouTurnStart() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### UpdateBossShareOpenAishou

Shows the player for all parts of a boss what is known of one.

```lua
UpdateBossShareOpenAishou() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### UpdateChkENTargetAllArray

Moves what `ChkENTargetAllArray` knows one turn back.

```lua
UpdateChkENTargetAllArray()
```

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*Read in its code. From the game's own Blueprints that use it.*

### UpdateIsInFieldList

Works out again who of a side is on the field.

```lua
UpdateIsInFieldList(side: E_BTL_SIDE)
```

| Takes | Type | |
| --- | --- | --- |
| `side` | [E_BTL_SIDE](../enums.md#e_btl_side) | `"E_BTL_SIDE_PLAYER"` or `"E_BTL_SIDE_ENEMY"` |

**Called by** no Blueprint of the game.

*Read in its code.*

### UpdateOrder

Strikes those who fell or left out of the order of this turn: their places in `m_OrderList` become -1.

```lua
UpdateOrder()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### UpdateSlipCycle

Works out how much poison takes from each one who is poisoned, and notes it in the counter `E_BTL_CNT_SLIP_DAM_2`. Nobody loses HP here.

```lua
UpdateSlipCycle()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### UpdateUnitAveLocation

Works out the middle of both sides again.

```lua
UpdateUnitAveLocation()
```

**Called by** 2 functions of the game's Blueprints, in `BattleMain`, `BattlePartySystem`.

*Read in its code. From the game's own Blueprints that use it.*

### UpdateUseSkillArray

Moves the skills the enemies used one turn back; it remembers 10 turns.

```lua
UpdateUseSkillArray()
```

**Called by** no Blueprint of the game.

*Read in its code.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `m_PartyDataArray` | list of [BtlParty](../structs.md#btlparty) | 110 places for fighters: 0 to 4 you, 5 to 53 enemies, 54 to 59 partners, 70 to 109 your stock |  |
| `m_InFieldPlayerList` | list of integer | the places of those on the field |  |
| `m_InFieldEnemyList` | list of integer | the places of those on the field |  |
| `m_InFieldPartnerList` | list of integer | the places of those on the field |  |
| `m_NowActorPartyIndex` | integer | the place of who acts now | `BattleMain`, `BattlePartySystem` |
| `m_NowActorPartyIndexCopy` | integer | the same, kept while it changes | `BattleMain` |
| `m_NowActorID` | integer | their demon number | `BattleMain` |
| `m_OrderList` | list of integer | the places in the order of acting; -1 empty |  |
| `m_OrderIndex` | integer | who of them acts now |  |
| `m_PlayerSideAveArray` | map of name to [Vector](../engine/values.md#vector) | the middle of a side, for each point of the body the cameras look at | `BattleTargetSelect` |
| `m_EnemySideAveArray` | map of name to [Vector](../engine/values.md#vector) | the middle of a side, for each point of the body the cameras look at | `BattleTargetSelect` |
| `m_PlayerSideHomeLocationArray` | list of [Vector](../engine/values.md#vector) | where each fighter stands at rest; empty in every battle looked at |  |
| `m_EnemySideHomeLocationArray` | list of [Vector](../engine/values.md#vector) | where each fighter stands at rest; empty in every battle looked at |  |
| `m_PlayerSideHomeAveLocation` | [Vector](../engine/values.md#vector) | the middle of a side at rest |  |
| `m_EnemySideHomeAveLocation` | [Vector](../engine/values.md#vector) | the middle of a side at rest | `BattlePartySystem` |
| `m_GlobalActNum` | integer | how often anybody acted in this battle |  |
| `m_CycleArray` | list of [BtlCycle](../structs.md#btlcycle) | the clocks of the battle: for changed stats, the moon and lasting damage. Each has how long it waits and how far it is |  |
| `m_AveLocationSocketName` | list of name | the points of the body for `m_PlayerSideAveArray` | `BattlePartySystem` |
| `m_CommandAveLocation` | [Vector](../engine/values.md#vector) | the middle of the enemies as the commands open; by its name for their camera |  |
| `m_ChkENTargetAllArray` | list of boolean | whether the enemies used something against the whole party, for the last turns |  |
| `m_ChkENPrevSkillArray` | list of [PrevSkillArray](../structs.md#prevskillarray) | the skills the enemies used in the last turns |  |
| `m_SaveHP` | integer | by its name: HP kept while something changes; 0 in every battle looked at |  |
| `m_GodSkillUpAidType` | [E_BTL_CNT](../enums.md#e_btl_cnt) | the stat a Miracle raised at the last change of demons |  |
| `m_GodSkillDownAidType` | [E_BTL_CNT](../enums.md#e_btl_cnt) | the stat of the enemies a Miracle lowered then |  |
| `m_TalkEntryDevilID` | integer | the demon that joins after a talk, or -1 |  |
| `m_MitamaAnalyzeDataList` | list of [MitamaAnalyzeData](../structs.md#mitamaanalyzedata) | what is known of the Mitama of this battle. A script cannot read what is in it |  |
| `m_DummyAnalyzeData` | [AnalyzeData](../structs.md#analyzedata) | an empty answer, for who is not known |  |
| `m_MagatsuhiDevilParamRate` | [MagatsuhiDevilParamRate](../structs.md#magatsuhidevilparamrate) | what a demon with Magatsuhi is worth, in percent: 250 of the HP, 130 of the stats, 500 of the experience, 1000 of the Macca, 2500 of the items |  |
| `m_MagatsuhiDevilSkillTable` | list of integer | the Magatsuhi skills such a demon can have |  |
| `m_StealSkillRateTable` | list of [StealSkillRateTable](../structs.md#stealskillratetable) | the chances of skills that steal. A script cannot read what is in it | `BattleMain` |
| `const_PartyMax` | integer | where each side begins in `m_PartyDataArray`, how many places it has and its last place | `BattlePartySystem` |
| `const_PlayerStart` | integer | where each side begins in `m_PartyDataArray`, how many places it has and its last place | `BattlePartySystem` |
| `const_PlayerNum` | integer | where each side begins in `m_PartyDataArray`, how many places it has and its last place | `BattlePartySystem` |
| `const_PlayerLoopMax` | integer | where each side begins in `m_PartyDataArray`, how many places it has and its last place |  |
| `const_EnemyStart` | integer | where each side begins in `m_PartyDataArray`, how many places it has and its last place | `BattlePartySystem` |
| `const_EnemyNum` | integer | where each side begins in `m_PartyDataArray`, how many places it has and its last place | `BattlePartySystem` |
| `const_EnemyLoopMax` | integer | where each side begins in `m_PartyDataArray`, how many places it has and its last place | `BattlePartySystem` |
| `const_PartnerStart` | integer | where each side begins in `m_PartyDataArray`, how many places it has and its last place | `BattlePartySystem` |
| `const_PartnerNum` | integer | where each side begins in `m_PartyDataArray`, how many places it has and its last place | `BattlePartySystem` |
| `const_PartnerLoopMax` | integer | where each side begins in `m_PartyDataArray`, how many places it has and its last place |  |
| `const_StockStart` | integer | where each side begins in `m_PartyDataArray`, how many places it has and its last place | `BattlePartySystem` |
| `const_StockNum` | integer | where each side begins in `m_PartyDataArray`, how many places it has and its last place | `BattlePartySystem` |
| `const_StockLoopMax` | integer | where each side begins in `m_PartyDataArray`, how many places it has and its last place |  |
| `const_CycleNum` | integer | how many clocks `m_CycleArray` has |  |
