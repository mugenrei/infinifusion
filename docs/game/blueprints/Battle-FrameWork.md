# Blueprints: Battle / FrameWork

The parts of the actor `BattleMain`, which runs a battle, and what each answers. The interfaces (`BPI_...`) are the way in: their functions can be called on the battle or on the part itself.

How to call or watch them is under [the game's classes](../classes.md).

### BPI_AICommand_C

Answered by `BattleAICommand`.

`/Game/Blueprints/Battle/FrameWork/Actors/BPI_AICommand.BPI_AICommand_C`, a kind of `Interface`.

```lua
BI_ActSkill(skillID: integer) -> retValue: boolean
BI_ActAttack() -> retValue: boolean
BI_TarAI() -> retValue: boolean
BI_TarAishouNotPlus(inValue: E_ATTRIBUTE_TYPE) -> retValue: boolean
BI_TarRandom() -> retValue: boolean
BI_ChkMyHPPerc(perc: integer) -> retValue: boolean
BI_TempFlagOn(inValue: integer) -> retValue: boolean
BI_TempFlagOff(inValue: integer) -> retValue: boolean
BI_TempFlagCheck(inValue: integer) -> retValue: boolean
BI_TempFlagClear() -> retValue: boolean
BI_ChkPLHPPerc(inValue: integer) -> retValue: boolean
BI_ChkPLHPPercOver(perc: integer) -> retValue: boolean
BI_TarHPMin() -> retValue: boolean
BI_TarHPMax() -> retValue: boolean
BI_ChkENBstOver(bst: E_BAD_STATUS, inValue: integer) -> retValue: boolean
BI_ChkPLBstOver(bst: E_BAD_STATUS, inValue: integer) -> retValue: boolean
BI_TarNotBst(bst: E_BAD_STATUS) -> retValue: boolean
BI_TarBst(bst: E_BAD_STATUS) -> retValue: boolean
BI_OptNextCritical() -> retValue: boolean
BI_OptNextMiss() -> retValue: boolean
BI_GetMySkillID(slot: integer) -> retValue: integer
BI_GetMySkillIDAttr(slot: integer) -> retValue: E_ATTRIBUTE_TYPE
BI_ChkPLAishouPlus(attr: E_ATTRIBUTE_TYPE) -> retValue: boolean
BI_ChkPLAishouFlat(attr: E_ATTRIBUTE_TYPE) -> retValue: boolean
BI_ChkPLAishouMinus(attr: E_ATTRIBUTE_TYPE) -> retValue: boolean
BI_TarAishouMinus(attr: E_ATTRIBUTE_TYPE) -> retValue: boolean
BI_TarAishouNotMinus(attr: E_ATTRIBUTE_TYPE) -> retValue: boolean
BI_TarHPPerc(inHP: integer) -> retValue: boolean
BI_TarID(inID: integer) -> retValue: boolean
BI_TarPartyIndex(inPartyIndex: integer) -> retValue: boolean
BI_TarHero() -> retValue: boolean
BI_TarNotHero() -> retValue: boolean
BI_TarNotID(inID: integer) -> retValue: boolean
BI_TarSelf() -> retValue: boolean
BI_TarAishouFlat(inAishou: E_ATTRIBUTE_TYPE) -> retValue: boolean
BI_TarAishouNotFlat(inAishou: E_ATTRIBUTE_TYPE) -> retValue: boolean
BI_TarSelfSideOther() -> retValue: boolean
BI_ChkENHPPerc(perc: integer) -> retValue: boolean
BI_ChkENHPPercOver(perc: integer) -> retValue: boolean
BI_ChkMyLvOver(level: integer) -> retValue: boolean
BI_ChkPLLvOver(level: integer) -> retValue: boolean
BI_ChkENLvOver(level: integer) -> retValue: boolean
BI_ChkENCnt(num: integer) -> retValue: boolean
BI_ChkMyBst(bst: E_BAD_STATUS) -> retValue: boolean
BI_ChkPLBst(bst: E_BAD_STATUS) -> retValue: boolean
BI_ChkENBst(bst: E_BAD_STATUS) -> retValue: boolean
BI_ChkPLID(id: integer) -> retValue: boolean
BI_ChkENID(id: integer) -> retValue: boolean
BI_ChkENHojoPlusNum(inHojo: E_AI_SERCH_AID, inValue: integer) -> retValue: boolean
BI_ChkPLHojoPlusNum(inHojo: E_AI_SERCH_AID, inValue: integer) -> retValue: boolean
BI_ChkENHojoMinusNum(inHojo: E_AI_SERCH_AID, inValue: integer) -> retValue: boolean
BI_ChkPLHojoMinusNum(inHojo: E_AI_SERCH_AID, inValue: integer) -> retValue: boolean
BI_ChkMyUsedAttr(inAttr: E_ATTRIBUTE_TYPE) -> retValue: boolean
BI_ChkMyUsedSkillID(inSkillID: integer) -> retValue: boolean
BI_ChkMyUsedSkillIDTurn(inSkillID: integer, inTurn: integer) -> retValue: boolean
BI_ChkMyUsedSkillIDAct(inSkillID: integer, inActNum: integer) -> IsUsed: boolean
BI_ChkMyCharged() -> retValue: boolean
BI_ChkMyKaishingan() -> retValue: boolean
BI_Chk_PLNotBst(bst: E_BAD_STATUS) -> retValue: boolean
BI_Chk_PLCritical() -> retValue: boolean
BI_Chk_ENIDHojoMinus(inID: integer, n: E_EFFICACY_BD, n2: integer) -> retValue: boolean
BI_ChkENIDHojoPlus(InDevilId: integer, InHojo: E_EFFICACY_BD, InValue: integer) -> retValue: boolean
BI_Chk_ENID(devilID: integer) -> retValue: boolean
BI_Tar_SetTargetHojoMIN(efficacy: E_EFFICACY_BD) -> retValue: boolean
BI_GetENDevilID_AIAtkType(atkType: E_AI_ATK_TYPE) -> devilID: integer
BI_Test_AI()
BI_ActSummon(devilID_0: integer, devilID_1: integer, devilID_2: integer, devilID_3: integer, SkillID: integer) -> retValue: boolean
BI_Chk_PLBstOver2(n: E_BAD_STATUS, num: integer) -> retValue: boolean
BI_Chk_ENBstOver2(n: E_BAD_STATUS) -> retValue: boolean
BI_Chk_PLUsedSkillID(skillID: integer, turnCnt: integer) -> retValue: boolean
BI_Chk_ENUsedSkillID(skillID: integer, turnCnt: integer) -> retValue: boolean
BI_Chk_PLAllHP(n: integer) -> retValue: boolean
BI_Chk_ENAllHP(n: integer) -> retValue: boolean
BI_Chk_MyConsentrate() -> retValue: boolean
BI_Tar_SetTargetHojoMAX(n: E_EFFICACY_BD) -> retValue: boolean
BI_TarNotBst2(n: E_BAD_STATUS, num: integer) -> retValue: boolean
BI_SetTempValue(inValue: integer, index: integer) -> retValue: boolean
 BI_ClearTempValue(index: integer) -> retValue: boolean
BI_GetTempValue(index: integer) -> retValue: integer
BI_ClearTempValueAll() -> retValue: boolean
BI_ChkPLCnt(num: integer) -> retValue: boolean
BI_GetMySkillTargetArea(skillIndex: integer) -> retValue: E_SKILL_TARGET
BI_GetSkillHaveBst(skillID: integer) -> retValue: E_BAD_STATUS
BI_Tar_AishouPlus(attr: E_ATTRIBUTE_TYPE) -> retValue: boolean
BI_GetMyHP() -> retValue: integer
BI_GetGlobalActNum() -> retValue: integer
BI_GetMyActNum() -> retValue: integer
BI_GetMyActPassNum() -> retValue: integer
BI_GetENBlockTargetNum() -> retValue: integer
BI_GetMyPartnerID() -> retValue: E_PARTNER_ID
BI_GetPartnerNum() -> retValue: integer
BI_GetMyBstNum(bst: E_BAD_STATUS) -> value: integer
BI_GetTurnMod(Mod: integer) -> Value: integer
BI_ChkAllTurn(Value: integer) -> Ret: boolean
BI_ChkActNum(Value: integer) -> Ret: boolean
BI_ChkENTargetAll(TurnNum: integer) -> Ret: boolean
BI_ChkMyUpLifting() -> retValue: boolean
BI_ChkENUpLiftingStage(GaugeValue: integer) -> retValue: boolean
BI_GetPress() -> retValue: integer
BI_GetPressFull() -> retValue: integer
BI_GetPressHalf() -> retValue: integer
BI_OptUpLifting() -> retValue: boolean
BI_TarAishouReflection(attr: E_ATTRIBUTE_TYPE) -> ret: boolean
BI_TarAishouAbsorption(attr: E_ATTRIBUTE_TYPE) -> ret: boolean
BI_TarAishouBlock(attr: E_ATTRIBUTE_TYPE) -> ret: boolean
BI_TarAishouNotReflection(attr: E_ATTRIBUTE_TYPE) -> ret: boolean
BI_TarAishouNotAbsorption(attr: E_ATTRIBUTE_TYPE) -> ret: boolean
BI_TarAishouNotBlock(attr: E_ATTRIBUTE_TYPE) -> ret: boolean
BI_TarGuard() -> ret: boolean
BI_TarNotGuard() -> ret: boolean
BI_ChkPLAishouReflection(attr: E_ATTRIBUTE_TYPE) -> ret: boolean
BI_ChkPLAishouAbsorption(attr: E_ATTRIBUTE_TYPE) -> ret: boolean
BI_ChkPLAishouBlock(attr: E_ATTRIBUTE_TYPE) -> ret: boolean
BI_ChkPLGuard() -> ret: boolean
BI_ChkPLNotGuard() -> ret: boolean
BI_ChkPLTetra() -> ret: boolean
BI_TarNotTetra() -> ret: boolean
BI_TarMakra() -> ret: boolean
BI_TarNotMakra() -> ret: boolean
BI_ChkPLNotTetra() -> ret: boolean
BI_ChkPLMakra() -> ret: boolean
BI_ChkPLNotMakra() -> ret: boolean
BI_TarTetra() -> ret: boolean
BI_OptUpLifting_TurnEnd(devilID: integer) -> ret: boolean
BI_GetElectrification() -> retValue: integer
BI_GetDown(inID: integer) -> retValue: integer
BI_ActSummonTsukuyomi(devilID_0: integer, devilID_1: integer, devilID_2: integer, devilID_3: integer, SkillID: integer) -> retValue: boolean
BI_TarSummon() -> Ret: boolean
BI_GetPLAishouReflection(attr: E_ATTRIBUTE_TYPE) -> ret: integer
BI_GetPLAishouAbsorption(attr: E_ATTRIBUTE_TYPE) -> ret: integer
BI_GetPLAishouBlock(attr: E_ATTRIBUTE_TYPE) -> ret: integer
BI_GetPLAishouPlus(attr: E_ATTRIBUTE_TYPE) -> ret: integer
BI_GetPLAishouFlat(attr: E_ATTRIBUTE_TYPE) -> ret: integer
BI_GetPLAishouMinus(attr: E_ATTRIBUTE_TYPE) -> ret: integer
BI_ChkPLChohatsu() -> ret: boolean
BI_ChkMyAtcReflectionBefTurn(attr: E_ATTRIBUTE_TYPE) -> ret: boolean
BI_ChkMyAtcAbsorptionBefTurn(attr: E_ATTRIBUTE_TYPE) -> ret: boolean
BI_ChkMyAtcBlockBefTurn(attr: E_ATTRIBUTE_TYPE) -> ret: boolean
BI_ChkMyDmgAishouBefTurn(attr: E_ATTRIBUTE_TYPE) -> ret: boolean
BI_GetMyDmgAishouMinusBefTurn() -> ret: integer
BI_GetMySkillIDByType(SkillType: E_SKILL_TYPE) -> SkillID: integer
BI_GetHojoSkillValidTarget(SkillID: integer) -> Num: integer
BI_GetHPHealSkillID() -> SkillID: integer
BI_GetUpliftProbability() -> Probability: integer
BI_ChkEnemySurpriseTurn() -> IsSurprise: boolean
BI_GetAttackSkillID(IsAll: boolean) -> SkillID: integer
BI_ChkEventEncount() -> IsEventEncount: boolean
BI_ChkMyFirstAct() -> IsFirstAct: boolean
BI_GetMyAidCounter(AidCounter: E_BTL_CNT) -> retValue: integer
BI_ChkENHPPercID(DevilId: integer, perc: integer) -> boolean
BI_Chk_ENIDUsedSkillIDTurn(devilId: integer, skillId: integer, turn: integer) -> used: boolean
BI_GetENIDAidCounter(AidCounter: E_BTL_CNT, DevilID: integer) -> RetValue: integer
BI_GetSelUseSkill(AISkillData: list of BtlAISkillData) -> AISkillData: list of BtlAISkillData, SkillId: integer
BI_GetHojoPlusTotal(inSide: E_BTL_SIDE, inHojo: E_AI_SERCH_AID, inValue: integer) -> outTotal: integer
BI_GetHojoMinusTotal(inSide: E_BTL_SIDE, inHojo: E_AI_SERCH_AID, inValue: integer) -> outTotal: integer
BI_Chk_SummonPositionDevilID(summonIndex: integer, devilID: integer) -> ret: boolean
BI_TarSmart() -> ret: boolean
BI_ChkENTetraID(devilId: integer) -> retValue: boolean
BI_ChkENMakraID(devilId: integer) -> retValue: boolean
BI_TarHPRatioMIN() -> ret: boolean
BI_TarHPRatioMAX() -> ret: boolean
BI_GetDekajaEffectiveTotal() -> Total: integer
BI_GetDekundaEffectiveTotal() -> Total: integer
BI_GetRandomIntegerInArray(AISkillData: list of BtlAISkillData) -> AISkillData: list of BtlAISkillData, ret: integer
BI_GetPLBstCnt() -> Cnt: integer
BI_GetPhysicalChargeEffectiveSkillID() -> skillID: integer
BI_GetMagicChargeEffectiveSkillID() -> skillID: integer
BI_ChkMyPhysicalCharge() -> ret: boolean
BI_ChkMyMagicCharge() -> ret: boolean
BI_GetChargeSkillID() -> skillID: integer
BI_GetHojoSkillIDNotCharge() -> skillID: integer
BI_GetSkillOverwriteBst(skillId: integer) -> bst: E_BAD_STATUS
BI_TarENAnalyze() -> retValue: boolean
BI_GetTarIdPLChohatsu_ENAnalyze() -> DevilId: integer
BI_GetPLNumVaildAttr_ENAnalyze(Attr: E_ATTRIBUTE_TYPE) -> num: integer
BI_GetPLNumVaildSkill_ENAnalyze(SkillId: integer) -> num: integer
BI_ChkVaildAttrPLID_ENAnalyze(DevilId: integer, Attr: E_ATTRIBUTE_TYPE) -> retValue: boolean
BI_ChkVaildSkillPLID_ENAnalyze(DevilId: integer, SkillId: integer) -> retValue: boolean
BI_ChkDisabledAishou_ENAnalyze() -> CharaIdArray: list of integer, FlagCheckArray: list of boolean
BI_ActSummon_EmptyPos(devilID_0: integer, devilID_1: integer, devilID_2: integer, devilID_3: integer, SkillID: integer, IsExclusionLeader: boolean) -> success: boolean
BI_TarWeak() -> ret: boolean
BI_Chk_BattleEventFlag() -> Ret: boolean
BI_ChkENUsedSkillIDTurn(SkillID: integer, Turn: integer) -> used: boolean
BI_Chk_BattleEventFlag2() -> Ret: boolean
BI_GetMyMagatsuhiSkillIDArray() -> SkillIDArray: list of integer
BI_GetMagatsuhiDevilNum() -> Num: integer
BI_GetStealDevilID() -> devilID: integer
BI_GetDifficulty() -> difficulty: E_GAME_DIFFICULTY
BI_GetPLAishouShield(attr: E_ATTRIBUTE_TYPE) -> num: integer
BI_GetPLNumVaildSkill(skillID: integer) -> num: integer
BI_GetPLNumVaildAttr(attr: E_ATTRIBUTE_TYPE) -> num: integer
BI_TarValidSkill() -> ret: boolean
BI_TarChohatsu() -> ret: boolean
BI_GetTarIdPLChohatsu() -> devil_id: integer
BI_ChkVaildSkillPLID(devilID: integer, skillID: integer) -> ret: boolean
BI_ChkVaildAttrPLID(devilID: integer, attr: E_ATTRIBUTE_TYPE) -> ret: boolean
BI_GetMyAishouChangeThisTurn() -> list: list of E_ATTRIBUTE_TYPE
BI_GetMyAisyouChangeAll() -> list: list of E_ATTRIBUTE_TYPE
BI_TarENAnalyze2() -> retValue: boolean
BI_GetPLNumVaildAttr_ENAnalyze2(Attr: E_ATTRIBUTE_TYPE) -> num: integer
BI_GetPLNumVaildSkill_ENAnalyze2(SkillId: integer) -> num: integer
BI_ChkVaildAttrPLID_ENAnalyze2(DevilId: integer, Attr: E_ATTRIBUTE_TYPE) -> retValue: boolean
BI_ChkVaildSkillPLID_ENAnalyze2(DevilId: integer, SkillId: integer) -> retValue: boolean
BI_ChkDisabledAishou_ENAnalyze2() -> CharaIdArray: list of integer, FlagCheckArray: list of boolean
```

### BPI_AnalyzeItemStatusCtrl_C

Answered by `BP_BattleCharaPanelCtrl`.

`/Game/Blueprints/Battle/FrameWork/Actors/BPI_AnalyzeItemStatusCtrl.BPI_AnalyzeItemStatusCtrl_C`, a kind of `Interface`.

```lua
StartCtrl(BattleParty: Object, PartyIndex: integer) -> Success: boolean
StatusTick() -> IsEnd: boolean
SetViewEndTask(Runner: Object) -> Success: boolean
```

### BPI_BattleBossCtrl_C

Answered by `LV_BattleBossBase`, `LV_BattleBoss_Abaddon`, `LV_BattleBoss_Alilat`, `LV_BattleBoss_Arahabaki`, `LV_BattleBoss_Belphegor`, `LV_BattleBoss_Chimera`, `LV_BattleBoss_E0490`, `LV_BattleBoss_E0491`, `LV_BattleBoss_EB0080`, `LV_BattleBoss_Garuda`, `LV_BattleBoss_Girimekra`, `LV_BattleBoss_Gogmagog`, `LV_BattleBoss_Gurr`, `LV_BattleBoss_Hekatoncheir`, `LV_BattleBoss_Houou`, `LV_BattleBoss_Inanna`, `LV_BattleBoss_Jaaku`, `LV_BattleBoss_Jatayu`, `LV_BattleBoss_Kingfrost`, `LV_BattleBoss_Kouryu`, `LV_BattleBoss_Lahmu1`, `LV_BattleBoss_Lucifer2`, `LV_BattleBoss_Lucifer`, `LV_BattleBoss_Mara2`, `LV_BattleBoss_Mara`, `LV_BattleBoss_Maria`, `LV_BattleBoss_Metatron`, `LV_BattleBoss_Moloch`, `LV_BattleBoss_Oyamatsumi`, `LV_BattleBoss_Satan`, `LV_BattleBoss_Seiryu`, `LV_BattleBoss_Seth`, `LV_BattleBoss_Shiva`, `LV_BattleBoss_Surt`, `LV_BattleBoss_Suzaku`, `LV_BattleBoss_Tehom`, `LV_BattleBoss_Test_KaruAb`, `LV_BattleBoss_Test_Khons`, `LV_BattleBoss_Test_KichiJo`, `LV_BattleBoss_Test_Tsukuyomi`, `LV_BattleBoss_Thunderbird`, `LV_BattleBoss_Tiamat`, `LV_BattleBoss_YakumoJyoka`, `LV_BattleBoss_new_Lahmu2`, `LV_BattleBoss_new_Lahmu3`.

`/Game/Blueprints/Battle/FrameWork/Actors/BPI_BattleBossCtrl.BPI_BattleBossCtrl_C`, a kind of `Interface`.

```lua
BI_SecondForm()
BI_ThirdForm()
BI_GetFirstFormEnemyList() -> retValue: list of BPI_CharaBaseAccessor_C
BI_GetSecondFormEnemyList() -> retValue: list of BPI_CharaBaseAccessor_C
BI_GetThirdFormEnemyList() -> retValue: list of BPI_CharaBaseAccessor_C
BI_IsSecondFormReady() -> retValue: boolean
BI_FirstForm()
BI_IsThirdFormReady() -> retValue: boolean
BI_BattleStart()
BI_BattleReady()
BI_GetEnemyActor() -> enemyActorList: list of BPI_CharaBaseAccessor_C
BI_BattlePlayMotion(MotionID: E_CHARA_MOTION_ID, IsUseDuration: boolean, Duration: number, IsUseBlendTimeOverride: boolean, BlendTimeOverride: number, StartOffsetTime: number) -> retValue: boolean
```

### BPI_BattleCamActorFactory_C

Answered by `BattleCamActorFactory`.

`/Game/Blueprints/Battle/FrameWork/Actors/BPI_BattleCamActorFactory.BPI_BattleCamActorFactory_C`, a kind of `Interface`.

```lua
BI_SpawnRailActorPrevBattle(CamType: E_BTL_CAM_TYPE, OriginTransform: Transform, UnitList: list of BPI_CharaBaseAccessor_C, UnitTrans: list of Transform, DevIDOptoin: string) -> UnitList: list of BPI_CharaBaseAccessor_C, UnitTrans: list of Transform, RetVal: BP_RailActor_C
BI_GetCurrentCameraSideType() -> BF_Type: E_CAMERA_SIDE_BF_TYPE, LR_Type: E_CAMERA_SIDE_LR_TYPE
BI_ToOuterCamera(Camera: BattleCamera_C, Rail: BP_RailActor_C, TargetUnits: list of BPI_CharaBaseAccessor_C, TargetPos: list of Transform, IsBossRoom: boolean) -> TargetUnits: list of BPI_CharaBaseAccessor_C, TargetPos: list of Transform, NoUse: boolean
BI_RetrieveGlobalSocketLocation(CamCategoryName: name, SocketName: name) -> GlobalLocation: Vector, IsValid: boolean
BI_ResetCommandCamInfo() -> NoUse: boolean
BI_SetRailName(Name: string) -> NoUse: boolean
BI_RegisterAnimCam(AnimCam: BattleAnimationCamera_C) -> NoUse: boolean
BI_UnregisterAnimCam() -> NoUse: boolean
BI_DestroyCurrentActor() -> NoUse: boolean
```

### BPI_BattleCharAction_C

Answered by `BattleCharAction`.

`/Game/Blueprints/Battle/FrameWork/Actors/BPI_BattleCharAction.BPI_BattleCharAction_C`, a kind of `Interface`.

```lua
BPI_GetActorIndex() -> Ret: integer
BPI_SetSelectList(List: list of integer) -> ret: integer
BPI_GetSelectList() -> List: list of integer
BPI_ClearSelectList() -> Ret: boolean
BPI_ApplySummon() -> Ret: integer
BPI_SupportTsukuyomiSummon() -> Ret: integer
BPL_GetReflectCharaList() -> Ret: list of integer
```

### BPI_BattleCommand_C

Answered by `BattleCommand`.

`/Game/Blueprints/Battle/FrameWork/Actors/BPI_BattleCommand.BPI_BattleCommand_C`, a kind of `Interface`.

```lua
BI_ResetCursorMemory(PartyIndex: integer) -> NoUse: boolean
BI_HidePlayerParty() -> NoUse: boolean
BI_SetShowPlayerPartyFlag(IsShow: boolean) -> NoUse: boolean
BI_GetResult() -> Result: BtlCommand
```

### BPI_BattleCompCommon_C

Answered by `BattleActionTaskFactory`, `BattleAutoBattleCtrl`, `BattleCamera`, `BattleCharActionFactory`, `BattleCommand`, `BattleEffectManager`, `BattleEventSystem`, `BattleParticleManager`, `BattlePerformanceSpeedCtrl`.

`/Game/Blueprints/Battle/FrameWork/Actors/BPI_BattleCompCommon.BPI_BattleCompCommon_C`, a kind of `Interface`.

```lua
UpdateComponent(Delta: number) -> ContinueUpdate: boolean
```

### BPI_BattleEffectManager_C

Answered by `BattleEffectManager`.

`/Game/Blueprints/Battle/FrameWork/Actors/BPI_BattleEffectManager.BPI_BattleEffectManager_C`, a kind of `Interface`.

```lua
BI_SetEnableUpdate(Enable: boolean) -> NoUse: boolean
```

### BPI_BattleEventSystem_C

Answered by `BattleEventSystem`.

`/Game/Blueprints/Battle/FrameWork/Actors/BPI_BattleEventSystem.BPI_BattleEventSystem_C`, a kind of `Interface`.

```lua
BI_AddDestroyPool(Actor: Actor)
BI_DestroyPool()
```

### BPI_BattleMain_C

Answered by `BattleMain`.

`/Game/Blueprints/Battle/FrameWork/Actors/BPI_BattleMain.BPI_BattleMain_C`, a kind of `Interface`.

```lua
BI_GetAICommand() -> ret: BPI_AICommand_C
BI_GetPartySystem() -> ret: BPI_BattleParty_C
BI_BattleLog(string: string) -> retValue: boolean
BI_IsBattleLogOn() -> retValue: boolean
BI_GetTurnActValidNum() -> retValue: integer
BI_SetBattleCamera(blendTime: number) -> retValue: boolean
BI_GetBattleCameraTransform() -> retValue: Transform
BI_GetBattleCameraFieldOfView() -> retValue: number
BI_TurnDrawWidgetSetVisibility(value: ESlateVisibility) -> retValue: boolean
BI_PartyPanelSetVisibility(value: ESlateVisibility) -> retValue: boolean
BI_UICommandStartSeq(partyIndex: integer, isCounterActor: boolean, step: E_BTL_UI_COMM_STEP, callIndex: integer, topIndex: integer, prio: E_WIDGET_PRIO, isCameraNoMove: boolean, SettleCriticalInfo: list of SkillCriticalValueOne) -> SettleCriticalInfo: list of SkillCriticalValueOne, retValue: boolean
BI_UICommandIsFinished() -> retValue: boolean
BI_UICommandGetResult() -> retValue: BtlCommand
BI_UICommandEndSeq() -> retValue: boolean
BI_UICommandRemove() -> retValue: boolean
BI_UICommandGetSkillMenuCursor() -> cursorIndex: integer, topIndex: integer
BI_UICommandGetItemMenuCursor() -> cursorIndex: integer, topIndex: integer
BI_GetCalcMakeBstArray(inBst: integer) -> retValue: list of E_BAD_STATUS
BI_SetBattleCameraHome(blendTime: number) -> retValue: boolean
BI_SetBattleCameraSkillCam(blendTime: number) -> retValue: boolean
BI_SetPartyPanelEmpty(index: integer) -> retValue: boolean
BI_UIInfomationShow(skillID: integer) -> retValue: boolean
BI_UIInfomationHide() -> retValue: boolean
BI_UIInfomationEndSeq() -> retValue: boolean
BI_UIInfomationIsAnimationExcuting() -> retValue: boolean
BI_CamFactorySpawnRailActor(camType: E_BTL_CAM_TYPE, partyIndex: integer) -> retValue: BP_RailActor_C
BI_IsBattleCameraInterp() -> retValue: boolean
BI_IsBattleCameraRailArrived() -> retValue: boolean
BI_SetBattleCameraTarget(target: Vector, blendSpeed: number) -> retValue: boolean
BI_UITurnDrawIsFinished() -> retValue: boolean
BI_SetBattleCameraFovy(fovy: number, blend: number) -> retValue: boolean
BI_CamFactorySpawnRailActorSkill(targetPartyIndex: integer, type: E_BTL_SKILL_CAM_TYPE, name: string, actorIndex: integer, IsConsiderActorLocation: boolean, IsOverrideHokanSpeed: boolean, IsHokanSpeedMax: boolean, DoNotResetUnitAveLocation: boolean) -> isSuccess: boolean
BI_SetBattleCameraShake(inShakeClass: class of MatineeCameraShake, sw: boolean, scale: number) -> retValue: boolean
BI_PartyPanelCtrl(partyIndex: integer, ctrl: E_BTL_PANEL_CTRL, value: integer, value2: boolean) -> retValue: boolean
BI_InfoMessShowBySkill(skillID: integer, srcActorName: string, dstActorName: string, isMaster: boolean, overwriteID: integer) -> retValue: boolean
BI_InfoMessExtAct(messageIndex: E_BTL_EXTRA_ACTION, programStr: list of string) -> programStr: list of string, retValue: boolean
BI_InfoMessHide() -> retValue: boolean
BI_PartyPanelUpDataChara_BtlPartyData(partyData: BtlParty, InOptionCheck: boolean) -> retValue: boolean
BI_GetOriginTransform() -> retValue: Transform
BI_TaskFactoryMakeTalkPartyInTask(waitTaskList: list of integer, parentName: string, partyIndex: integer) -> waitTaskList: list of integer, retValue: integer
BI_GetTaskFactoryParentNameTaskCnt(parentName: string) -> retValue: integer
DestroyBattle()
BI_StockSelectSeqStart(type: E_BTL_PTYPNL_TYPE) -> retValue: boolean
BI_StockSelectIsFinished() -> retValue: boolean
BI_StockSelectIsCancel() -> retValue: boolean
BI_StockSelectGetResult() -> retValue: integer
BI_GetPaticleManager() -> retValue: BPI_BattleParticleManager_C
BI_TaskUnitModelAdd(taskIndex: integer, inUnit: BPI_CharaBaseAccessor_C) -> retValue: boolean
BI_TaskUnitModelIsExist(taskIndex: integer) -> retValue: boolean
BI_TaskUnitModelGet(taskIndex: integer) -> retValue: BPI_CharaBaseAccessor_C
BI_TaskUnitModelDelete(pecID: integer) -> retValue: boolean
BI_SummonSelectSeqStart(PartyIndex: integer) -> retValue: boolean
BI_SummonSelectIsFinished() -> retValue: boolean
BI_SummonSelectIsCancel() -> retValue: boolean
BI_SummonSelectGetResult() -> srcList: list of integer, dstList: list of integer
BI_SummonSelectClose() -> retValue: boolean
BI_StockSelectClose() -> retValue: boolean
BI_TaskFactoryAddCamRailTask(wiatTaskList: list of integer, parentName: string, partyIndex: integer, type: E_BTL_CAM_TYPE, interpWait: boolean, manualName: string, stopWait: boolean, deltaWait: number) -> wiatTaskList: list of integer, retValue: integer
BI_BattleIsFinished() -> retValue: boolean
BI_TaskUnitManagerAddReserveDestroy(inUnit: BPI_CharaBaseAccessor_C) -> retValue: boolean
BI_GetTaskFactory() -> retValue: BPI_BattleTaskFactory_C
BI_GetRadialForce() -> retValue: RadialForceComponent
BI_EffectManagerGetResidentAssetByName(name: name) -> retValue: ParticleSystem
BI_GetPostProcessCtrl() -> retValue: BPI_BattlePostProcessCtrl_C
BI_GetRandom(max: integer) -> retValue: integer
BI_GetRandom2(min: integer, max: integer) -> retValue: integer
BI_GetRandomF(max: number) -> retValue: number
BI_GetRandomF2(min: number, max: number) -> retValue: number
BI_BattleCameraIsNoMove() -> retValue: boolean
BI_AddResultDataForTalk(party: BtlParty) -> retValue: boolean
BI_GetBattleSoundManager() -> retValue: BPI_BattleSoundManager_C
BI_GetBattleEventUnitList() -> retValue: list of BPI_CharaBaseAccessor_C
BI_BattleCameraCurrentForce(blendTime: number) -> retValue: boolean
BI EffectManagerGetResidentSkillActionEffectByName(name: name) -> retVal: SkillActionEffect
BI_SetSaveCommandPage(command: E_BTL_UI_COMM_STEP) -> retValue: boolean
BI_GetSaveCommandPage() -> retValue: E_BTL_UI_COMM_STEP
BI_ClearSaveCommandPage() -> retValue: boolean
BI_InfoMessShowByCommonMess(messID: integer) -> retValue: boolean
BI_IsHugeBattle() -> retValue: boolean, DevID: integer
BI_EncountIsNoDeadEffect() -> retValue: boolean
BI_GetMapOutChara() -> retValue: map of E_BTL_CHAR_TYPE to BPI_CharaBaseAccessor_C
BI_SetBattlePlayRate(PlayRate: number) -> NoUse: boolean
BI_GetBattlePlayRate() -> PlayRate: number
BI_DestroyBattleCamera() -> retValue: boolean
BI_UICommandGetMenuStep() -> retValue: E_BTL_UI_COMM_STEP
BI_GetApplyResultData() -> retValue: BtlApllyResultData
BI_GetFinishedState() -> state: E_BTL_FINISHED_STATE, saveSlot: integer
BI EffectManagerGetResidentBstEffect(bst: E_BAD_STATUS, apper: E_CHARA_BAD_STATUS_APPEAR) -> retValue: BattleResidentEffect
BI_TaskUnitManagerAddKeepRefUnit(inUnit: BPI_CharaBaseAccessor_C) -> retValue: boolean
BI_DebugTimeStart() -> retValue: boolean
BI_DebugTimeEnd() -> retValue: boolean
BI_AutoSeqPause(pause: boolean) -> retValue: boolean
BI_DebugJsonLogTalkSuccess(devilID: integer) -> retValue: boolean
BI_TargetSelectPause(isPause: boolean) -> retValue: boolean
BI_GetPartyUtilInterface() -> retValue: BPI_PTUtilInterface
BI_GetPartyMemInterface() -> retValue: BPI_PTMemDataInterface
BI_GetMainInterface() -> retValue: BPI_MainInterface
BI_GetPartyFlagInterface() -> retValue: BPI_PTFlagInterface
BI_StartBlendOverride(blendTime: number) -> retValue: boolean
BI_EndBlendOverride() -> retValue: boolean
BI_StartFovyOverride(blendTime: number) -> retValue: boolean
BI_EndFovyOverride() -> retValue: boolean
BI_SetRailCam(SplineActor: BP_RailActor_C, eyeTarget: Vector, TargetActor: Actor, EnableCharaDitherCtrl: boolean) -> retValue: boolean
BI_TargetSelectGetCurrentTargetType() -> NewParam: E_SKILL_TARGET
BI_GetBattleTargetSelect() -> BPI: BPI_BattleTargetSelect_C
BI_TargetSelectStartSelect(inPartyIndex: integer, isCounter: boolean, isInvTarget: boolean, isCursorEnable: boolean) -> retValue: boolean
BI_TargetSelectSetTargetAll(inSide: E_BTL_SIDE) -> retValue: boolean
BI_GetPTUnitIniterface() -> retValue: BPI_PTBPInterface_C
BI_GetPartyBadStatus() -> retValue: BPI_PTBadStatusInterface
BI_InfoMessSetProgramStr(index: integer, string: string) -> retValue: boolean
BI_GetBossCtrl() -> retValue: BPI_BattleBossCtrl_C
BI_OverrideCameraTargetSocket(OverrideSocket: name) -> NoUse: boolean
BI_FieldPlayerReplace(inDevilList: list of integer) -> retValue: boolean
BI_FieldPlayerReplaceFinished() -> retValue: boolean
BI_FieldPlayerReplaceResult() -> retValue: map of integer to Transform
BI_FieldEnemyAddSpawnPost(index: integer) -> retValue: Transform
BI_GetMapCameraActor() -> retValue: Actor
BI_FieldGetComandBoxTransform() -> retValue: Transform
BI_GetCharAction() -> Success: boolean, RetValue: BPI_BattleCharAction_C
BI_AddAIFlag(Flag: integer) -> Ret: integer
BI_DelAIFlag(Flag: integer) -> Ret: integer
BI_CheckAIFlag(Flag: integer) -> Ret: boolean
BI_ClearAIFlag() -> Ret: integer
BI_SetAIValue(Value: integer, Index: integer) -> Ret: integer
BI_GetAIValue(Index: integer) -> Value: integer
BI_DelAIValue(Index: integer) -> Ret: integer
BI_ClearAIValueAll() -> Ret: integer
BI_GetSummonList() -> List: list of BtlSummonData
BI_SetSummonList(summonData: list of BtlSummonData) -> summonData: list of BtlSummonData, Ret: integer
BI_ClearSummonList() -> Ret: integer
BI_SetSummonDevilID(DevilID: integer, SummonPosID: integer) -> Ret: integer
BI_AddDrawPressIcon() -> Ret: integer
BI_GetAITurnNum() -> TurnNum: integer
BI_CommonInfoMessReserveTagParam(Index: integer, String: string) -> Ret: integer
BI_GetCurrentBGMID() -> ID: integer
BI_ToCommandBox() -> NoUse: boolean
BI_DrawPlayerUpliftingGauge(IsNowUplifting: boolean, SpendGaugeOnly: boolean) -> Ret: integer
BI_GetBattleUIManager() -> Ret: BPI_BattleUIManager_C
BI_BeginAutoBattle() -> NoUse: boolean
GI_GetUIMessage() -> ActionPanel: BPI_BattleMessage_C, Valid: boolean
BI_BattleStatusCreatePanel(StartPartyIndex: integer) -> RetValue: boolean
BI_BattleStatusIsFinished() -> OutFinished: boolean
BI_BattleStatusGetSelectedPartyIndex() -> OutPartyIndex: integer
BI_BattleStatusIsCanseled() -> OutCanseled: boolean
BI_InfoMessShowByCommonMessLabel(messLabel: name, SelectSkillScriptMessage: boolean) -> retValue: boolean
BI_GetPlayerUpliftingGauge() -> ret: integer
BI_ChkEnemySurpriseTurn() -> EnemySurpriseTurn: boolean
BI_SetCurrentBGMID(BGM ID: integer) -> No Use: boolean
BI_AddResultDataFujimi() -> Ret: boolean
BI_PrepareSkip() -> NoUse: boolean
BI_ReadyDebugMenu() -> Ret: boolean
BI_GetCamActorFactory() -> CamActorFactory: BPI_BattleCamActorFactory_C
BI_SummonSelectSetSummonParameter() -> OutParam: boolean
BI_GetAnalyzeItemStatusCtrl() -> AnalyzeItemStatusCtrl: Object
BI_BattleUISwitch(Sw: boolean, IncludeMonnAge: boolean) -> NoUse: boolean
BI_GetBattleCommand() -> BattleCommand: BPI_BattleCommand_C
BI_IsFinishedBattleCharaPanelFadeIn() -> IsFinished: boolean
BI_SetPartyPanelFadeOutStack(InIndex: integer, InStartTime: number, InOptionCheck: boolean, InVisibleCheck: boolean) -> OutParam: boolean
BI_SetPartyPanelEmptyStack(InIndex: integer, InStartTime: number, InOptionCheck: boolean, InVisibleCheck: boolean) -> retValue: boolean
BI_SetPartyPanelSummonStack(InIndex: integer, InPartyData: BtlParty, InStartTime: number, InOptionCheck: boolean) -> retValue: boolean
BI_IsFinishedPanelFadeOut(InIndex: integer) -> retValue: boolean
BI_HideActionName_forCommand() -> NoUse: boolean
BI_HideActionName_forSkill() -> NoUse: boolean
BI_ShowActionName_forCommand() -> NoUse: boolean
BI_ShowActionName_forSkill() -> NoUse: boolean
BI_GetSkillCureHPForUI(InActorIndex: integer, InTargetIndex: integer, InSkillId: integer) -> RetHP: integer
BI_GetSkillCureMPForUI(InActorIndex: integer, InTargetIndex: integer, InSkillId: integer) -> RetMP: integer
BI_GetItemCureHPForUI(InActorIndex: integer, InTargetIndex: integer, InItemId: integer) -> RetHP: integer
BI_GetItemCureMPForUI(InActorIndex: integer, InTargetIndex: integer, InItemId: integer) -> RetMP: integer
BI_CheckBattleEnd() -> EndType: E_BTL_END
BI Get Camera Accessor() -> Camera: BattleCamera_C
BI_CalcStatusListEnemyOrder() -> PartyIndex: list of integer
BI_SetVoiceProtection(Enable: boolean) -> NoUse: boolean
BI_UpdateBattleTempo() -> NoUse: boolean
BI_CheckContinuousBGMBattle() -> IsContinuous: boolean
BI_EndAutoBattle() -> NoUse: boolean
BI_UniqueSkill_CureMPMagatsuhiGaugeMax() -> ret: integer
BI_PartyPanelGetVisibility() -> IsVisible: boolean
BI_CheckBossRushChallengeMode() -> ret: boolean
BI_UniqueSkill_ActionEnd(isAllAction: boolean, isDeadOnly: boolean, reserveDeadPartyIndex: integer) -> ret: boolean
BI_UniqueSkill_BstDead(partyIndex: integer) -> ret: boolean
BI_CheckBossRush() -> IsBossRush: boolean
BI_GetEncountID() -> EncountID: integer, IsEvent: boolean
BI_GetEventSystem() -> EventSystem: BPI_BattleEventSystem_C
BI_GetEffectManager() -> Manager: BPI_BattleEffectManager_C
BI_InfoMessIsDispOn() -> isDispOn: boolean
BI_GetTaskModelManager() -> Manager: BPI_BattleTaskModelManager_C
BI_SetPrevBattleBGM(PrevBattleBGM: SoundAtomCue) -> NoUse: boolean
BI_GetWindowActivation() -> Active: boolean
```

### BPI_BattleNumberActor_C

Answered by `BattleNumberActor`.

`/Game/Blueprints/Battle/FrameWork/Actors/BPI_BattleNumberActor.BPI_BattleNumberActor_C`, a kind of `Interface`.

```lua
BI_IsFinished() -> IsFinished: boolean
BI_Update(Delta: number) -> NoUse: boolean
BI_Hide() -> NoUse: boolean
```

### BPI_BattleParticleManager_C

Answered by `BattleParticleManager`.

`/Game/Blueprints/Battle/FrameWork/Actors/BPI_BattleParticleManager.BPI_BattleParticleManager_C`, a kind of `Interface`.

```lua
BIAddParticle(ParticleObject: Object, SpawnTransform: Transform, RelativeTransform: Transform, TranslucencyPriority: integer, PairSetting: SkillEffectPairSetting, TargetActor: Actor, AttachSocketName: string, AllowPositionUpdate: boolean, ModSkeltal: SkeletalMesh, ModAnim: AnimSequenceBase, ModSocketName: name) -> HashID: string, isValid: boolean
BIIsAlive(HashID: string) -> IsAlive: boolean
BISetBeamParameter(HashID: string, Target: integer, Source: integer) -> IsValid: boolean
BISetProjectileParameter(HashID: string, Target: integer, Source: integer, Speed: number, Tangent: number) -> IsValid: boolean
BIAddParticle2(IPartySystem: BPI_BattleParty_C, ParticleObject: Object, Desc: BtlTaskDesc) -> HashID: string, IsValid: boolean
BIResetTransrateCache() -> NoUse: boolean
BISetDecalParameter(HashID: string, Material: MaterialInstance, AnimSetting: list of MaterialAnimSetting_T, LoopTimes: integer, CycleSec: number, Rotation: Rotator, RotRandMin: number, RotRandMax: number, Size: Vector, AbsolutelyNoRotation: boolean, IsCastOnlyStaticMesh: boolean) -> AnimSetting: list of MaterialAnimSetting_T, IsValid: boolean
BI_DestroyAll() -> NoUse: boolean
```

### BPI_BattleParty_C

Answered by `BattlePartySystem`.

`/Game/Blueprints/Battle/FrameWork/Actors/BPI_BattleParty.BPI_BattleParty_C`, a kind of `Interface`.

```lua
BI_GetEnemyLeaderPartyData() -> retValue: BtlParty
BI_DestroyUnitToMap() -> retValue: boolean
BI_const_GetPartyStart() -> retValue: integer
BI_const_GetPartyLoopMax() -> retValue: integer
BI_const_GetEnemyStart() -> retValue: integer
BI_const_GetEnemyNum() -> retValue: integer
BI_const_GetNPCStart() -> retValue: integer
BI_const_GetNPCNum() -> retValue: integer
BI_const_GetPlayerLoopMax() -> retValue: integer
BI_const_GetStockStart() -> retValue: integer
BI_const_GetStockLoopMax() -> retValue: integer
BI_const_GetOnBattleNumMax() -> retValue: integer
BI_const_GetPartnerStart() -> retValue: integer
BI_const_GetPartnerNum() -> retValue: integer
BI_const_GetPartnerLoopMax() -> retValue: integer
BI_AddFlag(index: integer, inFlag: E_BTL_PARTY_STAT) -> retValue: boolean
BI_DelFlag(Index: integer, flag: E_BTL_PARTY_STAT) -> NoUse: integer
BI_CheckFlag(index: integer, flag: E_BTL_PARTY_STAT) -> retValue: boolean
BI_AddFlag2(index: integer, flag: E_BTL_PARTY_STAT2) -> ret: integer
BI_DelFlag2(index: integer, flag: E_BTL_PARTY_STAT2) -> ret: integer
BI_CheckFlag2(index: integer, flag: E_BTL_PARTY_STAT2) -> retValue: boolean
BI_AddBehaviorFlag()
BI_DelBehaviorFlag()
BI_CheckBehaviorFlag()
BI_AddFlagPartyAll()
BI_AddFlag2PartyAll()
BI_DelFlagPartyAll()
BI_DelFlag2PartyAll()
BI_AddFlagPartnerAll()
BI_AddFlag2PartnerAll()
BI_DelFlagPartnerAll()
BI_DelFlag2PartnerAll()
BI_SetBadStatusOne(partyIndex: integer, inBst: E_BAD_STATUS, sw: boolean) -> retValue: boolean
BI_GetPartyUnit(partyIndex: integer) -> retValue: BPI_CharaBaseAccessor_C
BI_GetCharaID(partyIndex: integer) -> retValue: integer
BI_GetCharaData(partyIndex: integer) -> retValue: BtlCharData
BI_GetPartyData(partyIndex: integer) -> retValue: BtlParty
BI_CheckBadStatus(index: integer, bst: E_BAD_STATUS) -> retValue: boolean
BI_IsUseableItem(partyIndex: integer, itemID: integer) -> retValue: boolean
BI_IsInField(partyIndex: integer) -> retValue: boolean
BI_const_GetEnemyLoopMax() -> retValue: integer
BI_DelBadStatusTurnCounter(partyIndex: integer) -> retValue: boolean
BI_AddHPMP(index: integer, inValue: integer, isHP: boolean) -> retValue: boolean
BI_SetDeadParam(index: integer) -> retValue: boolean
BI_GetAuraState(index: integer) -> retValue: E_CHARA_AURA_TYPE
BI_IsNKM(index: integer) -> retValue: boolean
BI_SetNkmStockIn(index: integer) -> retValue: integer
BI_GetBadStatus(index: integer) -> retValue: integer
BI_GetUnitStateMotion(index: integer) -> retValue: E_CHARA_MOTION_ID
BI_GetName(index: integer) -> retValue: text
BI_SetHPMP(index: integer, inValue: integer, isHP: boolean) -> retValue: boolean
BI_DestroyUnit(index: integer, isDestroyActor: boolean) -> retValue: boolean
BI_SetNewPartyIn(index: integer) -> retValue: integer, devilID: integer, newEntryIndex: integer
BI_SetPartyUnit(index: integer, inUnit: BPI_CharaBaseAccessor_C, devilID: integer, type: E_BTL_CHAR_TYPE, isReader: boolean) -> retValue: boolean
BI_SetPartyHomeTransform(index: integer, data: Transform) -> retValue: boolean
BI_UnitSetVisibility(index: integer, sw: boolean, ParticleInterlock: boolean, DeactivateParticle: boolean) -> retValue: boolean
BI_UnitSetVisibilityAll(sw: boolean) -> retValue: boolean
BI_IsDead(index: integer) -> retValue: boolean
BI_IsHero(index: integer) -> retValue: boolean
BI_IsExist(index: integer) -> retValue: boolean
BI_CanTurnAct(index: integer) -> retValue: boolean
BI_GetUseableSkillList(index: integer) -> retValue: list of boolean
BI_Replace(index_A: integer, index_B: integer, type: E_SUMMON_TYPE) -> retValue: boolean
BI_IsStock(index: integer) -> retValue: boolean
BI_GetSide(index: integer) -> side: E_BTL_SIDE
BI_GetSkillCost(index: integer, skillID: integer) -> retValue: integer
BI_IsNearDeath(index: integer) -> retValue: boolean
BI_GetPartyTransform(index: integer) -> retValue: Transform
BI_ExpendAction(index: integer, isForceFinish: boolean) -> retValue: boolean
BI_UpdateUnitState(index: integer, noCureEffect: boolean, isLecerationDam: boolean, updateLookAt: boolean) -> retValue: boolean
BI_GetHPRatio(index: integer) -> retValue: number
BI_GetNowHP(index: integer) -> retValue: integer
BI_GetMaxHP(index: integer) -> retValue: integer
BI_GetNowMP(index: integer) -> retValue: integer
BI_GetMaxMP(index: integer) -> retValue: integer
BI_GetHeroCharaType() -> NewParam: E_BTL_CHAR_TYPE
BI_ConditionMapGetSkillID(index: integer, type: E_BTL_CNT) -> retValue: integer
BI_ConditionMapIsExist(index: integer) -> retValue: boolean
BI_UpdateEnemyInfo() -> retValue: boolean
BI_EnemyInfoDamageHP(partyIndex: integer, damageHP: integer, ainmTime: number) -> NewParam3: boolean
BI_EnemyInfoDrawSwitchHPBarOne(partyIndex: integer, sw: boolean, ForDamage: boolean, Use2Line: boolean, IsUseSkipTarget: boolean) -> retValue: boolean
BI_GetComboHitCount(index: integer) -> retValue: integer
BI_EnemyInfoDrawSwitchCombo_LOne(partyIndex: integer, sw: boolean) -> retValue: boolean
BI_EnemyInfoDrawUpdateCombo(index: integer) -> retValue: boolean
BI_EnemyInfoDrawAddCombo_LOne(index: integer) -> retValue: boolean
BI_EnemyInfoDrawSwitchCombo_SOne(index: integer, sw: boolean) -> retValue: boolean
BI_GetActOrder(partyIndex: integer) -> retValue: integer
BI_GetUseableSubSkillList(partyIndex: integer) -> retValue: list of boolean
BI_EnemyInfoDrawAutoHideOneAll(partyIndex: integer, deltaTime: number) -> retValue: boolean
BI_EnemyInfoDrawAttachToCamera(partyIndex: integer, attach: boolean) -> retValue: boolean
BI_GetHeroUnit() -> retValue: BPI_CharaBaseAccessor_C
BI_GetNextPlusCombo(partyIndex: integer) -> retValue: integer
BI_SetPartyBlank(index: integer) -> retValue: boolean
BI_GetActListForRelativeScale(partyIndex: integer) -> retValue: list of integer
BI_EnemyInfoUpdatePositionHPBar(index: integer) -> retValue: boolean
BI_UnitLookAt(partyIndex: integer, location: Vector) -> NewParam1: boolean
BI_LookAtAve(partyIndex: integer) -> retValue: boolean
BI_BreakLookAt(partyIndex: integer) -> retValue: boolean
BI_GetSideAveLocation() -> PlayerSide: map of string to Vector, EnemySide: map of string to Vector
BI_GetShounenUnit() -> retValue: BPI_CharaBaseAccessor_C
BI_UnitSetVisibilitySideAll(sw: boolean, isPlayer: boolean) -> retValue: boolean
BI_AddIsInfieldList(side: E_BTL_SIDE, partyIndex: integer) -> retValue: boolean
BI_GetSideActList(side: E_BTL_SIDE) -> retValue: list of integer
BI_GetActListAll() -> retValue: list of integer
BI_UnitGetVisibility(Index: integer) -> IsVisible: boolean
BI_GetCommandTargetLocation() -> retValue: Vector
BI_BeHome(Index: integer) -> NoUse: boolean
BI_BeHomeSideAll(IsPlayer: boolean) -> NoUse: boolean
BI_UnitSetDitherValueSideAll(Time: number, IsFadeOut: boolean, IsPlayer: boolean) -> NoUse: boolean
BI_GetCommandBoxTransform() -> retValue: Transform
BI_IsUplifting(PartyIndex: integer) -> Ret: boolean
BI_GetHeroIndex() -> index: integer
BI_UnitSetLOD(PartyIndex: integer, LOD: integer) -> NoUse: boolean
BI_UnitSetLODSideAll(LOD: integer, IsPlayer: boolean) -> NoUse: boolean
BI_GetSideIsTargetList(Side: E_BTL_SIDE) -> List: list of integer
BI_IsDown(PartyIndex: integer) -> IsDown: boolean
BI_DelIsInFieldList(side: E_BTL_SIDE, PartyIndex: integer) -> NoUse: boolean
BI_ModeChange(partyIndex: integer, afterDevilID: integer) -> Ret: boolean
BI_GetEnemyLeaderIndex() -> PartyIndex: integer
BI_EnemyInfoDrawSwitchAishouNoticeAll(ActorIndex: integer, DefenceAishou: list of E_ATTRIBUTE_TYPE, IsShowAll: boolean, Sw: boolean, ForEnemy: boolean, ForFriend: boolean, Immediately: boolean, IsPenetration: boolean) -> DefenceAishou: list of E_ATTRIBUTE_TYPE, NoUse: boolean
BI_GetEnableFirstPartyIndex() -> PartyIndex: integer
BI_GetBattlePartyIndexByNkmIndex(InNkmIndex: integer, InPlayerIndex: integer, InType: integer) -> OutPartyIndex: integer
BI_IsExistInParty(CharaID: integer) -> IsExist: boolean
BI_GetBattleEnemyNumber() -> OutNumber: integer
BI_GetBattleEnemyPartyIndexByIndex(InIndex: integer) -> OutPartyIndex: integer
BI_EnemyInfoSetEnableUpdatePosition(Enable: boolean) -> NoUse: boolean
BI_GetNameAddID(PartyIndex: integer) -> Name: text
BI_GetAllIsInFieldPartyData(IsTargetOnly: boolean) -> PartyData: list of BtlParty
BI_GetAllIsTargetList() -> List: list of integer
BI_EnemyInfoDrawSwitchPartyAll(Sw: boolean) -> NoUse: boolean
BI_EnemyInfoClearAll() -> NoUse: boolean
BI_IsDeadDamage(PartyIndex: integer, Damage: integer) -> Fatality: boolean
BI_CheckBossFlag(PartyIndex: integer, BossFlag: E_BTL_BOSS_FLAG) -> IsTrue: boolean
BI_GetPartyHomeTransform(PartyIndex: integer) -> Home: Transform
BI_IsAlreadyDead(PartyIndex: integer) -> IsDead: boolean
BI_CheckMitama(partyIndex: integer) -> ret: boolean
BI_GetMitamaAnalyzeData(partyIndex: integer) -> analyzeData: AnalyzeData
BI_GetKuishibariCureHP(PartyIndex: integer, Level: E_KUISHIBARI_LEVEL) -> CureHP: integer
BI_EnemyInfoGetCurrentHP(PartyIndex: integer) -> CurrentHP: integer
BI_IsGuest(PartyIndex: integer) -> Valid: boolean
BI_CheckMagatsuhiDevil(partyIndex: integer) -> ret: boolean
BI_GetMagatsuhiDevilAnalyzeData(partyIndex: integer) -> analyzeData: AnalyzeData
BI_GetMagatsuhiDevilDropItemID(partyIndex: integer) -> itemIDArray: list of integer
BI_GetMagatsuhiDevilMagatsuhiSkill(partyIndex: integer) -> skillIDArray: list of integer
BI_UniqueSkill_ChangeTest(SrcIndex: integer, DstIndex: integer) -> NoUse: boolean
BI_GetStealMagatsuhiSkill(partyIndex: integer) -> skillId: integer
BI_GetActCounter(PartyIndex: integer) -> Counter: integer
BI_IsBossRushChallengeModeEnemy(partyIndex: integer) -> ret: boolean
BI_GetBossRushChallengeModeAnalyzeData(partyIndex: integer) -> analyzeData: AnalyzeData
BI_GetPrevHPRatio(PartyIndex: integer) -> Ratio: number
BI_IsPhisicsTaisei(partyIndex: integer, attr: E_ATTRIBUTE_TYPE) -> ret: boolean
```

### BPI_BattlePostProcessCtrl_C

Answered by `BattlePostProcessCtrl`.

`/Game/Blueprints/Battle/FrameWork/Actors/BPI_BattlePostProcessCtrl.BPI_BattlePostProcessCtrl_C`, a kind of `Interface`.

```lua
BI_RadialBlurSetValue(sw: boolean, BlurOrigin: Vector, scale: number, damage: number, StartAmount: number, EndAmount: number, StartKeepSec: number, LeapSec: number) -> retValue: boolean
BI_AddOrUpdateBlendable(PostProcessMaterial: MaterialInstanceDynamic, Waight: number) -> RetVal: boolean
BI_CounterEnd() -> noUse: boolean
BI_CounterBegin() -> NoUse: boolean
BI_CounterActorStopEnd(ActorPartyIndex: integer) -> NoUse: boolean
BI_CounterActorStopEnd2(Actor: Actor) -> RetVal: boolean
BI_MotionBlurEnable(Enable: boolean) -> NoUse: boolean
BI_YugamiUpdate(Weight: number, FogColor: LinearColor) -> NoUse: boolean
BI_OomagatokiUpdate(Weight: number) -> NoUse: boolean
BI_WhiteOutUpdate(Weight: number) -> NoUse: boolean
BI_SetMapDarkAlpha(Alpha: number) -> NoUse: boolean
BI_SetCharaBlackWeight(weight: number) -> dummy: boolean
BI_SetCharaBlackScalar(parameterName: name, value: number) -> dummy: boolean
BI_SetCharaBlackVector(parameterName: name, value: LinearColor) -> dummy: boolean
BI_RemovePostMaterial(MID: MaterialInstanceDynamic) -> NoUse: boolean
BI_InitializeQuiz(OriginTransform: Transform) -> dummy: boolean
BI_FinalizeQuiz() -> dummy: boolean
BI_SetQuizWipeWeight(weight: number) -> dummy: boolean
BI_SetQuizWipeScalar(parameterName: name, value: number) -> dummy: boolean
BI_SetQuizWipeVector(parameterName: name, value: LinearColor) -> dummy: boolean
BI_SetQuizCorrectWeight(weight: number) -> dummy: boolean
BI_SetQuizCorrectScalar(parameterName: name, value: number) -> dummy: boolean
BI_SetQuizCorrectVector(parameterName: name, value: LinearColor) -> dummy: boolean
BI_SetQuizWrongWeight(weight: number) -> dummy: boolean
BI_SetQuizWrongScalar(parameterName: name, value: number) -> dummy: boolean
BI_SetQuizWrongVector(parameterName: name, value: LinearColor) -> dummy: boolean
BI_RemoveYugami() -> NoUse: boolean
BI_RemoveWhiteOut() -> NoUse: boolean
BI_AddQuizExposureCompensation(AddValue: number) -> dummy: boolean
BI_ResetQuizExposureCompensation() -> dummy: boolean
```

### BPI_BattleSoundManager_C

Answered by `BattleSoundManager`.

`/Game/Blueprints/Battle/FrameWork/Actors/BPI_BattleSoundManager.BPI_BattleSoundManager_C`, a kind of `Interface`.

```lua
BI_PlayResidentSE(SEName: name, location: Vector) -> retValue: boolean
BI_PlayAssetSE(data: SoundAtomCue, location: Vector, IgnorePlayRate: boolean) -> retValue: boolean
BI_GetResidentSEByName(name: string) -> retValue: SoundAtomCue
BI_ChangeBGM(ID: integer, BGM Type: BattleBGMType, FadeType: EFadeType, IsContinuousBGMBattle: boolean) -> Valid: boolean
BI_StopAllSE() -> NoUse: boolean
BI_PlayAssetSE_2D(Data: SoundAtomCue, IgnorePlayRate: boolean) -> NoUse: boolean
BI_BeginShowStat()
BI_EndShowStat()
BI_AddAtomComp(AtomComp: AtomComponent, SyncPlaybackSpeed: boolean)
BI_RememberCurrentBGM(PrevBattleBGM: SoundAtomCue) -> NoUse: boolean
```

### BPI_BattleTargetSelect_C

Answered by `BattleTargetSelect`.

`/Game/Blueprints/Battle/FrameWork/Actors/BPI_BattleTargetSelect.BPI_BattleTargetSelect_C`, a kind of `Interface`.

```lua
BI_GetCurrentTargetType() -> TargetType: E_SKILL_TARGET
BI_CalcLookAtGlobalPos(TargetType: E_SKILL_TARGET, SocketName: name) -> GlobalPos: Vector, IsValid: boolean
BI_GetInvTargetIndex() -> TargetIndex: integer
BI_DrawClearAll() -> NoUse: boolean
BI_SetInvTargetIndex(TargetIndex: integer) -> NoUse: boolean
BI_SetOverrideCommandCamera(IsOverride: boolean) -> NoUse: boolean
BI_IsOverrideCommandCamera() -> IsOverride: boolean
BI_SetPlayerTargetIndex(PartyIndex: integer) -> NoUse: boolean
BI_SetTargetType_Item(ItemID: integer) -> NoUse: boolean
BI_SetTargetType_Skill(SkillID: integer) -> NoUse: boolean
BI_GetCurrentTargetIndex() -> PartyIndex: integer
BI_SetCureHPExpection_Item(ItemID: integer, UserIndex: integer) -> NoUse: boolean
BI_SetCureHPExpection_Skill(SkillID: integer, UserIndex: integer) -> NoUse: boolean
BI_DirectSelectTargetIndex(PartyIndex: integer)
BI_DirectDecideTargetIndex(PartyIndex: integer)
BI_IsDirectDicided() -> IsDecided: boolean
BI_ResetDirectDicided()
```

### BPI_BattleTaskFactory_C

Answered by `BattleActionTaskFactory`.

`/Game/Blueprints/Battle/FrameWork/Actors/BPI_BattleTaskFactory.BPI_BattleTaskFactory_C`, a kind of `Interface`.

```lua
BI_GetParentNameTaskCnt(parentName: string) -> retCnt: integer
BI_AddSetUnitMotion(waitTaskList: list of integer, parentName: string, motionID: E_CHARA_MOTION_ID, partyIndex: integer, waitMotionFinish: boolean, StartPosition: number, IsPlayOneScale: boolean) -> waitTaskList: list of integer, retValue: integer
BI_AddCamRailSkillTask(waitTaskList: list of integer, parentName: string, actorIndex: integer, targetIndex: integer, type: E_BTL_SKILL_CAM_TYPE, name: string, isHokan: boolean, isConsiderActor: boolean, IsOverrideHokanSpeed: boolean, IsHokanSpeedMax: boolean, DoNotResetUnitAveLocation: boolean) -> waitTaskList: list of integer, retValue: integer
BI_AddPlayEffectTask(waitTaskList: list of integer, parentName: string, particleData: ParticleSystem, actorIndex: integer, targetIndex: integer, taskData: BtlTaskData, taskData2: BtlTaskData, transform: Transform, ModSkeletalMesh: SkeletalMesh, ModAnim: AnimSequenceBase, ModAttachSocketName: name, IsPairTargetOverride: boolean, PairTargetLocation: Vector, IsIgnoreSideScale: boolean) -> waitTaskList: list of integer, retValue: integer
BI_AddDeltaWaitTask(waitTaskList: list of integer, parentName: string, deltaTime: number) -> waitTaskList: list of integer, retValue: integer
BI_AddPlayCamShake(waitTaskList: list of integer, parentName: string, playID: integer, RowName: string, ShakeClass: class of MatineeCameraShake, scale: number) -> waitTaskList: list of integer, retValue: integer
BI_AddRadialBlurTask(waitTaskList: list of integer, parentName: string, targetIndex: integer, socketName: string, value: number, sw: boolean, damage: number, StartAmount: number, EndAmount: number, StartKeepSec: number, LerpSec: number, Origin: Vector, Offset: Vector, UseOrigin: boolean) -> waitTaskList: list of integer, retValue: integer
BI_MakeDeadTask(NewParam: list of integer, parentName: string, partyIndex: integer, deltaTime: number, deadType: E_BTL_DEAD_EFFECT, Immediately: boolean, IgnoreEnemyKilled: boolean) -> NewParam: list of integer, retValue: integer
BI_AddUnitAttackMoveTask(NewParam: list of integer, parentName: string, srcIndex: integer, dstIndex: integer, waitEnd: boolean, speed: number, revDeg: number, isLocationMove: boolean, moveLocation: Vector, lookLocation: Vector, AttackMotion: E_CHARA_MOTION_ID) -> NewParam: list of integer, retValue: integer
BI_AddMessageTask(waitTaskList: list of integer, parentName: string, messageID: integer, program_no: integer, addString: string, sw: boolean, PlayRate: number, ElementNumber: integer, ShowPosition: integer, IsSkillOrItemName: boolean, SkillID: integer, SkillAptitude: integer, ItemID: integer) -> waitTaskList: list of integer, retValue: integer
BI_AddNumEffectTask(waitTaskList: list of integer, parentName: string, partyIndex: integer, HPNum: integer, MPNum: integer, type: E_BTL_NUMEFF, hitType: E_BTL_UTIL_ICON_TYPE, criticalLevel: integer, randArea: number, PlayRate: number, isResist: boolean, PositionOffset: Vector, IsDead: boolean, Kuishibari: E_KUISHIBARI_LEVEL, IsSkipping: boolean, CheckTargetInCamera: boolean) -> waitTaskList: list of integer, retValue: integer
BI_AddPartyPanelCtrlTask(waitTaskList: list of integer, parentName: string, partyIndex: integer, value: integer, ctrl: E_BTL_PANEL_CTRL, sw: boolean) -> waitTaskList: list of integer, retValue: integer
BI_AddUnitBackStepTask(waitTaskList: list of integer, parentName: string, targetIndex: integer, waitEnd: boolean, direction: E_AVOID_DIRECTION) -> waitTaskList: list of integer, retValue: integer
BI_AddApplyUnitStateTask(waitTaskList: list of integer, parentName: string, targetIndex: integer, noCureEffect: boolean, isLecerationDam: boolean, updateLookAt: boolean) -> waitTaskList: list of integer, retValue: integer
BI_AddRecomeTask(waitTaskList: list of integer, parentName: string, partyIndex: integer) -> waitTaskList: list of integer, retValue: integer
BI_AddInfoMessTask(waitTaskList: list of integer, parentName: string, srcIndex: integer, dstIndex: integer, skillID: integer, timing: E_SKILL_INFO_MESS_TIMING, bst: E_BAD_STATUS, isMaster: boolean, msgID: integer, PlayRate: number, OverrideDurationSec: number) -> waitTaskList: list of integer, retValue: integer
BI_AddUnitActionTask(waitTaskList: list of integer, parentName: string, partyIndex: integer, action: E_CHARA_ACTION_TYPE, option: integer, FloatOption: number) -> waitTaskList: list of integer, retValue: integer
BI_IsExistTaskForPecID(pecID: integer) -> retValue: boolean
BI_AddBlankExistTask(waitTaskList: list of integer, parentName: string) -> waitTaskList: list of integer, retValue: integer
BI_DestroyTaskForPecID(pecID: integer) -> isSuccess: boolean
BI_AddPlaySETask(waitTaskList: list of integer, parentName: string, SEName: string, data: SoundAtomCue, location: Vector, IsPlay2D: boolean, IgnorePlayRate: boolean) -> waitTaskList: list of integer, retValue: integer
BI_PrintTaskType() -> retValue: boolean
BI_AddAnimationCameraTask(waitTaskList: list of integer, parentName: string, rate: number, space: ECameraAnimationSpace, cameraAsset: CameraAnimationAsset, spawnTransform: Transform, blendInTime: number, blendOutTime: number, ShowActorIndex: integer, IsParty: boolean, ShowTargetIndex: integer, FocusTarget: integer, FocusActor: integer, SocketName: string, CameraAsset2nd: CameraAnimationAsset, LerpAlpha: number, VisiblePartyIndexes: list of integer, InvisiblePartyIndexes: list of integer, CleanUp: boolean, IsUseTargetScale: boolean) -> waitTaskList: list of integer, VisiblePartyIndexes: list of integer, InvisiblePartyIndexes: list of integer, retPecID: integer
BI_AddCallSummonTask(waitTaskList: list of integer, parentName: string, partyIndex: integer) -> waitTaskList: list of integer, retPecID: integer
BI_AddCallSkillEventTask(WaitCommandIndex: list of integer, ParentName: string, SkillAction: Object, Step: integer, RemainSec: number) -> WaitCommandIndex: list of integer, RetPecID: integer
BI_AddUnitMoveTask(waitTaskList: list of integer, parentName: string, partyIndex: integer, moveTargetPos: Vector, lookTargetPos: Vector, moveTime: number, LookSpeed: number, waitMoveFinish: boolean) -> waitTaskList: list of integer, retPecID: integer
BI_AddDisplayFadeTask(WaitTaskList: list of integer, ParentName: string, IsFadeOut: boolean, IsWhite: boolean, DurationSec: number) -> WaitTaskList: list of integer, RetPecID: integer
BI_AddHitLightTask(WaitTaskList: list of integer, ParentName: string, SkillInstance: Object, TargetIndex: integer) -> WaitTaskList: list of integer, RetPecID: integer
BI_AddDecalTask2(WaitTaskList: list of integer, ParentName: string, Partyindex: integer, DecalMaterial: MaterialInstance, MaterialAnimSetting: list of MaterialAnimSetting_T, DecalSize: Vector, OffsetLocation: Vector, AttachPointName: name, OverrideLifeSec: number, LocationType: integer, Rotation: Rotator, RotationRandMin: number, RotationRandMax: number, IsPutOnPartyCenter: boolean, PartyCenterRelativeTrans: Transform, AbsolutelyNoRotation: boolean, IsCastOnlyStaticMesh: boolean, SkillActionBase: BPI_BattleSkillActionBase_C) -> WaitTaskList: list of integer, MaterialAnimSetting: list of MaterialAnimSetting_T, RetPecID: integer
BI_AddSkillLightTask(WaitTaskList: list of integer, ParentName: string, LightParam: BTL_ADD_SKILL_LIGHT_TASK_DATA) -> WaitTaskList: list of integer, RetPecID: integer
BI_AddUnitStayDirToTargetTask(waitTaskList: list of integer, parentName: string, srcIndex: integer, dstIndex: integer, speed: number, UseVector: boolean, LookPoint: Vector) -> waitTaskList: list of integer, retPecID: integer
BI_AddExtActMessTask(waitTaskList: list of integer, parentName: string, extraAction: E_BTL_EXTRA_ACTION, time: number, actorIndex: integer, targetIndex: integer) -> waitTaskList: list of integer, retPecID: integer
BI_AddDecalToEffectTask(WaitCommandIndex: list of integer, ParentName: string, Material: MaterialInstance, AnimSetting: list of MaterialAnimSetting_T, LoopTimes: integer, CycleSec: number, Rotation: Rotator, RotRandMin: number, RotRandMax: number, Size: Vector, EffectID: list of integer, AbsolutelyNoRotation: boolean, IsCastOnlyStaticMesh: boolean, SkillActionBase: BPI_BattleSkillActionBase_C) -> WaitCommandIndex: list of integer, AnimSetting: list of MaterialAnimSetting_T, EffectID: list of integer, RetPecID: integer
BI_GetTaskForPecID(PecID: integer) -> ActionTask: Actor
BI_AddSetUnitShake(waitTaskList: list of integer, parentName: string, partyIndex: integer, magnitude: number, time: number, waitShakeFinish: boolean) -> waitTaskList: list of integer, retPecID: integer
BI_AddUtilIconTask(waitTaskList: list of integer, parentName: string, partyIndex: integer, iconType: E_BTL_UTIL_ICON_TYPE, playRate: number, IsSkipping: boolean) -> waitTaskList: list of integer, retPecID: integer
BI_AddPlaySEUnitAttachTask(waitTaskList: list of integer, parentName: string, SEName: string, data: SoundAtomCue, targetIndex: integer, socketName: string, IgnorePlayRate: boolean) -> waitTaskList: list of integer, retPecID: integer
BI_MakeAddMagGaugeTask(waitTaskList: list of integer, parentName: string, addMagGauge: integer, targetIndex: integer) -> retPecID: list of integer
BI_AddReichiPointTask(waitTaskList: list of integer, parentName: string, addValue: integer, PlayRate: number) -> retPecID: integer
BI_AddPlayAbsorptionEffectTask(WaitTaskList: list of integer, ParentName: string, ActorIndex: integer, TargetIndex: integer, AbsorptionPointSocket: name, AbsorptionPointOffset: Vector, AbsorptionRadius: CurveVector, IsReverse: boolean) -> RetPecID: integer
BI_BeginHitStop(WaitTaskList: list of integer, ParentName: string, SkillAction: Actor) -> RetPecID: integer
BI_AddCameraDOFTask(WaitTaskList: list of integer, ParentName: string, FocalDistance: number, Scale: number, DurationSec: number) -> WaitTaskList: list of integer, RetPecID: integer
BI_GetTaskTypeTaskCnt(type: E_BTL_TASK_COM) -> cnt: integer
BI_AddPressIconTask(waitTaskList: list of integer, parentName: string, PlayRate: number, pressType: E_BTL_PRESS_TYPE, DoCalcAndApply: boolean) -> waitTaskList: list of integer, RetPecID: integer
BI_AddUpliftingTask(waitTaskList: list of integer, parentName: string, partyIndex: integer, sw: boolean) -> RetPecID: integer
BI_AddFirstSettingTask(WaitTaskList: list of integer, ParentName: string, SkillAction: Actor) -> PecID: integer
BI_AddBeHomeSideAllTask(WaitTaskList: list of integer, ParentName: string, Side: E_BTL_SIDE) -> WaitTaskList: list of integer, PecID: integer
BI_AddUnitVisibilitySideAll(WaitTaskList: list of integer, ParentName: string, Side: E_BTL_SIDE, SW: boolean) -> WaitTaskList: list of integer, PecID: integer
BI_MakeDamageTask(WaitTaskList: list of integer, parentName: string, srcPartyIndex: integer, dstPartyIndex: integer, type: E_BTL_DAMAGE_HIT_TYPE, hpDamage: integer, mpDamage: integer, bst: integer, dead: boolean, deadType: integer, HP1: boolean, playRate: number) -> WaitTaskList: list of integer, ret: boolean, Tasklist: list of integer
BI_AddBeHomeTask(WaitTaskList: list of integer, ParentName: string, PartyIndex: integer) -> PecID: integer
BI_AddUnitVisibilityTask(WaitTaskList: list of integer, ParentName: string, PartyIndex: integer, SW: boolean, ParticleInterlock: boolean) -> PecID: integer
BI_AddSetActorTransformTask(WaitTaskList: list of integer, ParentName: string, PartyIndex: integer, Transform: Transform) -> RetPecID: integer
BI_AddSummonTsukuyomiTask(WaitTaskList: list of integer, ParentName: string) -> WaitTaskList: list of integer, RetPecID: integer
BI_AddDrawPlayerUpliftingGaugeTask(WaitTaskList: list of integer, ParentName: string, SpendGaugeOnly: boolean) -> RetPecID: integer
BI_MakeUpliftingTask(WaitTaskList: list of integer, ParentName: string, Side: E_BTL_SIDE, sw: boolean) -> Ret: integer
BI_TaskSort() -> NoUSe: boolean
BI_AddInfoMessByLabelTask(WaitTaskList: list of integer, ParentName: string, Label: string, partyIndex: integer, SelectSkillScriptMessage: boolean, playRate: number) -> RetPecID: integer
BI_AddCamRailTask(WaiitTaskList: list of integer, ParentName: string, PartyIndex: integer, Type: E_BTL_CAM_TYPE, InterpWait: boolean, ManualName: string, StopWait: boolean, DeltaWait: number) -> PecID: integer
BI_MakeKuishibariInfoTask(WaitTaskList: list of integer, ParentName: string, TargetIndex: integer, Param1Index: integer, SkillID: integer, PlayRate: number) -> RetPecIDs: list of integer, WaitPecIDs: list of integer
BI_AddStopAllSE Task(WaitTaskList: list of integer, ParentName: string) -> PecID: integer
BI_ForceUpdate(PecID: integer) -> NoUse: boolean
BI_AddIgnoreSkillSkipTask(WaitTaskList: list of integer, ParentName: string, SkillAction: Object) -> RetPecID: integer
BI_AddStopAllParticleTask(WaitTaskList: list of integer, ParentName: string) -> WaitTaskList: list of integer, RetPecID: integer
BI_OpenTutorialWindowTask(WaitTaskList: list of integer, ParentName: string, TutorialType: E_TUTORIAL_WINDOW_MESSAGE_TYPE, OpenRemainSec: number) -> WaitTaskList: list of integer, RetPecID: integer
BI_AddUnitModelLoadTask(WaitTaskList: list of integer, ParentName: string, Load ID: integer, SpawnTransform: Transform, PartyIndex: integer, RegisterAsAnEnemy: boolean) -> Ret PecID: integer
BI_AddUnitScaleResetTask(WaitTaskList: list of integer, ParentName: string, PartyIndex: integer) -> WaitTaskList: list of integer, Ret PecID: integer
BI_AddCtrlPostProcess(WaitTaskIndex: list of integer, ParentName: string, PostMaterials: list of MaterialInstance, MaterialAnimSetting: list of MaterialAnimSetting_T) -> WaitTaskIndex: list of integer, PostMaterials: list of MaterialInstance, MaterialAnimSetting: list of MaterialAnimSetting_T, PecID: integer
BI_AddSummonTask(WaitTaskList: list of integer, ParentName: string, SrcIndex: integer, DstIndex: integer, UseForceTransform: boolean, ForceTransform: Transform, ReturnEffectLocation: Vector, IsGodSkillSummon: boolean) -> WaitTaskList: list of integer, RetPecID: integer
BI_AddResetCharaParticleTask(WaitTaskList: list of integer, ParentName: string, TargetIndex: integer) -> RetPecID: integer
BI_AddUnlockAchievementTask(WaitTaskList: list of integer, ParentName: string, Achievement: EAchievementFlag) -> RetPecID: integer
BI_MakeCureTask(waitTaskList: list of integer, parentName: string, srcPartyIndex: integer, dstPartyIndex: integer, type: E_BTL_CURE, hpCure: integer, mpCure: integer, bstCure: integer) -> waitTaskList: list of integer, ret: integer
BI_MakePartyPanelShowTask(WaitTaskList: list of integer, ParentName: string, WaitAfterShow: number) -> RetPecID: integer
BI_MakeCloseUpCameraTask(WaitTaskList: list of integer, ParentName: string, PartyIndex: integer, CamType: E_BTL_CAM_TYPE, HaveToBeHome: boolean) -> PecID: integer
BI_ClearValidArray() -> NoUse: boolean
BI_GetUpdateTimes() -> TickTimes: integer
BI_IsTerminalTask(PecID: integer) -> IsTerminal: boolean
BI_OutputDebugTaskInfo(FilePath: string, FileName: string) -> NoUse: boolean
BI_AddDebugTaskInfo(Info: string, TaskInfo: DebugBattleTaskInfo) -> TaskInfo: DebugBattleTaskInfo, NoUse: boolean
BI_ResetDebugTaskInfo() -> NoUse: boolean
BI_AddCtrlCharaMaterialTask(WaitTaskList: list of integer, ParentName: string, TargetIndex: integer, MaterialAnimSetting: list of MaterialAnimSetting_T) -> PecID: integer
BI_MakeMusMahDirection(WaitTaskList: list of integer, ParentName: string, TargetIndex: integer, IsSkipping: boolean) -> RetWaitTaskList: list of integer
```

### BPI_BattleTaskModelManager_C

Answered by `BattleTaskModelManager`.

`/Game/Blueprints/Battle/FrameWork/Actors/BPI_BattleTaskModelManager.BPI_BattleTaskModelManager_C`, a kind of `Interface`.

```lua
BI_DestroyReserveUnits() -> NoUse: boolean
```

### BPI_BattleUIManager_C

Answered by `BattleUIManager`.

`/Game/Blueprints/Battle/FrameWork/Actors/BPI_BattleUIManager.BPI_BattleUIManager_C`, a kind of `Interface`.

```lua
BI_PressIconSlideOut() -> Ret: boolean
BI_PressIconSlideIn() -> Ret: boolean
BI_UpliftingGaugeSlideOut() -> Ret: boolean
BI_UpliftingGaugeSlideIn() -> Ret: boolean
BI_ShowBlankNumber(HP Value: integer, MP Value: integer, HitType: E_BTL_UTIL_ICON_TYPE, Level: integer, NumEffectType: E_BTL_NUMEFF, SocketLocation: Vector, PosOffset: Vector2D, Ratio : integer, PlayRate: number, SizeRate: number, PartyIndex: integer) -> PosOffset: Vector2D, Number: BPI_BattleNumberActor_C
BI_HideNumber(Number: BPI_BattleNumberActor_C) -> NoUse: boolean
BI_UtilIconShowByPartyIndex(Type: E_BTL_UTIL_ICON_TYPE, PlayRate: number, PartyIndex: integer, SocketName: name) -> Icon: BPI_BattleUtilIconActor_C
BI_UtilIconHide(Icon: BPI_BattleUtilIconActor_C) -> NoUse: boolean
BI_PressIconIsWorking() -> IsWorking: boolean
BI_IsDisappearedMainUI() -> IsDisappeared: boolean
BI_GetMainUIDisappeared() -> PressIcon: boolean, Uplifting: boolean
BI_PressIconAreAllShown() -> Shown: boolean
```

### BPI_BattleUtilIconActor_C

Answered by `BattleUtilIconActor`.

`/Game/Blueprints/Battle/FrameWork/Actors/BPI_BattleUtilIconActor.BPI_BattleUtilIconActor_C`, a kind of `Interface`.

```lua
BI_IsFinished() -> IsFinished: boolean
```

### BPI_CommonPostProcessBattle_C

Answered by `LV_CommonPostProcessBattle`.

`/Game/Blueprints/Battle/FrameWork/Actors/BPI_CommonPostProcessBattle.BPI_CommonPostProcessBattle_C`, a kind of `Interface`.

```lua
BI_BattleAreaSwitch(isOn: boolean) -> retValue: boolean
```

### BPI_ExternalBattle_C

Answered by `ProjectGameInstance`.

`/Game/Blueprints/Battle/FrameWork/Actors/BPI_ExternalBattle.BPI_ExternalBattle_C`, a kind of `Interface`.

```lua
BI_SetBattleMain(battleMain: Actor)
BI_GetBattleMain() -> retValue: Actor
```

### BPI_PTBPInterface_C

Answered by `BattleMain`.

`/Game/Blueprints/Battle/FrameWork/Actors/BPI_PTBPInterface.BPI_PTBPInterface_C`, a kind of `Interface`.

```lua
BI_BeHome(partyIndex: integer) -> retValue: boolean
BI_BeHomeSideAll(side: E_BTL_SIDE) -> retValue: boolean
BI_UnitSetVisibility(partyIndex: integer, sw: boolean) -> retValue: boolean
BI_UnitSetVisibilitySideAll(side: E_BTL_SIDE, sw: boolean) -> retValue: boolean
BI_UnitSetVisibilityAll(sw: boolean) -> retValue: boolean
BI_UpdateEnemyInfo() -> retVlaue: boolean
BI_UpdateUnitState(partyIndex: integer, isCureBySkill: boolean, isLacerationDamage: boolean, updateLookAt: boolean, forcePlayMotion: boolean) -> retValue: boolean
BI_GetPartyUnit(partyIndex: integer) -> retValue: BPI_CharaBaseAccessor_C
BI_SetPartyUnit(partyIndex: integer, inUnit: BPI_CharaBaseAccessor_C, devilID: integer, type: E_BTL_CHAR_TYPE, isReader: boolean) -> retValue: boolean
BI_UnitSetDitherValue(partyIndex: integer, time: number, isFadeOut: boolean) -> retValue: boolean
BI_UnitSetDitherValueSideAll(time: number, isFadeOut: boolean, isPlayer: boolean) -> retValue: boolean
BI_GetUnitStateMotion(partyIndex: integer) -> retValue: E_CHARA_MOTION_ID
BI_UpdateUnitAveLocation() -> NoUse: boolean
```

### BattleAICommand_C

Holds what an enemy is about to do and everything it can ask before it decides. How to use it is in [what an enemy does](../rules/battle.md#what-an-enemy-does). It also has the functions of [`BattleAICommandBase`](../classes/BattleAICommandBase.md).

`/Game/Blueprints/Battle/FrameWork/Actors/BattleAICommand.BattleAICommand_C`, a kind of `BattleAICommandBase`.

```lua
Act_Attack() -> success: boolean
Tar_Random()
Chk_MyHPPerc(perc: integer) -> boolean
GetActorIndex() -> retValue: integer
CalcRate(num: integer, max: integer) -> retValue: integer
CalcHPRate(partyIndex: integer) -> retValue: integer
Chk_PLHPPerc(perc: integer) -> boolean
Chk_PLHPPercOver(perc: integer) -> boolean
Chk_ENHPPerc(perc: integer) -> boolean
Chk_ENHPPercOver(perc: integer) -> boolean
Chk_ENHPPercID(DevilId: integer, Perc: integer) -> boolean
Chk_MyLvOver(level: integer) -> boolean
Chk_PLLvOver(level: integer) -> retValue: boolean
Chk_ENLvOver(level: integer) -> retValue: boolean
Chk_ENCnt(num: integer) -> retValue: boolean
Chk_MyBst(bst: E_BAD_STATUS) -> boolean
Chk_PLBst(bst: E_BAD_STATUS) -> retValue: boolean
Chk_ENBst(bst: E_BAD_STATUS) -> retValue: boolean
Chk_PLID(id: integer) -> retValue: boolean
Chk_ENID(id: integer) -> retValue: boolean
Act_Skill(skillID: integer) -> success: boolean
Chk_ENHojoPlusNum(inHojo: E_AI_SERCH_AID, inValue: integer) -> retValue: boolean
ChangeHojoType(inHojo: E_AI_SERCH_AID) -> retValue: E_BTL_CNT
Chk_PLHojoPlusNum(inHojo: E_AI_SERCH_AID, inValue: integer) -> retValue: boolean
Chk_ENHojoMinusNum(inHojo: E_AI_SERCH_AID, inValue: integer) -> retValue: boolean
Chk_PLHojoMinusNum(inHojo: E_AI_SERCH_AID, inValue: integer) -> retValue: boolean
Chk_PLAishouPlus(inAttr: E_ATTRIBUTE_TYPE) -> retValue: boolean
Chk_PLAishouFlat(inAttr: E_ATTRIBUTE_TYPE) -> retValue: boolean
Chk_PLAishouMinus(inAttr: E_ATTRIBUTE_TYPE) -> retValue: boolean
Chk_MyUsedAttr(inAttr: E_ATTRIBUTE_TYPE) -> retValue: boolean
IsUsedPrevSkillAttr(inPartyIndex: integer, inAttr: E_ATTRIBUTE_TYPE) -> retValue: boolean
IsUsedPrevSkillID(inPartyIndex: integer, inSkillID: integer) -> retValue: boolean
Chk_MyUsedSkillID(inSkillID: integer) -> retValue: boolean
Chk_MyCharged() -> retValue: boolean
Chk_MyKaishingan() -> retValue: boolean
Tar_AI()
Tar_HPMin()
Tar_HPMax()
Tar_ID(inID: integer)
Tar_NotID(inID: integer)
Tar_Self()
Tar_AishouPlus(inAishou: E_ATTRIBUTE_TYPE)
Tar_AishouNotPlus(inAishou: E_ATTRIBUTE_TYPE)
Tar_AishouFlat(inAishou: E_ATTRIBUTE_TYPE)
Tar_AishouNotFlat(inAishou: E_ATTRIBUTE_TYPE)
Tar_AishouMinus(inAishou: E_ATTRIBUTE_TYPE)
Tar_AishouNotMinus(inAishou: E_ATTRIBUTE_TYPE)
GetMyHP() -> retValue: integer
TempFlagOn(inValue: integer)
TempFlagOff(inValue: integer)
TempFlagChk(inValue: integer) -> ret_Value: boolean
TempFlagClear()
Chk_ENBstOver(bst: E_BAD_STATUS, num: integer) -> retValue: boolean
Chk_PLBstOver(bst: E_BAD_STATUS, num: integer) -> retValue: boolean
Tar_Bst(bst: E_BAD_STATUS)
Tar_NotBst(bst: E_BAD_STATUS)
Tar_SelfSideOther()
Tar_HPPerc(perc: integer)
GetMySkillID(n: integer) -> retValue: integer
GetMySkillIDAttr(n: integer) -> retValue: E_ATTRIBUTE_TYPE
Opt_NextCritical()
Opt_NextMiss()
Chk_PLNotBst(bst: E_BAD_STATUS) -> retValue: boolean
Chk_PLCritical() -> retValue: boolean
Chk_ENIDHojoMinus(id: integer, n: E_EFFICACY_BD, n2: integer) -> retValue: boolean
GetEfficacyToBtlCnt(n: E_EFFICACY_BD) -> retValue: E_BTL_CNT
GetENDevilID_AIAtkType(type: E_AI_ATK_TYPE) -> devilID: integer
Tar_SetTargetHojoMIN(efficacy: E_EFFICACY_BD)
Act_Summon(devilID_0: integer, devilID_1: integer, devilID_2: integer, devilID_3: integer, SkillID: integer) -> success: boolean
Tar_Summon()
Chk_ENIDHojoPlus(DevilId: integer, n: E_EFFICACY_BD, n2: integer) -> retValue: boolean
Chk_PLBstOver2(n: E_BAD_STATUS, num: integer) -> retValue: boolean
Chk_ENBstOver2(n: E_BAD_STATUS) -> retValue: boolean
Chk_PLAllHP(n: integer) -> retValue: boolean
Chk_ENAllHP(n: integer) -> retValue: boolean
Chk_MyConsentrate() -> retValue: boolean
Chk PLUsed Skill ID(inSkillID: integer, turnCnt: integer) -> retValue: boolean
Chk_ENUsedSkillID(inSkillID: integer, turnCnt: integer) -> retValue: boolean
Tar_SetTargetHojoMAX(efficacy: E_EFFICACY_BD)
Tar_NotBst2(efficacy: E_BAD_STATUS, num: integer)
SetTempValue(inValue: integer, index: integer)
GetTempValue(index: integer) -> retValue: integer
ClearTempValue(index: integer)
ClearTempValueAll()
Chk_PLCnt(num: integer) -> retValue: boolean
GetMySkillTargetArea(skillIndex: integer) -> E_SKILL_TARGET
GetSkillHaveBst(skillID: integer) -> retValue: E_BAD_STATUS
GetPTUtilInterface() -> retValue: BPI_PTUtilInterface
GetPTMemInterface() -> retValue: BPI_PTMemDataInterface
GetMainInterface() -> AsBPI Main Interface: BPI_MainInterface
GetGlobalActNum() -> integer
GetMyActNum() -> integer
GetMyActPassNum() -> integer
GetBlockTargetNum() -> integer
GetMyBstNum(bst: E_BAD_STATUS) -> num: integer
GetBIMainWork() -> ret: BPI_BattleMain_C
GetBIPartySystem() -> Ret: BPI_BattleParty_C
SetActionSelectList(List: list of integer) -> List: list of integer
GetBPIActorAction() -> Action: BPI_BattleCharAction_C
GetActionSelectList() -> List: list of integer
ChkActNum(Value: integer) -> Ret: boolean
ChkENTargetAll(TurnNum: integer) -> Ret: boolean
ChkMyUpLifting() -> retValue: boolean
ChkENUpLiftingStage(Gauge: integer) -> retValue: boolean
Tar_AishouReflection(attr: E_ATTRIBUTE_TYPE)
Tar_AishouAbsorption(attr: E_ATTRIBUTE_TYPE)
Tar_AishouBlock(attr: E_ATTRIBUTE_TYPE)
Tar_AishouNotReflection(attr: E_ATTRIBUTE_TYPE)
Tar_AishouNotAbsorption(attr: E_ATTRIBUTE_TYPE)
Tar_AishouNotBlock(attr: E_ATTRIBUTE_TYPE)
Tar_Guard()
Tar_NotGuard()
Tar_TarTetra()
Tar_TarNotTetra()
Tar_TarMakra()
Tar_TarNotMakra()
Act_Summon_Tsukuyomi(devilID_0: integer, devilID_1: integer, devilID_2: integer, devilID_3: integer, SkillID: integer) -> success: boolean
Tar_TarAutoBattle()
GetMySkillIDByType(SkillType: E_SKILL_TYPE) -> SkillID: integer
GetHojoSkillValidTarget(SkillID: integer) -> Num: integer
GetMyHPHealSkillID() -> SkillID: integer
GetUpliftProbability() -> Propability: integer
IsUsedPrevSkillIDTurn(inPartyIndex: integer, inSkillID: integer, inTurn: integer) -> IsUsed: boolean
IsUsedPrevSkillIDAct(inPartyIndex: integer, inSkillID: integer, inTurn: integer) -> retValue: boolean
ChkEventEncount() -> retValue: boolean
Get_MyAidCounter(AidCounter: E_BTL_CNT) -> retValue: integer
Chk_ENIDUsedSkillIDTurn(devilId: integer, skillId: integer, turn: integer) -> retValue: boolean
GetSelUseSkill(AISkillData: list of BtlAISkillData) -> AISkillData: list of BtlAISkillData, SkillId: integer
Get_HojoMinusTotal(inSide: E_BTL_SIDE, inHojo: E_AI_SERCH_AID, inValue: integer) -> retValue: integer
Get_HojoPlusTotal(inSide: E_BTL_SIDE, inHojo: E_AI_SERCH_AID, inValue: integer) -> retValue: integer
Tar_Smart()
GetENIDCounter(AidCounter: E_BTL_CNT, DevilId: integer) -> retValue: integer
GetRandomIntegerInArray(AISkillData: list of BtlAISkillData) -> AISkillData: list of BtlAISkillData, ret: integer
GetPLBstCnt() -> retValue: integer
GetBstCnt_PartyIndex(PartyIndex: integer) -> Cnt: integer
Tar_ENAnalyze()
ChkDisabledAishou_ENAnalyze() -> CharaIdArray: list of integer, CheckRetArray: list of boolean
Act_Summon_EmptyPos(devilID_0: integer, devilID_1: integer, devilID_2: integer, devilID_3: integer, SkillID: integer, IsExclusionLeader: boolean) -> success: boolean
Tar_Weak()
GetMyMagatsuhiSkillIDArray() -> retValue: list of integer
Tar_ValidSkill()
Tar_Chohatsu()
ChkDisabledAishou_ENAnalyze2() -> CharaIdArray: list of integer, CheckRetArray: list of boolean
```

### BattleActionTask_C

One thing in a scene that takes time: a figure's motion, an effect, a number, a text. Tasks can wait for each other. It also has the functions of [`BattleActorBase`](../classes/BattleActorBase.md).

`/Game/Blueprints/Battle/FrameWork/Actors/BattleActionTask.BattleActionTask_C`, a kind of `BattleActorBase`.

```lua
LoadDevil(devilID: integer, inType: E_BTL_CHAR_TYPE, transform: Transform)
LoadCamShakeByName(RowName: string, Scale: number)
LoadCamShake(index: integer, scale: number)
SkillEffectFunc()
CallFrameEvent()
IsFinished() -> retValue: boolean
AddWaitTask(inValue: integer)
CheckWait() -> retValue: boolean
GetPecID() -> retValue: integer
IsExistWaitPecID(inPecID: integer) -> retValue: boolean
SetAddWaitTaskArray(inValue: list of integer) -> inValue: list of integer
BadStatFunc()
DamageMotFunc()
NumEffectFunc()
AddHPMPFunc()
GetParentName() -> retParentName: string
CamMoveFixFunc()
DeltaCounter(inDelta: number)
DeltaWaitFunc()
DeadFadeFunc()
InfoSetSkillFunc()
DirToTargetFunc()
CamMoveSplineEffectFunc()
RailCamEffectFunc()
GetTaskType() -> retValue: E_BTL_TASK_COM
CamSetTargetUnit()
UnitMoveSide()
CamFovyFunc()
SetUnitMotionFunc()
CamRailSkillFunc()
PlayEffectFunc()
PlayCamShakeFunc()
RadialBlurFunc()
UnitBackStepFunc()
UnitAttackFunc()
MessageFunc()
PartyPanelFunc()
TalkPartyInFunc()
ApplyUnitStateFunc()
InfoMessFunc()
SummonFunc()
GetBIMainWork() -> retValue: BPI_BattleMain_C
GetBIPartySystem() -> retValue: BPI_BattleParty_C
GetBIParticleManager() -> retValue: BPI_BattleParticleManager_C
LoadUnitModelFunc()
SummonAfterFunc()
PlayerRecomeFunc()
UnitActionFunc()
GetBIPostProcessCtrl() -> retValue: BPI_BattlePostProcessCtrl_C
SwichCommandFunc()
BlankExistFunc()
PlaySEFunc()
GetBISound() -> retValue: BPI_BattleSoundManager_C
PlayAnimationCameraFunc()
CallSummonFunc()
CallSkillEventFunc()
UnitMoveFunc()
DisplayFadeFunc()
GetBITaskFactory() -> retValue: BPI_BattleTaskFactory_C
AddDecal()
AddHitLight()
AddSkillLight()
ExtActMessFunc()
AddDecalToEffect()
UnitShakeFunc()
UtilIconFunc()
PlaySEUnitAttachFunc()
GetBPI_PTMemInterface() -> AsBPI PTMem Data Interface: BPI_PTMemDataInterface
AddMagGaugeFunc()
AddReichiPoint()
GetBPI_PTUnitInterface() -> retValue: BPI_PTBPInterface_C
AddPlayAbsorptionEffect()
GetBPI_PTUtilInterface() -> retValue: BPI_PTUtilInterface
FindUnit(partyIndex: integer) -> Unit: CharaBase_C
BeginHitStop()
AddCameraDOF()
Update(inDelta: number)
AddPressIcon()
AddUplifting()
AddReserveDestroyActor(Actor: Actor)
FirstSetting()
BeHome()
UnitVisibility()
AddSetActorTransform()
AddSummonTsukuyomi()
AddDrawPlayerUpliftingGauge()
AddInfoMessByLabel()
GetBPI_MainInterface() -> NewParam: BPI_MainInterface
ResetAbsorptionEffectMaterial()
CallCameraCurrentForce()
StopAllSE()
SetFinish()
AddIgnoreSkillSkip()
StopAllParticle()
OpenTutorialWindow()
GetPlayRate() -> PlayRate: number
UnitScaleResetFunc()
CtrlPostProcess()
GetSendData() -> Command: E_BTL_TASK_COM, PecID: integer, SendData: BtlTaskData, Valid: boolean
ReceiveData(Command: E_BTL_TASK_COM, PecID: integer, ReceivedData: BtlTaskData, ReceivedData2: BtlTaskData) -> Command: E_BTL_TASK_COM, PecID: integer, ReceivedData: BtlTaskData, ReceivedData2: BtlTaskData
RetrieveReceivedData(Command: E_BTL_TASK_COM) -> ReceivedData: BtlTaskData, RecievedData2: BtlTaskData
TaskFinalize()
CheckAction() -> boolean
CheckCancel() -> boolean
WriteTaskInfo(Step: integer)
GetOverrunSec() -> OeverrunSec: number
CalcRemainWaitSec() -> RemainSec: number
ResetCharaParticle()
UnlockAchievement()
CtrlCharaMaterial()
```

### BattleActionTaskFactory_C

Makes those tasks. Every step of a skill's scene is ordered here. It also has the functions of [`BattleActionTaskFactoryBase`](../classes/BattleActionTaskFactoryBase.md).

`/Game/Blueprints/Battle/FrameWork/Actors/BattleActionTaskFactory.BattleActionTaskFactory_C`, a kind of `BattleActionTaskFactoryBase`.

```lua
DestroyMusmahData()
LoadMusmahData()
Evt_ClearArray()
CheckTask()
GetParentNameTaskCnt(parentName: string) -> retCnt: integer
SpawnActionTaskActor(inDesc: BtlTaskDesc, taskWaitList: list of integer, parentName: string, data: Object, ClassData: class of Object, TaskDuration: number) -> taskWaitList: list of integer, retValue: BattleActionTask_C
MakeCureTask(waitTaskList: list of integer, parentName: string, srcPartyIndex: integer, dstPartyIndex: integer, type: E_BTL_CURE, hpCure: integer, mpCure: integer, bstCure: integer) -> waitTaskList: list of integer
GetMainWork() -> retValue: BattleMain_C
GetPartySystem() -> retValue: BattlePartySystem_C
AddNumEffectTask(waitTaskList: list of integer, parentName: string, partyIndex: integer, HPNum: integer, MPNum: integer, type: E_BTL_NUMEFF, hitType: E_BTL_UTIL_ICON_TYPE, criticalLevel: integer, randArea: number, PlayRate: number, isResist: boolean, PositionOffset: Vector, IsDead: boolean, Kuishibari: E_KUISHIBARI_LEVEL, IsSkipping: boolean, CheckTargetInCamera: boolean) -> waitTaskList: list of integer, retPecID: integer
AddSkillEffectTask(waitTaskList: list of integer, parentName: string, srcPartyIndex: integer, dstPartyIndex: integer, skillID: integer) -> waitTaskList: list of integer, retPecID: integer
MakeBadCureTask(waitTaskList: list of integer, parentName: string, partyIndex: integer, cureBst: integer, noCureEffect: boolean, isLecerationDam: boolean, IsOnlyShowTarget: boolean) -> waitTaskList: list of integer, retValue: list of integer
AddDamageTask(waitTaskList: list of integer, parentName: string, partyIndex: integer, weak: integer, range: number, isCam: boolean) -> waitTaskList: list of integer, retPecID: integer
AddHpMpTask(waitTaskList: list of integer, parentName: string, partyIndex: integer, num: integer, isHP: boolean) -> waitTaskList: list of integer, retPecID: integer
AddTemplate(waitTaskList: list of integer, parentName: string) -> waitTaskList: list of integer, retPecID: integer
AddMojiEffectTask(waitTaskList: list of integer, parentName: string) -> waitTaskList: list of integer, retPecID: integer
AddCamMoveFixTask(waitTaskList: list of integer, parentName: string, partyIndex: integer, type: integer, deltaTime: number) -> waitTaskList: list of integer, retPecID: integer
AddDeltaWaitTask(waitTaskList: list of integer, parentName: string, deltaTime: number) -> waitTaskList: list of integer, retPecID: integer
AddDeadFadeTask(waitTaskList: list of integer, parentName: string, partyIndex: integer, deltaTime: number, deadType: E_BTL_DEAD_EFFECT, Immediately: boolean) -> waitTaskList: list of integer, retPecID: integer
AddUnitStayDirToTargetTask(waitTaskList: list of integer, parentName: string, srcPartyIndex: integer, dstPartyIndex: integer, speed: number, UseVector: boolean, LoopPoint: Vector) -> waitTaskList: list of integer, retPecID: integer
AddCamRailTask(waitTaskList: list of integer, parentName: string, partyIndex: integer, type: E_BTL_CAM_TYPE, interpWait: boolean, manualName: string, stopWait: boolean, deltaWait: number) -> waitTaskList: list of integer, retPecID: integer
AddHelpMesTask(waitTaskList: list of integer, parentName: string, inID1: integer, inID2: integer, isErase: boolean) -> waitTaskList: list of integer, retPecID: integer
MakeDamageTask(waitTaskList: list of integer, parentName: string, srcPartyIndex: integer, dstPartyIndex: integer, type: E_BTL_DAMAGE_HIT_TYPE, hpDamage: integer, mpDamage: integer, bst: integer, dead: boolean, deadType: integer, HP1: boolean, playRate: number) -> waitTaskList: list of integer, retValue: boolean, TaskList: list of integer
MakeBadDamageTask(waitTaskList: list of integer, parentName: string, partyIndex: integer, inBst: E_BAD_STATUS, HPdamage: integer, MPDamage: integer) -> waitTaskList: list of integer, retPecID: list of integer, lo_ReqDead: boolean
MakeTurnPrevCureTask(waitTaskList: list of integer, parentName: string, srcPartyIndex: integer, dstPartyIndex: integer) -> waitTaskList: list of integer, retWaitList: list of integer
MakeAidTask(waitTaskList: list of integer, parentName: string, partyIndex: integer) -> waitTaskList: list of integer, retList: list of integer
AddAidTask(waitTaskList: list of integer, parentName: string, skillID: integer) -> waitTaskList: list of integer, retPecID: integer
MakeDeadTask(waitTaskList: list of integer, parentName: string, partyIndex: integer, deltaTime: number, deadType: E_BTL_DEAD_EFFECT, Immediately: boolean, IgnoreEnemyKilled: boolean) -> waitTaskList: list of integer, retValue: integer
PrintTaskType()
AddCamSetTargetUnit(waitTaskList: list of integer, parentName: string, partyIndex: integer, interpSpeedRatio: number, interpWait: boolean, socketName: string, revise: Vector) -> waitTaskList: list of integer, retPecID: integer
AddCamFovyTask(waitTaskList: list of integer, parentName: string, toFovy: number, interpSpeedRatio: number, interpWait: boolean) -> waitTaskList: list of integer, retPecID: integer
GetTaskForPecID(pecID: integer) -> retValue: BattleActionTask_C
AddSetUnitMotion(waitTaskList: list of integer, parentName: string, motionID: E_CHARA_MOTION_ID, partyIndex: integer, waitMotionFinish: boolean, StartPosition: number, IsPlayOneMotion: boolean) -> waitTaskList: list of integer, retPecID: integer
GetBadDeadType(bst: E_BAD_STATUS) -> retValue: E_BTL_DEAD_EFFECT
AddCamRailSkillTask(waitTaskList: list of integer, parentName: string, ActorIndex: integer, TargetIndex: integer, type: E_BTL_SKILL_CAM_TYPE, name: string, isHokan: boolean, IsConsiderActor: boolean, IsOverrideHokanSpeed: boolean, IsHokanSpeedMax: boolean, DoNotResetUnitAveLocation: boolean) -> waitTaskList: list of integer, retPecID: integer
AddPlayEffectTask(waitTaskList: list of integer, parentName: string, TargetIndex: integer, socketName: string, particleData: ParticleSystem, transform: Transform, lifeTime: number, transPrio: integer) -> waitTaskList: list of integer, retPecID: integer
AddPlayCamShake(waitTaskList: list of integer, parentName: string, playID: integer, RowName: string, ShakeClass: class of MatineeCameraShake, scale: number) -> waitTaskList: list of integer, retPecID: integer
AddRadialBlurTask(waitTaskList: list of integer, parentName: string, targetIndex: integer, socketName: string, value: number, sw: boolean, danage: number, StartAmount: number, EndAmount: number, StartKeepSec: number, LerpSec: number, Origin: Vector, Offset: Vector, UseOrigin: boolean) -> waitTaskList: list of integer, retPecID: integer
AddUnitBackStepTask(waitTaskList: list of integer, parentName: string, targetIndex: integer, waitEnd: boolean, direction: E_AVOID_DIRECTION) -> waitTaskList: list of integer, retPecID: integer
AddUnitAttackMoveTask(waitTaskList: list of integer, parentName: string, srcIndex: integer, dstIndex: integer, waitEnd: boolean, speed: number, revDeg: number, isLocationMove: boolean, moveLocation: Vector, lookLocation: Vector, AttackMotion: E_CHARA_MOTION_ID) -> waitTaskList: list of integer, retPecID: integer
AddMessageTask(waitTaskList: list of integer, parentName: string, messageID: integer, program_no: integer, addString: string, sw: boolean, PlayRate: number, ElementNumber: integer, ShowPosition: integer, IsSkillOrItemName: boolean, SkillID: integer, SkillAptitude: integer, ItemID: integer) -> waitTaskList: list of integer, retPecID: integer
AddPartyPanelCtrlTask(waitTaskList: list of integer, parentName: string, partyIndex: integer, value: integer, ctrl: E_BTL_PANEL_CTRL, sw: boolean) -> waitTaskList: list of integer, retPecID: integer
AddBadStatusTask(waitTaskList: list of integer, parentName: string, partyIndex: integer, bst: integer, sw: boolean) -> waitTaskList: list of integer, retPecID: integer
MakeTalkPartyInTask(waitTaskList: list of integer, parentName: string, partyIndex: integer) -> waitTaskList: list of integer, retValue: integer
AddTalkPartyInTask(waitTaskList: list of integer, parentName: string, partyIndex: integer) -> waitTaskList: list of integer, retPecID: integer
AddApplyUnitStateTask(waitTaskList: list of integer, parentName: string, partyIndex: integer, noCureEffect: boolean, isLecerationDam: boolean, updateLookAt: boolean) -> waitTaskList: list of integer, retPecID: integer
AddInfoMessTask(waitTaskList: list of integer, parentName: string, srcPartyIndex: integer, dstPartyIndex: integer, skillID: integer, timing: E_SKILL_INFO_MESS_TIMING, bst: E_BAD_STATUS, isMaster: boolean, messageID: integer, PlayRate: number, OverrideDurationSec: number) -> waitTaskList: list of integer, retPecID: integer
MakeHeroSummonTask(waitTaskList: list of integer, parentName: string, partyIndex: integer) -> waitTaskList: list of integer, retValue: list of integer
AddRecomeTask(waitTaskList: list of integer, parentName: string, partyIndex: integer) -> waitTaskList: list of integer, retPecID: integer
MakeActEndByBstTask(waitTaskList: list of integer, parentName: string, partyIndex: integer, inBst: E_BAD_STATUS, skillID: integer, extraAction: E_BTL_EXTRA_ACTION, time: number) -> waitTaskList: list of integer, retPecID: list of integer
AddPlayEffectTask2(waitTaskList: list of integer, parentName: string, particleData: ParticleSystem, actorIndex: integer, targetIndex: integer, Lo Desc M Task Data: BtlTaskData, Lo Desc M Task Data 2: BtlTaskData, Lo Desc M Transform: Transform, ModSkeletalMesh: SkeletalMesh, ModAnim: AnimSequenceBase, ModAttachSocketName: name, IsPairTargetLocationOverride: boolean, PairTargetLocation: Vector, IsIgnoreSideScale: boolean) -> waitTaskList: list of integer, retPecID: integer
AddUnitModelLoadTask(waitTaskList: list of integer, parentName: string, loadID: integer, spawnTransform: Transform, PartyIndex: integer, RegisterAsAnEnemy: boolean) -> waitTaskList: list of integer, retPecID: integer
AddSummonTask(waitTaskList: list of integer, parentName: string, srcIndex: integer, dstIndex: integer, useForceTransform: boolean, forceTransform: Transform, returnEffectLocation: Vector, IsGodSkillSummon: boolean) -> waitTaskList: list of integer, retPecID: integer
AddSummonAfterTask(waitTaskList: list of integer, parentName: string) -> waitTaskList: list of integer, retPecID: integer
AddPlayerRecomeTask(waitTaskList: list of integer, parentName: string, targetIndex: integer) -> waitTaskList: list of integer, retPecID: integer
AddPlayerRecomeAfterTask(waitTaskList: list of integer, parentName: string) -> waitTaskList: list of integer, retPecID: integer
AddUnitActionTask(waitTaskList: list of integer, parentName: string, partyIndex: integer, action: E_CHARA_ACTION_TYPE, option: integer, FloatOption: number) -> waitTaskList: list of integer, retPecID: integer
IsExistTaskForPecID_Old(pecID: integer) -> retValue: boolean
AddSwitchCommandTask(waitTaskList: list of integer, parentName: string, partyIndex: integer, command: E_BTL_SWITCH_COMMAND, sw: boolean) -> waitTaskList: list of integer, retPecID: integer
AddBlankExistTask(waitTaskList: list of integer, parentName: string) -> waitTaskList: list of integer, retPecID: integer
DestroyTaskForPecID(pecID: integer) -> isSuccess: boolean
AddPlaySETask(waitTaskList: list of integer, parentName: string, SEName: string, data: SoundAtomCue, location: Vector, IsPlay2D: boolean, IgnorePlayRate: boolean) -> waitTaskList: list of integer, retPecID: integer
AddAnimationCameraTask(waitTaskList: list of integer, parentName: string, rate: number, space: ECameraAnimationSpace, cameraAnimation: CameraAnimationAsset, spawnTransform: Transform, blendInTime: number, blendOutTime: number, ShowActorIndex: integer, IsParty: boolean, ShowTargetIndex: integer, FocusTarget: integer, FocusActor: integer, SocketName: string, CameraAnimation2nd: CameraAnimationAsset, LerpAlpha: number, VisiblePartyIndexes: list of integer, InvisiblePartyIndexes: list of integer, CleanUp: boolean, IsUseTargetScale: boolean) -> waitTaskList: list of integer, VisiblePartyIndexes: list of integer, InvisiblePartyIndexes: list of integer, retPecID: integer
AddCallSummonTask(waitTaskList: list of integer, parentName: string, partyIndex: integer) -> waitTaskList: list of integer, retPecID: integer
Debug_IsDamage0(partyIndex: integer) -> retValue: boolean
AddCallSkillEventTask(waitTaskList: list of integer, parentName: string, SkillAction: Object, Step: integer, RemainSec: number) -> waitTaskList: list of integer, retPecID: integer
AddUnitMoveTask(waitTaskList: list of integer, parentName: string, partyIndex: integer, moveTargetPos: Vector, lookTargetPos: Vector, moveTime: number, LookSpeed: number, waitMoveFinish: boolean) -> waitTaskList: list of integer, retPecID: integer
AddDisplayFadeTask(waitTaskList: list of integer, parentName: string, IsFadeOut: boolean, IsWhite: boolean, DurationSec: number) -> waitTaskList: list of integer, retPecID: integer
SetOriginTransform(transform: Transform)
GetExistTaskNum() -> retValue: integer
SpawnActionTaskActor_Old(inDesc: BtlTaskDesc, taskWaitList: list of integer, parentName: string, data: Object) -> taskWaitList: list of integer, retValue: BattleActionTask_C
CheckTask_Old()
GetTaskForPecID_Old(pecID: integer) -> retValue: BattleActionTask_C
IsExistTaskForPecID(pecID: integer) -> retValue: boolean
DestroyTaskForPecID_Old(pecID: integer) -> isSuccess: boolean
ClearValidArray()
AddDecalTask(waitTaskList: list of integer, parentName: string, PartyIndex: integer, DecalMaterial: MaterialInstance, MaterialAnimSetting: list of MaterialAnimSetting_T, DecalSize: Vector, OffsetLocation: Vector, AttachPointName: name, OverrideLifeSec: number, LocationType: integer, Rotation: Rotator, IsPutOnWorld: boolean, WorldRelativeTransform: Transform, RotationRandMin: number, RotationRandMax: number, AbsolutelyNoRotation: boolean, CastOnlyStaticMesh: boolean, SkillActionBase: BPI_BattleSkillActionBase_C) -> waitTaskList: list of integer, MaterialAnimSetting: list of MaterialAnimSetting_T, retPecID: integer
AddHitLightTask(waitTaskList: list of integer, parentName: string, SkillInstance: Object, TargetIndex: integer) -> waitTaskList: list of integer, retPecID: integer
AddPlayCamShakeByName(waitTaskList: list of integer, parentName: string, RowName: string, scale: number) -> waitTaskList: list of integer, retPecID: integer
AddSkillLightTask(waitTaskList: list of integer, parentName: string, LightParam: BTL_ADD_SKILL_LIGHT_TASK_DATA) -> waitTaskList: list of integer, retPecID: integer
AddExtActMessTask(waitTaskList: list of integer, parentName: string, extraAction: E_BTL_EXTRA_ACTION, time: number, actorIndex: integer, targetIndex: integer) -> waitTaskList: list of integer, retPecID: integer
AddDecalToEffectTask(waitTaskList: list of integer, parentName: string, DecalMaterial: MaterialInstance, MaterialAnimSetting: list of MaterialAnimSetting_T, LoopTimes: integer, CycleSec: number, Rotation: Rotator, RotationRandMin: number, RotationRandMax: number, Size: Vector, EffectID: list of integer, AbsolutelyNoRotatioin: boolean, CastOnlyStaticMesh: boolean, SkillActionBase: BPI_BattleSkillActionBase_C) -> waitTaskList: list of integer, MaterialAnimSetting: list of MaterialAnimSetting_T, EffectID: list of integer, retPecID: integer
AddSetUnitShake(waitTaskList: list of integer, parentName: string, partyIndex: integer, magnitude: number, time: number, waitShakeFinish: boolean) -> waitTaskList: list of integer, retPecID: integer
AddUtilIconTask(waitTaskList: list of integer, parentName: string, partyIndex: integer, type: E_BTL_UTIL_ICON_TYPE, PlayRate: number, IsSkipping: boolean) -> waitTaskList: list of integer, retPecID: integer
AddPlaySEUnitAttachTask(waitTaskList: list of integer, parentName: string, SEName: string, data: SoundAtomCue, targetIndex: integer, socketName: string, IgnorePlayRate: boolean) -> waitTaskList: list of integer, retPecID: integer
GetMainInterface() -> AsBPI Main Interface: BPI_MainInterface
AddMagGaugeTask(waitTaskList: list of integer, parentName: string, addValue: integer) -> waitTaskList: list of integer, retPecID: integer
MakeAddMagGauge(waitTaskList: list of integer, parentName: string, addMagGauge: integer, targetIndex: integer) -> waitTaskList: list of integer, retPecID: list of integer
CommandCameraStack()
AddCamRailCommandTask(waitTaskList: list of integer, parentName: string, partyIndex: integer, type: E_BTL_CAM_TYPE, interpWait: boolean, stopWait: boolean, deltaWait: number) -> waitTaskList: list of integer, retPecID: integer
AddReichiPointTask(waitTaskList: list of integer, parentName: string, addValue: integer, PlayRate: number) -> waitTaskList: list of integer, retPecID: integer
AddPlayAbsorptionEffectTask(waitTaskList: list of integer, parentName: string, ActorIndex: integer, TargetIndex: integer, AbsorptionPointSocket: name, AbsorptionPointOffset: Vector, AbsorptionRadius: CurveVector, IsReverse: boolean) -> waitTaskList: list of integer, retPecID: integer
BeginHitStopTask(waitTaskList: list of integer, parentName: string, SkillAction: Actor) -> waitTaskList: list of integer, retPecID: integer
AddCameraDOFTask(WaitTaskList: list of integer, ParentName: string, FocalDistance: number, Scale: number, DurationSec: number) -> WaitTaskList: list of integer, RetPecID: integer
UpdateTask(DeltaSec: number)
GetTaskTypeTaskCnt(taskType: E_BTL_TASK_COM) -> retCnt: integer
AddPressIconTask(waitTaskList: list of integer, parentName: string, PlayRate: number, pressType: E_BTL_PRESS_TYPE, DoCalcAndApply: boolean) -> waitTaskList: list of integer, RetPecID: integer
AddUpliftingTask(waitTaskList: list of integer, parentName: string, partyIndex: integer, sw: boolean) -> waitTaskList: list of integer, RetPecID: integer
DestroyAllTask()
AddFirstSettingTask(waitTaskList: list of integer, parentName: string, SkillAction: Actor) -> waitTaskList: list of integer, RetPecID: integer
AddBeHomeSideAllTask(waitTaskList: list of integer, parentName: string, Side: E_BTL_SIDE) -> waitTaskList: list of integer, RetPecID: integer
AddUnitVisibilitySideAllTask(waitTaskList: list of integer, parentName: string, Side: E_BTL_SIDE, SW: boolean) -> waitTaskList: list of integer, RetPecID: integer
GetNumEffType(HP: integer, MP: integer) -> Type: E_BTL_NUMEFF
AddBeHomeTask(waitTaskList: list of integer, parentName: string, PartyIndex: integer) -> waitTaskList: list of integer, RetPecID: integer
AddUnitVisibilityTask(waitTaskList: list of integer, parentName: string, PartyIndex: integer, SW: boolean, ParticleInterlock: boolean, DeactivateParticle: boolean) -> waitTaskList: list of integer, RetPecID: integer
AddSetActorTransformTask(waitTaskList: list of integer, parentName: string, PartyIndex: integer, Transform: Transform) -> waitTaskList: list of integer, RetPecID: integer
AddSummonTsukuyomiTask(waitTaskList: list of integer, parentName: string) -> waitTaskList: list of integer, RetPecID: integer
AddDrawPlayerUpliftingGaugeTask(WaitTaskList: list of integer, ParentName: string, IsUplifting: boolean, SpendGaugeOnly: boolean) -> WaitTaskList: list of integer, RetPecID: integer
MakeUpliftingTask(WaitTaskList: list of integer, ParentName: string, Side: E_BTL_SIDE, Sw: boolean) -> WaitTaskList: list of integer, retPecID: list of integer
AddInfoMessByLabelTask(WaitTaskList: list of integer, ParentName: string, Label: string, partyIndex: integer, SelectSkillScriptMessage: boolean, playRate: number) -> WaitTaskList: list of integer, RetPecID: integer
MakeKuishibariInfoTask(WaitTask: list of integer, ParentName: string, TargetIndex: integer, Param1Index: integer, SkillID: integer, PlayRate: number, NoCallCamera: boolean) -> WaitTask: list of integer, RetPecIDs: list of integer, WaitIDs: list of integer
CallCameraCurrentForce(WaitTaskList: list of integer, ParentName: string, InterpSec: number) -> WaitTaskList: list of integer, RetPecID: integer
AddStopAllSE Task(WaitTaskList: list of integer, ParentName: string) -> WaitTaskList: list of integer, RetPecID: integer
DestroySkipRelationTask()
AddIgnoreSkillSkipTask(WaitTaskList: list of integer, ParentName: string, SkillAction: Object) -> WaitTaskList: list of integer, RetPecID: integer
AddStopAllParticle Task(WaitTaskList: list of integer, ParentName: string) -> WaitTaskList: list of integer, RetPecID: integer
OpenTutorialWindowTask(WaitTaskList: list of integer, ParentName: string, TutorialType: E_TUTORIAL_WINDOW_MESSAGE_TYPE, StartRemainSec: number) -> WaitTaskList: list of integer, RetPecID: integer
GetBattlePlayRate() -> PlayRate: number
AddUnitScaleResetTask(WaitTaskList: list of integer, ParentName: string, PartyIndex: integer) -> WaitTaskList: list of integer, Ret PecID: integer
AddCtrlPostProcessTask(WaitTaskList: list of integer, ParentName: string, PostMaterials: list of MaterialInstance, MaterialAnimSettings: list of MaterialAnimSetting_T) -> WaitTaskList: list of integer, PostMaterials: list of MaterialInstance, MaterialAnimSettings: list of MaterialAnimSetting_T, Ret PecID: integer
ExchangeTaskData(Command: E_BTL_TASK_COM, PecID: integer, SendData: BtlTaskData, OverrunSec: number) -> Command: E_BTL_TASK_COM, PecID: integer, SendData: BtlTaskData
MakePartyPanelShowTask(waitTaskList: list of integer, parentName: string, deltaTime: number) -> waitTaskList: list of integer, RetPecID: integer
MakeCloseUpCameraTask(WaitTaskList: list of integer, ParentName: string, PartyIndex: integer, CamType: E_BTL_CAM_TYPE, HaveToBeHome: boolean) -> WaitTaskList: list of integer, PecID: integer
FindPoolTaskListKey(WaitTaskList: list of integer) -> WaitTaskList: list of integer, Key: integer
AddPoolTaskList(WaitTaskList: list of integer, Task: BattleActionTask_C) -> WaitTaskList: list of integer, Task: BattleActionTask_C
RetrievePoolTaskList(WaitTaskList: list of integer) -> WaitTaskList: list of integer, TaskList: BattleTaskArray
UpdateProcessTaskList(DeltaSec: number, TaskList: list of BattleActionTask_C) -> TaskList: list of BattleActionTask_C, OverrunSec: number, ForceLoop: boolean
FindReadyPoolTaskList() -> IsValid: boolean, Key: integer, TaskList: BattleTaskArray
ErasePoolTaskList(Key: integer)
CalcOverrunSec(Key: integer) -> OverrunSec: number
DebugDrawRemainTasks()
IsTerminalTask(PecID: integer) -> IsTerminal: boolean
AddDebugTaskInfo(Info: string, TaskInfo: DebugBattleTaskInfo) -> TaskInfo: DebugBattleTaskInfo
OutputDebugTaskInfo(FilePath: string, FileName: string)
ResetDebugTaskInfo()
RetrieveMostShortWaitSec(TaskList: list of BattleActionTask_C) -> TaskList: list of BattleActionTask_C, WaitSec: number
AddResetCharaParticleTask(WaitTaskList: list of integer, ParentName: string, TargetIndex: integer) -> WaitTaskList: list of integer, Ret PecID: integer
RemoveTaskFromPool(Task: BattleActionTask_C) -> Task: BattleActionTask_C
AddUnlockAchievementTask(WaitTaskList: list of integer, ParentName: string, Achievement: EAchievementFlag) -> WaitTaskList: list of integer, Ret PecID: integer
UnlockAchievementBadDamageDead(srcPartyIndex: integer, dstPartyIndex: integer, isDead: boolean, waitTaskList: list of integer, parentName: string) -> waitTaskList: list of integer
BI_GetMainWork() -> retValue: BPI_BattleMain_C
AddCtrlCharaMaterialTask(WaitTaskList: list of integer, ParentName: string, TargetIndex: integer, MaterialAnimSettings: list of MaterialAnimSetting_T) -> WaitTaskList: list of integer, MaterialAnimSettings: list of MaterialAnimSetting_T, Ret PecID: integer
CheckStopAutoBattle(TargetIndex: integer, Damage: integer, IsDead: boolean) -> DoStop: boolean
```

### BattleAnimationCamera_C

A camera whose way was made as an animation.

`/Game/Blueprints/Battle/FrameWork/Actors/BattleAnimationCamera.BattleAnimationCamera_C`, a kind of `Actor`.

```lua
EvtEndPlay(OverrunSec: number)
EndPlayFunc()
IsFinished() -> retValue: boolean
ForceFinish()
SetPlayRate(PlayRate: number)
GetOverrunSec() -> OverrunSec: number
Update(Delta: number)
CameraTickEnable(Enable: boolean)
```

### BattleAsyncWork_C

Works out a skill's hits while the scene already begins. It also has the functions of [`BattleAsyncTaskWorkComponent`](../classes/BattleAsyncTaskWorkComponent.md).

`/Game/Blueprints/Battle/FrameWork/Actors/BattleAsyncWork.BattleAsyncWork_C`, a kind of `BattleAsyncTaskWorkComponent`.

```lua
GetSkillSettleCriticalResult() -> retValue: list of SkillCriticalValueOne
IsFinished() -> IsFinished: boolean
```

### BattleAutoBattleCtrl_C

Auto-battle: begins it, ends it, and presses the buttons.

`/Game/Blueprints/Battle/FrameWork/Actors/BattleAutoBattleCtrl.BattleAutoBattleCtrl_C`, a kind of `ActorComponent`.

```lua
IsAutoInputValid() -> retValue: boolean
UpdateAutoState()
Initialize()
StartSeq()
PauseSeq(pause: boolean)
GetMainInterface() -> AsBPI Main Interface: BPI_MainInterface
BeginAutoBattle()
EndAutoBattle()
```

### BattleCamActorFactory_C

Makes the cameras that travel: at the start, before a turn, at the commands, at the target, during a skill, at the result. It also has the functions of [`BattleCamActorFactoryBase`](../classes/BattleCamActorFactoryBase.md).

`/Game/Blueprints/Battle/FrameWork/Actors/BattleCamActorFactory.BattleCamActorFactory_C`, a kind of `BattleCamActorFactoryBase`.

```lua
SpawnRailActor(camType: E_BTL_CAM_TYPE, partyIndex: integer) -> retValue: BP_RailActor_C
Spawn_TurnPrevPlayer(isPreview: boolean) -> Output_Get: BP_RailActor_C
GetMainWork() -> AsBPI Battle Main: BPI_BattleMain_C
GetPartySystem() -> ret: BPI_BattleParty_C
Spawn_Start(isPrevBattle: boolean, DevIDOption: string) -> retValue: BP_RailActor_C
GetCurrentActor() -> retValue: BP_RailActor_C
DestroyCurrentActor()
Spawn_Command(partyIndex: integer, IsBackOnly: boolean, IsFrontOnly: boolean) -> retValue: BP_RailActor_C
Spawn_TurnPrevEnemy() -> retValue: BP_RailActor_C
SpawnRailActorSkill(TargetPartyIndex: integer, type: E_BTL_SKILL_CAM_TYPE, name: string, ActorPartyIndex: integer, IsConsiderActorLocation: boolean, IsOverrideHokanSpeed: boolean, IsHokanSpeedMax: boolean, DoNotResetUnitAveLocation: boolean) -> isSuccess: boolean
Spawn_Result() -> retValue: BP_RailActor_C
SpawnRailActorPrevBattle(camType: E_BTL_CAM_TYPE, originTransform: Transform, inUnitList: list of BPI_CharaBaseAccessor_C, inUnitTrans: list of Transform, DevIDOption: string) -> inUnitList: list of BPI_CharaBaseAccessor_C, inUnitTrans: list of Transform, retValue: BP_RailActor_C
Spawn_Target(PartyIndex: integer) -> retValue: BP_RailActor_C
InvestigateSideMaxSize(IsPlayerSide: boolean) -> SizeString: string
Spawn_Recam(PartyIndex: integer) -> retValue: BP_RailActor_C
CalcMaxSize(current size: integer, cam category: string) -> calced size: integer, Category: string, IsValid: boolean
Debug_IsUseDebugData(PathRoot: string) -> IsUse: boolean
Debug_GetCameraName(PathRoot: string) -> CameraName: string
ToCamera(partyIndex: integer, IsReversed: boolean, IsEnableCharaDitherCtrl: boolean)
CalcCameraTransform(RigRailOrigin: E_RIG_RAIL_ORIGIN_TYPE, PartyIndex: integer, OriginSocket: name, IsParty: boolean) -> ret: Transform
RetrieveSocketName(Target: E_SKILL_TARGET, Default: name) -> ret: name, isAllSelect: boolean
RetrieveGlobalSocketLocation(CamCategoryName: name, SocketName: name) -> GlobalLocation: Vector, IsValid: boolean
Spawn_BadStatus(PartyIndex: integer) -> retValue: BP_RailActor_C
Spawn_BadStatus_One(PartyIndex: integer) -> retValue: BP_RailActor_C
IsLookAtEnemyLine() -> IsLook: boolean
DecideCameraSide_BF() -> CameraSide: integer
DecideCameraSide_LR(InvalidChoice: list of E_CAMERA_SIDE_LR_TYPE) -> InvalidChoice: list of E_CAMERA_SIDE_LR_TYPE, CameraSide: integer, ChoseType: E_CAMERA_SIDE_LR_TYPE, IsForceDecide: boolean
SplitString(Source: string, Spliter: string) -> SplitedStrings: list of string
RetrieveSkillCameraName(CameraName: string, IgnoreCameraName: name) -> CameraNames: list of string
CamFactoryLog(LogString: string, IsErrorLog: boolean)
Spawn_FusionForm() -> retValue: BP_RailActor_C
IsSameCameraName(RailActor: BP_RailActor_C, RowName: string) -> RailActor: BP_RailActor_C, RowName: string, IsSame: boolean
CalcUpVecOnlyTransform(In: Transform) -> ForDaath: Transform
GetOriginUpVec() -> UpVec: Vector
GetOriginRightVec() -> UpVec: Vector
IsLookAtEnemyHeight() -> IsLook: boolean
IdentifyTransform() -> Transform
CalcTargetLocation(PartyIndex: integer, Rail: BP_RailActor_C, IsReversed: boolean) -> Rail: BP_RailActor_C, RetVal: Vector
CheckSplineSight(TargetPartyIndex: integer, TargetLocation: Vector, Position: Transform, OffsetTransform: Transform, SplinePoint: list of CustomSplinePoint, PlayInfo: RigRailPlayInfo, OverrideSocketName: name, TraceObject: list of EObjectTypeQuery, AdjustScale: number, SightRange: number) -> SplinePoint: list of CustomSplinePoint, PlayInfo: RigRailPlayInfo, TraceObject: list of EObjectTypeQuery, isClear: boolean
InitSightChecker()
FinalizeSightChecker()
MakeName_TurnPrev(IsPlayer: boolean, IsUnionForm: boolean, IsHugeBattle: boolean, DevID: string) -> CameraNames: list of string
MakeName_Start(IsHugeBattle: boolean, DevIDOption: string) -> CameraNames: list of string
RetrieveCameraName(CoreName: string, FB_Priority: integer, LR_Priority: integer, NoWildCard: boolean, Table: DataTable) -> CameraNames: list of string
MakeName_Command(CameraCategory: string, IsHugeBattle: boolean, IsBossBattle: boolean, IsBackOnly: boolean, IsFrontOnly: boolean, isN?: boolean, IsSelecting: boolean, IsInvAll: boolean) -> CameraNames: list of string
GetPartyUnit(partyIndex: integer) -> retValue: CharaBase_C
GetSideFirstIndex() -> retValue: integer
ConstGetPartyStart() -> retValue: integer
ConstGetEnemyStart() -> retValue: integer
ConstGetPartyLoopMax() -> retValue: integer
ConstGetEnemyLoopMax() -> retValue: integer
IsInField(partyIndex: integer) -> retValue: boolean
IsEnemy(index: integer) -> retValue: boolean
GetCurrentTargetType() -> TargetType: E_SKILL_TARGET
CalcLookAtGlobalPos(TargetType: E_SKILL_TARGET, SocketName: name) -> GlobalPos: Vector, IsValid: boolean
Spawn_Summon(PartyIndex: integer) -> retValue: BP_RailActor_C
Spawn_Summon_One(PartyIndex: integer) -> retValue: BP_RailActor_C
AdjustRelativePitch(A: Transform, B: Transform, A2: Vector, EnemyDistance: number) -> Transform, A: Transform, B: Transform
CalcLookAtLocalPos(TargetType: E_SKILL_TARGET, SocketName: name) -> IsValid: boolean, GlobalPos: Vector
GetOriginTransform() -> ret: Transform
GetPartyMaxRelativeScale(PartyIndex: integer) -> Ret: number
GetPartyMaxRelativeScale_New(PartyIndex: integer, IsHugeBattle: boolean) -> Ret: number
SetCamActorPlayRate(PlayRate: number)
Spawn_N_Command(partyIndex: integer, IsBackOnly: boolean, IsFrontOnly: boolean, InterpOverride: number) -> retValue: BP_RailActor_C
ToCamera_N()
PrepareAccessors()
GetMainInterface() -> AsBPI Main Interface: BPI_MainInterface
GetPartyFlagInterface() -> AsBPI PTFlag Interface: BPI_PTFlagInterface
GetPartyUtilInterface() -> AsBPI PTUtil Interface: BPI_PTUtilInterface
GetPartyUnitIniterface() -> AsBPI PTBPInterface: BPI_PTBPInterface_C
InvestigateSideMaxSizeFloat(IsPlayerSide: boolean) -> Scale: number
ConsiderSkillCameraRotation(TargetIndex: integer, ActorIndex: integer, OriginTrans: Transform, BattleCamType: E_BTL_SKILL_CAM_TYPE) -> Rotation: Rotator
GetSelectedTargetLocation(SocketName: name) -> Location: Vector, Valid: boolean
GetUnitSocketLocation(Target: CharaBase_C, Socket: name) -> Locat: Vector
EnableMotionBlur(Enable: boolean)
SetCommandCamInfo(CommandTargetParty: integer)
ResetCommandCamInfo()
CountAliveEnemies() -> num: integer
CalcSkillCameraTrans(ActorPartyIndex: integer, TargetPartyIndex: integer, RailOffsetOriginSocket: name, IsReverseCamera: boolean, ConsideredTrans: Transform, CameraName: string, CamType: E_BTL_SKILL_CAM_TYPE) -> Transform
IsRangeSkillCamera(CameraName: string) -> boolean
CalcSkillCameraScaleReduction(ConsideredTrans: Transform, Range: number) -> ReductionScale: number
RetrieveRigRailData(RowName: name) -> IsValid: boolean, RigRailData: RigRailData
CalcUnitSocketLocation(PartyIndex: integer, SocketName: name, IsForCommandCam: boolean, IsUseHomeTrans: boolean) -> Root: Vector, SocketLocation: Vector, Rotate: Rotator, Valid: boolean
GetCommandCamLocation(Target: CharaBase_C, Socket: name, PartyIndex: integer) -> Locat: Vector
CalcCommandYowRotation(TargetChara: CharaBase_C, InfoFovy: number, RailOffset: Transform, OriginSocket: name, isRecalcRotation: boolean, PartyIndex: integer, LookOffset: Vector) -> ImmidiateYaw: number, AfterYaw: number
CheckCreateCommandCam(CommandTargetParty: integer, Category: string) -> HaveToDo: boolean
CalcCommandPitchRotation(Enable: boolean, TargetChara: CharaBase_C, InfoFovy: number, RailOffset: Transform, OriginSocket: name, IsRecalcRotation: boolean, PartyIndex: integer, LookOffset: Vector) -> ImmidiatePitch: number, AfterPitch: number
GetCommandBoxTrans() -> Trans: Transform
IsOverrideCommandCamera() -> IsOverride: boolean
IsSelectingTarget() -> IsSelecting: boolean
GetUnitAveLocation(Side: E_BTL_SIDE, SocketName: name) -> Location: Vector
ResetUnitAveLocation()
CalcCameraStartVec(PartyIndex: integer, Rail: BP_RailActor_C, IsReversed: boolean) -> Vector, Rail: BP_RailActor_C
CalcCameraLastVec(PartyIndex: integer, Rail: BP_RailActor_C, IsReversed: boolean) -> Vector, Rail: BP_RailActor_C
CalcTargetRotation_SelfOne(InfoFovy: number, RailTrans: Transform, RailOffset: Transform, OriginSocket: name, isRecalcRotation: boolean, PartyIndex: integer, LookOffset: Vector) -> ImmidiateYaw: number, AfterYaw: number, Pitch: number
GetHeroIndex() -> Index: integer
FaceUpDitherSetting(IsFaceUpCam: boolean, partyIndex: integer)
CheckCurrentCameraName(Wildcard: string) -> IsInclude: boolean
GetRelativeCameraScale(partyIndex: integer, IsHugeBattle: boolean) -> RetVal: number
RegisterAnimCam(AnimCam: BattleAnimationCamera_C)
UnRegisterAnimCam()
Spawn_TiamatHead(PartyIndex: integer) -> retValue: BP_RailActor_C
```

### BattleCamera_C

The battle's camera.

`/Game/Blueprints/Battle/FrameWork/Actors/BattleCamera.BattleCamera_C`, a kind of `CameraActor`.

```lua
RemovePP_BattleMapDark()
DeactivatePP_BattleMapDark()
ActivatePP_BattleMapDark()
LoadPP_BattleMapDark()
SetHome(blendTime: number)
SetPartyFront(inUnit: BPI_CharaBaseAccessor_C, deltaTime: number)
SetSkillCam(partyIndex: BPI_CharaBaseAccessor_C, deltaTime: number)
SetSplineCam(splineActor: Object, eyeTarget: Vector, speed: number)
UpdateInterp(tick: number)
SetRailCam(splineActor: BP_RailActor_C, eyeTarget: Vector, isLoop: boolean, isReturn: boolean, isLockTarget: boolean, changeSpeedPoint: number, firstSpeed: number, secondSpeed: number, brendSpeed: number, IsPanCamera: boolean, Fovy: number, TargetActor: Actor)
SetCamShake(inShakeClass: class of MatineeCameraShake, sw: boolean, Scale: number)
IsInterp() -> retValue: boolean
SetTarget(target: Vector, blendSpeed: number)
SetFovy(fovy: number, blend: number)
UpdateFovyInterp(deltaTime: number)
RailIsArrived() -> retValue: boolean
SetMainCamera(BlendTime: number)
GetTempoBlendValue() -> retValue: number
IsNoMove() -> retValue: boolean
CurrentForce(BlendTime: number)
StartBlendOverride(blendTime: number)
EndBlendOverride()
StartFovyOverride(fovy: number)
EndFovyOverride()
GetMID_BattleMapDark() -> MID: MaterialInstanceDynamic
OnInterpFinished(CurrentBlendSpeed: number)
SetOverrideTarget(SocketName: name)
Set_MPA_BattleMapDark(MPA: MaterialParameterApplier)
ApplyBlendAndFovyOverride()
StopCamShake(Immediately: boolean)
UpdateCharaDither(DeltaTime: number)
EnableCharaDither(IgnoreActors: list of Actor) -> IgnoreActors: list of Actor
DisableCharaDither()
ResetCharaDIther()
ResetInterp()
SetEnableBattleTickMode(Enable: boolean)
```

### BattleCameraSeamless_C

The battle's camera, which moves on from the map's without a cut.

`/Game/Blueprints/Battle/FrameWork/Actors/BattleCameraSeamless.BattleCameraSeamless_C`, a kind of `BattleCamera_C`.

```lua
UpDateShakeOffset(Delta: number)
CheckDegreeOvered(Degree: Vector) -> Degree: Vector
InitDiff()
CalcCapriciousness(Delta: number)
DebugPrint()
CalcInatia(Delta: number)
SubRotator(A: Rotator, B: Rotator) -> Ret: Rotator
ResetOverrunDistanceRate()
ResetOverrunDegreeRate()
UpdateMoveShakeAmplifier()
CheckDegreeOvered_Float(Degree: number) -> Degree: number
VecCosDeg(Vec: Vector) -> Vec: Vector, CosDeg: Vector
VecSinDeg(Vec: Vector) -> Vec: Vector, CosDeg: Vector
InatiaCancel()
InitShakeDegree()
ShakePause()
ShakeResume()
ShakeStart()
ShakeStop()
IsShaking() -> Shaking: boolean
MasterVolumeUp(DeltaTime: number)
```

### BattleCharAction_C

Leads one fighter through their action: choosing, target, cost, the effect, counterattacks, the end. It also has the functions of [`BattleCharaActionBase`](../classes/BattleCharaActionBase.md).

`/Game/Blueprints/Battle/FrameWork/Actors/BattleCharAction.BattleCharAction_C`, a kind of `BattleCharaActionBase`.

```lua
LoadEnemyAI(inAIName: class of BtlAI_Base_C, isCounter: boolean, isPartner: boolean, actorIndex: integer)
Initialize()
CallSeqEvent()
SetActionSeq(inValue: E_BTL_ACT_SEQ)
CallSeqEventCore()
IsFinished() -> retValue: boolean
SetNoneFunc()
SeqNoneFunc()
ClearActionParam()
SetAuto()
SeqNone_ActTypeSet() -> retValue: boolean
SetCommFunc()
SeqCommFunc()
SetTarselFunc()
SeqTarselFunc()
SeqReadyFunc()
SetAIFunc()
SeqAIFunc()
SetCheck1Func()
SeqCheck1Func()
SetCheck2Func()
SeqCheck2Func()
GetCommand() -> retValue: BtlCommand
GetPartyIndex() -> retValue: integer
SetEndFunc()
SeqEndFunc()
GetPecID() -> retValue: integer
SetTalkFunc()
SeqTalkFunc()
SetTalkResultFunc()
SeqTalkResultFunc()
SetEscapeFunc()
SeqEscapeFunc()
SetChangeActorFunc()
SeqChangeActorFunc()
GetRefListHP(partyIndex: integer) -> retValue: integer
SetDeadTask(waitTaskList: list of integer, partyIndex: integer) -> waitTaskList: list of integer
SetCounterActor(srcIndex: integer, dstIndex: integer) -> retValue: boolean
IsCounterActor() -> retValue: boolean
SetCounterWaitFunc()
SeqCounterWaitFunc()
CreateActor()
SetSkillActionFunc()
SeqSkillActionFunc()
DokodemoPoa(inSide: E_BTL_SIDE)
CheckTickValid() -> retValue: boolean
SubActorTickPause(sw: boolean)
PauseSeq()
Debug_IsDamage0(dstParty: integer) -> retValue: boolean
Debug_Damage(dstParty: integer, inDamage: integer) -> retValue: integer
Debug_IsDamageMax() -> retValue: boolean
SetBadWaitFunc()
SeqBadWaitFunc()
IsConfuseActor() -> retValue: boolean
IsCharmActor() -> retValue: boolean
GetBstSkill() -> retValue: integer
SetExtraBadFunc()
SeqExtraBadFunc()
SetPartnerActor() -> retValue: boolean
SetPartnerWaitFunc()
SeqPartnerWaitFunc()
IsPartnerActor() -> retValue: boolean
SetPartnerTargetSelect()
GetDeadEffectType(srcIndex: integer, dstIndex: integer, hitType: E_BTL_DAMAGE_HIT_TYPE) -> retValue: E_BTL_DEAD_EFFECT
GetBIMainWork() -> retValue: BPI_BattleMain_C
SetStkselFunc()
SeqStkFunc()
Com_SkillSelAfter(skillID: integer, side: E_BTL_SIDE)
Com_ItemSelAfter(itemID: integer, side: E_BTL_SIDE)
SetSmnSelFunc()
SeqSmnSelFunc()
SkillMasterApplyAidEffect(attackData: BtlAttack, srcIndex: integer, dstIndex: integer)
SetSummonTask(targetIndex: integer)
ApplySummon()
ClearReflectCharaList()
SeqSkillFunc_New()
CalcActionDamage_Finish()
AutoCommProc() -> isAuto: boolean
SetPlayRate(PlayRate: number)
Com_TalkSelAfter()
CreateSettleCriticalListThread()
GetBPI_PartyMember() -> retValue: BPI_PTMemDataInterface
GetBPI_PartyFlag() -> retValue: BPI_PTFlagInterface
GetBPI_PartyBadStatus() -> retValue: BPI_PTBadStatusInterface
GetBPI_PartyUtil() -> retValue: BPI_PTUtilInterface
GetMainWork() -> AsBattle Main: BattleMain_C
GetBPI_PartyUnit() -> retValue: BPI_PTBPInterface_C
GetBPI_Calc() -> retValue: BPI_CalcInterface
GetBPI_Main() -> retValue: BPI_MainInterface
GetLeftIndex() -> index: integer
SeqCheck3Func()
FindUnit(partyIndex: integer) -> Unit: CharaBase_C
SetWaitFunc()
SeqWaitFunc()
SetSkillFuncNew()
ChangeBGM(BGM Type: BattleBGMType, FadeType: EFadeType) -> Valid: boolean
SkillSkipCtrl()
IsSkillSkippable() -> IsSkipable: boolean
RecoverFading()
Update(DelatSec: number) -> ContinueUpdate: boolean
SeqSkillActionFuncUpdateElectrification(WaitTaskList: list of integer) -> WaitTaskList: list of integer, Ret: list of integer
SeqSkillActionFuncUpdatePressIcon(WaitTaskList: list of integer) -> WaitTaskList: list of integer, Ret: list of integer
SeqSkillActionFuncUpliftingOff(WaitTaskList: list of integer) -> WaitTaskList: list of integer, Ret: list of integer
GetHeroIndex() -> Index: integer
IsPlayMotion(PartySys: BPI_BattleParty_C, partyIndex: integer, motion: E_CHARA_MOTION_ID) -> IsPlay: boolean
ShowActionName(WaitTaskID: integer, ActionType: E_BTL_COMM_TYPE, ShowPos: integer) -> TaskID: integer
HideActionName(WaitTaskID: list of integer) -> WaitTaskID: list of integer, TaskID: integer
SeqSkillActionFuncMPCure(WaitTaskList: list of integer) -> WaitTaskList: list of integer, Ret: list of integer
SeqSkillActionFuncAfter()
CheckCommandSkillIsSummon() -> Ret: boolean
CheckCommandItemIsTelescope() -> Ret: boolean
RetrieveTargetIndex() -> Index: list of integer
CalcSummonTarget(src: list of integer, dest: list of integer) -> src: list of integer, dest: list of integer, Target: integer, IsReturn: boolean, IsSummon: boolean
ReduceBGM(Rate: number)
ResumeBGM()
GetEnemyNum() -> num: integer
CalcSkillAptitude(SkillID: integer) -> Aptitude: integer
GetBIPartySystem() -> BPIPartySystem: BPI_BattleParty_C
SetDitherEnablePlayerSide(Enable: boolean)
HideActionName_forOutsider()
ShowActionName_forOutsider()
SeqSkillActionFuncUpdateApplyUnitState(WaitTaskList: list of integer) -> WaitTaskList: list of integer, Ret: list of integer
SeqSkillActionFuncUniqueSkillCure(isAllAction: boolean, IsDeadOnly: boolean)
IsDecideSkip() -> boolean
BeginSkillSpeedCtrl()
IsDecideSpeedCtrl() -> boolean
EndSkillSpeedCtrl()
SetAutoPassFunc()
SeqAutoPassFunc()
IsDecideButtonSpeedCtrl() -> IsCtrl: boolean
IsAlwaysSkillSkip() -> IsSkip: boolean
UpdateSpeedCtrlRemainSec()
BeginBattleSpeedCtrl()
EndBattleSpeedCtrl()
IsUnusualBGMBattle() -> boolean
CheckStopAutoBattle() -> DoStop: boolean
HasUniqueSkillExtraEffect(PartyIndex: integer, ExtraEffects: list of E_AUTO_SKILL_EXTRA_EFFECT) -> ExtraEffects: list of E_AUTO_SKILL_EXTRA_EFFECT, UniqueSkillID: integer, IsContains: boolean, Efficacy: boolean
UniqueSkill_AddMagatsuhiGauge()
CheckAction(InputType: E_INPUT_TYPE) -> boolean
Unique Skill Charge Dead(actorIndex: integer)
CheckUniqueSkillEfficacy(UniqueSkillID: integer, Timing: E_SKILL_INFO_MESS_TIMING, Target: list of integer) -> Target: list of integer, Efficacy: boolean, EffectiveTargets: list of integer
RetrieveUniqueSkillIDs(PartyIndexs: list of integer) -> PartyIndexs: list of integer, UniqueSkillIDs: list of integer
IsWhiteOutFinishBlow() -> boolean
```

### BattleCharActionFactory_C

Makes a `BattleCharAction` for the fighter whose turn it is.

`/Game/Blueprints/Battle/FrameWork/Actors/BattleCharActionFactory.BattleCharActionFactory_C`, a kind of `BattleActorComponentBase`.

```lua
GetMainWork() -> retValue: BattleMain_C
SpawnCharActionActor(inData: BtlActionStack)
GetPrevActionSeq() -> retValue: E_BTL_ACT_SEQ
GetNowAction() -> isSuccess: boolean, retValue: BattleCharAction_C
DestroyForPecID(inPecID: integer) -> retValue: boolean
AllActionIsFinished() -> retValue: boolean
CheckAction(DeltaSec: number) -> ContinueUpdate: boolean
GetActionForPartyIndex(partyIndex: integer) -> retValue: BattleCharAction_C
GetActionNum() -> retValue: integer
SetCharActionPlayRate(PlayRate: number)
```

### BattleCommand_C

The commands the player sees: the lists, their cursor, the help.

`/Game/Blueprints/Battle/FrameWork/Actors/BattleCommand.BattleCommand_C`, a kind of `ActorComponent`.

```lua
SpawnOptionCtrl()
OpenTutorialWindow(MessageType: list of E_TUTORIAL_WINDOW_MESSAGE_TYPE, CleanUp: boolean)
Start Auto Battle Button Help Effect()
CallStep(m_MainStep: E_BTL_UI_COMM_STEP, StartCursorIndex: integer, TopIndex: integer)
Evt_Initialize()
StartSeq(inParty: BtlParty, inMainWork: BPI_BattleMain_C, IsCounterActor: boolean, IsNoMoveCamera: boolean, NewParam: boolean, settleCriticalInfo: list of SkillCriticalValueOne) -> settleCriticalInfo: list of SkillCriticalValueOne
ChangeStep(step: E_BTL_UI_COMM_STEP, cursorIndex: integer, topIndex: integer)
CallEndStep(PrevStep: E_BTL_UI_COMM_STEP)
ChangeMenuVisibility(isView: boolean)
EndCommandMenu()
EndSkillMenu(closeList: boolean, IsCharaChange: boolean, isCancel: boolean)
SetVisibilitySkillList(isVisibility: ESlateVisibility, isCancel: boolean)
EndItemMenu()
SetVisibilityItemList(InVisibility: ESlateVisibility)
EndCondition()
CallEvent()
StartCommandMenu()
StartSkillMenu(cursorIndex: integer, topIndex: integer)
StartItemMenu(cursorIndex: integer, topIndex: integer)
GetItemData() -> ItemData: list of BtlUIItemData
StartCondition()
SeqCommandMenuFunc()
CallCommand(Selection: E_BTL_UI_COMMAND) -> IsCursor: boolean, IsOK: boolean
PlaySeCommand(isCursor: boolean, isOK: boolean, isCancel: boolean, IsTargetChange: boolean, IsTargetDecide: boolean, IsError: boolean, IsWindowOpen: boolean)
PlaySE(InName: name)
CallSummon()
ChangeActChara(inAdd: integer, isSkillMenu: boolean) -> retValue: boolean
CallUnionForm()
SeqSkillMenuFunc()
StartSkillMenu_Core(Lo_CursorIndex1: integer, Lo_TopIndex1: integer)
CheckIsHero(index: integer) -> ret: boolean
CheckSkillList(Array: list of integer) -> Array: list of integer, OutList: list of integer
SeqItemMenuFunc()
SeqEscapeMenuFunc()
SeqActEndMenuFunc()
SeqTalkMenuFunc()
SeqConditionFunc()
IsInitialized() -> retValue: boolean
UIRemoveFromParent()
IsFinished() -> retValue: boolean
GetResult() -> retValue: BtlCommand
GetSkillMenuCursor() -> partyIndex: integer, Top Index: integer
GetItemMenuCursor() -> partyIndex: integer, TopIndex: integer
EndSeq()
Pause(sw: boolean)
SetMainWork(mainWork: BPI_BattleMain_C)
StartItemMenu_Core(cursorIndex: integer, topIndex: integer)
CheckUsedSkillNahobino(SkillId: integer, CheckSkillId: list of integer, IsUsedList: list of boolean) -> CheckSkillId: list of integer, IsUsedList: list of boolean, IsUsed: boolean
CheckSkillList_UseData(SkillUseData: list of BtlUISkill_UseData_st) -> SkillUseData: list of BtlUISkill_UseData_st, Out: list of BtlUISkill_UseData_st
CallCommandCamera()
ChangeCursorFunc(isSkill: boolean, IsTargetStart: boolean, isCallCamera: boolean)
SetAllUIVisibility(sw: boolean)
SeqTargetSelectFunc()
StartTargetSelect()
EndTargetSelect(IsDoEscape: boolean)
BI_GetTargetSelect() -> BPI: BPI_BattleTargetSelect_C
GetBPIPTUtilInterface() -> Ret: BPI_PTUtilInterface
GetPTMemDataInterface() -> Ret: BPI_PTMemDataInterface
GetBPIMainInterface() -> AsBPI Main Interface: BPI_MainInterface, bSuccess: boolean
CallPartyCamera(IsSelf: boolean)
BI_GetBattleMain() -> BattleMain: BPI_BattleMain_C, bSuccess: boolean
ShowPlayerParty(HideEnemy: boolean, IsShowOnlyMyself: boolean)
HidePlayerParty()
ShowPartyCheck()
CommonHelpWindowFinalize()
CommonHelpWindowInitialize()
BI_GetBattleUIManager() -> Ret: BPI_BattleUIManager_C
CommandFinished()
GetHeroIndex() -> index: integer
SetMP Forecast(value: integer)
SetSkillHelpText(SkillID: integer)
OpenCommonHelpWindow()
CloseCommonHelpWindow()
SetItemHelpText(ItemID: integer)
StartActEndMenu(NoAutoBattleButtonHelp: boolean)
EndActEndMenu()
ShowActionName(OverrideCommType: E_BTL_COMM_TYPE, HaveToGoActingPosition: boolean)
HideActionName()
IsResultCommandRecome() -> boolean
SetCommandHelpText(Command: E_BTL_UI_COMMAND)
IsHaveToHideActionName() -> HaveToDo: boolean
StackStep(Step: E_BTL_UI_COMM_STEP)
PopStep() -> PopedStep: E_BTL_UI_COMM_STEP
ClearStep()
TopStep() -> TopStep: E_BTL_UI_COMM_STEP
CallStartStep(Step: E_BTL_UI_COMM_STEP, Index: integer, Top: integer)
ReverseStep(cursorIndex: integer, topIndex: integer)
PrevStep() -> PrevStep: E_BTL_UI_COMM_STEP
SeqAutoBattleCheckFunc()
StartAutoBattleCheck()
StartOptionMenu()
EndOptionMenu()
SeqOptionMenuFunc()
CalcItemArea() -> E_SKILL_TARGET
CalcItemDefenseAishou() -> E_ATTRIBUTE_TYPE
IsSkillTargetSelect() -> IsSkill: boolean
IsSelectableTarget() -> Selectable: boolean
IsSummonSkill() -> IsSummon: boolean
UpdateEnemyInfoAishouNotice(IsSkill: boolean, Sw: boolean)
BI_GetPartySystem() -> PartySystem: BPI_BattleParty_C
GetBPICalc() -> AsBPI Calc Interface: BPI_CalcInterface
CalcItemDefenseAishouArray() -> list of E_ATTRIBUTE_TYPE
IsAllMenuDisappeared() -> IsDisappeared: boolean
GetActorIndex() -> m_PartyIndex: integer
HideEnemyInfoAishouNotice(ForEnemy: boolean, ForFriend: boolean, Immediately: boolean)
HideEnemyInfo()
CheckPenetrationEfficacy(IsSkill: boolean) -> IsPenetration: boolean
SetItemAishouNotice(ItemID: integer)
SetSkillAishouNotice(SkillID: integer)
CloseButtonHelp()
MakeSkillName(id: integer) -> string
CalcSkillAptitude(skillID: integer) -> Aptitude: integer
IsPassSelectable() -> boolean
IsInFirstBattleTutorial() -> IsTutorial: boolean
CheckFirstBattleTutorial() -> IsTutorial: boolean
IsKeyInputOK() -> OK: boolean
HaveToDoTutorial(tutorial: E_BTL_TUTORIAL) -> boolean
ReduceBGM(Rate: number)
ResumeBGM()
IsReturnFromSelfTargeting() -> boolean
IsHeroSleeped() -> Sleeped: boolean
EndEscapeMenu()
OnCommandListHovered(ShiftIndex: integer)
OnCommandListClicked(Command: E_BTL_UI_COMMAND)
OnCommandListUnHovered()
UpdateCtrl()
UpdateUI(Delta: number)
OnListMenuMoveCursor(MoveDirection: integer)
OnListMenuSelected()
CheckCancel() -> boolean
CheckAction(InputType: E_INPUT_TYPE, ForSkillAndItem: boolean) -> boolean
OpenIconHelpWindow()
UpdateIconHelpWindow() -> WindowClose: boolean
OpenAutoBattleActionTypeDialog(AllInOne: boolean)
OpenAutoBattleStartDialog()
SetWeakAutoBattle(Condition: boolean)
CalcItemCursorIndex(ItemID: integer) -> ItemCursorIndex: integer
RestoreCursorIndex(Command: E_BTL_UI_COMMAND)
SaveCursorIndex()
GetFirstTargetSelfSide() -> TargetIndex: integer
```

### BattleEffectManager_C

Loads a skill's scene and starts it, and keeps the effects of the ailments. The skill's scene is a name such as `sk_100` ([skills](../../ids/skills.md)).

`/Game/Blueprints/Battle/FrameWork/Actors/BattleEffectManager.BattleEffectManager_C`, a kind of `BattleActorComponentBase`.

```lua
Evt_LoadSkillAction(desc: SkillActionDesc, isCounterActor: boolean, IsSkillSkip: boolean, EffectPlayParam: list of BTL_EFFECT_PLAY_PARAM, LightPlayParam: list of BTL_LIGHT_PLAY_PARAM, IsUsedAnimCam: boolean, TrashActors: list of Actor, TrashComponent: list of ActorComponent)
Evt_LoadResidentBadStatusEffect()
GetResidentAssetByName(name: name) -> retValue: ParticleSystem
IsExistSkillAction(skillID: integer) -> retValue: boolean
GetSkillAction() -> retValue: BattleSkillActionBase_C
GetMainWork() -> retValue: BattleMain_C
DestroySkillAction()
GetResidentSkillActionEffectByName(name: name) -> retValue: SkillActionEffect
SetSkillActionPlayRate(PlayRate: number)
FindUnit(PartyIndex: integer) -> Unit: CharaBase_C
GetBstAsset(bst: E_BAD_STATUS, appear: E_CHARA_BAD_STATUS_APPEAR) -> retValue: BattleResidentEffect
GetSkillData(SkillName: name) -> AssetData: class of Object, isVald: boolean
Update(DeltaSec: number)
```

### BattleEventSystem_C

Watches for the moment one of the story's scenes begins in the battle, loads it and plays it.

`/Game/Blueprints/Battle/FrameWork/Actors/BattleEventSystem.BattleEventSystem_C`, a kind of `ActorComponent`.

```lua
Evt_PlayBattleEvent(EventName: name, EventPoint: E_BTL_EVT_POINT)
SeqEvtCheck()
SeqEvtExecute()
SeqEvtLoadWait()
SeqEvtLoad()
CheckEventTrigger(checkPoint: E_BTL_EVT_POINT) -> EventName: name
GetEventState() -> retValue: E_BTL_EVT
PrepareReady()
MakeEventData()
PrepareIsComplete() -> retValue: boolean
GetMainWork() -> retValue: BattleMain_C
GetTaskFactory() -> retValue: BattleActionTaskFactory_C
CalcFrame()
GetBattleCamera() -> retValue: BattleCamera_C
GetTaskModelManager() -> retValue: BattleTaskModelManager_C
GetEventResult() -> retValue: E_BTL_EVT_RESULT
GetEventModelList() -> retValue: list of CharaBase_C
ClearEventModelList()
GetNextEventBattleID() -> retValue: integer
NoEvtSeq()
CheckOnlyFirst(tableIndex: integer) -> retValue: boolean
GetPartySystem() -> retValue: BattlePartySystem_C
CheckEventIndex(tableIndex: integer) -> retValue: boolean
GetMainInterface() -> AsBPI Main Interface: BPI_MainInterface
LoadBattleEventList()
GetBattleEventActor() -> Event: BattleEventBase_C
CtrlEventScript(DeltaSec: number)
IsEventScriptInProgress() -> IsInProgress: boolean
CheckEventFinished() -> ret: boolean
PlayEvent(EentName: name, EventPoint: E_BTL_EVT_POINT) -> ret: boolean
AddDestroyPool(Actor: Actor) -> Actor: Actor
DestroyPool()
OnWindowActivationChanged(Active: boolean)
```

### BattleMain_C

The battle itself: it goes from step to step until somebody has won. Its parts are the classes below, its numbers those of the native class it is a kind of. It also has the functions of [`BattleMainWorkBase`](../classes/BattleMainWorkBase.md).

`/Game/Blueprints/Battle/FrameWork/Actors/BattleMain.BattleMain_C`, a kind of `BattleMainWorkBase`.

```lua
Evt_SpawnSubActor()
BP_CaptureBeforeResult()
Evt_FinishBossRushField()
Evt_RenzokuEncountSceneCtrlFinished(DestroyedActor: Actor)
Evt_StartRenzokuEncount()
Evt_LoadRenzokuBattleField(EncountID: integer)
Seq Step Pre Func()
SetStepRenzokuFunc()
SeqStepRenzokuFunc()
BattleStart(inDesc: BTL_DESC)
ClearActionStack()
SetStepExitFunc()
SeqStepExitFunc()
DestroySubActor()
GetBtlSubActorNum() -> retValue: integer
GetPartyAccessor() -> retValue: BattlePartySystem_C
SeqStepTestFunc()
SetStepTestFunc()
SetStepActionPreFunc()
SeqStepActionPreFunc()
PushAction(inDesc: BtlActionStack)
SetStepActionFunc()
SeqStepActionFunc()
PopAction() -> retValue: BtlActionStack, isSuccess: boolean
CheckErrorActionAtack(inValue: integer) -> retValue: boolean
GetCharAction() -> success: boolean, retValue: BattleCharAction_C
GetTaskFactory() -> retValue: BattleActionTaskFactory_C
SetStepCheckEndFunc()
SeqStepCheckEndFunc()
CheckExistActionStack() -> retValue: boolean
SetCheckTurnFunc()
SeqCheckTurnFunc()
GetCameraAccessor() -> retValue: BattleCamera_C
GetRandom(max: integer) -> retValue: integer
SetStepResultFunc()
SeqStepResultFunc()
GetTalkResult() -> retValue: E_BTL_TALK_RET
SetEndType(m_EndType: E_BTL_END)
GetEndType() -> retValue: E_BTL_END
GetRandom2(min: integer, max: integer) -> retValue: integer
GetRandomF(max: number) -> retValue: number
GetRandomF2(min: number, max: number) -> retValue: number
GetCurrentCameraTransform() -> retValue: Transform
GetTurnActValidNum() -> retValue: integer
GetCharActionFactory() -> retValue: BattleCharActionFactory_C
GetAICommand() -> retValue: BattleAICommand_C
GetCalc() -> retValue: BattleCalc_C
GetTargetSelect() -> BattleTargetSelect: BattleTargetSelect_C
SetStepStartEventFunc()
SeqStepStartEventFunc()
SetStepTurnStartEventFunc()
SeqStepTurnStartEventFunc()
SetStepInochigoiFunc()
SeqStepInochigoiFunc()
SetStepEndEventFunc()
SeqStepEndEventFunc()
GetDbgHitParc(isPlayer: boolean) -> retValue: integer
GetDbgCriticalParc(isPlayer: boolean) -> retValue: list of integer
GetDbgCriticalBaseParc(isPlayer: boolean) -> retValue: integer
SetKuiUsedList(inParty: BtlParty, level: E_KUISHIBARI_LEVEL)
CheckKuiUsedList(inParty: BtlParty, level: E_KUISHIBARI_LEVEL) -> retValue: boolean
DelKuiUsedListHP1gift(isPlayer: boolean)
SetEnemyKillList(enemyID: integer)
AddResultData(inParty: BtlParty)
CheckBattleEnd() -> retValue: E_BTL_END
GetCharActionForPartyIndex(partyIndex: integer) -> retValue: BattleCharAction_C
GetOriginTransform() -> retValue: Transform
GetCamActorFactory() -> retValue: BattleCamActorFactory_C
PrintExistTask()
GetEffectManager() -> retValue: BattleEffectManager_C
RemoveBattleUI()
AddAIFlag(in_Value: integer)
CheckAIFlag(in_Value: integer) -> ret_Value: boolean
DelAIFlag(in_Value: integer)
ClearAIFlag()
GetNowTurn() -> retValue: integer
GetBattleResult() -> result: BattleResult_C
IsDebugMenuOpen() -> retValue: boolean
ClearDebugMenu()
CheckDebugMenu()
CheckDebugMenuEnemyAvoid()
CheckDebugMenuPlayerAvoid()
CheckDebugMenuEnemyDamage0()
CheckDebugMenuPlayerDamage0()
CheckDebugMenuDamageMax()
GetSkillInfoMess() -> retValue: WB_BtlInfoMess_C
SetStepEscapeFunc()
SeqStepEscapeFunc()
SetStepGameOverFunc()
SeqStepGameOverFunc()
CheckDebugMenuEnemyBad0()
CheckDebugMenuEnemyBad100()
CheckDebugMenuPlayerBad0()
CheckDebugMenuPlayerBad100()
SpawnDebugObj()
RemoveDebugObj()
CheckDebugMenuNumPartyIndex()
CheckDebugMenuEnemyCritical()
CheckDebugMenuPlayerCritical()
DebugFrameWork(time: number)
CheckDebugMenuPartnerAct100()
CheckDebugMenuLogOn()
CheckDebugMenuSetMagGauge()
BattleLog(text: string)
UpDateBattleTempo()
CheckDebugMenuEnemyHit100()
CheckDebugMenuPlayerHit100()
CheckDebugMenuPartyParam()
GetPostProcessCtrl() -> BattlePostProcessCtrl: BattlePostProcessCtrl_C
CheckDebugMenuInochigoi100()
SetSaveTargetIndex(partyIndex: integer)
GetSaveTargetIndex() -> retValue: integer
ClearSaveTargetIndex()
EndSaveHeroType()
AddResultDataForTalk(inParty: BtlParty)
GetSoundManager() -> BattleSoundManager: BattleSoundManager_C
MakeRenzokuBattle(encID: integer, isEvent: boolean, memberUnitList: list of CharaBase_C) -> memberUnitList: list of CharaBase_C, retValue: boolean
BattleUISwitch(sw: boolean, IncludeMoonAge: boolean)
ClearSummonList()
SetSummonDevilID(devilID: integer, SummonPosID: integer)
GetSummonList() -> retValue: list of BtlSummonData
SetSummonPartyIndex(arrayIndex: integer, partyIndex: integer)
SetSummonTaskID(arrayIndex: integer, taskID: integer)
SetSaveCommandPage(command: E_BTL_UI_COMM_STEP)
GetSaveCommandPage() -> retValue: E_BTL_UI_COMM_STEP
ClearSaveCommandPage()
SetAIValue(in_Value: integer, index: integer)
DelAIValue(index: integer)
ClearAIValueAll()
GetAIValue(index: integer) -> retValue: integer
CheckDebugMenuEscapeSuccess()
CheckDebugMenuEscapeFail()
GetCharActionNum() -> retValue: integer
EventWaitSeq(step: E_BTL_STEP)
IsBattleLogON() -> ret_Value: boolean
CheckDebugMenuCriticalCnt()
CheckDebugMenuOnlyMyTurn()
IsGameOver() -> retValue: boolean
SetAutoBattleValid()
CheckDebugMenu_Close()
CheckDebugMenuPartyParam_Close()
DebugChangeUnit()
CheckRenzokuBattle() -> retValue: integer
CheckDebugMenuFreeEnemy()
ApplyDebugMenuTask()
DebugTimeStart()
DebugTimeEnd()
DebugJsonLog(inDesc: SkillActionDesc, isCounter: boolean)
DebugJsonLogTalkSuccess(devilID: integer)
CheckDebugFovyOverride()
ActionPreCamTask()
ActionPrevTaskWait()
ActionPrevBadStatusCureTask()
ActionPrevActEndTask()
SetStepActionAfterFunc()
SeqStepActionAfterFunc()
ActionPrevCheckBattleEnd()
MatchToBattleCamera()
SetEventSubLevel()
CheckDebugMenuActOrderOn()
CheckDebugMenuCommandUIChange()
CheckDebugMenuForceParty()
CheckDebugMenuCycleLogOn()
UpdatePartyPanelData()
ChangeActorPartyPanel(intActiveIndex: integer)
ToCommandBox()
ActionPrevUpdateUnit()
GetDebugUseSkillID(partyIndex: integer) -> Output: integer
CheckDebugMenuNoCostOn()
GetBattleField() -> retValue: BPI_BattleField_C
CheckDebugMenuDrawUI()
CheckDebugMenuFieldEffect()
SetStepTurnEndEventFunc()
CastToCharaBaseList(BPI List: list of BPI_CharaBaseAccessor_C) -> BPI List: list of BPI_CharaBaseAccessor_C, Actor List: list of CharaBase_C
SeqStepTurnEndEventFunc()
SetStepPressPreFunc()
SeqStepPressPreFunc()
SetStepTurnEndFunc()
SeqStepTurnEndFunc()
AddDrawPressIcon()
CheckDebugMenu2NoPress()
CheckDebugBattleSpeedOverride()
CheckDebugPlayerUpliftingGauge()
CheckDebugEnemyUpliftingGauge()
GetParticleManager() -> ParticleManager: BattleParticleManager_C
CheckDebugMenuAllReflex()
CheckDebugMenuAllAbsorb()
CheckDebugMenuAllBlock()
SetStepEnemyUpliftingFunc()
SeqStepEnemyUpliftingFunc()
SetStepActionEventFunc()
SeqStepActionEventFunc()
CheckDebugMenuNoDamage()
CheckDebugMenuAllSkill()
CheckDebugExpRate()
CheckDebugMakkaRate()
CheckDebugMenuPlayerFirst()
CheckDebugMenuEnemyFirst()
CheckDebugMenuCanUseRecome()
CheckDebugMenuCharm()
CheckDebugMenuConfuse()
CheckDebugMenuNotCureBstTimeout()
CheckDebugMenuMercyTalk100()
SetStepUpliftingTurnFunc()
SeqStepUpliftingTurnFunc()
SetStepMercyTalkFunc()
SeqStepMercyTalkFunc()
TakeOverCameraFromCurrent()
SetStepTurnChange()
SeqStepTurnChange()
SetStepEnemyTurnEndReturnFunc()
SeqStepEnemyTurnEndReturnFunc()
CheckDebugMenuItemDropLoop100()
CheckDebugMenuParameter(Pass: string, partyIndex: integer)
CheckDebugMenuLevel(Pass: string, PartyIndex: integer)
CheckDebugMenuResultSkip()
CheckDebugMenuBstHitLoop100()
AddResultDataFujimi()
SetStepTalkEndFriendFunc()
SeqStepTalkEndFriendFunc()
CheckDebugMenuAllUseSkill()
ReadyDebugMenu()
SetStepEnemyTurnStartReturnFunc()
SeqStepEnemyTurnStartReturnFunc()
CheckDebugMenuNoDamageOnlyHero()
CheckDebugMenuNoUpliftingGauge()
CalcStatusListEnemyOrder() -> PartyIndex: list of integer
CheckDebugMenuCounter100()
BattleMainUpdate(DeltaTime: number)
CheckDebugMenuAutoLogOn()
CheckDebugMenuForceEncount()
CheckDebugMenuNotForceEncount()
CheckDebugMenuRenzokuEncountID(index: integer)
SettingMagatsuhiDevilData()
MakeUniqueSkillInfoMess(WaitTaskList: list of integer, Timing: E_SKILL_INFO_MESS_TIMING) -> WaitTaskList: list of integer
Unique Skill Turn(isTurnStart: boolean)
CheckDebugMenuForceChallengeMode()
SettingStealSkillData()
CheckDebugMenuProvoke100()
CheckDebugMenuSkillSelectIcon()
UniqueSkill_ActionEnd(isAllAction: boolean, isDeadOnly: boolean, reserveDeadPartyIndex: integer)
CheckDebugMenuNoDeath()
CheckDebugMenuCancelBadStatusTutorial()
CheckDebugMenuAIProgramLog()
MakeKamuiIhuInfoMess(WaitTaskList: list of integer) -> WaitTaskList: list of integer
IsExistUniqueSkill(DevilID: list of integer, SkillExtraEffect: E_AUTO_SKILL_EXTRA_EFFECT) -> DevilID: list of integer, Exsit: boolean
IsWhiteOutFinishBlow() -> boolean
ClearAIDataByAddBossRushEncount()
```

### BattleParticleManager_C

The particles of skills: beams, things that fly, marks on the ground.

`/Game/Blueprints/Battle/FrameWork/Actors/BattleParticleManager.BattleParticleManager_C`, a kind of `BattleActorComponentBase`.

```lua
AddParticle(ParticleObject: Object, SpawnTransform: Transform, RelativeTransform: Transform, TranslucencyPriority: integer, PairSetting: SkillEffectPairSetting, TargetActor: Actor, AttackSocketName: string, AllowPositionUpdate: boolean, ModSkeltal: SkeletalMesh, ModAnim: AnimSequenceBase, ModSocketName: name) -> HashID: string, IsValid: boolean
IsAlive(HashID: string) -> IsAlive: boolean
GetMainWork() -> BattleMain: BattleMain_C
SetBeamParameter(HashID: string, Target: integer, Source: integer) -> IsValid: boolean
SetProjectileParameter(HashID: string, Target: integer, Source: integer, Speed: number, Tangent: number) -> IsValid: boolean
DestroyAll()
SetPlayRate(PlayRate: number)
RetrieveCharaTrans(IPartySystem: BPI_BattleParty_C, PartyIndex: integer, SocketName: string, RelativeTrans: Transform, IsRegister: boolean, IsWorldRelative: boolean) -> Trans: Transform, Unit: CharaBase_C
ApplyMeshRotate(InTrans: Transform, Unit: CharaBase_C) -> Trans: Transform
SetDecalParameter(HashID: string, Material: MaterialInstance, AnimSetting: list of MaterialAnimSetting_T, LoopTimes: integer, CycleSec: number, Rotation: Rotator, RotRandMin: number, RotRandMax: number, Size: Vector, AbsolutelyNoRotation: boolean, IsCastOnlyStaticMesh: boolean) -> AnimSetting: list of MaterialAnimSetting_T, IsValid: boolean
IdentifyTransform() -> Transform
FindUnit(BPI_BattleParty: BPI_BattleParty_C, partyIndex: integer) -> Unit: CharaBase_C
```

### BattlePartySystem_C

The fighters, by their places. Its numbers are those of the native class it is a kind of. It also has the functions of [`BattlePartySystemComponentBase`](../classes/BattlePartySystemComponentBase.md).

`/Game/Blueprints/Battle/FrameWork/Actors/BattlePartySystem.BattlePartySystem_C`, a kind of `BattlePartySystemComponentBase`.

```lua
GetMainWork() -> retValue: BattleMain_C
const_GetPartyStart() -> retValue: integer
const_GetPartyLoopMax() -> retValue: integer
const_GetEnemyStart() -> retValue: integer
const_GetEnemyNum() -> retValue: integer
const_GetPlayerLoopMax() -> retValue: integer
const_GetEnemyLoopMax() -> retValue: integer
GetPartyUnit(index: integer) -> retValue: CharaBase_C
IsExistNoLost(index: integer) -> retValue: boolean
ClearNowCommandAll(isPlayer: boolean)
IsEnemy(index: integer) -> retValue: boolean
IsHero(index: integer) -> retValue: boolean
IsNKM(index: integer) -> retValue: boolean
GetCharID(index: integer) -> retValue: integer
CanAct(index: integer) -> retValue: boolean
CanTurnAct(index: integer) -> retValue: boolean
AddFlagPartyAll(inFlag: E_BTL_PARTY_STAT)
AddFlag2PartyAll(inFlag: E_BTL_PARTY_STAT2)
DelFlagPartyAll(inFlag: E_BTL_PARTY_STAT)
DelFlag2PartyAll(inFlag: E_BTL_PARTY_STAT2)
GetSideFirstActIndex(isPlayer: boolean, isCounter: boolean) -> retValue: integer
GetSideActList(side: E_BTL_SIDE) -> retValue: list of integer
IsAllDeadSide(isPlayer: boolean) -> retValue: boolean
DbgPrint_Combo()
DbgPrint_Critical()
BeHome(index: integer)
BeHomeSideAll(isPlayer: boolean)
UnitSetVisibility(index: integer, sw: boolean, ParticleInterlock: boolean, DeactivateParticle: boolean)
UnitSetVisibilityAll(sw: boolean)
BeDefaultMotion(index: integer)
BeDefaultMotionSideAll(isPlayer: boolean)
GetEnemyLeaderPartyData() -> retValue: BtlParty
IsStock(index: integer) -> retValue: boolean
const_GetStockStart() -> retValue: integer
const_GetStockLoopMax() -> retValue: integer
SetPartyUnit(index: integer, inUnit: CharaBase_C, devilID: integer, type: E_BTL_CHAR_TYPE, isReader: boolean)
GetAuraState(index: integer) -> retValue: E_CHARA_AURA_TYPE
const_GetOnBattleNumMax() -> retValue: integer
GetUnitStateMotion(index: integer) -> retValue: E_CHARA_MOTION_ID
IsDeadDamage(index: integer, damage: integer) -> retValue: boolean
GetName(index: integer) -> retValue: text
IsUseableItem(partyIndex: integer, itemID: integer) -> retValue: boolean
const_GetPartnerStart() -> retValue: integer
const_GetPartnerNum() -> retValue: integer
const_GetPartnerLoopMax() -> retValue: integer
IsPartner(index: integer) -> retValue: boolean
GetPartnerID(index: integer) -> E_PARTNER_ID
AddFlagPartnerAll(inFlag: E_BTL_PARTY_STAT)
AddFlag2PartnerAll(inFlag: E_BTL_PARTY_STAT2)
DelFlagPartnerAll(inFlag: E_BTL_PARTY_STAT)
DelFlag2PartnerAll(inFlag: E_BTL_PARTY_STAT2)
GetUseableSkillList(partyIndex: integer) -> retValue: list of boolean
IsNearDeath(index: integer) -> retValue: boolean
UpdateUnitState(index: integer, IsCureBySkill: boolean, IsLacerationDamage: boolean, updateLookAt: boolean, forcePlayMotion: boolean)
IsFullCure(index: integer, cure: integer) -> retValue: boolean
IsHitTarget(index: integer) -> retValue: boolean
SetAishou(index: integer, attr: E_ATTRIBUTE_TYPE, inValue: integer)
SetTekisei(index: integer, tekisei: E_SKILL_TEKISEI_CATEGORY, inValue: integer)
SetSkill(index: integer, slot: integer, skillID: integer)
SetAutoSkill(index: integer, slot: integer, skillID: integer)
GetHeroCharaType() -> retValue: E_BTL_CHAR_TYPE
ConditionMapIsExist(index: integer) -> retValue: boolean
ConditionMapGetSkillID(index: integer, type: E_BTL_CNT) -> retValue: integer
GetBstCounter(index: integer, bst: E_BAD_STATUS) -> retValue: integer
EnemyInfoDrawUpdateCombo(index: integer)
EnemyInfoPlayHPAnimOne(index: integer, damageHP: integer, AnimTime: number)
UpdateEnemyInfo(UpdateHPGauge: boolean)
EnemyInfoDrawSwitchHPBarOne(index: integer, sw: boolean, ForDamage: boolean, Use2Line: boolean, Immediately: boolean, IsUseSkipTarget: boolean)
EnemyInfoDrawSwitchPartyAll(sw: boolean)
EnemyInfoDrawSwitchNameOne(index: integer, sw: boolean, Immediately: boolean)
EnemyInfoDrawSwitchOneAll(index: integer, sw: boolean, Immediately: boolean)
EnemyInfoClearAll()
GetComboHitCount(index: integer) -> retValue: integer
EnemyInfoDrawSwitchCombo_LOne(index: integer, sw: boolean)
EnemyInfoDrawAddCombo(index: integer)
EnemyInfoDrawSwitchCombo_SOne(index: integer, sw: boolean)
GetActOrder4Panel(index: integer) -> retValue: integer
SortOrder4Panel(inArray: list of integer) -> inArray: list of integer, retValue: list of integer
GetUseableSubSkillList(partyIndex: integer) -> retValue: list of boolean
EnemyInfoAutoHideOneAll(index: integer, deltaTime: number)
EnemyInfoAutoAttachToCamera(index: integer, sw: boolean)
GetHeroUnit() -> retValue: CharaBase_C
GetEnemyTargetPriorityIndex(saveIndex: integer, srcIndex: integer, skillID: integer) -> retValue: integer
GetNextPlusCombo(index: integer) -> retValue: integer
GetPartyIndexByActOrder(actOrder: integer) -> retValue: integer
SetPartyBlank(index: integer)
GetEnemyLeaderIndex() -> retValue: integer
EnemySideBlankAll()
IsEnemyIndex(index: integer) -> retValue: boolean
GetActListForTargetGlobal(target: E_SKILL_TARGET) -> retValue: list of integer
GetActListForRelativeScale(index: integer) -> retValue: list of integer
GetActListAll() -> retValue: list of integer
DestroyUnitToMap_New() -> retValue: map of E_BTL_CHAR_TYPE to CharaBase_C
PlayerCharaHP1Return()
UnitSetFieldMapCondition(index: integer)
EnemyInfoUpdatePositionHPBar()
IsAllDead(indexList: list of integer) -> indexList: list of integer, retValue: boolean
EnemyInfoDrawSwitchAishou(index: integer, sw: boolean, immediately: boolean)
GetCharID_Detail(index: integer) -> retValue: integer
UnitSetVisibilitySideAll(sw: boolean, isPlayer: boolean)
GetSideAveLocation() -> PlayerSide: map of string to Vector, EnemySide: map of string to Vector
GetShounenUnit() -> retValue: CharaBase_C
FootStampEnable(unit: CharaBase_C, sw: boolean)
UnitGetVisibility(Index: integer) -> IsVisible: boolean
SetPlayerSideData(inDesc: BtlDescData)
SetEnemySideData(inDesc: BtlDescData, inEnc: BtlEncData)
BeCommandBox()
UnitSetDitherValue(index: integer, time: number, isFadeOut: boolean)
UnitSetDitherValueSideAll(time: number, isFadeOut: boolean, isPlayer: boolean)
AveLocationInit()
SetPlayRate(PlayRate: number)
UnitSetLOD(index: integer, LOD: integer)
UnitSetLODSideAll(LOD: integer, isPlayer: boolean)
EnemyInfoSetAllWidgetVisibility(IsVisible: boolean)
EnemyInfoDrawSwitchAishouNotice(ActorIndex: integer, TargetIndex: integer, DefenceAishou: list of E_ATTRIBUTE_TYPE, IsShowAll: boolean, Sw: boolean, IsSelected: boolean, Immediately: boolean, IsPenetration: boolean) -> DefenceAishou: list of E_ATTRIBUTE_TYPE
EnemyInfoDrawSwitchAishouNoticeAll(ActorIndex: integer, DefanceAishou: list of E_ATTRIBUTE_TYPE, IsShowAll: boolean, Sw: boolean, IsSelected: boolean, ForEnemy: boolean, ForFriend: boolean, Immediately: boolean, IsPenetration: boolean) -> DefanceAishou: list of E_ATTRIBUTE_TYPE
SetParameter(partyIndex: integer, Type: E_ABILITY_TYPE, value: integer)
SetLevel(PartyIndex: integer, Level: integer)
EnemyInfoShowCureExpection(index: integer, ExpectedHP: integer)
EnemyInfoReregister(index: integer)
IsAlreadyDead(index: integer) -> retValue: boolean
EnemyInfoGetCurrentHP(index: integer) -> CurrentHP: integer
EnemyInfoSetButtonVisibility(PartyIndex: integer, Visible: boolean)
EnemyInfoSetButtonVisibilityAll(Visible: boolean, ForEnemy: boolean, ForFriend: boolean)
SetPlayRateInner(Unit: CharaBase_C, CharaPlayRate: number)
CreateHeroWeapons(HeroPawn: CharaBase_C) -> HeroPawn: CharaBase_C
DestroyHeroWeapons(HeroPawn: CharaBase_C) -> HeroPawn: CharaBase_C
UpdateEnemyHomeTransform()
```

### BattlePerformanceSpeedCtrl_C

How fast the battle's scenes run, by the player's option.

`/Game/Blueprints/Battle/FrameWork/Actors/BattlePerformanceSpeedCtrl.BattlePerformanceSpeedCtrl_C`, a kind of `ActorComponent`.

```lua
UpdatePerformanceSpeed()
Initialize()
Finalize()
FindUnit(BPI_BattleParty: BPI_BattleParty_C, partyIndex: integer) -> Unit: CharaBase_C
IsEnableVoiceProtection() -> boolean
```

### BattlePostProcessCtrl_C

What is laid over the picture: blur, the dark of a counterattack, the red of Magatsuhi.

`/Game/Blueprints/Battle/FrameWork/Actors/BattlePostProcessCtrl.BattlePostProcessCtrl_C`, a kind of `ActorComponent`.

```lua
CounterBegin()
CounterActorStopEnd2(Actor: Actor)
CounterActorStopEnd(ActorIndex: integer)
CounterEnd()
Setup(BattleMapDark: MaterialInstanceDynamic)
SwRadialBlur(sw: boolean)
UpdateCounterPostProcess()
UpdateCounterTheta()
UpdateCounterTimeDilation()
UpdateCounter()
InitializeCounterDMI()
UpdateBlur(DeltaTime: number)
GetPartyUnit(ActorIndex: integer) -> Unit: CharaBase_C, IsValid: boolean
IsExist(Source: list of Actor, Checker: Actor) -> Source: list of Actor, isExist: boolean
CalcBlurUV(BlurOrigin: Vector) -> ValueU: number, ValueV: number
InitializeYugamiDMI()
UpdateYugami(Weight: number, FogColor: LinearColor)
InitializeOomagatokiDMI()
UpdateOomagatoki(Weight: number)
InitializeWhiteOut()
UpdateWhiteOut(Weight: number)
SetMapDarkAlpha(Alpha: number)
InitializeCharaBlack()
UpdateQuiz()
InitializeBlur()
```

### BattleResult_C

Hands what was won to the result screen, and to the next battle when one follows. It also has the functions of [`BattleResultActorComponentBase`](../classes/BattleResultActorComponentBase.md).

`/Game/Blueprints/Battle/FrameWork/Actors/BattleResult.BattleResult_C`, a kind of `BattleResultActorComponentBase`.

```lua
NewResultEnd()
RenzokuEncountResult()
NewResultStart()
GetMainWork() -> retValue: BattleMain_C
GetPartySystem() -> retValue: BattlePartySystem_C
IsFinished() -> boolean
ApplyPartyData()
ClearResult()
```

### BattleSkillParticle_C

One particle effect of a skill, with its source and its target.

`/Game/Blueprints/Battle/FrameWork/Actors/BattleSkillParticle.BattleSkillParticle_C`, a kind of `BattleSubActorBase_C`.

```lua
IsEnd() -> IsEnd: boolean
Update(Delta: number) -> IsFinished: boolean
Get BIMainWork() -> NewParam: BPI_BattleMain_C
Activate()
SetTargetLocation(Location: Vector)
SetSourceLocation(Location: Vector)
ApplyBeamParameter(Target: Vector, Source: Vector, ExtensionDist: number)
ApplyProjectileParameter(Target: Vector, Source: Vector, Speed: number, Tangent: number, UpVec: Vector, Gravity: number, ExtensionDist: number, KeepEffect: boolean)
UpdateProjectile()
SetPlayRate(PlayRate: number)
ApplyAbsorbParameter(Target: Vector, Source: Vector, UpVec: Vector, ExtensionDist: number, AttractStrength: number)
ApplyZigzagParamater(Target: Vector, Source: Vector, Speed: number, UpVec: Vector, ExtensionDist: number)
UpdateZigzag()
CalcZigzagLocation(Distance: number) -> Locatioin: Vector, Dir: Vector
UpdateDecal(Delta: number)
ApplyDecalParameter(Material: MaterialInstance, AnimSetting: list of MaterialAnimSetting_T, LoopTimes: integer, CycleSec: number, Rotation: Rotator, RotationRandMin: number, RotationRandMax: number, Size: Vector, AbsolutelyNoRotation: boolean, IsCastOnlyStaticMesh: boolean) -> AnimSetting: list of MaterialAnimSetting_T
ApplyDirectionalParameter(TargetLocation: Vector, ActorLocation: Vector, UpVec: Vector)
IsPerformEnd() -> IsPerformEnd: boolean
UpdateEffectLocation()
CheckPositionUpdate()
SetModAnim(SkeletalMesh: SkeletalMesh, AnimSequence: AnimSequenceBase, ModAttachSocketName: name)
UpdateEffectLocationImpl()
UpdateModAnimEffectLocation()
```

### BattleSoundManager_C

The battle's sounds and its music.

`/Game/Blueprints/Battle/FrameWork/Actors/BattleSoundManager.BattleSoundManager_C`, a kind of `BattleActorComponentBase`.

```lua
GetResidentAssetByName(name: name) -> retValue: SoundAtomCue
PlayResidentSE(name: name, Location: Vector)
PlayAssetSE(Sound: SoundAtomCue, Location: Vector, IgnorePlayRate: boolean)
Change BGM(index: integer, BGM Type: BattleBGMType, FadeType: EFadeType, IsContinuousBGMBattle: boolean) -> valid: boolean
StopAllSE()
PlayAssetSE_2D(Sound: SoundAtomCue, IgnorePlayRate: boolean)
GetMainWork() -> BattleMain: BPI_BattleMain_C, Valid: boolean
GetPlayRate() -> PlayRate: number
SetPlayRate()
Refresh()
RememberCurrentBGM(PrevBattleBGM: SoundAtomCue)
ShowBattleStat()
GetCurrentBGMType() -> Type: BattleBGMType
```

### BattleSubActorBase_C

What the battle's helpers have in common: the way to its parts.

`/Game/Blueprints/Battle/FrameWork/Actors/BattleSubActorBase.BattleSubActorBase_C`, a kind of `Actor`.

```lua
GetMainWork() -> AsBattle Main: BattleMain_C
GetPartySystem() -> retValue: BattlePartySystem_C
GetTaskFactory() -> retValue: BattleActionTaskFactory_C
GetTargetSelect() -> BattleTargetSelect: BattleTargetSelect_C
GetCalc() -> retValue: BattleCalc_C
GetCamActorFactory() -> retValue: BattleCamActorFactory_C
GetEffectManager() -> retValue: BattleEffectManager_C
GetBPI_MainWork() -> retValue: BPI_BattleMain_C
GetBPI_AICommand() -> ret: BPI_AICommand_C
```

### BattleTargetSelect_C

Choosing a target: who can be chosen, who is, and what the player sees of it.

`/Game/Blueprints/Battle/FrameWork/Actors/BattleTargetSelect.BattleTargetSelect_C`, a kind of `BattleActorComponentBase`.

```lua
SeqCancel()
SeqAllSideRandom()
SeqAllSideAll()
SeqInvSideOne()
SeqSelf()
SeqSelfSideAll()
SeqSelfSideOne()
SeqTaskWait()
SeqInvSideAll()
InvSideOneFunc()
StartSelect(inPartyIndex: integer, isCounter: boolean, isInvTarget: boolean, isCursorEnable: boolean)
GetMainWork() -> retValue: BattleMain_C
GetPartySystem() -> retValue: BattlePartySystem_C
InvSideAllFunc()
SelfSideOneFunc()
SelfSideAllFunc()
SelfFunc()
AllSideAllFunc()
AllSideOneFunc()
CMPOneFunc()
CMPAllFunc()
TaskWaitFunc()
Input()
CallEvtFunc()
GetTaskFactory() -> retValue: BattleActionTaskFactory_C
SetIndexUnit(index: integer, IsUseCamRail: boolean, isLock: boolean, IsNoSetCharSelect: boolean)
GetResult() -> retValue: list of integer
AddUnitIndex(index: integer, IsUseCamRail: boolean, isLock: boolean, IsRecursion: boolean, IsNotSetCharSelect: boolean)
IsFinished() -> retValue: boolean
ClearTargetChar()
SetCharSelect(index: integer, isAllSelect: boolean)
GetEffectManager() -> retValue: BattleEffectManager_C
IsTargetTypePlayer() -> IsPlayer: boolean
GetCurrentTargetType() -> TargetType: E_SKILL_TARGET
AllSideRandomFunc()
IsTargetableActor(ActorIndex: integer) -> ret: boolean
CalcLookAtGlobalPos(TargetType: E_SKILL_TARGET, SocketName: name) -> GlobalPos: Vector, IsValid: boolean
IsCancel() -> retValue: boolean
CancelFunc()
SetCharSelectPanel(index: integer, sw: boolean)
SetSelfSideOnePanel(index: integer)
SetCharSelectPanelHideAll()
IsUseCamRailAtInvOne() -> isUse: boolean
CalcFovyToTarget(Distance To Target: number) -> Fovy: number
CalcDistanceToTarget(ActorIndex: integer, TargetIndex: integer) -> Distance: number
IsAdjustFovy() -> isUse: boolean
AddCamFovyTask(WaitCommandList: list of integer, ToFovy: number, InterpSpeedRatio: number, InterpWait: boolean) -> WaitCommandList: list of integer
IsTargetActor(PartyIndex: integer) -> Ret: boolean
CountValidTargets(StartIndex: integer, LastIndex: integer) -> ValidNum: integer
PickUpPartyIndices(IsPlayerSide: boolean) -> PartyIndices: list of integer
AddUnitIndex_ViewedFromCamera(index: integer, IsUseCamRail: boolean, isLock: boolean, IsRecursion: boolean, IsNoSetCharSelect: boolean)
ResetPartyDither(InterpSec: number)
GetSaveTargetIndex() -> retValue: integer
ClearSaveTargetIndex()
SetSaveTargetIndex(partyIndex: integer)
PlaySE(name: name)
CalcLookAtLocalPos(TargetType: E_SKILL_TARGET, SocketName: name) -> LocalPos: Vector, IsValid: boolean
EnemyInfoSwitch(sw: boolean, fullIndex: integer, VisibleAll: boolean, Immediately: boolean)
GetInvSideOneStartIndex() -> retValue: integer
AddUnitIndexForPlayer(index: integer, IsUseCamRail: boolean, isLock: boolean, IsRecursion: boolean)
CalcLookAtGlobalPos_New(TargetType: E_SKILL_TARGET, SocketName: name) -> GlobalPos: Vector, IsValid: boolean
InitializeFunc()
AddUnitIndexForPlayer_Old(index: integer, IsUseCamRail: boolean, isLock: boolean, IsRecursion: boolean)
PauseSelect(pause: boolean)
MakeResult(targetType: E_SKILL_TARGET) -> m_Select: list of integer
DrawClearAll()
PrepareAcessors()
GetPTMemInterface() -> retValue: BPI_PTMemDataInterface
GetMainInterface() -> AsBPI Main Interface: BPI_MainInterface
GetMainWorkBPI() -> retValue: BPI_BattleMain_C
SetTargetAll(side: E_BTL_SIDE)
GetPartyUtilInterface() -> AsBPI PTUtil Interface: BPI_PTUtilInterface
IsInField(PartyIndex: integer) -> InField: boolean
InitializeSelectResult()
GetHeroIndex() -> integer
CalcDefenceAishou() -> Aishou: E_ATTRIBUTE_TYPE
IsTargetTypeEnemy() -> boolean
CalcDefenceAishouArray() -> Aishou: list of E_ATTRIBUTE_TYPE
SetExpectionCharaPanel(index: integer, sw: boolean, IsAllTarget: boolean)
CalcExeptionValue(TargetIndex: integer) -> HP Exeption: integer, MP Exeption: integer
CalcPenetrationEfficacy() -> IsPenetration: boolean
CalcSelfSideFirstTarget() -> PartyIndex: integer
DirectSetUnitIndex(index: integer, IsUseCamRail: boolean, isLock: boolean, IsNotSetCharSelect: boolean)
```

### BattleTaskModelManager_C

Keeps the figures that scenes need besides the fighters.

`/Game/Blueprints/Battle/FrameWork/Actors/BattleTaskModelManager.BattleTaskModelManager_C`, a kind of `ActorComponent`.

```lua
AddUnit(taskIndex: integer, inUnit: CharaBase_C)
IsExist(taskIndex: integer) -> retValue: boolean
GetModelUnit(taskIndex: integer) -> retValue: CharaBase_C
DeleteIndex(taskIndex: integer)
DeleteAll()
UpdateReserveDestroy()
AddReserveDestroy(inUnit: CharaBase_C)
ReserveDestroyDeleteAll()
AddKeepRefUnit(inUnit: CharaBase_C)
DeleteKeepRefUnit()
GetKeepRefUnitList() -> retValue: list of CharaBase_C
```

### BattleTempParticleActor_C

Holds one particle effect for as long as it plays.

`/Game/Blueprints/Battle/FrameWork/Actors/BattleTempParticleActor.BattleTempParticleActor_C`, a kind of `Actor`.

```lua
SetParticle(particle: ParticleSystem, transform: Transform)
```

### BattleUIManager_C

What the battle shows: numbers, turn icons, the Magatsuhi gauge.

`/Game/Blueprints/Battle/FrameWork/Actors/BattleUIManager.BattleUIManager_C`, a kind of `ActorComponent`.

```lua
GetMainWork() -> retValue: BattleMain_C
Initialize()
GetBlankNumber() -> retValue: BattleNumberActor_C
ShowBlankNumber(HP Value: integer, MP Value: integer, hitType: E_BTL_UTIL_ICON_TYPE, Level: integer, numEffectType: E_BTL_NUMEFF, socketLocation: Vector, PosOffset: Vector2D, ratio: integer, PlayRate: number, sizeRatio: number, PartyIndex: integer) -> retValue: BattleNumberActor_C
HideNumber(numberActor: BattleNumberActor_C)
IsInitialized() -> retValue: boolean
GetBlankIcon() -> retValue: BattleUtilIconActor_C
HideIcon(iconActor: BattleUtilIconActor_C)
ShowBlankIconByPartyIndex(type: E_BTL_UTIL_ICON_TYPE, PlayRate: number, partyIndex: integer, socketName: name) -> retValue: BattleUtilIconActor_C
SetPressIconVisibility(isVisible: boolean)
SetUpliftingGaugeVisibility(isVisible: boolean)
SetDamageVisibility(IsVisible: boolean)
IsDisappearedMainUI() -> IsDIsappeared: boolean
GetMainUIDisappear() -> PressIcon: boolean, Uplifting: boolean
```

### BP_TalkCamera_C

The camera while talking with a demon. It also has the functions of [`TalkCamera`](../classes/TalkCamera.md).

`/Game/Blueprints/Battle/FrameWork/Talk/Blueprints/BP_TalkCamera.BP_TalkCamera_C`, a kind of `TalkCamera`.

```lua
Evt_MoveCameraCore(Start: Transform, Target: Transform, Time: number, IsEase: boolean, ModelHide: E_TALK_CAMERA_MODEL_HIDE)
SetCameraTransform(CameraType: E_TalkCamera, Transform: Transform)
GetCameraTransform(CameraType: E_TalkCamera) -> Transform: Transform
MoveCamera_ByType(CameraType: E_TalkCamera, Time: number, ForceMove: boolean, Ease: boolean)
GetCameraParam_Yoro() -> Eye: Vector, Look: Vector
GetEyeOffset_Yoro() -> EyeOffset: Vector
GetLookOffset_Yoro() -> LookOffset: Vector
CheckCameraAnim() -> IsMove: boolean
MoveCamera(Target: Transform, Time: number, IsEase: boolean)
FindLookAtRocation_Daath(Start: Vector, Target: Vector, ZOnly: boolean) -> Rotator
ModifyEyeFromCameraScale(Eye: Vector, Look: Vector, CameraScale: number) -> ModifiedEye: Vector
SetParam(BaseCameraTransform: Transform, PlayerFace: Transform, PlayerChest: Transform, EnemyFace: Transform, EnemyBody: Transform, HeroTalkTransform: Transform, PlayerCameraScale: number, EnemyCameraScale: number, PlayerLocationOffset: Vector, MythMode: boolean, UpVector: Vector, FriendModel: CharaBase_C, EnemyModel: CharaBase_C, EyeOffsetYoro: Vector, LookOffsetYoro: Vector) -> PlayerFace: Transform, PlayerChest: Transform, EnemyFace: Transform, EnemyBody: Transform, PlayerCameraScale: number, EnemyCameraScale: number, MythMode: boolean, FriendModel: CharaBase_C, EnemyModel: CharaBase_C
GetCameraEye_Normal(ToEnemyRate: number, Distance: number, Height: number) -> Eye: Vector
GetCameraLook_Normal(ToEnemyRate: number, HeightOffset: number) -> Look: Vector
UpdateCameraTransform()
ApplyDebug()
PrintInfo()
MoveCamera_ByTable(Time: number, TableIndex: integer, ModelHide: boolean)
CalcCameraTransform(CameraParam: TalkCameraParam, CameraType: E_TalkCamera) -> CameraParam: TalkCameraParam, OutTransform: Transform
IsCameraReverse(T1: Transform, T2: Transform) -> IsReverse: boolean
ApplyModelHide(ModelHide: E_TALK_CAMERA_MODEL_HIDE)
AboveGround(InLocation: Vector) -> OutLocation: Vector
SetUnitVisibility(Chara: CharaBase_C, Visible: boolean)
GetCameraParam_MythFriendUp() -> Eye: Vector, Look: Vector
GetEyeOffset_MythFriendUp() -> EyeOffset: Vector
GetLookOffset_MythFriendUp() -> LookOffset: Vector
ResetDebug()
GetTargetHeight() -> Out: number
CalcCameraTransformOfTable(TableIndex: integer, IsDebug: boolean) -> Out: Transform
SetTableDataIndex(index: integer)
UpdateShake(DeltaSeconds: number)
ShakeCameraStart()
SetShakeParam(IsMythMode: boolean)
MoveCamera_Status(Time: number, IsEase: boolean, StatusModel: CharaBase_C, DevilId: integer)
SearchTalkCameraOffsetTable(DevilId: integer) -> CameraOffset: ST_TalkCameraOffset
CalcBaseLocationStatus()
GetLookOffset_Status() -> LookOffset: Vector
GetEyeOffset_Status() -> EyeOffset: Vector
MoveCamera_Quiz(Time: number, IsEase: boolean, StatusModel: CharaBase_C, DevilId: integer)
SearchQuizTable(DevilId: integer) -> QuizTableRow: TalkQuizCameraTableRow
SetQuizTable(DevilId: integer, InTableRow: TalkQuizCameraTableRow)
MoveCamera_UniqueSkill(Time: number, IsEase: boolean, UniqueSkillModel: CharaBase_C, DevilId: integer)
ShakeCameraStop()
ShakeCameraRestart()
ShakeCameraReset()
```

### BP_TalkCtrl_C

The talk with a demon: its questions, wishes and answers. The rules are in [talking with demons](../rules/negotiation.md). It also has the functions of [`TalkCtrl`](../classes/TalkCtrl.md).

`/Game/Blueprints/Battle/FrameWork/Talk/Blueprints/BP_TalkCtrl.BP_TalkCtrl_C`, a kind of `TalkCtrl`.

```lua
Evt_TalkEnd()
Evt_TalkStartBranch()
Evt_InitScene()
Evt_LotQuiz()
Evt_ApologyWaitFlag()
Evt_YoroCameraCheck()
Evt_HeroBadStatus()
Evt_StockWaitFlag()
Evt_ScoutSafetyWant()
Evt_ScoutNkmUnconditional()
Evt_ScoutSafetyQuestion()
Evt_MoonTemperGood()
Evt_LevelWaitFlag()
Evt_FriendTalk()
Evt_MoonTemperBranch()
Evt_ScoutEnemyTurnAnimation()
Evt_ScoutLeaveAnimation()
Evt_QuestionReactionProc()
Evt_Cancel2()
Evt_Cancel1()
Evt_CancelTalk()
Evt_BeginChoice()
Evt_ScoutFailAnimation()
Evt_QuestionLotReaction()
Evt_QuestionBranch()
Evt_EndScout()
Evt_ScoutNothing()
Evt_ScoutFail()
Evt_ScoutSuccess()
Evt_TalkQuestion()
Evt_ScoutMythBranch()
Evt_ScoutFirst()
Evt_UniqueSkillDevilDisappear()
Evt_SetAddMoneyPanel(MoneyAdd: integer)
Evt_DevilMove(StartTransform: Transform, TargetTransform: Transform)
Evt_HeroMove(StartTransform: Transform, TargetTransform: Transform)
Evt_ShowMoneyPanel(MoneyAdd: integer)
Evt_ShowItemPanel(ItemId: integer, Add: integer)
Evt_DebugCmd_ChangeTone()
Evt_ChangeMotionDelay(MotionId: E_CHARA_MOTION_ID, Delay: number)
Evt_BeglifeIncense()
Evt_BeglifeSoul()
Evt_BeglifeSuccessEnd()
Evt_BeglifeMoneyLoop()
Evt_BeglifeNkm()
Evt_BeglifeDie()
Evt_BeglifeChoice()
Evt_BeglifeMoney()
Evt_BeglifeBegin()
Evt_MythEnemyTurn()
Evt_MythBegin()
Evt_MythEnd()
Evt_MythMessage()
Evt_MythSpawnDevil(DevilId: integer)
Evt_MercyTalkEndNo()
Evt_MercyTalkNo()
Evt_MercyTalkEndMercy()
Evt_MercyTalkYes()
Evt_MercyTalkLoopStart()
Evt_MercyTalkStart()
Evt_TalkNG(NGType: E_TALK_NG_TYPE)
Evt_QuizAnswer()
Evt_QuizQuestion()
Evt_QuizSummon()
Evt_QuizStart()
Evt_WantReactionTutorial()
Evt_WantReaction()
Evt_WantAcCard()
Evt_WantChoice()
Evt_WantPartStart()
EvtOpenSysMsg(Label: name, CameraType: E_TalkCamera)
EvtOpenToneMsgById(MsgId: integer, IsDevilSpeak: boolean, CameraType: E_TalkCamera)
EvtOpenMsgbyLabel(Label: name, IsDevil: boolean, CameraType: E_TalkCamera)
CheckTalkEnd() -> IsEnd: boolean
MakeUpToneTable()
GetText_ByLabel(B: name) -> Item: text
ChangeMotion(MotionID: E_CHARA_MOTION_ID)
CheckMotion() -> MotionType: E_CHARA_MOTION_ID, Check: boolean
OnlyModelView()
BackModelView()
DebugCmd_ChangeTone()
CheckPadAction() -> Success: boolean
GetDefaultTone() -> Tone: E_TALK_TONE_TYPE
GetMsgTextList_ByIdList(IdList: list of integer, IsDevil: boolean) -> IdList: list of integer, TextList: list of text
GetMsgText_ById(MsgId: integer, IsDevil: boolean) -> Text: text
GetMsgText_ByLabel(Label: name, IsDevil: boolean) -> Text: text
GetHeroTransform() -> Transform: Transform
MoveHero(IsTalk: boolean, isMoving: boolean)
InitChara()
GetDevilTransform() -> Transform: Transform
ChangeBtlCamera()
ChangeTalkCamera()
ShowBtlUI()
HideBtlUI()
ShowHero(IsShow: boolean)
GetDevilMesh() -> Mesh: SkeletalMeshComponent
GetBIMainWork() -> BPI: BPI_BattleMain_C
GetBIPartySystem() -> ret: BPI_BattleParty_C
FindLookAtRotation_Daath(Start: Vector, Target: Vector, ZOnly: boolean) -> Rotator
GetDevilBase() -> DevilBase: DevilBase_C
LotQuestionEx()
PlayReactionVoice()
GetToneTable_Soft(Tone: E_TALK_TONE_TYPE) -> Asset: Object
GetToneMsgAsset_Soft(Index: E_TALK_TONE_TYPE) -> ScriptMessageAsset
GetTalkAssetInfo(Tone: E_TALK_TONE_TYPE) -> AssetInfo: TalkAssetInfo
PlaySe(Type: integer)
GetBISoundManager() -> ret: BPI_BattleSoundManager_C
SetTagValue(ValueIndex: integer, Value: integer)
FindHeroUnit() -> Unit: CharaBase_C
FindDevilUnit() -> Unit: CharaBase_C
GetHeroCharaBase() -> CharaBase: CharaBase_C
GetDevilCharaBase() -> CharaBase: CharaBase_C
IsMoveCameraForMsg() -> Move: boolean
SetBattleTransform()
PlayVoice(TalkVoice: EDevilTalkVoice, DontAttachToTalker: boolean)
IsMythMode() -> IsMythMode: boolean
GetHeroCamTarget() -> CamTarget: Transform
SetSword(On: boolean)
SaveStartTransform()
ApplyDistance(Distance: number)
ResetPlayerGaze()
StartGaze()
DebugStartInfo()
PrintCamera()
PrintCameraTable()
IsMagatsukaEncount() -> IsMagatsuka: boolean
GetShortcutLabel() -> Label: name
IsBGMChanged() -> Changed: boolean
IsModelVisible(Chara: CharaBase_C) -> IsVisible: boolean
DebugCameraOff()
GetTalkCameraOffsetTable(DevilID: integer) -> CameraOffset: ST_TalkCameraOffset
GetWantReacCardLabel() -> CardLabel: name
SetupQuizChara(QuizChara: DevilBase_C)
GetQuizGlowRadiusModify() -> Modify: number
```
