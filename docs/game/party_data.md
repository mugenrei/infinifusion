# The party

`smtvv.party_data`, the game's `BPL_PartyData`.

The party's demons, the Nahobino and their other two forms, Macca, the Magatsuhi gauge, guests and who fights. A demon has a place from 0 to 29 in this data, its `NkmIndex` (Nkm is nakama, "comrade"); 255 or -1 means nobody. The Nahobino and the two halves they are made of are `E_PLAYER_NAHOBINO`, `E_PLAYER_BOY` and `E_PLAYER_AOGAMI`.

What a `Set` function writes stays: it is the party that is saved. After changing a level, stats or skills call `UpdatePlayerParam` or `UpdateNkmParam`, or the changes do not count yet.

| Function | What it does |
| --- | --- |
| [`AddHeroStatFlag`](#addherostatflag) | Sets the mark that the human or Aogami exists. |
| [`AddNkmBst`](#addnkmbst) | Gives a demon several ailments at once. |
| [`AddNkmBstOne`](#addnkmbstone) | Gives a demon an ailment. |
| [`AddNkmDeffenceAishou`](#addnkmdeffenceaishou) | Adds to a demon's resistance number, not below 0. More means it takes more damage. |
| [`AddNkmExp`](#addnkmexp) | Adds to a demon's experience. |
| [`AddNkmHP`](#addnkmhp) | Adds to a demon's HP, from 0 up to its highest; a negative number takes away. |
| [`AddNkmMP`](#addnkmmp) | Adds to a demon's MP, from 0 up to its highest; a negative number takes away. |
| [`AddPartyMakka`](#addpartymakka) | Gives the party Macca, up to 99,999,999; a negative number takes it away, down to 0. |
| [`AddPartySkillSource`](#addpartyskillsource) | Adds to the skill source the party has, a currency this version of the game does not show; a negative number takes away. |
| [`AddPlayerAbility`](#addplayerability) | Adds to one of a player form's five own stats and works them all out again. |
| [`AddPlayerBst`](#addplayerbst) | Gives a player form several ailments at once. |
| [`AddPlayerBstOne`](#addplayerbstone) | Gives a player form an ailment. |
| [`AddPlayerDeffenceAishou`](#addplayerdeffenceaishou) | Adds to a player form's resistance number, not below 0. More means it takes more damage. |
| [`AddPlayerExp`](#addplayerexp) | Adds to a player form's experience. |
| [`AddPlayerHP`](#addplayerhp) | Adds to a player form's HP, from 0 up to the highest; a negative number takes away. |
| [`AddPlayerMAGGauge`](#addplayermaggauge) | Adds to the MAG gauge, within its limits. |
| [`AddPlayerMP`](#addplayermp) | Adds to a player form's MP, up to the highest; a negative number takes away. |
| [`AddUpliftingGauge`](#addupliftinggauge) | Adds to the Magatsuhi gauge, from 0 to 100; a negative number takes away. |
| [`CalcPlayerBuildSkillTekisei`](#calcplayerbuildskilltekisei) | Adds to a skill potential a player form has gained. |
| [`CalcPlayerDevilBuildSkillTekisei`](#calcplayerdevilbuildskilltekisei) | Adds to a skill potential a demon has gained. |
| [`CanBeCorrectedSkillTekiseiForPlayer`](#canbecorrectedskilltekiseiforplayer) | Tells whether a player form's potential can still be raised. |
| [`CanBeCorrectedSkillTekiseiForPlayerDevil`](#canbecorrectedskilltekiseiforplayerdevil) | Tells whether a demon's potential can still be raised. |
| [`ChangeBtlNkmIndexArray`](#changebtlnkmindexarray) | Sets the three battle places. |
| [`ChangeNkmIndexArray`](#changenkmindexarray) | Puts the stock in a new order. |
| [`CheckHeroStatFlag`](#checkherostatflag) | Tells whether the human or Aogami exists. |
| [`CheckNkmBst`](#checknkmbst) | Tells whether a demon has any of several ailments. |
| [`CheckNkmBstOne`](#checknkmbstone) | Tells whether a demon has an ailment. `"E_BAD_STATUS_DEAD"` asks whether it has fallen. |
| [`CheckNkmSkillSlotNum`](#checknkmskillslotnum) | Tells how many skill slots a demon has in the end: by itself, by the Miracles, or all eight for guests and bonus demons. |
| [`CheckPartyAllCure`](#checkpartyallcure) | Tells whether somebody in the party needs healing. The Leyline Fount asks it before it offers to heal. |
| [`CheckPlayerBst`](#checkplayerbst) | Tells whether a player form has any of several ailments. |
| [`CheckPlayerBstOne`](#checkplayerbstone) | Tells whether a player form has an ailment. |
| [`CheckPrimeMinisterNahobino`](#checkprimeministernahobino) | Tells whether the prime minister's Nahobino fights instead of the player's: the flag `lot` is set. |
| [`ClearNkmBattleUnit`](#clearnkmbattleunit) | Takes every demon out of the battle places. |
| [`ClearPlayerSkill`](#clearplayerskill) | Empties a skill slot of a player form. |
| [`ClearShiseijoBackupData`](#clearshiseijobackupdata) | Forgets the copy that was kept of Tao or Yoko. |
| [`ClearStockNkmIndex`](#clearstocknkmindex) | Empties the stock's order. |
| [`Const_GetNkmEntryMax`](#const_getnkmentrymax) | Tells how many demons there is room for at most: 30. |
| [`DebugNkmSetBonusDevilFlag`](#debugnkmsetbonusdevilflag) | Does nothing in this version of the game. |
| [`DebugNkmSetLevel`](#debugnkmsetlevel) | Puts a demon at a level, up or down. |
| [`DebugNkmSetParameter`](#debugnkmsetparameter) | Makes a demon's stat a given number, by changing the part it gained. |
| [`DebugPlayerSetLevel`](#debugplayersetlevel) | Puts a player form at a level, up or down. |
| [`DeleteNkmBst`](#deletenkmbst) | Heals several ailments of a demon at once. |
| [`DeleteNkmBstOne`](#deletenkmbstone) | Heals one ailment of a demon. `"E_BAD_STATUS_DEAD"` lets it stand up again. |
| [`DeletePlayerBst`](#deleteplayerbst) | Heals several ailments of a player form at once. |
| [`DeletePlayerBstOne`](#deleteplayerbstone) | Heals one ailment of a player form. |
| [`DelHeroStatFlag`](#delherostatflag) | Clears the mark that the human or Aogami exists. |
| [`EntryMaouBlank`](#entrymaoublank) | Adds a demon as `EntryNkmBlank` does, enters it in the Compendium and sets the flag its fusion waits for. |
| [`EntryNkmBlank`](#entrynkmblank) | Adds a demon of a kind to the party, in the first empty place. The story uses it when somebody joins. |
| [`EntryNkmBlankForFusion`](#entrynkmblankforfusion) | Adds the demon a fusion made, in the first empty place. |
| [`GetBonusDevilSkillSlotNum`](#getbonusdevilskillslotnum) | Tells how many skill slots a bonus demon has: 8. |
| [`GetBtlNkmIndexArray`](#getbtlnkmindexarray) | Lists the three battle places: an `NkmIndex` each, or 255 for an empty one. |
| [`GetEntryNkmMax`](#getentrynkmmax) | Tells how many demons fit into the stock now. |
| [`GetEntryNkmNum`](#getentrynkmnum) | Counts the demons in the party. |
| [`GetGlobalEntryId`](#getglobalentryid) | Gives the next number for a demon that joins. |
| [`GetGuestNum`](#getguestnum) | Counts the guests in the party. |
| [`GetGuestSkillSlotNum`](#getguestskillslotnum) | Counts the slots a guest needs for the skills they have. |
| [`GetHeroStatFlag`](#getherostatflag) | Gives the two marks of who exists as a sum: 1 for the human, 2 for Aogami. |
| [`GetLevelMax`](#getlevelmax) | Tells the highest level there is now: 99, or 150 once the party has the Miracle for it (145). |
| [`GetMainHero`](#getmainhero) | Tells who the player is: the human, Aogami or the Nahobino (`"E_HERO_KIND_UNITE"`). |
| [`GetMultiMagatsuhiSkillList`](#getmultimagatsuhiskilllist) | Lists the Magatsuhi skills for several demons that a kind takes part in. |
| [`GetMultiMagatsuhiSkillUsageNkmIndexArray`](#getmultimagatsuhiskillusagenkmindexarray) | Lists the party's demons that take part in a Magatsuhi skill for several. |
| [`GetNkmAbility`](#getnkmability) | Gives a demon's final stats with its highest HP and MP. |
| [`GetNkmAbilityDataByAbilityName`](#getnkmabilitydatabyabilityname) | Tells one of a demon's final stats, or its highest HP or MP. |
| [`GetNkmAddGetSkill`](#getnkmaddgetskill) | Tells the skill a demon learns by itself at a level, or 0. |
| [`GetNkmAllSkillList`](#getnkmallskilllist) | Lists a demon's skills, automatic ones at the end. |
| [`GetNkmAutoSkillList`](#getnkmautoskilllist) | Lists a demon's automatic skills; 0 is an empty slot. |
| [`GetNkmAutoSkillSlot`](#getnkmautoskillslot) | Tells how many slots a demon has for automatic skills. |
| [`GetNkmBattleUnitList`](#getnkmbattleunitlist) | Lists the three battle places: an `NkmIndex` each, or 255 for an empty one. |
| [`GetNkmBattleUnitNum`](#getnkmbattleunitnum) | Counts the demons in the battle party. |
| [`GetNkmBtlEntryCnt`](#getnkmbtlentrycnt) | Tells the count of battles a demon fought in, 0 to 100, which its loyalty comes from. |
| [`GetNkmData`](#getnkmdata) | Gives everything about a demon: its kind (`m_Id`), level, HP, stats, skills, resistances, potentials. |
| [`GetNkmDefenceAishou`](#getnkmdefenceaishou) | Lists a demon's 28 resistances in the order of `E_ATTRIBUTE_TYPE`: 100 is normal, 125 weak, 50 resists, 0 blocks, 999 repels, 1000 drains. |
| [`GetNkmdUpLevel`](#getnkmduplevel) | Tells how many levels a demon's experience is enough for right now. |
| [`GetNkmEntryListArray`](#getnkmentrylistarray) | Lists the stock in its order: 30 numbers, each an `NkmIndex` or 255 for an empty place. |
| [`GetNkmFriendshipLv`](#getnkmfriendshiplv) | Tells a demon's loyalty. |
| [`GetNkmHP`](#getnkmhp) | Tells a demon's HP. |
| [`GetNkmIndexByAttrType`](#getnkmindexbyattrtype) | Finds the first demon in the party with two traits. |
| [`GetNkmIndexByAttrTypeArray`](#getnkmindexbyattrtypearray) | Lists the party's demons with two traits. |
| [`GetNkmIndexByDevilID`](#getnkmindexbydevilid) | Finds the demon of a kind in the party. |
| [`GetNkmIndexByEntryList`](#getnkmindexbyentrylist) | Tells which demon is at a place of the stock's order. |
| [`GetNkmLevel`](#getnkmlevel) | Tells a demon's level. |
| [`GetNkmMP`](#getnkmmp) | Tells a demon's MP. |
| [`GetNkmNextExp`](#getnkmnextexp) | Tells how much experience a demon needs from its level to the next. |
| [`GetNkmNextExp_Level`](#getnkmnextexp_level) | Tells how much experience a demon needs from a level to the next. [What a level costs](rules/level-up.md#what-a-level-costs). |
| [`GetNkmSkillCost_NkmIndex`](#getnkmskillcost_nkmindex) | Tells the MP a skill costs a demon, with its potentials. |
| [`GetNkmSkillList`](#getnkmskilllist) | Lists a demon's eight skill slots; 0 is an empty one. |
| [`GetNkmSkillSlot`](#getnkmskillslot) | Tells how many skill slots a demon has by itself. |
| [`GetNkmSkillSlotNum`](#getnkmskillslotnum) | Tells how many skill slots the Miracles give demons: 4 to 8 (Miracles 51 to 54). |
| [`GetNkmSkillTekisei`](#getnkmskilltekisei) | Lists a demon's twelve potentials in the order of `E_SKILL_TEKISEI_CATEGORY`. |
| [`GetNkmSkillValidNum`](#getnkmskillvalidnum) | Answers 1 whatever the demon knows. |
| [`GetNkmUniqueSkillId`](#getnkmuniqueskillid) | Tells a demon's innate skill. |
| [`GetPartnerBattleUnitList`](#getpartnerbattleunitlist) | Lists the partners who are in the battle. |
| [`GetPartnerData`](#getpartnerdata) | Gives everything about a partner, a person who fights beside the party. |
| [`GetPartyMakka`](#getpartymakka) | Tells how much Macca the party has. |
| [`GetPartyMakkaMax`](#getpartymakkamax) | Tells the most Macca the party can have: 99,999,999. |
| [`GetPartySkillSource`](#getpartyskillsource) | Tells how much skill source the party has, a currency this version of the game does not show. |
| [`GetPlayerAbilityDataByAbilityName`](#getplayerabilitydatabyabilityname) | Tells one of the Nahobino's final stats, or their highest HP or MP. |
| [`GetPlayerAddGetSkill`](#getplayeraddgetskill) | Tells the skill a player form learns by itself at a level, or 0. |
| [`GetPlayerAddGetSkillArray`](#getplayeraddgetskillarray) | Lists the skills a player form learns by itself at a level. |
| [`GetPlayerAutoSkillSlot`](#getplayerautoskillslot) | Tells how many slots a player form has for automatic skills, at least 1. |
| [`GetPlayerBuildSkillTekiseiMax`](#getplayerbuildskilltekiseimax) | Tells how much more a player form can gain in a potential. |
| [`GetPlayerData`](#getplayerdata) | Gives everything about a player form: level, HP, stats, skills, resistances, potentials, names. |
| [`GetPlayerDevilBuildSkillTekiseiMax`](#getplayerdevilbuildskilltekiseimax) | Tells how much more a demon can gain in a potential. |
| [`GetPlayerDevilIndexAfterBattle`](#getplayerdevilindexafterbattle) | Tells which demon is at one of the three battle places. |
| [`GetPlayerDevilSkillTekisei`](#getplayerdevilskilltekisei) | Tells a skill potential of a demon. |
| [`GetPlayerHP`](#getplayerhp) | Tells a player form's HP. |
| [`GetPlayerLevel`](#getplayerlevel) | Tells a player form's level. |
| [`GetPlayerMAGGauge`](#getplayermaggauge) | Tells the MAG gauge's value. |
| [`GetPlayerMAGGaugeMax`](#getplayermaggaugemax) | Tells the MAG gauge's highest value, 100 for each bar. |
| [`GetPlayerMAGGaugeStockNum`](#getplayermaggaugestocknum) | Tells how many full bars the MAG gauge holds. |
| [`GetPlayerMP`](#getplayermp) | Tells a player form's MP. |
| [`GetPlayerNextExp`](#getplayernextexp) | Tells how much experience a player form needs from its level to the next; 0 at the highest. |
| [`GetPlayerNextExp_Level`](#getplayernextexp_level) | Tells how much experience the Nahobino needs from a level to the next. [What a level costs](rules/level-up.md#what-a-level-costs). |
| [`GetPlayerPanelPositionInBattle`](#getplayerpanelpositioninbattle) | Tells the place of the Nahobino's panel among the four in a battle. |
| [`GetPlayerSkillCost`](#getplayerskillcost) | Tells the MP a skill costs a player form, with its potentials. |
| [`GetPlayerSkillSlot`](#getplayerskillslot) | Tells how many skill slots a player form's data has, at least 4. |
| [`GetPlayerSkillSlotNum`](#getplayerskillslotnum) | Tells how many skill slots the Miracles give the Nahobino: 4 to 8 (Miracles 61 to 64). |
| [`GetPlayerSkillTekisei`](#getplayerskilltekisei) | Tells a skill potential of the Nahobino. |
| [`GetPlayerSkillValidNum`](#getplayerskillvalidnum) | Counts the skills a player form knows. |
| [`GetPlayerUnionLevel`](#getplayerunionlevel) | Tells the Nahobino's union level. |
| [`GetPlayerUniqueSkillId`](#getplayeruniqueskillid) | Tells the Nahobino's innate skill. |
| [`GetPlayerUpLevel`](#getplayeruplevel) | Tells how many levels a player form's experience is enough for right now. |
| [`GetPriorityOfDefenceAishou`](#getpriorityofdefenceaishou) | Turns a kind's resistance to an element into a number to sort by: blocking, draining and repelling come first. |
| [`GetReassignablePlayerParamPoint`](#getreassignableplayerparampoint) | Tells how many stat points the Nahobino would get back. |
| [`GetScenarioDevilSkillSlotNum`](#getscenariodevilskillslotnum) | Tells how many skill slots Tao and Yoko have: 8. |
| [`GetShiseijoWinCount`](#getshiseijowincount) | Tells how many battles Tao or Yoko won with the party. |
| [`GetShiseijyoNum`](#getshiseijyonum) | Counts Tao and Yoko in the party. |
| [`GetSkillTekiseiLimitByCategory`](#getskilltekiseilimitbycategory) | Tells how far a potential goes: 9, or 5 for support and healing. |
| [`GetSkillTekiseiParameter`](#getskilltekiseiparameter) | Tells how strong a skill gets through a potential, in percent. |
| [`getSotrWindowIndex`](#getsotrwindowindex) | Tells which order is chosen in a sort window. |
| [`getSotrWindowOrder`](#getsotrwindoworder) | Tells whether a sort window orders upwards or downwards. |
| [`GetStockMax`](#getstockmax) | Tells how many demons fit into the stock now. The Miracles of the Divine Garrison raise it. |
| [`GetStockMaxEnum`](#getstockmaxenum) | Tells how many demons there is room for at most: 30. |
| [`GetStockNkmIndex`](#getstocknkmindex) | Tells which demon is at a place of the stock's order. |
| [`GetUniquSkillInfoReductionRelicCollectionTime`](#getuniquskillinforeductionreliccollectiontime) | Tells how many fighting demons have the innate skill that shortens the wait for relics, and how much it shortens it. |
| [`GetUpliftingGauge`](#getupliftinggauge) | Tells how full the Magatsuhi gauge is. |
| [`IncShiseijoWinCount`](#incshiseijowincount) | Adds one to the battles Tao or Yoko won with the party, up to 999. |
| [`IsAogamiExist`](#isaogamiexist) | Tells whether Aogami is there: the flag `sflag0003_no_exist_aogami` is not set. |
| [`IsBonusDevil`](#isbonusdevil) | Tells whether a demon is one of the bonus demons, which have all eight skill slots. |
| [`IsBoyExist`](#isboyexist) | Tells whether the human is there: the flag `sflag0002_no_exist_boy` is not set. |
| [`IsDouble`](#isdouble) | Tells whether the player is the human with Aogami beside them, still two people. |
| [`IsEnableMultiMagatsuhiSkillByDevilIdList`](#isenablemultimagatsuhiskillbydevilidlist) | Tells whether a list of kinds has everyone a Magatsuhi skill needs. True for a skill that needs nobody. |
| [`IsEnableMultiMagatsuhiSkillByPartyData`](#isenablemultimagatsuhiskillbypartydata) | Tells whether the demons that must be together for a Magatsuhi skill are fighting. True for a skill that needs nobody. |
| [`IsEntryNkm`](#isentrynkm) | Tells whether the party has a demon of a kind. |
| [`IsExistShiseijoBackupData`](#isexistshiseijobackupdata) | Tells whether a copy of Tao or Yoko was kept. |
| [`IsGuest`](#isguest) | Tells whether a demon in the party is a guest of the story, such as Yoko or Hayataro. |
| [`IsNahobino`](#isnahobino) | Tells whether the player is the Nahobino now, and not the human or Aogami. |
| [`IsScenarioSkillSlotDevil`](#isscenarioskillslotdevil) | Tells whether a kind is Tao or Yoko, who have all eight skill slots. |
| [`IsScenarioSkillSlotNkm`](#isscenarioskillslotnkm) | Tells whether a demon in the party is Tao or Yoko, who have all eight skill slots. |
| [`IsShiseijyoTao`](#isshiseijyotao) | Tells whether a kind is Tao Isonokami in her demon form (365). |
| [`IsShiseijyoTaoByNkmIndex`](#isshiseijyotaobynkmindex) | Tells whether a demon in the party is Tao Isonokami in her demon form (kind 365). |
| [`IsShiseijyoYoko`](#isshiseijyoyoko) | Tells whether a kind is Yoko Hiromine in her demon form (366). |
| [`IsShiseijyoYokoByNkmIndex`](#isshiseijyoyokobynkmindex) | Tells whether a demon in the party is Yoko Hiromine in her demon form (kind 366). |
| [`IsValidNkmEntryList`](#isvalidnkmentrylist) | Tells whether a place in the stock's order has a demon. |
| [`LoadGuestParameter`](#loadguestparameter) | Gives back the copy that was kept of a guest. |
| [`MakeupPartnerData`](#makeuppartnerdata) | Makes the data of the two partners. The game does it as it starts. |
| [`NkmAddBtlEntryCnt`](#nkmaddbtlentrycnt) | Adds to the count of battles a demon fought in, which its loyalty comes from. At most 100. |
| [`NkmDataClearAll`](#nkmdataclearall) | Empties the whole party. The game's debug starts of a quest do this first. |
| [`NkmDataInit`](#nkmdatainit) | Fills a place with a new demon of a kind: its level, stats and skills as the game has them. |
| [`NkmDataSetGlobalFlag`](#nkmdatasetglobalflag) | Sets or clears one of a demon's marks. Mark 2 is "fights". |
| [`NkmGetAbilityBlank`](#nkmgetabilityblank) | Tells how far a stat of a demon is from 999, with what its skills add. |
| [`NkmGetAbilityBlankNoApply`](#nkmgetabilityblanknoapply) | Tells how far a stat of a demon is from 999, counting only its own and what it gained. |
| [`NkmGrowUp`](#nkmgrowup) | Raises a demon's level, with the stats of the new levels. |
| [`NkmIndexIsValid`](#nkmindexisvalid) | Tells whether a number can be a demon's place: 0 to 29. |
| [`NkmIsBattleUnit`](#nkmisbattleunit) | Tells whether a demon is in the battle party. |
| [`NkmIsHaveSkill`](#nkmishaveskill) | Tells whether a demon knows a skill. |
| [`NkmIsUseableSkill`](#nkmisuseableskill) | Tells whether a demon may use a skill at all. Another kind's own skill is not for it. |
| [`NkmParamBuildUp`](#nkmparambuildup) | Raises one stat of a demon, as an Incense does. |
| [`NkmSetBtlEntryCnt`](#nkmsetbtlentrycnt) | Sets the count of battles a demon fought in, which its loyalty comes from. At most 100. |
| [`NkmSetFriendshipLv`](#nkmsetfriendshiplv) | It would set a demon's loyalty, but it does nothing in the retail game. Loyalty comes from the battles fought. |
| [`NkmSkillGet`](#nkmskillget) | Teaches a demon a skill, in the first slot that is free. |
| [`OffsetGuestLevel`](#offsetguestlevel) | Gives a guest's data back at the level it would have now: a guest who comes back has levelled with the Nahobino. |
| [`PartnerDataSetGlobalFlag`](#partnerdatasetglobalflag) | Sets or clears one of a partner's marks. |
| [`PartnerIsBattleUnit`](#partnerisbattleunit) | Tells whether a partner (a person who fights beside the party) is in the battle. |
| [`PartyAllCure`](#partyallcure) | Heals everyone in the party: full HP and MP, no ailments, the fallen stand up. The Leyline Founts and the story use it. |
| [`PayerForceSpecifiedLevel`](#payerforcespecifiedlevel) | Puts a player form at a level, from level 1 up, as if it had gained each one. |
| [`PlayerGetAbilityBlank`](#playergetabilityblank) | Tells how far a stat of a player form is from 999, with what its skills add. |
| [`PlayerGetAbilityBlankNoApply`](#playergetabilityblanknoapply) | Tells how far a stat of a player form is from 999, counting only its own and what it gained. |
| [`PlayerGrowUp`](#playergrowup) | Raises a player form's level. |
| [`PlayerGrowUp_Param`](#playergrowup_param) | Adds to a player form's own stats and works them out again. |
| [`PlayerIsHaveSkill`](#playerishaveskill) | Tells whether a player form knows a skill. |
| [`PlayerIsUseableSkill`](#playerisuseableskill) | Tells whether a player form may use a skill at all. A demon's own skill is not for them. |
| [`PlayerLevelExpSync`](#playerlevelexpsync) | Sets the experience of the player's forms to what their level needs. |
| [`PlayerParamBuildUp`](#playerparambuildup) | Raises one stat of a player form without spending points, as a Balm does. |
| [`PlayerParamPointUp`](#playerparampointup) | Spends a player form's free stat points on one stat. |
| [`PlayerSetLevelOne`](#playersetlevelone) | Puts a player form back to level 1 with the stats of that level and no experience. |
| [`PlayerSkillGet`](#playerskillget) | Teaches a player form a skill, in the first slot that is free. |
| [`ReBuildGlobalEntryId`](#rebuildglobalentryid) | Numbers the party's demons again in the order they joined. |
| [`RemoveNkm`](#removenkm) | Removes a demon from the party for good. |
| [`RemoveNkmByDevilID`](#removenkmbydevilid) | Removes the demon of a kind from the party for good. The story uses it when a guest leaves. |
| [`RemoveNkmFixedBattleIndex`](#removenkmfixedbattleindex) | Removes a demon for good and leaves its battle place empty, without moving the others. |
| [`RemoveNkmInCamp`](#removenkmincamp) | Removes a demon from the party for good, as dismissing it in the menu does. |
| [`ResetGlobalEntryId`](#resetglobalentryid) | Starts the numbers `GetGlobalEntryId` gives at 0 again. |
| [`ResetPartyUniqueSkill`](#resetpartyuniqueskill) | Gives every demon the innate skill of its kind again. |
| [`ResetPlayerGrowUp_Param`](#resetplayergrowup_param) | Gives the Nahobino back the stat points they spent: their stats become those of their level. |
| [`ResetSetPlayerDevilIndexAfterBattle`](#resetsetplayerdevilindexafterbattle) | Empties one of the three battle places and takes the mark from its demon. |
| [`ReturnStockNkm`](#returnstocknkm) | Takes a demon out of the battle places and back to the stock. |
| [`SaveGuestParameter`](#saveguestparameter) | Keeps a copy of a guest in the party, so the guest comes back with the same level and skills. |
| [`SaveGuestParameterbyNkmData`](#saveguestparameterbynkmdata) | Keeps a copy of a guest's data, so the guest comes back with the same level and skills. |
| [`SaveShiseijoParameterAll`](#saveshiseijoparameterall) | Keeps a copy of Tao and Yoko as they are, for when they come back. The game does it as it starts a new save. |
| [`SetMainHero`](#setmainhero) | Changes who the player is: the human, Aogami or the Nahobino. |
| [`SetNkmBattleUnit`](#setnkmbattleunit) | Marks a demon as fighting or not. Three can fight. |
| [`SetNkmBattleUnitBlank`](#setnkmbattleunitblank) | Puts a demon in the first empty battle place, or takes it out of the battle places. |
| [`SetNkmBst`](#setnkmbst) | Sets all of a demon's ailments at once. |
| [`SetNkmDeffenceAishou`](#setnkmdeffenceaishou) | Sets how well a demon resists an element. |
| [`SetNkmHPMP`](#setnkmhpmp) | Sets a demon's HP and MP. |
| [`SetNkmSkill`](#setnkmskill) | Puts a skill in one of a demon's skill slots. |
| [`SetNkmSkillTekisei`](#setnkmskilltekisei) | Sets a demon's own skill potential. |
| [`SetPartnerBattleUnit`](#setpartnerbattleunit) | Marks a partner (a person who fights beside the party) as fighting or not. |
| [`SetPartyMakka`](#setpartymakka) | Sets the party's Macca. |
| [`SetPlayerAbility`](#setplayerability) | Sets one of a player form's five own stats. |
| [`SetPlayerBst`](#setplayerbst) | Sets all of a player form's ailments at once. |
| [`SetPlayerBuildSkillTekisei`](#setplayerbuildskilltekisei) | Sets a skill potential a player form has gained; more than the limit is cut. |
| [`SetPlayerDeffenceAishou`](#setplayerdeffenceaishou) | Sets how well a player form resists an element. |
| [`SetPlayerDevilBuildSkillTekisei`](#setplayerdevilbuildskilltekisei) | Sets a skill potential a demon has gained. |
| [`SetPlayerDevilIndexAfterBattle`](#setplayerdevilindexafterbattle) | Puts a demon at one of the three battle places and marks it as fighting. |
| [`SetPlayerHPMP`](#setplayerhpmp) | Sets a player form's HP and MP. |
| [`SetPlayerMAGGauge`](#setplayermaggauge) | Sets the MAG gauge, from 0 to 100 for each bar it holds. |
| [`SetPlayerMAGGaugeStockNum`](#setplayermaggaugestocknum) | Sets how many full bars the MAG gauge holds, at most 4. |
| [`SetPlayerName`](#setplayername) | Sets a player form's name. |
| [`SetPlayerPanelPositionInBattle`](#setplayerpanelpositioninbattle) | Sets the place of the Nahobino's panel among the four in a battle. |
| [`SetPlayerSkill`](#setplayerskill) | Puts a skill in a skill slot of a player form. |
| [`SetPlayerSkillTekisei`](#setplayerskilltekisei) | Sets a skill potential a player form has gained. |
| [`SetPlayerUnionLevel`](#setplayerunionlevel) | Sets the Nahobino's union level, at most 4. |
| [`SetShiseijoWinCount`](#setshiseijowincount) | Sets how many battles Tao or Yoko won with the party, from 0 to 999. |
| [`setSotrWindowIndex`](#setsotrwindowindex) | Remembers which order is chosen in a sort window. |
| [`setSotrWindowOrder`](#setsotrwindoworder) | Remembers whether a sort window orders upwards or downwards. |
| [`SetStockMax`](#setstockmax) | Sets how many demons the stock holds. |
| [`SetStockNkmIndex`](#setstocknkmindex) | Puts a demon at a place of the stock's order. |
| [`SortEntryNkmList`](#sortentrynkmlist) | Closes the gaps in the order of the stock: demons move up into empty places. |
| [`SummonBattleNkm`](#summonbattlenkm) | Marks a demon as fighting, so it takes a battle place. |
| [`UpdateBtlNkmIndexArray`](#updatebtlnkmindexarray) | Fills the three battle places again with the demons that are marked as fighting. |
| [`UpdateNkmParam`](#updatenkmparam) | Works out a demon's stats again: its own, what it gained and what its skills add. |
| [`UpdatePlayerParam`](#updateplayerparam) | Works out a player form's stats again: its own, what it gained and what its skills add. |

### AddHeroStatFlag

Sets the mark that the human or Aogami exists.

```lua
smtvv.party_data.AddHeroStatFlag(stat: E_HERO_STAT)
```

| Takes | Type | |
| --- | --- | --- |
| `stat` | [E_HERO_STAT](enums.md#e_hero_stat) |  |

**Called by** no Blueprint of the game.

*Read in its code.*

### AddNkmBst

Gives a demon several ailments at once.

```lua
smtvv.party_data.AddNkmBst(NkmIndex: integer, bst: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |
| `bst` | integer | a sum of bits, one for each `E_BAD_STATUS` |

**Called by** no Blueprint of the game.

*Read in its code.*

### AddNkmBstOne

Gives a demon an ailment.

```lua
smtvv.party_data.AddNkmBstOne(NkmIndex: integer, bst: E_BAD_STATUS)
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |
| `bst` | [E_BAD_STATUS](enums.md#e_bad_status) |  |

**Called by** 1 function of the game's Blueprints, in `BP_DebugParty_PartyData`.

*Read in its code. From the game's own Blueprints that use it.*

### AddNkmDeffenceAishou

Adds to a demon's resistance number, not below 0. More means it takes more damage.

```lua
smtvv.party_data.AddNkmDeffenceAishou(NkmIndex: integer, Type: E_ATTRIBUTE_TYPE, Value: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |
| `Type` | [E_ATTRIBUTE_TYPE](enums.md#e_attribute_type) |  |
| `Value` | integer |  |

**Called by** no Blueprint of the game.

*Read in its code.*

### AddNkmExp

Adds to a demon's experience.

```lua
smtvv.party_data.AddNkmExp(NkmIndex: integer, getExp: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |
| `getExp` | integer |  |

> [!WARNING]
> The level does not follow by itself (`GetNkmdUpLevel`, `NkmGrowUp`).

**Called by** 1 function of the game's Blueprints, in `BP_DebugParty_PartyData`.

*Read in its code. From the game's own Blueprints that use it.*

### AddNkmHP

Adds to a demon's HP, from 0 up to its highest; a negative number takes away.

```lua
smtvv.party_data.AddNkmHP(NkmIndex: integer, Value: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |
| `Value` | integer |  |

**Called by** 3 functions of the game's Blueprints, in `BP_Gimic_Chest_Piece`, `MEC_MapRelic`, `BP_MapTaoHeal`.

*Read in its code. From the game's own Blueprints that use it.*

### AddNkmMP

Adds to a demon's MP, from 0 up to its highest; a negative number takes away.

```lua
smtvv.party_data.AddNkmMP(NkmIndex: integer, Value: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |
| `Value` | integer |  |

**Called by** 2 functions of the game's Blueprints, in `BP_Gimic_Chest_Piece`, `MEC_MapRelic`.

*Read in its code. From the game's own Blueprints that use it.*

### AddPartyMakka

Gives the party Macca, up to 99,999,999; a negative number takes it away, down to 0.

```lua
smtvv.party_data.AddPartyMakka(Makka: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `Makka` | integer |  |

```lua
smtvv.party_data.AddPartyMakka(500)
```

**Called by** 85 functions of the game's Blueprints, among them `BP_CampDebug_MakkaMax`, `BP_CampDebug_MakkaZero`, `BP_DebugGameSetUp_FreePlay`, `BP_DebugGameSetUp_SQ001`.

*Read in its code. From the game's own Blueprints that use it.*

### AddPartySkillSource

Adds to the skill source the party has, a currency this version of the game does not show; a negative number takes away.

```lua
smtvv.party_data.AddPartySkillSource(Source: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `Source` | integer |  |

**Called by** 1 function of the game's Blueprints, in `BPL_DebugParty`.

*Read in its code. From the game's own Blueprints that use it.*

### AddPlayerAbility

Adds to one of a player form's five own stats and works them all out again.

```lua
smtvv.party_data.AddPlayerAbility(playerType: E_PLAYER_TYPE, Type: E_PARAM_TYPE, Value: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `playerType` | [E_PLAYER_TYPE](enums.md#e_player_type) | the Nahobino, the human or Aogami |
| `Type` | [E_PARAM_TYPE](enums.md#e_param_type) |  |
| `Value` | integer |  |

**Called by** no Blueprint of the game.

*Read in its code.*

### AddPlayerBst

Gives a player form several ailments at once.

```lua
smtvv.party_data.AddPlayerBst(playerType: E_PLAYER_TYPE, bst: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `playerType` | [E_PLAYER_TYPE](enums.md#e_player_type) | the Nahobino, the human or Aogami |
| `bst` | integer | a sum of bits, one for each `E_BAD_STATUS` |

**Called by** no Blueprint of the game.

*Read in its code.*

### AddPlayerBstOne

Gives a player form an ailment.

```lua
smtvv.party_data.AddPlayerBstOne(playerType: E_PLAYER_TYPE, bst: E_BAD_STATUS)
```

| Takes | Type | |
| --- | --- | --- |
| `playerType` | [E_PLAYER_TYPE](enums.md#e_player_type) | the Nahobino, the human or Aogami |
| `bst` | [E_BAD_STATUS](enums.md#e_bad_status) |  |

**Called by** no Blueprint of the game.

*Read in its code.*

### AddPlayerDeffenceAishou

Adds to a player form's resistance number, not below 0. More means it takes more damage.

```lua
smtvv.party_data.AddPlayerDeffenceAishou(playerType: E_PLAYER_TYPE, Type: E_ATTRIBUTE_TYPE, Value: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `playerType` | [E_PLAYER_TYPE](enums.md#e_player_type) | the Nahobino, the human or Aogami |
| `Type` | [E_ATTRIBUTE_TYPE](enums.md#e_attribute_type) |  |
| `Value` | integer |  |

**Called by** no Blueprint of the game.

*Read in its code.*

### AddPlayerExp

Adds to a player form's experience.

```lua
smtvv.party_data.AddPlayerExp(playerType: E_PLAYER_TYPE, getExp: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `playerType` | [E_PLAYER_TYPE](enums.md#e_player_type) | the Nahobino, the human or Aogami |
| `getExp` | integer |  |

> [!WARNING]
> The level does not follow by itself (`GetPlayerUpLevel`, `PlayerGrowUp`).

**Called by** 1 function of the game's Blueprints, in `BP_DebugParty_PartyData`.

*Read in its code. From the game's own Blueprints that use it.*

### AddPlayerHP

Adds to a player form's HP, from 0 up to the highest; a negative number takes away.

```lua
smtvv.party_data.AddPlayerHP(playerType: E_PLAYER_TYPE, Value: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `playerType` | [E_PLAYER_TYPE](enums.md#e_player_type) | the Nahobino, the human or Aogami |
| `Value` | integer |  |

**Called by** 3 functions of the game's Blueprints, in `BP_Gimic_Chest_Piece`, `MEC_MapRelic`, `BP_MapTaoHeal`.

*Read in its code. From the game's own Blueprints that use it.*

### AddPlayerMAGGauge

Adds to the MAG gauge, within its limits.

```lua
smtvv.party_data.AddPlayerMAGGauge(Value: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `Value` | integer |  |

**Called by** 1 function of the game's Blueprints, in `BattleActionTask`.

*Read in its code. From the game's own Blueprints that use it.*

### AddPlayerMP

Adds to a player form's MP, up to the highest; a negative number takes away.

```lua
smtvv.party_data.AddPlayerMP(playerType: E_PLAYER_TYPE, Value: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `playerType` | [E_PLAYER_TYPE](enums.md#e_player_type) | the Nahobino, the human or Aogami |
| `Value` | integer |  |

**Called by** 2 functions of the game's Blueprints, in `BP_Gimic_Chest_Piece`, `MEC_MapRelic`.

*From the game's own Blueprints that use it.*

### AddUpliftingGauge

Adds to the Magatsuhi gauge, from 0 to 100; a negative number takes away.

```lua
smtvv.party_data.AddUpliftingGauge(Add: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `Add` | integer |  |

```lua
smtvv.party_data.AddUpliftingGauge(100)
```

**Called by** 4 functions of the game's Blueprints, in `BP_DebugParty_MagatsuhiGauge`, `BP_EstomaCtrl`, `BP_Gimic_Chest_Piece`, `MEC_MapRelic`.

*Read in its code. From the game's own Blueprints that use it.*

### CalcPlayerBuildSkillTekisei

Adds to a skill potential a player form has gained.

```lua
smtvv.party_data.CalcPlayerBuildSkillTekisei(playerType: E_PLAYER_TYPE, Type: E_SKILL_TEKISEI_CATEGORY, Value: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `playerType` | [E_PLAYER_TYPE](enums.md#e_player_type) | the Nahobino, the human or Aogami |
| `Type` | [E_SKILL_TEKISEI_CATEGORY](enums.md#e_skill_tekisei_category) |  |
| `Value` | integer | how much; the limit of 9, or 5 for support and healing, holds |

**Called by** 1 function of the game's Blueprints, in `BP_DebugParty_PartyData`.

*Read in its code. From the game's own Blueprints that use it.*

### CalcPlayerDevilBuildSkillTekisei

Adds to a skill potential a demon has gained.

```lua
smtvv.party_data.CalcPlayerDevilBuildSkillTekisei(nakamaIndex: integer, Type: E_SKILL_TEKISEI_CATEGORY, Value: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `nakamaIndex` | integer | the demon's place in the party's data, 0 to 29 |
| `Type` | [E_SKILL_TEKISEI_CATEGORY](enums.md#e_skill_tekisei_category) |  |
| `Value` | integer | how much; the limit of 9, or 5 for support and healing, holds |

**Called by** no Blueprint of the game.

*Read in its code.*

### CanBeCorrectedSkillTekiseiForPlayer

Tells whether a player form's potential can still be raised.

```lua
smtvv.party_data.CanBeCorrectedSkillTekiseiForPlayer(playerType: E_PLAYER_TYPE, Type: E_SKILL_TEKISEI_CATEGORY, Value: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `playerType` | [E_PLAYER_TYPE](enums.md#e_player_type) | the Nahobino, the human or Aogami |
| `Type` | [E_SKILL_TEKISEI_CATEGORY](enums.md#e_skill_tekisei_category) |  |
| `Value` | integer |  |

**Gives** boolean

In the game: `CanBeCorrectedSkillTekiseiForPlayer("E_PLAYER_BOY", "E_SKILL_TEKISEI_CATEGORY_PHISICS", 1)` gave `true` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### CanBeCorrectedSkillTekiseiForPlayerDevil

Tells whether a demon's potential can still be raised.

```lua
smtvv.party_data.CanBeCorrectedSkillTekiseiForPlayerDevil(InNkmIndex: integer, InType: E_SKILL_TEKISEI_CATEGORY, InValue: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InNkmIndex` | integer | the demon's place in the party's data, 0 to 29 |
| `InType` | [E_SKILL_TEKISEI_CATEGORY](enums.md#e_skill_tekisei_category) |  |
| `InValue` | integer |  |

**Gives** boolean

In the game: `CanBeCorrectedSkillTekiseiForPlayerDevil(17, "E_SKILL_TEKISEI_CATEGORY_PHISICS", 1)` gave `true` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### ChangeBtlNkmIndexArray

Sets the three battle places.

```lua
smtvv.party_data.ChangeBtlNkmIndexArray(indexArray: list of integer)
```

| Takes | Type | |
| --- | --- | --- |
| `indexArray` | list of integer | the `NkmIndex` of up to three demons |

> [!WARNING]
> It does not mark them as fighting; `SetNkmBattleUnit` does.

**Called by** no Blueprint of the game.

*Read in its code.*

### ChangeNkmIndexArray

Puts the stock in a new order.

```lua
smtvv.party_data.ChangeNkmIndexArray(indexArray: list of integer)
```

| Takes | Type | |
| --- | --- | --- |
| `indexArray` | list of integer | the `NkmIndex` of each demon in the order wanted |

**Called by** no Blueprint of the game.

*Read in its code.*

### CheckHeroStatFlag

Tells whether the human or Aogami exists.

```lua
smtvv.party_data.CheckHeroStatFlag(stat: E_HERO_STAT) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `stat` | [E_HERO_STAT](enums.md#e_hero_stat) |  |

**Gives** boolean

In the game: `CheckHeroStatFlag("E_HERO_STAT_BOY_EXIST")` gave `true` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### CheckNkmBst

Tells whether a demon has any of several ailments.

```lua
smtvv.party_data.CheckNkmBst(NkmIndex: integer, bst: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |
| `bst` | integer | a sum of bits, one for each `E_BAD_STATUS` |

**Gives** boolean

In the game: `CheckNkmBst(17, 1)` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### CheckNkmBstOne

Tells whether a demon has an ailment. `"E_BAD_STATUS_DEAD"` asks whether it has fallen.

```lua
smtvv.party_data.CheckNkmBstOne(NkmIndex: integer, bst: E_BAD_STATUS) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |
| `bst` | [E_BAD_STATUS](enums.md#e_bad_status) |  |

**Gives** boolean

In the game: `CheckNkmBstOne(17, "E_BAD_STATUS_DEAD")` gave `false` on the map and in a battle

**Called by** 6 functions of the game's Blueprints, among them `BPL_CampParty`, `BP_Gimic_Chest_Piece`, `MEC_MapRelic`, `BP_MapAutoHeal`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### CheckNkmSkillSlotNum

Tells how many skill slots a demon has in the end: by itself, by the Miracles, or all eight for guests and bonus demons.

```lua
smtvv.party_data.CheckNkmSkillSlotNum(InNkmIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InNkmIndex` | integer | the demon's place in the party's data, 0 to 29 |

**Gives** integer

In the game: `CheckNkmSkillSlotNum(17)` gave `8` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### CheckPartyAllCure

Tells whether somebody in the party needs healing. The Leyline Fount asks it before it offers to heal.

```lua
smtvv.party_data.CheckPartyAllCure() -> boolean
```

**Gives** boolean

In the game: `CheckPartyAllCure()` gave `true` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `WB_Ryuketsu`.

*From the game's own Blueprints that use it. Seen in the running game.*

### CheckPlayerBst

Tells whether a player form has any of several ailments.

```lua
smtvv.party_data.CheckPlayerBst(playerType: E_PLAYER_TYPE, bst: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `playerType` | [E_PLAYER_TYPE](enums.md#e_player_type) | the Nahobino, the human or Aogami |
| `bst` | integer | a sum of bits, one for each `E_BAD_STATUS` |

**Gives** boolean

In the game: `CheckPlayerBst("E_PLAYER_BOY", 1)` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### CheckPlayerBstOne

Tells whether a player form has an ailment.

```lua
smtvv.party_data.CheckPlayerBstOne(playerType: E_PLAYER_TYPE, bst: E_BAD_STATUS) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `playerType` | [E_PLAYER_TYPE](enums.md#e_player_type) | the Nahobino, the human or Aogami |
| `bst` | [E_BAD_STATUS](enums.md#e_bad_status) |  |

**Gives** boolean

In the game: `CheckPlayerBstOne("E_PLAYER_BOY", "E_BAD_STATUS_DEAD")` gave `false` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `BPL_CampParty`, `BP_MapAutoHeal`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### CheckPrimeMinisterNahobino

Tells whether the prime minister's Nahobino fights instead of the player's: the flag `lot` is set.

```lua
smtvv.party_data.CheckPrimeMinisterNahobino() -> boolean
```

**Gives** boolean

In the game: `CheckPrimeMinisterNahobino()` gave `false` on the map and in a battle

**Called by** 57 functions of the game's Blueprints, among them `EB_GameOver`, `BattleSkillActionBase`, `EndOfBattle`, `sk_099`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### ClearNkmBattleUnit

Takes every demon out of the battle places.

```lua
smtvv.party_data.ClearNkmBattleUnit()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### ClearPlayerSkill

Empties a skill slot of a player form.

```lua
smtvv.party_data.ClearPlayerSkill(playerType: E_PLAYER_TYPE, skillSlot: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `playerType` | [E_PLAYER_TYPE](enums.md#e_player_type) | the Nahobino, the human or Aogami |
| `skillSlot` | integer | 0 to 7 |

**Called by** no Blueprint of the game.

*Read in its code.*

### ClearShiseijoBackupData

Forgets the copy that was kept of Tao or Yoko.

```lua
smtvv.party_data.ClearShiseijoBackupData(shiseijo: E_SHISEIJO)
```

| Takes | Type | |
| --- | --- | --- |
| `shiseijo` | [E_SHISEIJO](enums.md#e_shiseijo) |  |

**Called by** no Blueprint of the game.

*Read in its code.*

### ClearStockNkmIndex

Empties the stock's order.

```lua
smtvv.party_data.ClearStockNkmIndex() -> boolean
```

**Gives** boolean

> [!WARNING]
> The demons are still in the data, but nothing shows them until the order is made again.

**Called by** no Blueprint of the game.

*Read in its code.*

### Const_GetNkmEntryMax

Tells how many demons there is room for at most: 30.

```lua
smtvv.party_data.Const_GetNkmEntryMax() -> integer
```

**Gives** integer

In the game: `Const_GetNkmEntryMax()` gave `30` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BPL_CampParty`.

*From the game's own Blueprints that use it. Seen in the running game.*

### DebugNkmSetBonusDevilFlag

Does nothing in this version of the game.

```lua
smtvv.party_data.DebugNkmSetBonusDevilFlag(NkmIndex: integer, Val: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |
| `Val` | integer |  |

**Gives** always true

**Called by** 1 function of the game's Blueprints, in `BP_DebugParty_PartyData`.

*Read in its code.*

### DebugNkmSetLevel

Puts a demon at a level, up or down.

```lua
smtvv.party_data.DebugNkmSetLevel(NkmIndex: integer, Level: integer, takeOver_skill: boolean, takeOver_tekisei: boolean, takeOver_param: boolean) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |
| `Level` | integer | the level |
| `takeOver_skill` | boolean | true keeps its skills |
| `takeOver_tekisei` | boolean | true keeps its potentials |
| `takeOver_param` | boolean | true keeps the stats it gained |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_DebugParty_PartyData`.

*Read in its code. From the game's own Blueprints that use it.*

### DebugNkmSetParameter

Makes a demon's stat a given number, by changing the part it gained.

```lua
smtvv.party_data.DebugNkmSetParameter(NkmIndex: integer, Type: E_ABILITY_TYPE, Val: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |
| `Type` | [E_ABILITY_TYPE](enums.md#e_ability_type) |  |
| `Val` | integer | the stat it should have, up to 999 |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_DebugParty_PartyData`.

*Read in its code. From the game's own Blueprints that use it.*

### DebugPlayerSetLevel

Puts a player form at a level, up or down.

```lua
smtvv.party_data.DebugPlayerSetLevel(plyType: E_PLAYER_TYPE, Level: integer, takeOver_skill: boolean, takeOver_tekisei: boolean, takeOver_param: boolean) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `plyType` | [E_PLAYER_TYPE](enums.md#e_player_type) |  |
| `Level` | integer | the level |
| `takeOver_skill` | boolean | true keeps its skills |
| `takeOver_tekisei` | boolean | true keeps its potentials |
| `takeOver_param` | boolean | true keeps the stats it gained |

**Gives** boolean

**Called by** 2 functions of the game's Blueprints, in `BP_DebugParty_PartyData`, `BP_DebugMotionTestResultSpawner`.

*Read in its code. From the game's own Blueprints that use it.*

### DeleteNkmBst

Heals several ailments of a demon at once.

```lua
smtvv.party_data.DeleteNkmBst(NkmIndex: integer, bst: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |
| `bst` | integer | a sum of bits, one for each `E_BAD_STATUS` |

**Called by** no Blueprint of the game.

*Read in its code.*

### DeleteNkmBstOne

Heals one ailment of a demon. `"E_BAD_STATUS_DEAD"` lets it stand up again.

```lua
smtvv.party_data.DeleteNkmBstOne(NkmIndex: integer, bst: E_BAD_STATUS)
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |
| `bst` | [E_BAD_STATUS](enums.md#e_bad_status) |  |

**Called by** 3 functions of the game's Blueprints, in `BattleMain`, `BP_DebugParty_PartyData`, `BP_MapTaoHeal`.

*Read in its code. From the game's own Blueprints that use it.*

### DeletePlayerBst

Heals several ailments of a player form at once.

```lua
smtvv.party_data.DeletePlayerBst(playerType: E_PLAYER_TYPE, bst: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `playerType` | [E_PLAYER_TYPE](enums.md#e_player_type) | the Nahobino, the human or Aogami |
| `bst` | integer | a sum of bits, one for each `E_BAD_STATUS` |

**Called by** no Blueprint of the game.

*Read in its code.*

### DeletePlayerBstOne

Heals one ailment of a player form.

```lua
smtvv.party_data.DeletePlayerBstOne(playerType: E_PLAYER_TYPE, bst: E_BAD_STATUS)
```

| Takes | Type | |
| --- | --- | --- |
| `playerType` | [E_PLAYER_TYPE](enums.md#e_player_type) | the Nahobino, the human or Aogami |
| `bst` | [E_BAD_STATUS](enums.md#e_bad_status) |  |

**Called by** no Blueprint of the game.

*Read in its code.*

### DelHeroStatFlag

Clears the mark that the human or Aogami exists.

```lua
smtvv.party_data.DelHeroStatFlag(stat: E_HERO_STAT)
```

| Takes | Type | |
| --- | --- | --- |
| `stat` | [E_HERO_STAT](enums.md#e_hero_stat) |  |

**Called by** no Blueprint of the game.

*Read in its code.*

### EntryMaouBlank

Adds a demon as `EntryNkmBlank` does, enters it in the Compendium and sets the flag its fusion waits for.

```lua
smtvv.party_data.EntryMaouBlank(DevilID: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BPL_Common`.

*Read in its code. From the game's own Blueprints that use it.*

### EntryNkmBlank

Adds a demon of a kind to the party, in the first empty place. The story uses it when somebody joins.

```lua
smtvv.party_data.EntryNkmBlank(DevilID: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |

**Gives** its `NkmIndex`, or -1 when there is no room or the party has the kind already

```lua
local demon = smtvv.party_data.EntryNkmBlank(38)
```

**Called by** 39 functions of the game's Blueprints, among them `BPL_Common`, `BP_MapDebug_Garden_SetParty`, `BP_DebugParty_NkmPartyIn`, `BP_DebugMotionTestResultSpawner`.

**See** [`SetNkmBattleUnitBlank`](#setnkmbattleunitblank), [`RemoveNkmByDevilID`](#removenkmbydevilid)

*Read in its code. From the game's own Blueprints that use it.*

### EntryNkmBlankForFusion

Adds the demon a fusion made, in the first empty place.

```lua
smtvv.party_data.EntryNkmBlankForFusion(DevilID: integer, bOpenAnalyze: boolean, isOriginalSummon: boolean) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |
| `bOpenAnalyze` | boolean | true also shows everything about it in the Compendium |
| `isOriginalSummon` | boolean | false, as the game does it |

**Gives** its `NkmIndex`, or -1 when there is no room or the party has the kind already

**Called by** no Blueprint of the game.

*Read in its code.*

### GetBonusDevilSkillSlotNum

Tells how many skill slots a bonus demon has: 8.

```lua
smtvv.party_data.GetBonusDevilSkillSlotNum() -> integer
```

**Gives** integer

In the game: `GetBonusDevilSkillSlotNum()` gave `8` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetBtlNkmIndexArray

Lists the three battle places: an `NkmIndex` each, or 255 for an empty one.

```lua
smtvv.party_data.GetBtlNkmIndexArray() -> list of integer
```

**Gives** list of integer

In the game: `GetBtlNkmIndexArray()` gave `{255, 255, 255}` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `BPL_CampParty`, `BPL_UICommon`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetEntryNkmMax

Tells how many demons fit into the stock now.

```lua
smtvv.party_data.GetEntryNkmMax() -> integer
```

**Gives** integer

In the game: `GetEntryNkmMax()` gave `24` on the map and in a battle

**Called by** 34 functions of the game's Blueprints, among them `BattleCommand`, `BPL_CampParty`, `MM_M016_E0885`, `MM_M016_E0885_Direct`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetEntryNkmNum

Counts the demons in the party.

```lua
smtvv.party_data.GetEntryNkmNum() -> integer
```

**Gives** integer

In the game: `GetEntryNkmNum()` gave `23` on the map and in a battle

**Called by** 35 functions of the game's Blueprints, among them `BattleCommand`, `BPL_PartyDebug`, `MM_M016_E0885`, `MM_M016_E0885_Direct`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetGlobalEntryId

Gives the next number for a demon that joins.

```lua
smtvv.party_data.GetGlobalEntryId() -> integer
```

**Gives** integer

> [!WARNING]
> Each call uses up a number.

In the game: `GetGlobalEntryId()` gave `227` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetGuestNum

Counts the guests in the party.

```lua
smtvv.party_data.GetGuestNum() -> integer
```

**Gives** integer

In the game: `GetGuestNum()` gave `0` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_Garden_PlayerTalk`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetGuestSkillSlotNum

Counts the slots a guest needs for the skills they have.

```lua
smtvv.party_data.GetGuestSkillSlotNum(InNkmIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InNkmIndex` | integer | the demon's place in the party's data, 0 to 29 |

**Gives** integer

In the game: `GetGuestSkillSlotNum(17)` gave `8` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetHeroStatFlag

Gives the two marks of who exists as a sum: 1 for the human, 2 for Aogami.

```lua
smtvv.party_data.GetHeroStatFlag() -> integer
```

**Gives** integer

In the game: `GetHeroStatFlag()` gave `3` on the map and in a battle

**Called by** no Blueprint of the game.

**See** [`CheckHeroStatFlag`](#checkherostatflag)

*Read in its code. Seen in the running game.*

### GetLevelMax

Tells the highest level there is now: 99, or 150 once the party has the Miracle for it (145).

```lua
smtvv.party_data.GetLevelMax() -> integer
```

**Gives** integer

In the game: `GetLevelMax()` gave `150` on the map and in a battle

**Called by** 6 functions of the game's Blueprints, in `BPL_PartyDebug`, `BP_DebugMotionTestResultSpawner`, `WB_ResultTop`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetMainHero

Tells who the player is: the human, Aogami or the Nahobino (`"E_HERO_KIND_UNITE"`).

```lua
smtvv.party_data.GetMainHero() -> E_HERO_KIND
```

**Gives** [E_HERO_KIND](enums.md#e_hero_kind)

In the game: `GetMainHero()` gave `"E_HERO_KIND_UNITE"` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetMultiMagatsuhiSkillList

Lists the Magatsuhi skills for several demons that a kind takes part in.

```lua
smtvv.party_data.GetMultiMagatsuhiSkillList(InDevilId: integer) -> boolean, OutSkillList: list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `InDevilId` | integer | the kind of demon, by its number |

**Gives** whether there are any, and their numbers

In the game: `GetMultiMagatsuhiSkillList(31)` gave `false, {}` on the map and in a battle

**Called by** no Blueprint of the game.

*Seen in the running game.*

### GetMultiMagatsuhiSkillUsageNkmIndexArray

Lists the party's demons that take part in a Magatsuhi skill for several.

```lua
smtvv.party_data.GetMultiMagatsuhiSkillUsageNkmIndexArray(SkillId: integer) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `SkillId` | integer | the skill's number |

**Gives** list of integer

In the game: `GetMultiMagatsuhiSkillUsageNkmIndexArray(52)` gave `{}` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetNkmAbility

Gives a demon's final stats with its highest HP and MP.

```lua
smtvv.party_data.GetNkmAbility(Data: NkmData, IsNahobino: boolean) -> AbilData
```

| Takes | Type | |
| --- | --- | --- |
| `Data` | [NkmData](structs.md#nkmdata) | from `GetNkmData` |
| `IsNahobino` | boolean | false for a demon |

**Gives** [AbilData](structs.md#abildata)

In the game: `GetNkmAbility({m_AutoSkill = {{m_LearnType = "E_LEARN_SKILL_DEFAULT", …)` gave `{m_Agi = 37, m_HPMax = 266, m_Luc = 25, m_MPMax = 224, m_Mgi = 37, m_Str = 46, m_Vit = 30}` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BPL_CampParty`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetNkmAbilityDataByAbilityName

Tells one of a demon's final stats, or its highest HP or MP.

```lua
smtvv.party_data.GetNkmAbilityDataByAbilityName(InNkmIndex: integer, InType: E_ABILITYNAME_TYPE) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InNkmIndex` | integer | the demon's place in the party's data, 0 to 29 |
| `InType` | [E_ABILITYNAME_TYPE](enums.md#e_abilityname_type) |  |

**Gives** integer

In the game: `GetNkmAbilityDataByAbilityName(17, "E_ABILITYNAME_MAXHP")` gave `266` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetNkmAddGetSkill

Tells the skill a demon learns by itself at a level, or 0.

```lua
smtvv.party_data.GetNkmAddGetSkill(NkmIndex: integer, nkmLevel: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |
| `nkmLevel` | integer |  |

**Gives** integer

In the game: `GetNkmAddGetSkill(17, 50)` gave `0` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetNkmAllSkillList

Lists a demon's skills, automatic ones at the end.

```lua
smtvv.party_data.GetNkmAllSkillList(Data: NkmData, IsNahobino: boolean) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `Data` | [NkmData](structs.md#nkmdata) | from `GetNkmData` |
| `IsNahobino` | boolean | false for a demon |

**Gives** list of integer

In the game: `GetNkmAllSkillList({m_AutoSkill = {{m_LearnType = "E_LEARN_SKILL_DEFAULT", …)` gave `{328, 304, 305, 119, 25, 84, 35, 405}` on the map and in a battle

**Called by** no Blueprint of the game.

*Seen in the running game.*

### GetNkmAutoSkillList

Lists a demon's automatic skills; 0 is an empty slot.

```lua
smtvv.party_data.GetNkmAutoSkillList(Data: NkmData, IsNahobino: boolean) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `Data` | [NkmData](structs.md#nkmdata) | from `GetNkmData` |
| `IsNahobino` | boolean | false for a demon |

**Gives** list of integer

In the game: `GetNkmAutoSkillList({m_AutoSkill = {{m_LearnType = "E_LEARN_SKILL_DEFAULT", …)` gave `{405, 0, 0, 0, 0, 0, 0, 0}` on the map and in a battle

**Called by** no Blueprint of the game.

*Seen in the running game.*

### GetNkmAutoSkillSlot

Tells how many slots a demon has for automatic skills.

```lua
smtvv.party_data.GetNkmAutoSkillSlot(NkmIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |

**Gives** integer

In the game: `GetNkmAutoSkillSlot(17)` gave `1` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetNkmBattleUnitList

Lists the three battle places: an `NkmIndex` each, or 255 for an empty one.

```lua
smtvv.party_data.GetNkmBattleUnitList() -> list of integer
```

**Gives** list of integer

In the game: `GetNkmBattleUnitList()` gave `{255, 255, 255}` on the map and in a battle

**Called by** 17 functions of the game's Blueprints, among them `PlayerPlaceInField`, `BP_DebugResultSpawner`, `BPL_PlayerTrace`, `NkmPlaceInFieldActor`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetNkmBattleUnitNum

Counts the demons in the battle party.

```lua
smtvv.party_data.GetNkmBattleUnitNum() -> integer
```

**Gives** integer

In the game: `GetNkmBattleUnitNum()` gave `0` on the map and in a battle

**Called by** 7 functions of the game's Blueprints, in `EM_M061_TutorialMagatsuka`, `WB_CallDebugBattle`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetNkmBtlEntryCnt

Tells the count of battles a demon fought in, 0 to 100, which its loyalty comes from.

```lua
smtvv.party_data.GetNkmBtlEntryCnt(NkmIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |

**Gives** integer

In the game: `GetNkmBtlEntryCnt(17)` gave `75` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetNkmData

Gives everything about a demon: its kind (`m_Id`), level, HP, stats, skills, resistances, potentials.

```lua
smtvv.party_data.GetNkmData(NkmIndex: integer) -> NkmData
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |

**Gives** [NkmData](structs.md#nkmdata)

> [!WARNING]
> It is a copy. Changing it changes nothing; use the `Set` functions.

```lua
local data = smtvv.party_data.GetNkmData(demon); infinifusion.log(data.m_Id, data.m_Level)
```

In the game: `GetNkmData(17)` gave `{m_AutoSkill = {{m_LearnType = "E_LEARN_SKILL_DEFAULT", m_SkillId = 0}, …` on the map and in a battle

**Called by** 33 functions of the game's Blueprints, among them `PlayerPlaceInField`, `BtlAI_e199`, `BPL_CampParty`, `BPL_Garden`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetNkmDefenceAishou

Lists a demon's 28 resistances in the order of `E_ATTRIBUTE_TYPE`: 100 is normal, 125 weak, 50 resists, 0 blocks, 999 repels, 1000 drains.

```lua
smtvv.party_data.GetNkmDefenceAishou(Data: NkmData, IsNahobino: boolean) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `Data` | [NkmData](structs.md#nkmdata) | from `GetNkmData` |
| `IsNahobino` | boolean | false for a demon |

**Gives** list of integer

In the game: `GetNkmDefenceAishou({m_AutoSkill = {{m_LearnType = "E_LEARN_SKILL_DEFAULT", …)` gave `{100, 125, 0, 0, 100, 50, 50, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, …` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetNkmdUpLevel

Tells how many levels a demon's experience is enough for right now.

```lua
smtvv.party_data.GetNkmdUpLevel(NkmIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |

**Gives** integer

In the game: `GetNkmdUpLevel(17)` gave `0` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetNkmEntryListArray

Lists the stock in its order: 30 numbers, each an `NkmIndex` or 255 for an empty place.

```lua
smtvv.party_data.GetNkmEntryListArray() -> list of integer
```

**Gives** list of integer

```lua
for _, demon in ipairs(smtvv.party_data.GetNkmEntryListArray()) do if demon ~= 255 then infinifusion.log(smtvv.party_data.GetNkmLevel(demon)) end end
```

In the game: `GetNkmEntryListArray()` gave `{17, 9, 5, 4, 2, 21, 20, 0, 22, 6, 1, 3, 13, 8, 16, 18, 14, 15, 7, 23, 11, 12, 10, 255, 255, 255, 255, 255, …` on the map and in a battle

**Called by** 12 functions of the game's Blueprints, among them `BP_MapDebug_Garden_SetParty`, `BP_DebugParty_SkillLearning`, `BP_GardenTalk`, `BP_Gimic_Chest_Piece`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetNkmFriendshipLv

Tells a demon's loyalty.

```lua
smtvv.party_data.GetNkmFriendshipLv(NkmIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |

**Gives** integer

In the game: `GetNkmFriendshipLv(17)` gave `100` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetNkmHP

Tells a demon's HP.

```lua
smtvv.party_data.GetNkmHP(NkmIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |

**Gives** integer

> [!WARNING]
> During a battle this is the HP from before it; `smtvv.unit.get` gives the fight's own.

In the game: `GetNkmHP(17)` gave `266` on the map and in a battle

**Called by** 3 functions of the game's Blueprints, in `BP_DebugParty_PartyData`, `BP_MapAutoHeal`, `BP_MapTaoHeal`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetNkmIndexByAttrType

Finds the first demon in the party with two traits.

```lua
smtvv.party_data.GetNkmIndexByAttrType(Attr1: integer, Attr2: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `Attr1` | integer | 1 neutral, 2 light, 3 dark (read off the demons of each race) |
| `Attr2` | integer | 1 neutral, 4 law, 5 chaos (read off the demons of each race) |

**Gives** its `NkmIndex`, or -1 when nobody has them

In the game: `GetNkmIndexByAttrType(1, 1)` gave `11` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetNkmIndexByAttrTypeArray

Lists the party's demons with two traits.

```lua
smtvv.party_data.GetNkmIndexByAttrTypeArray(Attr1: integer, Attr2: integer) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `Attr1` | integer | 1 neutral, 2 light, 3 dark (read off the demons of each race) |
| `Attr2` | integer | 1 neutral, 4 law, 5 chaos (read off the demons of each race) |

**Gives** list of integer

In the game: `GetNkmIndexByAttrTypeArray(1, 1)` gave `{11}` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetNkmIndexByDevilID

Finds the demon of a kind in the party.

```lua
smtvv.party_data.GetNkmIndexByDevilID(DevilID: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |

**Gives** its `NkmIndex`, or -1 when the party has none

```lua
local demon = smtvv.party_data.GetNkmIndexByDevilID(31)
```

In the game: `GetNkmIndexByDevilID(31)` gave `17` on the map and in a battle

**Called by** 15 functions of the game's Blueprints, among them `BattleMain`, `BP_TalkCtrl`, `BtlAI_e199`, `BPL_Camp`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetNkmIndexByEntryList

Tells which demon is at a place of the stock's order.

```lua
smtvv.party_data.GetNkmIndexByEntryList(entryIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `entryIndex` | integer | the place in the order, from 0 |

**Gives** its `NkmIndex`, or 255 when the place is empty

In the game: `GetNkmIndexByEntryList(1)` gave `9` on the map and in a battle

**Called by** 18 functions of the game's Blueprints, among them `BPL_CampParty`, `BPL_Garden`, `BP_MapDebug_Garden_SetParty`, `BPL_PartyDebug`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetNkmLevel

Tells a demon's level.

```lua
smtvv.party_data.GetNkmLevel(NkmIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |

**Gives** integer

In the game: `GetNkmLevel(17)` gave `48` on the map and in a battle

**Called by** 4 functions of the game's Blueprints, in `BP_GardenTalk`, `WB_CallDebugBattle`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetNkmMP

Tells a demon's MP.

```lua
smtvv.party_data.GetNkmMP(NkmIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |

**Gives** integer

In the game: `GetNkmMP(17)` gave `224` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_DebugParty_PartyData`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetNkmNextExp

Tells how much experience a demon needs from its level to the next.

```lua
smtvv.party_data.GetNkmNextExp(NkmIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |

**Gives** integer

In the game: `GetNkmNextExp(17)` gave `941450` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetNkmNextExp_Level

Tells how much experience a demon needs from a level to the next. [What a level costs](rules/level-up.md#what-a-level-costs).

```lua
smtvv.party_data.GetNkmNextExp_Level(NkmIndex: integer, Level: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |
| `Level` | integer | the level |

**Gives** integer

In the game: `GetNkmNextExp_Level(17, 50)` gave `1061460` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BPL_Camp`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetNkmSkillCost_NkmIndex

Tells the MP a skill costs a demon, with its potentials.

```lua
smtvv.party_data.GetNkmSkillCost_NkmIndex(NkmIndex: integer, SkillId: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |
| `SkillId` | integer | the skill's number |

**Gives** integer

In the game: `GetNkmSkillCost_NkmIndex(17, 52)` gave `50` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetNkmSkillList

Lists a demon's eight skill slots; 0 is an empty one.

```lua
smtvv.party_data.GetNkmSkillList(Data: NkmData, IsNahobino: boolean) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `Data` | [NkmData](structs.md#nkmdata) | from `GetNkmData` |
| `IsNahobino` | boolean | false for a demon |

**Gives** list of integer

```lua
local data = smtvv.party_data.GetNkmData(demon); local skills = smtvv.party_data.GetNkmSkillList(data, false)
```

In the game: `GetNkmSkillList({m_AutoSkill = {{m_LearnType = "E_LEARN_SKILL_DEFAULT", …)` gave `{328, 304, 305, 119, 25, 84, 35, 0}` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetNkmSkillSlot

Tells how many skill slots a demon has by itself.

```lua
smtvv.party_data.GetNkmSkillSlot(NkmIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |

**Gives** integer

In the game: `GetNkmSkillSlot(17)` gave `4` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetNkmSkillSlotNum

Tells how many skill slots the Miracles give demons: 4 to 8 (Miracles 51 to 54).

```lua
smtvv.party_data.GetNkmSkillSlotNum() -> integer
```

**Gives** integer

In the game: `GetNkmSkillSlotNum()` gave `8` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetNkmSkillTekisei

Lists a demon's twelve potentials in the order of `E_SKILL_TEKISEI_CATEGORY`.

```lua
smtvv.party_data.GetNkmSkillTekisei(Data: NkmData, IsNahobino: boolean) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `Data` | [NkmData](structs.md#nkmdata) | from `GetNkmData` |
| `IsNahobino` | boolean | false for a demon |

**Gives** list of integer

In the game: `GetNkmSkillTekisei({m_AutoSkill = {{m_LearnType = "E_LEARN_SKILL_DEFAULT", …)` gave `{5, -4, 3, 3, 0, 0, 0, 0, 1, 2, 0, 0}` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetNkmSkillValidNum

Answers 1 whatever the demon knows.

```lua
smtvv.party_data.GetNkmSkillValidNum(NkmIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |

**Gives** integer

> [!WARNING]
> It counts and then forgets the count; count `GetNkmSkillList` yourself.

In the game: `GetNkmSkillValidNum(17)` gave `1` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetNkmUniqueSkillId

Tells a demon's innate skill.

```lua
smtvv.party_data.GetNkmUniqueSkillId(InNkmIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InNkmIndex` | integer | the demon's place in the party's data, 0 to 29 |

**Gives** integer

In the game: `GetNkmUniqueSkillId(17)` gave `691` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetPartnerBattleUnitList

Lists the partners who are in the battle.

```lua
smtvv.party_data.GetPartnerBattleUnitList() -> list of E_PARTNER_ID
```

**Gives** list of [E_PARTNER_ID](enums.md#e_partner_id)

In the game: `GetPartnerBattleUnitList()` gave `{}` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetPartnerData

Gives everything about a partner, a person who fights beside the party.

```lua
smtvv.party_data.GetPartnerData(partnerID: E_PARTNER_ID) -> PartnerData
```

| Takes | Type | |
| --- | --- | --- |
| `partnerID` | [E_PARTNER_ID](enums.md#e_partner_id) |  |

**Gives** [PartnerData](structs.md#partnerdata)

In the game: `GetPartnerData("E_PARTNER_ID_LAW")` gave `{m_BaseData = {m_AutoSkill = {{m_LearnType = "E_LEARN_SKILL_DEFAULT", m_SkillId = 0}, …` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetPartyMakka

Tells how much Macca the party has.

```lua
smtvv.party_data.GetPartyMakka() -> integer
```

**Gives** integer

```lua
infinifusion.log(smtvv.party_data.GetPartyMakka())
```

In the game: `GetPartyMakka()` gave `99171147` on the map and in a battle

**Called by** 22 functions of the game's Blueprints, among them `BPL_CampDebugMenu`, `BP_CampDebug_MakkaMax`, `BP_CampDebug_MakkaZero`, `MM_M063_EM0070`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetPartyMakkaMax

Tells the most Macca the party can have: 99,999,999.

```lua
smtvv.party_data.GetPartyMakkaMax() -> integer
```

**Gives** integer

In the game: `GetPartyMakkaMax()` gave `99999999` on the map and in a battle

**Called by** 6 functions of the game's Blueprints, in `BPL_CampDebugMenu`, `BP_CampDebug_MakkaMax`, `BP_CampDebug_MakkaZero`, `BP_CampDebug_SetMakka`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetPartySkillSource

Tells how much skill source the party has, a currency this version of the game does not show.

```lua
smtvv.party_data.GetPartySkillSource() -> integer
```

**Gives** integer

In the game: `GetPartySkillSource()` gave `0` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetPlayerAbilityDataByAbilityName

Tells one of the Nahobino's final stats, or their highest HP or MP.

```lua
smtvv.party_data.GetPlayerAbilityDataByAbilityName(InType: E_ABILITYNAME_TYPE) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InType` | [E_ABILITYNAME_TYPE](enums.md#e_abilityname_type) |  |

**Gives** integer

In the game: `GetPlayerAbilityDataByAbilityName("E_ABILITYNAME_MAXHP")` gave `999` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetPlayerAddGetSkill

Tells the skill a player form learns by itself at a level, or 0.

```lua
smtvv.party_data.GetPlayerAddGetSkill(playerType: E_PLAYER_TYPE, playerLevel: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `playerType` | [E_PLAYER_TYPE](enums.md#e_player_type) | the Nahobino, the human or Aogami |
| `playerLevel` | integer |  |

**Gives** integer

In the game: `GetPlayerAddGetSkill("E_PLAYER_BOY", 50)` gave `0` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetPlayerAddGetSkillArray

Lists the skills a player form learns by itself at a level.

```lua
smtvv.party_data.GetPlayerAddGetSkillArray(playerType: E_PLAYER_TYPE, Level: integer) -> list of AddGetSkill
```

| Takes | Type | |
| --- | --- | --- |
| `playerType` | [E_PLAYER_TYPE](enums.md#e_player_type) | the Nahobino, the human or Aogami |
| `Level` | integer | the level |

**Gives** list of [AddGetSkill](structs.md#addgetskill)

In the game: `GetPlayerAddGetSkillArray("E_PLAYER_BOY", 50)` gave `{}` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BPL_Camp`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetPlayerAutoSkillSlot

Tells how many slots a player form has for automatic skills, at least 1.

```lua
smtvv.party_data.GetPlayerAutoSkillSlot(playerType: E_PLAYER_TYPE) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `playerType` | [E_PLAYER_TYPE](enums.md#e_player_type) | the Nahobino, the human or Aogami |

**Gives** integer

In the game: `GetPlayerAutoSkillSlot("E_PLAYER_BOY")` gave `1` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetPlayerBuildSkillTekiseiMax

Tells how much more a player form can gain in a potential.

```lua
smtvv.party_data.GetPlayerBuildSkillTekiseiMax(InType: integer, playerType: E_PLAYER_TYPE, Type: E_SKILL_TEKISEI_CATEGORY) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InType` | integer | 1 for the limit itself, 0 for what is left up to it |
| `playerType` | [E_PLAYER_TYPE](enums.md#e_player_type) | the Nahobino, the human or Aogami |
| `Type` | [E_SKILL_TEKISEI_CATEGORY](enums.md#e_skill_tekisei_category) |  |

**Gives** integer

In the game: `GetPlayerBuildSkillTekiseiMax(1, "E_PLAYER_BOY", "E_SKILL_TEKISEI_CATEGORY_PHISICS")` gave `9` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetPlayerData

Gives everything about a player form: level, HP, stats, skills, resistances, potentials, names.

```lua
smtvv.party_data.GetPlayerData(playerType: E_PLAYER_TYPE) -> CharData
```

| Takes | Type | |
| --- | --- | --- |
| `playerType` | [E_PLAYER_TYPE](enums.md#e_player_type) | the Nahobino, the human or Aogami |

**Gives** [CharData](structs.md#chardata)

> [!WARNING]
> It is a copy. Changing it changes nothing; use the `Set` functions.

```lua
local hero = smtvv.party_data.GetPlayerData("E_PLAYER_NAHOBINO"); infinifusion.log(hero.m_Level)
```

In the game: `GetPlayerData("E_PLAYER_BOY")` gave `{m_AutoSkill = {{m_LearnType = "E_LEARN_SKILL_DEFAULT", m_SkillId = 0}, …` on the map and in a battle

**Called by** 18 functions of the game's Blueprints, among them `BtlAI_e199`, `BPL_CampParty`, `PlayerBase`, `BPL_PartyDebug`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetPlayerDevilBuildSkillTekiseiMax

Tells how much more a demon can gain in a potential.

```lua
smtvv.party_data.GetPlayerDevilBuildSkillTekiseiMax(InNkmIndex: integer, InType: integer, Type: E_SKILL_TEKISEI_CATEGORY) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InNkmIndex` | integer | the demon's place in the party's data, 0 to 29 |
| `InType` | integer | 1 for the limit itself, 0 for what is left up to it |
| `Type` | [E_SKILL_TEKISEI_CATEGORY](enums.md#e_skill_tekisei_category) |  |

**Gives** integer

In the game: `GetPlayerDevilBuildSkillTekiseiMax(17, 1, "E_SKILL_TEKISEI_CATEGORY_PHISICS")` gave `9` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetPlayerDevilIndexAfterBattle

Tells which demon is at one of the three battle places.

```lua
smtvv.party_data.GetPlayerDevilIndexAfterBattle(args32Index: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `args32Index` | integer | the battle place, 0 to 2 |

**Gives** its `NkmIndex`, or 255 when the place is empty

In the game: `GetPlayerDevilIndexAfterBattle(1)` gave `255` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetPlayerDevilSkillTekisei

Tells a skill potential of a demon.

```lua
smtvv.party_data.GetPlayerDevilSkillTekisei(nakamaIndex: integer, Type: E_SKILL_TEKISEI_CATEGORY, InKind: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `nakamaIndex` | integer | the demon's place in the party's data, 0 to 29 |
| `Type` | [E_SKILL_TEKISEI_CATEGORY](enums.md#e_skill_tekisei_category) |  |
| `InKind` | integer | 1 for the whole potential, 0 for the gained part |

**Gives** integer

In the game: `GetPlayerDevilSkillTekisei(17, "E_SKILL_TEKISEI_CATEGORY_PHISICS", 1)` gave `5` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetPlayerHP

Tells a player form's HP.

```lua
smtvv.party_data.GetPlayerHP(playerType: E_PLAYER_TYPE) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `playerType` | [E_PLAYER_TYPE](enums.md#e_player_type) | the Nahobino, the human or Aogami |

**Gives** integer

> [!WARNING]
> During a battle this is the HP from before it; `smtvv.unit.get` gives the fight's own.

In the game: `GetPlayerHP("E_PLAYER_BOY")` gave `45` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `BP_MapAutoHeal`, `BP_MapTaoHeal`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetPlayerLevel

Tells a player form's level.

```lua
smtvv.party_data.GetPlayerLevel(playerType: E_PLAYER_TYPE) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `playerType` | [E_PLAYER_TYPE](enums.md#e_player_type) | the Nahobino, the human or Aogami |

**Gives** integer

In the game: `GetPlayerLevel("E_PLAYER_BOY")` gave `150` on the map and in a battle

**Called by** 11 functions of the game's Blueprints, among them `BP_EventScript`, `MM_M016_EM1530`, `MM_M060_EM1460`, `MM_M061_EM2601`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetPlayerMAGGauge

Tells the MAG gauge's value.

```lua
smtvv.party_data.GetPlayerMAGGauge() -> integer
```

**Gives** integer

In the game: `GetPlayerMAGGauge()` gave `0` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetPlayerMAGGaugeMax

Tells the MAG gauge's highest value, 100 for each bar.

```lua
smtvv.party_data.GetPlayerMAGGaugeMax() -> integer
```

**Gives** integer

In the game: `GetPlayerMAGGaugeMax()` gave `200` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetPlayerMAGGaugeStockNum

Tells how many full bars the MAG gauge holds.

```lua
smtvv.party_data.GetPlayerMAGGaugeStockNum() -> integer
```

**Gives** integer

In the game: `GetPlayerMAGGaugeStockNum()` gave `2` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetPlayerMP

Tells a player form's MP.

```lua
smtvv.party_data.GetPlayerMP(playerType: E_PLAYER_TYPE) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `playerType` | [E_PLAYER_TYPE](enums.md#e_player_type) | the Nahobino, the human or Aogami |

**Gives** integer

In the game: `GetPlayerMP("E_PLAYER_BOY")` gave `2` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetPlayerNextExp

Tells how much experience a player form needs from its level to the next; 0 at the highest.

```lua
smtvv.party_data.GetPlayerNextExp(playerType: E_PLAYER_TYPE) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `playerType` | [E_PLAYER_TYPE](enums.md#e_player_type) | the Nahobino, the human or Aogami |

**Gives** integer

In the game: `GetPlayerNextExp("E_PLAYER_BOY")` gave `0` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetPlayerNextExp_Level

Tells how much experience the Nahobino needs from a level to the next. [What a level costs](rules/level-up.md#what-a-level-costs).

```lua
smtvv.party_data.GetPlayerNextExp_Level(Level: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `Level` | integer | the level |

**Gives** integer

In the game: `GetPlayerNextExp_Level(50)` gave `106146` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BPL_Camp`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetPlayerPanelPositionInBattle

Tells the place of the Nahobino's panel among the four in a battle.

```lua
smtvv.party_data.GetPlayerPanelPositionInBattle() -> integer
```

**Gives** integer

In the game: `GetPlayerPanelPositionInBattle()` gave `0` on the map and in a battle

**Called by** 20 functions of the game's Blueprints, among them `BPL_CampParty`, `UIStatusCtrlDataObjBtl`, `BP_BattleCharaPanelCtrl`, `BP_CampCharaPanelCtrl`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetPlayerSkillCost

Tells the MP a skill costs a player form, with its potentials.

```lua
smtvv.party_data.GetPlayerSkillCost(playerType: E_PLAYER_TYPE, SkillId: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `playerType` | [E_PLAYER_TYPE](enums.md#e_player_type) | the Nahobino, the human or Aogami |
| `SkillId` | integer | the skill's number |

**Gives** integer

In the game: `GetPlayerSkillCost("E_PLAYER_BOY", 52)` gave `50` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetPlayerSkillSlot

Tells how many skill slots a player form's data has, at least 4.

```lua
smtvv.party_data.GetPlayerSkillSlot(playerType: E_PLAYER_TYPE) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `playerType` | [E_PLAYER_TYPE](enums.md#e_player_type) | the Nahobino, the human or Aogami |

**Gives** integer

In the game: `GetPlayerSkillSlot("E_PLAYER_BOY")` gave `4` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetPlayerSkillSlotNum

Tells how many skill slots the Miracles give the Nahobino: 4 to 8 (Miracles 61 to 64).

```lua
smtvv.party_data.GetPlayerSkillSlotNum() -> integer
```

**Gives** integer

In the game: `GetPlayerSkillSlotNum()` gave `8` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetPlayerSkillTekisei

Tells a skill potential of the Nahobino.

```lua
smtvv.party_data.GetPlayerSkillTekisei(Type: E_SKILL_TEKISEI_CATEGORY, InKind: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `Type` | [E_SKILL_TEKISEI_CATEGORY](enums.md#e_skill_tekisei_category) |  |
| `InKind` | integer | 1 for the whole potential, 0 for the gained part |

**Gives** integer

In the game: `GetPlayerSkillTekisei("E_SKILL_TEKISEI_CATEGORY_PHISICS", 1)` gave `0` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_DebugParty_PartyData`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetPlayerSkillValidNum

Counts the skills a player form knows.

```lua
smtvv.party_data.GetPlayerSkillValidNum(playerType: E_PLAYER_TYPE) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `playerType` | [E_PLAYER_TYPE](enums.md#e_player_type) | the Nahobino, the human or Aogami |

**Gives** integer

In the game: `GetPlayerSkillValidNum("E_PLAYER_BOY")` gave `0` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetPlayerUnionLevel

Tells the Nahobino's union level.

```lua
smtvv.party_data.GetPlayerUnionLevel() -> integer
```

**Gives** integer

In the game: `GetPlayerUnionLevel()` gave `0` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetPlayerUniqueSkillId

Tells the Nahobino's innate skill.

```lua
smtvv.party_data.GetPlayerUniqueSkillId() -> integer
```

**Gives** integer

In the game: `GetPlayerUniqueSkillId()` gave `531` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetPlayerUpLevel

Tells how many levels a player form's experience is enough for right now.

```lua
smtvv.party_data.GetPlayerUpLevel(Type: E_PLAYER_TYPE) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `Type` | [E_PLAYER_TYPE](enums.md#e_player_type) |  |

**Gives** integer

In the game: `GetPlayerUpLevel("E_PLAYER_BOY")` gave `0` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetPriorityOfDefenceAishou

Turns a kind's resistance to an element into a number to sort by: blocking, draining and repelling come first.

```lua
smtvv.party_data.GetPriorityOfDefenceAishou(InDevilId: integer, InType: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InDevilId` | integer | the kind of demon, by its number |
| `InType` | integer | the element, as the number of `E_ATTRIBUTE_TYPE` |

**Gives** integer

In the game: `GetPriorityOfDefenceAishou(31, 1)` gave `875` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetReassignablePlayerParamPoint

Tells how many stat points the Nahobino would get back.

```lua
smtvv.party_data.GetReassignablePlayerParamPoint() -> integer
```

**Gives** integer

In the game: `GetReassignablePlayerParamPoint()` gave `297` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_CampResult`.

**See** [`ResetPlayerGrowUp_Param`](#resetplayergrowup_param)

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetScenarioDevilSkillSlotNum

Tells how many skill slots Tao and Yoko have: 8.

```lua
smtvv.party_data.GetScenarioDevilSkillSlotNum() -> integer
```

**Gives** integer

In the game: `GetScenarioDevilSkillSlotNum()` gave `8` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetShiseijoWinCount

Tells how many battles Tao or Yoko won with the party.

```lua
smtvv.party_data.GetShiseijoWinCount(shiseijo: E_SHISEIJO) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `shiseijo` | [E_SHISEIJO](enums.md#e_shiseijo) |  |

**Gives** integer

In the game: `GetShiseijoWinCount("E_TAO")` gave `0` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `BP_DebugEventDrawAlignmentInfo`, `LV_E3330`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetShiseijyoNum

Counts Tao and Yoko in the party.

```lua
smtvv.party_data.GetShiseijyoNum() -> integer
```

**Gives** integer

In the game: `GetShiseijyoNum()` gave `0` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetSkillTekiseiLimitByCategory

Tells how far a potential goes: 9, or 5 for support and healing.

```lua
smtvv.party_data.GetSkillTekiseiLimitByCategory(InCategory: E_SKILL_TEKISEI_CATEGORY, InLimitType: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InCategory` | [E_SKILL_TEKISEI_CATEGORY](enums.md#e_skill_tekisei_category) |  |
| `InLimitType` | integer | 1 for the highest, 0 for the lowest (-9 or -5) |

**Gives** integer

In the game: `GetSkillTekiseiLimitByCategory("E_SKILL_TEKISEI_CATEGORY_PHISICS", 1)` gave `9` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `WB_CharaStatus`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetSkillTekiseiParameter

Tells how strong a skill gets through a potential, in percent.

```lua
smtvv.party_data.GetSkillTekiseiParameter(SkillTekisei: list of integer, SkillId: integer, eCategory: E_SKILL_TEKISEI_CATEGORY, eEftType: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `SkillTekisei` | list of integer | all twelve potentials, as `GetNkmSkillTekisei` gives them; with fewer it answers 100 |
| `SkillId` | integer | the skill's number |
| `eCategory` | [E_SKILL_TEKISEI_CATEGORY](enums.md#e_skill_tekisei_category) |  |
| `eEftType` | integer | which of the potential's effects is asked for (strength, cost, …) |

**Gives** integer

In the game: `GetSkillTekiseiParameter({1, 2}, 52, "E_SKILL_TEKISEI_CATEGORY_PHISICS", 1)` gave `100` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### getSotrWindowIndex

Tells which order is chosen in a sort window.

```lua
smtvv.party_data.getSotrWindowIndex(Type: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `Type` | integer | which sort window |

**Gives** integer

In the game: `getSotrWindowIndex(1)` gave `0` on the map and in a battle

**Called by** 4 functions of the game's Blueprints, in `BP_SortWindowCtrl2`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### getSotrWindowOrder

Tells whether a sort window orders upwards or downwards.

```lua
smtvv.party_data.getSotrWindowOrder(sortType: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `sortType` | integer | which sort window |

**Gives** integer

In the game: `getSotrWindowOrder(1)` gave `1` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `BP_SortWindowCtrl2`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetStockMax

Tells how many demons fit into the stock now. The Miracles of the Divine Garrison raise it.

```lua
smtvv.party_data.GetStockMax() -> integer
```

**Gives** integer

In the game: `GetStockMax()` gave `24` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `BP_MapDebug_Garden_SetParty`, `BPL_PartyDebug`.

*Read in its code. Seen in the running game.*

### GetStockMaxEnum

Tells how many demons there is room for at most: 30.

```lua
smtvv.party_data.GetStockMaxEnum() -> integer
```

**Gives** integer

In the game: `GetStockMaxEnum()` gave `30` on the map and in a battle

**Called by** 4 functions of the game's Blueprints, in `BPL_Garden`, `BP_MapDebug_Garden_SetParty`, `BPL_PartyDebug`.

*Read in its code. Seen in the running game.*

### GetStockNkmIndex

Tells which demon is at a place of the stock's order.

```lua
smtvv.party_data.GetStockNkmIndex(InIndex: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place in the order, from 0 |

**Gives** its `NkmIndex`, or 255 when the place is empty

In the game: `GetStockNkmIndex(1)` gave `9` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetUniquSkillInfoReductionRelicCollectionTime

Tells how many fighting demons have the innate skill that shortens the wait for relics, and how much it shortens it.

```lua
smtvv.party_data.GetUniquSkillInfoReductionRelicCollectionTime() -> OutCharaNum: integer, OutSkillValue: integer
```

**Gives** `OutCharaNum` (integer), `OutSkillValue` (integer)

In the game: `GetUniquSkillInfoReductionRelicCollectionTime()` gave `0, 0` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetUpliftingGauge

Tells how full the Magatsuhi gauge is.

```lua
smtvv.party_data.GetUpliftingGauge() -> integer
```

**Gives** integer

In the game: `GetUpliftingGauge()` gave `100` on the map and in a battle

**Called by** 7 functions of the game's Blueprints, among them `BP_DebugParty_MagatsuhiGauge`, `MapCommonCtrl`, `BP_EstomaCtrl`, `BP_Gimic_Chest_Piece`.

**See** [`AddUpliftingGauge`](#addupliftinggauge)

*From the game's own Blueprints that use it. Seen in the running game.*

### IncShiseijoWinCount

Adds one to the battles Tao or Yoko won with the party, up to 999.

```lua
smtvv.party_data.IncShiseijoWinCount(shiseijo: E_SHISEIJO)
```

| Takes | Type | |
| --- | --- | --- |
| `shiseijo` | [E_SHISEIJO](enums.md#e_shiseijo) |  |

**Called by** no Blueprint of the game.

*Read in its code.*

### IsAogamiExist

Tells whether Aogami is there: the flag `sflag0003_no_exist_aogami` is not set.

```lua
smtvv.party_data.IsAogamiExist() -> boolean
```

**Gives** boolean

In the game: `IsAogamiExist()` gave `true` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### IsBonusDevil

Tells whether a demon is one of the bonus demons, which have all eight skill slots.

```lua
smtvv.party_data.IsBonusDevil(NkmIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |

**Gives** boolean

In the game: `IsBonusDevil(17)` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### IsBoyExist

Tells whether the human is there: the flag `sflag0002_no_exist_boy` is not set.

```lua
smtvv.party_data.IsBoyExist() -> boolean
```

**Gives** boolean

In the game: `IsBoyExist()` gave `true` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### IsDouble

Tells whether the player is the human with Aogami beside them, still two people.

```lua
smtvv.party_data.IsDouble() -> boolean
```

**Gives** boolean

In the game: `IsDouble()` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### IsEnableMultiMagatsuhiSkillByDevilIdList

Tells whether a list of kinds has everyone a Magatsuhi skill needs. True for a skill that needs nobody.

```lua
smtvv.party_data.IsEnableMultiMagatsuhiSkillByDevilIdList(SkillId: integer, devilIdList: list of integer, useDevilId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `SkillId` | integer | the skill's number |
| `devilIdList` | list of integer | the kinds that are there |
| `useDevilId` | integer | the kind that would use it |

**Gives** boolean

In the game: `IsEnableMultiMagatsuhiSkillByDevilIdList(52, {1, 2}, 31)` gave `true` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### IsEnableMultiMagatsuhiSkillByPartyData

Tells whether the demons that must be together for a Magatsuhi skill are fighting. True for a skill that needs nobody.

```lua
smtvv.party_data.IsEnableMultiMagatsuhiSkillByPartyData(SkillId: integer, useDevilId: integer, checkDead: boolean) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `SkillId` | integer | the skill's number |
| `useDevilId` | integer | the kind that would use it |
| `checkDead` | boolean | true also asks that they are alive |

**Gives** boolean

In the game: `IsEnableMultiMagatsuhiSkillByPartyData(52, 31, false)` gave `true` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### IsEntryNkm

Tells whether the party has a demon of a kind.

```lua
smtvv.party_data.IsEntryNkm(DevilID: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |

**Gives** boolean

```lua
if smtvv.party_data.IsEntryNkm(365) then infinifusion.log("Tao is here") end
```

In the game: `IsEntryNkm(31)` gave `true` on the map and in a battle

**Called by** 49 functions of the game's Blueprints, among them `MM_M016_E0885`, `MM_M016_E0885_Direct`, `MM_M060_E0763`, `MM_M060_E0764`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### IsExistShiseijoBackupData

Tells whether a copy of Tao or Yoko was kept.

```lua
smtvv.party_data.IsExistShiseijoBackupData(shiseijo: E_SHISEIJO) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `shiseijo` | [E_SHISEIJO](enums.md#e_shiseijo) |  |

**Gives** boolean

In the game: `IsExistShiseijoBackupData("E_TAO")` gave `true` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### IsGuest

Tells whether a demon in the party is a guest of the story, such as Yoko or Hayataro.

```lua
smtvv.party_data.IsGuest(NkmIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |

**Gives** boolean

In the game: `IsGuest(17)` gave `false` on the map and in a battle

**Called by** 9 functions of the game's Blueprints, among them `BP_CharaChanger_Battle2`, `BP_GardenTalk`, `BP_Garden_PlayerTalk`, `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### IsNahobino

Tells whether the player is the Nahobino now, and not the human or Aogami.

```lua
smtvv.party_data.IsNahobino() -> boolean
```

**Gives** boolean

In the game: `IsNahobino()` gave `true` on the map and in a battle

**Called by** no Blueprint of the game.

**See** [`GetMainHero`](#getmainhero), [`IsDouble`](#isdouble)

*Read in its code. Seen in the running game.*

### IsScenarioSkillSlotDevil

Tells whether a kind is Tao or Yoko, who have all eight skill slots.

```lua
smtvv.party_data.IsScenarioSkillSlotDevil(DevilID: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |

**Gives** boolean

In the game: `IsScenarioSkillSlotDevil(31)` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### IsScenarioSkillSlotNkm

Tells whether a demon in the party is Tao or Yoko, who have all eight skill slots.

```lua
smtvv.party_data.IsScenarioSkillSlotNkm(NkmIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |

**Gives** boolean

In the game: `IsScenarioSkillSlotNkm(17)` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### IsShiseijyoTao

Tells whether a kind is Tao Isonokami in her demon form (365).

```lua
smtvv.party_data.IsShiseijyoTao(InDevilId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InDevilId` | integer | the kind of demon, by its number |

**Gives** boolean

In the game: `IsShiseijyoTao(31)` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### IsShiseijyoTaoByNkmIndex

Tells whether a demon in the party is Tao Isonokami in her demon form (kind 365).

```lua
smtvv.party_data.IsShiseijyoTaoByNkmIndex(NkmIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |

**Gives** boolean

In the game: `IsShiseijyoTaoByNkmIndex(17)` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### IsShiseijyoYoko

Tells whether a kind is Yoko Hiromine in her demon form (366).

```lua
smtvv.party_data.IsShiseijyoYoko(InDevilId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InDevilId` | integer | the kind of demon, by its number |

**Gives** boolean

In the game: `IsShiseijyoYoko(31)` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### IsShiseijyoYokoByNkmIndex

Tells whether a demon in the party is Yoko Hiromine in her demon form (kind 366).

```lua
smtvv.party_data.IsShiseijyoYokoByNkmIndex(NkmIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |

**Gives** boolean

In the game: `IsShiseijyoYokoByNkmIndex(17)` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### IsValidNkmEntryList

Tells whether a place in the stock's order has a demon.

```lua
smtvv.party_data.IsValidNkmEntryList(entryIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `entryIndex` | integer | the place in the order, from 0 |

**Gives** boolean

In the game: `IsValidNkmEntryList(1)` gave `true` on the map and in a battle

**Called by** 3 functions of the game's Blueprints, in `BP_Gimic_Chest_Piece`, `MEC_MapRelic`.

*Read in its code. Seen in the running game.*

### LoadGuestParameter

Gives back the copy that was kept of a guest.

```lua
smtvv.party_data.LoadGuestParameter(DevilID: integer) -> boolean, outGuestData: NkmData
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |

**Gives** whether there is a copy, and the copy

**Called by** no Blueprint of the game.

*Read in its code.*

### MakeupPartnerData

Makes the data of the two partners. The game does it as it starts.

```lua
smtvv.party_data.MakeupPartnerData()
```

**Called by** 1 function of the game's Blueprints, in `ProjectGameMode`.

*From the game's own Blueprints that use it.*

### NkmAddBtlEntryCnt

Adds to the count of battles a demon fought in, which its loyalty comes from. At most 100.

```lua
smtvv.party_data.NkmAddBtlEntryCnt(NkmIndex: integer, Add: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |
| `Add` | integer |  |

**Called by** no Blueprint of the game.

*Read in its code.*

### NkmDataClearAll

Empties the whole party. The game's debug starts of a quest do this first.

```lua
smtvv.party_data.NkmDataClearAll()
```

> [!WARNING]
> Every demon is gone, and saving makes it last.

**Called by** 79 functions of the game's Blueprints, among them `BP_DebugGameSetUp_SQ001`, `BP_DebugGameSetUp_SQ002`, `BP_DebugGameSetUp_SQ003`, `BP_DebugGameSetUp_SQ004`.

*From the game's own Blueprints that use it.*

### NkmDataInit

Fills a place with a new demon of a kind: its level, stats and skills as the game has them.

```lua
smtvv.party_data.NkmDataInit(NkmIndex: integer, DevilID: integer, initType: E_NKM_INIT_TYPE, isOriginalSummon: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |
| `DevilID` | integer | the kind of demon, by its number |
| `initType` | [E_NKM_INIT_TYPE](enums.md#e_nkm_init_type) | `"E_NKM_INIT_TYPE_FIRST_INIT"` for a new demon, `"E_NKM_INIT_TYPE_NKM_BOOK"` for one from the Compendium, `"E_NKM_INIT_TYPE_CLEAR"` to empty the place |
| `isOriginalSummon` | boolean | false, as the game does it |

> [!WARNING]
> Whoever was in that place is gone.

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*Read in its code. From the game's own Blueprints that use it.*

### NkmDataSetGlobalFlag

Sets or clears one of a demon's marks. Mark 2 is "fights".

```lua
smtvv.party_data.NkmDataSetGlobalFlag(NkmIndex: integer, Value: integer, sw: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |
| `Value` | integer |  |
| `sw` | boolean |  |

**Called by** no Blueprint of the game.

*Read in its code.*

### NkmGetAbilityBlank

Tells how far a stat of a demon is from 999, with what its skills add.

```lua
smtvv.party_data.NkmGetAbilityBlank(NkmIndex: integer, Type: E_ABILITY_TYPE) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |
| `Type` | [E_ABILITY_TYPE](enums.md#e_ability_type) |  |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### NkmGetAbilityBlankNoApply

Tells how far a stat of a demon is from 999, counting only its own and what it gained.

```lua
smtvv.party_data.NkmGetAbilityBlankNoApply(NkmIndex: integer, Type: E_ABILITY_TYPE) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |
| `Type` | [E_ABILITY_TYPE](enums.md#e_ability_type) |  |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### NkmGrowUp

Raises a demon's level, with the stats of the new levels.

```lua
smtvv.party_data.NkmGrowUp(NkmIndex: integer, lvUp: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |
| `lvUp` | integer | how many levels |

> [!WARNING]
> It stops at 99, or at 150 once the party has the Miracle for it (`GetLevelMax`).

**Called by** no Blueprint of the game.

*Read in its code.*

### NkmIndexIsValid

Tells whether a number can be a demon's place: 0 to 29.

```lua
smtvv.party_data.NkmIndexIsValid(NkmIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |

**Gives** boolean

> [!WARNING]
> It says nothing about whether somebody is there.

In the game: `NkmIndexIsValid(17)` gave `true` on the map and in a battle

**Called by** 13 functions of the game's Blueprints, among them `BP_DebugParty_DeleteNkmNameChangeObj`, `BP_DebugParty_NkmPartyOut`, `BP_DebugResultSpawner`, `BP_ResultDebug_MinusOneNkmName`.

*Read in its code. Seen in the running game.*

### NkmIsBattleUnit

Tells whether a demon is in the battle party.

```lua
smtvv.party_data.NkmIsBattleUnit(NkmIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |

**Gives** boolean

In the game: `NkmIsBattleUnit(17)` gave `false` on the map and in a battle

**Called by** 8 functions of the game's Blueprints, among them `MM_M060_EM2351`, `MM_M060_EM2352`, `MM_M107_EM1825_Hit`, `MM_M060_EM2570`.

*From the game's own Blueprints that use it. Seen in the running game.*

### NkmIsHaveSkill

Tells whether a demon knows a skill.

```lua
smtvv.party_data.NkmIsHaveSkill(NkmIndex: integer, SkillId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |
| `SkillId` | integer | the skill's number |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BPL_Camp`.

*Read in its code.*

### NkmIsUseableSkill

Tells whether a demon may use a skill at all. Another kind's own skill is not for it.

```lua
smtvv.party_data.NkmIsUseableSkill(NkmIndex: integer, SkillId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |
| `SkillId` | integer | the skill's number |

**Gives** boolean

In the game: `NkmIsUseableSkill(17, 52)` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### NkmParamBuildUp

Raises one stat of a demon, as an Incense does.

```lua
smtvv.party_data.NkmParamBuildUp(NkmIndex: integer, Type: E_ABILITY_TYPE, Point: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |
| `Type` | [E_ABILITY_TYPE](enums.md#e_ability_type) |  |
| `Point` | integer | how much; the stat stops at 999 |

**Gives** whether there was room below 999

**Called by** no Blueprint of the game.

*Read in its code.*

### NkmSetBtlEntryCnt

Sets the count of battles a demon fought in, which its loyalty comes from. At most 100.

```lua
smtvv.party_data.NkmSetBtlEntryCnt(NkmIndex: integer, Val: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |
| `Val` | integer |  |

**Called by** no Blueprint of the game.

*Read in its code.*

### NkmSetFriendshipLv

It would set a demon's loyalty, but it does nothing in the retail game. Loyalty comes from the battles fought.

```lua
smtvv.party_data.NkmSetFriendshipLv(NkmIndex: integer, Level: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |
| `Level` | integer | the level |

**Called by** no Blueprint of the game.

**See** [`NkmSetBtlEntryCnt`](#nkmsetbtlentrycnt), [`GetNkmFriendshipLv`](#getnkmfriendshiplv)

*Read in its code.*

### NkmSkillGet

Teaches a demon a skill, in the first slot that is free.

```lua
smtvv.party_data.NkmSkillGet(NkmIndex: integer, SkillId: integer, learnType: E_LEARN_SKILL_TYPE) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |
| `SkillId` | integer | the skill's number |
| `learnType` | [E_LEARN_SKILL_TYPE](enums.md#e_learn_skill_type) |  |

**Gives** whether there was a free slot and the demon did not know it already

**Called by** no Blueprint of the game.

*Read in its code.*

### OffsetGuestLevel

Gives a guest's data back at the level it would have now: a guest who comes back has levelled with the Nahobino.

```lua
smtvv.party_data.OffsetGuestLevel(NkmIndex: integer) -> NkmData: NkmData
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |

**Gives** `NkmData` ([NkmData](structs.md#nkmdata))

**Called by** no Blueprint of the game.

*Read in its code.*

### PartnerDataSetGlobalFlag

Sets or clears one of a partner's marks.

```lua
smtvv.party_data.PartnerDataSetGlobalFlag(partnerID: E_PARTNER_ID, Value: integer, sw: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `partnerID` | [E_PARTNER_ID](enums.md#e_partner_id) |  |
| `Value` | integer |  |
| `sw` | boolean |  |

**Called by** no Blueprint of the game.

*Read in its code.*

### PartnerIsBattleUnit

Tells whether a partner (a person who fights beside the party) is in the battle.

```lua
smtvv.party_data.PartnerIsBattleUnit(partnerID: E_PARTNER_ID) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `partnerID` | [E_PARTNER_ID](enums.md#e_partner_id) |  |

**Gives** boolean

In the game: `PartnerIsBattleUnit("E_PARTNER_ID_LAW")` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### PartyAllCure

Heals everyone in the party: full HP and MP, no ailments, the fallen stand up. The Leyline Founts and the story use it.

```lua
smtvv.party_data.PartyAllCure()
```

```lua
smtvv.party_data.PartyAllCure()
```

**Called by** 11 functions of the game's Blueprints, among them `MM_M064_E2795_Direct`, `MM_M085_E0560`, `MM_M085_E0360`, `MM_M091_E0700`.

*Read in its code. From the game's own Blueprints that use it.*

### PayerForceSpecifiedLevel

Puts a player form at a level, from level 1 up, as if it had gained each one.

```lua
smtvv.party_data.PayerForceSpecifiedLevel(playerType: E_PLAYER_TYPE, Level: integer, isAutoParamUp: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `playerType` | [E_PLAYER_TYPE](enums.md#e_player_type) | the Nahobino, the human or Aogami |
| `Level` | integer | the level |
| `isAutoParamUp` | boolean | true also spends the stat points of the levels |

**Called by** 1 function of the game's Blueprints, in `BPL_DebugParty`.

*Read in its code. From the game's own Blueprints that use it.*

### PlayerGetAbilityBlank

Tells how far a stat of a player form is from 999, with what its skills add.

```lua
smtvv.party_data.PlayerGetAbilityBlank(playerType: E_PLAYER_TYPE, Type: E_ABILITY_TYPE) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `playerType` | [E_PLAYER_TYPE](enums.md#e_player_type) | the Nahobino, the human or Aogami |
| `Type` | [E_ABILITY_TYPE](enums.md#e_ability_type) |  |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### PlayerGetAbilityBlankNoApply

Tells how far a stat of a player form is from 999, counting only its own and what it gained.

```lua
smtvv.party_data.PlayerGetAbilityBlankNoApply(playerType: E_PLAYER_TYPE, Type: E_ABILITY_TYPE) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `playerType` | [E_PLAYER_TYPE](enums.md#e_player_type) | the Nahobino, the human or Aogami |
| `Type` | [E_ABILITY_TYPE](enums.md#e_ability_type) |  |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### PlayerGrowUp

Raises a player form's level.

```lua
smtvv.party_data.PlayerGrowUp(playerType: E_PLAYER_TYPE, lvUp: integer, isAutoParamUp: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `playerType` | [E_PLAYER_TYPE](enums.md#e_player_type) | the Nahobino, the human or Aogami |
| `lvUp` | integer | how many levels |
| `isAutoParamUp` | boolean | true also spends the stat points of the new levels |

**Called by** no Blueprint of the game.

*Read in its code.*

### PlayerGrowUp_Param

Adds to a player form's own stats and works them out again.

```lua
smtvv.party_data.PlayerGrowUp_Param(playerType: E_PLAYER_TYPE, addAbil: AbilData)
```

| Takes | Type | |
| --- | --- | --- |
| `playerType` | [E_PLAYER_TYPE](enums.md#e_player_type) | the Nahobino, the human or Aogami |
| `addAbil` | [AbilData](structs.md#abildata) | how much to add to each stat |

**Called by** no Blueprint of the game.

*Read in its code.*

### PlayerIsHaveSkill

Tells whether a player form knows a skill.

```lua
smtvv.party_data.PlayerIsHaveSkill(playerType: E_PLAYER_TYPE, SkillId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `playerType` | [E_PLAYER_TYPE](enums.md#e_player_type) | the Nahobino, the human or Aogami |
| `SkillId` | integer | the skill's number |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BPL_Camp`.

*Read in its code.*

### PlayerIsUseableSkill

Tells whether a player form may use a skill at all. A demon's own skill is not for them.

```lua
smtvv.party_data.PlayerIsUseableSkill(playerType: E_PLAYER_TYPE, SkillId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `playerType` | [E_PLAYER_TYPE](enums.md#e_player_type) | the Nahobino, the human or Aogami |
| `SkillId` | integer | the skill's number |

**Gives** boolean

In the game: `PlayerIsUseableSkill("E_PLAYER_BOY", 52)` gave `true` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### PlayerLevelExpSync

Sets the experience of the player's forms to what their level needs.

```lua
smtvv.party_data.PlayerLevelExpSync()
```

**Called by** 1 function of the game's Blueprints, in `BPL_Common`.

*From the game's own Blueprints that use it.*

### PlayerParamBuildUp

Raises one stat of a player form without spending points, as a Balm does.

```lua
smtvv.party_data.PlayerParamBuildUp(playerType: E_PLAYER_TYPE, Type: E_ABILITY_TYPE, Point: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `playerType` | [E_PLAYER_TYPE](enums.md#e_player_type) | the Nahobino, the human or Aogami |
| `Type` | [E_ABILITY_TYPE](enums.md#e_ability_type) |  |
| `Point` | integer | how much; the stat stops at 999 |

**Gives** whether there was room below 999

**Called by** no Blueprint of the game.

*Read in its code.*

### PlayerParamPointUp

Spends a player form's free stat points on one stat.

```lua
smtvv.party_data.PlayerParamPointUp(playerType: E_PLAYER_TYPE, Type: E_ABILITY_TYPE, Point: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `playerType` | [E_PLAYER_TYPE](enums.md#e_player_type) | the Nahobino, the human or Aogami |
| `Type` | [E_ABILITY_TYPE](enums.md#e_ability_type) |  |
| `Point` | integer | how many; the stat stops at 999 |

**Gives** whether it could

**Called by** no Blueprint of the game.

*Read in its code.*

### PlayerSetLevelOne

Puts a player form back to level 1 with the stats of that level and no experience.

```lua
smtvv.party_data.PlayerSetLevelOne(playerType: E_PLAYER_TYPE)
```

| Takes | Type | |
| --- | --- | --- |
| `playerType` | [E_PLAYER_TYPE](enums.md#e_player_type) | the Nahobino, the human or Aogami |

**Called by** 1 function of the game's Blueprints, in `BPL_DebugParty`.

*Read in its code. From the game's own Blueprints that use it.*

### PlayerSkillGet

Teaches a player form a skill, in the first slot that is free.

```lua
smtvv.party_data.PlayerSkillGet(playerType: E_PLAYER_TYPE, SkillId: integer, learnType: E_LEARN_SKILL_TYPE) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `playerType` | [E_PLAYER_TYPE](enums.md#e_player_type) | the Nahobino, the human or Aogami |
| `SkillId` | integer | the skill's number |
| `learnType` | [E_LEARN_SKILL_TYPE](enums.md#e_learn_skill_type) |  |

**Gives** whether there was a free slot and the form did not know it already

**Called by** no Blueprint of the game.

*Read in its code.*

### ReBuildGlobalEntryId

Numbers the party's demons again in the order they joined.

```lua
smtvv.party_data.ReBuildGlobalEntryId() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### RemoveNkm

Removes a demon from the party for good.

```lua
smtvv.party_data.RemoveNkm(NkmIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |

**Called by** 1 function of the game's Blueprints, in `BP_MapDebug_Garden_SetParty`.

*Read in its code. From the game's own Blueprints that use it.*

### RemoveNkmByDevilID

Removes the demon of a kind from the party for good. The story uses it when a guest leaves.

```lua
smtvv.party_data.RemoveNkmByDevilID(DevilID: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |

> [!WARNING]
> A guest's level and skills are kept for when they return; anyone else's are lost.

**Called by** 15 functions of the game's Blueprints, among them `BPL_Common`, `BP_DebugParty_NkmPartyOut`, `MM_M016_E0890_Direct`, `MM_M064_E2646_Direct`.

*Read in its code. From the game's own Blueprints that use it.*

### RemoveNkmFixedBattleIndex

Removes a demon for good and leaves its battle place empty, without moving the others.

```lua
smtvv.party_data.RemoveNkmFixedBattleIndex(NkmIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |

**Called by** no Blueprint of the game.

*Read in its code.*

### RemoveNkmInCamp

Removes a demon from the party for good, as dismissing it in the menu does.

```lua
smtvv.party_data.RemoveNkmInCamp(NkmIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### ResetGlobalEntryId

Starts the numbers `GetGlobalEntryId` gives at 0 again.

```lua
smtvv.party_data.ResetGlobalEntryId() -> boolean
```

**Gives** always true

**Called by** no Blueprint of the game.

*Read in its code.*

### ResetPartyUniqueSkill

Gives every demon the innate skill of its kind again.

```lua
smtvv.party_data.ResetPartyUniqueSkill()
```

**Called by** 1 function of the game's Blueprints, in `BP_DebugParty_ResetUniqueSkill`.

*Read in its code. From the game's own Blueprints that use it.*

### ResetPlayerGrowUp_Param

Gives the Nahobino back the stat points they spent: their stats become those of their level.

```lua
smtvv.party_data.ResetPlayerGrowUp_Param()
```

**Called by** 1 function of the game's Blueprints, in `BP_LvUpEvent`.

**See** [`GetReassignablePlayerParamPoint`](#getreassignableplayerparampoint)

*Read in its code. From the game's own Blueprints that use it.*

### ResetSetPlayerDevilIndexAfterBattle

Empties one of the three battle places and takes the mark from its demon.

```lua
smtvv.party_data.ResetSetPlayerDevilIndexAfterBattle(args32Index: integer, args32NakamaIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `args32Index` | integer | the battle place, 0 to 2 |
| `args32NakamaIndex` | integer | the demon there, or -1 |

**Called by** no Blueprint of the game.

*Read in its code.*

### ReturnStockNkm

Takes a demon out of the battle places and back to the stock.

```lua
smtvv.party_data.ReturnStockNkm(InNkmIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InNkmIndex` | integer | the demon's place in the party's data, 0 to 29 |

**Gives** always true

**Called by** no Blueprint of the game.

*Read in its code.*

### SaveGuestParameter

Keeps a copy of a guest in the party, so the guest comes back with the same level and skills.

```lua
smtvv.party_data.SaveGuestParameter(NkmIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |

**Called by** no Blueprint of the game.

**See** [`LoadGuestParameter`](#loadguestparameter), [`IsGuest`](#isguest)

*Read in its code.*

### SaveGuestParameterbyNkmData

Keeps a copy of a guest's data, so the guest comes back with the same level and skills.

```lua
smtvv.party_data.SaveGuestParameterbyNkmData(NkmData: NkmData)
```

| Takes | Type | |
| --- | --- | --- |
| `NkmData` | [NkmData](structs.md#nkmdata) |  |

**Called by** no Blueprint of the game.

*Read in its code.*

### SaveShiseijoParameterAll

Keeps a copy of Tao and Yoko as they are, for when they come back. The game does it as it starts a new save.

```lua
smtvv.party_data.SaveShiseijoParameterAll()
```

**Called by** 2 functions of the game's Blueprints, in `BP_SaveLoadCtrl_2`.

*Read in its code. From the game's own Blueprints that use it.*

### SetMainHero

Changes who the player is: the human, Aogami or the Nahobino.

```lua
smtvv.party_data.SetMainHero(mainHero: E_HERO_KIND)
```

| Takes | Type | |
| --- | --- | --- |
| `mainHero` | [E_HERO_KIND](enums.md#e_hero_kind) |  |

**Called by** 3 functions of the game's Blueprints, in `BPL_PlayerManager`, `PlayerManager`.

**See** [`GetMainHero`](#getmainhero), [`IsNahobino`](#isnahobino)

*Read in its code. From the game's own Blueprints that use it.*

### SetNkmBattleUnit

Marks a demon as fighting or not. Three can fight.

```lua
smtvv.party_data.SetNkmBattleUnit(NkmIndex: integer, sw: boolean) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |
| `sw` | boolean | true marks it, false takes the mark away |

**Gives** whether it could be marked

**Called by** 6 functions of the game's Blueprints, among them `BPL_Common`, `BP_MapDebug_Garden_SetParty`, `BP_DebugParty_NkmPartyIn`, `BP_GardenManager`.

*Read in its code. From the game's own Blueprints that use it.*

### SetNkmBattleUnitBlank

Puts a demon in the first empty battle place, or takes it out of the battle places.

```lua
smtvv.party_data.SetNkmBattleUnitBlank(NkmIndex: integer, sw: boolean) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |
| `sw` | boolean | true puts it in, false takes it out |

**Gives** whether there was room

> [!WARNING]
> It does not look whether the demon has a place already. With one demon in two places the game crashed after it fell.

**Called by** 32 functions of the game's Blueprints, among them `MM_M016_E0885`, `MM_M016_E0885_Direct`, `MM_M060_E0763`, `MM_M060_E0764`.

**See** [`SetNkmBattleUnit`](#setnkmbattleunit), [`GetNkmBattleUnitList`](#getnkmbattleunitlist)

*Read in its code. From the game's own Blueprints that use it.*

### SetNkmBst

Sets all of a demon's ailments at once.

```lua
smtvv.party_data.SetNkmBst(NkmIndex: integer, bst: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |
| `bst` | integer | a sum of bits, one for each `E_BAD_STATUS`; 0 is healthy |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetNkmDeffenceAishou

Sets how well a demon resists an element.

```lua
smtvv.party_data.SetNkmDeffenceAishou(NkmIndex: integer, Type: E_ATTRIBUTE_TYPE, Value: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |
| `Type` | [E_ATTRIBUTE_TYPE](enums.md#e_attribute_type) |  |
| `Value` | integer | 100 is normal, 125 weak, 50 resists, 0 blocks (see `GetNkmDefenceAishou`) |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetNkmHPMP

Sets a demon's HP and MP.

```lua
smtvv.party_data.SetNkmHPMP(NkmIndex: integer, Hp: integer, Mp: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |
| `Hp` | integer |  |
| `Mp` | integer |  |

> [!WARNING]
> Neither is checked against the maximum.

**Called by** 1 function of the game's Blueprints, in `BP_DebugParty_PartyData`.

*Read in its code. From the game's own Blueprints that use it.*

### SetNkmSkill

Puts a skill in one of a demon's skill slots.

```lua
smtvv.party_data.SetNkmSkill(NkmIndex: integer, skillSlot: integer, SkillId: integer, learnType: E_LEARN_SKILL_TYPE)
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |
| `skillSlot` | integer | 0 to 7; from 8 on nothing happens |
| `SkillId` | integer | the skill's number |
| `learnType` | [E_LEARN_SKILL_TYPE](enums.md#e_learn_skill_type) | `"E_LEARN_SKILL_DEFAULT"`, as the game does it |

```lua
smtvv.party_data.SetNkmSkill(demon, 0, 52, "E_LEARN_SKILL_DEFAULT")
```

**Called by** 2 functions of the game's Blueprints, in `BP_DebugParty_PartyData`, `BP_DebugParty_SkillLearning`.

*Read in its code. From the game's own Blueprints that use it.*

### SetNkmSkillTekisei

Sets a demon's own skill potential.

```lua
smtvv.party_data.SetNkmSkillTekisei(NkmIndex: integer, Type: E_SKILL_TEKISEI_CATEGORY, Value: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |
| `Type` | [E_SKILL_TEKISEI_CATEGORY](enums.md#e_skill_tekisei_category) |  |
| `Value` | integer | -9 to 9, or -5 to 5 for support and healing; anything else changes nothing |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetPartnerBattleUnit

Marks a partner (a person who fights beside the party) as fighting or not.

```lua
smtvv.party_data.SetPartnerBattleUnit(partnerID: E_PARTNER_ID, sw: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `partnerID` | [E_PARTNER_ID](enums.md#e_partner_id) |  |
| `sw` | boolean | true marks them, false takes the mark away |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetPartyMakka

Sets the party's Macca.

```lua
smtvv.party_data.SetPartyMakka(Makka: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `Makka` | integer |  |

**Called by** 2 functions of the game's Blueprints, in `BP_CampDebug_SetMakka`, `BP_MakkaWindowCtrl2`.

*Only from its name and types: a guess. From the game's own Blueprints that use it.*

### SetPlayerAbility

Sets one of a player form's five own stats.

```lua
smtvv.party_data.SetPlayerAbility(playerType: E_PLAYER_TYPE, Type: E_PARAM_TYPE, Value: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `playerType` | [E_PLAYER_TYPE](enums.md#e_player_type) | the Nahobino, the human or Aogami |
| `Type` | [E_PARAM_TYPE](enums.md#e_param_type) |  |
| `Value` | integer |  |

**Called by** 2 functions of the game's Blueprints, in `BP_DebugParty_PartyData`, `BPL_DebugParty`.

*Read in its code. From the game's own Blueprints that use it.*

### SetPlayerBst

Sets all of a player form's ailments at once.

```lua
smtvv.party_data.SetPlayerBst(playerType: E_PLAYER_TYPE, bst: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `playerType` | [E_PLAYER_TYPE](enums.md#e_player_type) | the Nahobino, the human or Aogami |
| `bst` | integer | a sum of bits, one for each `E_BAD_STATUS`; 0 is healthy |

**Called by** no Blueprint of the game.

**See** [`DeletePlayerBst`](#deleteplayerbst), [`CheckPlayerBstOne`](#checkplayerbstone)

*Read in its code.*

### SetPlayerBuildSkillTekisei

Sets a skill potential a player form has gained; more than the limit is cut.

```lua
smtvv.party_data.SetPlayerBuildSkillTekisei(playerType: E_PLAYER_TYPE, Type: E_SKILL_TEKISEI_CATEGORY, Value: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `playerType` | [E_PLAYER_TYPE](enums.md#e_player_type) | the Nahobino, the human or Aogami |
| `Type` | [E_SKILL_TEKISEI_CATEGORY](enums.md#e_skill_tekisei_category) |  |
| `Value` | integer | -9 to 9, or -5 to 5 for support and healing |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetPlayerDeffenceAishou

Sets how well a player form resists an element.

```lua
smtvv.party_data.SetPlayerDeffenceAishou(playerType: E_PLAYER_TYPE, Type: E_ATTRIBUTE_TYPE, Value: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `playerType` | [E_PLAYER_TYPE](enums.md#e_player_type) | the Nahobino, the human or Aogami |
| `Type` | [E_ATTRIBUTE_TYPE](enums.md#e_attribute_type) |  |
| `Value` | integer | 100 is normal, 125 weak, 50 resists, 0 blocks (see `GetNkmDefenceAishou`) |

**Called by** 1 function of the game's Blueprints, in `BPL_DebugParty`.

*Read in its code. From the game's own Blueprints that use it.*

### SetPlayerDevilBuildSkillTekisei

Sets a skill potential a demon has gained.

```lua
smtvv.party_data.SetPlayerDevilBuildSkillTekisei(nakamaIndex: integer, Type: E_SKILL_TEKISEI_CATEGORY, Value: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `nakamaIndex` | integer | the demon's place in the party's data, 0 to 29 |
| `Type` | [E_SKILL_TEKISEI_CATEGORY](enums.md#e_skill_tekisei_category) |  |
| `Value` | integer | -9 to 9, or -5 to 5 for support and healing; more is cut to that |

**Called by** 1 function of the game's Blueprints, in `BP_DebugParty_PartyData`.

*Read in its code. From the game's own Blueprints that use it.*

### SetPlayerDevilIndexAfterBattle

Puts a demon at one of the three battle places and marks it as fighting.

```lua
smtvv.party_data.SetPlayerDevilIndexAfterBattle(args32Index: integer, args32NakamaIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `args32Index` | integer | the battle place, 0 to 2 |
| `args32NakamaIndex` | integer | the demon's place in the party's data, 0 to 29 |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetPlayerHPMP

Sets a player form's HP and MP.

```lua
smtvv.party_data.SetPlayerHPMP(playerType: E_PLAYER_TYPE, Hp: integer, Mp: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `playerType` | [E_PLAYER_TYPE](enums.md#e_player_type) | the Nahobino, the human or Aogami |
| `Hp` | integer |  |
| `Mp` | integer |  |

> [!WARNING]
> Neither is checked against the maximum.

**Called by** 1 function of the game's Blueprints, in `BP_DebugParty_PartyData`.

*Read in its code. From the game's own Blueprints that use it.*

### SetPlayerMAGGauge

Sets the MAG gauge, from 0 to 100 for each bar it holds.

```lua
smtvv.party_data.SetPlayerMAGGauge(Value: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `Value` | integer |  |

**Called by** 2 functions of the game's Blueprints, in `BattleMain`, `BP_DebugGameSetUp_FreePlay`.

*Read in its code. From the game's own Blueprints that use it.*

### SetPlayerMAGGaugeStockNum

Sets how many full bars the MAG gauge holds, at most 4.

```lua
smtvv.party_data.SetPlayerMAGGaugeStockNum(Value: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `Value` | integer |  |

> [!WARNING]
> The gauge is left from an early version of the game; the one players see is the Magatsuhi gauge, `AddUpliftingGauge`.

**Called by** 1 function of the game's Blueprints, in `BP_DebugGameSetUp_FreePlay`.

*Read in its code. From the game's own Blueprints that use it.*

### SetPlayerName

Sets a player form's name.

```lua
smtvv.party_data.SetPlayerName(playerType: E_PLAYER_TYPE, Name: string)
```

| Takes | Type | |
| --- | --- | --- |
| `playerType` | [E_PLAYER_TYPE](enums.md#e_player_type) | the Nahobino, the human or Aogami |
| `Name` | string |  |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetPlayerPanelPositionInBattle

Sets the place of the Nahobino's panel among the four in a battle.

```lua
smtvv.party_data.SetPlayerPanelPositionInBattle(args32Index: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `args32Index` | integer |  |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetPlayerSkill

Puts a skill in a skill slot of a player form.

```lua
smtvv.party_data.SetPlayerSkill(playerType: E_PLAYER_TYPE, skillSlot: integer, SkillId: integer, learnType: E_LEARN_SKILL_TYPE)
```

| Takes | Type | |
| --- | --- | --- |
| `playerType` | [E_PLAYER_TYPE](enums.md#e_player_type) | the Nahobino, the human or Aogami |
| `skillSlot` | integer | 0 to 7 |
| `SkillId` | integer | the skill's number |
| `learnType` | [E_LEARN_SKILL_TYPE](enums.md#e_learn_skill_type) | `"E_LEARN_SKILL_DEFAULT"`, as the game does it |

**Called by** 2 functions of the game's Blueprints, in `BP_DebugParty_PartyData`, `BPL_DebugParty`.

*Read in its code. From the game's own Blueprints that use it.*

### SetPlayerSkillTekisei

Sets a skill potential a player form has gained.

```lua
smtvv.party_data.SetPlayerSkillTekisei(playerType: E_PLAYER_TYPE, Type: E_SKILL_TEKISEI_CATEGORY, Value: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `playerType` | [E_PLAYER_TYPE](enums.md#e_player_type) | the Nahobino, the human or Aogami |
| `Type` | [E_SKILL_TEKISEI_CATEGORY](enums.md#e_skill_tekisei_category) |  |
| `Value` | integer | -9 to 9, or -5 to 5 for support and healing; anything else changes nothing |

**Called by** 1 function of the game's Blueprints, in `BPL_DebugParty`.

*Read in its code. From the game's own Blueprints that use it.*

### SetPlayerUnionLevel

Sets the Nahobino's union level, at most 4.

```lua
smtvv.party_data.SetPlayerUnionLevel(Value: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `Value` | integer |  |

> [!WARNING]
> The retail game shows it nowhere we know of; it was 0 at level 150.

**Called by** no Blueprint of the game.

*Read in its code.*

### SetShiseijoWinCount

Sets how many battles Tao or Yoko won with the party, from 0 to 999.

```lua
smtvv.party_data.SetShiseijoWinCount(shiseijo: E_SHISEIJO, Value: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `shiseijo` | [E_SHISEIJO](enums.md#e_shiseijo) |  |
| `Value` | integer |  |

**Called by** 1 function of the game's Blueprints, in `BP_BattleDebugShiseijoWinCount`.

*Read in its code.*

### setSotrWindowIndex

Remembers which order is chosen in a sort window.

```lua
smtvv.party_data.setSotrWindowIndex(Type: integer, Index: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `Type` | integer | which sort window |
| `Index` | integer | the chosen line |

**Called by** 1 function of the game's Blueprints, in `BP_SortWindowCtrl2`.

*From the game's own Blueprints that use it.*

### setSotrWindowOrder

Remembers whether a sort window orders upwards or downwards.

```lua
smtvv.party_data.setSotrWindowOrder(sprtType: integer, order: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `sprtType` | integer | which sort window |
| `order` | integer |  |

**Called by** 1 function of the game's Blueprints, in `BP_SortWindowCtrl2`.

*From the game's own Blueprints that use it.*

### SetStockMax

Sets how many demons the stock holds.

```lua
smtvv.party_data.SetStockMax(InStockMax: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InStockMax` | integer | how many; the game never has more than 30 |

**Gives** always true

> [!WARNING]
> It is not checked against 30, the room there is.

**Called by** 3 functions of the game's Blueprints, in `BP_MapDebug_Garden_SetParty`, `BP_DebugParty_StockMax`, `BP_GardenManager`.

**Watching** The game's debug menus are its only Blueprint callers.

*Read in its code. From the game's own Blueprints that use it.*

### SetStockNkmIndex

Puts a demon at a place of the stock's order.

```lua
smtvv.party_data.SetStockNkmIndex(InIndex: integer, InNkmIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the place in the order, from 0 |
| `InNkmIndex` | integer | the demon's place in the party's data, 0 to 29 |

**Gives** always true

> [!WARNING]
> The place is not checked. From 30 on it writes outside the list.

**Called by** no Blueprint of the game.

*Read in its code.*

### SortEntryNkmList

Closes the gaps in the order of the stock: demons move up into empty places.

```lua
smtvv.party_data.SortEntryNkmList()
```

**Called by** 1 function of the game's Blueprints, in `BPL_Garden`.

*Read in its code. From the game's own Blueprints that use it.*

### SummonBattleNkm

Marks a demon as fighting, so it takes a battle place.

```lua
smtvv.party_data.SummonBattleNkm(InNkmIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InNkmIndex` | integer | the demon's place in the party's data, 0 to 29 |

**Gives** always true

**Called by** no Blueprint of the game.

*Read in its code.*

### UpdateBtlNkmIndexArray

Fills the three battle places again with the demons that are marked as fighting.

```lua
smtvv.party_data.UpdateBtlNkmIndexArray()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### UpdateNkmParam

Works out a demon's stats again: its own, what it gained and what its skills add.

```lua
smtvv.party_data.UpdateNkmParam(NkmIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |

> [!WARNING]
> With 255, an empty place of the stock, the game crashes.

**Called by** 1 function of the game's Blueprints, in `BP_DebugParty_PartyData`.

*Read in its code. Seen in the running game.*

### UpdatePlayerParam

Works out a player form's stats again: its own, what it gained and what its skills add.

```lua
smtvv.party_data.UpdatePlayerParam(playerType: E_PLAYER_TYPE)
```

| Takes | Type | |
| --- | --- | --- |
| `playerType` | [E_PLAYER_TYPE](enums.md#e_player_type) | the Nahobino, the human or Aogami |

**Called by** 2 functions of the game's Blueprints, in `BP_DebugParty_PartyData`, `BPL_DebugParty`.

*Read in its code.*
