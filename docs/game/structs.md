# The tables a function takes and gives

The game's structs: the fields of a table that a function takes or gives. A call may leave out fields; they are then 0, off or nothing. Those of Unreal itself, such as `Vector`, are [here](engine/values.md).

### AbilData

The seven stats.

| Field | Type | |
| --- | --- | --- |
| `m_HPMax` | integer | the maximum HP |
| `m_MPMax` | integer | the maximum MP |
| `m_Str` | integer | strength |
| `m_Vit` | integer | vitality |
| `m_Mgi` | integer | magic |
| `m_Agi` | integer | agility |
| `m_Luc` | integer | luck |

### ActionMappingInfoRow

Which key does an action, a row of the table for the buttons.

| Field | Type | |
| --- | --- | --- |
| `ActionMapping` | [E_ACTION_MAPPING_TYPE](enums.md#e_action_mapping_type) | the action |
| `Key` | [Key](engine/values.md#key) | the key or button |
| `MainKey` | boolean | whether it is the one the help shows |

### AddGetSkill

A skill that is learned at a level.

| Field | Type | |
| --- | --- | --- |
| `m_Level` | integer | the level |
| `m_Skill` | integer | the skill's number; 0 none |

### AnalyzeData

What the player has found out about a kind of demon, as the save keeps it.

| Field | Type | |
| --- | --- | --- |
| `m_IsOpenAnalyze` | boolean | whether a Spyglass or its like has shown everything |
| `m_IsNewIconAnalyze` | boolean | whether the list still marks it as new |
| `m_IsOpenDefenceAishou` | list of boolean | for each element, whether its affinity is known |
| `m_IsOpenSkillTekisei` | list of boolean | for each kind of skill, whether its potential is known |
| `m_IsOpenSkill` | list of boolean | for each of its skills, whether it is known |
| `m_IsOpenMagatsuhiSkill` | list of boolean | for each of its Magatsuhi skills, whether it is known |
| `m_IsOpenUniqueSkill` | boolean | whether its Innate Skill is known |

### AogamiDebrisData

An Aogami husk.

| Field | Type | |
| --- | --- | --- |
| `m_MapID` | integer | the map |
| `m_Index` | integer | its number, 1 to 15 |
| `m_ItemID` | integer | the Essence that is in it the first time |
| `m_RebornTime` | integer | how many minutes until there is something again |
| `m_RebornRate` | integer | the chance of that, in percent |

### AutoSkillExtraEffectData

An effect of an automatic skill.

| Field | Type | |
| --- | --- | --- |
| `m_Condition` | [E_AUTO_SKILL_EXTRA_EFFECT](enums.md#e_auto_skill_extra_effect) | which effect |
| `m_Value` | integer | its strength; for most a percent, 120 for a fifth more. For a skill that strikes back, that skill's number |

### AxisMappingInfoRow

Which stick or key moves something, a row of the table for the sticks.

| Field | Type | |
| --- | --- | --- |
| `AxisMapping` | [E_AXIS_MAPPING_TYPE](enums.md#e_axis_mapping_type) | the movement |
| `Key` | [Key](engine/values.md#key) | the stick or key |
| `Scale` | number | how much it moves, and with a minus in the other direction |
| `MainKey` | boolean | whether it is the one the help shows |

### BadStatusDecal_T

A picture an ailment throws on the ground under somebody.

| Field | Type | |
| --- | --- | --- |
| `BadStatusKind` | [E_BAD_STATUS](enums.md#e_bad_status) | the ailment |
| `AppearTiming` | [E_CHARA_BAD_STATUS_APPEAR](enums.md#e_chara_bad_status_appear) | when it comes, as in [BadStatusParticles_T](structs.md#badstatusparticles_t) |
| `SocketName` | name | where on the body |
| `DecalMaterial` | MaterialInterface | the picture's material |
| `DecalSize` | [Vector](engine/values.md#vector) | its size, in centimetres |
| `MaterialAnimSetting` | list of [MaterialAnimSetting_T](structs.md#materialanimsetting_t) | how the material's values move |

### BadStatusNecessaries_T

What an ailment does to somebody's materials.

| Field | Type | |
| --- | --- | --- |
| `BadStatus` | [E_BAD_STATUS](enums.md#e_bad_status) | the ailment |
| `memo` | string | the makers' note |
| `ScalarParamNames` | list of name | the material's values it moves |
| `MaterialParameterApplier` | MaterialParameterApplier | the asset that sets them |

### BadStatusParticles_T

An effect an ailment shows on somebody.

| Field | Type | |
| --- | --- | --- |
| `BadStatusKind` | [E_BAD_STATUS](enums.md#e_bad_status) | the ailment |
| `AppearTiming` | [E_CHARA_BAD_STATUS_APPEAR](enums.md#e_chara_bad_status_appear) | when it comes: when the ailment starts, while it lasts, when it is cured or when it does damage |
| `SocketName` | name | where on the body |
| `Effect` | ParticleSystem | the particles |
| `SE` | SoundAtomCue | the sound |

### BattleEventCond

A condition of a scene in a battle.

| Field | Type | |
| --- | --- | --- |
| `m_CondType` | [E_BTL_EVT_COND](enums.md#e_btl_evt_cond) | what is asked |
| `m_Value` | integer | for HP the percent, for a demon its number, for a flag the flag's number, for turns how many |

### BattleEventData

A scene in the middle of a battle: when it comes and what it plays.

| Field | Type | |
| --- | --- | --- |
| `m_CallSubLevelName` | text | the level with the scene |
| `m_EventBattleID` | integer | the battle it belongs to, by its number in [the story's battles](event_encount_data.md); 0 for all others |
| `m_TableID` | integer | the scene's number among the battle's scenes |
| `m_EvtType` | [E_BTL_EVT_TYPE](enums.md#e_btl_evt_type) | whether the screen fades to it or it comes without a break |
| `m_EndType` | [E_BTL_EVT_RESULT](enums.md#e_btl_evt_result) | whether the battle goes on or ends after it |
| `m_HookPoint` | [E_BTL_EVT_POINT](enums.md#e_btl_evt_point) | at which point of the battle it is looked at |
| `m_CallSubLevelID` | integer | 0 in all |
| `m_NextEventBattleID` | integer | 0 in all |
| `m_Condition` | list of [BattleEventCond](structs.md#battleeventcond) | up to 4 conditions; all of them must be true |

### BattleIntegerArray

A list of numbers, for a map that keeps a list for each key.

| Field | Type | |
| --- | --- | --- |
| `Array` | list of integer | the numbers |

### BattlePartyData

A member of the party as a save's line in the list shows it.

| Field | Type | |
| --- | --- | --- |
| `m_Id` | integer | the kind of demon, by number |
| `m_Level` | integer | its level |

### BattleSkillAction_Raw

The Blueprint that plays a skill, a row of the table.

| Field | Type | |
| --- | --- | --- |
| `m_FilePath` | class of Object | its class |

### BattleTaskArray

A list of steps, for a map that keeps a list for each key.

| Field | Type | |
| --- | --- | --- |
| `Array` | list of BattleActorBase | the steps |

### BattleUnitPlaceOne

Where a demon stands in a battle.

| Field | Type | |
| --- | --- | --- |
| `m_DevilID` | integer | the demon's number |
| `m_PostArray` | list of integer | how far up it reaches in each square it takes |
| `m_VerticalGrid` | integer | how many squares it takes, deep and wide |
| `m_HorizontalGrid` | integer | how many squares it takes, deep and wide |
| `m_TallMax` | integer | how high it is |
| `m_BeforeAreaIndex` | integer | which place of its side it had before |

### BenefitData

What an old save or an extra of the game gives a new one.

| Field | Type | |
| --- | --- | --- |
| `m_IsExist` | boolean | whether there is something |
| `m_ClearAlignment` | integer | the endings that were seen, one bit each: 1 << the number in [E_ALIGNMENT](enums.md#e_alignment) |
| `m_DevilData` | list of [BenefitDevilData](structs.md#benefitdevildata) | demons it gives |
| `m_ItemData` | list of [BenefitItemData](structs.md#benefititemdata) | items it gives |
| `m_DisableDevilData` | list of [BenefitDevilData](structs.md#benefitdevildata) | demons it would give, but that cannot come yet |

### BenefitDevilData

A demon among these gifts.

| Field | Type | |
| --- | --- | --- |
| `m_Id` | integer | the demon's number |
| `m_Level` | integer | its level |

### BenefitDevilMsgData

A demon among these gifts.

| Field | Type | |
| --- | --- | --- |
| `m_Id` | integer | the demon's number |
| `m_Level` | integer | its level |

### BenefitDevilMsgDataList

What one page of the message tells of.

| Field | Type | |
| --- | --- | --- |
| `m_Data` | list of [BenefitDevilMsgData](structs.md#benefitdevilmsgdata) | the demons or items |

### BenefitItemData

An item among these gifts.

| Field | Type | |
| --- | --- | --- |
| `m_Id` | integer | the item's number |
| `m_Num` | integer | how many |

### BenefitItemMsgDataList

What one page of the message tells of.

| Field | Type | |
| --- | --- | --- |
| `m_Data` | list of [BenefitItemData](structs.md#benefititemdata) | the demons or items |

### BGMRequest

How the music was asked to change.

| Field | Type | |
| --- | --- | --- |
| `bPlayRequest` | boolean | whether something shall begin |
| `bStopRequest` | boolean | whether the music shall end |
| `Cue` | SoundAtomCue | the piece |
| `FadeType` | [EFadeType](enums.md#efadetype) | how one goes over into the other |
| `FadeTime` | number | in how many seconds |
| `StartPosition` | number | where in the piece it begins, by its name |
| `bForceReplay` | boolean | whether it begins again if it plays already |

### BGMState

A piece of music that waits for its turn.

| Field | Type | |
| --- | --- | --- |
| `Priority` | integer | how much it counts against others |
| `Cue` | SoundAtomCue | the piece |
| `FadeType` | [EFadeType](enums.md#efadetype) | how it goes over |

### BibleData

How a demon stands in your Compendium, as `smtvv.bible_data.GetBibleData` gives it. All 0 when it was never entered.

| Field | Type | |
| --- | --- | --- |
| `m_DevilID` | integer | the demon's number |
| `m_Level` | integer | its level |
| `m_NaturalParam` | [AbilData](structs.md#abildata) | its stats from growing |
| `m_BuildParam` | [AbilData](structs.md#abildata) | what incenses and other gifts added to them |
| `m_GardenDevilData` | [GardenDevilData](structs.md#gardendevildata) | how it stands to you in the Demon Haunt |
| `m_IsEntry` | boolean | whether it is entered |
| `m_Skill` | list of [LearnSkill](structs.md#learnskill) | its 8 skills |
| `m_UniqueSkill` | integer | its Innate Skill, by number |
| `m_Exp` | integer | its experience |
| `m_DefenceAishou` | list of integer | its resistances, in the order of [DevilBaseData](structs.md#devilbasedata) |
| `m_SkillTekisei` | list of integer | its potentials, in the order of [DevilBaseData](structs.md#devilbasedata) |
| `m_BuildSkillTekisei` | list of integer | how often each potential was raised in the Demon Haunt or by a sutra |
| `m_GaveSoulGift` | integer | 1 if it gave its Essence |
| `m_BtlEntryCnt` | integer | how many battles it was in, up to 100 |
| `m_SkillSlotNum` | integer | how many skills it can have |
| `m_IsBonusDevil` | boolean | whether it came with an extra of the game |

### BlueprintActionPadDelegateBinding

A button a Blueprint listens to.

| Field | Type | |
| --- | --- | --- |
| `InputActionName` | name | the action |
| `InputType` | [E_INPUT_TYPE](enums.md#e_input_type) | whether when it is pressed, held, let go or repeated |
| `FunctionNameToBind` | name | the function it calls |

### BtlActionStack

An action that waits to be done in a battle.

| Field | Type | |
| --- | --- | --- |
| `m_ActionType` | [E_BTL_ACT_TYPE](enums.md#e_btl_act_type) | why it is done: chosen, by confusion or charm, as a counter … |
| `m_From` | integer | who does it, by the place in the battle |
| `m_To` | integer | whom it is for |
| `m_Data` | integer | its number, by its name that of the skill |
| `m_AutoDestroy` | boolean | whether it goes away by itself once it is done |

### BtlAnalyzeData

The same for one enemy, only for this battle.

| Field | Type | |
| --- | --- | --- |
| `m_IsOpenAnalyze` | boolean | whether a Spyglass or its like has shown everything |
| `m_IsOpenDefenceAishou` | list of boolean | for each element, whether its affinity is known |
| `m_IsOpenSkillTekisei` | list of boolean | for each kind of skill, whether its potential is known |
| `m_IsOpenSkill` | list of boolean | for each of its skills, whether it is known |
| `m_IsOpenMagatsuhiSkill` | list of boolean | for each of its Magatsuhi skills, whether it is known |
| `m_IsOpenUniqueSkill` | boolean | whether its Innate Skill is known |

### BtlApllyResultData

How a battle ended, for the map. Only `m_BtlEndType` and `m_ChainEncountNum` are used: the rest is empty even after a won battle. What the battle brought is in the actor `BP_ResultMain`.

| Field | Type | |
| --- | --- | --- |
| `m_MakkaData` | [BtlResultMakkaData](structs.md#btlresultmakkadata) | empty |
| `m_GetItemData` | list of [BtlResultItemData](structs.md#btlresultitemdata) | empty |
| `m_PartyData` | list of [BtlResultCharaData](structs.md#btlresultcharadata) | empty |
| `m_StockData` | list of [BtlResultCharaData](structs.md#btlresultcharadata) | empty |
| `m_PartnerData` | list of [BtlResultCharaData](structs.md#btlresultcharadata) | empty |
| `m_MessData` | [BtlResultMessageData](structs.md#btlresultmessagedata) | empty |
| `m_IsBattleData` | boolean | `false` |
| `m_RecMagGauge` | integer | 0 |
| `m_BtlEndType` | [E_BTL_END](enums.md#e_btl_end) | how it ended |
| `m_ChainEncountNum` | integer | how many battles followed at once |

### BtlAttack

What an attack is once a fighter does it: what `MakeUpBattleAttackData` of [battle_attack](battle_attack.md) makes of a fighter and its command.

| Field | Type | |
| --- | --- | --- |
| `m_AttackArea` | [E_SKILL_TARGET](enums.md#e_skill_target) | whom it can hit, as the skill's `m_Target` |
| `m_AttackAttr` | integer | its first element, by its number in [E_ATTRIBUTE_TYPE](enums.md#e_attribute_type) |
| `m_AttackAttribute` | [E_ATTRIBUTE_TYPE](enums.md#e_attribute_type) | its first element |
| `m_AttackKind` | [E_SKILL_TYPE](enums.md#e_skill_type) | what kind of skill it is |
| `m_AttackHit` | integer | its chance to hit in percent; 255 for healing and support, 0 for a normal attack |
| `m_AttackCoe` | integer | 100 for every skill tried |
| `m_WeaponPower` | integer | 0 for every skill tried |
| `m_CriticalRate` | integer | added to its chance of a critical hit, in percent |
| `m_CriticalAdd` | integer | 0 for every skill tried |
| `m_AttrRate_Low` | integer | 0 for every skill tried |
| `m_AttrRate_Chaos` | integer | 0 for every skill tried |
| `m_AttrRate_Neutral` | integer | 0 for every skill tried |
| `m_AttackBst` | integer | the ailments it can cause, a sum of bits: 1 shifted by the number in [E_BAD_STATUS](enums.md#e_bad_status) |
| `m_AttackBstHit` | integer | the chance of its ailment in percent |
| `m_RecBst` | integer | the ailments it cures, in the same bits, unlike the skill's own `m_RecBst`: 1268 for one that cures every ailment, which is poison, confusion, charm, sleep, seal and mirage; 2 brings back who has fallen; 1 none |
| `m_VertigoBstHit` | integer | 0 for every skill tried |
| `m_NormalAttackType` | integer | 0 for every skill tried |
| `m_Skill` | integer | the skill's number; 0 for a normal attack |
| `m_Item` | integer | the item's number; -1 none |
| `m_TargetAll` | [E_BTL_TARGET_TYPE](enums.md#e_btl_target_type) | `ONE` for every skill tried, for those that hit everybody too: ask `m_AttackArea` |
| `m_DrainHp` | integer | the part of its damage that comes back as HP, in percent |
| `m_DrainMp` | integer | the part of its damage that comes back as MP, in percent |
| `m_Min` | integer | how often it hits at least |
| `m_Max` | integer | how often it hits at most |
| `m_BstCntPower` | integer | 0 for every skill tried |
| `m_BstPowerRate` | integer | 0 for every skill tried |
| `m_IsWeakHit` | boolean | `false` for every skill tried |
| `m_IsNotCounter` | boolean | `false` for every skill tried |
| `m_ExtraEffect` | list of [E_SKILL_EXTRA_EFFECT](enums.md#e_skill_extra_effect) | up to 4 special effects |
| `m_AtkAttr` | list of [E_ATTRIBUTE_TYPE](enums.md#e_attribute_type) | up to 4 elements or ailments |
| `m_Kantuu` | integer | 1 if it pierces |

### BtlCharData

A fighter's stats, skills and affinities in a battle: what `GetBtlCharaData` of the [party](classes/BattlePartySystemComponentBase.md) gives, a copy.

| Field | Type | |
| --- | --- | --- |
| `m_Name` | text | its name |
| `m_CharType` | [E_BTL_CHAR_TYPE](enums.md#e_btl_char_type) | what it is: the protagonist, one of the player's demons, an enemy, a guest … |
| `m_Flag` | integer | 0 for enemies in the battles looked at; what it does is not known |
| `m_Id` | integer | the kind of demon, by number; 0 the Nahobino |
| `m_StockIndex` | integer | its position in the stock's order, not its `NkmIndex`; -1 for anybody else |
| `m_BaseParam` | [BtlParamData](structs.md#btlparamdata) | its stats before passives |
| `m_SkillParam` | [BtlParamData](structs.md#btlparamdata) | its stats with passives; the HP and MP it has now are here |
| `m_Status` | integer | its ailments, a sum of bits: 1 shifted by the number in [E_BAD_STATUS](enums.md#e_bad_status); so 2 means it has fallen |
| `m_ReqStatus` | integer | ailments that are about to come, in the same way |
| `m_ReqDelStatus` | integer | ailments that are about to be cured, in the same way |
| `m_Level` | integer | its level |
| `m_OrderAgi` | integer | 0 for enemies in the battles looked at; what it does is not known |
| `m_Attr` | integer | 0 for enemies in the battles looked at; what it does is not known |
| `m_DeathAddPerc` | integer | 0 for enemies in the battles looked at; what it does is not known |
| `m_UnionCnt` | integer | 0 for enemies in the battles looked at; what it does is not known |
| `m_AtkRate` | integer | 100 in the battles looked at; what it does is not known |
| `m_NowCmd` | [BtlCommand](structs.md#btlcommand) | what it does now |
| `m_PrevCmd` | list of [BtlCommand](structs.md#btlcommand) | what it did before, the last first, up to 64 |
| `m_Skill` | list of integer | its skills; 0 for an empty place |
| `m_UniqueSkill` | integer | its Innate Skill |
| `m_SkilMoonAgeTurn` | list of integer | 0 for each skill in the battles looked at |
| `m_BaseDefenceAishou` | list of integer | its affinities by nature, in the order of [E_ATTRIBUTE_TYPE](enums.md#e_attribute_type), as `m_DefenceAishou` of [DevilBaseData](structs.md#devilbasedata) |
| `m_SkillDefenceAishou` | list of integer | its affinities with passives |
| `m_ApplyBarrierDefenceAishou` | list of integer | its affinities with passives and shields, as the player is shown them; made new by ApplyBarrierSkillIncludedDefenceAishou |
| `m_BaseTekisei` | list of integer | its potentials by nature, in the order of [E_SKILL_TEKISEI_CATEGORY](enums.md#e_skill_tekisei_category) |
| `m_SkillTekisei` | list of integer | its potentials with passives: what counts |
| `m_UniqueSkillTekisei` | list of integer | what Innate Skills add to its potentials |
| `m_Uplifting` | boolean | whether it uses a Magatsuhi skill whose effect lasts |
| `m_Electrification` | boolean | whether it is charged with electricity, as some bosses are |
| `m_Down` | boolean | whether it lies on the ground, as some bosses do |
| `m_MoonTemperData` | [E_TALK_MOON_TEMPER_DATA](enums.md#e_talk_moon_temper_data) | the moon it likes; `NONE` for your side |
| `m_MoonTemperStatus` | [E_TALK_MOON_TEMPER_STATUS](enums.md#e_talk_moon_temper_status) | its mood at [this phase of the moon](rules/negotiation.md) |
| `m_PrevHP` | integer | its HP before the last action |
| `m_SwapSkillID` | integer | a skill that took another's place; -1 none |

### BtlCommand

What a fighter does.

| Field | Type | |
| --- | --- | --- |
| `m_Command` | [E_BTL_COMM_TYPE](enums.md#e_btl_comm_type) | what kind of thing it is: an attack, a skill, an item … |
| `m_Index` | [E_BTL_WEAPON_TYPE](enums.md#e_btl_weapon_type) | how a normal attack is done; the Nahobino's is `SWORD` |
| `m_TargetArea` | [E_BTL_AREA_TYPE](enums.md#e_btl_area_type) | `ONE` in the battles looked at |
| `m_TargetForm` | integer | the place of whom it is aimed at; for an item or a change of demons see `BattleCharAction` |
| `m_SkillId` | integer | the skill's number; 0 for a normal attack |
| `m_Turn` | integer | how many turns ago it was, by the name; 0 for what a fighter did itself |

### BtlCommandUIData

A button of the battle menu.

| Field | Type | |
| --- | --- | --- |
| `m_CommId` | [E_BTL_UI_COMMAND](enums.md#e_btl_ui_command) | what it does |
| `m_IsUse` | boolean | whether it can be used now |
| `m_IsActionOnly` | boolean | whether only its key works, and nothing can be clicked |
| `m_ActMappingType` | [E_ACTION_MAPPING_TYPE](enums.md#e_action_mapping_type) | the action of its key |
| `m_InputType` | [E_INPUT_TYPE](enums.md#e_input_type) | whether the key is pressed or held |

### BtlCycle

Something that comes again and again in a battle.

| Field | Type | |
| --- | --- | --- |
| `m_Flag` | integer | one bit for each state it has |
| `m_Wait` | integer | how many turns are left |
| `m_WaitDefault` | integer | how many turns it waits each time |
| `m_Count` | integer | how often it came |
| `m_CycleType` | [E_BTL_CYCLE_TYPE](enums.md#e_btl_cycle_type) | what it is: help, a goddess, the moon, damage by poison |

### BtlDescData

How the map asks for a battle.

| Field | Type | |
| --- | --- | --- |
| `m_EvtID` | integer | the battle of the story, by number; -1 none |
| `m_SymbolEncountType` | [E_BTL_SYMBOL_ENCOUNT](enums.md#e_btl_symbol_encount) | who touched whom: the player hit a demon, a demon came from behind |
| `m_pTargetMember` | list of Actor | the demons of the map that take part |
| `m_BGMNo` | integer | its music, by number; 0 the usual |
| `m_EncID` | integer | the battle, by number; -1 none |
| `m_OriginTransform` | [Transform](engine/values.md#transform) | where it is |
| `m_NotBattleActor` | list of Actor | what is hidden for it |
| `m_MagatsukaSpawn` | boolean | whether an Abscess sent the demons |
| `m_MagatsukaBoss` | boolean | whether it is the battle for an Abscess |
| `m_ChainEncountInfo` | [ChainEncountInfo](structs.md#chainencountinfo) | which battles can follow |
| `m_HitMapAttack` | boolean | whether the player hit the demon with the sword |
| `m_Magatsuhi` | boolean | whether a demon has Magatsuhi |
| `m_BossRushChallengeMode` | boolean | whether it is the virtual trainer's Challenge Mode |

### BtlEncData

What a battle is made of, once it runs: from [OneEncountData](structs.md#oneencountdata) or [EventEncountData](structs.md#eventencountdata).

| Field | Type | |
| --- | --- | --- |
| `m_IsForceSurpriseAtk` | boolean | whether the enemies go first for sure |
| `m_IsForcePreemptiveAtk` | boolean | whether your side goes first for sure |
| `m_IsNotEscape` | boolean | whether nobody can flee |
| `m_IsNoDeadEffect` | boolean | whether the defeated fall without an effect |
| `m_IsNoDestroyModel` | boolean | whether the defeated stay |
| `m_IsSubMission` | boolean | whether it belongs to a quest |
| `m_EnemyHPRate` | integer | the HP the enemies start with, in percent |
| `m_EndEnemyHPRate` | integer | the HP at which it ends, in percent |
| `m_IsRoomBoss` | boolean | whether it is against a boss that needs a large field of its own |
| `m_EnemyNotAutoUplifting` | boolean | from the data's field of that name |
| `m_IsSkipResult` | boolean | whether there is no result screen |
| `m_EncID` | integer | the battle's number |
| `m_EvtEncID` | integer | the number of the battle of the story |
| `m_BGMNo` | integer | its music, by number |
| `m_EncType` | [E_BTL_ENCOUNT_TYPE](enums.md#e_btl_encount_type) | what kind it is |
| `m_CheckEndLeaderDead` | integer | 1 if it ends when the leader falls |
| `m_IsBossRush` | boolean | whether it belongs to the virtual trainer |
| `m_SubLebelName` | text | the level with its place |
| `m_EnemyIDArray` | list of integer | the enemies, by their number |

### BtlGardenPointData

What the Demon Haunt needs to know of a battle. [What it does](rules/demon-haunt.md)

| Field | Type | |
| --- | --- | --- |
| `m_EvtID` | integer | the battle of the story, by number |
| `m_IsMagatsuka` | boolean | whether it was for an Abscess |
| `m_IsMagatsuhiDevil` | boolean | whether a demon had Magatsuhi |
| `m_HighestEnemyLevel` | integer | the level of the strongest enemy |

### BtlKillData

How many of a kind of demon fell in a battle.

| Field | Type | |
| --- | --- | --- |
| `m_EnemyID` | integer | the kind of demon, by number |
| `m_KillCnt` | integer | how many |

### BtlKuishibariData

Which skills that let a fighter live on have been used up in this battle.

| Field | Type | |
| --- | --- | --- |
| `m_CharType` | [E_BTL_CHAR_TYPE](enums.md#e_btl_char_type) | what the fighter is |
| `m_Id` | integer | the kind of demon, by number; -1 none |
| `m_CheckUseArray` | list of boolean | for each way in [E_KUISHIBARI_LEVEL](enums.md#e_kuishibari_level), whether it is used up |

### BtlMainCommandUIData

A line of the battle menu, of the large ones or of the small ones at the edge.

| Field | Type | |
| --- | --- | --- |
| `m_CommandType` | [E_BTL_MAIN_COMMAND_TYPE](enums.md#e_btl_main_command_type) | which one |
| `m_CommandData` | [BtlCommandUIData](structs.md#btlcommanduidata) | its button |

### BtlMoonAge

The moon in a battle.

| Field | Type | |
| --- | --- | --- |
| `m_TurnCount` | integer | turns since it last moved |
| `m_AddOK` | boolean | whether it may move |

### BtlParamData

A fighter's stats.

| Field | Type | |
| --- | --- | --- |
| `m_HP` | integer | HP; in `m_SkillParam` those it has now |
| `m_HPMax` | integer | maximum HP |
| `m_MP` | integer | MP; in `m_SkillParam` those it has now |
| `m_MPMax` | integer | maximum MP |
| `m_Str` | integer | strength |
| `m_Vit` | integer | vitality |
| `m_Mgi` | integer | magic |
| `m_Agi` | integer | agility |
| `m_Luc` | integer | luck |

### BtlParty

A fighter in a battle: what `GetBtlPartyData` of the [party](classes/BattlePartySystemComponentBase.md) gives, a copy.

| Field | Type | |
| --- | --- | --- |
| `m_Flag` | integer | its marks, a sum of bits: 1 shifted by the number in [E_BTL_PARTY_STAT](enums.md#e_btl_party_stat); the function `CheckFlag` asks for one |
| `m_Flag2` | integer | more marks, by the number in [E_BTL_PARTY_STAT2](enums.md#e_btl_party_stat2); `CheckFlag2` asks for one |
| `m_BehaviorFlag` | integer | nothing was found that sets it; 0 in the battles looked at |
| `m_PartyIndex` | integer | its place |
| `m_CounterSkill` | integer | the skill it strikes back with; -1 none |
| `m_CounterAutoSkill` | integer | the passive that made it strike back; -1 none |
| `m_PrevCounterAutoSkill` | integer | the passive that made it strike back the last time; -1 none |
| `m_AnalyzeCounterAutoSkill` | integer | that passive again, for what the player finds out about an enemy; -1 none |
| `m_PassiveReflex` | integer | the elements a passive or its nature repels, a sum of bits: 1 shifted by the number in [E_ATTRIBUTE_TYPE](enums.md#e_attribute_type) |
| `m_PassiveAbsorb` | integer | the elements it drains, in the same way |
| `m_PassiveBlock` | integer | the elements it blocks, in the same way |
| `m_KuiLevel` | [E_KUISHIBARI_LEVEL](enums.md#e_kuishibari_level) | how it lived on after the last hit that should have beaten it |
| `m_HPRate` | integer | nothing was found that sets it; 0 in the battles looked at |
| `m_DmgRate` | integer | nothing was found that sets it; 0 in the battles looked at |
| `m_GivenItemIdx` | integer | nothing was found that sets it; 0 in the battles looked at |
| `m_GivenMaka` | integer | nothing was found that sets it; 0 in the battles looked at |
| `m_ReichiPoint` | integer | an enemy's `m_Reichi` |
| `m_ActEndBy` | [E_BAD_STATUS](enums.md#e_bad_status) | the ailment that ended its turn |
| `m_CharData` | [BtlCharData](structs.md#btlchardata) | its stats, skills and affinities |
| `m_PlayerIndex` | integer | -1 for everybody in the battles looked at |
| `m_NkmIndex` | integer | a demon's number in the party's data, the `NkmIndex` other functions take; -1 for anybody else |
| `m_ActCounter` | integer | how many actions it has taken in this battle |
| `m_LocalActNum` | integer | the number of the battle's action that was its last one |
| `m_HomeTransform` | [Transform](engine/values.md#transform) | where it stands when it does nothing |
| `m_HomeTargetLocation` | [Vector](engine/values.md#vector) | the point of it that others aim at |
| `m_BAtkExtend` | number | a factor for its normal attack; 1 as usual |
| `m_TalkAngry` | boolean | nothing was found that sets it; 0 in the battles looked at |
| `m_PoisonDamageRate` | number | a factor for the HP poison takes; 0 as usual |
| `m_OffsetHitValue` | number | added to its chance to hit |
| `m_CureHPValue` | integer | the HP it gets back at its next chance |
| `m_CureMPValue` | integer | the MP it gets back at its next chance |
| `m_HPUpValue` | integer | how many HP the next healing gives beyond the maximum |
| `m_HPUpValueUI` | integer | how many HP beyond the maximum the screen shows |
| `m_BossFlag` | integer | a boss's rules, a sum of bits by the number in [E_BTL_BOSS_FLAG](enums.md#e_btl_boss_flag); `CheckBossFlag` asks for one |
| `m_BtlAnalyzeData` | [BtlAnalyzeData](structs.md#btlanalyzedata) | what the player has found out about it in this battle, for those the save does not remember |
| `m_CharmSkillID` | integer | the skill it was made to use while charmed; -1 none |
| `m_BossRushEventEncountlID` | integer | for an enemy the battle of the story, by number, not only in the virtual trainer |
| `m_StealDevilID` | integer | the demon whose affinities it took over; 0 none |
| `m_StealMagatsuhiSkill` | integer | the Magatsuhi skill it has stolen; 0 none |
| `m_DamagedHitType` | [E_BTL_DAMAGE_HIT_TYPE](enums.md#e_btl_damage_hit_type) | how the last hit on it was: normal, critical, a weakness |
| `m_DamagedValue` | integer | the HP the last action took from it; 0 again when its own turn begins |
| `m_PrevInfo` | list of [BtlPrevTurnInfo](structs.md#btlprevturninfo) | what happened to it in this turn, the one before, and so on, ten in all; a turn is one side's |
| `m_Count` | list of integer | its counters, in the order of [E_BTL_CNT](enums.md#e_btl_cnt); `GetAidCounter` gives one |
| `m_TalkCount` | list of integer | nothing was found that sets it; 0 in the battles looked at |
| `m_GivenItem` | list of integer | nothing was found that sets it; 0 in the battles looked at |
| `m_ConditionMap` | map of [E_BTL_CNT](enums.md#e_btl_cnt) to integer | the counters the screen shows as signs, with their values |
| `m_AidSide` | list of [E_BTL_SIDE](enums.md#e_btl_side) | whose turn it was when its physical attack, magic attack, evasion, defence and accuracy were changed, in that order |
| `m_StealSkill` | list of integer | the skills it has stolen; 0 none |

### BtlPrevTurnInfo

What happened to a fighter in one turn. The lists are in the order of [E_ATTRIBUTE_TYPE](enums.md#e_attribute_type).

| Field | Type | |
| --- | --- | --- |
| `m_MinusDamageNum` | integer | how often it was hit in a weakness |
| `m_RefAttrArray` | list of boolean | whether its attack with the element was repelled |
| `m_AbsAttrArray` | list of boolean | whether its attack with the element was drained |
| `m_BlockAttrArray` | list of boolean | whether its attack with the element was blocked |
| `m_AttrDamagedArray` | list of boolean | whether the element hit it |
| `m_WeakDamagedArray` | list of boolean | whether the element hit it in a weakness |

### BtlResultCharaData

What a battle did for a member of the party. Never filled.

| Field | Type | |
| --- | --- | --- |
| `m_GetExp` | integer | the experience |
| `m_PreExp` | integer | the experience before |
| `m_AfterExp` | integer | the experience after |
| `m_PrePartyData` | [BtlParty](structs.md#btlparty) | the fighter before |
| `m_AfterPartyData` | [BtlParty](structs.md#btlparty) | the fighter after |
| `m_GetSkillArr` | list of integer | new skills |
| `m_GetParamCnt` | integer | points to spend |
| `m_ActionSkillScan` | boolean | nothing was found that uses it |
| `m_IsStatusView` | boolean | nothing was found that uses it |

### BtlResultData

What a battle has brought so far. It grows with each enemy that falls.

| Field | Type | |
| --- | --- | --- |
| `m_ItemID` | list of integer | up to 10 items, by number; 0 none |
| `m_ItemCnt` | list of integer | how many of each |
| `m_Makka` | integer | the Macca |
| `m_Exp` | integer | 0 in the battles looked at: the experience is in `m_OneExp` |
| `m_MaxLevel` | integer | 0 in the battles looked at |
| `m_RecMagGauge` | integer | what it adds to the Magatsuhi gauge; 0 in the battles looked at |
| `m_OneExp` | list of integer | the experience of each enemy that fell, before the rules for levels and passives |
| `m_OneExpLevel` | list of integer | the level of each enemy that fell |

### BtlResultItemData

An item of a battle. Never filled.

| Field | Type | |
| --- | --- | --- |
| `m_ItemID` | integer | the item's number |
| `m_ItemCnt` | integer | how many |
| `m_IsNew` | boolean | whether the player had none before |

### BtlResultMakkaData

The Macca of a battle. Never filled.

| Field | Type | |
| --- | --- | --- |
| `m_PreMakka` | integer | what the player had |
| `m_GetMakka` | integer | what the battle gave |

### BtlResultMessageData

Other news of a battle. Never filled.

| Field | Type | |
| --- | --- | --- |
| `m_GetProperty` | list of integer | things the player got |
| `m_AddStorage` | integer | room gained |
| `m_AddStockSpace` | integer | places gained in the stock |

### BtlSubCommandUIData

A line of the battle menu, of the large ones or of the small ones at the edge.

| Field | Type | |
| --- | --- | --- |
| `m_CommandType` | [E_BTL_SUB_COMMAND_TYPE](enums.md#e_btl_sub_command_type) | which one |
| `m_CommandData` | [BtlCommandUIData](structs.md#btlcommanduidata) | its button |

### BtlSummonData

A demon that is called into a battle.

| Field | Type | |
| --- | --- | --- |
| `m_DevilID` | integer | the demon's number; -1 none |
| `m_PartyIndex` | integer | the fighter's place |
| `m_TaskIndex` | integer | the number of the step that brings it; -1 none |

### BtlTaskData

Values for a step of a scene. What each means depends on the kind of step; these are from a battle.

| Field | Type | |
| --- | --- | --- |
| `value8` | integer | a small number: which motion, camera or sign; for a number that rises, the sign by it ([E_BTL_UTIL_ICON_TYPE](enums.md#e_btl_util_icon_type)) |
| `value32` | integer | a number: the damage for a number that rises, the skill for its name |
| `valueF` | number | seconds, or how strong |
| `valueV` | [Vector](engine/values.md#vector) | a point or a direction |
| `flag` | boolean | whether, for steps with a choice |
| `string` | string | the name of an effect, such as `EFF_Hit` |

### BtlTaskDesc

One step of a scene in battle, such as a number that rises or a camera's move. `BattleActionTask` plays it.

| Field | Type | |
| --- | --- | --- |
| `m_Type` | [E_BTL_TASK_COM](enums.md#e_btl_task_com) | what is done |
| `m_Flag` | integer | which kind of it, by the kind of step: for a number, by [E_BTL_NUMEFF](enums.md#e_btl_numeff), whether it is HP or MP, lost or won |
| `m_LimitTime` | integer | 0 as a rule |
| `m_ActorPartyIndex` | integer | the place of who acts |
| `m_TargetPartyIndex` | integer | the place of whom it is about; -1 nobody |
| `m_TaskData` | [BtlTaskData](structs.md#btltaskdata) | values for it; what they mean depends on the kind of step |
| `m_TaskData2` | [BtlTaskData](structs.md#btltaskdata) | more values |
| `m_Transform` | [Transform](engine/values.md#transform) | where, for steps that need a place |

### BtnHelpInfo

A button and what it does, for the help at the edge of the screen.

| Field | Type | |
| --- | --- | --- |
| `MappingType` | [E_BTN_HELP_MAPPING_KEY_TYPE](enums.md#e_btn_help_mapping_key_type) | the button |
| `HelpMsg` | text | the text |

### CameraAnimationDofKey

A point in time of a camera's movement.

| Field | Type | |
| --- | --- | --- |
| `Time` | number | when, in seconds |
| `DofDistance` | number | how far away the picture is sharp, in centimetres |

### CameraAnimationFovKey

A point in time of a camera's movement.

| Field | Type | |
| --- | --- | --- |
| `Time` | number | when, in seconds |
| `FOV` | number | how wide it sees, in degrees |

### CameraAnimationLocKey

A point in time of a camera's movement.

| Field | Type | |
| --- | --- | --- |
| `Time` | number | when, in seconds |
| `Location` | [Vector](engine/values.md#vector) | where it is |

### CameraAnimationRotKey

A point in time of a camera's movement.

| Field | Type | |
| --- | --- | --- |
| `Time` | number | when, in seconds |
| `Rotation` | [Rotator](engine/values.md#rotator) | where it looks |

### CameraMapData

How the camera follows the player on a map.

| Field | Type | |
| --- | --- | --- |
| `m_MapID` | integer | the map; 0 when it uses the usual settings |
| `MapPreset` | [CameraMapPresetData](structs.md#cameramappresetdata) | the settings by the kind of map |
| `PlayerPreset` | [CameraPlayerPresetData](structs.md#cameraplayerpresetdata) | the settings by who is played |

### CameraMapPresetData

The camera's settings for a kind of map. Lengths are centimetres.

| Field | Type | |
| --- | --- | --- |
| `m_MapType` | [E_CAMERA_MAP_TYPE](enums.md#e_camera_map_type) | the kind of map |
| `m_CameraHeight` | integer | how high above the player it looks |
| `m_CameraRadius` | integer | how much room it keeps to walls |
| `m_CameraTraceSpeed` | integer | how fast it follows; 0 at once |
| `m_Camera_Narrow` | [CameraViewPresetData](structs.md#cameraviewpresetdata) | its place when the player chose the near camera |
| `m_Camera_Standard` | [CameraViewPresetData](structs.md#cameraviewpresetdata) | its place when the player chose the usual camera |
| `m_Camera_Wide` | [CameraViewPresetData](structs.md#cameraviewpresetdata) | its place when the player chose the far camera |

### CameraPlayerPresetData

How far the camera turns up and down.

| Field | Type | |
| --- | --- | --- |
| `m_PlayerType` | [E_CAMERA_PLAYER_TYPE](enums.md#e_camera_player_type) | who is played: the Nahobino, or the boy he was |
| `m_MinCameraPitch` | integer | the lowest angle, in degrees |
| `m_MaxCameraPitch` | integer | the highest angle, in degrees |

### CameraViewPresetData

A place of the camera.

| Field | Type | |
| --- | --- | --- |
| `m_CameraDistance` | integer | how far away it is, in centimetres |
| `m_CameraFOV` | integer | how wide it sees, in degrees |
| `m_CameraRootHeight` | integer | how high its arm begins, in centimetres |

### CampCommandData

A line of the camp menu.

| Field | Type | |
| --- | --- | --- |
| `m_CommandId` | [E_CAMP_COMMAND_ID](enums.md#e_camp_command_id) | which one |
| `m_Name` | text | its name |
| `m_IsHide` | boolean | whether it is missing |
| `m_OpenFlag` | name | the flag that must be set for it to show |

### CampCommonCharaData

A member of the party in the camp menus.

| Field | Type | |
| --- | --- | --- |
| `m_NkmIndex` | integer | the demon's place in the party's data |
| `m_PlayerType` | [E_PLAYER_TYPE](enums.md#e_player_type) | which of the three, for the player |

### CampItemResult

What an item used in the menu did for somebody.

| Field | Type | |
| --- | --- | --- |
| `IsUsed` | boolean | whether it did anything |
| `CureHp` | integer | how much HP and MP came back |
| `CureMp` | integer | how much HP and MP came back |
| `CureBst` | integer | which ailments it cured |
| `UpParam_HpMax` | integer | how much this rose |
| `UpParam_MpMax` | integer | how much this rose |
| `UpParam_Hp` | integer | how much this rose |
| `UpParam_Mp` | integer | how much this rose |
| `UpParam_Str` | integer | how much this rose |
| `UpParam_Vit` | integer | how much this rose |
| `UpParam_Mgi` | integer | how much this rose |
| `UpParam_Agi` | integer | how much this rose |
| `UpParam_Luc` | integer | how much this rose |
| `UpParam_GodParameter` | integer | how much Glory it gave |
| `UseCount` | integer | how many were used |
| `Tekisei` | integer | how much the potential rose |
| `LevelUp` | integer | how many levels it gave |

### CampQuestListData

A line of the list of quests.

| Field | Type | |
| --- | --- | --- |
| `QuestID` | integer | the quest's number |
| `SortID` | integer | its place in the list |
| `QuestType` | [E_MISSION_TYPE](enums.md#e_mission_type) | what kind it is |
| `ProgressState` | [E_CAMP_QUEST_PROGRESS_STATE](enums.md#e_camp_quest_progress_state) | whether it runs, can be reported, or is done |
| `IsNewIcon` | boolean | whether it has the "new" sign |
| `IsUpdateIcon` | boolean | whether it has the sign for news |

### CampSkilResult

What a skill used in the menu did for somebody.

| Field | Type | |
| --- | --- | --- |
| `IsUsed` | boolean | whether it did anything |
| `CureHp` | integer | how much HP and MP came back |
| `CureMp` | integer | how much HP and MP came back |
| `CureBst` | integer | which ailments it cured |

### ChainEncountEnemyInfo

A battle that can follow at once.

| Field | Type | |
| --- | --- | --- |
| `m_EncountID` | integer | the battle's number |
| `m_InnerSymbol` | boolean | whether the demon is close by |
| `m_Magatsuhi` | boolean | whether it has Magatsuhi |
| `m_EnemyIDList` | list of integer | its enemies, by their number |

### ChainEncountInfo

Which battles can follow at once. [The rule](rules/battle.md#another-battle-at-once)

| Field | Type | |
| --- | --- | --- |
| `m_Enable` | boolean | whether any can |
| `m_BaseRate` | integer | the base of the chance |
| `m_SymbolNum` | integer | how many demons of the map are near |
| `m_EnemyList` | list of [ChainEncountEnemyInfo](structs.md#chainencountenemyinfo) | the battles |

### CharaBlinkBlend

How fast a face goes from one shape to the next.

| Field | Type | |
| --- | --- | --- |
| `InTime` | number | seconds until it is there |
| `OutTime` | number | seconds until it is gone |

### CharaBlinkKey

A shape of eyelids or lips at one point in time.

| Field | Type | |
| --- | --- | --- |
| `Value` | [CharaBlinkValue](structs.md#charablinkvalue) | which and when |
| `Blend` | [CharaBlinkBlend](structs.md#charablinkblend) | how fast |

### CharaBlinkValue

Which shape and when.

| Field | Type | |
| --- | --- | --- |
| `Time` | number | when it begins, in seconds |
| `LidID` | [E_CHARA_LID_ID](enums.md#e_chara_lid_id) | the shape of the eyelids |
| `Duration` | number | for how many seconds |

### CharaExpression

An expression of a face.

| Field | Type | |
| --- | --- | --- |
| `Animation` | AnimSequenceBase | the animation |
| `BlendTime` | number | seconds until it is there |
| `LidParam` | [CharaExpressionLidParam](structs.md#charaexpressionlidparam) | how it blinks meanwhile |
| `LipParam` | [CharaExpressionLipParam](structs.md#charaexpressionlipparam) | how the lips move meanwhile |
| `BrowParam` | [CharaExpressionEx](structs.md#charaexpressionex) | a picture over the brows, the mouth or the nose |
| `MouthParam` | [CharaExpressionEx](structs.md#charaexpressionex) | a picture over the brows, the mouth or the nose |
| `NoseParam` | [CharaExpressionEx](structs.md#charaexpressionex) | a picture over the brows, the mouth or the nose |

### CharaExpressionEx

A picture over a part of the face.

| Field | Type | |
| --- | --- | --- |
| `Texture` | Texture | the picture |
| `OpacityL` | number | how strongly it shows on the left and right |
| `OpacityR` | number | how strongly it shows on the left and right |

### CharaExpressionLidParam

How an expression blinks.

| Field | Type | |
| --- | --- | --- |
| `LidTableIndex` | integer | which list of eyelids it uses |

### CharaExpressionLipParam

How the lips move in an expression.

| Field | Type | |
| --- | --- | --- |
| `LipTableIndex` | integer | which list of lips it uses |
| `LipScale` | number | how strongly the lips move |
| `ExpressionScale` | number | how much of the expression stays meanwhile |

### CharaLidTable

The animations of eyelids or lips.

| Field | Type | |
| --- | --- | --- |
| `Map` | map of [E_CHARA_LID_ID](enums.md#e_chara_lid_id) to name | for each shape the name of its animation |

### CharaLipSyncBlend

How fast a face goes from one shape to the next.

| Field | Type | |
| --- | --- | --- |
| `InTime` | number | seconds until it is there |
| `OutTime` | number | seconds until it is gone |

### CharaLipSyncKey

A shape of eyelids or lips at one point in time.

| Field | Type | |
| --- | --- | --- |
| `Value` | [CharaLipSyncValue](structs.md#charalipsyncvalue) | which and when |
| `Blend` | [CharaLipSyncBlend](structs.md#charalipsyncblend) | how fast |

### CharaLipSyncValue

Which shape and when.

| Field | Type | |
| --- | --- | --- |
| `Time` | number | when it begins, in seconds |
| `LipID` | [E_CHARA_LIP_ID](enums.md#e_chara_lip_id) | the shape of the lips, by the vowel |
| `Duration` | number | for how many seconds |

### CharaLipTable

The animations of eyelids or lips.

| Field | Type | |
| --- | --- | --- |
| `Map` | map of [E_CHARA_LIP_ID](enums.md#e_chara_lip_id) to name | for each shape the name of its animation |

### CharaMotion

The animations of a movement.

| Field | Type | |
| --- | --- | --- |
| `AnimationDefault` | AnimSequenceBase | the one it begins with |
| `AnimationLoop` | AnimSequenceBase | the one that repeats after it |
| `BlendTime` | number | seconds until it is there |

### CharaMotionOverrideBlendTime

How long other movements take to go over into one.

| Field | Type | |
| --- | --- | --- |
| `OverrideBlendTime` | map of [E_CHARA_MOTION_ID](enums.md#e_chara_motion_id) to number | for the movement before, the seconds |

### CharaPanelBaseData

What the panel of a fighter or a member of the party shows.

| Field | Type | |
| --- | --- | --- |
| `m_HP` | integer | HP and most HP |
| `m_HPMax` | integer | HP and most HP |
| `m_HPParam` | integer | the HP it counts towards |
| `m_HPAnimeCount` | integer | the step of the running count and how many there are, by its name |
| `m_HPAnimeFrameCount` | integer | the step of the running count and how many there are, by its name |
| `m_MP` | integer | MP and most MP |
| `m_MPMax` | integer | MP and most MP |
| `m_MPParam` | integer | the MP it counts towards |
| `m_MPAnimeCount` | integer | the same steps for MP |
| `m_MPAnimeFrameCount` | integer | the same steps for MP |
| `m_NameText` | text | the name |
| `m_RaceText` | text | the race |
| `m_charatype` | integer | whether it is a player, a demon or an enemy |
| `m_PartyIndex` | integer | the place in the party |
| `m_StockIndex` | integer | the place in the stock |

### CharaPanelData

What a panel of a member of the party shows, as `smtvv.camp_party.CreateCharaPanelList` makes it.

| Field | Type | |
| --- | --- | --- |
| `m_Name` | text | the name |
| `m_Level` | integer | the level |
| `m_HP` | integer | what they have |
| `m_HPMax` | integer | the maximum |
| `m_MP` | integer | what they have |
| `m_MPMax` | integer | the maximum |
| `m_BadStatus` | integer | the ailments, as in [NkmData](structs.md#nkmdata) |
| `m_ParamPoint` | integer | points for stats that are left to give; only the Nahobino has them |
| `m_DevilID` | integer | the demon's number, 0 for the Nahobino |
| `m_NkmIndex` | integer | the place in the party's data, 99 for the Nahobino, -1 for nobody |
| `m_IsPlayer` | boolean | whether it is the Nahobino |
| `m_PlayerType` | [E_PLAYER_TYPE](enums.md#e_player_type) | which of the three; it counts only with `m_IsPlayer` |
| `m_IsParty` | boolean | whether they are among the four who fight |
| `m_IsEmpty` | boolean | whether the place is empty |
| `m_IsSummon` | boolean | how the panel is drawn: called, lost, aimed at, used, not to be chosen. Read from the names; false in every panel looked at |
| `m_IsStray` | boolean | how the panel is drawn: called, lost, aimed at, used, not to be chosen. Read from the names; false in every panel looked at |
| `m_IsTarget` | boolean | how the panel is drawn: called, lost, aimed at, used, not to be chosen. Read from the names; false in every panel looked at |
| `m_IsUse` | boolean | how the panel is drawn: called, lost, aimed at, used, not to be chosen. Read from the names; false in every panel looked at |
| `m_IsNoSel` | boolean | how the panel is drawn: called, lost, aimed at, used, not to be chosen. Read from the names; false in every panel looked at |
| `m_CureHp` | integer | HP and MP somebody would get, and MP it would cost, while a skill or an item is chosen |
| `m_CureMp` | integer | HP and MP somebody would get, and MP it would cost, while a skill or an item is chosen |
| `m_CostMp` | integer | HP and MP somebody would get, and MP it would cost, while a skill or an item is chosen |

### CharaStampEffect

What a step does on one kind of ground.

| Field | Type | |
| --- | --- | --- |
| `Particles` | [CharaStampEffect_Particle](structs.md#charastampeffect_particle) | its dust |
| `Sounds` | [CharaStampEffect_Sound](structs.md#charastampeffect_sound) | its sounds |
| `Prints` | [CharaStampEffect_Print](structs.md#charastampeffect_print) | the print it leaves |

### CharaStampEffect_Particle

The dust or the sounds of each kind of step.

| Field | Type | |
| --- | --- | --- |
| `Walk` | ParticleSystem | for walking, running and dashing |
| `Run` | ParticleSystem | for walking, running and dashing |
| `Dash` | ParticleSystem | for walking, running and dashing |
| `LandingLow` | ParticleSystem | for landing from low and from high |
| `LandingHigh` | ParticleSystem | for landing from low and from high |
| `SlideLoop` | ParticleSystem | while it goes on |
| `Turn` | ParticleSystem | for a sharp turn |

### CharaStampEffect_Print

The print a step leaves.

| Field | Type | |
| --- | --- | --- |
| `Material` | MaterialInterface | its picture |
| `Scale` | number | its size |

### CharaStampEffect_Sound

The dust or the sounds of each kind of step.

| Field | Type | |
| --- | --- | --- |
| `Walk` | SoundAtomCue | for walking, running and dashing |
| `Run` | SoundAtomCue | for walking, running and dashing |
| `Dash` | SoundAtomCue | for walking, running and dashing |
| `LandingLow` | SoundAtomCue | for landing from low and from high |
| `LandingHigh` | SoundAtomCue | for landing from low and from high |
| `SlideStart` | SoundAtomCue | as a slide begins |
| `SlideLoop` | SoundAtomCue | while it goes on |
| `Turn` | SoundAtomCue | for a sharp turn |

### CharData

The Nahobino, the human or Aogami, as `smtvv.party_data.GetPlayerData` gives it: a copy.

| Field | Type | |
| --- | --- | --- |
| `m_NaturalParam` | [AbilData](structs.md#abildata) | the stats from levels and the points you gave |
| `m_BuildParam` | [AbilData](structs.md#abildata) | what Incense and Balms added to them |
| `m_FortifyParam` | [AbilData](structs.md#abildata) | the stats with everything outside a battle |
| `m_GlobalFlag` | integer | a sum: 4 they fight |
| `m_HP` | integer | what they have now |
| `m_MP` | integer | what they have now |
| `m_Exp` | integer | the experience [since the last level](rules/level-up.md#what-a-level-costs) |
| `m_BadStatus` | integer | their ailments, as in [NkmData](structs.md#nkmdata) |
| `m_Level` | integer | the level |
| `m_ParamPoint` | integer | points for stats that are left to give |
| `m_Name` | string | the first name |
| `m_FamilyName` | string | the family name |
| `m_GivenName` | string | the first name |
| `m_FullName` | string | both names |
| `m_PlayerType` | [E_PLAYER_TYPE](enums.md#e_player_type) | which of the three this is |
| `m_SkillSlotNum` | integer | as in [NkmData](structs.md#nkmdata) |
| `m_AutoSkillSlotNum` | integer | as in [NkmData](structs.md#nkmdata) |
| `m_Skill` | list of [LearnSkill](structs.md#learnskill) | as in [NkmData](structs.md#nkmdata) |
| `m_AutoSkill` | list of [LearnSkill](structs.md#learnskill) | as in [NkmData](structs.md#nkmdata) |
| `m_DefenceAishou` | list of integer | the affinities, in the order of [DevilBaseData](structs.md#devilbasedata) |
| `m_FortifyDefenceAishou` | list of integer | the affinities with Essences and passive skills |
| `m_SkillTekisei` | list of integer | the potentials, in the order of [DevilBaseData](structs.md#devilbasedata) |
| `m_BuildSkillTekisei` | list of integer | how much sutras raised each |
| `m_FortifySkillTekisei` | list of integer | the potentials with everything |
| `m_UniqueSkill` | integer | the Innate Skill, by number |

### CoasterSaveBuffer

How much room a map has in the save for its Magatsu Rails.

| Field | Type | |
| --- | --- | --- |
| `m_MapID` | integer | the map; 0 for an unused row |
| `m_Buffer` | integer | for how many there is room |

### CreateModeDevilData

A script cannot read what is in it.

### CreateModeDevilRate

A script cannot read what is in it.

### CustomSplinePoint

A point of a line in space.

| Field | Type | |
| --- | --- | --- |
| `m_Position` | [Vector](engine/values.md#vector) | where it is |
| `m_ArriveTangent` | [Vector](engine/values.md#vector) | how the line comes in |
| `m_LeaveTangent` | [Vector](engine/values.md#vector) | how it goes on |
| `m_Rotation` | [Rotator](engine/values.md#rotator) | how something on the line is turned there |
| `m_Type` | [ESplinePointType](engine/values.md#esplinepointtype) | whether the line is straight or curved there |

### DaathMeshPlacerSplineMeshData

A mesh the makers' tool sets along a line.

| Field | Type | |
| --- | --- | --- |
| `Mesh` | StaticMesh | the mesh |
| `RotationOffset` | [Rotator](engine/values.md#rotator) | how it is turned |
| `Scale` | number | its size |
| `bStepCollision` | boolean | whether the player can walk up on it |

### DaathSplineMeshData

A mesh that is bent along a line.

| Field | Type | |
| --- | --- | --- |
| `Mesh` | StaticMesh | the mesh |
| `ForwardAxis` | [ESplineMeshAxis](engine/values.md#esplinemeshaxis) | which of its axes goes along the line |
| `bReverseAxis` | boolean | whether the other way round |
| `Offset` | number | how far it is moved |

### DebugBattleTaskInfo

A step of a scene as the makers' log would show it; nothing in the retail game shows it.

| Field | Type | |
| --- | --- | --- |
| `PecID` | integer | the step's number |
| `Step` | integer | how far it is |
| `UpdateTimes` | integer | for how many frames it has run |
| `ElapsedTime` | number | for how many seconds it has run |
| `isTerminal` | boolean | whether it is over |
| `Memo` | string | a word about it |
| `WaitTaskList` | list of integer | the steps it waits for |
| `Desc` | [BtlTaskDesc](structs.md#btltaskdesc) | the step |

### DebugMenuItemData

A line of the makers' test menu.

| Field | Type | |
| --- | --- | --- |
| `ItemId` | integer | its number |
| `pageId` | integer | its page |
| `Name` | name | its name |
| `pathName` | string | its path in the menu |
| `pathName_Name` | name | its path in the menu |
| `dispName` | string | the text it shows |
| `Type` | [E_D_MENU_TYPE](enums.md#e_d_menu_type) | whether it is a switch, a number, a list, a page or calls something |
| `data01` | integer | its numbers: by its name the value, the least and the most |
| `data02` | integer | its numbers: by its name the value, the least and the most |
| `data03` | integer | its numbers: by its name the value, the least and the most |
| `bData01` | boolean | whether its switch is on |
| `funcBaseObj` | class of DebugFuncBaseObj | the class whose function it calls |
| `dataText` | string | its text |
| `dataArrText` | list of string | the texts of its list |
| `nameChangeType` | [E_D_MENU_NAME_CHANGE_TYPE](enums.md#e_d_menu_name_change_type) | whether its text is a name of a skill, an item or a demon for its number, and the class that finds it |
| `nameChangeObj` | class of DebugMenuNameChangeBaseObj | whether its text is a name of a skill, an item or a demon for its number, and the class that finds it |
| `isLock` | boolean | whether it cannot be changed |
| `isNoLimit` | boolean | whether its number has no end |

### DebugMenuItemDataParam

What is given to make such a line.

| Field | Type | |
| --- | --- | --- |
| `Param` | integer | its number, the least and the most |
| `Min` | integer | its number, the least and the most |
| `Max` | integer | its number, the least and the most |
| `bRet` | boolean | whether its switch is on |
| `Text` | string | its text |
| `arrText` | list of string | the texts of its list |
| `nameChangeType` | [E_D_MENU_NAME_CHANGE_TYPE](enums.md#e_d_menu_name_change_type) | whether its text is a name for its number, and the class that finds it |
| `nameChangeObj` | class of DebugMenuNameChangeBaseObj | whether its text is a name for its number, and the class that finds it |
| `funcBaseObj` | class of DebugFuncBaseObj | the class whose function it calls |
| `isEndDelete` | boolean | whether it goes when the map ends |
| `isBtlEndDelete` | boolean | whether it goes when the battle ends |
| `dispName` | string | the text it shows |
| `NoLimit` | boolean | whether its number has no end |

### DebugMenuNameChangeObj

What finds a name for a number in the makers' test menu.

| Field | Type | |
| --- | --- | --- |
| `obj` | class of DebugMenuNameChangeBaseObj | its class |

### DebugMenuPageData

A page of the makers' test menu.

| Field | Type | |
| --- | --- | --- |
| `pageId` | integer | its number |
| `Name` | name | its name |
| `pathName` | name | its path in the menu |
| `itemNum` | integer | how many lines it has |

### DevilAssetTable_Raw

Where a demon's files are, a row of the table.

| Field | Type | |
| --- | --- | --- |
| `DevilID` | integer | the demon's number |
| `ClassAssetID` | class of Object | its Blueprint |
| `PlayerBaseAssetID` | class of Object | the Blueprint you walk with as this demon |
| `DMAssetID` | Object | what fades its materials |
| `DevilPostData` | [DevilPosData_Raw](structs.md#devilposdata_raw) | the places around it, as `DevilPosData` |

### DevilAttrType

An alignment, in two parts.

| Field | Type | |
| --- | --- | --- |
| `m_Attr1` | integer | 1 neutral, 2 light, 3 dark; 0 any |
| `m_Attr2` | integer | 1 neutral, 4 law, 5 chaos; 0 any |

### DevilBaseData

What a kind of demon is in your party, as `smtvv.devil_data.GetDevilBaseData` gives it: a copy. As an enemy it is an [EnemyData](structs.md#enemydata). Where a field is said to be the same in every demon, whether anything reads it is not known.

| Field | Type | |
| --- | --- | --- |
| `m_Id` | integer | the demon's number |
| `m_CharacterNameIndex` | integer | whose name it has, by number; many kinds share one, such as those of a boss |
| `m_Group` | integer | its race, by its number in [E_GROUP_ID](enums.md#e_group_id) |
| `m_Weapon` | integer | 1 if it has a weapon, a sting, a bite or claws. Meant for skills that need one; no skill of the game asks for it |
| `m_Physical` | integer | 1 in every demon |
| `m_Needle` | integer | 1 if it has a weapon, a sting, a bite or claws. Meant for skills that need one; no skill of the game asks for it |
| `m_Bite` | integer | 1 if it has a weapon, a sting, a bite or claws. Meant for skills that need one; no skill of the game asks for it |
| `m_Claw` | integer | 1 if it has a weapon, a sting, a bite or claws. Meant for skills that need one; no skill of the game asks for it |
| `m_Magic` | integer | 1 in every demon |
| `m_Attr1` | integer | the first half of its alignment: 1 neutral, 2 light, 3 dark |
| `m_Attr2` | integer | the second half: 1 neutral, 4 law, 5 chaos |
| `m_IsGuest` | integer | who the guest is: 1 Atsuta, 2 Dazai, 3 Tao, 4 Yoko, 5 the Demi-fiend; 0 no guest |
| `m_JoinAssumptionLevel` | integer | the level a guest is made for when joining; 0 for all others |
| `m_Lv` | integer | the level it starts with |
| `m_Nakama` | integer | 1 if it can be in the party |
| `m_AtkTarget` | integer | whom its normal attack hits: 0 one enemy, 1 all of them. Only Yamata-no-Orochi has 1 |
| `m_AtkNum` | integer | how often its normal attack hits at least; 1 in every demon |
| `m_AtkNumMax` | integer | how often it hits at most; 1 in every demon |
| `m_AtkAttr` | integer | the element of its normal attack; 0, physical, in every demon |
| `m_HitRate` | integer | the chance of its normal attack to hit, in percent |
| `m_AddBst` | integer | an ailment its normal attack causes; 0 in every demon |
| `m_AddHitRate` | integer | 5 in nearly every demon; what it does is not known |
| `m_AtkCoe` | integer | the power of its normal attack in percent; 100 in every demon |
| `m_StanHP` | integer | 70 in every demon; what it does is not known |
| `m_WaitRev` | integer | 100 in every demon |
| `m_DevilDescDevilID` | integer | the demon whose description it shows; 0 its own |
| `m_HP` | integer | the maximum HP it starts with |
| `m_MP` | integer | the maximum MP it starts with |
| `m_HPPlus` | integer | how fast its maximum HP [grow with its level](rules/level-up.md#hp-and-mp) |
| `m_MPPlus` | integer | how fast its maximum MP grow with its level |
| `m_Str` | integer | the stat it starts with |
| `m_Vit` | integer | the stat it starts with |
| `m_Mgi` | integer | the stat it starts with |
| `m_Agi` | integer | the stat it starts with |
| `m_Luc` | integer | the stat it starts with |
| `m_StrUp` | integer | how likely [this stat grows when it gains a level](rules/level-up.md#a-demons-stats), against the other four |
| `m_VitUp` | integer | how likely [this stat grows when it gains a level](rules/level-up.md#a-demons-stats), against the other four |
| `m_MgiUp` | integer | how likely [this stat grows when it gains a level](rules/level-up.md#a-demons-stats), against the other four |
| `m_AgiUp` | integer | how likely [this stat grows when it gains a level](rules/level-up.md#a-demons-stats), against the other four |
| `m_LucUp` | integer | how likely [this stat grows when it gains a level](rules/level-up.md#a-demons-stats), against the other four |
| `m_GiftEv` | integer | 5, 10 or 11; what it does is not known. [What the chance of a gift is](rules/level-up.md#a-gift) |
| `m_GiftType` | integer | which group of items it can [give you when it gains a level](rules/level-up.md#a-gift) |
| `m_UniteLimit` | integer | 1 if only a special fusion makes it, or none |
| `m_AccidentLimit` | integer | 1 if a fusion accident never makes it |
| `m_TalkType` | integer | how it talks, by its number in [E_TALK_TONE_TYPE](enums.md#e_talk_tone_type) |
| `m_ReplacementTalkType` | integer | how it talks where its own way has no words, by its number in [E_TALK_TONE_TYPE](enums.md#e_talk_tone_type) |
| `m_NonTalkType` | integer | 0 in every demon |
| `m_NoritoVoice` | integer | 0 in every demon |
| `m_VoiceType` | integer | 0 in every demon |
| `m_BadVoice` | integer | 0 in every demon |
| `m_CriticalAddValue` | integer | added to its chance of a critical hit, in percent; 0 in every demon |
| `m_BibleFromSummonCanNot` | integer | 1 if the Compendium cannot summon it |
| `m_EventLimit` | integer | the event flag that must be set before you can fuse it; 0 none |
| `m_DicParam` | integer | a factor of its price in the Compendium, in percent |
| `m_SkillSlotNum` | integer | 4 in every demon |
| `m_AutoSkillSlotNum` | integer | 0 in every demon |
| `m_Skill` | list of integer | up to 8 skills it starts with, by number |
| `m_AutoSkill` | list of integer | up to 4 automatic skills it starts with; none in every demon, they are in `m_Skill` |
| `m_UniqueSkill` | integer | its Innate Skill, by number |
| `m_AddGetSkill` | list of [AddGetSkill](structs.md#addgetskill) | up to 8 skills it learns, each with the level |
| `m_AddGetAutoSkill` | list of [AddGetSkill](structs.md#addgetskill) | up to 4 automatic skills it learns; none in every demon |
| `m_DefenceAishou` | list of integer | how much of the damage it takes from each element, and how likely each ailment is, in percent: the places are the numbers of [E_ATTRIBUTE_TYPE](enums.md#e_attribute_type) + 1. 100 is normal, more is a weakness, less resists, 0 blocks, 999 repels, 1000 drains; 900 is drawn anew for each battle |
| `m_SkillTekisei` | list of integer | its potentials, -9 to 9: the places are the numbers of [E_SKILL_TEKISEI_CATEGORY](enums.md#e_skill_tekisei_category) + 1 |
| `m_NotDeleteFlag` | integer | the event flag that keeps it from being dismissed; 511 for Tao, 512 for Yoko |
| `m_AntiNotDeleteFlag` | integer | the event flag that lets it be dismissed again; 0 in every demon |
| `m_PopLocationLabelOldRoute1` | integer | where it is found in the Canon of Creation: the area |
| `m_PopLocationLabelOldRoute2` | integer | where it is found in the Canon of Creation: the place |
| `m_PopLocationLabelNewRoute1` | integer | where it is found in the Canon of Vengeance: the area |
| `m_PopLocationLabelNewRoute2` | integer | where it is found in the Canon of Vengeance: the place |

### DevilPosData_Raw

How much room a kind of demon needs in a battle.

| Field | Type | |
| --- | --- | --- |
| `ValidArea` | integer | how many squares it takes, of the 25 below |
| `VerticalMax` | integer | how many squares it takes side by side |
| `HorizontalMax` | integer | a number from 4 to 9; what it counts is not known |
| `TallMax` | integer | how high it is |
| `PostChip` | list of integer | how high it is in each of those squares |

### DevilVoiceContainer

The voices of one demon.

| Field | Type | |
| --- | --- | --- |
| `VoiceMap` | map of [EDevilVoiceType](enums.md#edevilvoicetype) to SoundAtomCue | for each kind of voice the sound |

### DG_RoomRotatorDynamicActor

A script cannot read what is in it.

### DlcSubIdTableData_One

Another number of an extra.

| Field | Type | |
| --- | --- | --- |
| `NameTag` | name | the extra's name in the game |

### DlcTableData_One

An extra of the game.

| Field | Type | |
| --- | --- | --- |
| `SaveId` | integer | its number in the save |
| `NameTag` | name | its name in the game, such as `cheat_money` |
| `PlatformContentId` | integer | its number on a console |
| `StoreID` | name | its number in Microsoft's shop |
| `AppID` | integer | its number on Steam |
| `bEnableContent` | boolean | whether it is there and can be used |

### EnableCheckFontData

The fonts that are asked whether they have a letter.

| Field | Type | |
| --- | --- | --- |
| `FontObject_1` | Object | fonts |
| `FontObject_2` | Object | fonts |
| `FontObject_3` | Object | fonts |
| `FontObject_4` | Object | fonts |
| `FontObject_5` | Object | fonts |

### EnableCheckGamertagFontData

The fonts that are asked whether they have a letter.

| Field | Type | |
| --- | --- | --- |
| `FontObject` | Object | the font |

### EndureWeakData

A resistance on the status screen. Nothing fills it in the retail game.

| Field | Type | |
| --- | --- | --- |
| `m_Endure` | integer | by its name what it resists and where it is weak |
| `m_Weak` | integer | by its name what it resists and where it is weak |

### EnemyData

What a kind of demon is as an enemy, as `smtvv.devil_data.GetEnemyBaseData` gives it: a copy. In your party it is a [DevilBaseData](structs.md#devilbasedata).

| Field | Type | |
| --- | --- | --- |
| `m_Id` | integer | the demon's number |
| `m_Lv` | integer | its level |
| `m_HP` | integer | its HP |
| `m_MP` | integer | its MP, which its skills do not use up |
| `m_Str` | integer | this stat |
| `m_Vit` | integer | this stat |
| `m_Mgi` | integer | this stat |
| `m_Agi` | integer | this stat |
| `m_Luc` | integer | this stat |
| `m_DispAnalyze` | integer | 0 or 1 for most, 2 for the parts of Ishtar, 3 for the Thunder Bits; what it does is not known |
| `m_IsNoBegLife` | integer | 1 if it never begs for its life |
| `m_EnableScout` | integer | 1 if it can join you |
| `m_IsNoMercyTalk` | integer | 1 if it never offers to let you go |
| `m_IsBusinessRare` | integer | 0 in every demon |
| `m_IsFriendTalk` | integer | 1 if it talks to you when you have one of its kind |
| `m_MoonTemper` | [E_TALK_MOON_TEMPER_DATA](enums.md#e_talk_moon_temper_data) | how the moon changes its mood; `NONE` in every demon |
| `m_IsBoss` | integer | 1 for a boss |
| `m_RandAishou` | integer | 1 if its resistances are drawn anew for each battle, as the Mitama's are |
| `m_PressNum` | integer | how many Press Turn icons it brings: 1, a boss 2 to 8 |
| `m_ActNum` | integer | 2 for 15 bosses, such as the Fiends, 1 for all others; what it does is not known |
| `m_AtkTarget` | integer | whom its normal attack hits: 0 one, 1 all. Only Yamata-no-Orochi has 1 |
| `m_AtkNum` | integer | how often its normal attack hits at least; 1 in every demon |
| `m_AtkNumMax` | integer | how often it hits at most; 1 in every demon |
| `m_AtkAttr` | integer | the element of its normal attack; 0, physical, in every demon |
| `m_HitRate` | integer | the chance of its normal attack to hit, in percent; 98 in every demon |
| `m_AddBst` | integer | an ailment its normal attack causes; 0 in every demon |
| `m_AddHitRate` | integer | 5 in every demon; what it does is not known |
| `m_AtkCoe` | integer | the power of its normal attack in percent |
| `m_StanHP` | integer | 50 to 450, 100 for most; what it does is not known |
| `m_AddMagatushiSkill` | integer | the Magatsuhi skill it uses in place of its race's; 0 none |
| `m_DefenceAishouRootDevilID` | integer | the demon it was before: what you know of that one's resistances counts for it. For bosses that change their form |
| `m_Exp` | integer | the experience it gives |
| `m_Macca` | integer | the Macca it gives |
| `m_Reichi` | integer | 0 to 350; what it does is not known |
| `m_AIID` | integer | who decides its turns: the number of the Blueprint `BtlAI_e<number>`. [What common demons do](rules/battle.md#what-an-enemy-does) |
| `m_ModelID` | integer | 0 in every demon |
| `m_AnalizeID` | integer | the demon whose page the analysis shows; 0 its own |
| `m_AcquaintanceID` | integer | a demon it knows, such as Jack Frost for Jack-o'-Lantern; 0 none |
| `m_WorshipHealRate` | integer | 10 in every demon |
| `m_BlackmailRate` | integer | 10 in every demon |
| `m_CriticalAddValue` | integer | added to its chance of a critical hit, in percent |
| `m_DeathAddPerc` | integer | how much of the chance to be defeated at once reaches it, in percent; 0 for most bosses |
| `m_ItemDrop` | list of [ItemDrop](structs.md#itemdrop) | the three items it can leave |
| `m_Skill` | list of integer | up to 8 skills, by number |
| `m_AutoSkill` | list of integer | up to 4 automatic skills; none in every demon |
| `m_UniqueSkill` | integer | its Innate Skill, by number |
| `m_DefenceAishou` | list of integer | how much of the damage it takes from each element, and how likely each ailment is, in percent, as in [DevilBaseData](structs.md#devilbasedata) |
| `m_SkillTekisei` | list of integer | its potentials, as in [DevilBaseData](structs.md#devilbasedata) |
| `m_SymbolScaleType` | integer | how large it is on the map: 0 for most, 1 to 4 for some |
| `m_QuizChoices` | list of integer | the three demons of its question "Who am I?", by number; the first is right |

### EventEncountData

A battle of the story, as `smtvv.event_encount_data.GetEvtEncountData` gives it.

| Field | Type | |
| --- | --- | --- |
| `m_EncountID` | integer | the battle's number |
| `m_RenzokuEncountID` | integer | the battle of the story that follows at once; 0 none |
| `m_EndEnemyHPRate` | integer | 0 in every battle |
| `m_EventType` | [E_EVT_ENCOUNT_TYPE](enums.md#e_evt_encount_type) | what kind it is: `ROOM_BOSS` for a boss that needs a large field of its own |
| `m_BattleFieldID` | integer | the place it is fought at; 0 where the party stands |
| `NoDeadEffect` | integer | 0 in every battle |
| `NoDestroyMdl` | integer | 0 in every battle |
| `m_EnemyHPRate` | integer | 0 in every battle |
| `m_SkipResult` | integer | 0 in every battle |
| `InvalidEscape` | integer | 1 if nobody can flee |
| `m_EnemyNotAutoUplifting` | integer | 1 for 16 battles; what it does is not known |
| `m_BgmID` | integer | its music, by number; 0 and 255 leave it to the game |
| `m_OverrideBgmID` | integer | 0 in every battle |
| `m_PreAttack` | integer | who goes first: 1 the enemies, 2 your side, 3 as somebody touched somebody on the map, 0 drawn |
| `m_Pat` | integer | how everybody stands, as the row of the table `EventEncountPostDataTable`; 0 as usual |
| `m_SymbolId` | integer | the demon you see before it |
| `m_CheckEndLeaderDead` | integer | 1 if it ends when the leader falls |
| `m_WinCond` | list of [EvtBtlWinCond](structs.md#evtbtlwincond) | up to 3 other ways to win; none in every battle |
| `m_EnemyID` | list of integer | up to 8 enemies, by their number; 0 none |
| `m_AfterEventID` | integer | the event that follows; 0 none |
| `m_GardenPointType` | integer | how much it counts [in the Demon Haunt](rules/demon-haunt.md): 1 as a battle, 2 as a big one, 0 not at all |
| `m_IsBossRush` | integer | 1 if it belongs to the virtual trainer |
| `m_BossRushExpRate` | integer | how much of the experience the virtual trainer gives, in percent |
| `m_BossRushMakkaRate` | integer | how much of the Macca the virtual trainer gives, in percent |
| `m_SubLevelName` | text | the level with its place, such as `Boss/LV_BattleBoss_Surt`; empty for none |

### EvtBtlWinCond

A special way to win a battle of the story, which `BattleMain` still asks for (`CheckBattleEnd`). No battle has one.

| Field | Type | |
| --- | --- | --- |
| `m_Cond` | [E_EVTBTL_WIN_COND](enums.md#e_evtbtl_win_cond) | what it takes: the leader beaten, or somebody beaten within some turns; `NONE` in every battle |
| `m_Value` | integer | its numbers; 0 in every battle |
| `m_Type` | integer | its numbers; 0 in every battle |

### FacialAnimationPreset_EVT01_PresetData

The glow at the edge of a face.

| Field | Type | |
| --- | --- | --- |
| `bFresnelColor_Enable` | boolean | whether the scene sets this value |
| `FresnelColor` | [LinearColor](engine/values.md#linearcolor) | its colour |
| `bFresnelContrast_Enable` | boolean | whether the scene sets this value |
| `FresnelContrast` | number | how hard its edge is |
| `bFresnelRange_Enable` | boolean | whether the scene sets this value |
| `FresnelRange` | number | how far it reaches |

### FacialAnimationPreset_EVT02_PresetData

The outline of a face.

| Field | Type | |
| --- | --- | --- |
| `bSilhouetteColor_Enable` | boolean | whether the scene sets it |
| `SilhouetteColor` | [LinearColor](engine/values.md#linearcolor) | its colour |

### FacialAnimationPreset_EVT03_PresetData

A light on a face.

| Field | Type | |
| --- | --- | --- |
| `bLightPositionA_Enable` | boolean | whether the scene sets this value |
| `LightPositionA` | [LinearColor](engine/values.md#linearcolor) | where it comes from |
| `bLightColorA_Enable` | boolean | whether the scene sets this value |
| `LightColorA` | [LinearColor](engine/values.md#linearcolor) | its colour |
| `bLightContrastA_Enable` | boolean | whether the scene sets this value |
| `LightContrastA` | number | how hard its edge is |
| `bLightRadiusA_Enable` | boolean | whether the scene sets this value |
| `LightRadiusA` | number | how large it is |
| `bLightRangeA_Enable` | boolean | whether the scene sets this value |
| `LightRangeA` | number | how far it reaches |

### FacialAnimationPreset_EVT04_PresetData

A light on a face.

| Field | Type | |
| --- | --- | --- |
| `bLightPositionB_Enable` | boolean | whether the scene sets this value |
| `LightPositionB` | [LinearColor](engine/values.md#linearcolor) | where it comes from |
| `bLightColorB_Enable` | boolean | whether the scene sets this value |
| `LightColorB` | [LinearColor](engine/values.md#linearcolor) | its colour |
| `bLightContrastB_Enable` | boolean | whether the scene sets this value |
| `LightContrastB` | number | how hard its edge is |
| `bLightRadiusB_Enable` | boolean | whether the scene sets this value |
| `LightRadiusB` | number | how large it is |
| `bLightRangeB_Enable` | boolean | whether the scene sets this value |
| `LightRangeB` | number | how far it reaches |

### FacialAnimationPreset_EVT05_PresetData

The shadow on a face.

| Field | Type | |
| --- | --- | --- |
| `bShadowColor_Enable` | boolean | whether the scene sets it |
| `ShadowColor` | [LinearColor](engine/values.md#linearcolor) | its colour |

### FacialAnimationPreset_EVT06_PresetData

A picture over a face.

| Field | Type | |
| --- | --- | --- |
| `bMaskTextureA_Enable` | boolean | whether the scene sets this value |
| `MaskTextureA` | Texture | the picture, which says where the colours go |
| `bAddColorA_Enable` | boolean | whether the scene sets this value |
| `AddColorA` | [LinearColor](engine/values.md#linearcolor) | the colour it adds |
| `bMultiplyColorA_Enable` | boolean | whether the scene sets this value |
| `MultiplyColorA` | [LinearColor](engine/values.md#linearcolor) | the colour it multiplies with |
| `bNumA_Enable` | boolean | whether the scene sets this value |
| `NumA` | number | how often the picture repeats, by its name |
| `bUpositionA_Enable` | boolean | whether the scene sets this value |
| `UpositionA` | number | how far it is moved to the side and up |
| `bVpositionA_Enable` | boolean | whether the scene sets this value |
| `VpositionA` | number | how far it is moved to the side and up |

### FacialAnimationPreset_EVT07_PresetData

A picture over a face.

| Field | Type | |
| --- | --- | --- |
| `bMaskTextureB_Enable` | boolean | whether the scene sets this value |
| `MaskTextureB` | Texture | the picture, which says where the colours go |
| `bAddColorB_Enable` | boolean | whether the scene sets this value |
| `AddColorB` | [LinearColor](engine/values.md#linearcolor) | the colour it adds |
| `bMultiplyColorB_Enable` | boolean | whether the scene sets this value |
| `MultiplyColorB` | [LinearColor](engine/values.md#linearcolor) | the colour it multiplies with |
| `bNumB_Enable` | boolean | whether the scene sets this value |
| `NumB` | number | how often the picture repeats, by its name |
| `bUpositionB_Enable` | boolean | whether the scene sets this value |
| `UpositionB` | number | how far it is moved to the side and up |
| `bVpositionB_Enable` | boolean | whether the scene sets this value |
| `VpositionB` | number | how far it is moved to the side and up |

### FacialAnimationPreset_EVT08_PresetData

The sweat on a face, in three layers.

| Field | Type | |
| --- | --- | --- |
| `bMaskTexture_Enable` | boolean | whether the scene sets this value |
| `MaskTexture` | Texture | the picture |
| `bNumA_Enable` | boolean | whether the scene sets this value |
| `NumA` | number | how often it repeats in each layer, by its name |
| `bUmoveA_Enable` | boolean | whether the scene sets this value |
| `UmoveA` | number | how fast each layer moves to the side and down |
| `bVmoveA_Enable` | boolean | whether the scene sets this value |
| `VmoveA` | number | how fast each layer moves to the side and down |
| `bNumB_Enable` | boolean | whether the scene sets this value |
| `NumB` | number | how often it repeats in each layer, by its name |
| `bUmoveB_Enable` | boolean | whether the scene sets this value |
| `UmoveB` | number | how fast each layer moves to the side and down |
| `bVmoveB_Enable` | boolean | whether the scene sets this value |
| `VmoveB` | number | how fast each layer moves to the side and down |
| `bNumC_Enable` | boolean | whether the scene sets this value |
| `NumC` | number | how often it repeats in each layer, by its name |
| `bUmoveC_Enable` | boolean | whether the scene sets this value |
| `UmoveC` | number | how fast each layer moves to the side and down |
| `bVmoveC_Enable` | boolean | whether the scene sets this value |
| `VmoveC` | number | how fast each layer moves to the side and down |

### FadeInMeshStructure

Such a mesh as it comes back.

| Field | Type | |
| --- | --- | --- |
| `MaskedMeshStruct` | [MaskedMeshStructure](structs.md#maskedmeshstructure) | the mesh |
| `RemainingFadeTime` | number | seconds until it is all there |

### FoliageHitEffectData

What a strike at a plant does.

| Field | Type | |
| --- | --- | --- |
| `Particle` | ParticleSystem | its leaves |
| `SE` | SoundAtomCue | its sound |

### FoliageMoveEffectData

What running through a plant does.

| Field | Type | |
| --- | --- | --- |
| `HitSE` | SoundAtomCue | its sound |
| `bIsTallTree` | boolean | whether it is a tree |
| `TreeHeight` | number | how high and wide that is, in centimetres |
| `TreeRadius` | number | how high and wide that is, in centimetres |

### FusionCombineDispID

How a line of a fusion list moves.

| Field | Type | |
| --- | --- | --- |
| `CombineListID` | integer | its place in the list |
| `UIPosID` | integer | its place on the screen |
| `MoveRate` | number | how far it is on its way |
| `Opacity` | number | how strongly it shows |

### GardenBenchEffect

The blur as the player sits down on the bench of the Demon Haunt.

| Field | Type | |
| --- | --- | --- |
| `BlurDuration` | number | how long, in seconds |
| `BlurGlobalIntensityCurve` | CurveFloat | how strong, by time |
| `EffectStartTime` | number | when the effect begins |
| `FadeStartTime` | number | when the screen begins to darken, for how long, and how long it stays dark |
| `FadeDuration` | number | when the screen begins to darken, for how long, and how long it stays dark |
| `FadeEndDelay` | number | when the screen begins to darken, for how long, and how long it stays dark |

### GardenBenchGodray

The rays of light over that bench.

| Field | Type | |
| --- | --- | --- |
| `Transform` | [Transform](engine/values.md#transform) | where they are |
| `Width` | number | how wide and long |
| `Length` | number | how wide and long |
| `Color` | [LinearColor](engine/values.md#linearcolor) | their colour and how bright |
| `Brightness` | number | their colour and how bright |
| `AnimatedEffect` | number | how much they move, and how fast |
| `AnimateSpeed` | [Vector](engine/values.md#vector) | how much they move, and how fast |

### GardenChatMsgData

One chat of a demon.

| Field | Type | |
| --- | --- | --- |
| `m_MsgType` | [E_GARDEN_MSG_USE_TYPE](enums.md#e_garden_msg_use_type) | whether every demon of its way of talking has it, or only this one |
| `m_DevilTalkVoice` | [EDevilVoiceType](enums.md#edevilvoicetype) | its voice |
| `m_UseConditionType` | [E_GARDEN_CHAT_MSG_TYPE](enums.md#e_garden_chat_msg_type) | what it needs: nothing, a place, a point of the story or a kind of spot |
| `m_UseCondition` | integer | which one, by number |

### GardenDevilData

How a demon stands to you in [the Demon Haunt](rules/demon-haunt.md).

| Field | Type | |
| --- | --- | --- |
| `m_TrustPoint` | integer | how much it trusts you, up to 1500 |
| `m_TalkDesirePoint` | integer | how much it wants to talk |
| `m_bTrustHappened` | integer | 1 once it had its talk of trust |
| `m_TrustTalkFlag` | integer | 1 while a talk of trust, of growing stronger, about a gift or about a quest waits |
| `m_PowerUpTalkFlag` | integer | 1 while a talk of trust, of growing stronger, about a gift or about a quest waits |
| `m_ItemTalkFlag` | integer | 1 while a talk of trust, of growing stronger, about a gift or about a quest waits |
| `m_QuestTalkFlag` | integer | 1 while a talk of trust, of growing stronger, about a gift or about a quest waits |
| `m_TalkIconFlag` | integer | only the makers' menu sets it |
| `m_bTalkInfoFlag` | integer | only the makers' menu sets and shows it |

### GardenDevilInfo

What the Demon Haunt needs to place a demon.

| Field | Type | |
| --- | --- | --- |
| `DevilID` | integer | the demon's number |
| `DevilScale` | number | its size there |
| `Size` | [E_GARDEN_SPAWN_SIZE](enums.md#e_garden_spawn_size) | whether it is small enough for a small place |
| `Animation` | [E_GARDEN_SPAWN_ANIMATION](enums.md#e_garden_spawn_animation) | whether it stands or sits |
| `Area` | [E_GARDEN_SPAWN_AREA](enums.md#e_garden_spawn_area) | whether on ground or in water |

### GardenDevilSpawnInfo

A place for a demon.

| Field | Type | |
| --- | --- | --- |
| `DevilSpawnTransform` | [Transform](engine/values.md#transform) | where it is |
| `DevilSpawner` | GardenActorSpawner | the actor that marks it |

### GardenMsgData

One talk of a demon.

| Field | Type | |
| --- | --- | --- |
| `m_MsgType` | [E_GARDEN_MSG_USE_TYPE](enums.md#e_garden_msg_use_type) | whether every demon of its way of talking has it, or only this one |
| `m_DevilTalkVoice` | [EDevilVoiceType](enums.md#edevilvoicetype) | its voice |
| `m_CharaMotion` | [E_CHARA_MOTION_ID](enums.md#e_chara_motion_id) | its movement |

### GardenPhaseData

A part of the story, as the Demon Haunt sees it.

| Field | Type | |
| --- | --- | --- |
| `m_Phase` | integer | its number |
| `m_StartFlags` | list of integer | the flags between which it lies |
| `m_EndFlags` | list of integer | the flags between which it lies |

### GardenPlayerTalkData

A talk with Aogami or Tsukuyomi.

| Field | Type | |
| --- | --- | --- |
| `m_ReadFlag` | integer | the flag that it was heard |
| `m_StartFlag` | [GardenPlayerTalkFlagData](structs.md#gardenplayertalkflagdata) | the flags between which it can come |
| `m_EndFlag` | [GardenPlayerTalkFlagData](structs.md#gardenplayertalkflagdata) | the flags between which it can come |
| `m_RouteType` | [E_OldNewRoute](enums.md#e_oldnewroute) | in which story |
| `m_GardenType` | [E_RYUKETSU_GARDEN_TYPE](enums.md#e_ryuketsu_garden_type) | in which Demon Haunt |

### GardenPlayerTalkFlagData

Up to three flags that must all be set.

| Field | Type | |
| --- | --- | --- |
| `m_Flag1` | integer | their numbers |
| `m_Flag2` | integer | their numbers |
| `m_Flag3` | integer | their numbers |

### GardenRespawnChatInfo

The chat a demon keeps when all are placed anew.

| Field | Type | |
| --- | --- | --- |
| `UsedChatMsgData` | [GardenChatMsgData](structs.md#gardenchatmsgdata) | the chat |
| `UsedRawChatIndex` | integer | its number in the demon's list |

### GardenSpeechTypeMsgData

The talks of all demons with one way of talking.

| Field | Type | |
| --- | --- | --- |
| `m_SpeechType` | [E_TALK_TONE_TYPE](enums.md#e_talk_tone_type) | the way of talking |
| `m_TrustMsgData` | [GardenMsgData](structs.md#gardenmsgdata) | the talk of trust |
| `m_PowerUpMsgData` | list of [GardenMsgData](structs.md#gardenmsgdata) | those of growing stronger |
| `m_ItemMsgData` | list of [GardenMsgData](structs.md#gardenmsgdata) | those with a gift |
| `m_TributeMsgData` | [GardenTributeMsgData](structs.md#gardentributemsgdata) | the answers to a gift |
| `m_ChatMsgData` | list of [GardenChatMsgData](structs.md#gardenchatmsgdata) | the chats |

### GardenSPTData

Which text a demon takes from its way of talking.

| Field | Type | |
| --- | --- | --- |
| `m_SpeechType` | [E_TALK_TONE_TYPE](enums.md#e_talk_tone_type) | the way of talking |
| `m_ChosenSPT` | integer | the text that was drawn |

### GardenSPTFlagData

Which talks were heard, one bit each.

| Field | Type | |
| --- | --- | --- |
| `m_MessageTalkFlag` | list of integer | the bits, 32 in a number |

### GardenTalkCameraParam

The camera of a talk in the Demon Haunt, for demons of one size.

| Field | Type | |
| --- | --- | --- |
| `TargetDevilHeight` | number | up to how high the demon is, in centimetres |
| `CameraAdjustHeight` | number | how much higher the camera is |
| `CameraArmlength` | number | how far away it is |
| `CameraFOV` | number | how wide it sees, in degrees |

### GardenTributeMsgData

What a demon says to a gift.

| Field | Type | |
| --- | --- | --- |
| `m_MsgTypeNormal` | [E_GARDEN_MSG_USE_TYPE](enums.md#e_garden_msg_use_type) | whether to an ordinary and a rare one it says what others of its way of talking say, or something of its own |
| `m_MsgTypeRare` | [E_GARDEN_MSG_USE_TYPE](enums.md#e_garden_msg_use_type) | whether to an ordinary and a rare one it says what others of its way of talking say, or something of its own |
| `m_DevilTalkVoice` | [EDevilVoiceType](enums.md#edevilvoicetype) | its voice |

### GardenTutorialCameraSetting

The first picture of the Demon Haunt.

| Field | Type | |
| --- | --- | --- |
| `TutorialCameraTransform` | [Transform](engine/values.md#transform) | where the camera is |
| `TutorialCameraFOV` | number | how wide it sees, in degrees |
| `DisplayTime` | number | for how many seconds |

### GardenTutorialSpot

A place the first visit shows.

| Field | Type | |
| --- | --- | --- |
| `TutorialSpawnSpot` | GardenActorSpawner | the place |
| `TutorialCameraTransform` | [Transform](engine/values.md#transform) | where the camera is |
| `TutorialCameraFOV` | number | how wide it sees, in degrees |
| `DisplayTime` | number | for how many seconds |

### GardenTutorialSpotSettings

The three places the first visit shows.

| Field | Type | |
| --- | --- | --- |
| `SpawnSpot1` | [GardenTutorialSpot](structs.md#gardentutorialspot) | the places |
| `SpawnSpot2` | [GardenTutorialSpot](structs.md#gardentutorialspot) | the places |
| `SpawnSpot3` | [GardenTutorialSpot](structs.md#gardentutorialspot) | the places |

### GardenTypeData

One of the Demon Haunts.

| Field | Type | |
| --- | --- | --- |
| `m_GardenType` | [E_RYUKETSU_GARDEN_TYPE](enums.md#e_ryuketsu_garden_type) | which one |
| `m_MinDistanceBtwnSpawner` | integer | how far apart demons stand at least, and how far they should |
| `m_DesiredDistanceBtwnSpawner` | integer | how far apart demons stand at least, and how far they should |

### GardenUniqueDevilMsgData

The talks only one demon has.

| Field | Type | |
| --- | --- | --- |
| `m_Id` | integer | the demon's number |
| `m_TrustMsgData` | [GardenMsgData](structs.md#gardenmsgdata) | the talk of trust |
| `m_PowerUpMsgData` | [GardenMsgData](structs.md#gardenmsgdata) | the one of growing stronger |
| `m_ItemMsgData` | [GardenMsgData](structs.md#gardenmsgdata) | the one with a gift |
| `m_TributeMsgData` | [GardenTributeMsgData](structs.md#gardentributemsgdata) | the answers to a gift |
| `m_ChatMsgData` | list of [GardenChatMsgData](structs.md#gardenchatmsgdata) | the chats |

### GardenUNQFlagData

Which talks were heard, one bit each.

| Field | Type | |
| --- | --- | --- |
| `m_MessageTalkFlag` | list of integer | the bits, 32 in a number |

### GazeParameter

How much a kind of thing draws the player's look.

| Field | Type | |
| --- | --- | --- |
| `TypeWeight` | number | how much it counts |
| `MaxDistance` | number | up to how far, in centimetres |
| `AngleLimit` | number | up to which angle to the side, in degrees |

### GodParameterData

What a Miracle is, as `smtvv.god_parameter.GetGodParameterData` gives it. [All of them](../ids/miracles.md)

| Field | Type | |
| --- | --- | --- |
| `m_Id` | integer | the Miracle's number |
| `m_SortId` | integer | its place in its group; 0 hides it |
| `m_PremiseGodSkill` | integer | the Miracle that must be learned first; 0 none |
| `m_Type` | [E_GODPARAMETER_TYPE](enums.md#e_godparameter_type) | its group in the menu |
| `m_RequiredLevel` | integer | 1 to 70 in the game's table; what is checked against it is not known |
| `m_PrimiseEventFlag` | integer | the event flag that must be set before it shows; 0 none |
| `m_RequiredPoint` | integer | the Glory it costs |
| `m_EnableSkillOFF` | boolean | whether the player can switch it off |
| `m_SkillId` | integer | 0 in every Miracle |
| `m_UserData` | integer | the number its effect uses, such as a percent; 0 none |

### ImportantItemData

What a key item is, as `smtvv.item_data.GetImportantItemData` gives it. All 0 when the number is no key item.

| Field | Type | |
| --- | --- | --- |
| `m_ItemID` | integer | the item's number |
| `m_ItemKind` | integer | 4, a key item, by its number in [E_ITEM_KIND](enums.md#e_item_kind) |
| `m_HaveMax` | integer | how many the party can carry |
| `m_UseGroupMagatsuhiSkill` | integer | the race whose Magatsuhi skill it opens; 0 none |
| `m_SortId` | integer | its place in the menu |
| `m_NameSortId` | integer | its place in a list by name |

### InheritSkillTekiseiTable

What a potential does when skills are passed on.

| Field | Type | |
| --- | --- | --- |
| `ClassValue` | integer | the potential |
| `rate` | integer | what it adds to the skill's rank |

### ItemDrop

An item an enemy can leave.

| Field | Type | |
| --- | --- | --- |
| `m_ItemID` | integer | the item's number; 0 none |
| `m_Rate` | integer | the chance, in percent |
| `m_Flag` | integer | the event flag that must be set; 0 none |

### KawaiiHairBundleParameter

The forces on the hair of the Nahobino in one kind of movement.

| Field | Type | |
| --- | --- | --- |
| `WorldDampingLocation` | [Vector](engine/values.md#vector) | how little each axis follows the body; 1 not at all, by its name |
| `ForceCenter` | [Vector](engine/values.md#vector) | the push on the strands in the middle |
| `ForceRightA` | [Vector](engine/values.md#vector) | on those of the right side, from the middle outwards |
| `ForceRightB` | [Vector](engine/values.md#vector) | on those of the right side, from the middle outwards |
| `ForceRightC` | [Vector](engine/values.md#vector) | on those of the right side, from the middle outwards |
| `ForceLeftA` | [Vector](engine/values.md#vector) | on those of the left side |
| `ForceLeftB` | [Vector](engine/values.md#vector) | on those of the left side |
| `ForceLeftC` | [Vector](engine/values.md#vector) | on those of the left side |

### LearnSkill

A skill somebody has.

| Field | Type | |
| --- | --- | --- |
| `m_LearnType` | [E_LEARN_SKILL_TYPE](enums.md#e_learn_skill_type) | how it was learned |
| `m_SkillId` | integer | the skill's number |

### LevelInfo

A level that is being loaded.

| Field | Type | |
| --- | --- | --- |
| `LevelStreamingObject` | LevelStreaming | Unreal's object for it |

### ListAnimationBaseData

A list that runs through its lines.

| Field | Type | |
| --- | --- | --- |
| `m_bListAnimationFlag` | boolean | whether it runs |
| `m_sAnimationStepCount` | integer | which line it is at |
| `m_sDisplayMax` | integer | how many lines there are to see |
| `m_fListAnimationTime` | number | seconds so far |

### MagatsuhiDevilParamRate

How much stronger a demon that glows with Magatsuhi is, in percent. In the game's data: 250, 130, 500, 1000 and 2500.

| Field | Type | |
| --- | --- | --- |
| `m_HPRate` | integer | its HP |
| `m_AbilityRate` | integer | its stats |
| `m_EXPRate` | integer | the experience it gives |
| `m_MakkaRate` | integer | the Macca it gives |
| `m_ItemRate` | integer | the chance of its items |

### MagatsuhiDevilParamRateRow

How much stronger a demon that glows with Magatsuhi is, in percent. In the game's data: 250, 130, 500, 1000 and 2500.

| Field | Type | |
| --- | --- | --- |
| `m_HPRate` | integer | its HP |
| `m_AbilityRate` | integer | its stats |
| `m_EXPRate` | integer | the experience it gives |
| `m_MakkaRate` | integer | the Macca it gives |
| `m_ItemRate` | integer | the chance of its items |

### MagatsuhiDevilSkillRow

A skill such a demon gets.

| Field | Type | |
| --- | --- | --- |
| `m_SkillId` | integer | the skill's number |

### Map3DIconEntry

An icon that floats over something in the world.

| Field | Type | |
| --- | --- | --- |
| `m_IsExist` | boolean | whether it is there |
| `m_MyIndex` | integer | its number |
| `m_WorldLocation` | [Vector](engine/values.md#vector) | where it is in the world |
| `m_ScreenLocation` | [Vector](engine/values.md#vector) | and on the screen |
| `m_ImageScale` | number | how large it is drawn |
| `m_Dist2` | number | how far away it is, multiplied by itself |
| `m_RotateZ` | number | how it is turned |
| `m_IconToRender` | [E_MINIMAP_POI_ICON](enums.md#e_minimap_poi_icon) | the picture |
| `m_POIParam` | [MinimapPOIParam](structs.md#minimappoiparam) | what it stands for |

### MapData

What the save remembers of the maps, as `smtvv.map_data.GetMapData` gives it: a copy.

| Field | Type | |
| --- | --- | --- |
| `m_Type` | integer | 0 in every save looked at |
| `m_MapID` | integer | the map and the area the player is in, by number |
| `m_AreaId` | integer | the map and the area the player is in, by number |
| `m_AutoMapID` | integer | 0 in every save looked at |
| `m_PlayerPos` | [Transform](engine/values.md#transform) | where the player stands, which way they look, and their size |
| `m_TakaraFlag` | list of integer | the Magatsuhi crystals and chests that were opened or broken, one bit each |
| `m_TakaraBreakFlag` | list of integer | the Magatsuhi crystals and chests that were opened or broken, one bit each |
| `m_MinimapMaskOpenFlag` | list of integer | the covered parts of the map that were uncovered, one bit each |
| `m_MagatsukaState` | list of [E_MAGATSUKA_STATE](enums.md#e_magatsuka_state) | for each Abscess whether it is still there |
| `m_RyuketsuFlag` | list of integer | the Leyline Founts that were found, one bit each |
| `m_LastRyuketsuTableIndex` | integer | the last Leyline Fount, by its row in the table |
| `m_AccessingRyuketsuSave` | boolean | whether the player saves at a Leyline Fount just now |
| `m_RyuketsuSaveTransform` | [Transform](engine/values.md#transform) | where they stand for that |
| `m_NaviDevilGimmickExistFlag` | list of integer | the places where a demon navigator can find something, one bit each |
| `m_NaviDevilGimmickUniqueSave` | list of integer | those that come only once and were found, one bit each |
| `m_CurrentNaviDevilEnum` | [E_NAVI_DEVIL](enums.md#e_navi_devil) | the demon navigator who walks along |
| `m_NaviDevilGimmickCheckCounter` | integer | how often one found something |
| `m_ShinseiFlag` | list of integer | the Amalgams that were used up, one bit each |
| `m_RelicFlag` | list of integer | the vending machines that were used, one bit each |
| `m_RelicTimer` | list of number | for each the seconds until it can be used again |
| `m_RelicUniqueSkillNum` | integer | how many of your demons have an Innate Skill for them |
| `m_RelicUniqueSkillCalcCounter` | number | seconds until that is counted again |
| `m_OneRelicUniqueSkillRate` | number | the chance one such skill adds |
| `m_RelicOnceFlag` | list of integer | those that were ever used, one bit each |
| `m_RelicTableIndex` | list of integer | for each the row of its table that was drawn |
| `m_RelicGetIcon` | list of boolean | for each whether the map shows it as used |
| `m_RelicGetIconUpdate` | list of boolean | for each whether its mark has to be drawn again |
| `m_RelicGetCounter` | integer | how many were used |
| `m_RelicSaveIDStart_CurrentMap` | integer | the first and last of this map; -1 and -2 when it has none |
| `m_RelicSaveIDEnd_CurrentMap` | integer | the first and last of this map; -1 and -2 when it has none |
| `m_AogamiDebrisFlag` | list of integer | the Aogami Husks that were taken, one bit each |
| `m_AogamiDebrisTimer` | list of number | the same as for the vending machines |
| `m_AogamiDebrisGetIcon` | list of boolean | the same as for the vending machines |
| `m_AogamiDebrisGetIconUpdate` | list of boolean | the same as for the vending machines |
| `m_AogamiDebrisGetCounter` | integer | the same as for the vending machines |
| `m_MimanFlag` | list of integer | the Miman that were found, one bit each |
| `m_MimanPositionFlag` | list of boolean | for each part of the world whether the map shows them |
| `m_CoasterOpenFlag_Start` | list of integer | the Magatsu Rails that are open, by their start and by their end, one bit each |
| `m_CoasterOpenFlag_End` | list of integer | the Magatsu Rails that are open, by their start and by their end, one bit each |
| `m_MapSymbolDeadFlag` | list of integer | the demons that stand on the map only once and were defeated, one bit each |
| `m_IsCustomMap` | boolean | by its name whether the map is the makers' own for tests |
| `m_MapSymbolActors` | list of Actor | the demons that are on the map now |
| `m_MapSymbolSpawners` | list of Actor | the actors that made them, in the same order |
| `m_MapSymbolParamIndex` | map of integer to integer | for a demon the row of its values as a demon of the map |
| `m_NearbySymbolCounter` | number | how long the player has been waiting for a demon to appear next to them, in seconds |
| `m_NearbySymbolAfterBattle` | boolean | whether a battle with such a one just ended |
| `m_MinimapIconShowFlag` | list of integer | the things the map shows, one bit each |
| `m_MinimapIconFogGridFlag` | list of integer | those that show through the fog, one bit each |
| `m_CheckRyuketsuIDList` | list of integer | the Leyline Founts of this map, by number |
| `m_WaitingMapInfo` | list of [MapInfoData](structs.md#mapinfodata) | news that waits to be shown |
| `m_FogGrid` | list of [MinimapFogGridOneMapData](structs.md#minimapfoggridonemapdata) | for each map which parts were seen |
| `m_MinimapIconHideFlag` | list of integer | the kinds of icon the player switched off, one bit each |
| `m_RyuketsuMinimapIconHideFlag` | boolean | whether the list of Leyline Founts hides all other icons |
| `m_RotatorRotateCountX` | list of integer | for each room that turns how often it was turned, about two axes |
| `m_RotatorRotateCountY` | list of integer | for each room that turns how often it was turned, about two axes |
| `m_TimeAttackMapId` | integer | the map of the timed quest that runs |
| `m_GardenSpeechTypeFlags` | list of [GardenSPTFlagData](structs.md#gardensptflagdata) | the talks of the Demon Haunt that were heard, by way of talking |
| `m_GardenUniqueDevilFlags` | list of [GardenUNQFlagData](structs.md#gardenunqflagdata) | those that were heard of each demon |
| `m_GardenTributeCounter` | integer | how many gifts were given there |
| `m_GardenTrustCounter` | integer | how many talks of trust there were |
| `m_TopCameraHeight` | number | how high the camera of the look from above is, in centimetres |
| `m_Landmark` | [MinimapLandmark](structs.md#minimaplandmark) | the marker the player set |

### MapDBaseData

An Abscess, as `smtvv.d_base_data.GetDBaseData` gives it.

| Field | Type | |
| --- | --- | --- |
| `m_StartFlagName` | integer | 0 in every Abscess |
| `m_EndFlagName` | integer | 0 in every Abscess |
| `m_AfterFlagName` | integer | 0 in every Abscess |
| `m_EncountID` | integer | its battle; 0 when it is one of the story |
| `m_EventEncountID` | integer | its battle of the story; 0 none |
| `m_MaskRadius` | integer | how far the red ground reaches, in centimetres |
| `m_EncountType` | integer | 1 in every Abscess |
| `m_GodParams` | list of integer | the Miracles it opens, by number |

### MapEventData

An event of the story: where and when it happens, and what follows, as `smtvv.map_event_data.GetMapEventData` gives it.

| Field | Type | |
| --- | --- | --- |
| `m_MapEventID` | integer | the event's number |
| `m_StartFlagValues` | list of integer | up to 4 event flags that must be set |
| `m_EndFlagValue` | integer | the event flag that ends it; 0 none |
| `m_AfterFlagValue` | integer | the event flag that is set after it; 0 none |
| `m_MapID` | integer | its map; 0 none |
| `m_AreaId` | integer | its area; 0 when the map has none |
| `m_EventName` | string | the level that holds it, such as `LV_MainMission_M061` |
| `m_Type` | integer | 0 in every event |
| `m_OldNewRoute` | [E_OldNewRoute](enums.md#e_oldnewroute) | the canon it belongs to |
| `m_HitManaged` | integer | 1 if it starts when the player walks into its area |
| `m_IconManaged` | integer | 1 if the map gives it its icon; for three events |
| `m_ManualBattleEnd` | integer | 1 if the event itself says when its battle is over |
| `m_ManualEventEnd` | integer | 1 if the event itself says when it is over |
| `m_SimpleEvent` | integer | 1 if it is made of rows of commands, without a level of its own |
| `m_BeforOtherMap` | integer | the map the game goes to before it; 0 none |
| `m_BeforOtherArea` | integer | the area it goes to before it |
| `m_BeforOtherPoint` | integer | the place where the player appears then |
| `m_IsAfterBattle` | integer | 1 if a battle follows |
| `m_AfterBattleID` | integer | the battle of the story that follows, by number |
| `m_StartFlagValue_Evt1` | integer | the event flag that is set before what follows; 0 none |
| `m_EndFlagValue_Evt1` | integer | 0 in every event |
| `m_IsAfterOtherMap` | integer | the map the game goes to after it; 0 none |
| `m_IsAfterOtherArea` | integer | the area it goes to after it |
| `m_IsAfterOtherPoint` | integer | the place where the player appears then |
| `m_AfterEventID` | integer | the event that follows; 0 none |
| `m_StartFlagValue_Evt2` | integer | the event flag that is set before a second event follows; 0 none |
| `m_EndFlagValue_Evt2` | integer | 0 in every event |
| `m_IsAfterOtherMap_2` | integer | the map the game goes to before the second event that follows; 0 none |
| `m_IsAfterOtherArea_2` | integer | 0 in every event |
| `m_IsAfterOtherPoint_2` | integer | 0 in every event |
| `m_AfterEventID_2` | integer | a second event that follows; 0 none |

### MapInfoData

News on the map, such as Macca that was found.

| Field | Type | |
| --- | --- | --- |
| `m_Label` | name | the message, by its label in `SystemMess` |
| `m_TagParam` | list of integer | the numbers in it |
| `m_MakkaWindow` | boolean | whether the Macca is shown too |
| `m_PrevMakka` | integer | the Macca before, and what came |
| `m_AddMakka` | integer | the Macca before, and what came |
| `m_OpenSE` | SoundAtomCue | its sound |
| `m_MissionID` | integer | the quest it is about; 0 none |

### MapSubLevelGarden_ST

The parts of a Demon Haunt.

| Field | Type | |
| --- | --- | --- |
| `GardenSpawnSublevel` | [PrimaryAssetId](engine/values.md#primaryassetid) | the part with the places for demons |
| `GardenBGSublevel` | [PrimaryAssetId](engine/values.md#primaryassetid) | the ground |
| `GardenENVSublevel` | [PrimaryAssetId](engine/values.md#primaryassetid) | light and fog |
| `GardenLightMapSublevel` | [PrimaryAssetId](engine/values.md#primaryassetid) | baked light |
| `GardenPlayerCollisionSublevel` | [PrimaryAssetId](engine/values.md#primaryassetid) | what the player collides with |
| `GardenSublevels` | list of [PrimaryAssetId](engine/values.md#primaryassetid) | other parts |
| `GardenTutorialSublevel` | [PrimaryAssetId](engine/values.md#primaryassetid) | the part for the first visit |
| `GardenWarpPointTransform` | [Transform](engine/values.md#transform) | where the player arrives |
| `GardenStartFlag` | name | the flag from which this one is used |

### MapSubLevelMinimap_ST

The picture of a map for the small and the large map.

| Field | Type | |
| --- | --- | --- |
| `Dimensions` | number | how wide it is in the world, in centimetres |
| `Zoom` | number | how large it is drawn |
| `IsPersistent` | boolean | whether the whole map has one picture, and which |
| `PersistentTexture` | Texture | whether the whole map has one picture, and which |
| `IsAreaTexture` | boolean | whether each area has one, and which |
| `AreaTextures` | list of Texture | whether each area has one, and which |

### MapSymbolConnectNode

A way from one such point to another.

| Field | Type | |
| --- | --- | --- |
| `m_Index` | integer | the other point |
| `m_Cost` | number | how long the way is |

### MapSymbolDiscoveryMotion

What a demon of the map does when it sees you.

| Field | Type | |
| --- | --- | --- |
| `MotionID_BeforeDiscovery` | [E_CHARA_MOTION_ID](enums.md#e_chara_motion_id) | what it did before |
| `InsertMotionID_WhenDiscovery` | [E_CHARA_MOTION_ID](enums.md#e_chara_motion_id) | the movement that comes then |
| `LookPlayer_WhenDiscoveryMotion` | boolean | whether it turns to you meanwhile |

### MapSymbolParam

How a demon behaves on the map, a row of the table. All lengths in centimetres.

| Field | Type | |
| --- | --- | --- |
| `DevilId` | integer | the demon's number |
| `WalkSpeed` | number | how fast it walks, in centimetres a second |
| `AssaultSpeed` | number | how fast it runs at you |
| `AttackChangeLength` | number | from how near it strikes |
| `MapSymbolScale` | number | its size on the map |
| `EncountCollision_SizeX` | number | the body you run into, by length, width and height |
| `EncountCollision_SizeY` | number | the body you run into, by length, width and height |
| `EncountCollision_SizeZ` | number | the body you run into, by length, width and height |
| `EncountCollision_BottomSize` | number | how far that goes under its feet |
| `AttackCollision_AddSize` | number | how much larger it is while the demon strikes |
| `AttackCollision_AddBottomSize` | number | how much larger it is while the demon strikes |
| `AttackCollision_ChangeTime` | number | when it grows, and when it is as before, in seconds |
| `AttackCollision_ReturnTime` | number | when it grows, and when it is as before, in seconds |
| `AttackMotionID` | [E_CHARA_MOTION_ID](enums.md#e_chara_motion_id) | the movement of its strike |
| `MotionBlendTime` | number | how long one movement takes to go over into the next, in seconds |
| `TurnSpeed` | number | how fast it turns while standing and while moving |
| `MovingTurnSpeed` | number | how fast it turns while standing and while moving |
| `AddForward_CheckWall` | number | how far ahead and to the side it looks for walls |
| `AddWidth_CheckWall` | number | how far ahead and to the side it looks for walls |
| `ClimbableHeight` | number | up to how high a step it can take |
| `DiscoveryMotions` | list of [MapSymbolDiscoveryMotion](structs.md#mapsymboldiscoverymotion) | what it does when it sees you |
| `InhaleParam` | [MapSymbolParam_Inhale](structs.md#mapsymbolparam_inhale) | how it draws you in, for those that do |
| `AttackCollision2_Offset` | [Vector](engine/values.md#vector) | a second body for the strike: where and how large |
| `AttackCollision2_Size` | [Vector](engine/values.md#vector) | a second body for the strike: where and how large |

### MapSymbolParam_Inhale

How a demon of the map draws the player in.

| Field | Type | |
| --- | --- | --- |
| `ForceMax` | number | how strongly at most |
| `InhaleDistanceMin` | number | from how near to how far, in centimetres |
| `InhaleDistanceMax` | number | from how near to how far, in centimetres |
| `InhaleMotion` | [E_CHARA_MOTION_ID](enums.md#e_chara_motion_id) | its movements meanwhile and at the end |
| `InhaleEndMotion` | [E_CHARA_MOTION_ID](enums.md#e_chara_motion_id) | its movements meanwhile and at the end |
| `InhaleEffect` | ParticleSystem | the effect and the point of its body it comes from |
| `InhaleEffectSocket` | name | the effect and the point of its body it comes from |
| `InhaleDecal` | MaterialInterface | the picture on the ground |

### MapSymbolRouteNode

A point of the net a demon of the map walks on.

| Field | Type | |
| --- | --- | --- |
| `m_ConnectList` | list of [MapSymbolConnectNode](structs.md#mapsymbolconnectnode) | the points it leads to |
| `m_Done` | boolean | for the search of a way: whether it was looked at, how long the way there is, and where from |
| `m_Cost` | number | for the search of a way: whether it was looked at, how long the way there is, and where from |
| `m_PrevConnectIndex` | integer | for the search of a way: whether it was looked at, how long the way there is, and where from |
| `m_Location` | [Vector](engine/values.md#vector) | where it is |
| `m_Slope` | number | how steep the ground is there, in degrees |
| `m_X` | integer | its place in the net |
| `m_Y` | integer | its place in the net |

### MapTopCameraTransitionParam

How the camera flies up to the look from above, and back.

| Field | Type | |
| --- | --- | --- |
| `DurationSeconds` | number | how long |
| `HeightRate` | number | how high it is at that point, from 0 to 1 |
| `Curve` | CurveFloat | how it speeds up and slows down |

### MaskedMeshStructure

A mesh of the map that is faded out in front of the camera.

| Field | Type | |
| --- | --- | --- |
| `MaskedMesh` | PrimitiveComponent | the mesh |
| `InstanceID` | integer | which copy of it, where one part draws many |

### MaterialAnimSetting_T

A value of a material that changes over time.

| Field | Type | |
| --- | --- | --- |
| `ParamName` | name | the value's name in the material |
| `ScalarParamCurve` | CurveFloat | how it changes: a number, three numbers or a colour |
| `VectorParamCurve` | CurveVector | how it changes: a number, three numbers or a colour |
| `ColorParamCurve` | CurveLinearColor | how it changes: a number, three numbers or a colour |

### MaterialParameterApplier_ScalarParam

A value for a material.

| Field | Type | |
| --- | --- | --- |
| `Value` | number | the number or colour |
| `ParamName` | name | its name in the material |

### MaterialParameterApplier_VectorParam

A value for a material.

| Field | Type | |
| --- | --- | --- |
| `Value` | [LinearColor](engine/values.md#linearcolor) | the number or colour |
| `ParamName` | name | its name in the material |

### MessageData

The sounds of a message, a row of a table.

| Field | Type | |
| --- | --- | --- |
| `MessageID` | integer | its number |
| `MessageLabel` | name | its label |
| `Voice` | list of string | the voices' names, one for each page |
| `Cue` | SoundAtomCue | the sound |
| `LipSync` | CharaLipSync | how the lips move to it |

### MimanData

What a map has of Miman.

| Field | Type | |
| --- | --- | --- |
| `m_MapID` | integer | the map; 0 none |
| `m_Miitsu` | integer | the Glory a Miman gives there |

### MimanSaveBuffer

How much room an area has in the save for its things.

| Field | Type | |
| --- | --- | --- |
| `m_MapID` | integer | the map; 0 for an unused row |
| `m_AreaId` | integer | the area |
| `m_Buffer` | integer | for how many there is room |

### MinimapAreaOverrideTableItem

A change of such a line for a part of the story.

| Field | Type | |
| --- | --- | --- |
| `m_StartFlag` | integer | the flags between which it counts |
| `m_EndFlag` | integer | the flags between which it counts |
| `m_MapID` | integer | the map and the area |
| `m_AreaId` | integer | the map and the area |
| `m_OverrideTarget` | [E_MINIMAP_AREA_TABLE_OVERRIDE_TARGET](enums.md#e_minimap_area_table_override_target) | whether it changes how large the small map is drawn, or the marks of your way |
| `m_OverrideValue` | integer | the new value, for the size in percent |

### MinimapAreaTable

The table of the maps' pictures.

| Field | Type | |
| --- | --- | --- |
| `m_ItemArray` | list of [MinimapAreaTableItem](structs.md#minimapareatableitem) | a line for each area |
| `m_OverrideItemArray` | list of [MinimapAreaOverrideTableItem](structs.md#minimapareaoverridetableitem) | lines that change something for a part of the story |

### MinimapAreaTableItem

How the map draws one area.

| Field | Type | |
| --- | --- | --- |
| `m_MapID` | integer | the map and the area; -1 for every area of the map |
| `m_AreaId` | integer | the map and the area; -1 for every area of the map |
| `m_Dimension` | number | how wide its picture is in the world, in centimetres |
| `m_MiniZoomDefault` | number | how large the small map draws it |
| `m_AllZoomMin` | number | how large the large map draws it at first, at least and at most |
| `m_AllZoomMax` | number | how large the large map draws it at first, at least and at most |
| `m_AllZoomDefault` | number | how large the large map draws it at first, at least and at most |
| `m_AllZoomOpenRateMin` | number | by its name between which of these icons open up |
| `m_AllZoomOpenRateMax` | number | by its name between which of these icons open up |
| `m_TexLeft` | number | the part of the picture that is used, from 0 to 1 |
| `m_TexTop` | number | the part of the picture that is used, from 0 to 1 |
| `m_TexRight` | number | the part of the picture that is used, from 0 to 1 |
| `m_TexBottom` | number | the part of the picture that is used, from 0 to 1 |
| `m_PosDefaultX` | number | the place the large map shows at first |
| `m_PosDefaultY` | number | the place the large map shows at first |
| `m_RyuketsuZoom` | number | how large and at which place the list of Leyline Founts shows it |
| `m_RyuketsuPosX` | number | how large and at which place the list of Leyline Founts shows it |
| `m_RyuketsuPosY` | number | how large and at which place the list of Leyline Founts shows it |
| `m_FootprintDistance` | number | how far apart the marks of your way are, in centimetres |
| `m_FogGridNumX` | integer | into how many squares its fog is cut |
| `m_FogGridNumY` | integer | into how many squares its fog is cut |
| `m_FogGridSaveId` | integer | where the save keeps them; -1 for an area without fog |

### MinimapCoasterLine

A script cannot read what is in it.

### MinimapCoasterLineRenderEntry

A piece of a Magatsu Rail on the map.

| Field | Type | |
| --- | --- | --- |
| `Point_0` | [Vector2D](engine/values.md#vector2d) | its two ends |
| `Point_1` | [Vector2D](engine/values.md#vector2d) | its two ends |

### MinimapFogGridOneMapData

What was seen of one area.

| Field | Type | |
| --- | --- | --- |
| `m_MapID` | integer | the map and the area |
| `m_AreaId` | integer | the map and the area |
| `m_Type` | [E_MINIMAP_FOG_GRID_MAP_TYPE](enums.md#e_minimap_fog_grid_map_type) | whether it has a small or a large net, or no fog |
| `m_SaveId` | integer | where the save keeps it |
| `m_MiniZoom` | number | how large the small map draws it |
| `m_WorldDimensions` | [Vector](engine/values.md#vector) | how large it is in the world, in centimetres |
| `m_GridDimensions` | [IntVector](engine/values.md#intvector) | into how many squares it is cut |
| `m_OpenFlag` | list of integer | the squares that were seen, 8 in each number |

### MinimapFootprintEntry

A mark of the way you came.

| Field | Type | |
| --- | --- | --- |
| `m_IsExist` | boolean | whether it is there |
| `m_MapID` | integer | the map and the area |
| `m_AreaId` | integer | the map and the area |
| `m_WorldTransform` | [Transform](engine/values.md#transform) | where it is in the world, and its direction |
| `m_ShouldBeVisible` | boolean | whether it is on the map now |
| `m_ScreenLocation` | [Vector](engine/values.md#vector) | where it is on the map, and how it is turned |
| `m_ScreenAngle` | number | where it is on the map, and how it is turned |
| `m_Alpha` | number | how strongly it shows |

### MinimapIconHelpData

An icon in the map's legend, a row of the table.

| Field | Type | |
| --- | --- | --- |
| `m_MinimapIcon` | [E_MINIMAP_POI_ICON](enums.md#e_minimap_poi_icon) | the icon |
| `m_Daath` | boolean | whether the legend has it there: in Da'at, on the map of that number, in the school before and during the attack, in Tokyo, in the protagonist's room, in the laboratory |
| `m_Map030` | boolean | whether the legend has it there: in Da'at, on the map of that number, in the school before and during the attack, in Tokyo, in the protagonist's room, in the laboratory |
| `m_Map016` | boolean | whether the legend has it there: in Da'at, on the map of that number, in the school before and during the attack, in Tokyo, in the protagonist's room, in the laboratory |
| `m_Map035` | boolean | whether the legend has it there: in Da'at, on the map of that number, in the school before and during the attack, in Tokyo, in the protagonist's room, in the laboratory |
| `m_Map036` | boolean | whether the legend has it there: in Da'at, on the map of that number, in the school before and during the attack, in Tokyo, in the protagonist's room, in the laboratory |
| `m_Map038` | boolean | whether the legend has it there: in Da'at, on the map of that number, in the school before and during the attack, in Tokyo, in the protagonist's room, in the laboratory |
| `m_SchoolNormal` | boolean | whether the legend has it there: in Da'at, on the map of that number, in the school before and during the attack, in Tokyo, in the protagonist's room, in the laboratory |
| `m_SchoolAttack` | boolean | whether the legend has it there: in Da'at, on the map of that number, in the school before and during the attack, in Tokyo, in the protagonist's room, in the laboratory |
| `m_Tokyo` | boolean | whether the legend has it there: in Da'at, on the map of that number, in the school before and during the attack, in Tokyo, in the protagonist's room, in the laboratory |
| `m_MyRoom` | boolean | whether the legend has it there: in Da'at, on the map of that number, in the school before and during the attack, in Tokyo, in the protagonist's room, in the laboratory |
| `m_Labo` | boolean | whether the legend has it there: in Da'at, on the map of that number, in the school before and during the attack, in Tokyo, in the protagonist's room, in the laboratory |
| `m_NameLabel` | name | its name and its help, by the label of the message |
| `m_HelpLabel` | name | its name and its help, by the label of the message |

### MinimapIconHelpEntry

A line of the map's legend.

| Field | Type | |
| --- | --- | --- |
| `m_MinimapIcon` | [E_MINIMAP_POI_ICON](enums.md#e_minimap_poi_icon) | the icon |
| `m_NameText` | text | its name and its help |
| `m_HelpText` | text | its name and its help |
| `m_HelpLabel` | name | the label of the help |
| `m_IsHide` | boolean | whether the player switched the icon off |
| `m_Type` | [E_MINIMAP_ICON_HELP_TYPE](enums.md#e_minimap_icon_help_type) | whether it is an icon, or the line that switches all on or off |

### MinimapIconTableHelper

What a thing of the map tells the map about itself.

| Field | Type | |
| --- | --- | --- |
| `POIType` | [E_MINIMAP_POI_TYPE](enums.md#e_minimap_poi_type) | what it is |
| `MinimapIcon` | [E_MINIMAP_POI_ICON](enums.md#e_minimap_poi_icon) | its icon |
| `DataId` | integer | its number among its kind |
| `CalcDataId` | boolean | whether the game finds that number by itself |
| `InvisibleTillSave` | boolean | whether it shows only once it was found |

### MinimapIconTableRow

An icon of the map, a row of the table.

| Field | Type | |
| --- | --- | --- |
| `POIType` | [E_MINIMAP_POI_TYPE](enums.md#e_minimap_poi_type) | what it is |
| `MinimapIcon` | [E_MINIMAP_POI_ICON](enums.md#e_minimap_poi_icon) | its icon |
| `mapId` | integer | the map and the area |
| `AreaId` | integer | the map and the area |
| `DataId` | integer | its number among its kind |
| `SaveId` | integer | its number in the save |
| `InvisibleTillSave` | boolean | whether it shows only once it was found |
| `HideInOtherMap` | boolean | whether only while the player is on its map |
| `ShowFar` | boolean | whether the small map shows it at its edge when it is far away |
| `MainRoute` | integer | in which of the two stories, by its number in [E_OldNewRoute](enums.md#e_oldnewroute); 0 both |
| `Not2D` | boolean | whether it shows only in the world, not on the map |
| `OnFlag` | name | the flags from which it shows, no longer shows, and is grey |
| `OffFlag` | name | the flags from which it shows, no longer shows, and is grey |
| `InactiveFlag` | name | the flags from which it shows, no longer shows, and is grey |
| `WorldLocation` | [Vector](engine/values.md#vector) | where it is in the world |
| `RotateZ` | integer | how it is turned, in degrees |
| `DrawOffset` | [Vector2D](engine/values.md#vector2d) | how far beside its place it is drawn |

### MinimapLandmark

The marker the player set.

| Field | Type | |
| --- | --- | --- |
| `m_LandmarkMapId` | integer | the map and the area; 0 for none |
| `m_LandmarkAreaId` | integer | the map and the area; 0 for none |
| `m_LandmarkLocationX` | number | where, in centimetres |
| `m_LandmarkLocationY` | number | where, in centimetres |

### MinimapMapSelectItem

A line of the list of maps.

| Field | Type | |
| --- | --- | --- |
| `m_ItemType` | [E_MAP_SELECT_ITEM_TYPE](enums.md#e_map_select_item_type) | whether it is a map, or a group of maps and one of its lines |
| `m_MapID` | integer | the map and the area |
| `m_AreaId` | integer | the map and the area |
| `m_ParentIndex` | integer | the group it belongs to |
| `m_ReachFlag` | integer | the flags from which it is there, and from which not |
| `m_OffFlag` | integer | the flags from which it is there, and from which not |
| `m_SortOrder` | integer | its place in the list |
| `m_MessageLabel` | name | its name, by the label of the message |

### MinimapPOIEntry

An icon of the map as it is now.

| Field | Type | |
| --- | --- | --- |
| `m_Param` | [MinimapPOIParam](structs.md#minimappoiparam) | what it stands for |
| `m_IsExist` | boolean | whether it is there |
| `m_IsMasked` | boolean | whether it lies under a covered part |
| `m_ControlledByActor` | boolean | whether an actor moves it, and that actor |
| `m_Show3D` | boolean | whether it floats in the world too |
| `m_Owner` | Actor | whether an actor moves it, and that actor |
| `m_OwnerPawn` | CustomPawn | whether an actor moves it, and that actor |
| `m_Visibility` | [E_MINIMAP_VISIBILITY](enums.md#e_minimap_visibility) | whether it is on the map, beyond its edge or hidden |
| `m_WorldLocation` | [Vector](engine/values.md#vector) | where it is in the world, and what is added |
| `m_WorldLocationOffset` | [Vector](engine/values.md#vector) | where it is in the world, and what is added |
| `m_ScreenLocation` | [Vector](engine/values.md#vector) | where it is on the map |
| `m_RenderAngle` | number | how it is turned |
| `m_IconToRender` | [E_MINIMAP_POI_ICON](enums.md#e_minimap_poi_icon) | the picture it has now |
| `m_IsHiddenByUI` | boolean | whether the player switched it off |
| `m_IsHiddenByRyuketsu` | boolean | whether the list of Leyline Founts hides it |

### MinimapPOIOneMapData

All icons of one area.

| Field | Type | |
| --- | --- | --- |
| `m_MapID` | integer | the map and the area |
| `m_AreaId` | integer | the map and the area |
| `m_TableIndex` | integer | its line in the table of areas |
| `m_POIEntries` | list of [MinimapPOIEntry](structs.md#minimappoientry) | the icons |

### MinimapPOIParam

What an icon of the map stands for.

| Field | Type | |
| --- | --- | --- |
| `m_POIType` | [E_MINIMAP_POI_TYPE](enums.md#e_minimap_poi_type) | what it is |
| `m_MinimapIcon` | [E_MINIMAP_POI_ICON](enums.md#e_minimap_poi_icon) | its icon |
| `m_MapID` | integer | the map and the area |
| `m_AreaId` | integer | the map and the area |
| `m_DataId` | integer | its number among its kind |
| `m_SaveUniqueId` | integer | its number in the save |
| `m_InvisibleTillSave` | boolean | whether it shows only once it was found |
| `m_HideInOtherMap` | boolean | whether only while the player is on its map |
| `m_ShowFar` | boolean | whether the small map shows it at its edge when it is far away |
| `m_MainRoute` | [E_OldNewRoute](enums.md#e_oldnewroute) | in which of the two stories |
| `m_Not2D` | boolean | whether it shows only in the world, not on the map |
| `m_OnFlag` | integer | the flags from which it shows, no longer shows, and is grey |
| `m_OffFlag` | integer | the flags from which it shows, no longer shows, and is grey |
| `m_InactiveFlag` | integer | the flags from which it shows, no longer shows, and is grey |
| `m_WorldLocation` | [Vector](engine/values.md#vector) | where it is in the world |
| `m_RotateZ` | number | how it is turned, in degrees |
| `m_DrawOffset` | [Vector2D](engine/values.md#vector2d) | how far beside its place it is drawn |

### MinimapRadarEntry

Something a sign on the small map points to.

| Field | Type | |
| --- | --- | --- |
| `m_MapID` | integer | the map and the area |
| `m_AreaId` | integer | the map and the area |
| `m_TargetSaveUniqueId` | integer | its number in the save |
| `m_Visibility` | [E_MINIMAP_VISIBILITY](enums.md#e_minimap_visibility) | whether it is on the map, beyond its edge or hidden |
| `m_ScreenLocation` | [Vector](engine/values.md#vector) | where it is on the map |

### MinimapRenderParam

How the map is drawn now.

| Field | Type | |
| --- | --- | --- |
| `MinimapMode` | [E_MINIMAP_MODE](enums.md#e_minimap_mode) | whether it is the small or the large map |
| `Dimensions` | [Vector](engine/values.md#vector) | how large the area is in the world |
| `CanvasSize` | [Vector](engine/values.md#vector) | how large the map is on the screen, and where |
| `CanvasLocation` | [Vector](engine/values.md#vector) | how large the map is on the screen, and where |
| `CenterLocation` | [Vector](engine/values.md#vector) | the place in its middle |
| `PlayerTransform` | [Transform](engine/values.md#transform) | where the player is |
| `Zoom` | number | how large it is drawn |
| `ShowingMapId` | integer | the map and the area it shows |
| `ShowingAreaId` | integer | the map and the area it shows |
| `IconSortType` | [E_MINIMAP_ICON_SORT_TYPE](enums.md#e_minimap_icon_sort_type) | which icons lie on top |
| `RotateMinimap` | boolean | whether it turns with the camera, and how far |
| `CameraAngle` | number | whether it turns with the camera, and how far |

### MissionCondData

One thing a quest asks for.

| Field | Type | |
| --- | --- | --- |
| `Type` | [E_MISSION_COND_TYPE](enums.md#e_mission_cond_type) | what it is |
| `ID` | integer | the number of the demon, the item or the event flag, by `Type` |
| `Num` | integer | how many |
| `CompleteOnFlag` | integer | the event flag that is set when it is done; 0 none |

### MissionData

Everything about a quest, as `smtvv.mission_data.GetMissionData` gives it: a copy.

| Field | Type | |
| --- | --- | --- |
| `MissionId` | integer | the quest's number; 0 when there is none |
| `SortID` | integer | its place in the list |
| `IsHideReward` | boolean | whether its reward is kept secret; off in every quest |
| `IsHideCond` | boolean | whether the log keeps secret what it asks for |
| `IsTimeAttack` | boolean | whether it runs against the time |
| `IsCondUnlimited` | boolean | whether the count goes on beyond what it asks for, for a score |
| `MajorType` | [E_MISSION_MAJOR_TYPE](enums.md#e_mission_major_type) | whether it is a main or a side quest |
| `Type` | [E_MISSION_TYPE](enums.md#e_mission_type) | what is to be done: beat somebody, bring something, … |
| `RepeatType` | [E_MISSION_REPEAT_TYPE](enums.md#e_mission_repeat_type) | whether it can be done again |
| `Rewards` | list of [MissionRewardData](structs.md#missionrewarddata) | up to 4 items it gives |
| `RewardMoney` | integer | the Macca it gives |
| `RewardExp` | integer | the experience it gives. A Godborn game has [a table of its own](mission_data.md) |
| `CompleteConds` | list of [MissionCondData](structs.md#missionconddata) | up to 4 things it asks for |
| `CompleteOnFlags` | list of integer | up to 3 event flags that are set when it ends |
| `CompleteOffFlags` | list of integer | up to 3 event flags that are cleared when it ends; none in every quest |
| `AllCompleteOnFlag` | integer | the event flag that is set when all it asks for is done; 0 none |
| `EntryOnFlag` | integer | the event flag that is set when it is taken on; 0 none |
| `EntryCond` | [MissionEntryCond](structs.md#missionentrycond) | what has to happen before it can be taken on |
| `TimeAttack` | [MissionTimeAttackData](structs.md#missiontimeattackdata) | its time |
| `PlaceMessageID` | list of integer | where it is, as up to 3 names by number: the part of the world, the place, a second place |
| `TargetIcons` | list of [MissionTargetIcon](structs.md#missiontargeticon) | up to 16 marks on the map |
| `ReportMapId` | integer | the map of the one to report to; 0 none |
| `ReportAreaId` | integer | the area of the one to report to |
| `ExpectedLevel` | integer | the level it is meant for; 0 none is shown |

### MissionEntryCond

What has to happen before a quest can be taken on. All of it must be true.

| Field | Type | |
| --- | --- | --- |
| `MissionIds` | list of integer | up to 3 quests that must be finished |
| `Level` | integer | the level the player needs; 0 in every quest |
| `CommonFlag` | integer | the event flag that must be set; 0 none |
| `OldFlag` | integer | the event flag that must be set in the Canon of Creation; 0 none |
| `NewFlag` | integer | the event flag that must be set in the Canon of Vengeance; 0 none |

### MissionRewardData

An item a quest gives.

| Field | Type | |
| --- | --- | --- |
| `ID` | integer | the item's number; 0 none |
| `Num` | integer | how many |

### MissionTargetIcon

A mark a quest puts on the map.

| Field | Type | |
| --- | --- | --- |
| `POIType` | [E_MINIMAP_POI_TYPE](enums.md#e_minimap_poi_type) | what kind of thing is marked |
| `mapId` | integer | its map |
| `AreaId` | integer | its area |
| `DataId` | integer | which one of its kind |

### MissionTimeAttackData

The time of a quest that runs against it.

| Field | Type | |
| --- | --- | --- |
| `MoonAgeNum` | integer | how many moon phases it lasts |
| `OnFlag` | integer | the event flag that is set when it is over |

### MissionTimeAttackInfo

A line the screen shows of a quest against the time.

| Field | Type | |
| --- | --- | --- |
| `MissionId` | integer | the quest's number |
| `InfoType` | [E_MISSION_TIME_ATTACK_INFO_TYPE](enums.md#e_mission_time_attack_info_type) | what it says: the time left, or the end |
| `Value1` | integer | its numbers |
| `Value2` | integer | its numbers |

### MissionUpdateInfo

A line the screen shows when a quest goes on.

| Field | Type | |
| --- | --- | --- |
| `MissionId` | integer | the quest's number |
| `CondIndex` | integer | which of the things it asks for, from 0 |
| `CurrentValue` | integer | how many are done |
| `CondData` | [MissionCondData](structs.md#missionconddata) | what is asked for |

### MitamaAnalyzeData

A script cannot read what is in it.

### MouseCursorState

Whether a part of the game shows the pointer.

| Field | Type | |
| --- | --- | --- |
| `SceneName` | string | the part |
| `bShow` | boolean | whether it is shown |
| `bForceShow` | boolean | whether it is shown whatever others say |

### MovieSceneFacialEventSectionData

A script cannot read what is in it.

### MultiDevilMagatsuhiSkillData

Whom a Magatsuhi skill of several demons needs.

| Field | Type | |
| --- | --- | --- |
| `m_SkillId` | integer | the skill's number; 0 when it is no such skill |
| `m_ItemID` | integer | the item that opens it |
| `m_DevilID` | list of integer | the demons who must be in the party, up to 5 |
| `m_DevilAttr` | list of [DevilAttrType](structs.md#devilattrtype) | the alignments two demons must have, when no demons are named |

### NaviDevilData

A demon navigator.

| Field | Type | |
| --- | --- | --- |
| `m_DevilID` | integer | the demon's number |
| `m_AddItemRate` | integer | what it adds to the chance of items at a hidden place, in percent |
| `m_ExcavateType` | integer | which kind of hidden places it finds, 1 to 5 |
| `m_OpenFlag` | integer | the event flag that is set when it joins you |

### NaviDevilGimmickActors

The hidden places of a kind that are on the map now.

| Field | Type | |
| --- | --- | --- |
| `m_Category` | integer | the kind |
| `m_Actors` | list of Actor | their objects |
| `m_ExistNum` | integer | how many are there |

### NaviDevilGimmickData

A hidden place the demon navigator finds: items, Macca or a battle.

| Field | Type | |
| --- | --- | --- |
| `m_MapID` | integer | the map |
| `m_Index` | integer | its number on that map |
| `m_ExcavateType` | integer | the kind of place, 1 to 5; -1 every navigator finds it |
| `m_StartFlag` | integer | 0 in every place |
| `m_EndFlag` | integer | 0 in every place |
| `m_NaviDevilCond` | list of integer | up to 4 navigators that are needed; none in every place |
| `m_ItemRate` | integer | the chance that there is something and no battle, in percent. The navigator's own is added |
| `m_EncountPackIndex` | integer | the pack its battle comes from, by the place's number in [the packs](rules/map-demons.md) of its map |
| `m_EncountOnFlag` | integer | 0 in every place |
| `m_ChainEncountRate` | integer | the base chance of [another battle at once](rules/battle.md#another-battle-at-once), in a hundred |
| `m_NoChainEncount` | boolean | whether no other battle can follow |
| `m_PlayerFirst` | boolean | whether the player has the first turn of that battle for sure |
| `m_ChainEncountPackIndex` | integer | the pack the battles after it come from |
| `m_ItemInfo` | list of [NaviDevilGimmickItemData](structs.md#navidevilgimmickitemdata) | up to 4 things to find; one is drawn |

### NaviDevilGimmickItemData

What is found at a hidden place.

| Field | Type | |
| --- | --- | --- |
| `m_IsItem` | boolean | whether it is an item |
| `m_IsMakka` | boolean | whether it is Macca |
| `m_ItemID` | integer | the item's number |
| `m_Num` | integer | how many, or how much Macca |
| `m_RandomNum` | integer | how much chance takes away or adds |
| `m_Rate` | integer | its share against the others |
| `m_OnFlag` | integer | the event flag that is set when it is found; 0 in every place |

### NkmData

A demon of the party, as `smtvv.party_data.GetNkmData` gives it: a copy. To change the demon, use the functions of [the party](party_data.md).

| Field | Type | |
| --- | --- | --- |
| `m_NaturalParam` | [AbilData](structs.md#abildata) | its stats without items and passive skills |
| `m_BuildParam` | [AbilData](structs.md#abildata) | what Incense and Balms added to them |
| `m_FortifyParam` | [AbilData](structs.md#abildata) | its stats with everything outside a battle |
| `m_StdParam` | [AbilData](structs.md#abildata) | its stats from its kind and the levels it gained with you, without what a fusion gave it at once; HP and MP are 0 here. Read from the numbers of 23 demons |
| `m_GardenDevilData` | [GardenDevilData](structs.md#gardendevildata) | how it stands to you in [the Demon Haunt](rules/demon-haunt.md) |
| `m_GlobalFlag` | integer | a sum: 2 it is in the party, 4 it fights |
| `m_HP` | integer | what it has now |
| `m_MP` | integer | what it has now |
| `m_Exp` | integer | its experience since it joined, by [the rules for levels](rules/level-up.md#what-a-level-costs) |
| `m_BadStatus` | integer | its ailments, a sum of bits: 1 shifted by the number in [E_BAD_STATUS](enums.md#e_bad_status) |
| `m_Level` | integer | its level |
| `m_Id` | integer | the demon's number, or 65535 for an empty place |
| `m_EncountCnt` | integer | 0 in all; what it counts is not known |
| `m_SkillSlotNum` | integer | how many skills it can have by itself. With the Miracles: `GetNkmSkillSlotNum` |
| `m_AutoSkillSlotNum` | integer | how many automatic skills it can have; 1 in all |
| `m_Skill` | list of [LearnSkill](structs.md#learnskill) | 8 places for its skills |
| `m_AutoSkill` | list of [LearnSkill](structs.md#learnskill) | 4 places for automatic skills; all empty |
| `m_DefenceAishou` | list of integer | its own affinities, in the order of [DevilBaseData](structs.md#devilbasedata) |
| `m_FortifyDefenceAishou` | list of integer | its affinities with its passive skills |
| `m_SkillTekisei` | list of integer | its kind's potentials, in the order of [DevilBaseData](structs.md#devilbasedata) |
| `m_BuildSkillTekisei` | list of integer | how often each potential was raised in the Demon Haunt or by a sutra |
| `m_FortifySkillTekisei` | list of integer | its potentials with everything |
| `m_BtlEntryCnt` | integer | how many battles it was in, up to 100 |
| `m_skillExIntervalCnt` | integer | how many levels it must still gain before [a new skill by itself](rules/level-up.md#a-new-skill-by-itself) is possible again |
| `m_GaveSoulGift` | integer | 1 if it gave its Essence |
| `m_UniqueSkill` | integer | its Innate Skill, by number |
| `m_IsBonusDevil` | boolean | whether it came with an extra of the game |
| `m_GlobalEntryId` | integer | its number in the order the demons joined; it stays with it when the places change |

### OneEncountData

A battle of the map, as `smtvv.encount_data.GetEncountData` gives it. [How they are chosen](rules/map-demons.md)

| Field | Type | |
| --- | --- | --- |
| `m_IsForceSurprise` | integer | 0 in every battle |
| `m_IsForcePreemptive` | integer | 0 in every battle |
| `m_NormalEnemyGroupLine` | integer | 0 in every battle |
| `m_BGM` | integer | its music, by number; 0 the usual |
| `m_OverrideBGM` | integer | its music while the Prime Minister's Nahobino fights; 0 the usual |
| `m_EnemyNotAutoUplifting` | integer | 0 in every battle but one, 1 in that; what it does is not known |
| `m_SubQuestId` | integer | 0 in every battle |
| `m_RowEncountRate` | integer | the chance of the first battle that follows; 100 in one battle, 0 in all others |
| `m_RowEncountId` | integer | the first battle that follows |
| `m_RowEncountRate2` | integer | the chance of the second battle that follows; 100 in one battle, 0 in all others |
| `m_RowEncountId2` | integer | the second battle that follows |
| `m_EnemyID` | list of integer | up to 8 enemies, by their number; 0 none |
| `m_IsDummy` | boolean | whether the row is unused; off in every row |

### PackEncount

A pack: the battles demons at a place of the map can start, as `smtvv.encount_data.GetEncountPackData` gives it. [What it all does](rules/map-demons.md)

| Field | Type | |
| --- | --- | --- |
| `m_MapID` | integer | the map |
| `m_Index` | integer | the place on it |
| `m_SymbolId` | integer | the demon you see; 0 the first enemy of the battle |
| `m_ChainEncountRate` | integer | the base chance of [another battle at once](rules/battle.md#another-battle-at-once), in a hundred |
| `m_ChainEncount_NotEntry` | boolean | whether these demons stay out of the battle of others |
| `m_NoChainEncount` | boolean | whether no other battle follows |
| `m_AllSymbolKill` | boolean | whether all demons of the area are beaten with it |
| `m_StartFlag` | integer | the event flag that opens it; 0 none |
| `m_EndFlag` | integer | the event flag that closes it; 0 none |
| `m_MitamaIndex_Makka` | integer | the place whose pack has the Saki Mitama; 0 none |
| `m_MitamaIndex_Hero` | integer | the place whose pack has the Kushi Mitama; 0 none |
| `m_MitamaIndex_Nkm` | integer | the place whose pack has the Ara Mitama; 0 none |
| `m_MitamaIndex_Miitsu` | integer | the place whose pack has the Nigi Mitama; 0 none |
| `m_MitamaRate` | integer | the chance of a Mitama by the extras of the game, in a hundred |
| `m_MitamaRate_NotDLC` | integer | the chance of a Mitama, in a thousand |
| `m_MitamaRate_Makka` | integer | the share of the Saki Mitama |
| `m_MitamaRate_Hero` | integer | the share of the Kushi Mitama |
| `m_MitamaRate_Nkm` | integer | the share of the Ara Mitama |
| `m_MitamaRate_Miitsu` | integer | the share of the Nigi Mitama |
| `m_MagatsuhiRate` | integer | the chance that a demon has Magatsuhi, in a thousand |
| `m_List` | list of [PackEncountCore](structs.md#packencountcore) | up to 15 battles |

### PackEncountCore

A battle of a pack.

| Field | Type | |
| --- | --- | --- |
| `m_Encount_id` | integer | the battle's number; 0 none |
| `m_Rate` | integer | its share against the others |

### PartnerData

Somebody who fights along without being in the party.

| Field | Type | |
| --- | --- | --- |
| `m_BaseData` | [NkmData](structs.md#nkmdata) | their data |
| `m_Name` | text | their name |
| `m_PartnerID` | [E_PARTNER_ID](enums.md#e_partner_id) | who it is |

### PathCurves

A line in space as curves.

| Field | Type | |
| --- | --- | --- |
| `Position` | [InterpCurveVector](engine/values.md#interpcurvevector) | the places |
| `Rotation` | [InterpCurveQuat](engine/values.md#interpcurvequat) | the directions |
| `Param1` | [InterpCurveFloat](engine/values.md#interpcurvefloat) | the eight numbers |
| `Param2` | [InterpCurveFloat](engine/values.md#interpcurvefloat) | the eight numbers |
| `Param3` | [InterpCurveFloat](engine/values.md#interpcurvefloat) | the eight numbers |
| `Param4` | [InterpCurveFloat](engine/values.md#interpcurvefloat) | the eight numbers |
| `Param5` | [InterpCurveFloat](engine/values.md#interpcurvefloat) | the eight numbers |
| `Param6` | [InterpCurveFloat](engine/values.md#interpcurvefloat) | the eight numbers |
| `Param7` | [InterpCurveFloat](engine/values.md#interpcurvefloat) | the eight numbers |
| `Param8` | [InterpCurveFloat](engine/values.md#interpcurvefloat) | the eight numbers |
| `ReparamTable` | [InterpCurveFloat](engine/values.md#interpcurvefloat) | which place of the curves a distance along the line has |

### PathPoint

A point of a line in space.

| Field | Type | |
| --- | --- | --- |
| `InputKey` | number | its place along the line |
| `Position` | [Vector](engine/values.md#vector) | where it is |
| `ArriveTangent` | [Vector](engine/values.md#vector) | how the line comes in |
| `LeaveTangent` | [Vector](engine/values.md#vector) | how it goes on |
| `Rotation` | [Quat](engine/values.md#quat) | how something on the line is turned there |
| `Param1` | number | eight numbers for whoever uses the line |
| `Param2` | number | eight numbers for whoever uses the line |
| `Param3` | number | eight numbers for whoever uses the line |
| `Param4` | number | eight numbers for whoever uses the line |
| `Param5` | number | eight numbers for whoever uses the line |
| `Param6` | number | eight numbers for whoever uses the line |
| `Param7` | number | eight numbers for whoever uses the line |
| `Param8` | number | eight numbers for whoever uses the line |
| `Type` | [ESplinePointType](engine/values.md#esplinepointtype) | whether the line is straight or curved there |

### PieceData

What a piece is that lies around or comes out of something.

| Field | Type | |
| --- | --- | --- |
| `m_Type` | [E_PIECE_TYPE](enums.md#e_piece_type) | what kind of thing it is |
| `m_Param` | integer | which item, or how much |
| `m_Num` | integer | how many; 1 in every piece |

### PlayerGrowData

The Nahobino's stats at a level, without what the player gave.

| Field | Type | |
| --- | --- | --- |
| `m_HPMax` | integer | the maximum HP and MP |
| `m_MPMax` | integer | the maximum HP and MP |
| `m_Str` | integer | the stat |
| `m_Vit` | integer | the stat |
| `m_Mgi` | integer | the stat |
| `m_Agi` | integer | the stat |
| `m_Luc` | integer | the stat |

### PopUpIconEntry

A sign over a demon of the map: it saw you, it sleeps, or a demon navigator points at something.

| Field | Type | |
| --- | --- | --- |
| `m_IsExist` | boolean | whether it is there |
| `m_WorldLocation` | [Vector](engine/values.md#vector) | where it is in the world |
| `m_ScreenLocation` | [Vector](engine/values.md#vector) | and on the screen |
| `m_ImageScale` | number | how large it is drawn |
| `m_IconType` | [E_POP_UP_ICON_TYPE](enums.md#e_pop_up_icon_type) | which sign |
| `m_Owner` | CustomPawn | the demon |
| `m_Visibility` | [E_MINIMAP_VISIBILITY](enums.md#e_minimap_visibility) | whether it is on the screen, off it, or hidden |

### PressIcon

The Press Turn icons of a side. [How they are spent](rules/battle.md)

| Field | Type | |
| --- | --- | --- |
| `m_PressPoint` | integer | the solid icons |
| `m_PressPointHalf` | integer | all icons, solid and blinking |
| `m_ExtendInPressPoint` | integer | how many of the solid ones were added |

### PrevSkillArray

The skills somebody had before.

| Field | Type | |
| --- | --- | --- |
| `m_SkillIDArray` | list of integer | their numbers |

### ProjectSubLevelStatus

A part of the map, as it is loaded.

| Field | Type | |
| --- | --- | --- |
| `PackageName` | name | its path and its name |
| `BaseName` | string | its path and its name |
| `StreamingStatus` | [EProjectStreamingStatus](enums.md#eprojectstreamingstatus) | whether it is loaded and to be seen |
| `LODIndex` | integer | how coarse it is drawn; -1 as it is, by its name |
| `bPlayerInside` | boolean | whether the player is in it |
| `bShouldBeVisible` | boolean | whether it shall be seen |
| `bLightScenario` | boolean | whether it holds the light of a time of day |
| `bLightVolumeAdded` | boolean | whether its light for moving things is there and in use |
| `bVolumetricLightmapDataExist` | boolean | whether its light for moving things is there and in use |
| `bVolumetricLightmapAdded` | boolean | whether its light for moving things is there and in use |

### ProjectWindowState

The game's window on a PC.

| Field | Type | |
| --- | --- | --- |
| `WindowMode` | [EWindowsWindowMode](enums.md#ewindowswindowmode) | full screen, a window without a frame, or a window |
| `Resolution` | [IntPoint](engine/values.md#intpoint) | its size, in pixels |
| `MonitorIndex` | integer | which screen |
| `Position` | [Vector2D](engine/values.md#vector2d) | where on it |
| `bMaximized` | boolean | whether it fills the screen |

### RecordData

How a record is listed. The retail game has no such list: all are off.

| Field | Type | |
| --- | --- | --- |
| `m_SortId` | integer | its place in the list |
| `m_DispType` | [E_RECORD_DISP_TYPE](enums.md#e_record_disp_type) | whether it is a number or a time |
| `m_IsDisp` | boolean | whether it is listed |

### RelicData

A place with a relic, such as a vending machine.

| Field | Type | |
| --- | --- | --- |
| `m_MapID` | integer | its map; 0 for an unused row |
| `m_Index` | integer | its number on that map |
| `m_RebornTime` | integer | how many minutes until there is something again |
| `m_RebornRate` | integer | the chance of that, in percent |
| `m_RelicGroup` | list of [RelicGroupData](structs.md#relicgroupdata) | up to 3 things it can have; one is drawn |
| `m_OnFlag` | integer | the event flag that is set when it is used; 0 none |

### RelicGroupData

What a relic place can have.

| Field | Type | |
| --- | --- | --- |
| `m_ItemID` | integer | the item's number |
| `m_Num` | integer | how many |
| `m_Rate` | integer | its share against the others |

### RelicItemData

What a relic is, as `smtvv.item_data.GetRelicItemData` gives it. All 0 when the number is no relic.

| Field | Type | |
| --- | --- | --- |
| `m_ItemID` | integer | the item's number |
| `m_ItemKind` | integer | 3, a relic, by its number in [E_ITEM_KIND](enums.md#e_item_kind) |
| `m_SellingPrice` | integer | what a shop pays for it |
| `m_CreationModePrice` | integer | what a shop pays for it in a Godborn game |
| `m_SortId` | integer | its place in the menu |
| `m_NameSortId` | integer | its place in a list by name |

### RelicSaveBuffer

How much room an area has in the save for its things.

| Field | Type | |
| --- | --- | --- |
| `m_MapID` | integer | the map; 0 for an unused row |
| `m_AreaId` | integer | the area |
| `m_Buffer` | integer | for how many there is room |

### ResultData

What the result screen gets.

| Field | Type | |
| --- | --- | --- |
| `m_JoinData_Player` | [RESULT_JOINDATA](enums.md#result_joindata) | whether the protagonist fought |
| `m_JoinData_Nkm` | list of [RESULT_JOINDATA](enums.md#result_joindata) | for each of the 30 places of the player's stock, whether the demon fought, was in the stock or is dead |
| `m_ItemID` | list of integer | up to 10 items, by number; 0 none |
| `m_ItemCnt` | list of integer | how many of each |
| `m_Makka` | integer | the Macca |
| `m_Exp` | integer | 0 in the battles looked at |
| `m_MaxLevel` | integer | 0 in the battles looked at |
| `m_NewNkmIndex` | integer | the place in the stock of a demon that joined; -1 none |
| `m_EnableBattleResult` | boolean | whether the screen is shown |

### ResultTopCharaData

A member of the party on the result screen. `pTopData` of `BP_ResultMain_C` holds them while it is shown.

| Field | Type | |
| --- | --- | --- |
| `m_IsEmpty` | boolean | whether the place is empty |
| `m_BeforeLv` | integer | the level before and after |
| `m_DstLv` | integer | the level before and after |
| `m_HP` | integer | what they have and the maximum |
| `m_HP_Max` | integer | what they have and the maximum |
| `m_MP` | integer | what they have and the maximum |
| `m_MP_Max` | integer | what they have and the maximum |
| `m_Exp` | integer | the experience they got |
| `m_BefPercent` | integer | how full the bar of the level is before and after, in percent |
| `m_DstPercent` | integer | how full the bar of the level is before and after, in percent |
| `m_IsMaxEnd` | boolean | whether they reached the highest level |
| `m_DevilID` | integer | the demon's number, -1 for the Nahobino |

### ResultTopItem

An item on the result screen.

| Field | Type | |
| --- | --- | --- |
| `m_IconID` | integer | its picture, or -1 for none |
| `m_ItemID` | integer | the item's number, or 0 for an empty line |
| `m_Num` | integer | how many |

### RigRailPlayInfo

How a camera runs on its rail.

| Field | Type | |
| --- | --- | --- |
| `m_LockTarget` | boolean | whether it keeps looking at the target |
| `m_Reverse` | boolean | whether it runs backwards |
| `m_Loop` | boolean | whether it begins again |
| `m_Closed` | boolean | whether the rail is a ring |
| `m_IsPanCamera` | boolean | whether it stands and only turns |
| `m_TargetOffset` | [Vector](engine/values.md#vector) | how far beside the target it looks |
| `m_OriginType` | [E_RIG_RAIL_ORIGIN_TYPE](enums.md#e_rig_rail_origin_type) | whether the rail lies in the middle of the battle or at a character |
| `m_CoordinateType` | [E_RIG_RAIL_COORDINATE_TYPE](enums.md#e_rig_rail_coordinate_type) | whether it turns with that |
| `m_TargetSocketName` | name | the point of the target it looks at |
| `m_ChangeSpeedPoint` | number | where on the rail its speed changes, from 0 to 1 |
| `m_FirstPlaySpeed` | number | the speed before and after |
| `m_SecondPlaySpeed` | number | the speed before and after |
| `m_InterpRatio` | number | how fast its look follows |
| `m_Fovy` | number | how wide it sees, in degrees |

### RuntimeKawaiiHairParameter

The same as it is at this moment, for the animation Blueprint.

| Field | Type | |
| --- | --- | --- |
| `Settings` | [KawaiiPhysicsSettings](engine/values.md#kawaiiphysicssettings) | how stiff and heavy the strands are |
| `ForceCenter` | [Vector](engine/values.md#vector) | the push on the strands in the middle |
| `ForceRightA` | [Vector](engine/values.md#vector) | on those of the right side |
| `ForceRightB` | [Vector](engine/values.md#vector) | on those of the right side |
| `ForceRightC` | [Vector](engine/values.md#vector) | on those of the right side |
| `ForceLeftA` | [Vector](engine/values.md#vector) | on those of the left side |
| `ForceLeftB` | [Vector](engine/values.md#vector) | on those of the left side |
| `ForceLeftC` | [Vector](engine/values.md#vector) | on those of the left side |
| `Alpha` | number | how much of the movement shows |
| `PoseLocationApplyRate` | number | how much of the body's own movement goes into it |

### RyuketsuData

A Leyline Fount.

| Field | Type | |
| --- | --- | --- |
| `m_MapID` | integer | its map; 0 for an unused row |
| `m_AreaId` | integer | its area; 0 when the map has none |
| `m_Index` | integer | its number on that map |
| `m_WarpID` | integer | the place where the player appears |
| `m_SortId` | integer | its place in the warp window |
| `m_HideLabelL` | boolean | whether the window leaves out the part of the world |
| `m_LabelL` | name | the part of the world, as a label of the text table |
| `m_LabelM` | name | its name, as a label of the text table |
| `m_OnFlag` | integer | the event flag that is set when it is found; 0 none |
| `m_AutoOpenFlag` | integer | the event flag that opens it without a visit; 0 none |
| `m_AutoCloseFlag` | integer | the event flag that closes it; 0 none |
| `m_GardenLevelType` | [E_RYUKETSU_GARDEN_TYPE](enums.md#e_ryuketsu_garden_type) | which Demon Haunt it leads to |
| `m_ExpectedDevilLevel` | integer | the level of the place: finding it moves demons below that level more [to talk in the Demon Haunt](rules/demon-haunt.md) |

### SaveDataConvertResult

How the takeover of an old save went.

| Field | Type | |
| --- | --- | --- |
| `m_Success` | boolean | whether it did |

### SaveLoadHeaderData

A save as the list of saves shows it, as `smtvv.save_load.GetSaveLoadHeaderDataArray` gives it.

| Field | Type | |
| --- | --- | --- |
| `m_State` | integer | 0 the place is empty, 1 there is a save |
| `m_SlotIndex` | integer | its place, from 0 |
| `m_Version` | integer | the version of the save's format |
| `m_SaveType` | integer | 0 in every save; what others mean is not known |
| `m_Name` | string | the player's name |
| `m_DebugRandValue` | integer | a number of the makers' test list |
| `m_Date` | [DateTime](engine/values.md#datetime) | when it was saved |
| `m_Difficulty` | integer | the difficulty, by its number in [E_GAME_DIFFICULTY](enums.md#e_game_difficulty) |
| `m_TotalPlayTimeSec` | integer | how long it was played, in seconds |
| `m_BattlePartyData` | list of [BattlePartyData](structs.md#battlepartydata) | the four who fight |
| `m_LastRyuketsuTableIndex` | integer | the last Leyline Fount, by its row in the table |
| `m_ClearRound` | integer | which time the game is played: 2 is the first new cycle |
| `m_ClearAlignment` | integer | the endings that were seen, a sum of bits: 1 shifted by the number in [E_ALIGNMENT](enums.md#e_alignment) |
| `m_LoacationMessageId` | integer | the text with the place's name |
| `m_CanInherit` | boolean | whether a new cycle can start from it: the save the ending makes |
| `m_joinDlcFlag` | list of integer | which extras it has, in bits |
| `m_LanguageType` | integer | the language it was made in |
| `m_PlayNewOldRoute` | integer | which of the two stories it plays, by its number in [E_OldNewRoute](enums.md#e_oldnewroute): 1 the original one, 2 the new one |
| `m_EnablePlayGoLoad` | boolean | true for most saves from the first area. By its name: whether a console can load it before the whole game is installed |
| `m_IsTrialSave` | boolean | whether it is from the trial version |

### ScriptMessage

A message of the game: a label and its pages. Change it with [`smtvv.script_message`](../REFERENCE.md#smtvvscript_message).

| Field | Type | |
| --- | --- | --- |
| `MessageID` | integer | its number |
| `MessageLabel` | name | its label |
| `MessageTextPages` | list of text | the text of each page |
| `MessagePageData` | list of [ScriptMessagePageData](structs.md#scriptmessagepagedata) | who speaks each page, and the voice |
| `MessageIconData` | list of [ScriptMessageIconData](structs.md#scriptmessageicondata) | pictures on the page |

### ScriptMessageIconData

A picture on a page of a message.

| Field | Type | |
| --- | --- | --- |
| `m_Pos` | [Vector2D](engine/values.md#vector2d) | where it is |
| `m_Scale` | [Vector2D](engine/values.md#vector2d) | its size |
| `m_Type` | integer | which one |

### ScriptMessagePageData

Who speaks a page of a message.

| Field | Type | |
| --- | --- | --- |
| `Name` | string | the name over the text |
| `Voice` | string | the voice's name |
| `Cue` | SoundAtomCue | the sound |
| `LipSync` | CharaLipSync | how the lips move to it |

### ShinseiData

One of the golden lights that lie around, by its size.

| Field | Type | |
| --- | --- | --- |
| `m_Num` | integer | the Glory it gives |

### ShinseiSaveBuffer

How much room an area has in the save for its things.

| Field | Type | |
| --- | --- | --- |
| `m_MapID` | integer | the map; 0 for an unused row |
| `m_AreaId` | integer | the area |
| `m_Buffer` | integer | for how many there is room |

### ShopBuyTable

A row of what the shop sells.

| Field | Type | |
| --- | --- | --- |
| `ItemId` | integer | the item's number |
| `ShopListId` | integer | its place in the list |
| `StartFlag1` | integer | an event flag that opens it; it is sold from the start when both are 0 |
| `StartFlag2` | integer | another event flag that opens it: one of the two is enough |
| `EndFlag` | integer | the event flag from which it is sold no more; 0 in every row |

### ShopItemData

A line of a shop.

| Field | Type | |
| --- | --- | --- |
| `ItemId` | integer | the item's number |
| `bNewItem` | boolean | whether it has the "new" sign |

### ShopMimanItemData

Something Gustave gives for Miman.

| Field | Type | |
| --- | --- | --- |
| `ItemId` | integer | the item's number |
| `Num` | integer | how many |

### ShopMimanItemTable

What Gustave gives for a number of Miman.

| Field | Type | |
| --- | --- | --- |
| `MimanNum` | integer | how many Miman |
| `DispNameID` | integer | the text for it |
| `ItemList` | list of [ShopMimanItemData](structs.md#shopmimanitemdata) | the items |

### ShopSaveData

What the save remembers of the shops, one bit each.

| Field | Type | |
| --- | --- | --- |
| `m_MimanRewardFlag` | list of integer | the rewards for Miman that were taken |
| `m_NewItemFlag` | list of integer | the items that were seen |
| `m_CommonFlag` | list of integer | other things, by its name |

### SingleKeyboardTextSet

The texts of the window for a name.

| Field | Type | |
| --- | --- | --- |
| `m_DefaultText` | text | the name that is there at first |
| `m_HeaderText` | text | the line above |
| `m_OkText` | text | the button |
| `m_NgDialogNgWordText` | text | the answer to a forbidden word |
| `m_NgDialogSpaceText` | text | to a name of spaces |
| `m_NgDialogUnsupportedText` | text | to letters the game cannot draw |
| `m_OkConfirmDialogText` | text | the question whether it is right |

### SkillActionDesc

An action and all it did: what a skill's scene plays. `m_SkillActionDesc` of `BattleCharAction` holds the one that runs.

| Field | Type | |
| --- | --- | --- |
| `m_ActorIndex` | integer | the place of who acts; -1 when nothing runs |
| `m_TargetInfo` | list of [SkillActionTargetInfo](structs.md#skillactiontargetinfo) | what it did to each target |
| `m_SkillId` | integer | the skill's number; 0 a normal attack, -1 none |
| `m_ItemID` | integer | the item's number; -1 none |
| `m_Type` | [E_SKILL_TYPE](enums.md#e_skill_type) | `PHYSICAL_ATK` for every action in the battles looked at, for magic too |
| `m_ExtraAction` | [E_BTL_EXTRA_ACTION](enums.md#e_btl_extra_action) | what an ailment, or too few MP, made of it |
| `m_DrainInfo` | [SkillActionDrainInfo](structs.md#skillactiondraininfo) | what whoever acts gets back |
| `m_SkillMasterExecList` | list of integer | 0, four times, in the battles looked at |
| `m_ExtendAction` | list of [SkillActionExtend](structs.md#skillactionextend) | attacks of others that join in |
| `m_ReflexInfo` | list of [SkillActionTargetInfo](structs.md#skillactiontargetinfo) | what came back to whoever acts, when it was repelled |
| `m_CounterOccured` | boolean | whether somebody strikes back |
| `m_AddMagGauge` | integer | what it adds to the Magatsuhi gauge; 0 in the battles looked at, though the gauge rose |
| `m_AddReichi` | integer | what it adds to a gauge of old that the retail game does not have |
| `m_ActorBst` | integer | an ailment whoever acts gets from it, in the bits of [E_BAD_STATUS](enums.md#e_bad_status) |
| `m_MagatsuhiOtherActors` | list of integer | the places of those who take part in a Magatsuhi skill |
| `m_UnlockAchievements` | list of [EAchievementFlag](enums.md#eachievementflag) | the achievements it earns |

### SkillActionDrainInfo

What whoever acts gets back.

| Field | Type | |
| --- | --- | --- |
| `m_DrainHp` | integer | HP |
| `m_DrainMp` | integer | MP |

### SkillActionExtend

An attack of somebody else that joins in.

| Field | Type | |
| --- | --- | --- |
| `m_ExtendType` | [E_BTL_EXTEND_ACTION](enums.md#e_btl_extend_action) | what kind of attack |
| `m_ActorIndex` | integer | the place of whom it comes from |
| `m_SkillId` | integer | the skill |
| `m_TargetInfo` | [SkillActionTargetInfo](structs.md#skillactiontargetinfo) | what it did |

### SkillActionTargetInfo

What an action did to one target. The lists have one value for each hit.

| Field | Type | |
| --- | --- | --- |
| `m_Value` | list of [E_BTL_REFLECT_RES_TYPE](enums.md#e_btl_reflect_res_type) | what became of the hit: it hit, was blocked, repelled, drained, avoided … |
| `m_DamageHit` | list of [E_BTL_DAMAGE_HIT_TYPE](enums.md#e_btl_damage_hit_type) | whether it was critical or hit a weakness |
| `m_Damage` | list of integer | the damage it did, as the screen shows it; -1 none |
| `m_DamageReal` | list of integer | the HP the target lost by it: less when it had fewer left |
| `m_Rec` | list of integer | the HP it got back; -1 none |
| `m_DamageMP` | list of integer | the MP it lost; -1 none |
| `m_RecMP` | list of integer | the MP it got back; -1 none |
| `m_TargetIndex` | integer | the target's place |
| `m_FromIndex` | integer | the place of whom it came from |
| `m_CriticalLevel` | integer | 0 in the battles looked at |
| `m_Bst` | integer | the ailments it got, in the bits of [E_BAD_STATUS](enums.md#e_bad_status) |
| `m_RecBst` | integer | the ailments it lost, in the same way |
| `m_Aid` | [E_BTL_SKILL_ACTION_AID](enums.md#e_btl_skill_action_aid) | whether it got what the skill does beside its damage, such as a lowered stat |
| `m_DeadEffect` | [E_BTL_DEAD_EFFECT](enums.md#e_btl_dead_effect) | how it falls |
| `m_IsDead` | boolean | whether it fell |
| `m_IsCounter` | boolean | whether it strikes back |
| `m_IsNahobinoBreak` | boolean | `false` in the battles looked at |
| `m_IsResist` | boolean | whether its affinity made the damage less |
| `m_IsGuard` | boolean | whether it guarded |
| `m_IsCombo` | boolean | whether the screen says "combo" by it |
| `m_IsWeak` | boolean | whether it was hit in a weakness |
| `m_IsTetraja` | boolean | whether something kept it from falling at once |
| `m_IsIgnoreTargetEffect` | boolean | whether the scene shows nothing on it |
| `m_Kuishibari` | [E_KUISHIBARI_LEVEL](enums.md#e_kuishibari_level) | how it lived on after a hit that should have beaten it |
| `m_KuishibariSpendPartyIndex` | integer | the place of who paid for that; -1 nobody |

### SkillAutoErupt

What an automatic skill does, as `smtvv.skill_data.GetSkillAutoEruptData` gives it. Most of what such a skill does is in `m_AutoExtraEffect`. Many fields are left from an older design: they are 0 in all of the game's 263 automatic skills, and nothing in the game uses them.

| Field | Type | |
| --- | --- | --- |
| `m_Id` | integer | the skill's number; 0 for an active skill |
| `m_NameSortId` | integer | its place in a list by name |
| `m_ListSortId` | integer | its place in the game's own order |
| `m_UniqueType` | integer | whose it is: 0 anybody's, a demon's number for that demon's own, -1 the Nahobino's, -2 a demon's |
| `m_MaxHPValue` | integer | how much it adds to the maximum HP, in percent |
| `m_MaxMPValue` | integer | how much it adds to the maximum MP, in percent |
| `m_Counter` | integer | the chance to strike back, in percent |
| `m_FriendCounter` | integer | 0 in every skill; nothing uses it |
| `m_Str` | integer | how many points it adds to the stat; 0 in every skill of the game |
| `m_Vit` | integer | how many points it adds to the stat; 0 in every skill of the game |
| `m_Mgi` | integer | how many points it adds to the stat; 0 in every skill of the game |
| `m_Agi` | integer | how many points it adds to the stat; 0 in every skill of the game |
| `m_Luc` | integer | how many points it adds to the stat; 0 in every skill of the game |
| `m_CounterRate` | integer | 0 in every skill; nothing uses it |
| `m_BstRate` | integer | 0 in every skill; nothing uses it |
| `m_EXPRate` | integer | 0 in every skill; nothing uses it |
| `m_CriticalRate` | integer | 0 in every skill; nothing uses it |
| `m_Kantuu` | integer | an element's number in seven skills without a name, 0 in all others; nothing uses it |
| `m_WinRec` | integer | 0 in every skill; nothing uses it |
| `m_ClenchingType` | integer | how it survives a deadly attack: 1 with 1 HP, 2 with all HP |
| `m_Kind` | integer | 5 for one that changes an element, 6 for all others: its number in [E_SKILL_TYPE](enums.md#e_skill_type); nothing uses it |
| `m_Attr` | integer | the element it is about, by its number in [E_ATTRIBUTE_TYPE](enums.md#e_attribute_type); 29 healing |
| `m_EruptType` | integer | what it does with that element, by its number in [E_AUTO_SKILL_EFT_TYPE](enums.md#e_auto_skill_eft_type): 1 resists, 2 blocks, 3 repels, 4 drains |
| `m_Dead` | integer | 0 in every skill; nothing uses it |
| `m_Poison` | integer | 0 in every skill; nothing uses it |
| `m_Vertigo` | integer | 0 in every skill; nothing uses it |
| `m_Confuse` | integer | 0 in every skill; nothing uses it |
| `m_Charm` | integer | 0 in every skill; nothing uses it |
| `m_Sleep` | integer | 0 in every skill; nothing uses it |
| `m_Close` | integer | 0 in every skill; nothing uses it |
| `m_Stray` | integer | 0 in every skill; nothing uses it |
| `m_Stone` | integer | 0 in every skill; nothing uses it |
| `m_Dazzle` | integer | 0 in every skill; nothing uses it |
| `m_Burn` | integer | 0 in every skill; nothing uses it |
| `m_Freeze` | integer | 0 in every skill; nothing uses it |
| `m_Shock` | integer | 0 in every skill; nothing uses it |
| `m_Laceration` | integer | 0 in every skill; nothing uses it |
| `m_Mud` | integer | 0 in every skill; nothing uses it |
| `m_Phisics` | integer | 1 if the resistance it gives is to this element; the game goes by `m_Attr` |
| `m_Fire` | integer | 1 if the resistance it gives is to this element; the game goes by `m_Attr` |
| `m_Ice` | integer | 1 if the resistance it gives is to this element; the game goes by `m_Attr` |
| `m_Thunder` | integer | 1 if the resistance it gives is to this element; the game goes by `m_Attr` |
| `m_Wind` | integer | 1 if the resistance it gives is to this element; the game goes by `m_Attr` |
| `m_Dark` | integer | 1 if the resistance it gives is to this element; the game goes by `m_Attr` |
| `m_Light` | integer | 1 if the resistance it gives is to this element; the game goes by `m_Attr` |
| `m_Rank` | integer | its rank, 0 to 31. [Fusion](rules/fusion.md) uses it to choose and to price |
| `m_Keishou` | integer | 1 if fusion can hand it on |
| `m_LibEntry` | integer | 1 if it counts as a skill the player can know |
| `m_GetSkillSource` | integer | 1 to 20 for skills fusion can hand on; nothing uses it |
| `m_IsUniqueSkill` | integer | 1 for an Innate Skill |
| `m_AutoExtraEffect` | list of [AutoSkillExtraEffectData](structs.md#autoskillextraeffectdata) | the two effects it has |

### SkillBaseData

What an active skill is, as `smtvv.skill_data.GetSkillBaseData` gives it: a copy. Where a field is said to be 0 in every skill, that is what the game's 765 skills have, and whether anything reads it is not known.

| Field | Type | |
| --- | --- | --- |
| `m_Id` | integer | the skill's number; -1 when there is none, 0 for an automatic skill |
| `m_MP` | integer | its MP cost before potentials |
| `m_Limited` | integer | who can use it, by its number in [E_SKILL_LIMITED](enums.md#e_skill_limited); 0, everybody, in every skill |
| `m_SkillType` | integer | what kind it is, by its number in [E_SKILL_TYPE](enums.md#e_skill_type) |
| `m_HitStamp` | integer | the mark a hit leaves on the screen, by its number in [E_SKILL_HIT_STAMP_TYPE](enums.md#e_skill_hit_stamp_type) |
| `m_NameSortId` | integer | its place in a list by name; 999 for skills no list shows |
| `m_ListSortId` | integer | its place in the game's own order |
| `m_UniqueType` | integer | whose it is: 0 anybody's, a demon's number for that demon's own, -1 the Nahobino's, -3 an enemy's |
| `m_Icon` | integer | its icon, by its number in [E_SKILL_ICON](enums.md#e_skill_icon) |
| `m_TekiseiType` | list of integer | what the potential changes, up to 3 of them: 1 damage, 2 the chance of an ailment, 3 healing, 4 the MP cost of healing and support, 5 that of attacks and ailment skills ([how much](rules/battle.md#skill-potential)) |
| `m_Target` | integer | whom it can hit, by its number in [E_SKILL_TARGET](enums.md#e_skill_target) |
| `m_UseScene` | integer | where it can be used, by its number in [E_SKILL_ENABLE_SCENE](enums.md#e_skill_enable_scene): 1 on the map, 2 in battle, 3 in both |
| `m_AtkNum` | integer | how often it hits at least |
| `m_AtkNumMax` | integer | how often it hits at most |
| `m_CriticalRate` | integer | added to its chance of a critical hit, in percent; 200 for a skill that always hits critically |
| `m_NahobinoMotion` | integer | how the Nahobino moves for it, by its number in [E_NAHOBINO_SKILL_MOTION](enums.md#e_nahobino_skill_motion) |
| `m_AtkVal` | integer | its power in percent; 0 when it does no damage |
| `m_ActVal` | integer | 100 for nearly every skill, 0 for some Magatsuhi skills; what it does is not known |
| `m_StanVal` | integer | 100 for nearly every attack; what it does is not known |
| `m_HitRate` | integer | its chance to hit in percent; 255 for healing, support and Magatsuhi skills |
| `m_Bst` | integer | the ailments it can cause, a sum of bits: 1 shifted by the number in [E_BAD_STATUS](enums.md#e_bad_status) |
| `m_HPUpRate` | integer | how far it can raise HP above their maximum, in percent of it: 125, 175 or 225; 0 not at all |
| `m_Kantuu` | integer | 1 if it pierces |
| `m_MoonAgeTurn` | integer | 0 in every skill |
| `m_BstRate` | integer | the chance of its ailment in percent, before [everything else](rules/battle.md#ailments) |
| `m_RecBst` | integer | what it cures: an ailment by its number in [E_BAD_STATUS](enums.md#e_bad_status), so 1 brings back who has fallen; 100 poison, confusion, charm, sleep, seal and mirage together, 103 those and the fallen; 0 nothing |
| `m_ComboBst` | integer | 0 in every skill |
| `m_AidTime` | integer | how many turns its change of stats lasts |
| `m_Maka` | integer | ranks it adds to magic attack: 1, 2, 4 or -1. -9 lowers to the least, -11 raises to the most, -12 takes raises away and lowers by one |
| `m_Taru` | integer | ranks it adds to physical attack, as `m_Maka` |
| `m_Raku` | integer | ranks it adds to defence, as `m_Maka` |
| `m_Suku` | integer | ranks it adds to accuracy and evasion, as `m_Maka` |
| `m_Tetorajya` | integer | 0 in every skill |
| `m_TetMakTurn` | integer | how many turns its barrier lasts |
| `m_Phisics` | integer | what its barrier does with this element: 2 blocks it, 3 repels it |
| `m_Fire` | integer | what its barrier does with this element: 2 blocks it, 3 repels it |
| `m_Ice` | integer | what its barrier does with this element: 2 blocks it, 3 repels it |
| `m_Thunder` | integer | what its barrier does with this element: 2 blocks it, 3 repels it |
| `m_Wind` | integer | what its barrier does with this element: 2 blocks it, 3 repels it |
| `m_Dark` | integer | what its barrier does with this element: 2 blocks it, 3 repels it |
| `m_Light` | integer | what its barrier does with this element: 2 blocks it, 3 repels it |
| `m_RecVal` | integer | how much HP it heals; 4000 heals fully. An attack that drains has 0 |
| `m_RecRate` | integer | the part of the target's maximum HP it heals on top, in percent |
| `m_AbsorbHPRate` | integer | the part of its damage the user gets as HP, in percent |
| `m_AbsorbMPRate` | integer | the part of its damage the user gets as MP, in percent |
| `m_DeadEffect` | integer | how somebody it defeats falls, by its number in [E_BTL_DEAD_EFFECT](enums.md#e_btl_dead_effect) |
| `m_Rank` | integer | its rank, 0 to 31. [Fusion](rules/fusion.md) uses it to choose and to price |
| `m_Keishou` | integer | 1 if fusion can hand it on |
| `m_LibEntry` | integer | 1 if it counts as a skill the player can know |
| `m_Pad` | integer | nothing |
| `m_GetSkillSource` | integer | 0 in every skill |
| `m_IsMagatsuhiSkill` | integer | 1 for the player's Magatsuhi skills, 2 for the enemies' |
| `m_UseGroupMagatsuhiSkill` | list of integer | the two races whose Magatsuhi skill it is, by number |
| `m_LibCost` | integer | 0 in every skill |
| `m_MasterCost` | integer | a price between 220 and 22,845; what is paid with it is not known |
| `m_HitCallSkillID` | integer | the skill that follows when it hits; 0 none |
| `m_MasterEftID` | list of integer | up to 4 numbers left from raising a skill's level, which the game does not show |
| `m_ExtraEffect` | list of [E_SKILL_EXTRA_EFFECT](enums.md#e_skill_extra_effect) | up to 4 special effects; [their strength](../assets/skills/SkillData.md#table-extra_effects) is in a table of its own |
| `m_AtkAttr` | list of integer | up to 4 elements or ailments, by their number in [E_ATTRIBUTE_TYPE](enums.md#e_attribute_type); 32 none |
| `m_TekiseiCategory` | list of integer | the potentials that can count for it, by their number in [E_SKILL_TEKISEI_CATEGORY](enums.md#e_skill_tekisei_category); the higher one does. 13 none |
| `m_OverwriteInfo` | list of [SkillOverwriteInfo](structs.md#skilloverwriteinfo) | up to 2 things that change when a condition is met, such as more power on a critical hit |
| `m_EnableSkip` | boolean | whether its scene can be skipped |
| `m_EnableShowSkillName` | boolean | whether its name appears when it is used |
| `m_UnaffectedClose` | integer | 1 if the user can use it while Sealed |
| `m_UnaffectedConfuseAndCharm` | integer | 1 if the user can use it while confused or charmed |
| `m_ConvertItemEffect` | integer | 1 if it plays the scene of an item |

### SkillCriticalValueOne

What the skill menu shows of a fighter's skills. Every list has a line for each skill, and the ordinary attack as the first.

| Field | Type | |
| --- | --- | --- |
| `m_SkillId` | list of integer | the skill's number; -1 for the ordinary attack |
| `m_Value` | list of integer | 1 if it is sure to win a Press Turn icon: it is sure to be critical, or it hits a weakness that is known. In the row for all enemies: with one of them |
| `m_Cost` | list of integer | its cost in MP, with the potentials |
| `m_IsSkillCost` | list of boolean | whether that can be paid; for a Magatsuhi skill whether the gauge is full |
| `m_Valid` | list of boolean | whether it can be used now |
| `m_IsYugamiTarget` | list of boolean | by its name whether it is for places in the world and not for a battle |
| `m_NotNkmCost` | list of boolean | for a Magatsuhi skill whether the demons it needs are missing |
| `m_TargetIndex` | integer | the enemy's place; -1 in the row for all together |

### SkillGetItemData

An item that teaches a skill. The game has no such item: `m_ItemID` is always -1 and the rest 0.

| Field | Type | |
| --- | --- | --- |
| `m_ItemID` | integer | the item's number; -1 none |
| `m_LerningSkillID` | integer | the skill it teaches |
| `m_SortId` | integer | its place in the menu |
| `m_NameSortId` | integer | its place in a list by name |
| `m_Kind` | integer | its kind |
| `m_HaveMax` | integer | how many the party can carry |
| `m_BuyingPrice` | integer | what it costs |
| `m_SellingPrice` | integer | what a shop pays for it |
| `m_NeedItemArray` | list of [SkillGetNeedItem](structs.md#skillgetneeditem) | what it is made of |

### SkillGetNeedItem

What an item that teaches a skill is made of.

| Field | Type | |
| --- | --- | --- |
| `m_ItemID` | integer | the item's number |
| `m_NeedNum` | integer | how many of it |

### SkillInfoMess

The message a skill shows in battle, such as "Attack greatly up!".

| Field | Type | |
| --- | --- | --- |
| `m_Id` | integer | the skill's number; -1 when it has no message |
| `m_UseMesID` | integer | the message's number; -1 none |
| `m_UseMasterMesID` | integer | a second message; never one in the game |
| `m_MsgTime` | number | how many seconds it stays |
| `m_MsgTiming` | integer | when it comes, by its number in [E_SKILL_INFO_MESS_TIMING](enums.md#e_skill_info_mess_timing) |
| `m_ActorNameOn` | integer | 1 if the user's name stands in it |
| `m_TargetNameOn` | integer | 1 if the target's name stands in it |
| `m_OverwriteCondition` | integer | 1 if a Miracle that strengthens support shows another message: its number in [E_SKILLINFO_CONDITION](enums.md#e_skillinfo_condition) |
| `m_OverwriteMesID` | integer | that other message's number |
| `m_SE_Type` | integer | the sound that comes with it: 2 a raise, 3 a fall, 5 a revival; 0 none |
| `m_pad0` | integer | nothing |
| `m_pad1` | integer | nothing |
| `m_pad2` | integer | nothing |

### SkillOverwriteInfo

Something of a skill that changes when a condition is met.

| Field | Type | |
| --- | --- | --- |
| `m_OverwriteCondition` | [E_OVERWRITE_CONDITION](enums.md#e_overwrite_condition) | when it changes: on a weakness, on a critical hit, by the target's ailment, … |
| `m_OverwriteSubCondition` | integer | which ailment the target must have for `TARGET_BST`, by its number in [E_BAD_STATUS](enums.md#e_bad_status) |
| `m_OverwriteFormula` | [E_OVERWRITE_FORMULA](enums.md#e_overwrite_formula) | what changes: its power, the chance to defeat at once, how far MP are healed, … |
| `m_OverwriteValue` | integer | the new number, such as the power or the chance in percent |

### SortMouseBaseData

The window for the order of a list, with the mouse.

| Field | Type | |
| --- | --- | --- |
| `m_bSortParameter` | boolean | whether it is open |
| `m_bLockSortMouseClick` | boolean | whether it takes no clicks |
| `m_SortListIndex` | integer | the order that is chosen |
| `m_SortDispIndex` | integer | its line on the screen |
| `m_SortOffsetIndex` | integer | the first line on the screen |
| `m_SortElementIndex` | integer | the line under the pointer, by its name |

### SpecialFusionResultDevil

What a special fusion makes, for its list.

| Field | Type | |
| --- | --- | --- |
| `DevilID` | integer | the demon's number |
| `Type` | [E_UNITECHARAPANEL_DEVILDATATYPE](enums.md#e_unitecharapanel_devildatatype) | where it is from, as the panel shows it |
| `Cost` | integer | what it costs |
| `Exp` | integer | its experience |
| `Lv` | integer | its level |
| `Hp` | integer | its HP and MP |
| `Mp` | integer | its HP and MP |

### SpecialFusionSourceDevil

A demon a special fusion needs, for its list.

| Field | Type | |
| --- | --- | --- |
| `DevilID` | integer | the demon's number |
| `Type` | [E_UNITECHARAPANEL_DEVILDATATYPE](enums.md#e_unitecharapanel_devildatatype) | whether it is in the stock or from the Compendium |
| `Cost` | integer | what it costs from there |

### ST_BtnHelp_ColorInfo_byEnum

Which line of the help is bright and which is grey.

| Field | Type | |
| --- | --- | --- |
| `TargetMapping` | [E_BTN_HELP_MAPPING_KEY_TYPE](enums.md#e_btn_help_mapping_key_type) | the button |
| `IsActiveColor` | boolean | true for bright |

### ST_BtnHelp_ColorInfo_byIdx

Which line of the help is bright and which is grey.

| Field | Type | |
| --- | --- | --- |
| `BtnHelpIndex` | integer | the line's number |
| `IsActiveColor` | boolean | true for bright |

### ST_DevilPostData

The places around a demon where others can stand.

| Field | Type | |
| --- | --- | --- |
| `ValidArea` | integer | how many can be used |
| `VerticalMax` | integer | how many there are in length, width and height |
| `HorizontalMax` | integer | how many there are in length, width and height |
| `TallMax` | integer | how many there are in length, width and height |
| `PostChip` | list of integer | the places |

### ST_DirectionalLightParameter

The rays of the sun or moon. The values are those of Unreal's light.

| Field | Type | |
| --- | --- | --- |
| `OcclusionMaskDarkness` | number | how dark their shadows in the fog are |
| `BloomScale` | number | how strongly they glow, from which brightness, up to which, and in which colour |
| `BloomThreshold` | number | how strongly they glow, from which brightness, up to which, and in which colour |
| `BloomMaxBrightness` | number | how strongly they glow, from which brightness, up to which, and in which colour |
| `BloomTint` | [Color](engine/values.md#color) | how strongly they glow, from which brightness, up to which, and in which colour |

### ST_EnvCtrl_Special

How the edge of the picture looks in a Magatsuhi battle.

| Field | Type | |
| --- | --- | --- |
| `Intensity` | number | how far the colours split |
| `StartOffset` | number | from how far off the middle |
| `Misc` | [LinearColor](engine/values.md#linearcolor) | the tint |

### ST_HeightFogParameter

The fog of a map. The values are those of Unreal's fog.

| Field | Type | |
| --- | --- | --- |
| `FogDensity` | number | how thick it is, how fast it thins with height, and how much higher it begins |
| `FogHeightFalloff` | number | how thick it is, how fast it thins with height, and how much higher it begins |
| `FogHeightOffset` | number | how thick it is, how fast it thins with height, and how much higher it begins |
| `InscatteringColor` | [LinearColor](engine/values.md#linearcolor) | its colour |
| `DirectionalInscatteringExponent` | number | its glow around the sun: how narrow, from how far, which colour |
| `DirectionalInscatteringStartDistance` | number | its glow around the sun: how narrow, from how far, which colour |
| `DirectionalInscatteringColor` | [LinearColor](engine/values.md#linearcolor) | its glow around the sun: how narrow, from how far, which colour |
| `PrimaryFogDensity` | number | the same as the first two, for the main fog |
| `PrimaryFogHeightFalloff` | number | the same as the first two, for the main fog |
| `StartDistance` | number | from how far away it begins, in centimetres |

### ST_LightParam

The light and the colours of a map at one phase of the moon. A name beginning `MPC_` is a value all materials of the map share.

| Field | Type | |
| --- | --- | --- |
| `DL_Intensity` | number | the sun or moon |
| `SKY_Intensity` | number | the light from the sky |
| `PP_ExposureCompensation` | number | how bright the picture is made, and between which limits |
| `PP_Exposure_MinBrightness` | number | how bright the picture is made, and between which limits |
| `PP_Exposure_MaxBrightness` | number | how bright the picture is made, and between which limits |
| `DL_Color` | [LinearColor](engine/values.md#linearcolor) | the sun or moon |
| `SKY_Color` | [LinearColor](engine/values.md#linearcolor) | the light from the sky |
| `AtomFog_Color` | [LinearColor](engine/values.md#linearcolor) | the fog |
| `MPC_PP_Screen_Color` | [LinearColor](engine/values.md#linearcolor) | a tint over the picture, in its shadows and at its top |
| `MPC_PP_Screen_ShadowColor` | [LinearColor](engine/values.md#linearcolor) | a tint over the picture, in its shadows and at its top |
| `MPC_PP_Top_Color` | [LinearColor](engine/values.md#linearcolor) | a tint over the picture, in its shadows and at its top |
| `MPC_Celestial_Screen_Color` | [LinearColor](engine/values.md#linearcolor) | the same for the sky |
| `MPC_Celestial_Screen_ShadowColor` | [LinearColor](engine/values.md#linearcolor) | the same for the sky |
| `MPC_LS_Sand_Multi_Color` | [LinearColor](engine/values.md#linearcolor) | the sand of the ground: its colour, far away, its glitter, from where on, how softly, and its glow |
| `MPC_Object_Sand_Color` | [LinearColor](engine/values.md#linearcolor) | sand and rock on buildings and things |
| `MPC_Smoke_Color` | [LinearColor](engine/values.md#linearcolor) | smoke |
| `MPC_Celestial_Central_Fade_Distance` | number | where the sky fades, in the middle and at the top |
| `MPC_Celestial_Central_Fade_Border` | number | where the sky fades, in the middle and at the top |
| `MPC_Celestial_Top_Fade_Distance` | number | where the sky fades, in the middle and at the top |
| `MPC_Celestial_Top_Fade_Border` | number | where the sky fades, in the middle and at the top |
| `MPC_LS_Sand_Far_Position` | number | the sand of the ground: its colour, far away, its glitter, from where on, how softly, and its glow |
| `MPC_LS_Sand_Far_Gradation` | number | the sand of the ground: its colour, far away, its glitter, from where on, how softly, and its glow |
| `MPC_LS_Height_Color` | [LinearColor](engine/values.md#linearcolor) | the ground by height, below and in far depths |
| `MPC_LS_UnderMask_Color` | [LinearColor](engine/values.md#linearcolor) | the ground by height, below and in far depths |
| `MPC_LS_DepthBlack_Far_Color` | [LinearColor](engine/values.md#linearcolor) | the ground by height, below and in far depths |
| `MPC_LS_Rock_Color` | [LinearColor](engine/values.md#linearcolor) | the rock of the ground, near and far |
| `MPC_LS_Rock_Far_Color` | [LinearColor](engine/values.md#linearcolor) | the rock of the ground, near and far |
| `MPC_LS_Sand_Stardust_Color` | [LinearColor](engine/values.md#linearcolor) | the sand of the ground: its colour, far away, its glitter, from where on, how softly, and its glow |
| `MPC_LS_Sand_Far_Color` | [LinearColor](engine/values.md#linearcolor) | the sand of the ground: its colour, far away, its glitter, from where on, how softly, and its glow |
| `MPC_Object_Rock_Color` | [LinearColor](engine/values.md#linearcolor) | sand and rock on buildings and things |
| `MPC_Moon_Color` | [LinearColor](engine/values.md#linearcolor) | the moon |
| `MPC_Tree_Color` | [LinearColor](engine/values.md#linearcolor) | trees, and their glow |
| `MPC_Tree_EmissiveColor` | [LinearColor](engine/values.md#linearcolor) | trees, and their glow |
| `MPC_Grass_Top_Color` | [LinearColor](engine/values.md#linearcolor) | grass, at its tips and below |
| `MPC_Grass_Under_Color` | [LinearColor](engine/values.md#linearcolor) | grass, at its tips and below |
| `MPC_Window_fSpec_Color` | [LinearColor](engine/values.md#linearcolor) | the shine of windows |
| `MPC_LS_Sand_Fresnel_Intensity` | number | the sand of the ground: its colour, far away, its glitter, from where on, how softly, and its glow |
| `MPC_LS_Sand_FResnel_Range` | number | the sand of the ground: its colour, far away, its glitter, from where on, how softly, and its glow |
| `MPC_LS_Plant_Far_Core_Color` | [LinearColor](engine/values.md#linearcolor) | far plants, inside and at the edge |
| `MPC_LS_Plant_Far_Edge_Color` | [LinearColor](engine/values.md#linearcolor) | far plants, inside and at the edge |
| `MPC_Grass2_Root_Color` | [LinearColor](engine/values.md#linearcolor) | grass, at its tips and below |
| `MPC_Grass2_Tip_Color` | [LinearColor](engine/values.md#linearcolor) | grass, at its tips and below |
| `MPC_Fairy_Effect` | number | by its name the light of the fairies' forest |
| `MPC_Desaturation` | number | how grey the map is |
| `EFF_RangeMax` | number | up to how far, from how far and how many near effects of dust and sand there are |
| `EFF_RangeMin` | number | up to how far, from how far and how many near effects of dust and sand there are |
| `EFF_Near_Max` | integer | up to how far, from how far and how many near effects of dust and sand there are |
| `EFF_Color` | [LinearColor](engine/values.md#linearcolor) | the colours of effects, as in [ST_MapB_EffectParam](structs.md#st_mapb_effectparam) |
| `EFF_ShadowColor` | [LinearColor](engine/values.md#linearcolor) | the colours of effects, as in [ST_MapB_EffectParam](structs.md#st_mapb_effectparam) |
| `EFF_Water_Color` | [LinearColor](engine/values.md#linearcolor) | the colours of effects, as in [ST_MapB_EffectParam](structs.md#st_mapb_effectparam) |
| `EFF_Water_ShadowColor` | [LinearColor](engine/values.md#linearcolor) | the colours of effects, as in [ST_MapB_EffectParam](structs.md#st_mapb_effectparam) |
| `EFF_Foliage_Color` | [LinearColor](engine/values.md#linearcolor) | the colours of effects, as in [ST_MapB_EffectParam](structs.md#st_mapb_effectparam) |
| `EFF_Foliage_ShadowColor` | [LinearColor](engine/values.md#linearcolor) | the colours of effects, as in [ST_MapB_EffectParam](structs.md#st_mapb_effectparam) |
| `EFF_Dust_Color` | [LinearColor](engine/values.md#linearcolor) | the colours of effects, as in [ST_MapB_EffectParam](structs.md#st_mapb_effectparam) |
| `MG_Chromatic_Intensity` | number | the edge of the picture in a Magatsuhi battle, as in [ST_EnvCtrl_Special](structs.md#st_envctrl_special) |
| `MG_Chromatic_StartOffset` | number | the edge of the picture in a Magatsuhi battle, as in [ST_EnvCtrl_Special](structs.md#st_envctrl_special) |
| `MG_ColorGrading_MiscColor` | [LinearColor](engine/values.md#linearcolor) | the edge of the picture in a Magatsuhi battle, as in [ST_EnvCtrl_Special](structs.md#st_envctrl_special) |
| `Daath_MobColor` | [LinearColor](engine/values.md#linearcolor) | the colour of the shadows that wander in Da'at, by its name |
| `MPC_PP_GC_Global_Saturation` | [LinearColor](engine/values.md#linearcolor) | the colours of the whole picture: how strong, how hard, the middle, the bright and the dark tones |
| `MPC_PP_GC_Global_Contrast` | [LinearColor](engine/values.md#linearcolor) | the colours of the whole picture: how strong, how hard, the middle, the bright and the dark tones |
| `MPC_PP_GC_Global_Gamma` | [LinearColor](engine/values.md#linearcolor) | the colours of the whole picture: how strong, how hard, the middle, the bright and the dark tones |
| `MPC_PP_GC_Global_Gain` | [LinearColor](engine/values.md#linearcolor) | the colours of the whole picture: how strong, how hard, the middle, the bright and the dark tones |
| `MPC_PP_GC_Global_Offset` | [Vector](engine/values.md#vector) | the colours of the whole picture: how strong, how hard, the middle, the bright and the dark tones |
| `MPC_AO_Intensity` | number | how dark corners are |
| `MPC_AO_Power` | number | how dark corners are |
| `MPC_AO_Bias` | number | how dark corners are |
| `MPC_GI_Color` | [LinearColor](engine/values.md#linearcolor) | the colour of light that comes back from the ground |

### ST_MapB_EffectParam

The colours of effects on a map.

| Field | Type | |
| --- | --- | --- |
| `EFF_Color` | [LinearColor](engine/values.md#linearcolor) | smoke and dust, in light and in shadow |
| `EFF_ShadowColor` | [LinearColor](engine/values.md#linearcolor) | smoke and dust, in light and in shadow |
| `EFF_Water_Color` | [LinearColor](engine/values.md#linearcolor) | water |
| `EFF_Water_ShadowColor` | [LinearColor](engine/values.md#linearcolor) | water |
| `EFF_Foliage_Color` | [LinearColor](engine/values.md#linearcolor) | leaves |
| `EFF_Foliage_ShadowColor` | [LinearColor](engine/values.md#linearcolor) | leaves |
| `EFF_Dust_Color` | [LinearColor](engine/values.md#linearcolor) | dust from steps |
| `EnableShadow` | boolean | whether the shadow counts |

### StaffRollData

A line of the credits.

| Field | Type | |
| --- | --- | --- |
| `OrganizationName` | string | the company or part above it |
| `TitleName` | string | the title |
| `LeftName` | string | the name on the left |
| `RightName` | string | the name on the right |
| `TextureRef` | string | the path of a picture; empty for a line of text |
| `LineSpace` | number | the space below it |

### StatusAddSkillData

A skill a demon learns later.

| Field | Type | |
| --- | --- | --- |
| `m_Level` | integer | at which level |
| `m_SkillId` | integer | the skill's number |

### StatusSkillData

A skill on the status screen.

| Field | Type | |
| --- | --- | --- |
| `m_LearnType` | [E_LEARN_SKILL_TYPE](enums.md#e_learn_skill_type) | whether it is its own, or `E_LEARN_SKILL_LIB` |
| `m_SkillId` | integer | the skill's number |
| `m_SkillCount` | integer | how often it was raised |
| `m_BulidSkillCount` | integer | the same with what is chosen now, before it is confirmed |
| `m_IsAuto` | boolean | whether it works by itself |

### StatusSkillTekisei

A potential on the status screen.

| Field | Type | |
| --- | --- | --- |
| `m_Category` | [E_SKILL_TEKISEI_CATEGORY](enums.md#e_skill_tekisei_category) | which one |
| `m_TekiseiCnt` | integer | how high it is |
| `m_BuildTekiseiCnt` | integer | how high with what is chosen now |
| `m_IconID` | [E_SKILL_ICON](enums.md#e_skill_icon) | its icon |

### StealSkillRateTable

A script cannot read what is in it.

### TakaraData

A chest, as `smtvv.takara_data.GetTakaraData` gives it.

| Field | Type | |
| --- | --- | --- |
| `m_MapID` | integer | its map; 0 for an unused row |
| `m_TakaraID` | integer | its number on that map |
| `m_StartFlag` | integer | the event flag that brings it; 0 none |
| `m_EndFlag` | integer | the event flag that takes it away; 0 none |
| `m_AfterFlag` | integer | the event flag that is set when it is opened; 0 none |
| `m_ItemList` | [TakaraItemList](structs.md#takaraitemlist) | what is in it |
| `m_SimpleEventFlag` | integer | 0 in every chest |

### TakaraItemList

What is in a chest.

| Field | Type | |
| --- | --- | --- |
| `m_ItemID` | integer | the item's number; 0 none |
| `m_Num` | integer | how many |
| `m_Makka` | integer | the Macca; 0 none |

### TalkBaseTable

The tables [negotiation](rules/negotiation.md) draws from.

| Field | Type | |
| --- | --- | --- |
| `m_BalanceArray` | list of integer | its numbers, listed on that page |
| `m_WantMoneyArray` | list of integer | the Macca a demon asks for, by its level |
| `m_FundAngryRateArray` | list of integer | how likely a demon that begs for its life gets angry when you ask for more |
| `m_RequestItemTableArray` | list of [TalkRequestItemTable](structs.md#talkrequestitemtable) | the items it can ask for |
| `m_RequestItemRankTableArray` | list of [TalkRequestItemRankTable](structs.md#talkrequestitemranktable) | how good they are, by its level |
| `m_WantKindBeforeMoney` | list of integer | how likely each kind of wish is, before and after you gave Macca, and the same on the easier levels |
| `m_WantKindAfterMoney` | list of integer | how likely each kind of wish is, before and after you gave Macca, and the same on the easier levels |
| `m_WantKindBeforeMoney_Easy` | list of integer | how likely each kind of wish is, before and after you gave Macca, and the same on the easier levels |
| `m_WantKindAfterMoney_Easy` | list of integer | how likely each kind of wish is, before and after you gave Macca, and the same on the easier levels |
| `m_WantReaction_Yes_Array` | list of [TalkWantReactionTable](structs.md#talkwantreactiontable) | what it does when you give, answer something else, cut the talk short, or do not have it |
| `m_WantReaction_Other_Array` | list of [TalkWantReactionTable](structs.md#talkwantreactiontable) | what it does when you give, answer something else, cut the talk short, or do not have it |
| `m_WantReaction_Shortcut_Array` | list of [TalkWantReactionTable](structs.md#talkwantreactiontable) | what it does when you give, answer something else, cut the talk short, or do not have it |
| `m_WantReaction_NotHave_Array` | list of [TalkWantReactionTable](structs.md#talkwantreactiontable) | what it does when you give, answer something else, cut the talk short, or do not have it |
| `m_GiftItemTableArray` | list of [TalkGiftItemTable](structs.md#talkgiftitemtable) | the items it gives |
| `m_MythTableArray` | list of [TalkMythTable](structs.md#talkmythtable) | the special conversations |
| `m_MoonTemperArray` | list of [TalkMoonTemperTable](structs.md#talkmoontempertable) | how it brushes you off at full and new moon |
| `m_MoonTemperRateArray` | list of [TalkMoonTemperRateTable](structs.md#talkmoontemperratetable) | how likely that is |

### TalkCameraParam

How the camera stands in a talk.

| Field | Type | |
| --- | --- | --- |
| `TargetEnemyHeight` | number | for demons up to this height, in centimetres |
| `LookPlayerRate` | number | how far up the player and the demon it looks, by its name |
| `LookEnemyRate` | number | how far up the player and the demon it looks, by its name |
| `EyeRate` | number | where between the two it stands, by its name |
| `EyeDistance` | number | how far away, how far to the side and how high it stands, in centimetres |
| `LookDistance` | number | the same for the place it looks at |
| `EyeHorizontal` | number | how far away, how far to the side and how high it stands, in centimetres |
| `LookHorizontal` | number | the same for the place it looks at |
| `EyeHeight` | number | how far away, how far to the side and how high it stands, in centimetres |
| `LookHeight` | number | the same for the place it looks at |
| `DataType` | [E_TALK_CAMERA_DATA_TYPE](enums.md#e_talk_camera_data_type) | whether it is for the player, for the demon or close up |
| `ModelHide` | [E_TALK_CAMERA_MODEL_HIDE](enums.md#e_talk_camera_model_hide) | who is hidden meanwhile |

### TalkChoiceTable

One of your answers.

| Field | Type | |
| --- | --- | --- |
| `m_Reaction` | list of [TalkReactionTable](structs.md#talkreactiontable) | what the demon can do then |

### TalkGiftItemTable

An item a demon asks for or gives.

| Field | Type | |
| --- | --- | --- |
| `m_ItemID` | integer | the item's number |
| `m_ItemRank` | integer | how good it is |
| `m_MaxNum` | integer | how many at most |
| `m_ItemType` | [E_TALK_GIFT_ITEM_TYPE](enums.md#e_talk_gift_item_type) | whether it heals, attacks or is rare |

### TalkIntrTable

What a demon asks.

| Field | Type | |
| --- | --- | --- |
| `m_MsgDvl` | integer | what it says, and the line that tells what it does |
| `m_MsgSys` | integer | what it says, and the line that tells what it does |
| `m_MsgChoice1` | integer | your answers |
| `m_MsgChoice2` | integer | your answers |
| `m_MsgChoice3` | integer | your answers |
| `m_Place` | integer | where it can be asked |
| `m_Part` | [E_TALK_QUESTION_PART](enums.md#e_talk_question_part) | at which point of the talk |
| `m_IsSysFirst` | boolean | whether the line comes before its words |
| `m_Voice` | [EDevilTalkVoice](enums.md#edeviltalkvoice) | its voice and movement |
| `m_Motion` | [E_CHARA_MOTION_ID](enums.md#e_chara_motion_id) | its voice and movement |

### TalkMoonTemperRateTable

How likely that is.

| Field | Type | |
| --- | --- | --- |
| `m_Rates` | list of integer | the chances, in percent |

### TalkMoonTemperTable

How a demon brushes you off at full or new moon.

| Field | Type | |
| --- | --- | --- |
| `m_MoonTemper` | [E_TALK_MOON_TEMPER_DATA](enums.md#e_talk_moon_temper_data) | at which moon |
| `m_NGVoice` | [EDevilTalkVoice](enums.md#edeviltalkvoice) | its voice and movement |
| `m_NGMotion` | [E_CHARA_MOTION_ID](enums.md#e_chara_motion_id) | its voice and movement |

### TalkMythProcess

One of them.

| Field | Type | |
| --- | --- | --- |
| `m_Process` | [EMythProcessType](enums.md#emythprocesstype) | what happens: a beginning, an item, the end, or the enemy's turn |
| `m_Talker` | [EMythTalkerType](enums.md#emythtalkertype) | who speaks |
| `m_Voice` | [EDevilTalkVoice](enums.md#edeviltalkvoice) | their voice and movement |
| `m_Motion` | [E_CHARA_MOTION_ID](enums.md#e_chara_motion_id) | their voice and movement |
| `m_ProcessValue` | integer | the number for what happens, such as the item's |
| `m_Camera` | integer | the camera |

### TalkMythProcessTable

The steps of a special conversation.

| Field | Type | |
| --- | --- | --- |
| `m_ProcessArray` | list of [TalkMythProcess](structs.md#talkmythprocess) | the steps |

### TalkMythTable

A special conversation.

| Field | Type | |
| --- | --- | --- |
| `m_MythId` | integer | its number |
| `m_FriendId` | integer | the two demons, yours and the other one |
| `m_EnemyID` | integer | the two demons, yours and the other one |

### TalkReactionTable

One thing it can do then.

| Field | Type | |
| --- | --- | --- |
| `m_Rate` | integer | how likely it is |
| `m_Voice` | [EDevilTalkVoice](enums.md#edeviltalkvoice) | its voice and movement |
| `m_Motion` | [E_CHARA_MOTION_ID](enums.md#e_chara_motion_id) | its voice and movement |
| `m_MsgSys` | integer | what it says and the line that tells what it does, twice |
| `m_MsgDvl` | integer | what it says and the line that tells what it does, twice |
| `m_MsgSys2` | integer | what it says and the line that tells what it does, twice |
| `m_MsgDvl2` | integer | what it says and the line that tells what it does, twice |
| `m_IsSysFirst` | boolean | whether the line comes before its words |
| `m_IsSysFirst2` | boolean | whether the line comes before its words |
| `m_IsFailSafeInvalid` | boolean | by its name whether the help against a third failure does not count here |
| `m_Result` | [E_TALK_QUE_REAC](enums.md#e_talk_que_reac) | how the talk goes on |
| `m_AddResult` | [E_TALK_QUE_ADD_RESULT](enums.md#e_talk_que_add_result) | what it gives besides |
| `m_NextFlg` | integer | the next questions |
| `m_NextFlg2` | integer | the next questions |

### TalkRequestItemRankTable

How good the items are that a demon of some level asks for.

| Field | Type | |
| --- | --- | --- |
| `m_MaxLevel` | integer | up to this level |
| `m_RankWeights` | list of integer | how likely each rank is |

### TalkRequestItemTable

An item a demon asks for or gives.

| Field | Type | |
| --- | --- | --- |
| `m_ItemID` | integer | the item's number |
| `m_ItemRank` | integer | how good it is |
| `m_MaxNum` | integer | how many at most |

### TalkResultInfo

How a talk ended.

| Field | Type | |
| --- | --- | --- |
| `m_TalkEndType` | [E_TALK_END_TYPE](enums.md#e_talk_end_type) | what it did to the turn |
| `m_TargetStatus` | [E_TALK_RESULT_TARGET_STATUS](enums.md#e_talk_result_target_status) | whether the demon joined, left or stayed |

### TalkScoutTable

One question of a demon.

| Field | Type | |
| --- | --- | --- |
| `m_Intr` | [TalkIntrTable](structs.md#talkintrtable) | the question |
| `m_Choice` | list of [TalkChoiceTable](structs.md#talkchoicetable) | your answers |
| `m_UseFlag` | boolean | whether it is used |
| `m_OpenFlag` | integer | the flag from which it can come |

### TalkStartInfo

How a talk began.

| Field | Type | |
| --- | --- | --- |
| `m_DevilID` | integer | the demon's number |
| `m_DevilIndex` | integer | its place in the battle |
| `m_StartType` | [E_TALK_START_TYPE](enums.md#e_talk_start_type) | whether you spoke to it, it begs for its life, it lets you go, or it broke in |

### TalkWantReactionTable

What a demon does after a wish.

| Field | Type | |
| --- | --- | --- |
| `m_Weights` | list of integer | how likely each of its reactions is |

### TransportLocationSlotInfo

A line of the list of Leyline Founts.

| Field | Type | |
| --- | --- | --- |
| `LocationName` | text | the place's name |
| `IsActiveSlot` | boolean | whether you can go there |

### TreeDitherData

A tree that fades in front of the camera.

| Field | Type | |
| --- | --- | --- |
| `TreeHeight` | number | how high and wide it is, in centimetres |
| `TreeRadius` | number | how high and wide it is, in centimetres |
| `NearCameraOnly` | boolean | whether only when the camera is close |

### TutorialWindowBuffer

A tutorial that waits to be shown.

| Field | Type | |
| --- | --- | --- |
| `m_titleTextId` | integer | its title and text |
| `m_messageTextId` | integer | its title and text |
| `m_categoryId` | integer | what it is about |
| `m_conditionId` | integer | when it comes |
| `m_SortId` | integer | its place in the list |

### UIAnimationPlayData

Such a movement as it runs.

| Field | Type | |
| --- | --- | --- |
| `m_AnimData` | [UIAnimationTableData](structs.md#uianimationtabledata) | the movement |
| `m_Pos` | [Vector2D](engine/values.md#vector2d) | where it is now |
| `m_Alpha` | number | how strongly it shows now |
| `m_Time` | number | seconds so far |
| `m_IsReverse` | boolean | whether it runs backwards |

### UIAnimationTableData

A movement of a part of the screen.

| Field | Type | |
| --- | --- | --- |
| `m_Index` | integer | its number |
| `m_StartPos` | [Vector2D](engine/values.md#vector2d) | where it begins, and how strongly it shows there |
| `m_StartAlpha` | number | where it begins, and how strongly it shows there |
| `m_EndPos` | [Vector2D](engine/values.md#vector2d) | where it ends, and how strongly it shows there |
| `m_EndAlpha` | number | where it ends, and how strongly it shows there |
| `m_Time` | number | how long, in seconds |
| `m_IsLoop` | boolean | whether it begins again |

### UIAnimationTaskData

Several such movements one after another.

| Field | Type | |
| --- | --- | --- |
| `m_TaskIndex` | integer | its number |
| `m_PlayData` | list of [UIAnimationPlayData](structs.md#uianimationplaydata) | the movements |
| `m_PlayDataIndex` | integer | the one that runs |
| `m_IsReverse` | boolean | whether they run backwards |
| `m_IsLoop` | boolean | whether they begin again |
| `m_Pos` | [Vector2D](engine/values.md#vector2d) | where the part is now |
| `m_Alpha` | number | how strongly it shows now |
| `m_IsEnd` | boolean | whether they are done |

### UICalcRect

A box on the screen.

| Field | Type | |
| --- | --- | --- |
| `m_Left` | number | its edges |
| `m_Top` | number | its edges |
| `m_Right` | number | its edges |
| `m_Bottom` | number | its edges |
| `m_Width` | number | its size |
| `m_Height` | number | its size |

### UICalcRectCheck

Two boxes that must not lie over each other.

| Field | Type | |
| --- | --- | --- |
| `m_Index` | integer | its number |
| `m_MoveRect` | [UICalcRect](structs.md#uicalcrect) | the box that can be moved |
| `m_FixRect` | [UICalcRect](structs.md#uicalcrect) | the box that stays |
| `m_IsBase` | boolean | whether it is the one the others go by |

### UIListCursorData

Where the cursor of a list is.

| Field | Type | |
| --- | --- | --- |
| `Index` | integer | the line it is on |
| `TopIndex` | integer | the first and last line on the screen |
| `BottomIndex` | integer | the first and last line on the screen |
| `ViewMax` | integer | how many lines the screen has |
| `itemNum` | integer | how many lines there are |

### UIStatusDataLeft

The left half of the status screen.

| Field | Type | |
| --- | --- | --- |
| `m_DevilID` | integer | the demon's number |
| `m_Level` | integer | its level |
| `m_HP` | integer | its HP and MP |
| `m_MP` | integer | its HP and MP |
| `m_Exp` | integer | its experience, and what the next level needs |
| `m_MaxExp` | integer | its experience, and what the next level needs |
| `m_AbilData` | [AbilData](structs.md#abildata) | its stats |
| `m_DefenceAishou` | list of integer | how each kind of attack hits it |
| `m_DevilBook` | [E_UI_STATUS_BOOK](enums.md#e_ui_status_book) | the sign for the Compendium: new, changed, already in it |
| `m_EssenceIcon` | [E_UI_STATUS_ESSENCE_ICON](enums.md#e_ui_status_essence_icon) | the sign for its Essence: not found yet, there, used |
| `m_SkillTekisei` | list of integer | its potentials |
| `m_OpenFlag` | integer | one bit for each part that is known, as of an enemy that was not looked at yet |
| `m_DefenceAishouOpenFlag` | integer | one bit for each part that is known, as of an enemy that was not looked at yet |
| `m_SkillTekiseiOpenFlag` | integer | one bit for each part that is known, as of an enemy that was not looked at yet |

### UIStatusDataUpParam

What the status screen marks as higher.

| Field | Type | |
| --- | --- | --- |
| `m_Lv` | integer | levels |
| `m_Exp` | integer | experience |
| `m_AbiData` | [AbilData](structs.md#abildata) | stats |
| `m_DefenceAishou` | list of integer | affinities, in the order of [DevilBaseData](structs.md#devilbasedata) |
| `m_SkillTekisei` | list of integer | potentials, in the order of [DevilBaseData](structs.md#devilbasedata) |

### UIStatusSlotItemData

A line of the right half of the status screen.

| Field | Type | |
| --- | --- | --- |
| `m_AnimType` | [E_UI_STATUS_SLOT](enums.md#e_ui_status_slot) | what kind of line it is: a title, a skill, an empty one … |
| `m_FontColorType` | [E_UI_STATUS_SLOT](enums.md#e_ui_status_slot) | its colour |
| `m_IconNum` | integer | its icon |
| `m_TextNum` | integer | the number of the skill or item it names; 0 none |
| `m_CostNum` | integer | what the skill costs |
| `m_TextType` | [E_UI_STATUS_LIST_ITEM_TYPE](enums.md#e_ui_status_list_item_type) | whether it names a skill, an item, a state or a Miracle |
| `m_OpenFlag` | boolean | whether it is known |
| `m_AddNum` | integer | what is added to it, such as a skill's level, by its name |

### UniqueSymbolData

A demon that stands on the map once, as `smtvv.unique_symbol_data` gives it.

| Field | Type | |
| --- | --- | --- |
| `m_UniqueSymbolID` | integer | its number |
| `m_EncountID` | integer | its battle; 0 when it is one of the story |
| `m_EventEncountID` | integer | its battle of the story; 0 when it is a usual one |
| `m_SymbolId` | integer | the demon you see |
| `m_RebornRate` | integer | how likely it is there again after the moon has changed, in percent; 0 never |
| `m_LockAfterBattle` | boolean | whether it is locked after the battle, as the name says; what that does was not looked into |
| `m_UniqueIcon` | boolean | whether it has an icon of its own on the map |
| `m_IsPrioGaze` | boolean | whether the player looks at it when near |
| `m_PrioGazeDistance` | integer | from how far, in centimetres |
| `m_StartFlag` | integer | the event flag that brings it; 0 none |
| `m_EndFlag` | integer | the event flag that takes it away; 0 none |
| `m_ChainEncountRate` | integer | the base chance of [another battle at once](rules/battle.md#another-battle-at-once), in a hundred |
| `m_ChainEncount_NotEntry` | boolean | whether it stays out of the battle of others |
| `m_NoChainEncount` | boolean | whether no other battle follows |

### UniteAccidentDevilTable

A demon an accident can give in its last step, or one that needs an extra.

| Field | Type | |
| --- | --- | --- |
| `DevilID` | integer | the demon's number |

### UniteAccidentProbTable

How likely an accident is.

| Field | Type | |
| --- | --- | --- |
| `ProbNormalMoon` | integer | 1 in so many: usually, at full moon, at new moon, and there with one and with two dead demons |
| `ProbFullMoon` | integer | 1 in so many: usually, at full moon, at new moon, and there with one and with two dead demons |
| `ProbNewMoon0` | integer | 1 in so many: usually, at full moon, at new moon, and there with one and with two dead demons |
| `ProbNewMoon1` | integer | 1 in so many: usually, at full moon, at new moon, and there with one and with two dead demons |
| `ProbNewMoon2` | integer | 1 in so many: usually, at full moon, at new moon, and there with one and with two dead demons |
| `ProbMissDevil` | integer | the percent of the demon that comes when nothing fits |
| `ProbAccidentDevil` | integer | the percent of one of the special demons |

### UniteAccidentTable

How far above its level an accident's demon is.

| Field | Type | |
| --- | --- | --- |
| `AddLevel` | integer | so many levels |
| `rate` | integer | how likely that is, out of 10,000 |

### UniteCharaPanelParamData

What a panel of the fusion screens shows of a demon.

| Field | Type | |
| --- | --- | --- |
| `m_Devil` | integer | the demon's number |
| `m_HP` | integer | its HP and MP |
| `m_HPMax` | integer | its HP and MP |
| `m_HpColorType` | integer | the colour of the number, by its number in the panel's list |
| `m_MP` | integer | its HP and MP |
| `m_MPMax` | integer | its HP and MP |
| `m_MpColorType` | integer | the colour of the number, by its number in the panel's list |
| `m_Lv` | integer | its level |
| `m_LvColorType` | integer | the colour of the number, by its number in the panel's list |
| `m_Cost` | integer | what it costs |
| `m_CostColorType` | integer | the colour of the number, by its number in the panel's list |

### UniteCombineData

What two demons become.

| Field | Type | |
| --- | --- | --- |
| `Id2` | integer | the two demons |
| `Id1` | integer | the two demons |
| `Key` | integer | both in one number, for the search, by its name |
| `ResultId` | integer | the demon they become |

### UniteCombineHead

How many pairs the table of all fusions has.

| Field | Type | |
| --- | --- | --- |
| `TableMax` | integer | the number |

### UniteCtrlData

A script cannot read what is in it.

### UniteDataTable

Numbers of a fusion accident. [How accidents work](rules/fusion.md#accidents)

| Field | Type | |
| --- | --- | --- |
| `unitePlus` | integer | by its name what a fusion adds; 0 in the game's data |
| `accidentMissDevil` | integer | the demon that comes when nothing fits: 173, Slime |
| `accidentUpperLv` | integer | how far above and below its level another one may be |
| `accidentLowerLv` | integer | how far above and below its level another one may be |

### UniteDlcDevilTable

A demon an accident can give in its last step, or one that needs an extra.

| Field | Type | |
| --- | --- | --- |
| `DevilID` | integer | the demon's number |

### UniteNormalTable

Which race two races give.

| Field | Type | |
| --- | --- | --- |
| `group1` | integer | the two races |
| `group2` | integer | the two races |
| `groupMake` | integer | the race they give |

### UniteSeireiBornTable

Which Element two demons of one race give.

| Field | Type | |
| --- | --- | --- |
| `group1` | integer | the race, twice |
| `group2` | integer | the race, twice |
| `soul` | integer | the Element |

### UniteSeireiTable

What an Element does to a race.

| Field | Type | |
| --- | --- | --- |
| `group1` | integer | the race |
| `soul` | integer | the Element |
| `rank` | integer | whether the demon goes up or down, and how far |

### UniteSkillData

A skill in the list of what a fusion passes on.

| Field | Type | |
| --- | --- | --- |
| `SkillId` | integer | the skill's number |
| `IsAbleInherit` | boolean | whether the new demon can take it over |
| `IsDefaultSkill` | boolean | whether the new demon has it by itself |

### UniteSpTable

A special fusion.

| Field | Type | |
| --- | --- | --- |
| `SortID` | integer | its place in the list |
| `NkmId` | list of integer | the demons it needs |
| `ResultId` | integer | the demon it makes |

### UpliftingGauge

A script cannot read what is in it.

### UseItemData

What an item that is used does, as `smtvv.item_data.GetUseItemData` gives it: a copy.

| Field | Type | |
| --- | --- | --- |
| `m_ItemID` | integer | the item's number; -1 when the number is no such item |
| `m_SkillId` | integer | the skill it does when used; 0 when it works by its own numbers below |
| `m_SortId` | integer | its place in the menu |
| `m_NameSortId` | integer | its place in a list by name |
| `m_HPRecovery` | integer | how much HP it gives back |
| `m_MPRecovery` | integer | how much MP it gives back |
| `m_HPRcvPercent` | integer | the part of the maximum HP it gives back, in percent |
| `m_MPRcvPercent` | integer | the part of the maximum MP it gives back, in percent |
| `m_RecBst` | integer | what it cures: 1 brings back who has fallen, 100 cures poison, confusion, charm, sleep, seal and mirage; 0 nothing |
| `m_All` | integer | 1 if it works on everyone |
| `m_Kind` | integer | 0 in every item |
| `m_ItemIcon` | integer | its icon, by its number in [E_ITEM_ICON_ID](enums.md#e_item_icon_id) |
| `m_UseScene` | integer | where it can be used, by its number in [E_ITEM_ENABLE_SCENE](enums.md#e_item_enable_scene): 1 on the map, 2 in battle, 7 everywhere, 0 nowhere |
| `m_IsUseInfinite` | integer | 1 if it is never used up |
| `m_HPUp` | integer | how much it raises the maximum HP for good |
| `m_MPUp` | integer | how much it raises the maximum MP for good |
| `m_StrUp` | integer | how much it raises strength for good |
| `m_VitUp` | integer | how much it raises vitality for good |
| `m_MgiUp` | integer | how much it raises magic for good |
| `m_AgiUp` | integer | how much it raises agility for good |
| `m_LucUp` | integer | how much it raises luck for good |
| `m_IsNotBuy` | integer | 0 in every item |
| `m_IsNotRelease` | integer | 1 if it cannot be sold |
| `m_NkmUseType` | integer | 0 in every item |
| `m_HaveMax` | integer | how many the party can carry |
| `m_GetExp` | integer | the experience it gives, in percent of a level |
| `m_MoonTime` | integer | 0 in every item |
| `m_NahobinoMotion` | integer | how the Nahobino moves when using it, by its number in [E_NAHOBINO_ITEM_MOTION](enums.md#e_nahobino_item_motion) |
| `m_UseTarget` | integer | who can use it: 1 the Nahobino, 2 demons, 3 both |
| `m_TekiseiPhysics` | integer | how much it raises the potential for this element |
| `m_TekiseiFire` | integer | how much it raises the potential for this element |
| `m_TekiseiIce` | integer | how much it raises the potential for this element |
| `m_TekiseiThunder` | integer | how much it raises the potential for this element |
| `m_TekiseiWind` | integer | how much it raises the potential for this element |
| `m_TekiseiLight` | integer | how much it raises the potential for this element |
| `m_TekiseiDark` | integer | how much it raises the potential for this element |
| `m_TekiseiAll` | integer | how much it raises the potential for this element |
| `m_TekiseiAtk` | integer | how much it raises the potential for ailments |
| `m_TekiseiAid` | integer | how much it raises the potential for support |
| `m_TekiseiRecovery_HP` | integer | how much it raises the potential for healing |
| `m_TekiseiRecovery_NA` | integer | 0 in every item |
| `m_GodParameter` | integer | the Glory it gives |
| `m_UseCondition` | integer | what is special about it, by its number in [E_ITEM_USECONDITION](enums.md#e_item_usecondition): 1 goes to the last Leyline Fount, 3 raises a potential, 5 gives Glory, 6 works by itself when the Nahobino falls, 9 cannot be used several at a time |
| `m_ShopListId` | integer | its place in the shop's list; -1 when the shop does not list it |
| `m_ValidTurn` | integer | 0 in every item |
| `m_ValidTime` | integer | 0 in every item |
| `m_SkillSource` | integer | 0 in every item |
| `m_BuyingPrice` | integer | what it costs in the shop |
| `m_SellingPrice` | integer | what a shop pays for it |
| `m_BattleSortType` | integer | its group in the battle menu: 1 attacks, 2 support, 3 everything else; 0 for healing and what battle does not have |

### UtsusemiItemData

What an Essence is, as `smtvv.item_data.GetUtsusemiItemData` gives it. All 0 when the number is no Essence.

| Field | Type | |
| --- | --- | --- |
| `m_ItemID` | integer | the item's number |
| `m_DevilID` | integer | the demon whose skills and resistances are in it |
| `m_SortId` | integer | its place in the menu |
| `m_NameSortId` | integer | its place in a list by name |
| `m_BuyingPrice` | integer | what it costs in the shop |
| `m_ShopListId` | integer | its place in the shop's list; -1 when the shop never sells it |
