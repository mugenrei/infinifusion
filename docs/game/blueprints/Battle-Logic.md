# Blueprints: Battle / Logic

What each enemy does in its turn. The number is the enemy's AI, in the column *AI* of [the demons](../../ids/demons.md); `Seq_Nomal` is its turn and `Seq_Counter` its answer to a blow. How to change it is in [what an enemy does](../rules/battle.md#what-an-enemy-does).

How to call or watch them is under [the game's classes](../classes.md).

### BtlAI_Base_C

What every enemy's AI has in common. A demon that fights for the player on its own uses `BtlAI_p000`; a [Magatsuhi demon](../rules/battle.md#magatsuhi-demons) uses `BtlAI_e053`, whatever its own number.

`/Game/Blueprints/Battle/Logic/AI/BtlAI_Base.BtlAI_Base_C`, a kind of `Actor`.

```lua
SetStateFinish()
IsFinished() -> retValue: boolean
Seq_Counter()
Seq_Nomal()
GetBPIAICommand() -> retValue: BPI_AICommand_C
Seq_Lot()
```

### BtlAI_DemiFiendNkmBase_C

What the AIs of the demons with the Demi-fiend have in common.

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_DemiFiendNkmBase.BtlAI_DemiFiendNkmBase_C`, a kind of `BtlAI_Base_C`.

```lua
Act_FirstAttack(SkillID: integer) -> ret: boolean
Act_NkmCommn() -> ret: boolean
Act_ChoiceChohatsu()
Init()
Act_Chohatsu(chkAttr: E_ATTRIBUTE_TYPE, VaildSkill: integer, NoVaildSkill: integer, NoChkAttr: boolean) -> ret: boolean
CallActSkill_TarID(skillID: integer, inID: integer)
Act_Rate(CureChangeTimerIndex: integer)
CallActSkill_TarEnAnalyze(skillID: integer)
ChkAITempFlag(inValue: integer) -> retValue: boolean
CallActSkill_TarAI(skillID: integer)
ChkMegidoraonRate() -> rate: integer
IsValidSkill(CureChangeTimerIndex: integer, id: integer) -> SkillId: integer, IsVaild: boolean
DebugPrintArray(InStringArray: list of string) -> InStringArray: list of string
DebugPrint(InString: string)
DebugPrint_SkillList(PrintTitle: string, SkillData: list of BtlAISkillData, SkillID: integer) -> SkillData: list of BtlAISkillData
DebugPrint_ENAnalyze()
ChkCureUseSkill(SkillId: integer)
Act_ChohatuCure(CureSkillId: integer, CureChangeTimerIndex: integer) -> ret: boolean
ChkVaildAttrPLAll_ENAnalyze(Attr: E_ATTRIBUTE_TYPE) -> boolean
GetPlayerPartyNum() -> num: integer
```

### BtlAI_SatanNkmAttrBase_C

What some AIs of those who fight beside Satan have in common.

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_SatanNkmAttrBase.BtlAI_SatanNkmAttrBase_C`, a kind of `BtlAI_Base_C`.

```lua
ChkEnDebuff(DebuffNum: integer) -> retValue: boolean
ChkPlBuff(BuffNum: integer) -> retValue: boolean
SelActPtn() -> ActPtn: integer
ActShudatsu()
ActKantsu()
ActSkill(skillID: integer)
ActMakara()
ActBarrier()
ActNormal()
ActionSet()
```

### BtlAI_SatanNkmBstBase_C

What some AIs of those who fight beside Satan have in common.

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_SatanNkmBstBase.BtlAI_SatanNkmBstBase_C`, a kind of `BtlAI_Base_C`.

```lua
ActShudatasu()
ActSkill(SkillID: integer)
ActNormal()
GetPlayerNum() -> PlayerNum: integer
ActionSet()
```

### BtlAI_SatanNkmSingAllBase_C

What some AIs of those who fight beside Satan have in common.

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_SatanNkmSingAllBase.BtlAI_SatanNkmSingAllBase_C`, a kind of `BtlAI_Base_C`.

```lua
ActionSet()
```

### BtlAI_TiamatNkmBase_C

What the AIs of those who fight beside Tiamat have in common.

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_TiamatNkmBase.BtlAI_TiamatNkmBase_C`, a kind of `BtlAI_Base_C`.

```lua
GetTempFlg(index: integer) -> Value: boolean
Act Ohmaga0(SingleSkillID: integer, AllSkillID: integer)
Act Ohmaga1(SingleSkillID: integer, AllSkillID: integer)
Act Ohmaga2(SingleSkillID: integer, AllSkillID: integer)
Act Add(SingleSkillID: integer, AllSkillID: integer)
ActTsudou()
ActOhmaga()
GetTempVal(index: integer) -> Value: integer
LusterLottery() -> Boolean: boolean
SelectPattern_H() -> Pattern: integer
ChkNotTuranuku() -> Boolean: boolean
```

### BtlAI_e006_C

AI 6: Loup-garou (450).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e006.BtlAI_e006_C`, a kind of `BtlAI_Base_C`.

```lua
DebugTempViewSet()
```

### BtlAI_e007_C

AI 7: Fionn mac Cumhaill (451).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e007.BtlAI_e007_C`, a kind of `BtlAI_Base_C`.

```lua
DebugTempViewSet()
```

### BtlAI_e008_C

AI 8: Khonsu Ra (519).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e008.BtlAI_e008_C`, a kind of `BtlAI_Base_C`.

```lua
DebugTempViewSet()
BtlAI_e008_DebugDisp()
BtlAI_e008_SetSmnID() -> DoSmn: boolean
BtlAI_e008_SetActPtn()
BtlAI_e008_ActSmn()
BtlAI_e008_ActAgdin()
BtlAI_e008_ActHmon()
BtlAI_e008_ActTabiji()
BtlAI_e008_ActAkatsuki()
BtlAI_e008_SetPercBlkOrMore(ChkAttr: E_ATTRIBUTE_TYPE) -> UsePerc: integer
BtlAI_e008_SetPercWeak(ChkAttr: E_ATTRIBUTE_TYPE) -> UsePerc: integer
BtlAI_e008_ActAdd()
BtlAI_e008_SetOhmaga()
BtlAI_e008_ActOhmaga()
```

### BtlAI_e010_C

AI 10: Anubis (517).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e010.BtlAI_e010_C`, a kind of `BtlAI_Base_C`.

```lua
BtlAI_e010_DebugDisp()
BtlAI_e010_SetPercBlkOrMore(ChkAttr: E_ATTRIBUTE_TYPE) -> UsePerc: integer
```

### BtlAI_e011_C

AI 11: Chimera (812).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e011.BtlAI_e011_C`, a kind of `BtlAI_Base_C`.

```lua
DebugTempViewSet()
BtlAI_e011_DebugDisp()
BtlAI_e011_ActBasic()
BtlAI_e011_SetOhmaga()
BtlAI_e011_ActOhmaga()
BtlAI_e011_ActAdd()
```

### BtlAI_e012_C

AI 12: Hecatoncheires (813).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e012.BtlAI_e012_C`, a kind of `BtlAI_Base_C`.

```lua
DebugTempViewSet()
BtlAI_e012_DebugDisp()
BtlAI_e012_SetActPtn() -> ActPtn: integer
BtlAI_e012_ActBscHP50PercOv()
BtlAI_e012_ActBscHP50PercUn()
BtlAI_e012_SetOhmaga()
BtlAI_e012_ActOhmaga()
```

### BtlAI_e013_C

AI 13: Camael (814).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e013.BtlAI_e013_C`, a kind of `BtlAI_Base_C`.

```lua
BtlAI_e013_ActBasic_Add()
BtlAI_e013_ActHP50PercUnd()
DebugTempViewSet()
BtlAI_e013_DebugDisp()
BtlAI_e013_ChkHP50PercAct() -> RetValue: boolean
```

### BtlAI_e014_C

AI 14: Power (815).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e014.BtlAI_e014_C`, a kind of `BtlAI_Base_C`.

```lua
BtlAI_e014_ActBasic_Add()
DebugTempViewSet()
BtlAI_e014_DebugDisp()
BtlAI_e014_ChkHojoAct() -> RetValue: boolean
```

### BtlAI_e015_C

AI 15: Moloch (816).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e015.BtlAI_e015_C`, a kind of `BtlAI_Base_C`.

```lua
BtlAI_e015_ActBasic()
BtlAI_e015_ActAdd()
DebugTempViewSet()
BtlAI_e015_DebugDisp()
BtlAI_e015_ChkHP50PercAct() -> RetValue: boolean
BtlAI_e015_ChkTurnFirst()
```

### BtlAI_e016_C

AI 16: Orobas (817).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e016.BtlAI_e016_C`, a kind of `BtlAI_Base_C`.

```lua
BtlAI_e016_ActBasic()
DebugTempViewSet()
BtlAI_e016_DebugDisp()
BtlAI_e016_ChkHP50PercAct() -> RetValue: boolean
BtlAI_e016_ChkTurnFirst()
```

### BtlAI_e019_C

AI 19: Surt (454).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e019.BtlAI_e019_C`, a kind of `BtlAI_Base_C`.

```lua
Agirao()
Maharagi()
NormalAttack()
TarAI()
ExtraAct()
DecideNormalSubPattern()
DecideNormalMajorPattern()
DecideAttackFirst()
WasFireBlocked() -> Blocked: boolean
DebugTempViewSet()
```

### BtlAI_e020_C

AI 20: Ishtar (455), Ishtar (456), Ishtar (457), Ishtar (458), Ishtar (459), Ishtar (460), Ishtar (461), Ishtar (462).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e020.BtlAI_e020_C`, a kind of `BtlAI_Base_C`.

```lua
NormalAct()
NormalAttack()
TarAI()
DecideNormalMajorPattern()
CountCheck(CountIndex: integer, UseCount: integer) -> IsUse: boolean
UpdateActCount(FirstActInTurn: boolean)
UpdateCountSingle(CountIndex: integer, UseCount: integer, FirstActInTurn: boolean)
DebugTempViewSet()
```

### BtlAI_e021_C

AI 21: Arioch (463).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e021.BtlAI_e021_C`, a kind of `BtlAI_Base_C`.

```lua
NormalAct()
NormalAttack()
TarAI()
ExtraAct()
DecideNormalMajorPattern()
GetSkill243AddRate() -> Rate: integer
MyUseSkill(skillId: integer)
SelectSkill(inSkillIdArray: list of integer, inPercArray: list of integer) -> inSkillIdArray: list of integer, inPercArray: list of integer, SkillId: integer
DebugTempViewSet()
```

### BtlAI_e022_C

AI 22: Saturnus (782).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e022.BtlAI_e022_C`, a kind of `BtlAI_Base_C`.

```lua
GetTempFlg(index: integer) -> Value: boolean
SelectPattern()
ChkTsudou()
DebugTempViewSet()
PtnPress1()
PtnPress2()
GetTempVal(index: integer) -> Value: integer
GetCntOhmaga() -> Num: integer
ActTsudou()
ActOhmaga()
ActNormal()
PrintData()
```

### BtlAI_e023_C

AI 23: Flauros (818).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e023.BtlAI_e023_C`, a kind of `BtlAI_Base_C`.

```lua
BtlAI_e023_ActBasic()
DebugTempViewSet()
BtlAI_e023_DebugDisp()
BtlAI_e023_ChkHP50PercAct() -> RetValue: boolean
BtlAI_e023_ChkTurnFirst()
```

### BtlAI_e024_C

AI 24: Thoth (518).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e024.BtlAI_e024_C`, a kind of `BtlAI_Base_C`.

```lua
BtlAI_e024_DebugDisp()
BtlAI_e024_SetPercBlkOrMore(ChkAttr: E_ATTRIBUTE_TYPE) -> UsePerc: integer
```

### BtlAI_e025_C

AI 25: Koumokuten (819).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e025.BtlAI_e025_C`, a kind of `BtlAI_Base_C`.

```lua
DebugTempViewSet()
BtlAI_e025_DebugDisp()
BtlAI_e025_ActBasic1st()
BtlAI_e025_ActBasic2nd()
BtlAI_e025_ActAdd()
BtlAI_e025_ActOhmaga()
BtlAI_e025_SetOhmaga()
```

### BtlAI_e026_C

AI 26: Koumokuten (861).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e026.BtlAI_e026_C`, a kind of `BtlAI_Base_C`.

```lua
DebugTempViewSet()
BtlAI_e026_DebugDisp()
BtlAI_e026_Set1stAct()
BtlAI_e026_ActBasicPt1()
BtlAI_e026_ActBasicPt2()
BtlAI_e026_ActAdd()
BtlAI_e026_ChkOhmaga() -> RetVal: boolean
BtlAI_e026_SetOhmaga()
BtlAI_e026_ActOhmaga()
BtlAI_e026_ChkPlHojo(inHojo: E_AI_SERCH_AID) -> RetVal: boolean
BtlAI_e026_ChkSpact()
BtlAI_e026_ChkAntiPhi() -> RetVal: boolean
BtlAI_e026_ActAntiPhi()
BtlAI_e026_ChkAntiMag() -> RetVal: boolean
BtlAI_e026_ActAntiMag()
BtlAI_e026_ActAntiBoth()
```

### BtlAI_e027_C

AI 27: Decarabia (464).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e027.BtlAI_e027_C`, a kind of `BtlAI_Base_C`.

```lua
NormalAct()
TarAI()
IsDecarabiaUsedSkill(skillId: integer) -> used: boolean
IsAriokuUsedSkill(skillId: integer) -> used: boolean
```

### BtlAI_e028_C

AI 28: Shiki-Ouji (820).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e028.BtlAI_e028_C`, a kind of `BtlAI_Base_C`.

```lua
DebugTempViewSet()
BtlAI_e028_ChkVarious()
BtlAI_e028_ActBasic()
```

### BtlAI_e029_C

AI 29: King Frost (821).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e029.BtlAI_e029_C`, a kind of `BtlAI_Base_C`.

```lua
BtlAI_e029_ActBasic()
BtlAI_e029_ActAdd()
DebugTempViewSet()
BtlAI_e029_ChkDisp()
```

### BtlAI_e030_C

AI 30: Shohei Yakumo (465).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e030.BtlAI_e030_C`, a kind of `BtlAI_Base_C`.

```lua
AttackOrTaru()
NormalAttack()
TarAI()
ExtraAct()
LotNormalSubPattern(PrevPattern: integer) -> SubPattern: integer
SetTaruUsed()
DecideNormalSubPattern()
ClearNormalPatternUsed()
intToUsedFlag(num: integer) -> UsedFlag: integer
UsedFlagToInt(UsedFlag: integer) -> Num: integer
DecideNormalMajorPattern()
DebugTempViewSet()
```

### BtlAI_e031_C

AI 31: Chernobog (466).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e031.BtlAI_e031_C`, a kind of `BtlAI_Base_C`.

```lua
DebugTempViewSet()
BtlAI_e031_DebugDisp()
BtlAI_e031_TgtNoJakutai(ChkHojo: E_AI_SERCH_AID, TgtHojo: E_EFFICACY_BD)
BtlAI_e031_ActBasic()
BtlAI_e031_ActAnyaken()
BtlAI_e031_ActDokunoeki()
BtlAI_e031_ActOhmaga()
BtlAI_e031_SetOhmaga()
```

### BtlAI_e032_C

AI 32: Abdiel (467), Abdiel (564).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e032.BtlAI_e032_C`, a kind of `BtlAI_Base_C`.

```lua
DebugTempViewSet()
BtlAI_e032_DebugDisp()
BtlAI_e032_Set1stAct()
BtlAI_e032_ActRakkoh()
BtlAI_e032_ActSetsuna()
BtlAI_e032_ActPtn1()
BtlAI_e032_ActPtn2()
BtlAI_e032_ActPtn3()
BtlAI_e032_ActPtn4()
BtlAI_e032_ActAdd()
BtlAI_e032_ActOhmaga()
BtlAI_e032_SetOhmaga()
BtlAI_e032_TgtHeroPriority()
BtlAI_e032_CngSkillAnya() -> RetVal: boolean
```

### BtlAI_e033_C

AI 33: Vasuki (468).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e033.BtlAI_e033_C`, a kind of `BtlAI_Base_C`.

```lua
BtlAI_e033_ChkDisp()
BtlAI_e033_SetTempName()
BtlAI_e033_Set1stAct()
BtlAI_e033_SetActNum()
BtlAI_e033_Act1st()
BtlAI_e033_Act2nd()
BtlAI_e033_Act3rd()
BtlAI_e033_Act4th()
BtlAI_e033_ActAdd()
BtlAI_e033_CntBstNum(ChkBst: E_BAD_STATUS) -> BstNum: integer
BtlAI_e033_SetPercBst(ChkBst: E_BAD_STATUS, BasePerc: integer) -> UsePerc: integer
BtlAI_e033_SetChkFlg()
BtlAI_e033_SetOhmaga()
BtlAI_e033_ActOhmaga()
BtlAI_e033_SetPLBst()
BtlAI_e033_SetTgt()
```

### BtlAI_e034_C

AI 34: Zeus (469).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e034.BtlAI_e034_C`, a kind of `BtlAI_Base_C`.

```lua
DebugTempViewSet()
BtlAI_e034_DebugDisp()
BtlAI_e034_ActBasic()
BtlAI_e034_ActPtn1()
BtlAI_e034_ActPtn2()
BtlAI_e034_ActAdd()
BtlAI_e034_ActSinki()
BtlAI_e034_SetHP50Perc()
BtlAI_e034_SetChkFlg()
BtlAI_e034_SetOhmaga()
BtlAI_e034_ActOhmaga()
BtlAI_e034_SetOneActCnt()
BtlAI_e034_ActAnti1Act()
```

### BtlAI_e035_C

AI 35: Odin (470).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e035.BtlAI_e035_C`, a kind of `BtlAI_Base_C`.

```lua
DebugTempViewSet()
BtlAI_e035_DebugDisp()
BtlAI_e035_TgtHPminPriority()
BtlAI_e035_ActPtn1()
BtlAI_e035_ActPtn2()
BtlAI_e035_ActPtn3()
BtlAI_e035_ActPtn4()
BtlAI_e035_ActAdd()
BtlAI_e035_ActSyote()
BtlAI_e035_Set1stAct()
BtlAI_e035_SetOhmaga()
BtlAI_e035_ActOhmaga()
```

### BtlAI_e036_C

AI 36: Nuwa (520).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e036.BtlAI_e036_C`, a kind of `BtlAI_Base_C`.

```lua
NormalAct()
NormalAttack()
ExtraAct()
BtlAI_e036_Chk_Debuff(HojoLevel: integer) -> boolean
BtlAI_e036_Tgt_NoTetra()
BtlAI_e036_Tgt_NoMakra()
BtlAI_e036_Tgt_AisyoChk(attr: E_ATTRIBUTE_TYPE, percent: integer)
DecideMajorPattern()
BtlAI_e036_Tgt_AI()
AIExec()
DebugTempViewSet()
```

### BtlAI_e037_C

AI 37: Abdiel (525).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e037.BtlAI_e037_C`, a kind of `BtlAI_Base_C`.

```lua
BtlAI_e037_Tgt_NoTetra()
BtlAI_e037_Tgt_AI()
BtlAI_e037_Tgt_NoMakara()
AIExec()
NormalAct(ActPattern: integer)
DecidePattern()
ActAgibarion()
ActMudobarion()
ExtraAct()
ActNormalAttack()
ActMharagibarion()
DebugTempViewSet()
```

### BtlAI_e040_C

AI 40: Tsukuyomi (528), Tsukuyomi (540).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e040.BtlAI_e040_C`, a kind of `BtlAI_Base_C`.

```lua
BtlAI_e040_SetSmnID(JItuzoFlg: boolean)
BtlAI_e040_ChkSign() -> DoSign: boolean
UpdateMyDamage()
ActGekka()
ActInKyozo()
ActInJituzo() -> IsAlone: boolean
ActSign()
ChkBunshin() -> bunshin: boolean
ActToKyozo()
TarSmart()
TarWeak()
SkillArrayCheckAddOnceTurn(SkillID: integer, Perc: integer)
SkillArrayCheckAddPrevTurn(SkillID: integer, Perc: integer)
BtlAI_e040_ActBunsin2(ActCnt: integer, Alone: boolean)
BtlAI_e040_ActBunsin3(ActCnt: integer, Alone: boolean)
BtlAI_e040_ActBunsin4(ActCnt: integer, Alone: boolean)
BtlAI_e040_ActNormal_High()
BtlAI_e040_ActNormal_Low()
DecideActPattern() -> Pattern: integer
UpdateBunshinRate()
BtlAI_e040_ActHighSkill()
BtlAI_e040_ActLowSkill()
DebugTempViewSet()
```

### BtlAI_e041_C

AI 41: Okuninushi (822).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e041.BtlAI_e041_C`, a kind of `BtlAI_Base_C`.

```lua
DebugTempViewSet()
BtlAI_e041_DebugDisp()
BtlAI_e041_PtnLastMan()
BtlAI_e041_ActBasic_LastMan()
BtlAI_e041_ActBasic_forTeam()
BtlAI_e041_ActOhmaga()
BtlAI_e041_PtnForTeam()
BtlAI_e041_ChkBst() -> ChkBst: boolean
BtlAI_e041_ChkDiarama() -> ChkDhiarama: boolean
BtlAI_e041_ChkMedia() -> ChkMedhia: boolean
```

### BtlAI_e042_C

AI 42: Sukuna-Hikona (823).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e042.BtlAI_e042_C`, a kind of `BtlAI_Base_C`.

```lua
DebugTempViewSet()
BtlAI_e042_DebugDisp()
BtlAI_e042_ActBasic()
```

### BtlAI_e043_C

AI 43: Take-Minakata (824).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e043.BtlAI_e043_C`, a kind of `BtlAI_Base_C`.

```lua
BtlAI_e043_DebugDisp()
DebugTempViewSet()
```

### BtlAI_e044_C

AI 44: Oyamatsumi (825).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e044.BtlAI_e044_C`, a kind of `BtlAI_Base_C`.

```lua
BtlAI_e044_DebugDisp()
```

### BtlAI_e045_C

AI 45: Oyamatsumi (826).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e045.BtlAI_e045_C`, a kind of `BtlAI_Base_C`.

```lua
DebugTempViewSet()
BtlAI_e045_DebugDisp()
BtlAI_e045_ActBasic()
BtlAI_e045_ActOhmaga()
BtlAI_e045_SetActPtn() -> ActPtn: integer
BtlAI_e045_SetOhmaga()
BtlAI_e045_SetAnyData()
BtlAI_e045_ActOnce(inValue: integer)
```

### BtlAI_e047_C

AI 47: Lucifer (529).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e047.BtlAI_e047_C`, a kind of `BtlAI_Base_C`.

```lua
UseSkillTarRand(UseSkill: integer)
ActSummon()
ActSkillAttr() -> SkillId: integer
UseSkillTarWeak(UseSkill: integer)
Act Hama Mudo() -> SkillId: integer
ActAid(PatternSkill: integer)
GetResultAid(ChkNum: integer, NumAttr: list of integer, PercAttr: list of integer) -> NumAttr: list of integer, PercAttr: list of integer, Result: boolean
UseSkillTarSelf(UseSkill: integer)
UseSkillTarBst(UseSkill: integer)
ActExtra()
FirstAct()
Pattern1()
Pattern2()
Pattern3()
Pattern4()
UnderHP30Per()
CntPtn()
ChkRakusei() -> SkillID: integer
ChkHP30Per() -> Return: boolean
DebugTempViewSet_N()
```

### BtlAI_e048_C

AI 48: Hydra (432).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e048.BtlAI_e048_C`, a kind of `BtlAI_Base_C`.

```lua
BtlAI_e048_ActHP90PercOv()
BtlAI_e048_SetOhmaga()
BtlAI_e048_ActHP90PercUn()
BtlAI_e048_ActHP60PercUn()
BtlAI_e048_ActHP40PercUn()
BtlAI_e048_ActHP20PercUn()
BtlAI_e048_ActOhmaga()
DebugTempViewSet()
BtlAI_e048_DebugDisp()
BtlAI_e048_Set1stAct()
BtlAI_e048_ActAdd()
BtlAI_e048_InitHP60Perc()
```

### BtlAI_e049_C

AI 49: Nuwa (435).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e049.BtlAI_e049_C`, a kind of `BtlAI_Base_C`.

```lua
DebugTempViewSet()
```

### BtlAI_e050_C

AI 50: Lucifer (534).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e050.BtlAI_e050_C`, a kind of `BtlAI_Base_C`.

```lua
DebugTempViewSet()
BtlAI_e050_DebugDisp()
BtlAI_e050_InitTemp()
BtlAI_e050_ActBasic()
BtlAI_e050_ActGanko()
BtlAI_e050_ActAdd()
BtlAI_e050_SetBasicUseID(ActPtn: integer)
BtlAI_e050_SetGankoUseID(ActPtn: integer)
BtlAI_e050_SetGanko()
BtlAI_e050_SetCnt1Act()
BtlAI_e050_SelAct() -> SelNum: integer
BtlAI_e050_ChkActNum() -> NowAct: integer
```

### BtlAI_e051_C

AI 51: Lucifer (535).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e051.BtlAI_e051_C`, a kind of `BtlAI_Base_C`.

```lua
GetResultAid(ChkNum: integer, NumAttr: list of integer, PercAttr: list of integer) -> NumAttr: list of integer, PercAttr: list of integer, Result: boolean
DebugTempViewSet()
ActSummon()
InitTemp()
UseSkillTarRand(UseSkill: integer)
UseSkillTarWeak(UseSkill: integer)
UseSkillTarBst(UseSkill: integer)
UseSkillTarSmart(UseSkill: integer)
ActSkillAttr() -> SkillId: integer
ActAid()
ActExtra()
Pattern1()
Pattern2()
Pattern3()
Pattern4()
SelKgykOrTntr()
Pattern5()
SetPtn()
ChkHPHalf() -> Return: boolean
```

### BtlAI_e052_C

AI 52: Girimekhala (827).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e052.BtlAI_e052_C`, a kind of `BtlAI_Base_C`.

```lua
DebugTempViewSet()
BtlAI_e052_DebugDisp()
BtlAI_e052_ActBasic1st()
BtlAI_e052_ActBasic2nd()
BtlAI_e052_ActHP80PerOv()
BtlAI_e052_ActHP80PerUn()
BtlAI_e052_ActHP40PerUn()
BtlAI_e052_ActAdd()
BtlAI_e052_ActOhmaga()
BtlAI_e052_UseMhrknd()
BtlAI_e052_UseTntrf()
BtlAI_e052_SetOhmaga()
BtlAI_e052_Act1stTurn()
```

### BtlAI_e054_C

AI 54: Arahabaki (828).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e054.BtlAI_e054_C`, a kind of `BtlAI_Base_C`.

```lua
DebugTempViewSet_old()
BtlAI_e054_DebugDisp()
BtlAI_e054_ActSmn()
BtlAI_e054_ActOtomo()
BtlAI_e054_SelDonam()
BtlAI_e054_ActSolo()
BtlAI_e054_SetOhmaga()
BtlAI_e054_ActOhmaga()
BtlAI_e054_ActRndmiz()
DebugTempViewSet()
SelectAction()
GetSummonNum() -> FlagNum: integer, ShokanNum: integer
ChkOhmaga() -> retValue: boolean
TempValGet(TempValIndex: integer) -> ValNum: integer
UseSkillTarRand(UseSkill: integer)
UseSkillTarID(SkillID: integer, TarID: integer)
ActWithOtomo()
ActUseOhmaga()
ActSummon()
Act No Otomo()
```

### BtlAI_e055_C

AI 55: the common demons.

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e055.BtlAI_e055_C`, a kind of `BtlAI_Base_C`.

```lua
TarAttack(id: integer)
```

### BtlAI_e056_C

AI 56: Moloch (584), Sui-Ki (850).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e056.BtlAI_e056_C`, a kind of `BtlAI_Base_C`.

```lua
BtlAI_e056_DebugDisp()
```

### BtlAI_e057_C

AI 57: Kin-Ki (851).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e057.BtlAI_e057_C`, a kind of `BtlAI_Base_C`.

```lua
BtlAI_e057_DebugDisp()
```

### BtlAI_e058_C

AI 58: Fuu-Ki (852).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e058.BtlAI_e058_C`, a kind of `BtlAI_Base_C`.

```lua
BtlAI_e058_DebugDisp()
```

### BtlAI_e059_C

AI 59: Ongyo-Ki (853).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e059.BtlAI_e059_C`, a kind of `BtlAI_Base_C`.

```lua
BtlAI_e059_DebugDisp()
```

### BtlAI_e060_C

AI 60: Daisoujou (588), Asura (829).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e060.BtlAI_e060_C`, a kind of `BtlAI_Base_C`.

```lua
DebugTempViewSet()
BtlAI_e060_DebugDisp()
BtlAI_e060_ChkDebuff() -> DebuffNum: integer
BtlAI_e060_ActBasic()
BtlAI_e060_ActDknd()
BtlAI_e060_ActKasin()
BtlAI_e060_SetChkFlg()
BtlAI_e060_ActHPOnce()
BtlAI_e060_ActOhmaga()
```

### BtlAI_e061_C

AI 61: Mithras (830).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e061.BtlAI_e061_C`, a kind of `BtlAI_Base_C`.

```lua
DebugTempViewSet()
BtlAI_e061_DebugDisp()
BtlAI_e061_ChkBuff() -> BuffNum: integer
BtlAI_e061_ActBasic()
BtlAI_e060_ActDkj()
BtlAI_e061_ActConcent()
BtlAI_e061_SetChkFlg()
BtlAI_e061_ActHPOnce()
BtlAI_e061_ActOhmaga()
```

### BtlAI_e062_C

AI 62: Amon (831).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e062.BtlAI_e062_C`, a kind of `BtlAI_Base_C`.

```lua
DebugTempViewSet()
BtlAI_e062_DebugDisp()
BtlAI_e062_CngNmlAtk()
BtlAI_e062_CngSklAtk()
BtlAI_e062_ActPtn1()
BtlAI_e062_ActPtn2()
BtlAI_e062_ActOhmaga()
BtlAI_e062_SetChkFlg()
BtlAI_e062_ActPress1()
BtlAI_e062_ActMgfr()
```

### BtlAI_e063_C

AI 63: Abaddon (832).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e063.BtlAI_e063_C`, a kind of `BtlAI_Base_C`.

```lua
DebugTempViewSet()
BtlAI_e063_DebugDisp()
BtlAI_e063_Set1stAct()
BtlAI_e063_ActBasic()
BtlAI_e063_ActAdd()
BtlAI_e063_ActMeikai()
BtlAI_e063_ActOhmaga()
BtlAI_e063_SetOhmaga()
BtlAI_e063_ActOnceHP()
BtlAI_e063_ActNmlAtk()
BtlAI_e063_ActSklAtk()
```

### BtlAI_e064_C

AI 64: Fionn mac Cumhaill (833).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e064.BtlAI_e064_C`, a kind of `BtlAI_Base_C`.

```lua
DebugTempViewSet()
BtlAI_e064_DebugDisp()
BtlAI_e064_SetCntAct()
BtlAI_e064_ActPtnA()
BtlAI_e064_ActPtnB()
BtlAI_e064_ActPtnC()
BtlAI_e064_ActPtnD()
BtlAI_e064_ActAdd()
BtlAI_e064_SetOhmaga()
BtlAI_e064_ActOhmaga()
BtlAI_e064_YoroiOrZetu() -> UseSkill: integer
BtlAI_e064_KsmOrDeath() -> UseSkill: integer
```

### BtlAI_e065_C

AI 65: Surt (587), Uriel (834).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e065.BtlAI_e065_C`, a kind of `BtlAI_Base_C`.

```lua
DebugTempViewSet()
BtlAI_e065_DebugDisp()
BtlAI_e065_SetAllAtk()
BtlAI_e065_SetFlgOff()
BtlAI_e065_SetPerc()
BtlAI_e065_ActAllAtk()
BtlAI_e065_ActSoloAtk()
BtlAI_e065_TgtWeakPriority()
BtlAI_e065_ActLastStand()
BtlAI_e065_ChkEnNum()
BtlAI_e065_ChkMyHP()
BtlAI_e065_SetOhmaga()
```

### BtlAI_e067_C

AI 67: Lahmu (452).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e067.BtlAI_e067_C`, a kind of `BtlAI_Base_C`.

```lua
DebugTempViewSet()
```

### BtlAI_e068_C

AI 68: Matador (581), Raphael (835).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e068.BtlAI_e068_C`, a kind of `BtlAI_Base_C`.

```lua
DebugTempViewSet()
BtlAI_e068_DebugDisp()
BtlAI_e068_SetAllAtk()
BtlAI_e068_SetFlgOff()
BtlAI_e068_SetPerc()
BtlAI_e068_ActAllAtk()
BtlAI_e068_ActSoloAtk()
BtlAI_e068_TgtWeakPriority()
BtlAI_e068_ActLastStand()
BtlAI_e068_ChkEnNum()
BtlAI_e068_ChkMyHP()
BtlAI_e068_ChkEnBst()
BtlAI_e068_ActPatra()
BtlAI_e068_SetOhmaga()
```

### BtlAI_e069_C

AI 69: Lahmu (453).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e069.BtlAI_e069_C`, a kind of `BtlAI_Base_C`.

```lua
NormalAttack()
TarAI()
ExtraAct()
LotNormalSubPattern(PrevPattern: integer) -> SubPattern: integer
DebugTempViewSet()
```

### BtlAI_e070_C

AI 70: Gabriel (836).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e070.BtlAI_e070_C`, a kind of `BtlAI_Base_C`.

```lua
DebugTempViewSet()
BtlAI_e070_DebugDisp()
BtlAI_e070_SetAllAtk()
BtlAI_e070_SetFlgOff()
BtlAI_e070_SetPerc()
BtlAI_e070_ActAllAtk()
BtlAI_e070_ActSoloAtk()
BtlAI_e070_TgtWeakPriority()
BtlAI_e070_ActLastStand()
BtlAI_e070_ChkEnNum()
BtlAI_e070_ChkMyHP()
BtlAI_e070_SetOhmaga()
```

### BtlAI_e071_C

AI 71: Zeus (838).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e071.BtlAI_e071_C`, a kind of `BtlAI_Base_C`.

```lua
BtlAI_e071_ChkDisp()
BtlAI_e071_ActBasic()
BtlAI_e071_ActPtn1()
BtlAI_e071_ActPtn2()
BtlAI_e071_ActPtn3()
BtlAI_e071_ActPtn4()
BtlAI_e071_ActPtn5()
BtlAI_e071_ActPtn6()
BtlAI_e071_ActAdd()
BtlAI_e071_SetChkFlg()
BtlAI_e071_SetOhmaga()
BtlAI_e071_ActOhmaga()
BtlAI_e071_CntOverBlock()
BtlAI_e071_SetAntiDebuff()
BtlAI_e071_ActAnti1Act()
BtlAI_e071_ActAntiDebuff()
BtlAI_e071_ActHP80Perc()
DebugTempViewSet()
```

### BtlAI_e072_C

AI 72: Trumpeter (585), Huang Long (839).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e072.BtlAI_e072_C`, a kind of `BtlAI_Base_C`.

```lua
DebugTempViewSet()
BtlAI_e072_DebugDisp()
BtlAI_e072_Set1stAct()
BtlAI_e072_ActSmn(SmnNum: integer)
BtlAI_e072_ActBotti()
BtlAI_e072_ActOtomo()
BtlAI_e072_SetOhmaga()
BtlAI_e072_SetSmnID(FlgOperate: boolean)
BtlAI_e072_ChkSameID()
```

### BtlAI_e073_C

AI 73: Mother Harlot (586), Qing Long (846).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e073.BtlAI_e073_C`, a kind of `BtlAI_Base_C`.

```lua
BtlAI_e073_ActBasic()
BtlAI_e073_ActOhmaga()
BtlAI_e073_SetOhmaga()
```

### BtlAI_e074_C

AI 74: Belphegor (589), Zhuque (847).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e074.BtlAI_e074_C`, a kind of `BtlAI_Base_C`.

```lua
BtlAI_e074_ActBasic()
BtlAI_e074_ActOhmaga()
BtlAI_e074_SetOhmaga()
```

### BtlAI_e075_C

AI 75: Baihu (848).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e075.BtlAI_e075_C`, a kind of `BtlAI_Base_C`.

```lua
BtlAI_e075_ActBasic()
BtlAI_e075_ActOhmaga()
BtlAI_e075_SetOhmaga()
```

### BtlAI_e076_C

AI 76: Beelzebub (591), Xuanwu (849).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e076.BtlAI_e076_C`, a kind of `BtlAI_Base_C`.

```lua
BtlAI_e076_ActBasic()
BtlAI_e076_ActOhmaga()
BtlAI_e076_SetOhmaga()
```

### BtlAI_e077_C

AI 77: Sukuna-Hikona (592), Jikokuten (862).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e077.BtlAI_e077_C`, a kind of `BtlAI_Base_C`.

```lua
DebugTempViewSet()
BtlAI_e077_DebugDisp()
BtlAI_e077_Set1stAct()
BtlAI_e077_ActBasicPt1()
BtlAI_e077_ActBasicPt2()
BtlAI_e077_ActAdd()
BtlAI_e077_ChkOhmaga() -> RetVal: boolean
BtlAI_e077_SetOhmaga()
BtlAI_e077_ActOhmaga()
BtlAI_e077_ChkPlHojo() -> RetVal: boolean
BtlAI_e077_ChkSpact()
BtlAI_e077_ChkAntiPhi() -> RetVal: boolean
BtlAI_e077_ChkAntiMag() -> RetVal: boolean
BtlAI_e077_ActAntiPhi()
BtlAI_e077_ActAntiMag()
BtlAI_e077_ActAntiBoth()
```

### BtlAI_e078_C

AI 78: Kaya-no-Hime (641), Bishamonten (863).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e078.BtlAI_e078_C`, a kind of `BtlAI_Base_C`.

```lua
DebugTempViewSet()
BtlAI_e078_DebugDisp()
BtlAI_e078_Set1stAct()
BtlAI_e078_ActBasicPt1()
BtlAI_e078_ActBasicPt2()
BtlAI_e078_ActAdd()
BtlAI_e078_ChkOhmaga() -> RetVal: boolean
BtlAI_e078_SetOhmaga()
BtlAI_e078_ActOhmaga()
BtlAI_e078_ChkEnHojo() -> RetVal: boolean
BtlAI_e078_ChkSpact()
BtlAI_e078_ChkAntiPhi() -> RetVal: boolean
BtlAI_e078_ActAntiPhi()
BtlAI_e078_ChkAntiMag() -> RetVal: boolean
BtlAI_e078_ActAntiMag()
BtlAI_e078_ActAntiBoth()
```

### BtlAI_e079_C

AI 79: Jikokuten (858).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e079.BtlAI_e079_C`, a kind of `BtlAI_Base_C`.

```lua
DebugTempViewSet()
BtlAI_e079_DebugDisp()
BtlAI_e079_ActBasic1st()
BtlAI_e079_ActBasic2nd()
BtlAI_e079_ActAdd()
BtlAI_e079_ActOhmaga()
BtlAI_e079_SetOhmaga()
```

### BtlAI_e080_C

AI 80: Pazuzu (801).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e080.BtlAI_e080_C`, a kind of `BtlAI_Base_C`.

```lua
BtlAI_e080_ActBasic()
BtlAI_e080_ActAdd()
DebugTempViewSet()
BtlAI_e080_DebugDisp()
BtlAI_e080_ActOhmaga()
BtlAI_e080_SetOhmaga()
```

### BtlAI_e081_C

AI 81: Jatayu (802).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e081.BtlAI_e081_C`, a kind of `BtlAI_Base_C`.

```lua
BtlAI_e081_Act1st()
BtlAI_e081_ActBasic()
BtlAI_e081_ActAdd()
BtlAI_e081_DebugDisp()
BtlAI_e081_ActOhmaga()
BtlAI_e081_SetOhmaga()
DebugTempViewSet()
```

### BtlAI_e082_C

AI 82: Anahita (803).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e082.BtlAI_e082_C`, a kind of `BtlAI_Base_C`.

```lua
BtlAI_e082_ActBasic()
BtlAI_e082_ActAdd()
BtlAI_e082_SetOhmaga()
DebugTempViewSet()
BtlAI_e082_DebugDisp()
BtlAI_e082_ActOhmaga()
```

### BtlAI_e085_C

AI 85: Belphegor (804).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e085.BtlAI_e085_C`, a kind of `BtlAI_Base_C`.

```lua
BtlAI_e085_ActBasic()
BtlAI_e085_SetOhmaga()
BtlAI_e085_ActNmlAtk()
DebugTempViewSet()
BtlAI_e085_DebugDisp()
```

### BtlAI_e086_C

AI 86: Zouchouten (805).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e086.BtlAI_e086_C`, a kind of `BtlAI_Base_C`.

```lua
DebugTempViewSet()
BtlAI_e086_DebugDisp()
BtlAI_e086_ActBasic1st()
BtlAI_e086_ActBasic2nd()
BtlAI_e086_ActAdd()
BtlAI_e086_ActOhmaga()
BtlAI_e086_SetOhmaga()
```

### BtlAI_e087_C

AI 87: Zouchouten (860).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e087.BtlAI_e087_C`, a kind of `BtlAI_Base_C`.

```lua
DebugTempViewSet()
BtlAI_e087_DebugDisp()
BtlAI_e087_Set1stAct()
BtlAI_e087_ActBasicPt1()
BtlAI_e087_ActBasicPt2()
BtlAI_e087_ActAdd()
BtlAI_e087_ChkOhmaga() -> RetVal: boolean
BtlAI_e087_SetOhmaga()
BtlAI_e087_ActOhmaga()
BtlAI_e087_ChkEnHojo() -> RetVal: boolean
BtlAI_e087_ChkSpact()
BtlAI_e087_ChkAntiPhi() -> RetVal: boolean
BtlAI_e087_ActAntiPhi()
BtlAI_e087_ChkAntiMag() -> RetVal: boolean
BtlAI_e087_ActAntiMag()
BtlAI_e087_ActAntiBoth()
```

### BtlAI_e090_C

AI 90: Thunderbird (808).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e090.BtlAI_e090_C`, a kind of `BtlAI_Base_C`.

```lua
DebugTempViewSet()
BtlAI_e090_DebugDisp()
BtlAI_e090_ActBasic()
BtlAI_e090_ActAdd()
BtlAI_e090_ActOhmaga()
BtlAI_e090_ActConcent()
BtlAI_e090_SetOhmaga()
```

### BtlAI_e091_C

AI 91: Kumbhanda (809).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e091.BtlAI_e091_C`, a kind of `BtlAI_Base_C`.

```lua
BtlAI_e091_Act1st()
BtlAI_e091_ActBasic()
BtlAI_e091_ActOhmaga()
BtlAI_e091_SetOhmaga()
DebugTempViewSet()
BtlAI_e091_DebugDisp()
```

### BtlAI_e092_C

AI 92: Loki (810).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e092.BtlAI_e092_C`, a kind of `BtlAI_Base_C`.

```lua
BtlAI_e092_ActBasic()
BtlAI_e092_ActOhmaga()
BtlAI_e092_SetOhmaga()
DebugTempViewSet()
BtlAI_e092_DebugDisp()
```

### BtlAI_e093_C

AI 93: Baal (837).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e093.BtlAI_e093_C`, a kind of `BtlAI_Base_C`.

```lua
DebugTempViewSet()
BtlAI_e093_DebugDisp()
BtlAI_e093_CngTentr()
BtlAI_e093_CngSkkj()
BtlAI_e093_ActPtn1()
BtlAI_e093_ActPtn2()
BtlAI_e093_ActPtn3()
BtlAI_e093_ActPtn4()
BtlAI_e093_ActAdd()
BtlAI_e093_ActBreak()
BtlAI_e093_ActOhmaga()
BtlAI_e093_SetActPtn() -> ActPtn: integer
BtlAI_e093_SetOhmaga()
BtlAI_e093_ActPress1()
```

### BtlAI_e094_C

AI 94: Belial (840).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e094.BtlAI_e094_C`, a kind of `BtlAI_Base_C`.

```lua
DebugTempViewSet()
BtlAI_e094_ChkDisp()
BtlAI_e094_Set1stAct()
BtlAI_e094_ActBasic()
BtlAI_e094_ActMhrgbr()
BtlAI_e094_ActRndmiz()
BtlAI_e094_ActJigoku()
BtlAI_e094_ActCharge()
BtlAI_e094_SetOhmaga()
BtlAI_e094_ActOhmaga()
```

### BtlAI_e095_C

AI 95: Michael (841).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e095.BtlAI_e095_C`, a kind of `BtlAI_Base_C`.

```lua
BtlAI_e095_DebugDisp()
BtlAI_e095_ChkRefOrAbs() -> boolean
BtlAI_e095_ActPtn1()
BtlAI_e095_ActPtn2()
BtlAI_e095_ActPtn3()
BtlAI_e095_ActPtn4()
BtlAI_e095_SetActPtn()
BtlAI_e095_SetChkFlg()
BtlAI_e095_SetOhmaga()
BtlAI_e095_ActOhmaga()
BtlAI_e095_ActMgdron()
DebugTempViewSet()
```

### BtlAI_e096_C

AI 96: Maria (842).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e096.BtlAI_e096_C`, a kind of `BtlAI_Base_C`.

```lua
BtlAI_e096_CheckBst() -> ChkBst: boolean
BtlAI_e096_SelectAtkSkill() -> SkillId: integer, Index: integer
BtlAI_e096_SkillList(Index: integer) -> SkillId: integer, Perc: integer
AddActCnt()
CheckTempFlag(inValue: integer) -> retValue: boolean
SetTempFlag(IsOn: boolean, inValue: integer)
DebugTempViewSet()
```

### BtlAI_e097_C

AI 97: Danu (843).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e097.BtlAI_e097_C`, a kind of `BtlAI_Base_C`.

```lua
BtlAIe097_SetActionType()
BtlAIe097_SetThinkingType() -> Type: integer
BtlAIe097_Act(IsHp50Less: boolean)
BtlAIe097_DebugTempViewSet()
BtlAIe097_ChkNkmHp100() -> ret: boolean
ThinkType_Summon(IsHp50Less: boolean)
ThinkType_Madoromi()
ThinkType_Angry()
ThinkType_Cure()
GetSkillList(IsHp50Less: boolean) -> SkillList: list of BtlAISkillData
```

### BtlAI_e098_C

AI 98: Inanna (844).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e098.BtlAI_e098_C`, a kind of `BtlAI_Base_C`.

```lua
BtlAIe098_SelectSkill() -> SkillId: integer
BtlAIe098_ChkAishoRate(PlayerNum: integer, attr: E_ATTRIBUTE_TYPE) -> ret: integer
BtlAIe098_UpdateAttrBlockCnt()
BtlAIe098_GetPLCnt() -> Cnt: integer
BtlAIe098_DebugTempViewSet()
```

### BtlAI_e099_C

AI 99: Shiva (845).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e099.BtlAI_e099_C`, a kind of `BtlAI_Base_C`.

```lua
DebugTempViewSet()
BtlAI_e099_DebugDisp()
BtlAI_e099_SetOneActCnt()
BtlAI_e099_ActBasic()
BtlAI_e099_ActPtn1()
BtlAI_e099_ActPtn2()
BtlAI_e099_ActAdd()
BtlAI_e099_ActPtn3()
BtlAI_e099_ActDonam()
BtlAI_e099_SetChkFlg()
BtlAI_e099_SetOhmaga()
BtlAI_e099_ActOhmaga()
BtlAI_e099_ActSmn()
BtlAI_e099_ActTndv()
BtlAI_e099_SetSmn(SmnNum: integer)
BtlAI_e099_CntSmn()
BtlAI_e099_SetActPtn() -> ActPtn: integer
BtlAI_e099_SetNoUseSkill()
BtlAI_e099_ChkNoUseSkill()
BtlAI_e099_IniOtomoFlg()
BtlAI_e099_ActTouki()
```

### BtlAI_e100_C

AI 100: Bishamonten (859).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e100.BtlAI_e100_C`, a kind of `BtlAI_Base_C`.

```lua
DebugTempViewSet()
BtlAI_e100_DebugDisp()
BtlAI_e100_ActBasic1st()
BtlAI_e100_ActBasic2nd()
BtlAI_e100_ActAdd()
BtlAI_e100_ActOhmaga()
BtlAI_e100_SetOhmaga()
```

### BtlAI_e101_C

AI 101: Melchizedek (471), Melchizedek (476).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e101.BtlAI_e101_C`, a kind of `BtlAI_Base_C`.

```lua
Btl_AI_e035_Chk_HojoOver(inValue: integer) -> RetValue: boolean
SmnPosDvl(ChkID: integer)
```

### BtlAI_e102_C

AI 102: Sraosha (472).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e102.BtlAI_e102_C`, a kind of `BtlAI_Base_C`.

```lua
Btl_AI_e035_Chk_HojoOver(inValue: integer) -> RetValue: boolean
```

### BtlAI_e103_C

AI 103: Alilat (473).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e103.BtlAI_e103_C`, a kind of `BtlAI_Base_C`.

```lua
BtlAI_e103_DebugDisp()
```

### BtlAI_e104_C

AI 104: Flauros (474).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e104.BtlAI_e104_C`, a kind of `BtlAI_Base_C`.

```lua
BtlAI_e104_ChkDisp()
```

### BtlAI_e105_C

AI 105: Ose (475).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e105.BtlAI_e105_C`, a kind of `BtlAI_Base_C`.

```lua
BtlAI_e105_DebugDisp()
```

### BtlAI_e106_C

AI 106: Khonsu (516).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e106.BtlAI_e106_C`, a kind of `BtlAI_Base_C`.

```lua
DebugTempViewSet()
BtlAI_e106_DebugDisp()
BtlAI_e106_ChkActPtn()
BtlAI_e106_SetAtrPerc(attr: E_ATTRIBUTE_TYPE) -> UsePerc: integer
BtlAI_e106_ActPtn1()
BtlAI_e106_ActPtn2()
BtlAI_e106_ActAdd()
BtlAI_e106_SetOhmaga()
BtlAI_e106_ActOhmaga()
```

### BtlAI_e107_C

AI 107: Qing Long (854).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e107.BtlAI_e107_C`, a kind of `BtlAI_Base_C`.

```lua
DebugTempViewSet()
BtlAI_e107_DebugDisp()
BtlAI_e107_ActBasic()
BtlAI_e107_ActAdd()
BtlAI_e107_ActOhmaga()
BtlAI_e107_ActMhtrnd()
BtlAI_e107_SetOhmaga()
```

### BtlAI_e108_C

AI 108: Zhuque (855).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e108.BtlAI_e108_C`, a kind of `BtlAI_Base_C`.

```lua
DebugTempViewSet()
BtlAI_e108_DebugDisp()
BtlAI_e108_ActBasic()
BtlAI_e108_ActAdd()
BtlAI_e108_ActOhmaga()
BtlAI_e108_ActMhsknd()
BtlAI_e108_SetOhmaga()
BtlAI_e108_ActDknd()
```

### BtlAI_e109_C

AI 109: Baihu (856).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e109.BtlAI_e109_C`, a kind of `BtlAI_Base_C`.

```lua
DebugTempViewSet()
BtlAI_e109_DebugDisp()
BtlAI_e109_ActBasic()
BtlAI_e109_ActAdd()
BtlAI_e109_ActOhmaga()
BtlAI_e109_SetOhmaga()
```

### BtlAI_e110_C

AI 110: Xuanwu (857).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e110.BtlAI_e110_C`, a kind of `BtlAI_Base_C`.

```lua
DebugTempViewSet()
BtlAI_e110_DebugDisp()
BtlAI_e110_ActBasic()
BtlAI_e110_ActAdd()
BtlAI_e110_ActOhmaga()
BtlAI_e110_ActRkkj()
BtlAI_e110_SetOhmaga()
```

### BtlAI_e111_C

AI 111: Lucifer (537).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e111.BtlAI_e111_C`, a kind of `BtlAI_Base_C`.

```lua
ActSummon()
GetResultAid(ChkNum: integer, NumAttr: list of integer, PercAttr: list of integer) -> NumAttr: list of integer, PercAttr: list of integer, Result: boolean
CntPtn()
ChkRakusei() -> SkillID: integer
ChkHP30Per() -> Return: boolean
DebugTempViewSet()
ActSkillAttr() -> SkillId: integer
Act Hama Mudo() -> SkillId: integer
UseSkillTarRand(UseSkill: integer)
UseSkillTarWeak(UseSkill: integer)
UseSkillTarSelf(UseSkill: integer)
UseSkillTarBst(UseSkill: integer)
ActAid(PatternSkill: integer)
ActExtra()
FirstAct()
Pattern1()
Pattern2()
Pattern3()
Pattern4()
UnderHP30Per()
```

### BtlAI_e113_C

AI 113, which no enemy has.

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e113.BtlAI_e113_C`, a kind of `BtlAI_Base_C`.

```lua
BtlAI_e113_ActAddAtk()
```

### BtlAI_e114_C

AI 114: Ganesha (871).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e114.BtlAI_e114_C`, a kind of `BtlAI_Base_C`.

```lua
BtlAI_e114_ActBasic()
BtlAI_e114_ActAdd()
BtlAI_e114_ActDonam()
BtlAI_e114_ActDekaja()
BtlAI_e114_ActOhmaga()
BtlAI_e114_ActSmn()
BtlAI_e114_SetActPtn() -> ActPtn: integer
BtlAI_e114_CntSmn()
BtlAI_e114_CntEnNum() -> EnNum: integer
```

### BtlAI_e115_C

AI 115: Kali (872).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e115.BtlAI_e115_C`, a kind of `BtlAI_Base_C`.

```lua
BtlAI_e115_ActBasic()
BtlAI_e115_ActAdd()
BtlAI_e115_ActDonam()
BtlAI_e115_ActDekaja()
BtlAI_e115_ActOhmaga()
BtlAI_e115_ActSmn()
BtlAI_e115_SetActPtn() -> ActPtn: integer
BtlAI_e115_CntSmn()
BtlAI_e115_CntEnNum() -> EnNum: integer
```

### BtlAI_e116_C

AI 116: Dakini (873).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e116.BtlAI_e116_C`, a kind of `BtlAI_Base_C`.

```lua
BtlAI_e116_ActBasic()
BtlAI_e116_ActAdd()
BtlAI_e116_ActDonam()
BtlAI_e116_ActDekunda()
BtlAI_e116_ActOhmaga()
BtlAI_e116_ActSmn()
BtlAI_e116_SetActPtn() -> ActPtn: integer
BtlAI_e116_CntSmn()
BtlAI_e116_CntEnNum() -> EnNum: integer
```

### BtlAI_e117_C

AI 117: Ananta (874).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e117.BtlAI_e117_C`, a kind of `BtlAI_Base_C`.

```lua
BtlAI_e117_ActBasic()
BtlAI_e117_ActAdd()
BtlAI_e117_ActDonam()
BtlAI_e117_ActDekunda()
BtlAI_e117_ActOhmaga()
BtlAI_e117_ActSmn()
BtlAI_e117_SetActPtn() -> ActPtn: integer
BtlAI_e117_CntSmn()
BtlAI_e117_CntEnNum() -> EnNum: integer
```

### BtlAI_e118_C

AI 118: Parvati (875).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e118.BtlAI_e118_C`, a kind of `BtlAI_Base_C`.

```lua
BtlAI_e118_ActBasic()
BtlAI_e118_ActAdd()
BtlAI_e118_ActDonam()
BtlAI_e118_ActDekunda()
BtlAI_e118_ActOhmaga()
BtlAI_e118_ActSmn()
BtlAI_e118_SetActPtn() -> ActPtn: integer
BtlAI_e118_CntSmn()
BtlAI_e118_CntEnNum() -> EnNum: integer
```

### BtlAI_e119_C

AI 119: Amanozako (876).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e119.BtlAI_e119_C`, a kind of `BtlAI_Base_C`.

```lua
DebugTempViewSet()
BtlAI_e119_DebugDisp()
BtlAI_e119_ActBasic()
BtlAI_e119_ActAdd()
BtlAI_e119_ActNmlAtk()
BtlAI_e119_ActOhmaga()
BtlAI_e119_ActDiarama()
BtlAI_e119_SetOhmaga()
BtlAI_e119_ActMakara()
BtlAI_e119_ActOnceHP()
BtlAI_e119_ChkDiaMaka()
BtlAI_e119_ChkActOnce() -> RetValue: boolean
```

### BtlAI_e120_C

AI 120: Zaou-Gongen (877).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e120.BtlAI_e120_C`, a kind of `BtlAI_Base_C`.

```lua
DebugTempViewSet()
BtlAI_e120_DebugDisp()
BtlAI_e120_ActBasicWithKRM()
BtlAI_e120_ActHPOrLess()
BtlAI_e120_ActBasicNoKRM()
BtlAI_e120_ActAdd()
BtlAI_e120_ActFunnu()
BtlAI_e120_ActTouki()
BtlAI_e120_ActOhmaga()
BtlAI_e120_SetOhmaga()
BtlAI_e120_PtnDeadKurama()
```

### BtlAI_e121_C

AI 121: Horus (864).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e121.BtlAI_e121_C`, a kind of `BtlAI_Base_C`.

```lua
ActAttack()
ActSkill(SkillId: integer)
BtlAIe121_ChkSukukaja(Correction: integer) -> skillId: integer
BtlAIe121_GetSukukajaPerc(Correct: integer) -> Perc: integer
BtlAIe121_GetMahaSukuPerc(Correct: integer) -> Perc: integer
BtlAIe121_SetActionType()
BtlAIe121_ExtraAction()
BtlAIe121_SetNormalActType()
BtlAIe121_NormalAct(SkillList: list of integer, SkillPerc: list of integer, SukuCorrection: integer, FirstSkillId: integer, FirstSkillUseFlag: integer) -> SkillList: list of integer, SkillPerc: list of integer
DebugTempViewSet()
```

### BtlAI_e122_C

AI 122: Seth (870).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e122.BtlAI_e122_C`, a kind of `BtlAI_Base_C`.

```lua
NormalAct()
Kuruikamituki()
Mahazio()
NormalAttack()
TarAI()
ExtraAct()
DecideNormalSubPattern()
DecideNormalMajorPattern()
DecideAttackFirst()
WasFireBlocked() -> Blocked: boolean
DebugTempViewSet()
```

### BtlAI_e123_C

AI 123: Mandrake (885).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e123.BtlAI_e123_C`, a kind of `BtlAI_Base_C`.

```lua
BtlAIe123_SkillList(Index: integer) -> SkillId: integer, Perc: integer
BtlAI123_SelectSkill() -> SkillId: integer
```

### BtlAI_e124_C

AI 124: Jack-o'-Lantern (886).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e124.BtlAI_e124_C`, a kind of `BtlAI_Base_C`.

```lua
BtlAIe124_SkillList(index: integer) -> SkillId: integer, Perc: integer
BtlAI124_SelectSkill() -> SkillId: integer
```

### BtlAI_e125_C

AI 125: Jack Frost (887).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e125.BtlAI_e125_C`, a kind of `BtlAI_Base_C`.

```lua
BtlAIe125_SkillList(Index: integer) -> SkillId: integer, Perc: integer
BtlAI125_SelectSkill() -> SkillId: integer
```

### BtlAI_e126_C

AI 126: Matador (921).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e126.BtlAI_e126_C`, a kind of `BtlAI_Base_C`.

```lua
NormalSkillSelect()
ActType_Normal()
ActType_Oomagatoki()
ActType_NextOomagatoki()
ActType_FirstAtk()
SetActionType()
CallActSkill(SkillId: integer)
CallActAttack()
SetNormalAct()
SetNormalActSkillType(Type1_Perc: integer, Type2_Perc: integer, Type3_Perc: integer) -> Type: integer
ExtraAct()
NormalAct(Type: integer)
SetAttackFirst()
DebugTempViewSet()
```

### BtlAI_e127_C

AI 127: Daisoujou (922).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e127.BtlAI_e127_C`, a kind of `BtlAI_Base_C`.

```lua
CallActSkill(SkillId: integer)
CallActAttack()
GetChangeNormalAtk() -> SkillId: integer
SetActionType()
ActType_FirstAttack()
ActType_NextOomagatoki()
ActType_Oomagatoki()
ActType_Normal()
Check3TrunUse(TrunCount: integer)
ExtraAct()
SetNormalAtkType()
SetSwitchNormalAtk()
DebugTempViewSet()
```

### BtlAI_e128_C

AI 128: Hell Biker (923).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e128.BtlAI_e128_C`, a kind of `BtlAI_Base_C`.

```lua
SetActType()
ActType_FirstAttack()
ActType_NextOomagatoki()
ActType_Oomagatoki()
ActType_Normal()
ExtraAct()
CallActSkill(SkillId: integer)
CallActAttack()
SetNormalActType()
SetSwitchNormalAtk()
GetChangeRate_Tentarahu() -> rate: integer
GetChangeRate_Dekunda() -> Rate: integer
DebugTempViewSet()
```

### BtlAI_e129_C

AI 129: White Rider (924).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e129.BtlAI_e129_C`, a kind of `BtlAI_Base_C`.

```lua
SetActType()
ActType_FirstAttack()
ActType_NextOomagatoki()
ActType_Oomagatoki()
ActType_Normal()
CallActSkill(skillID: integer)
ExtraAct()
SetNormalActType()
SetSwitchNormalAtk()
CallActAttack()
CallActSummon()
DebugTempViewSet()
CheckTempFlag(inValue: integer) -> retValue: boolean
GetChangeRate_Dekaja() -> Rate: integer
```

### BtlAI_e130_C

AI 130: Red Rider (925).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e130.BtlAI_e130_C`, a kind of `BtlAI_Base_C`.

```lua
CallActAttack()
CallActSkill(SkillId: integer)
CallActSummon()
ActType_FirstAttack()
ActType_NextOomagatoki()
ActType_Oomagatoki()
ActType_Normal()
SetActType()
SetNormalActType()
ExtraAct()
SetSwitchNormalAtk()
NormalActType1(Flag: boolean)
NormalActType2(Flag: boolean)
NormalActType3(Flag: boolean)
NormalActType4()
GetChangeRate_Dekunda() -> Rate: integer
DebugTempViewSet()
```

### BtlAI_e131_C

AI 131: Black Rider (926).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e131.BtlAI_e131_C`, a kind of `BtlAI_Base_C`.

```lua
SetActType()
ActType_FirstAttack()
ActType_NextOomagatoki()
ActType_Oomagatoki()
ActType_Normal()
ExtraAct()
CallActAttack()
CallActSkill(SkillId: integer)
CallActSummon()
GetChangeRate_Dekaja() -> Rate: integer
SetNormalActType()
CheckNextOomagatoki() -> ret: boolean
SetSwitchNormalAtk()
NormalActType_Summon()
SetFlag_NormalActTypeSummon()
NormalActType_Normal()
DebugTempViewSet()
```

### BtlAI_e132_C

AI 132: Pale Rider (927).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e132.BtlAI_e132_C`, a kind of `BtlAI_Base_C`.

```lua
SetActType()
ActType_FirstAttack()
ActType_Alone()
ActType_Normal()
CallActSkill(skillID: integer)
CallActAttack()
CallActSummon()
ExtraAct()
SetNormalActType()
SetSwitchNormalAtk()
DebugTempViewSet()
```

### BtlAI_e133_C

AI 133: Mother Harlot (928).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e133.BtlAI_e133_C`, a kind of `BtlAI_Base_C`.

```lua
DebugTempViewSet()
SetActType()
ActType_FirstAttack()
ActType_NextOomagatoki()
ActType_Oomagatoki()
ActType_Normal()
CallActSkill(SkillId: integer)
CallActAttack()
ExtraAct()
GetDekundaRate() -> Rate: integer
GetNormalActRate(isHP40Less: boolean, PrevActType: integer) -> Type1Rate: integer, Type2Rate: integer, Type3Rate: integer
GetAITempValue(Index: integer) -> retValue: integer
SetAITempValue(inValue: integer, index: integer)
CheckAITempFlag(Value: integer) -> ret: boolean
SetNormalActType()
SetSwitchNormalAtk()
UpDateCounter(Index: integer)
SelectNormalActSkillList() -> ret: integer
CheckUseTrun3Act(IsLock: boolean) -> ret: boolean
```

### BtlAI_e134_C

AI 134: Trumpeter (929).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e134.BtlAI_e134_C`, a kind of `BtlAI_Base_C`.

```lua
ExtraAct()
SetAITempValue(inValue: integer, index: integer)
GetAITempValue(index: integer) -> retValue: integer
Init()
ActType_NextOomagatoki()
ActType_Oomagatoki()
ActType_Normal()
SetActType()
UpDateCount(index: integer, add: integer)
CallActSkill(SkillId: integer)
CallActSkill_Maryokunorappa()
UpDateSkillRate()
GetLowerCntArray() -> Array: list of integer
GetSkillLowerCntType(AttrType: E_ATTRIBUTE_TYPE) -> Value_LowerCnt: integer
GetUseSkillRate_Dekaja() -> Rate: integer
GetUseSkillRate_Megidoraon() -> Rate: integer
GetSkillIDFromSkillLowerCntIndex(LowerCntIndex: integer) -> SkillId: integer
DebugTempViewSet()
NormalActType_UseSkill()
```

### BtlAI_e135_C

AI 135: Artemis (930).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e135.BtlAI_e135_C`, a kind of `BtlAI_Base_C`.

```lua
DebugTempViewSet()
Init()
SetActType()
ActType_NextOomagatoki()
ActType_Oomagatoki()
ActType_Normal()
CallActSkill(skillID: integer)
CallActAttack()
ExtraAct()
GetAITempValue(index: integer) -> retValue: integer
SetAITempValue(inValue: integer, index: integer)
SetNormalActType()
SetSwitchNormalAtk()
CheckUseTrun3Act(IsLock: boolean) -> ret: boolean
GetSkillListTypeRate(IsHP40Less: boolean) -> Type1: integer, Type2: integer, Type3: integer
UpDate_Trun3Cnt()
NormalActType_Trun3(IsTarukajaChangeLock: boolean)
NormalActType_Type1(Flag: boolean)
NormalActType_Type2(Flag: boolean)
NormalActType_Type3(Flag: boolean)
```

### BtlAI_e136_C

AI 136: Cleopatra (931).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e136.BtlAI_e136_C`, a kind of `BtlAI_Base_C`.

```lua
DebugTempViewSet()
SetActType()
ActType_NextOomagatoki()
Acttype_Oomagatoki()
ActType_Normal()
CallActSkill(SkillId: integer)
CallActSkill_HisteryBinta()
CallActAttack()
ExtraAct()
ChkAITempFlag(inValue: integer) -> retValue: boolean
GetAITempValue(index: integer) -> retValue: integer
SetAITempValue(inValue: integer, index: integer)
Init()
SetNormalActType()
SetSwitchNormalAtk()
AddAITempValue(add: integer, Index: integer)
GetSkillListTypeRate() -> Type1: integer, Type2: integer, Type3: integer
```

### BtlAI_e137_C

AI 137: Mephisto (932).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e137.BtlAI_e137_C`, a kind of `BtlAI_Base_C`.

```lua
DebugTempViewSet()
Init()
SetAITempValue(inValue: integer, index: integer)
GetAITempValue(index: integer) -> retValue: integer
ChkAITempFlag(inValue: integer) -> retValue: boolean
SetActType()
ActType_NextOomagatoki()
ActType_Oomagatoki()
ActType_Normal()
CallActSkill(SkillId: integer)
GetUseSkill_FirstAct() -> SkillId: integer
UpDate_UseSkillData(UseSkillId: integer, IsUpDateSkillCnt: boolean)
GetUseSkill_SecondAct() -> SkillId: integer
GetSkillRate_LusterCandy(DefRate: integer) -> SkillID: integer, SkillRate: integer
GetUseSkillRate_SecontAct(DefRate_BraveBlade: integer, DefRate_Walpurgis: integer, DafRete_Agibarion: integer) -> AISKillData: list of BtlAISkillData
UpDate_Counter(add: integer, Index: integer)
```

### BtlAI_e138_C

AI 138: Quetzalcoatl (933).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e138.BtlAI_e138_C`, a kind of `BtlAI_Base_C`.

```lua
CallActSkill(SkillId: integer)
SetActType()
DebugTempViewSet()
ChkAITempFlag(inValue: integer) -> retValue: boolean
GetAITempValue(index: integer) -> retValue: integer
ActType_NextOomagatoki()
ActType_Oomagatoki()
ActType_Normal()
SetNormalActType()
SetSwitchNormalAtk()
CallActAttack()
ExtraAct()
```

### BtlAI_e139_C

AI 139: Demi-fiend (934).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e139.BtlAI_e139_C`, a kind of `BtlAI_Base_C`.

```lua
ActType_FirstAttack()
CallActSummon()
GetAITempValue(Index: integer) -> value: integer
SetAITempValue(inValue: integer, index: integer)
ChkAITempFlag(inValue: integer) -> retValue: boolean
DebugTempViewSet()
GetENPartyNum() -> num: integer
GetPLPartyNum() -> num: integer
GetSummonDevilId(Index: integer) -> nextIndex: integer, DevilId: integer
CallActSkill_Random(SkillId: integer)
CallActSkill_DevilId(SkillID: integer, DevilId: integer)
ActType_Normal()
Chk_PLTetraMakra() -> boolean
Chk_NkmActCnt(num: integer) -> boolean
ChkHpLess(hp: integer) -> retValue: boolean
SetAIFlagOn(inValue: integer)
Chk_UseNewSkill() -> retValue: boolean
CallActSkill_ENAnalyze(skillID: integer)
UpDateCureSkillTimer()
UpDateNkmActCnt()
DebugPrint_ENAnalyze()
```

### BtlAI_e140_C

AI 140: Dominion (935).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e140.BtlAI_e140_C`, a kind of `BtlAI_Base_C`.

```lua
ActType_NextOomagatoki()
ActType_Normal()
GetSkillRate(SkillId: integer) -> rate: integer
Chk_Mahatarunda() -> rate: integer
Chk_Medelirama() -> Rate: integer
Chk_Makarakan() -> Rate: integer
SetActType()
CallActAttack()
ExtraAct()
```

### BtlAI_e141_C

AI 141: Power (936).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e141.BtlAI_e141_C`, a kind of `BtlAI_Base_C`.

```lua
SetActType()
ActType_NextOomagatoki()
ActType_Oomagatoki()
ActType_Normal()
ExtraAct()
CallActSkill(SkillId: integer)
GetSkillList() -> SkillData: list of BtlAISkillData
Chk_Kibaori() -> Rate: integer
Chk_Maharakukaja() -> Rate: integer
```

### BtlAI_e142_C

AI 142: Legion (937).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e142.BtlAI_e142_C`, a kind of `BtlAI_Base_C`.

```lua
CallActSkill(SkillId: integer)
ChkNextOomagatoki() -> ret: boolean
SetActType()
ActType_NextOomagatoki()
ActType_Oomagatoki()
ActType_Normal()
ExtraAct()
GetSkillList() -> SkillData: list of BtlAISkillData
Chk_Mahatarukaja() -> Rate: integer
Chk_Tetrakan() -> Rate: integer
```

### BtlAI_e143_C

AI 143: Loa (938).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e143.BtlAI_e143_C`, a kind of `BtlAI_Base_C`.

```lua
GetSkillListType1() -> SkillList: list of BtlAISkillData
GetSkillListType2() -> SkillList: list of BtlAISkillData
GetSkillListType3() -> SkillList: list of BtlAISkillData
ActTypeNormal()
ExtraAct()
```

### BtlAI_e144_C

AI 144: Kurama Tengu (878).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e144.BtlAI_e144_C`, a kind of `BtlAI_Base_C`.

```lua
BtlAI_e144_SetOhmaga(OnFlg: integer)
DebugTempViewSet()
BtlAI_e144_DebugDisp()
BtlAI_e144_ActBasic()
BtlAI_e144_ActOhmaga()
```

### BtlAI_e145_C

AI 145: Metatron (477).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e145.BtlAI_e145_C`, a kind of `BtlAI_Base_C`.

```lua
TarAI()
ExtraAct()
DecideNormalSubPattern()
DecideNormalMajorPattern()
DecideAttackFirst()
NormalAttack()
NormalAttack_0()
NormalAttack_1()
NormalAttack_2()
DebugTempViewSet()
```

### BtlAI_e146_C

AI 146: Legion (939).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e146.BtlAI_e146_C`, a kind of `BtlAI_Base_C`.

```lua
CallActSkill(SkillId: integer)
SetActType()
ActType_NextOomagatoki()
ActType_Oomagatoki()
ActType_Normal()
GetSkillList() -> SkillData: list of BtlAISkillData
ChkNextOomagatoki() -> ret: boolean
Chk_Mahatarukaja() -> Rate: integer
Chk_Tetrakan() -> Rate: integer
ExtraAct()
```

### BtlAI_e154_C

AI 154: Naamah (553).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e154.BtlAI_e154_C`, a kind of `BtlAI_Base_C`.

```lua
ActTurn1()
ActTurn2()
ActTurn3()
ActAdd()
SelMudoOrLfDrin() -> SkillID: integer
NormalAction()
SelActPtn() -> ActPtn: integer
SetOhmaga()
OhmagaAction()
DebugDisp()
DebugTempViewSet()
```

### BtlAI_e155_C

AI 155: Naamah (554).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e155.BtlAI_e155_C`, a kind of `BtlAI_Base_C`.

```lua
ActTurn1()
ActTurn2()
ActTurn3()
ActAdd()
SelMudoOrLfDrin() -> SkillID: integer
NormalAction()
SelActPtn() -> ActPtn: integer
SetOhmaga()
OhmagaAction()
DebugDisp()
DebugTempViewSet()
SetHPFlag()
```

### BtlAI_e156_C

AI 156: Glasya-Labolas (555).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e156.BtlAI_e156_C`, a kind of `BtlAI_Base_C`.

```lua
ActTurn1()
ActTurn2()
ActTurn3()
ActAdd()
NormalAction()
SelActPtn() -> ActPtn: integer
SetOhmaga()
OhmagaAction()
DebugDisp()
DebugTempViewSet()
```

### BtlAI_e157_C

AI 157: Lahmu (556).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e157.BtlAI_e157_C`, a kind of `BtlAI_Base_C`.

```lua
ActAdd()
ActPtn1()
ActPtn2()
ActPtn3()
PtnLiveTent()
PtnDeadTent()
DebugTempViewSet()
DebugDisp()
```

### BtlAI_e158_C

AI 158: Lahmu (557).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e158.BtlAI_e158_C`, a kind of `BtlAI_Base_C`.

```lua
PtnSilt()
Ptn1()
Ptn2()
Ptn3()
PtnAdd()
Set1stAct()
SetUseSkill()
GetSklPtn()
SetActPtn()
NormalAction()
SelActPtn() -> ActPtn: integer
SetOhmaga()
OhmagaAction()
DebugTempViewSet()
DebugDisp()
```

### BtlAI_e159_C

AI 159: Eisheth (559).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e159.BtlAI_e159_C`, a kind of `BtlAI_Base_C`.

```lua
ActPtnEater()
ActPtnKyoran()
ActPtnYoroi()
ActAdd()
SelTar()
GetPLBst() -> PLBst: E_BAD_STATUS
DebugTempViewSet()
DebugDisp()
```

### BtlAI_e160_C

AI 160: Eisheth (560).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e160.BtlAI_e160_C`, a kind of `BtlAI_Base_C`.

```lua
SelTar()
GetPLBst() -> PLBst: E_BAD_STATUS
ActPtnCrow()
ActPtnEater()
ActAdd()
DebugTempViewSet()
```

### BtlAI_e161_C

AI 161: Yuzuru Atsuta (561).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e161.BtlAI_e161_C`, a kind of `BtlAI_Base_C`.

```lua
SetActPtn()
ActSmn()
ActPtn1()
ActPtn2()
ActPtn3()
ActPtn4()
ActAdd()
DebugTempViewSet()
DebugDisp()
```

### BtlAI_e162_C

AI 162: Hayataro (562), Hayataro (563).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e162.BtlAI_e162_C`, a kind of `BtlAI_Base_C`.

```lua
Act Ptn Srgs()
ActPtnNtrn()
ActPtnZetu()
ActAdd()
SetActPtn()
```

### BtlAI_e163_C

AI 163: Khonsu (566).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e163.BtlAI_e163_C`, a kind of `BtlAI_Base_C`.

```lua
DebugTempViewSet()
BtlAI_e163_DebugDisp()
BtlAI_e163_ChkActPtn()
BtlAI_e163_SetAtrPerc(attr: E_ATTRIBUTE_TYPE) -> UsePerc: integer
BtlAI_e163_ActPtn1()
BtlAI_e163_ActPtn2()
BtlAI_e163_ActAdd()
BtlAI_e163_SetOhmaga()
BtlAI_e163_ActOhmaga()
BtlAI_e163_SelAct() -> Act: integer
```

### BtlAI_e164_C

AI 164: Agrat (568).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e164.BtlAI_e164_C`, a kind of `BtlAI_Base_C`.

```lua
GetNowHPPerc() -> NowHPPerc: integer
ActPtnOhmaga0()
ActPtnOhmaga1()
ActPtnOhmaga2()
SelAtcCnsnt() -> SkillId: integer
ChkOhmagaAndSetFlg() -> boolean
ActSetOhmaga()
ChkActPtn() -> ActPtn: integer
DebugDisp()
DebugTempViewSet()
```

### BtlAI_e165_C

AI 165: Lilith (569).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e165.BtlAI_e165_C`, a kind of `BtlAI_Base_C`.

```lua
ActFirstSmn()
CreateSmnList()
ActResmn()
ActWhileOhmaga()
GetEnNum() -> EnemyNum: integer
ActUseMagatsuhi()
GetNowHP() -> NowPerc: integer
AtkOrResmn(ChkEnNum: integer)
SelectAction(UseSkillID: integer, ChkHPPerc: integer, ChkEnNum: integer)
SelectPattern() -> Pattern: integer
Debug Temp View Set()
ChkDisp()
ChkInitCounter()
```

### BtlAI_e166_C

AI 166: Agrat (570), Agrat (571).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e166.BtlAI_e166_C`, a kind of `BtlAI_Base_C`.

```lua
ActWhileOhmaga()
```

### BtlAI_e167_C

AI 167: Eisheth (572), Eisheth (573).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e167.BtlAI_e167_C`, a kind of `BtlAI_Base_C`.

```lua
ActWhileOhmaga()
```

### BtlAI_e168_C

AI 168: Naamah (574), Naamah (575).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e168.BtlAI_e168_C`, a kind of `BtlAI_Base_C`.

```lua
ActWhileOhmaga()
```

### BtlAI_e169_C

AI 169: Agrat (576).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e169.BtlAI_e169_C`, a kind of `BtlAI_Base_C`.

```lua
GetNowHPPerc() -> NowHPPerc: integer
ActPtnOhmaga0()
ActPtnOhmaga1()
ActPtnOhmaga2()
SelAtcCnsnt() -> SkillId: integer
ChkOhmaga() -> boolean
ActSetOhmaga()
ChkActPtn() -> ActPtn: integer
DebugDisp()
DebugTempViewSet()
```

### BtlAI_e170_C

AI 170: Abdiel (577).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e170.BtlAI_e170_C`, a kind of `BtlAI_Base_C`.

```lua
GetNowHPPerc() -> NowPerc: integer
GetOhmagaCnt() -> OhmagaCnt: integer
DebugDisp()
Act1st()
Act2nd()
ActAdd()
Act Use Magatsuhi(FlgIndex: integer)
ActWhileOhmaga()
SelectPattern() -> Pattern: integer
DebugTempViewSet()
```

### BtlAI_e171_C

AI 171: Ichiro Dazai (578).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e171.BtlAI_e171_C`, a kind of `BtlAI_Base_C`.

```lua
GetNowHPPerc() -> NowPerc: integer
DebugDisp()
SelectPattern() -> Pattern: integer
DebugTempViewSet()
GetOhmagaCnt() -> OhmagaCnt: integer
Act1st()
Act2nd()
ActAdd()
Act Use Magatsuhi(FlgIndex: integer)
ActWhileOhmaga()
```

### BtlAI_e172_C

AI 172: Satan (681).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e172.BtlAI_e172_C`, a kind of `BtlAI_Base_C`.

```lua
Decide Act Pattern() -> ActPtn: integer
CntSummonTurn()
ActSmn()
GetEnemyNum() -> EnemyNum: integer
ChkMyHP()
GetSmnID(StartIndex: integer) -> SmnID: integer, NextIndex: integer
ChkEnPartyDvlID(ChkID: integer) -> retValue: boolean
ChkSmnDvlID(SmnID: integer, ChkID: integer) -> boolean
Ptn1stAct()
PtnMagatsu1()
PtnMagatsu2()
PtnMagatsu3()
InitAfterKaishin()
PtnAntiChohatsu()
PtnAntiBuff()
PtnAftShudatsu()
ActSingleOrAll(SingleSkill: integer, AllSkill: integer)
GetPlayerNum() -> PlayerNum: integer
ActBadStatus(BstSkillA: integer, BstSkillB: integer)
ActNormal()
ActAttribute(SingleSkill: integer, AllSkill: integer)
ActGanesha()
ActKumbhanda()
GetPtnAndSkills(DevilID: integer) -> ActPtn: integer, SkillA: integer, SkillB: integer, Magatsuhi: integer
DebugTempViewSet()
PtnAntiDebuff()
CtrlAnnihilation()
PtnAntiSuigetsu()
```

### BtlAI_e177_C

AI 177: Ganesha (686).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e177.BtlAI_e177_C`, a kind of `BtlAI_Base_C`.

```lua
ActShudatasu()
ActSkill(SkillID: integer, TgtPriority: boolean)
GetPlayerNum() -> PlayerNum: integer
GetPhiInvalidNum() -> InvalidNum: integer
```

### BtlAI_e178_C

AI 178: Kumbhanda (687).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e178.BtlAI_e178_C`, a kind of `BtlAI_Base_C`.

```lua
ActShudatasu()
ActSkill(SkillID: integer)
```

### BtlAI_e185_C

AI 185: Zeus (481).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e185.BtlAI_e185_C`, a kind of `BtlAI_Base_C`.

```lua
Act OddTurn()
Act EvenTurn()
Act PtnA()
Act Add()
GetTempFlg(index: integer) -> Value: boolean
ChkUsePtnA_Z() -> retValue: boolean
ActTsudou()
ActOhmaga()
SelectPattern() -> Pattern: integer
DebugTempViewSet()
```

### BtlAI_e186_C

AI 186: Odin (482).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e186.BtlAI_e186_C`, a kind of `BtlAI_Base_C`.

```lua
GetTempFlg(index: integer) -> Value: boolean
ChkUsePtnA_O() -> retValue: boolean
SelectPattern() -> Pattern: integer
Act OddTurn()
Act EvenTurn()
Act PtnA()
Act Add()
ActTsudou()
ActOhmaga()
DebugTempViewSet()
```

### BtlAI_e187_C

AI 187: Beelzebub (483).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e187.BtlAI_e187_C`, a kind of `BtlAI_Base_C`.

```lua
GetTempVal(index: integer) -> Value: integer
ActPtn1()
ActPtn2()
ActPtn3()
ActAdd()
SelectPattern() -> Pattern: integer
ChkUseTsudou() -> UseTsudou: boolean
ActTsudou()
ActOhmaga()
DebugTempViewSet()
```

### BtlAI_e188_C

AI 188: Tiamat (565).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e188.BtlAI_e188_C`, a kind of `BtlAI_Base_C`.

```lua
GetTempFlg(index: integer) -> Value: boolean
GetTempVal(index: integer) -> Value: integer
Act Ohmaga0()
Act Ohmaga1()
Act Ohmaga2()
Act Add()
ActTsudou()
ActOhmaga()
GensyoLottery() -> Boolean: boolean
SelectPattern() -> Pattern: integer
DebugTempViewSet()
```

### BtlAI_e192_C

AI 192: Mastema (596).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e192.BtlAI_e192_C`, a kind of `BtlAI_Base_C`.

```lua
ChkMyUseSkillIDTurn(SkillID: integer, TurnCnt: integer) -> RetValue: boolean
GetHojoSkillValidTgt(ChkSkillID: integer) -> Num: integer
ChkMyPHPerc(HPPerc: integer) -> RetVal: boolean
DecideUseSkill(ActCnt: integer, SingleSkillID: integer, AllSkillID: integer)
GetTempFlg(index: integer) -> Value: boolean
GetTempVal(index: integer) -> Value: integer
CntOhmgNum() -> OnFlgNum: integer
ActNormal()
ChkTsudouFlg() -> RetVal: boolean
SelectPattern()
ActTsudou()
ActOhmaga()
DebugTempViewSet()
```

### BtlAI_e193_C

AI 193: Tehom (597).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e193.BtlAI_e193_C`, a kind of `BtlAI_Base_C`.

```lua
GetTempFlg(index: integer) -> Value: boolean
GetTempVal(index: integer) -> Value: integer
ActPtn1()
ActPtn2()
ActTsudou()
ActOhmaga()
SelectPattern() -> Pattern: integer
ActAftOhmaga()
DebugTempViewSet()
SelBarionSkill(TargetArray: list of E_ATTRIBUTE_TYPE) -> SkillID: integer
SelPtn2Skill()
GetEnBfDbfTotal() -> TotalNumm: integer
GetPlBfDbfTotal() -> TotalNumm: integer
```

### BtlAI_e194_C

AI 194: Samael (760).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e194.BtlAI_e194_C`, a kind of `BtlAI_Base_C`.

```lua
GetEnNum() -> EnemyNum: integer
GetTempFlg(index: integer) -> Value: boolean
GetTempVal(index: integer) -> Value: integer
GetCntOhmaga() -> Num: integer
ActPtn1()
ActPtn2()
ActPtn3()
ActAdd()
ActSmn()
ActTsudou()
ChkTsudouFlg() -> RetVal: boolean
SelectPattern()
ActOhmaga()
DebugTempViewSet()
DebugDisp()
```

### BtlAI_e195_C

AI 195: Lilith's Shadow (761).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e195.BtlAI_e195_C`, a kind of `BtlAI_Base_C`.

```lua
GetEnNum() -> EnemyNum: integer
GetTempFlg(index: integer) -> Value: boolean
GetTempVal(index: integer) -> Value: integer
ActGensyo()
ActTsudou()
```

### BtlAI_e196_C

AI 196: Agrat's Shadow (762), Agrat's Shadow (763).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e196.BtlAI_e196_C`, a kind of `BtlAI_Base_C`.

```lua
GetTempFlg(index: integer) -> Value: boolean
GetTempVal(index: integer) -> Value: integer
ActTsudou()
```

### BtlAI_e197_C

AI 197: Eisheth's Shadow (764), Eisheth's Shadow (765).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e197.BtlAI_e197_C`, a kind of `BtlAI_Base_C`.

```lua
GetTempFlg(index: integer) -> Value: boolean
GetTempVal(index: integer) -> Value: integer
ActTsudou()
```

### BtlAI_e198_C

AI 198: Naamah's Shadow (766), Naamah's Shadow (767).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e198.BtlAI_e198_C`, a kind of `BtlAI_Base_C`.

```lua
GetTempFlg(index: integer) -> Value: boolean
GetTempVal(index: integer) -> Value: integer
ActTsudou()
```

### BtlAI_e199_C

AI 199: Dagda (947).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e199.BtlAI_e199_C`, a kind of `BtlAI_Base_C`.

```lua
GetTempFlg(index: integer) -> Value: boolean
GetTempVal(index: integer) -> Value: integer
DebugTempViewSet()
GetCntOhmaga() -> Num: integer
GetUseSkillforTgt(TargetID: integer) -> SkillID: integer
CreateSkillArray()
ActLstcndy()
ActRndmiz()
ActAftOhmagaChohatsu()
ActChohatsu()
ActAftOhmaga1st()
Act Valid Physic()
ActSelRandom()
SelectPattern() -> ActPattern: integer
ChkTsudou() -> RetValue: boolean
PrintData()
ActTsudou()
ActOhmaga()
GetEnBfDbfTotal() -> TotalNumm: integer
GetPlBfDbfTotal() -> TotalNumm: integer
```

### BtlAI_e200_C

AI 200: Konohana Sakuya (948).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e200.BtlAI_e200_C`, a kind of `BtlAI_Base_C`.

```lua
GetTempFlg(index: integer) -> Value: boolean
GetTempVal(index: integer) -> Value: integer
DebugTempViewSet()
GetCntOhmaga() -> Num: integer
ActPtn1()
ActPtn2()
ActAdd()
ChkTsudouFlg() -> RetVal: boolean
SelectPattern()
ActTsudou()
ActOhmaga()
```

### BtlAI_e201_C

AI 201: Masakado (757).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e201.BtlAI_e201_C`, a kind of `BtlAI_Base_C`.

```lua
GetTempFlg(index: integer) -> Value: boolean
GetTempVal(index: integer) -> Value: integer
DebugTempViewSet()
GetCntOhmaga() -> Num: integer
GetMyActNum() -> ActNum: integer
ChkMyAttrInefctv(CheckAttribute: E_ATTRIBUTE_TYPE) -> Ineffective: boolean
CtrlChangeSkillTurn()
SelUseSkill(ChkSkillID: integer) -> SelUseSkillID: integer
CreateUseSkillArray()
ActOhmaga()
SetOhmagaFlg()
PrintData()
```

### BtlAI_e202_C

AI 202: Masakado (758).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e202.BtlAI_e202_C`, a kind of `BtlAI_Base_C`.

```lua
GetTempFlg(index: integer) -> Value: boolean
GetTempVal(index: integer) -> Value: integer
DebugTempViewSet()
GetCntOhmaga() -> Num: integer
ChkMyAttrInefctv(CheckAttribute: E_ATTRIBUTE_TYPE) -> Ineffective: boolean
CtrlChangeSkillTurn()
SelUseSkill(ChkSkillID: integer) -> SelUseSkillID: integer
CreateUseSkillArray()
GetMyActNum() -> ActNum: integer
ActOhmaga()
SetOhmagaFlg()
PrintData()
```

### BtlAI_e203_C

AI 203: Isis (579).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e203.BtlAI_e203_C`, a kind of `BtlAI_Base_C`.

```lua
GetEnNum() -> EnemyNum: integer
ActTsudou()
ChkFirstActChar() -> RetValue: boolean
CtrlTsudou() -> 1stOhmaga: boolean
ActOhmaga()
DebugTempViewSet()
```

### BtlAI_e204_C

AI 204: Lamia (580).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e204.BtlAI_e204_C`, a kind of `BtlAI_Base_C`.

```lua
GetEnNum() -> EnemyNum: integer
ChkFirstActChar() -> RetValue: boolean
ActTsudou()
ActOhmaga()
CtrlTsudou() -> 1stOhmaga: boolean
DebugTempViewSet()
```

### BtlAI_e205_C

AI 205: Shohei Yakumo (567).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e205.BtlAI_e205_C`, a kind of `BtlAI_Base_C`.

```lua
GetOhmagaCnt() -> OhmagaCnt: integer
ActPtn1()
ActPtn2()
ActPtn3()
ActAdd()
ActWhileOhmaga()
ActNml()
ActUseMagatsuhi(FlgIndex: integer)
DebugDisp()
DebugTempViewSet()
```

### BtlAI_e206_C

AI 206: Nuwa (550).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e206.BtlAI_e206_C`, a kind of `BtlAI_Base_C`.

```lua
GetOhmagaCnt() -> OhmagaCnt: integer
ActPtn1()
ActPtn2()
ActPtn3()
ActAdd()
ActWhileOhmaga()
ActNml()
ActUseMagatsuhi(FlgIndex: integer)
DebugDisp()
DebugTempViewSet()
```

### BtlAI_e207_C

AI 207: Cherub (486).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e207.BtlAI_e207_C`, a kind of `BtlAI_Base_C`.

```lua
DebugDisp()
DebugTempViewSet()
```

### BtlAI_e208_C

AI 208: Marici (783).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e208.BtlAI_e208_C`, a kind of `BtlAI_Base_C`.

```lua
UseSkillOnRandTar(SkillID: integer)
UseSkillOnSelfTar(SkillID: integer)
UseSkillOnChtOrBstTar(SkillID: integer, Bst: E_BAD_STATUS)
ActBasic()
GetChkMyHPPerc(HPPerc: integer) -> retValue: boolean
GetTempFlagCheck(FlagIndex: integer) -> RetValue: boolean
ActTsudou()
ActOhmaga()
PtnSelector() -> ActNum: integer
ChkMyBst() -> RetValue: boolean
SummonOtomo()
DebugTempViewSet()
```

### BtlAI_e209_C

AI 209: Conquering Mirage (784).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e209.BtlAI_e209_C`, a kind of `BtlAI_Base_C`.

```lua
UseSkillOnRandTar(SkillID: integer)
UseSkillOnSelfTar(SkillID: integer)
UseSkillOnChtOrBstTar(SkillID: integer, Bst: E_BAD_STATUS)
ChkMyBst() -> RetValue: boolean
UseDonamulOnPriorityTar(SkillID: integer)
```

### BtlAI_e210_C

AI 210: Stitching Mirage (785).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e210.BtlAI_e210_C`, a kind of `BtlAI_Base_C`.

```lua
UseSkillOnRandTar(SkillID: integer)
UseSkillOnSelfTar(SkillID: integer)
UseSkillOnChtOrBstTar(SkillID: integer, Bst: E_BAD_STATUS)
ChkMyBst() -> RetValue: boolean
```

### BtlAI_e211_C

AI 211: Warding Mirage (786).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e211.BtlAI_e211_C`, a kind of `BtlAI_Base_C`.

```lua
UseSkillOnRandTar(SkillID: integer)
UseSkillOnSelfTar(SkillID: integer)
UseSkillOnChtOrBstTar(SkillID: integer, Bst: E_BAD_STATUS)
ChkMyBst() -> RetValue: boolean
```

### BtlAI_e212_C

AI 212: Mara (893).

`/Game/Blueprints/Battle/Logic/AI/Enemy/BtlAI_e212.BtlAI_e212_C`, a kind of `BtlAI_Base_C`.

```lua
TarAttack(id: integer)
```
