# Blueprints: Character / Base

What all figures have in common: the player's, the demons', the people.

How to call or watch them is under [the game's classes](../classes.md).

### AnimNotifyState_PlaySkelMeshAnim_C

Plays the motion of a second figure, such as a weapon, while an animation runs.

`/Game/Blueprints/Character/Base/AnimNotifyState_PlaySkelMeshAnim.AnimNotifyState_PlaySkelMeshAnim_C`, a kind of `AnimNotifyState`.

```lua
MakeTagName(MeshComp: MeshComponent) -> MeshComp: MeshComponent, Name: name
```

### AnimNotify_ApplyHit_C

The moment in an animation at which a blow lands.

`/Game/Blueprints/Character/Base/AnimNotify_ApplyHit.AnimNotify_ApplyHit_C`, a kind of `AnimNotify`.

```lua
Notice(Str: string)
IsBattleExcuting() -> bSuccess: boolean
```

### AnimNotify_ChangeMotion_C

The moment in an animation at which the next one may begin.

`/Game/Blueprints/Character/Base/AnimNotify_ChangeMotion.AnimNotify_ChangeMotion_C`, a kind of `AnimNotify`.

```lua
Notice(Str: string)
IsBattleExcuting() -> bSuccess: boolean
IsEnableChangeMotion(Mesh Comp: SkeletalMeshComponent) -> IsEnable: boolean
```

### BPI_CharaAction_C

Answered by `CharaBase`.

`/Game/Blueprints/Character/Base/BPI_CharaAction.BPI_CharaAction_C`, a kind of `Interface`.

```lua
DeathAction(InOption: integer, DeadTimingOverride: boolean, DeadTiming: number)
SetState(State: integer)
SetCritical()
ResetState(State: integer)
ResetCritical()
KnockBack(Distance: number)
ReviveAction()
SummonAction(CurrentStatus: integer, Immediately: boolean, IsInstantEvent: boolean, IsInBattle: boolean)
ReturnAction(PlayRate: number, IsInstantEvent: boolean)
MapAttackAction()
ResetAllMaterialParam()
MapAttachWepon()
MapDettachWepon()
SetCharaPlayRate(CharaPlayRate: number)
ResetAllParticleSystem()
SpawnAction(PlayMotion: boolean, IsInstantEvent: boolean)
SetAttackAimLocation(GrobalLocation: Vector) -> NoUse: boolean
RapidSummonAction(CurrentStatus: integer, Immediately: boolean)
RapidReturnAction()
SetAuraMaterial(AuraBit: integer)
BI_PlayMapAction(Action: E_MapAction_Pla603) -> CanUse: boolean
BI_EndMapAction() -> CanUse: boolean
BI_IsMapActionPlaying() -> IsPlaying: boolean
```

### BPI_CharaAnimation_C

Answered by `CharaBaseLight`, `CharaBase`.

`/Game/Blueprints/Character/Base/BPI_CharaAnimation.BPI_CharaAnimation_C`, a kind of `Interface`.

```lua
InitializeAnimation()
UpdateAnimation(DeltaTime: number)
PostEvaluateAnimation()
SetIsUpdateAnimation(Update: boolean) -> ret: boolean
SetAlwaysAutoTransitionAnimationMode(Check: boolean) -> NotUse: boolean
SetIsUpdateIK(Update: boolean) -> ret: boolean
```

### BPI_CharaBaseAccessor_C

Answered by `CharaBaseLight`, `CharaBase`.

`/Game/Blueprints/Character/Base/BPI_CharaBaseAccessor.BPI_CharaBaseAccessor_C`, a kind of `Interface`.

```lua
BI_GetMeshComponent() -> MeshComp: MeshComponent
BI_GetPlayRate() -> PlayRate: number
BI_GetEffectScale() -> EffectScale: number
BI_GetCharaParamComponent() -> Comp: CharaParamComponent
BI_GetCapsuleComponent() -> Param: CapsuleComponent
BI_GetActorRotation() -> Rotation: Rotator
BI_ResetScalarParam(ParamNames: list of name) -> ParamNames: list of name, NoUs: boolean
BI_BadStatusMaterialOn(OnBadStatus: list of E_BAD_STATUS) -> OnBadStatus: list of E_BAD_STATUS, NoUse: boolean
BI_BadStatusMaterialOff(OffBadStatus: list of E_BAD_STATUS) -> NoUse: boolean
BI_EvtResetEffect() -> NoUse: boolean
BI_EvtResetBadStatusMaterial() -> NoUse: boolean
BI_SetActionState(InAction: E_CHARA_ACTION_TYPE, State: integer) -> NoUse: boolean
BI_CreateBadStatusPSComp() -> PSComp: ParticleSystemComponent
BI_ResetState(State: integer) -> NoUse: boolean
BI_SetNotifyApplyHit(IsNotified: boolean, NotifyType: E_ANIM_NOTIFY_APPLY_HIT_TYPE) -> NoUse: boolean
BI_InvalidIKEnd(Name: name, Index: integer) -> NoUse: boolean
BI_SpawnMaterialAnimDecalAttached(DecalMaterial: MaterialInstance, MaterialAnimSettings: list of MaterialAnimSetting_T, DecalSize: Vector, OffsetLocation: Vector, AttachPointName: name, OverrideLifeSec: number, LocationType: integer, Rotation: Rotator) -> Comp: MaterialAnimDecalComponent_C
BI_GetAlreadyChangeEnableDecal(Key: name) -> IsChanged: boolean
BI_SetAlreadyChangeEnableDecal(Key: name) -> NoUse: boolean
BI_GetAlreadyChangeEnableEffect(Key: name) -> IsChanged: boolean
BI_SetAlreadyChangeEnableEffect(Key: name) -> NoUse: boolean
BI_PlayMotion(MotionID: E_CHARA_MOTION_ID, IsUseDuration: boolean, Duration: number, IsUseBlendTimeOverride: boolean, BlendTimeOverride: number, StartOffsetTime: number) -> NoUse: boolean
BI_SetNotifyDeadTiming(IsNotified: boolean) -> NoUse: boolean
BI_InstantMaterialAnimation(Slot: E_CHARA_MATERIAL_ANIMATION_SLOT, ElementNo: list of integer, MaterialAnimSettings: list of MaterialAnimSetting_T, IsForward: boolean, IsOnlyFirstTime: boolean) -> NoUse: boolean
BI_AttachClockingParticleSystem(EmitterTemplate: ParticleSystem, AttachPointName: name, Location: Vector, Rotation: Rotator, Scale: Vector, LocationType: integer, IsCastShadow: boolean, AutoDestroy: boolean) -> NoUse: boolean
BI_SetNotifySkillFire(IsNotified: boolean) -> NoUse: boolean
BI_SetNotifyWarpTiming(IsNotified: boolean) -> NoUse: boolean
BI_PerchEnd() -> NoUse: boolean
BI_PerchBegin() -> NoUse: boolean
BI_WatchOnesStepEnd() -> NoUse: boolean
BI_WatchOnesStepBegin() -> NoUse: boolean
BI_InvalidIKBegin(Name: name, Index: integer) -> NoUse: boolean
BI_SetParticleTemplate(TargetParticleSys: ParticleSystemComponent, Template: ParticleSystem, Scale: number) -> NoUse: boolean
BI_GetCurrentSurfaceStatusMaterial() -> CurrentSurface: list of E_BAD_STATUS
BI_GetActionState(InAction: E_CHARA_ACTION_TYPE) -> Value: integer
BI_EventPlayMotion(Animation: AnimSequenceBase, Loop: boolean, BlendTime: number, StartOffsetTime: number) -> NoUse: boolean
BI_SetCompletelyDead(IsDead: boolean) -> NoUse: boolean
BI_SetAllVisibility(IsVisible: boolean) -> NoUse: boolean
BI_InitializeMaterial() -> No Use: boolean
BI_CommonEffectOff() -> NoUse: boolean
BI_PauseMotion() -> NoUse: boolean
BI_UpdateSurfaceBadStatus(CurrentStatus: integer) -> NoUse: boolean
BI_SetScalarParam(Param Names: list of name, Value: number) -> No Use: boolean
BI_SetScalarParamByArray(Material: list of MaterialInstanceDynamic, Param Names: list of name, Value: number) -> No Use: boolean
BI_GetSocketTransform(SocketName: name) -> RetVal: Transform
BI_IsNotifyDeadTiming() -> IsNotified: boolean
BI_GetMeshRelativeScale() -> Scale: number
BI_SetMeshRelativeScale(NewScale: number, NewBoundsScale: number) -> NoUse: boolean
BI_GetBadStatusEffectScale() -> Scale: number
BI_SetNotifyRapidReturnTiming(IsNotified: boolean) -> NoUse: boolean
BI_IsNotifyRapidReturnTiming() -> IsNotified: boolean
BI_ApplyMaterialParam(ParamApplier: MaterialParameterApplier) -> NoUse: boolean
BI_GetTimeLineComponent(DeadEffect: E_BTL_DEAD_EFFECT) -> Comp: TimelineComponent
BI_SetVectorParam(Param Names: list of name, Vector: LinearColor) -> Param Names: list of name, No Use: boolean
BI_LookAt(Point: SceneComponent, Socket: name) -> NoUse: boolean
BI_GetSkeletalMeshComponents() -> Meshes: list of SkeletalMeshComponent
BI_SetNotifyDeadVoice(Voice: SoundAtomCue) -> NoUse: boolean
BI_GetNotifyDeadVoice() -> Voice: SoundAtomCue
BI_RetrieveMotionNotifyNames(Motion: E_CHARA_MOTION_ID) -> names: list of string
BI_CalcBattleCameraScale() -> Scale: number
BI_PlayStartEffect()
BI_GetMeshComponents() -> Meshes: list of MeshComponent
BI_PlayDefaultBlink() -> NoUse: boolean
BI_StopDefaultBlink() -> NoUse: boolean
BI_StackPlayMotion(Animation: AnimSequenceBase, Loop: boolean, BlendTime: number, StartOffsetTime: number) -> NoUse: boolean
BI_ResetAllParam() -> NoUse: boolean
BI_StopMotion() -> NoUse: boolean
BI_GetMotionComponent() -> MotionComponent: CharaMotionPlayerComponent
BI_GetEnableChangeMotion() -> IsEnable: boolean
BI_SetEnableChangeMotion(Enable: boolean) -> NoUse: boolean
BI_SetSkillPerformDuration(isTrue: boolean) -> NoUse: boolean
BI_GetSkillPerformDuration() -> isTrue: boolean
BI_GetPlayBlink() -> IsPlay: boolean
BI_PlayBlinkToNotify() -> NoUse: boolean
BI_StopBlinkToNotify() -> NoUse: boolean
BI_SetVoiceSkillType(Type: E_SKILL_TYPE) -> NoUse: boolean
BI_GetVoiceSkillType() -> Type: E_SKILL_TYPE
BI_SetElectrification(Enable: boolean) -> NoUse: boolean
BI_SetDitherEnable(Enable: boolean) -> No Use: boolean
BI_SetDitherRate(InRate: number, InInterpSec: number) -> No Use: boolean
BI_ResetDitherRate(InInterpSec: number) -> No Use: boolean
BI_SetVoiceSkillAttr(SkillAttr: E_ATTRIBUTE_TYPE) -> NoUse: boolean
BI_GetVoiceSkillAttr() -> SkillAttr: E_ATTRIBUTE_TYPE
BI_IsPlayMotion(MotionID: E_CHARA_MOTION_ID) -> IsPlay: boolean
BI_SetFacial(Facial: name, BlendTimeOverride: number) -> NotUse: boolean
BI_GetDefaultAnimation() -> ret: AnimSequenceBase
BI_GetAnimInstance() -> ret: AnimInstance
BI_InvokeLookAtIKImmediately(IncludeEyeIK: boolean) -> NoUse: boolean
BI_IKEnableFlag(Type: E_IK_TYPE_LIST, Enable: boolean, Immediately: boolean) -> NoUse: boolean
BI_CalcEffectScale() -> Scale: number
BI_SetVoiceSkillTarget(Target: E_SKILL_TARGET) -> NoUse: boolean
BI_GetVoiceSkillTarget() -> Target: E_SKILL_TARGET
BI_GetDefaultIdleMotion() -> Motion: E_CHARA_MOTION_ID
BI_SetDefaultIdleMotion(Motion: E_CHARA_MOTION_ID) -> NoUse: boolean
BI_SetEnableCollision(Enable: boolean) -> NoUse: boolean
BI_SetCollisionObjectType(Channel: ECollisionChannel) -> NoUse: boolean
BI_IsCharaShaking() -> Shaking: boolean
BI_StopCharaShake() -> NoUse: boolean
BI_GetForceRotate() -> ret: boolean
BI_BattlePlayMotion(MotionID: E_CHARA_MOTION_ID, IsUseDuration: boolean, Duration: number, IsUseBlendTimeOverride: boolean, BlendTimeOverride: number, StartOffsetTime: number) -> NoUse: boolean
BI_BattleStopMotion() -> NoUse: boolean
BI_EnableSilhouette(IsEnable: boolean) -> NoUse: boolean
BI_IsSilhouetteEnabled() -> IsEnabled: boolean
BI_FloatNoRotation(NoRotation: boolean) -> NoUse: boolean
BI_GetParentChara() -> Parent: BPI_CharaBaseAccessor_C, IsExist: boolean
BI_SetDevilRootMotion(Enable: boolean)
BI_AdjustMeshScale(IsReset: boolean)
BI_GuestBattleInitialize(Dither100: boolean)
BI_GuestBattleFinalize()
BI_AddIgnoreAtomComp(IgnoreComp: AtomComponent) -> IgnoreComp: AtomComponent, NoUse: boolean
BI_CheckIgnoreAtomComp(IgnoreComp: AtomComponent) -> IgnoreComp: AtomComponent, IsIgnoreID: boolean
BI_TempToggleCameraDitherState(ForceDitherOff: boolean)
BI_CreateSkeletalMeshComp() -> SkelMeshComp: SkeletalMeshComponent
BI_DestroySkeletalMeshComp(SkelMeshComp: SkeletalMeshComponent) -> NoUse: boolean
BI_RemoveAllMaterialAnimDecalAttached() -> NoUse: boolean
BI_CreateSkeletalMeshActor() -> SkelMeshActor: SkeletalMeshActor
BI_SetAnimBP(AnimInstance: AnimInstance) -> NoUse: boolean
BI_DestroySkeletalMeshActor(SkelActor: SkeletalMeshActor) -> NoUse: boolean
BI_GetSkeletalMeshActors() -> SkelMeshActors: list of SkeletalMeshActor
BI_DeactivateAttachedParticles(NoDestroyComponent: boolean) -> NoUse: boolean
BI_ActivateAttachedParticles() -> NoUse: boolean
BI_SetVoiceSkillID(SkillID: integer) -> NoUse: boolean
BI_GetVoiceSkillID() -> SkillID: integer
BI_SetLimitLookAtRange(IsActive: boolean)
BI_ForceDisableLimitLookAt(Disable: boolean)
BI_SetForceUpdateLookAt(IsForceUpdate: boolean)
BI_DirectPlayMotion(DefaultAnim: AnimSequenceBase, LoopAnim: AnimSequenceBase, MotionBlendTime: number, StartOffsetTime: number) -> NoUse: boolean
```

### BPI_CharaExpression_AnimBP_C

Answered by `Dev038_AnimBP`, `Dev039_AnimBP`, `Dev250_AnimBP`, `Dev416_AnimBP`, `Dev421_AnimBP`, `Dev426_AnimBP`, `Dev618_AnimBP`, `Dev622_AnimBP`, `Dev627_AnimBP`, `Dev650_AnimBP`, `Npc605_AnimBP`, `Npc606_AnimBP`, `Npc607_AnimBP`, `Npc609_AnimBP`, `Npc610_AnimBP`, `Npc611_AnimBP`, `Npc612_AnimBP`, `Npc613_AnimBP`, `Npc614_AnimBP`, `Npc615_AnimBP`, `Npc616_AnimBP`, `Npc617_AnimBP`, `Npc617_AnimBP_Garden`, `Npc618_AnimBP`, `Npc624_AnimBP`, `Npc628_AnimBP`, `Npc629_AnimBP`, `Npc630_AnimBP`, `Npc632_AnimBP`, `Pla038_AnimBP`, `Pla060_AnimBP`, `Pla128_AnimBP`, `Pla355_AnimBP`, `Pla601_AnimBP`, `Pla601_AnimBP_Garden`, `Pla602_AnimBP`, `Pla603_AnimBP`, `Pla904_AnimBP`.

`/Game/Blueprints/Character/Base/BPI_CharaExpression_AnimBP.BPI_CharaExpression_AnimBP_C`, a kind of `Interface`.

```lua
SetExpressionEnable(Index: integer, Enable: boolean)
SetExpressionAttenuate(Index: integer, LidExpressionAttenuate: number, LipExpressionAttenuate: number)
SetHeadBlendFlag(BlendFlag: boolean)
SetHeadBlendAnimation(Animation: AnimSequenceBase)
SetRotateBlend(Enable: boolean, Val: number, BlendSpace: BlendSpace1D)
SetRotateIdleAnimation(RotateIdle: AnimSequenceBase)
SetRotateAlphaInterpSpeed(StartSpeed: number, EndSpeed: number)
```

### BPI_CharaFacialComponent_C

Answered by `Npc611`, `Npc611_Simple`.

`/Game/Blueprints/Character/Base/BPI_CharaFacialComponent.BPI_CharaFacialComponent_C`, a kind of `Interface`.

```lua
AddFacialComponent(ExpressionID: name)
DestroyFacialComponent()
GetFacialComponent() -> FacialMesh: SkeletalMeshComponent
```

### BPI_CharaIK_AnimBP_C

Answered by `Dev001_AnimBP`, `Dev002_AnimBP`, `Dev004_AnimBP`, `Dev008_AnimBP`, `Dev009_AnimBP`, `Dev011_AnimBP`, `Dev012_AnimBP`, `Dev013_AnimBP`, `Dev014_AnimBP`, `Dev016_AnimBP`, `Dev017_AnimBP`, `Dev019_AnimBP`, `Dev020_AnimBP`, `Dev021_AnimBP`, `Dev022_AnimBP`, `Dev023_AnimBP`, `Dev024_AnimBP`, `Dev025_AnimBP`, `Dev026_AnimBP`, `Dev027_AnimBP`, `Dev028_AnimBP`, `Dev029_AnimBP`, `Dev030_AnimBP`, `Dev032_AnimBP`, `Dev034_AnimBP`, `Dev035_AnimBP`, `Dev036_AnimBP`, `Dev037_AnimBP`, `Dev038_AnimBP`, `Dev039_AnimBP`, `Dev040_AnimBP`, `Dev041_AnimBP`, `Dev042_AnimBP`, `Dev043_AnimBP`, `Dev044_AnimBP`, `Dev045_AnimBP`, `Dev046_AnimBP`, `Dev047_AnimBP`, `Dev051_AnimBP`, `Dev052_AnimBP`, `Dev053_AnimBP`, `Dev054_AnimBP`, `Dev055_AnimBP`, `Dev056_AnimBP`, `Dev057_AnimBP`, `Dev058_AnimBP`, `Dev059_AnimBP`, `Dev060_AnimBP`, `Dev064_AnimBP`, `Dev065_AnimBP`, `Dev066_AnimBP`, `Dev067_AnimBP`, `Dev068_AnimBP`, `Dev069_AnimBP`, `Dev070_AnimBP`, `Dev072_AnimBP`, `Dev076_AnimBP`, `Dev077_AnimBP`, `Dev078_AnimBP`, `Dev079_AnimBP`, `Dev080_AnimBP`, `Dev081_AnimBP`, `Dev082_AnimBP`, `Dev083_AnimBP`, `Dev084_AnimBP`, `Dev085_AnimBP`, `Dev086_AnimBP`, `Dev087_AnimBP`, `Dev088_AnimBP`, `Dev089_AnimBP`, `Dev094_AnimBP`, `Dev095_AnimBP`, `Dev096_AnimBP`, `Dev097_AnimBP`, `Dev098_AnimBP`, `Dev099_AnimBP`, `Dev100_AnimBP`, `Dev103_AnimBP`, `Dev104_AnimBP`, `Dev105_AnimBP`, `Dev106_AnimBP`, `Dev107_AnimBP`, `Dev108_AnimBP`, `Dev111_AnimBP`, `Dev112_AnimBP`, `Dev113_AnimBP`, `Dev114_AnimBP`, `Dev116_AnimBP`, `Dev117_AnimBP`, `Dev118_AnimBP`, `Dev119_AnimBP`, `Dev120_AnimBP`, `Dev121_AnimBP`, `Dev122_AnimBP`, `Dev126_AnimBP`, `Dev127_AnimBP`, `Dev128_AnimBP`, `Dev129_AnimBP`, `Dev130_AnimBP`, `Dev131_AnimBP`, `Dev134_AnimBP`, `Dev135_AnimBP`, `Dev136_AnimBP`, `Dev137_AnimBP`, `Dev138_AnimBP`, `Dev139_AnimBP`, `Dev140_AnimBP`, `Dev141_AnimBP`, `Dev142_AnimBP`, `Dev144_AnimBP`, `Dev145_AnimBP`, `Dev146_AnimBP`, `Dev147_AnimBP`, `Dev148_AnimBP`, `Dev149_AnimBP`, `Dev152_AnimBP`, `Dev155_AnimBP`, `Dev156_AnimBP`, `Dev157_AnimBP`, `Dev158_AnimBP`, `Dev163_AnimBP`, `Dev164_AnimBP`, `Dev165_AnimBP`, `Dev166_AnimBP`, `Dev171_AnimBP`, `Dev172_AnimBP`, `Dev173_AnimBP`, `Dev174_AnimBP`, `Dev175_AnimBP`, `Dev178_AnimBP`, `Dev179_AnimBP`, `Dev180_AnimBP`, `Dev181_AnimBP`, `Dev182_AnimBP`, `Dev183_AnimBP`, `Dev188_AnimBP`, `Dev189_AnimBP`, `Dev190_AnimBP`, `Dev191_AnimBP`, `Dev192_AnimBP`, `Dev193_AnimBP`, `Dev194_AnimBP`, `Dev195_AnimBP`, `Dev198_AnimBP`, `Dev200_AnimBP`, `Dev201_AnimBP`, `Dev202_AnimBP`, `Dev203_AnimBP`, `Dev204_AnimBP`, `Dev205_AnimBP`, `Dev206_AnimBP`, `Dev207_AnimBP`, `Dev211_AnimBP`, `Dev212_AnimBP`, `Dev213_AnimBP`, `Dev214_AnimBP`, `Dev215_AnimBP`, `Dev216_AnimBP`, `Dev221_AnimBP`, `Dev222_AnimBP`, `Dev223_AnimBP`, `Dev224_AnimBP`, `Dev225_AnimBP`, `Dev226_AnimBP`, `Dev227_AnimBP`, `Dev231_AnimBP`, `Dev232_AnimBP`, `Dev233_AnimBP`, `Dev234_AnimBP`, `Dev235_AnimBP`, `Dev237_AnimBP`, `Dev238_AnimBP`, `Dev241_AnimBP`, `Dev242_AnimBP`, `Dev243_AnimBP`, `Dev244_AnimBP`, `Dev245_AnimBP`, `Dev246_AnimBP`, `Dev247_AnimBP`, `Dev248_AnimBP`, `Dev249_AnimBP`, `Dev250_AnimBP`, `Dev251_AnimBP`, `Dev254_AnimBP`, `Dev255_AnimBP`, `Dev256_AnimBP`, `Dev257_AnimBP`, `Dev258_AnimBP`, `Dev259_AnimBP`, `Dev260_AnimBP`, `Dev265_AnimBP`, `Dev265_Weapon_AnimBP`, `Dev266_AnimBP`, `Dev267_AnimBP`, `Dev268_AnimBP`, `Dev269_AnimBP`, `Dev270_AnimBP`, `Dev271_AnimBP`, `Dev272_AnimBP`, `Dev273_AnimBP`, `Dev274_AnimBP`, `Dev275_AnimBP`, `Dev278_AnimBP`, `Dev279_AnimBP`, `Dev280_AnimBP`, `Dev281_AnimBP`, `Dev282_AnimBP`, `Dev283_AnimBP`, `Dev287_AnimBP`, `Dev288_AnimBP`, `Dev289_AnimBP`, `Dev290_AnimBP`, `Dev291_AnimBP`, `Dev295_AnimBP`, `Dev296_AnimBP`, `Dev297_AnimBP`, `Dev298_AnimBP`, `Dev299_AnimBP`, `Dev300_AnimBP`, `Dev301_AnimBP`, `Dev302_AnimBP`, `Dev303_AnimBP`, `Dev304_AnimBP`, `Dev305_AnimBP`, `Dev310_AnimBP`, `Dev311_AnimBP`, `Dev312_AnimBP`, `Dev313_AnimBP`, `Dev314_AnimBP`, `Dev315_AnimBP`, `Dev316_AnimBP`, `Dev317_AnimBP`, `Dev317_AnimBP_Ex0`, `Dev318_AnimBP`, `Dev319_AnimBP`, `Dev322_AnimBP`, `Dev323_AnimBP`, `Dev324_AnimBP`, `Dev325_AnimBP`, `Dev326_AnimBP`, `Dev327_AnimBP`, `Dev330_AnimBP`, `Dev331_AnimBP`, `Dev332_AnimBP`, `Dev333_AnimBP`, `Dev334_AnimBP`, `Dev335_AnimBP`, `Dev336_AnimBP`, `Dev337_AnimBP`, `Dev341_AnimBP`, `Dev342_AnimBP`, `Dev343_AnimBP`, `Dev344_AnimBP`, `Dev345_AnimBP`, `Dev346_AnimBP`, `Dev350_AnimBP`, `Dev351_AnimBP`, `Dev352_AnimBP`, `Dev353_AnimBP`, `Dev354_AnimBP`, `Dev355_AnimBP`, `Dev356_AnimBP`, `Dev357_AnimBP`, `Dev358_AnimBP`, `Dev359_AnimBP`, `Dev381_AnimBP`, `Dev385_AnimBP`, `Dev386_AnimBP`, `Dev387_AnimBP`, `Dev391_AnimBP`, `Dev392_AnimBP`, `Dev393_AnimBP`, `Dev394_AnimBP`, `Dev395_AnimBP`, `Dev396_AnimBP`, `Dev401_AnimBP`, `Dev402_AnimBP`, `Dev403_AnimBP`, `Dev404_AnimBP`, `Dev405_AnimBP`, `Dev406_AnimBP`, `Dev407_AnimBP`, `Dev408_AnimBP`, `Dev409_AnimBP`, `Dev410_AnimBP`, `Dev416_AnimBP`, `Dev417_AnimBP`, `Dev421_AnimBP`, `Dev422_AnimBP`, `Dev426_AnimBP`, `Dev427_AnimBP`, `Dev431_AnimBP`, `Dev432_AnimBP`, `Dev451_AnimBP`, `Dev460_AnimBP`, `Dev501_AnimBP`, `Dev502_AnimBP`, `Dev503_AnimBP`, `Dev504_AnimBP`, `Dev505_AnimBP`, `Dev506_AnimBP`, `Dev507_AnimBP`, `Dev508_AnimBP`, `Dev509_AnimBP`, `Dev510_AnimBP`, `Dev511_AnimBP`, `Dev512_AnimBP`, `Dev513_AnimBP`, `Dev514_AnimBP`, `Dev515_AnimBP`, `Dev516_AnimBP`, `Dev517_AnimBP`, `Dev518_AnimBP`, `Dev519_AnimBP`, `Dev618_AnimBP`, `Dev621_AnimBP`, `Dev622_AnimBP`, `Dev625_AnimBP`, `Dev626_AnimBP`, `Dev627_AnimBP`, `Dev641_AnimBP`, `Dev642_AnimBP`, `Dev643_AnimBP`, `Dev646_AnimBP`, `Dev647_AnimBP`, `Dev648_AnimBP`, `Dev649_AnimBP`, `Dev650_AnimBP`, `Dev651_AnimBP`, `MapDaathEnemyBase_AnimBP`, `Npc604_AnimBP`, `Npc604_AnimBP_Garden`, `Npc605_AnimBP`, `Npc606_AnimBP`, `Npc607_AnimBP`, `Npc609_AnimBP`, `Npc610_AnimBP`, `Npc611_AnimBP`, `Npc612_AnimBP`, `Npc613_AnimBP`, `Npc614_AnimBP`, `Npc615_AnimBP`, `Npc616_AnimBP`, `Npc617_AnimBP`, `Npc617_AnimBP_Garden`, `Npc618_AnimBP`, `Npc623_AnimBP`, `Npc624_AnimBP`, `Npc625_AnimBP`, `Npc628_AnimBP`, `Npc629_AnimBP`, `Npc631_AnimBP_fat`, `Npc631_AnimBP_slim`, `Npc632_AnimBP`, `Npc702_AnimBP`, `Npc703_AnimBP`, `Npc751_AnimBP`, `Npc752_AnimBP`, `Pla038_AnimBP`, `Pla059_AnimBP`, `Pla060_AnimBP`, `Pla128_AnimBP`, `Pla289_AnimBP`, `Pla355_AnimBP`, `Pla601_AnimBP`, `Pla601_AnimBP_Garden`, `Pla602_AnimBP`, `Pla603_AnimBP`, `Pla630_AnimBP`, `Pla901_AnimBP`, `Pla902_AnimBP`, `Pla903_AnimBP`, `Pla904_AnimBP`, `dev452_AnimBP`, `dev454_AnimBP`, `dev455_AnimBP`, `dev456_AnimBP`, `dev457_AnimBP`, `dev458_AnimBP`, `dev459_AnimBP`.

`/Game/Blueprints/Character/Base/BPI_CharaIK_AnimBP.BPI_CharaIK_AnimBP_C`, a kind of `Interface`.

```lua
SetRootOffsetEnable(Enable: boolean)
SetRootOffset(Offset: Vector, DeltaRotation: Rotator)
SetLegIKEnable(Enable: boolean, Immediately: boolean)
SetLegIKEffector(Index: integer, Location: Vector, DeltaRotation: Rotator)
SetLegIKTarget(Index: integer, Location: Vector)
SetHeadIKEnable(Enable: boolean, Immediately: boolean)
SetHeadIKRotation(Index: integer, Rotation: Rotator)
SetEyeIKEnable(Enable: boolean, Immediately: boolean)
SetEyeIKRotation(Index: integer, Rotation: Rotator)
SetLookAtEnable(Enable: boolean)
SetBodyIKEnable(Enable: boolean, Immediately: boolean)
SetFloatingIKPerch(Alpha: number)
SetPrimaryWorldOffsetBoneTrans(Trans: Transform, BlendAlpha: number)
SetEnableBoneTrans(IsEnable: boolean)
SetWorldOffsetBoneTranses(Transes: list of Transform, TransAlphas: list of number)
SetInvalidLegIK(Invalid: boolean, Index: integer)
SetHeadIKRotationTick(Index: integer, Rotation: Rotator, DeltaTime: number)
InvalidLookAt(Invalid: boolean)
ChangeTwistAsset(Index: integer)
SetHeadIKInterpSpeed(NewSpeed: number)
```

### BPI_CharaLipSync_C

Answered by `CharaBaseLight`, `CharaBase`.

`/Game/Blueprints/Character/Base/BPI_CharaLipSync.BPI_CharaLipSync_C`, a kind of `Interface`.

```lua
PlayLipSync(PlayLipSync: CharaLipSync, IsLoop: boolean)
StopLipSync()
PlayDefaultBlink()
StopDefaultBlink()
PlaySpeakingMotion()
StopSpeakingMotion()
BI_SetNPCCollision() -> ret: boolean
BI_SetHeadIKSpeed(Speed: number)
BI_SetLipClearDelay(Delay: number)
```

### BPI_Chara_AnimBP_C

Answered by `Dev001_AnimBP`, `Dev002_AnimBP`, `Dev004_AnimBP`, `Dev008_AnimBP`, `Dev009_AnimBP`, `Dev011_AnimBP`, `Dev012_AnimBP`, `Dev013_AnimBP`, `Dev014_AnimBP`, `Dev016_AnimBP`, `Dev017_AnimBP`, `Dev019_AnimBP`, `Dev020_AnimBP`, `Dev021_AnimBP`, `Dev022_AnimBP`, `Dev023_AnimBP`, `Dev024_AnimBP`, `Dev025_AnimBP`, `Dev026_AnimBP`, `Dev027_AnimBP`, `Dev028_AnimBP`, `Dev029_AnimBP`, `Dev030_AnimBP`, `Dev032_AnimBP`, `Dev034_AnimBP`, `Dev035_AnimBP`, `Dev036_AnimBP`, `Dev037_AnimBP`, `Dev038_AnimBP`, `Dev039_AnimBP`, `Dev040_AnimBP`, `Dev041_AnimBP`, `Dev042_AnimBP`, `Dev043_AnimBP`, `Dev044_AnimBP`, `Dev045_AnimBP`, `Dev046_AnimBP`, `Dev047_AnimBP`, `Dev051_AnimBP`, `Dev052_AnimBP`, `Dev053_AnimBP`, `Dev054_AnimBP`, `Dev055_AnimBP`, `Dev056_AnimBP`, `Dev057_AnimBP`, `Dev058_AnimBP`, `Dev059_AnimBP`, `Dev060_AnimBP`, `Dev064_AnimBP`, `Dev065_AnimBP`, `Dev066_AnimBP`, `Dev067_AnimBP`, `Dev068_AnimBP`, `Dev069_AnimBP`, `Dev070_AnimBP`, `Dev072_AnimBP`, `Dev076_AnimBP`, `Dev077_AnimBP`, `Dev078_AnimBP`, `Dev079_AnimBP`, `Dev080_AnimBP`, `Dev081_AnimBP`, `Dev082_AnimBP`, `Dev083_AnimBP`, `Dev084_AnimBP`, `Dev085_AnimBP`, `Dev086_AnimBP`, `Dev087_AnimBP`, `Dev088_AnimBP`, `Dev089_AnimBP`, `Dev094_AnimBP`, `Dev095_AnimBP`, `Dev096_AnimBP`, `Dev097_AnimBP`, `Dev098_AnimBP`, `Dev099_AnimBP`, `Dev100_AnimBP`, `Dev103_AnimBP`, `Dev104_AnimBP`, `Dev105_AnimBP`, `Dev106_AnimBP`, `Dev107_AnimBP`, `Dev108_AnimBP`, `Dev111_AnimBP`, `Dev112_AnimBP`, `Dev113_AnimBP`, `Dev114_AnimBP`, `Dev116_AnimBP`, `Dev117_AnimBP`, `Dev118_AnimBP`, `Dev119_AnimBP`, `Dev120_AnimBP`, `Dev121_AnimBP`, `Dev122_AnimBP`, `Dev126_AnimBP`, `Dev127_AnimBP`, `Dev128_AnimBP`, `Dev129_AnimBP`, `Dev130_AnimBP`, `Dev131_AnimBP`, `Dev134_AnimBP`, `Dev135_AnimBP`, `Dev136_AnimBP`, `Dev137_AnimBP`, `Dev138_AnimBP`, `Dev139_AnimBP`, `Dev140_AnimBP`, `Dev141_AnimBP`, `Dev142_AnimBP`, `Dev144_AnimBP`, `Dev145_AnimBP`, `Dev146_AnimBP`, `Dev147_AnimBP`, `Dev148_AnimBP`, `Dev149_AnimBP`, `Dev152_AnimBP`, `Dev155_AnimBP`, `Dev156_AnimBP`, `Dev157_AnimBP`, `Dev158_AnimBP`, `Dev163_AnimBP`, `Dev164_AnimBP`, `Dev165_AnimBP`, `Dev166_AnimBP`, `Dev171_AnimBP`, `Dev172_AnimBP`, `Dev173_AnimBP`, `Dev174_AnimBP`, `Dev175_AnimBP`, `Dev178_AnimBP`, `Dev179_AnimBP`, `Dev180_AnimBP`, `Dev181_AnimBP`, `Dev182_AnimBP`, `Dev183_AnimBP`, `Dev188_AnimBP`, `Dev189_AnimBP`, `Dev190_AnimBP`, `Dev191_AnimBP`, `Dev192_AnimBP`, `Dev193_AnimBP`, `Dev194_AnimBP`, `Dev195_AnimBP`, `Dev198_AnimBP`, `Dev200_AnimBP`, `Dev201_AnimBP`, `Dev202_AnimBP`, `Dev203_AnimBP`, `Dev204_AnimBP`, `Dev205_AnimBP`, `Dev206_AnimBP`, `Dev207_AnimBP`, `Dev211_AnimBP`, `Dev212_AnimBP`, `Dev213_AnimBP`, `Dev214_AnimBP`, `Dev215_AnimBP`, `Dev216_AnimBP`, `Dev221_AnimBP`, `Dev222_AnimBP`, `Dev223_AnimBP`, `Dev224_AnimBP`, `Dev225_AnimBP`, `Dev226_AnimBP`, `Dev227_AnimBP`, `Dev231_AnimBP`, `Dev232_AnimBP`, `Dev233_AnimBP`, `Dev234_AnimBP`, `Dev235_AnimBP`, `Dev237_AnimBP`, `Dev238_AnimBP`, `Dev241_AnimBP`, `Dev242_AnimBP`, `Dev243_AnimBP`, `Dev244_AnimBP`, `Dev245_AnimBP`, `Dev246_AnimBP`, `Dev247_AnimBP`, `Dev248_AnimBP`, `Dev249_AnimBP`, `Dev250_AnimBP`, `Dev251_AnimBP`, `Dev254_AnimBP`, `Dev255_AnimBP`, `Dev256_AnimBP`, `Dev257_AnimBP`, `Dev258_AnimBP`, `Dev259_AnimBP`, `Dev260_AnimBP`, `Dev265_AnimBP`, `Dev265_Weapon_AnimBP`, `Dev266_AnimBP`, `Dev267_AnimBP`, `Dev268_AnimBP`, `Dev269_AnimBP`, `Dev270_AnimBP`, `Dev271_AnimBP`, `Dev272_AnimBP`, `Dev273_AnimBP`, `Dev274_AnimBP`, `Dev275_AnimBP`, `Dev278_AnimBP`, `Dev279_AnimBP`, `Dev280_AnimBP`, `Dev281_AnimBP`, `Dev282_AnimBP`, `Dev283_AnimBP`, `Dev287_AnimBP`, `Dev288_AnimBP`, `Dev289_AnimBP`, `Dev290_AnimBP`, `Dev291_AnimBP`, `Dev295_AnimBP`, `Dev296_AnimBP`, `Dev297_AnimBP`, `Dev298_AnimBP`, `Dev299_AnimBP`, `Dev300_AnimBP`, `Dev301_AnimBP`, `Dev302_AnimBP`, `Dev303_AnimBP`, `Dev304_AnimBP`, `Dev305_AnimBP`, `Dev310_AnimBP`, `Dev311_AnimBP`, `Dev312_AnimBP`, `Dev313_AnimBP`, `Dev314_AnimBP`, `Dev315_AnimBP`, `Dev316_AnimBP`, `Dev317_AnimBP`, `Dev317_AnimBP_Ex0`, `Dev318_AnimBP`, `Dev319_AnimBP`, `Dev322_AnimBP`, `Dev323_AnimBP`, `Dev324_AnimBP`, `Dev325_AnimBP`, `Dev326_AnimBP`, `Dev327_AnimBP`, `Dev330_AnimBP`, `Dev331_AnimBP`, `Dev332_AnimBP`, `Dev333_AnimBP`, `Dev334_AnimBP`, `Dev335_AnimBP`, `Dev336_AnimBP`, `Dev337_AnimBP`, `Dev341_AnimBP`, `Dev342_AnimBP`, `Dev343_AnimBP`, `Dev344_AnimBP`, `Dev345_AnimBP`, `Dev346_AnimBP`, `Dev350_AnimBP`, `Dev351_AnimBP`, `Dev352_AnimBP`, `Dev353_AnimBP`, `Dev354_AnimBP`, `Dev355_AnimBP`, `Dev356_AnimBP`, `Dev357_AnimBP`, `Dev358_AnimBP`, `Dev359_AnimBP`, `Dev381_AnimBP`, `Dev385_AnimBP`, `Dev386_AnimBP`, `Dev387_AnimBP`, `Dev391_AnimBP`, `Dev392_AnimBP`, `Dev393_AnimBP`, `Dev394_AnimBP`, `Dev395_AnimBP`, `Dev396_AnimBP`, `Dev401_AnimBP`, `Dev402_AnimBP`, `Dev403_AnimBP`, `Dev404_AnimBP`, `Dev405_AnimBP`, `Dev406_AnimBP`, `Dev407_AnimBP`, `Dev408_AnimBP`, `Dev409_AnimBP`, `Dev410_AnimBP`, `Dev416_AnimBP`, `Dev417_AnimBP`, `Dev421_AnimBP`, `Dev422_AnimBP`, `Dev426_AnimBP`, `Dev427_AnimBP`, `Dev431_AnimBP`, `Dev432_AnimBP`, `Dev451_AnimBP`, `Dev460_AnimBP`, `Dev501_AnimBP`, `Dev502_AnimBP`, `Dev503_AnimBP`, `Dev504_AnimBP`, `Dev505_AnimBP`, `Dev506_AnimBP`, `Dev507_AnimBP`, `Dev508_AnimBP`, `Dev509_AnimBP`, `Dev510_AnimBP`, `Dev511_AnimBP`, `Dev512_AnimBP`, `Dev513_AnimBP`, `Dev514_AnimBP`, `Dev515_AnimBP`, `Dev516_AnimBP`, `Dev517_AnimBP`, `Dev518_AnimBP`, `Dev519_AnimBP`, `Dev618_AnimBP`, `Dev621_AnimBP`, `Dev622_AnimBP`, `Dev625_AnimBP`, `Dev626_AnimBP`, `Dev627_AnimBP`, `Dev641_AnimBP`, `Dev642_AnimBP`, `Dev643_AnimBP`, `Dev646_AnimBP`, `Dev647_AnimBP`, `Dev648_AnimBP`, `Dev649_AnimBP`, `Dev650_AnimBP`, `Dev651_AnimBP`, `Npc604_AnimBP`, `Npc604_AnimBP_Garden`, `Npc605_AnimBP`, `Npc606_AnimBP`, `Npc607_AnimBP`, `Npc609_AnimBP`, `Npc610_AnimBP`, `Npc611_AnimBP`, `Npc612_AnimBP`, `Npc613_AnimBP`, `Npc614_AnimBP`, `Npc615_AnimBP`, `Npc616_AnimBP`, `Npc617_AnimBP`, `Npc617_AnimBP_Garden`, `Npc618_AnimBP`, `Npc623_AnimBP`, `Npc624_AnimBP`, `Npc625_AnimBP`, `Npc628_AnimBP`, `Npc629_AnimBP`, `Npc630_AnimBP`, `Npc631_AnimBP_fat`, `Npc631_AnimBP_slim`, `Npc632_AnimBP`, `Npc702_AnimBP`, `Npc703_AnimBP`, `Npc751_AnimBP`, `Npc752_AnimBP`, `Pla038_AnimBP`, `Pla059_AnimBP`, `Pla060_AnimBP`, `Pla128_AnimBP`, `Pla289_AnimBP`, `Pla355_AnimBP`, `Pla601_AnimBP`, `Pla601_AnimBP_Garden`, `Pla602_AnimBP`, `Pla603_AnimBP`, `Pla630_AnimBP`, `Pla901_AnimBP`, `Pla902_AnimBP`, `Pla903_AnimBP`, `Pla904_AnimBP`, `dev452_AnimBP`, `dev454_AnimBP`, `dev455_AnimBP`, `dev456_AnimBP`, `dev457_AnimBP`, `dev458_AnimBP`, `dev459_AnimBP`.

`/Game/Blueprints/Character/Base/BPI_Chara_AnimBP.BPI_Chara_AnimBP_C`, a kind of `Interface`.

```lua
GetAnimationMode() -> ModeCurrent: E_CHARA_ANIMATION_MODE, ModePrevious: E_CHARA_ANIMATION_MODE
SetAnimationMode(Mode: E_CHARA_ANIMATION_MODE, BlendTime: number)
GetDefaultAnimation() -> AnimSequenceBase
SetDefaultAnimation(Animation: AnimSequenceBase)
SetPoseWeightTable(PoseWeightTable: CustomPoseWeightTable)
GetMumbleAnimation() -> AnimSequenceBase
SetMumbleAnimation(Animation: AnimSequenceBase)
SetMumbleEnable(Enable: boolean)
SetBoneMotionEnable(Enable: boolean)
```

### BPI_DevilEncount_C

Answered by `DevilBaseLight`, `DevilBase`.

`/Game/Blueprints/Character/Base/BPI_DevilEncount.BPI_DevilEncount_C`, a kind of `Interface`.

```lua
BPI_CallEncount_ForAttack()
BPI_GetSymbolComponent() -> Component: ActorComponent
BPI_SymbolOnWater() -> OnWater: boolean
BPI_DestroyComponents_ForMapSymbol()
```

### BPI_DevilPerformance_C

Answered by `DevilBaseLight`, `DevilBase`.

`/Game/Blueprints/Character/Base/BPI_DevilPerformance.BPI_DevilPerformance_C`, a kind of `Interface`.

```lua
GeneralDeadPlayStart() -> NoUse: boolean
FreezeDeadPlay() -> NoUse: boolean
FreezeDeadPlayStart() -> NoUse: boolean
FreezeDeadSetTime(Sec: number) -> NoUse: boolean
PhysicsDeadPlayStart() -> NoUse: boolean
SummonPlayStart() -> NoUse: boolean
ReturnPlayStart() -> NoUse: boolean
ReviveEnemyPlayStart() -> NoUse: boolean
ReviveNakamaPlayStart() -> NoUse: boolean
SpawnPlayStart() -> NoUse: boolean
BI_GetNpcCollisionActor() -> NpcCollisionActor: Actor
```

### BPI_DevilPerformanceCore_C

Answered by `DevilPerformanceComponent`.

`/Game/Blueprints/Character/Base/BPI_DevilPerformanceCore.BPI_DevilPerformanceCore_C`, a kind of `Interface`.

```lua
BI_BeginDeathAction(InOption: integer, DeadTimingOverride: boolean, DeadTiming: number) -> NoUse: boolean
BI_TimeLine_Dead_Update(DeadMaterialValue: number, StateMateialValue: number) -> NoUse: boolean
BI_TimeLine_Dead_Update_Freeze(DeadMaterialValue: number, StateMaterialValue: number) -> NoUse: boolean
BI_TimeLine_Dead_Update_Freeze_DMDither(DitherRate: number) -> NewParam1: boolean
BI_TimeLine_Dead_BreakDown() -> NoUse: boolean
BI_TimeLine_Dead_Finished() -> NoUse: boolean
BI_TimeLine_Dead_SpawnParticle() -> NoUse: boolean
BI_TimeLine_Dead_StopMotion() -> NoUse: boolean
BI_TimeLine_Dead_Dead() -> NoUse: boolean
BI_BeginReviveAction(IsSymbol: boolean) -> NoUse: boolean
BI_TimeLine_Revive_Update_Enemy(Value: number) -> NewParam1: boolean
BI_TimeLine_Revive_Finished_Enemy() -> NoUse: boolean
BI_TimeLine_Revive_ParticleOn_Enemy() -> NoUse: boolean
BI_TimeLine_Revive_Update_Nakama(Value: number) -> NoUse: boolean
BI_TimeLine_Revive_Finished_Nakama() -> NoUse: boolean
BI_TimeLine_Revive_ParticleOn_Nakama() -> NoUse: boolean
BI_BeginSpawn(IsSymbol: boolean, PlayMotion: boolean, IsInstantEvent: boolean) -> NoUse: boolean
BI_TimeLine_Spawn_Update(Value: number) -> NoUse: boolean
BI_TimeLine_Spawn_Finished() -> NoUse: boolean
BI_TimeLine_Spawn_SpawnDecal() -> NoUse: boolean
BI_TimeLine_Spawn_SpawnEffect() -> NoUse: boolean
BI_TimeLine_Spawn_SpawnMotion() -> NoUse: boolean
BI_TimeLine_Spawn_SpawnEffectVisibleOn() -> NoUse: boolean
BI_BeginReturnAction(PlayRate: number, IsInstantEvnet: boolean) -> NoUse: boolean
BI_TimeLine_Return_Update(Value: number) -> NoUse: boolean
BI_TimeLine_Return_Finished() -> NoUse: boolean
BI_TimeLine_Return_ParticleOff() -> NoUse: boolean
BI_BeginSummonAction(CurrentStatus: integer, IsSymbol: boolean, Immediate: boolean, IsInstantEvent: boolean) -> NoUse: boolean
BI_TimeLine_Summon_Update(Value: number) -> NoUse: boolean
BI_TimeLine_Summon_Finished() -> NoUse: boolean
BI_TimeLine_Summon_ApplyBadStatus() -> NoUse: boolean
BI_AdjustMeshScale(isReset: boolean, isSymbol: boolean) -> NoUse: boolean
BI_ResetDeadMaterial() -> NoUse: boolean
BI_TimeLine_Spawn_Update_Sub(Value: number) -> NoUse: boolean
BI_TimeLine_Spawn_SpawnMotion_Sub() -> NoUse: boolean
BI_BeginRapidReturnAction() -> NoUse: boolean
BI_BeginRapidSummonAction(CurrentStatus: integer, IsSymbol: boolean, IsImmediately: boolean) -> NoUse: boolean
BI_TimeLine_Dead_CharaEffectDeactivate() -> NoUse: boolean
BI_TimeLine_Summon_EndOfSummon() -> NoUse: boolean
BI_SetReturnPerformance(Return: E_DEVIL_PERFORMANCE_TYPE) -> NoUse: boolean
```

### BPI_MapAttackDamager_C

Answered by `BP_MapSymbolCollision`, `Gimic_Chest_Base`, `MM_M061_EM2020`, `MapDaathEnemyBase`.

`/Game/Blueprints/Character/Base/BPI_MapAttackDamager.BPI_MapAttackDamager_C`, a kind of `Interface`.

```lua
BPI_ReceiveMapAttack(MapAttackData: MapAttackDamageData)
```

### BPI_MapAttacker_C

Answered by `Pla601`, `Pla603`, `Pla630`, `Pla901`.

`/Game/Blueprints/Character/Base/BPI_MapAttacker.BPI_MapAttacker_C`, a kind of `Interface`.

```lua
MapAttackEnd()
MapAttackActivate(bActivate: boolean, AttackID: integer)
```

### BPI_MaterialAnimCore_C

Answered by `MaterialAnimCoreComponent`.

`/Game/Blueprints/Character/Base/BPI_MaterialAnimCore.BPI_MaterialAnimCore_C`, a kind of `Interface`.

```lua
BI_SetScalarParam(ParamNames: list of name, Val: number) -> Nouse: boolean
BI_ResetScalarParam(ParamNmaes: list of name) -> NoUse: boolean
BI_SetVectorParam(ParamNames: list of name, Val: LinearColor) -> NoUse: boolean
BI_SetScalarParamByArray(Materials: list of MaterialInstanceDynamic, ParamNames: list of name, Val: number) -> NoUse: boolean
BI_SetVectorParamByArray(Materials: list of MaterialInstanceDynamic, ParamNames: list of name, Val: LinearColor) -> NoUse: boolean
BI_OutLineSwitch(Value: boolean) -> NoUse: boolean
BI_SelectFresnelSwitch(Value: boolean) -> NoUse: boolean
BI_SelectSwitch(Value: boolean) -> NoUSe: boolean
BI_GetAllMID() -> MID: list of MaterialInstanceDynamic
BI_ToggleDitherEnable() -> NoUse: boolean
BI_IsDitherEnable() -> IsEnable: boolean
BI_SetDitherEnable(IsEnable: boolean) -> NoUse: boolean
BI_SetDitherDistance(Distance: number, interpSec: number) -> NoUse: boolean
BI_ResetDitherDistance(InterpSec: number) -> NoUse: boolean
BI_UpdateDither(DeltaTime: number) -> CurrentDitherRate: number
BI_SetDitherRate(Rate: number, InterpSec: number) -> NoUse: boolean
BI_ResetDitherRate(InterpSec: number) -> NoUse: boolean
BI_RetrieveMIDs(ElementNo: list of integer) -> Materials: list of MaterialInstanceDynamic
BI_CalcMaterialAnimSettingSec(MaterialAnimSettings: list of MaterialAnimSetting_T) -> Sec: number
BI_InitializeMaterial(Mesh: MeshComponent) -> NoUse: boolean
BI_GetDitherRate() -> DitherRate: number
BI_GetDitherDistance() -> DitherDistance: number
BI_MultiMeshInitializeMaterial(Meshes: list of MeshComponent) -> NoUse: boolean
BI_ResetAllParam() -> NoUse: boolean
BI_AddMaterial(MeshComponent: MeshComponent) -> NoUse: boolean
```

### BPI_PlayerAnimNotifyReceiver_C

Answered by `PlayerBase`.

`/Game/Blueprints/Character/Base/BPI_PlayerAnimNotifyReceiver.BPI_PlayerAnimNotifyReceiver_C`, a kind of `Interface`.

```lua
Notify_ForceEnableMovementInput(EnableTime: number, bMovement: boolean, bRotate: boolean)
Notify_OnTurn()
Notify_SetAcceptableCancelAttack(bAcceptable: boolean)
Notify_Attacking(bAttacking: boolean)
Notify_BeginAttackTrail(Template: ParticleSystem, FirstSocket: name, SecondSocket: name)
Notify_EndAttackTrail()
Notify_JumpTakeOff()
OnGimmickBlown(ForwardVector: Vector)
Notify_WalkBrakeTrigger(bLeft_1: boolean, bLeft_2: boolean, bRight_1: boolean, bRight_2: boolean)
```

### BPI_PlayerDevilBase_C

Answered by `PlayerDevilBase`.

`/Game/Blueprints/Character/Base/BPI_PlayerDevilBase.BPI_PlayerDevilBase_C`, a kind of `Interface`.

```lua
BI_UpdateParam()
```

### BPI_PlayerInputReceiver_C

Answered by `PlayerBase`.

`/Game/Blueprints/Character/Base/BPI_PlayerInputReceiver.BPI_PlayerInputReceiver_C`, a kind of `Interface`.

```lua
Input_Jump()
Input_Attack()
Input_DownViewStart()
Input_DownViewCancel()
Input_BeginDash()
Input_EndDash()
IsDashing() -> bDashing: boolean
Input_ToggleAutoRun()
IsAutoRunning() -> bAutoRunning: boolean
```

### BPI_Player_AnimBP_C

Answered by `Pla038_AnimBP`, `Pla059_AnimBP`, `Pla060_AnimBP`, `Pla128_AnimBP`, `Pla289_AnimBP`, `Pla355_AnimBP`, `Pla601_AnimBP`, `Pla601_AnimBP_Garden`, `Pla602_AnimBP`, `Pla603_AnimBP`, `Pla630_AnimBP`, `Pla901_AnimBP`, `Pla902_AnimBP`, `Pla903_AnimBP`, `Pla904_AnimBP`.

`/Game/Blueprints/Character/Base/BPI_Player_AnimBP.BPI_Player_AnimBP_C`, a kind of `Interface`.

```lua
SetMovementVelocity(IdealVelocity: Vector, Input: Vector)
SetMovementRotation(MomentRotation: Rotator, SlopeRotation: Rotator)
SetMovementState(State: E_PLAYER_MOVEMENT_STATE)
SetMovementTurnState(State: boolean, Angle: number)
SetEventMotionVal(Input: Vector2D)
SetEventMotionTap(TapFlag: boolean)
SetEventMotionSpace(BlendSpace: BlendSpace, Index: integer)
TriggerLanding(JumpHeight: number)
MapAttackTrigger()
MapAttackEnd()
SetSwordOpen(bSwordOpen: boolean)
MapAttackReTrigger()
MapDamageTrigger()
MapDamageEnd()
TriggerJumping()
ImmediateFallTrigger()
SetRunMotionRate(RunRate: number)
```

### CharaBadStatus_C

Shows a figure's ailments on it: particles, marks, sounds.

`/Game/Blueprints/Character/Base/CharaBadStatus.CharaBadStatus_C`, a kind of `CharaBadStatusBase_C`.

```lua
OnInstantParticleFinished(PSystem: ParticleSystemComponent)
SetBadParticle_TypeB_DARKNESS(Asset: ParticleSystem)
SpawnDecal_Instant(DecalData: BadStatusDecal_T)
SetBadParticle_TypeB_MUD(Asset: ParticleSystem)
SetBadParticle_TypeB_SHOCK(Asset: ParticleSystem)
SetBadParticle_TypeB_BURN(Asset: ParticleSystem)
SetBadParticle_TypeB_STAN(Asset: ParticleSystem)
SpawnDecal(DecalSetting: BadStatusDecal_T)
PlayBadStatusSound(Sound: SoundAtomCue, Location: Vector)
SetBadParticle_Instant(Asset: ParticleSystem)
SetBadParticle_TypeD(Asset: ParticleSystem)
SetBadParticle(PSComp: ParticleSystemComponent, Asset: ParticleSystem)
SetBadParticle_TypeC(Asset: ParticleSystem)
SetBadParticle_TypeB(Asset: ParticleSystem, BadStatus: E_BAD_STATUS)
SetBadParticle_TypeA(Asset: ParticleSystem)
CalcBadStatus(State: integer)
SetUpState(BadStatus: list of E_BAD_STATUS) -> BadStatus: list of E_BAD_STATUS, State: integer
CalcBadStatusImpl(State: integer, Current: list of E_BAD_STATUS, Added: list of E_BAD_STATUS, Remove: list of E_BAD_STATUS) -> Current: list of E_BAD_STATUS, Added: list of E_BAD_STATUS, Remove: list of E_BAD_STATUS
ApplyCharaStatus(State: integer, IsNoCureEffect: boolean, IsLacerationDamage: boolean)
UpdateTypeA(DeltaSec: number)
UpdateTypeB(DeltaSec: number)
UpdateTypeC(DeltaSec: number)
UpdateTypeD(DeltaSec: number)
UpdateSurfaceMaterial()
UpdateDecal()
ResetPSComp(PSComp: ParticleSystemComponent) -> PSComp: ParticleSystemComponent
Update_PSLocation(SPComp: ParticleSystemComponent, State: E_BAD_STATUS) -> SPComp: ParticleSystemComponent
IsIncludeStatus(Data: E_BAD_STATUS, List: list of E_BAD_STATUS) -> List: list of E_BAD_STATUS, IsInclude: boolean, Index: integer
UpdateBadStateDirectioin(DeltaSec: number)
ResetEffectImpl()
UpdateAddStatusDirection()
UpdateAddStatusDirectionImpl(ParticleArray: list of BadStatusParticles_T, DecalArray: list of BadStatusDecal_T) -> ParticleArray: list of BadStatusParticles_T, DecalArray: list of BadStatusDecal_T
UpdateRemoveStatusDirection()
UpdateRemoveStatusDirectionImpl(Array: list of BadStatusParticles_T) -> Array: list of BadStatusParticles_T
PickupSurfaceStatusMaterial(State: integer, BeforeState: list of E_BAD_STATUS) -> BeforeState: list of E_BAD_STATUS, ret: list of E_BAD_STATUS, IsNeedResetMaterial: boolean
UpdateRemoveDamageDirectionImpl(Array: list of BadStatusParticles_T) -> Array: list of BadStatusParticles_T
InitializeImpl()
IsSameArray(A: list of E_BAD_STATUS, B: list of E_BAD_STATUS) -> A: list of E_BAD_STATUS, B: list of E_BAD_STATUS, IsSame: boolean
InstantEmitterCheck()
ActivateBadStatusParticle()
```

### CharaBadStatusBase_C

Shows a figure's ailments on it: particles, marks, sounds.

`/Game/Blueprints/Character/Base/CharaBadStatusBase.CharaBadStatusBase_C`, a kind of `ActorComponent`.

```lua
PickUpStatus(State: integer) -> ret: list of E_BAD_STATUS
PickUpOnBit(Src: integer, Current: integer) -> On: integer
PickUpOffBit(Src: integer, Current: integer) -> Off: integer
PickUpDifferenceBit(Origin: integer, Input: integer) -> ret: integer
PickUpSurfaceStatus(state: integer, BeforeStatus: E_BAD_STATUS) -> ret: E_BAD_STATUS, IsNeedResetMaterial: boolean
UpdateBadStatusParticle()
FindBadStatusSocketName(BadParticleSettings: list of BadStatusParticles_T, Appear: E_CHARA_BAD_STATUS_APPEAR) -> BadParticleSettings: list of BadStatusParticles_T, SocketName: name
RegisterTarget(Mesh: SkeletalMeshComponent)
GetCurrentSurfaceMaterial() -> SurfaceMaterial: list of E_BAD_STATUS
ResetEffect()
ResetBadStatusMaterial()
IsRegistered() -> IsRegistered: boolean
SetParticleTemplate(PSComp: ParticleSystemComponent, Template: ParticleSystem, Scale: number) -> PSComp: ParticleSystemComponent
PickUpParticleSettings(Kind: E_BAD_STATUS) -> ParticleSettings: list of BadStatusParticles_T
GetTargetMesh() -> ParticleSettings: SkeletalMeshComponent
SetCurrentSurfaceMaterial(Surface: list of E_BAD_STATUS) -> Surface: list of E_BAD_STATUS
PickUpBothExistBit(Origin: integer, Input: integer) -> ret: integer
Initialize()
HasBadStatus() -> HasBadStatus: boolean
SetHasBadStatus(Has: boolean)
SetCharaBaseAccessor(Accessor: BPI_CharaBaseAccessor_C)
PickUpDecalSettings(Kind: E_BAD_STATUS) -> DecalSettings: list of BadStatusDecal_T
ResetBadStatusScale()
```

### CharaBase_C

Every figure in the game world comes from it: motion, look, voice, ailments, the weapon in the hand. It also has the functions of [`CustomPawn`](../classes/CustomPawn.md).

`/Game/Blueprints/Character/Base/CharaBase.CharaBase_C`, a kind of `CustomPawn`.

```lua
StopInstantMaterialAnimation()
ControlUplifting()
InstantMaterialAnimation_Impl(Slot: E_CHARA_MATERIAL_ANIMATION_SLOT, ElementNo: list of integer, MaterialAnimSetting: list of MaterialAnimSetting_T, IsForward: boolean)
InstantMaterialAnimationSlot4(ElementNo: list of integer, MaterialAnimSetting: list of MaterialAnimSetting_T, IsForward: boolean)
InstantMaterialAnimationSlot3(ElementNo: list of integer, MaterialAnimSetting: list of MaterialAnimSetting_T, IsForward: boolean)
InstantMaterialAnimationSlot2(ElementNo: list of integer, MaterialAnimSetting: list of MaterialAnimSetting_T, IsForward: boolean)
InstantMaterialAnimationSlot1(ElementNo: list of integer, MaterialAnimSetting: list of MaterialAnimSetting_T, IsForward: boolean)
InstantMaterialAnimationSlot0(ElementNo: list of integer, MaterialAnimSetting: list of MaterialAnimSetting_T, IsForward: boolean)
InstantMaterialAnimation(Slot: E_CHARA_MATERIAL_ANIMATION_SLOT, ElementNo: list of integer, MaterialAnimSetting: list of MaterialAnimSetting_T, IsForward: boolean, IsOnlyFirstTime: boolean)
OnTransformUpdatedForIK(Teleport: boolean)
ControlBadStatusParticles(Delata: number)
ControlAura()
Evt_C_Dir()
Evt_C_Move()
StopCharaShake()
CharaShake(Magnitude: number, DurationSec: number)
Act Fusion Release()
Act Fusion Prepare()
ResetBadStatusMaterialParameter()
Evt_EndAlmostYugami()
Evt_StartAlmostYugami()
PrintNames(Title: string, names: list of name)
UpdateSurfaceBadStatus(CurrentStatus: integer)
ReplayPresentMotion()
BadStatusMaterialOff(OffBadStatus: list of E_BAD_STATUS)
BadStatusMaterialOn(OnBadStatus: list of E_BAD_STATUS)
Evt_ResetBadStatusMaterial()
Evt_ResetEffect()
Evt_UpdateCharaState(State: integer, IsNoCureEffect: boolean, IsLacerationDamage: boolean)
PlayMotion(MotionID: E_CHARA_MOTION_ID, IsUseDuration: boolean, Duration: number, IsUseBlendTimeOverride: boolean, BlendTimeOverride: number, StartOffsetTime: number)
StopMotion()
PauseMotion()
ResumeMotion()
SetLegIKEnable(Enable: boolean, Immediately: boolean)
SetHeadIKEnable(Enable: boolean, Immediately: boolean)
SetEyeIKEnable(Enable: boolean, Immediately: boolean)
InitializeIK()
UpdateIK(DeltaTime: number)
UpdateSink(DeltaTime: number, Array: list of CharaSinkTesterInterface_C) -> Array: list of CharaSinkTesterInterface_C, Offset: Vector
ApplySinkOffset()
LookAt(Point: SceneComponent, Socket: name)
LoadMotion()
InitializeMaterial()
OutLineSwitch(value: boolean)
SelectFresnelSwitch(value: boolean)
SelectSwitch(value: boolean)
SetEffectBySocket(targetEffect: ParticleSystem, socketName: name)
GetSocketTransform(socketName: name) -> retValue: Transform
Act_Death(InOption: integer, DeadTimingOverride: boolean, DeadTiming: number)
GetActionState(inAction: E_CHARA_ACTION_TYPE) -> retValue: integer
SetActionState(inAction: E_CHARA_ACTION_TYPE, state: integer)
IsActionRun(inAction: E_CHARA_ACTION_TYPE) -> retValue: boolean
ExecuteAction(inAction: E_CHARA_ACTION_TYPE, InOptionByte: integer, InOptionInt: integer, InOptionFloat: number)
IsMotionFinished(motionID: E_CHARA_MOTION_ID) -> retValue: boolean
FootGround() -> isHit: boolean
MoveFunc()
MoveTo(time: number, to: Vector)
CallEvent(deltaTime: number)
DirFunc()
DirTo(interpValue: number, to: Vector)
Act_RunToUnit(targetUnit: CharaBase_C, time: number, dirInterp: number, finishedMotion: E_CHARA_MOTION_ID, Offset Dest Deg: number)
UpdateAction()
Act_BackStep(AvoidDirection: integer)
UpdateRunToUnit()
UpdateBackStep()
GetNowMotionID() -> retValue: E_CHARA_MOTION_ID
ResetScalarParam(ParamNames: list of name) -> ParamNames: list of name
SetScalarParam(ParamNames: list of name, Val: number) -> ParamNames: list of name
Act_Revive()
SetAuraEffect(EffectTemplate: ParticleSystem)
SetParticleTemplate(TargetParticleSys: ParticleSystemComponent, Template: ParticleSystem, Scale: number, RelativeScale: boolean) -> TargetParticleSys: ParticleSystemComponent
SetAura(Aura: E_CHARA_AURA_TYPE)
RemoveAura(Aura: E_CHARA_AURA_TYPE)
AdaptAura()
GetValidIdolMotionIDs() -> IDs: list of E_CHARA_MOTION_ID
Act_RunToLocation(DestLocation: Vector, LookLocation: Vector, time: number, dirInterp: number, finishedMotion: E_CHARA_MOTION_ID)
AdjustValidMotionID(MotionID: E_CHARA_MOTION_ID) -> ValidMotionID: E_CHARA_MOTION_ID
ApplyBadStatus(Status: integer, IsNoCureEffect: boolean, IsLacerationDamage: boolean)
ParalyzeMotionCtrl()
SetBodyIKEnable(Enable: boolean, Immediately: boolean)
SetNotifyApplyHit(IsNotified: boolean, NotifyType: E_ANIM_NOTIFY_APPLY_HIT_TYPE)
IsNotifyApplyHit() -> IsNotified: boolean, NotifyType: list of E_ANIM_NOTIFY_APPLY_HIT_TYPE
ToggleDitherEnable()
IsDitherEnable() -> IsEnable: boolean
SetDitherEnable(IsEnable: boolean)
SetAllVisibility(IsVisible: boolean)
Act_RunToLocation_NoDir(Location: Vector, time: number, dirInterp: number, finishedMotion: E_CHARA_MOTION_ID)
BattlePlayMotion(MotionID: E_CHARA_MOTION_ID, IsUseDuration: boolean, Duration: number, IsUseBlendTimeOverride: boolean, BlendTimeOverride: number, StartOffsetTime: number)
UpdateFreeze(newBadStatus: integer)
MoveWorldOffset(DeltaVec: Vector)
ApplyBattleCollisionResponse(isBattleSetting: boolean)
IsSameMotion(motionID: E_CHARA_MOTION_ID) -> retValue: boolean
HasValidMotion(MotionID: E_CHARA_MOTION_ID) -> RetVal: boolean
IsCompletelyDead() -> RetVal: boolean
EventPlayMotion(Animation: AnimSequenceBase, Loop: boolean, BlendTime: number, StartOffsetTime: number)
EventSetMotionRateScale(MotionRateScale: number)
CalcEffectScale() -> RetVal: number
ControlTargetEffect()
InvokeLegIKImmediately()
InvokeHeadIKImmediately()
InvokeEyeIKImmediately()
InvokeBodyIKImmediately()
SetLookAtIKEnable(Enable: boolean, Immediately: boolean, IncludeEyeIK: boolean)
InvokeLookAtIKImmediately(IncludeEyeIK: boolean)
InitializeExpression()
UpdateExpression(DeltaTime: number)
SetMumbleEnable(Enable: boolean)
Act_Summon(CurrentStatus: integer, IsInBattle: boolean)
Act_Return(PlayRate: number)
InvokeFloatingIKImmediately()
ResetSink(Rate: number)
SetDitherDistance(Distance: number, InterpSec: number)
ResetDitherDistance(InterpSec: number)
UpdateDither(Delta time: number)
IsParalyzed() -> IsParalyzed: boolean
SetParalyzed(isParalyzed: boolean)
SetDitherRate(Rate: number, InterpSec: number)
ResetDitherRate(InterpSec: number)
ClearNotifyMotionHead()
IsNotifyMotionHead() -> IsNotified: boolean
MoveAfterAnimEndCallback(MotionID: E_CHARA_MOTION_ID)
GetCurrentSurfaceStatusMaterial() -> CurrentSurface: list of E_BAD_STATUS
SetVectorParam(ParamNames: list of name, Val: LinearColor) -> ParamNames: list of name, Val: LinearColor
IsWatchingOnesStep() -> boolean
WatchOnesStepBegin()
WatchOnesStepEnd()
SetMeshRelativeScale(NewScale: number, NewBoundScale: number)
GetMeshRelativeScale() -> Scale: number
IsPerching() -> boolean
PerchBegin()
PerchEnd()
SpawnMaterialAnimDecalAttached(DecalMaterial: MaterialInstance, MaterialAnimSetting: list of MaterialAnimSetting_T, DecalSize: Vector, OffsetLocation: Vector, AttachPointName: name, OverrideLifeSec: number, LocationType: EAttachLocation, Rotation: Rotator, IsCastOnlyStaticMesh: boolean) -> MaterialAnimDecalComponent_C, MaterialAnimSetting: list of MaterialAnimSetting_T
InitializeBoneTrans()
GetMoveParam() -> MoveParam: CharaMoveParam
GetMoveTotalTime() -> Time: number
InvalidIKBegin(Name: name, Index: integer)
InvalidIKEnd(Name: name, Index: integer)
CreateBadStatusPSComp() -> PSComp: ParticleSystemComponent
CommonEffectOff()
AttachClockingParticleSystem(EmitterTemplate: ParticleSystem, AttachPointName: name, Location: Vector, Rotation: Rotator, Scale: Vector, LocationType: EAttachLocation, IsCastShadow: boolean, bAutoDestroy: boolean)
GetCharaPlayRate() -> PlayRate: number
ControlEffectPlayRate()
GetCurrentTime() -> Time: number
SetRunToUnitMotion(Motion: E_CHARA_MOTION_ID)
SetNotifyDeadTiming(IsNotified: boolean)
IsNotifyDeadTiming() -> IsNotified: boolean
DamageAnimEndCallBack(MotionID: E_CHARA_MOTION_ID)
CalcBattleCameraScale() -> RetVal: number
InitializeBounds()
RemoveAuraImmediately()
InitializeBadStatus()
PushCue_RunToLocation(DestLocation: Vector, LookLocation: Vector, time: number, dirInterp: number)
IsEmptyCue_RunToLocation() -> IsEmpty: boolean
PopCue_RunToLocation() -> IsValid: boolean, MoveParam: CharaMoveParam, DirInterp: number
SetNotifySkillFire(IsNotified: boolean)
IsNotifySkillFire() -> IsNotified: boolean
Act_Fade(IsFadeOut: boolean, InterpSec: number)
SetScalarParamByArray(Material: list of MaterialInstanceDynamic, ParamNames: list of name, Val: number) -> Material: list of MaterialInstanceDynamic, ParamNames: list of name
SetVectorParamByArray(Material: list of MaterialInstanceDynamic, ParamNames: list of name, Val: LinearColor) -> Material: list of MaterialInstanceDynamic, ParamNames: list of name, Val: LinearColor
RetrieveDMIs(ElementNo: list of integer) -> ElementNo: list of integer, Materials: list of MaterialInstanceDynamic
CalcMaterialAnimSettingSec(MaterialAnimSetting: list of MaterialAnimSetting_T) -> MaterialAnimSetting: list of MaterialAnimSetting_T, Sec: number
InitAnimNotifyEffectData()
GetPreviousMotionID() -> retValue: E_CHARA_MOTION_ID
SetNowMotionID(MotionIDCurrent: E_CHARA_MOTION_ID)
SetPreviousMotionID(MotionID: E_CHARA_MOTION_ID)
SetAlreadyChangeEnableEffect(IsChanged: name)
GetAlreadyChangeEnableEffect(Key: name) -> IsChahged: boolean
SetAlreadyChangeEnableDecal(Key: name)
GetAlreadyChangeEnableDecal(Key: name) -> IsChanged: boolean
SetMotionIsUseDuration(IsUseDuration: boolean)
SetMotionDuration(Duration: number)
SetIsUseBlendTime(IsUseBlendTime: boolean)
SetBlendTime(BlendTime: number)
GetParalyzed() -> Paralyzed: boolean
IsFreezeMotion() -> m_IsFreezeMotion: boolean
IsUseDuration() -> IsUseDuration: boolean
Act_Spawn(PlayMotion: boolean)
SetNotifyWarpTiming(IsNotified: boolean)
IsNotifyWarpTiming() -> IsNotified: boolean
SetDefaultIdleMotion(Default Idle: E_CHARA_MOTION_ID)
GetDefaultIdleMotion() -> Idle: E_CHARA_MOTION_ID
BattleMotionAnimEndCallBack(MotionID: E_CHARA_MOTION_ID)
InsertBatttlePlayMotionEndCallBack()
CheckUpdateIK() -> ClacIK: boolean, DeltaRate: integer
IsMaterialSlotPlaying(Slot: E_CHARA_MATERIAL_ANIMATION_SLOT) -> IsPlaying: boolean
Get BPI_CharaBaseAccessor() -> DataGetter: BPI_CharaBaseAccessor_C
CalcBadStatusEffectScale() -> number
IsRapidReturnActionNow() -> retValue: boolean
GetCurrentVisibility() -> IsVisible: boolean
Act_RapidSummon(CurrentStatus: integer, Immediately: boolean)
Act_RapidReturn(PlayRate: number)
SetRapidReturnTiming(IsNotified: boolean)
IsNotifyRapidReturnTiming() -> IsNotified: boolean
SetNotifyDeadVoice(DeadVoice: SoundAtomCue)
GetNotifyDeadVoice() -> DeadVoice: SoundAtomCue
GetBadStatusNames(BadStatus: list of E_BAD_STATUS) -> BadStatus: list of E_BAD_STATUS, Names: list of name
IsPauseMotion() -> Paused: boolean
StackPlayMotion(Animation: AnimSequenceBase, Loop: boolean, BlendTime: number, StartOffsetTime: number)
ResetAllParam()
SetUplifting(isUplifting: boolean)
ActivateAttachedParticles()
DeactivateAttachedParticles(NoDestroyComponent: boolean)
RememberMeshAttachedParticles()
Cancel_RunToUnit()
GetMeshAttachedParticle() -> MeshAttachedParticle: list of ParticleSystemComponent
CalcMotionBlendTime(default: number) -> number
GetCharaMotion(ID: E_CHARA_MOTION_ID) -> CharaMotion: CharaMotion, IsValid: boolean
CalcUpliftingEffectScale() -> RetVal: number
ActivateParticleHolderAttachedParticles()
SetResidentSE(Activate: boolean)
IsPlayMotion(MotionID: E_CHARA_MOTION_ID) -> IsPlay: boolean
BattleStopMotion()
CalcHugeBattleCameraScale() -> RetVal: number
InitializeAnimNotify()
SetEnableCollision(Enable: boolean)
SetCollisionObjectType(Channel: ECollisionChannel)
IsCalledAtInstantEvent() -> Valid: boolean
IsCharaShaking() -> Shaking: boolean
DeactivateBattleSpringArm()
ActivateBattleSpringArm()
CallEvent_Battle(DeltaTime: number)
SetBattleSpringArmScale(CalcedScale: number, IsHugeBattle: boolean)
DestroyAttachedParticles()
SetMoveTotalTime(TotalTime: number)
SetParticlePlayRate(Rate: number)
SetParticleHolderParticlesPlayRate(Rate: number)
GetValidMotionIDs(CheckIDs: list of E_CHARA_MOTION_ID) -> CheckIDs: list of E_CHARA_MOTION_ID, Valid IDs: list of E_CHARA_MOTION_ID
RemoveAllMaterialAnimDecalAttached()
SetCharaPlayRateImpl(m_CharaPlayRate: number)
InitializePoseWeightTable()
LookAtCalc()
CheckNaviDevil() -> NaviDevil: boolean
```

### CharaBaseLight_C

A figure with less in it, for scenes and crowds. It also has the functions of [`CustomPawn`](../classes/CustomPawn.md).

`/Game/Blueprints/Character/Base/CharaBaseLight.CharaBaseLight_C`, a kind of `CustomPawn`.

```lua
TempHidden()
OnTransformUpdatedForIK(Teleport: boolean)
PlayMotion(MotionID: E_CHARA_MOTION_ID, IsUseDuration: boolean, Duration: number, IsUseBlendTimeOverride: boolean, BlendTimeOverride: number, StartOffsetTime: number)
StopMotion()
PauseMotion()
ResumeMotion()
SetLegIKEnable(Enable: boolean, Immediately: boolean)
SetHeadIKEnable(Enable: boolean, Immediately: boolean)
SetEyeIKEnable(Enable: boolean, Immediately: boolean)
InitializeIK()
UpdateIK(DeltaTime: number)
UpdateSink(DeltaTime: number, Array: list of CharaSinkTesterInterface_C) -> Array: list of CharaSinkTesterInterface_C, Offset: Vector
ApplySinkOffset()
LookAt(Point: SceneComponent, Socket: name)
LoadMotion()
IsMotionFinished(motionID: E_CHARA_MOTION_ID) -> retValue: boolean
GetNowMotionID() -> retValue: E_CHARA_MOTION_ID
GetValidIdolMotionIDs() -> IDs: list of E_CHARA_MOTION_ID
AdjustValidMotionID(MotionID: E_CHARA_MOTION_ID) -> ValidMotionID: E_CHARA_MOTION_ID
SetBodyIKEnable(Enable: boolean, Immediately: boolean)
IsSameMotion(motionID: E_CHARA_MOTION_ID) -> retValue: boolean
HasValidMotion(MotionID: E_CHARA_MOTION_ID) -> RetVal: boolean
EventPlayMotion(Animation: AnimSequenceBase, Loop: boolean, BlendTime: number, StartOffsetTime: number)
EventSetMotionRateScale(MotionRateScale: number)
InvokeLegIKImmediately()
InvokeHeadIKImmediately()
InvokeEyeIKImmediately()
InvokeBodyIKImmediately()
SetLookAtIKEnable(Enable: boolean, Immediately: boolean, IncludeEyeIK: boolean)
InvokeLookAtIKImmediately(IncludeEyeIK: boolean)
InitializeExpression()
UpdateExpression(DeltaTime: number)
SetMumbleEnable(Enable: boolean)
InvokeFloatingIKImmediately()
ResetSink()
IsWatchingOnesStep() -> boolean
WatchOnesStepBegin()
WatchOnesStepEnd()
IsPerching() -> boolean
PerchBegin()
PerchEnd()
InitializeBoneTrans()
InvalidIKBegin(Name: name, Index: integer)
InvalidIKEnd(Name: name, Index: integer)
GetPreviousMotionID() -> retValue: E_CHARA_MOTION_ID
SetNowMotionID(MotionIDCurrent: E_CHARA_MOTION_ID)
SetPreviousMotionID(MotionID: E_CHARA_MOTION_ID)
SetMotionIsUseDuration(IsUseDuration: boolean)
SetMotionDuration(Duration: number)
SetIsUseBlendTime(IsUseBlendTime: boolean)
SetBlendTime(BlendTime: number)
GetParalyzed() -> Paralyzed: boolean
IsFreezeMotion() -> m_IsFreezeMotion: boolean
IsUseDuration() -> IsUseDuration: boolean
SetDefaultIdleMotion(Default Idle: E_CHARA_MOTION_ID)
GetDefaultIdleMotion() -> Idle: E_CHARA_MOTION_ID
CheckUpdateIK() -> ClacIK: boolean, DeltaRate: integer
GetSocketTransform(SocketName: name) -> Transform: Transform
StackPlayMotion(Animation: AnimSequenceBase, Loop: boolean, BlendTime: number, StartOffsetTime: number)
SetAllVisibility(IsVisible: boolean)
LookAtCalc()
```

### CharaBodyComponent_C

Turns the body to where it goes.

`/Game/Blueprints/Character/Base/CharaBodyComponent.CharaBodyComponent_C`, a kind of `CustomComponent`.

```lua
Update(DeltaTime: number, Mesh: SkinnedMeshComponent, PoseWeightTable: CustomPoseWeightTable, IKEnable: boolean, GazePoint: Vector, GazePointEnable: boolean)
UpdateBodyRotation(DeltaTime: number, Mesh: SkinnedMeshComponent, PoseWeightTable: CustomPoseWeightTable, IKEnable: boolean, GazePoint: Vector, GazePointEnable: boolean)
```

### CharaEyeComponent_C

Turns the eyes to what the figure looks at.

`/Game/Blueprints/Character/Base/CharaEyeComponent.CharaEyeComponent_C`, a kind of `CustomComponent`.

```lua
Update(DeltaTime: number, Mesh: SkinnedMeshComponent, IKEnable: boolean, GazePoint: Vector, GazePointEnable: boolean) -> Rotation: Rotator
UpdateEyeRotation(DeltaTime: number, Mesh: SkinnedMeshComponent, IKEnable: boolean, GazePoint: Vector, GazePointEnable: boolean) -> Rotation: Rotator
```

### CharaFloatingComponent_C

Lets a figure that flies sway.

`/Game/Blueprints/Character/Base/CharaFloatingComponent.CharaFloatingComponent_C`, a kind of `CustomComponent`.

```lua
Update(DeltaTime: number, Mesh: SkinnedMeshComponent, IKEnable: boolean, IKPerch: number, WatchOnesStep: boolean, GazePoint: Vector, GazePointEnable: boolean) -> Offset: Vector, DeltaRotation: Rotator
UpdateFloatingRotation(DeltaTime: number, Mesh: SkinnedMeshComponent, IKEnable: boolean, IKPerch: number, WatchOnesStep: boolean, GazePoint: Vector, GazePointEnable: boolean) -> DeltaRotation: Rotator
UpdateFloatingLocation(DeltaTime: number, Mesh: SkinnedMeshComponent, IKEnable: boolean, IKPerch: number) -> Offset: Vector
ModifyRotation(Rotation: Rotator, Mesh: SkinnedMeshComponent, GazePoint: Vector, GazePointEnable: boolean) -> Rotator
MakeRotation(Mesh: SkinnedMeshComponent, NormalBefore: Vector, NormalAfter: Vector) -> Rotator
```

### CharaFootStamp_C

Footprints, and the marks of hands.

`/Game/Blueprints/Character/Base/CharaFootStamp.CharaFootStamp_C`, a kind of `ActorComponent`.

```lua
OnTurn()
TickStampOneFoot(DeltaSeconds: number, EffectJoint: name, ToeJoint: name, ToeEndJoint: name, bLeftFoot: boolean, bLastStampRef: boolean, TotalStateTimeRef: number, OutSurfaceType: EPhysicalSurface) -> bLastStampRef: boolean, TotalStateTimeRef: number, OutSurfaceType: EPhysicalSurface
TickStampOneHand(DeltaSeconds: number, EffectJoint: name, HandJoint: name, bLeftHand: boolean, bLastStampRef: boolean, TotalStateTimeRef: number) -> bLastStampRef: boolean, TotalStateTimeRef: number
```

### CharaHeadComponent_C

Turns the head to what the figure looks at.

`/Game/Blueprints/Character/Base/CharaHeadComponent.CharaHeadComponent_C`, a kind of `CustomComponent`.

```lua
Update(DeltaTime: number, Mesh: SkinnedMeshComponent, IKEnable: boolean, GazePoint: Vector, GazePointEnable: boolean) -> Rotation: Rotator
UpdateHeadRotation(DeltaTime: number, Mesh: SkinnedMeshComponent, IKEnable: boolean, GazePoint: Vector, GazePointEnable: boolean) -> Rotation: Rotator
```

### CharaLegComponent_C

Sets the feet on uneven ground.

`/Game/Blueprints/Character/Base/CharaLegComponent.CharaLegComponent_C`, a kind of `CharaSinkTesterInterface_C`.

```lua
Update(DeltaTime: number, Mesh: SkinnedMeshComponent, SInk: number, IKEnable: boolean) -> Location: Vector, Rotation: Rotator
MakeFootDeltaRotation(Mesh: SkinnedMeshComponent, Normal: Vector, Debug: boolean) -> Rotator
UpdateGroundContact(Mesh: SkinnedMeshComponent, Sink: number)
GetLegIKTarget(Mesh: SkinnedMeshComponent) -> Vector
UpdateLegEffector(DeltaTime: number, Mesh: SkinnedMeshComponent, IKEnable: boolean) -> Location: Vector, Rotation: Rotator
GetEffectorOffsetLimit() -> number
GetAdjustedTransform(Mesh: SkinnedMeshComponent, Socket: name) -> Transform
ProjectGroundLocation(Location: Vector) -> Vector
GetFootingPoint(Mesh: SkinnedMeshComponent, Threshold: number) -> Keep: boolean, Point: Vector
```

### CharaRotateComponent_C

The motions a figure turns with while it talks.

`/Game/Blueprints/Character/Base/CharaRotateComponent.CharaRotateComponent_C`, a kind of `ActorComponent`.

```lua
GetTalkMotion() -> ret: AnimSequenceBase
GetRightRotate() -> ret: AnimSequenceBase
GetLeftRotate() -> ret: AnimSequenceBase
GetIdleMotion() -> ret: AnimSequenceBase
GetRotateBlend() -> Ret: BlendSpace1D
SetIndex(Index: integer)
```

### CharaSinkHelperComponent_C

How deep a figure stands in soft ground.

`/Game/Blueprints/Character/Base/CharaSinkHelperComponent.CharaSinkHelperComponent_C`, a kind of `CustomComponent`.

```lua
Update(DeltaTime: number, Array: list of CharaSinkTesterInterface_C, Mesh: SkinnedMeshComponent, Gravity: number) -> Array: list of CharaSinkTesterInterface_C
GetValue(Offset: number) -> number
SetValue(Offset: number)
```

### CharaSlopeAdapterComponent_C

Leans a figure to the slope it stands on.

`/Game/Blueprints/Character/Base/CharaSlopeAdapterComponent.CharaSlopeAdapterComponent_C`, a kind of `CharaSinkTesterInterface_C`.

```lua
Update(DeltaTime: number, Mesh: SkinnedMeshComponent, IKEnable: boolean, GazePoint: Vector, GazePointEnable: boolean) -> Rotation: Rotator
ModifyRotation(Rotation: Rotator, Mesh: SkinnedMeshComponent, GazePoint: Vector, GazePointEnable: boolean) -> ModifiedRotation: Rotator
MakeRotation(Mesh: SkinnedMeshComponent, NormalBefore: Vector, NormalAfter: Vector, IgnoreAngleLimit: boolean) -> Rotator
```

### CharaSmearFrameComponent_C

Stretches a figure that moves very fast.

`/Game/Blueprints/Character/Base/CharaSmearFrameComponent.CharaSmearFrameComponent_C`, a kind of `ActorComponent`.

```lua
EnableSmear(Enable: boolean)
SetDMI(DMI: list of MaterialInstanceDynamic) -> DMI: list of MaterialInstanceDynamic
GetCurrentPosition() -> Vector
```

### CharaStepSmootherComponent_C

Smooths a figure's way over steps.

`/Game/Blueprints/Character/Base/CharaStepSmootherComponent.CharaStepSmootherComponent_C`, a kind of `CustomComponent`.

```lua
Update(DeltaTime: number, Mesh: SkinnedMeshComponent, IKEnable: boolean) -> Rotation: Rotator
MakeRotation(Mesh: SkinnedMeshComponent, NormalBefore: Vector, NormalAfter: Vector) -> Rotator
```

### CharaUpliftingLightComponent_C

The light around a figure with Magatsuhi.

`/Game/Blueprints/Character/Base/CharaUpliftingLightComponent.CharaUpliftingLightComponent_C`, a kind of `PointLightComponent`.

```lua
CalcLightColor(Position: number, ColorCurve: CurveLinearColor)
CalcLightRadius(Rate: number)
ReserveDestroy()
```

### ClockingParticleSystem_C

A particle effect that knows how long it has run.

`/Game/Blueprints/Character/Base/ClockingParticleSystem.ClockingParticleSystem_C`, a kind of `ActorComponent`.

```lua
GetSpendSec() -> SpendSec: number
SpawnEmitterAttached(EmitterTemplate: ParticleSystem, AttachToComponent: SceneComponent, AttachPointName: name, Location: Vector, Rotation: Rotator, Scale: Vector, LocationType: EAttachLocation, IsCastShadow: boolean, bAutoDestroy: boolean)
GetSpawnedEmitter() -> SpawnedEmitter: ParticleSystemComponent, IsValid: boolean
```

### DevilBase_C

What all demons' figures have in common. It also has the functions of [`CustomPawn`](../classes/CustomPawn.md).

`/Game/Blueprints/Character/Base/DevilBase.DevilBase_C`, a kind of `CharaBase_C`.

```lua
Evt_IncreaseMagatsuhiDevilSE()
Evt_ReduceMagatsuhiDevilSE()
Dead_Physics_TL_PlayStart()
Dead_Freeze_TL_SetTime(Sec: number)
Dead_Freeze_TL_PlayStart()
Dead_Freeze_TL_Play()
Dead_General_TL_PlayStart()
PlayStartEffect()
Revive_Nakama_TL_PlayStart()
Revive_Enemy_TL_PlayStart()
Spawn_TL_PlayStart()
Return_TL_PlayStart()
Summon_TL_PlayStart()
GetFloor() -> Location: Vector
AdjustMeshScale(isReset: boolean)
ResetDeadMaterial()
InitializeDevilPerformanceComp()
CreateDevilPerformanceComp() -> DevilPerformanceComponent_C
GetDevilPerformanceComp() -> Comp: DevilPerformanceComponent_C
SetPauseDevil(pause: boolean)
SetNpcCollision()
IsOnWaterSurface() -> Result: boolean
SetSpawnPerformance(Performance: E_DEVIL_PERFORMANCE_TYPE)
```

### DevilBaseLight_C

A demon's figure for scenes, which loads its own motions. It also has the functions of [`CustomPawn`](../classes/CustomPawn.md).

`/Game/Blueprints/Character/Base/DevilBaseLight.DevilBaseLight_C`, a kind of `CharaBase_C`.

```lua
DeleteMotionTable()
LoadMotionTable()
Evt_IncreaseMagatsuhiDevilSE()
Evt_ReduceMagatsuhiDevilSE()
Dead_Physics_TL_PlayStart()
Dead_Freeze_TL_SetTime(Sec: number)
Dead_Freeze_TL_PlayStart()
Dead_Freeze_TL_Play()
Dead_General_TL_PlayStart()
Revive_Nakama_TL_PlayStart()
Revive_Enemy_TL_PlayStart()
PlayStartEffect()
Spawn_TL_PlayStart()
Return_TL_PlayStart()
Summon_TL_PlayStart()
GetFloor() -> Location: Vector
AdjustMeshScale(isReset: boolean)
ResetDeadMaterial()
InitializeDevilPerformanceComp()
CreateDevilPerformanceComp() -> DevilPerformanceComponent_C
GetDevilPerformanceComp() -> Comp: DevilPerformanceComponent_C
SetPauseDevil(pause: boolean)
SetNpcCollision()
IsOnWaterSurface() -> Result: boolean
SetSpawnPerformance(Performance: E_DEVIL_PERFORMANCE_TYPE)
```

### DevilPerformanceComponent_C

How a demon appears, returns, dies and comes back, as it is shown.

`/Game/Blueprints/Character/Base/DevilPerformanceComponent.DevilPerformanceComponent_C`, a kind of `ActorComponent`.

```lua
LoadParticles(Particles: list of ParticleSystem)
LoadDestructibleMesh()
TimeLine_Dead_CharaEffectDeactivate()
TimeLine_Dead_UpdateFreezeDMDither(DitherRate: number)
TimeLine_Dead_UpdateFreeze(DeadMaterialValue: number, StateMaterialValue: number)
TimeLine_Dead_Update(DeadMaterialValue: number, StateMaterialValue: number)
TimeLine_Dead_BreakDown()
TimeLine_Dead_StopMotion()
TimeLine_Dead_SpawnParticle()
TimeLine_Dead_Dead()
TimeLine_Dead_Finished()
SpawnActionParticle(Particle: list of ParticleSystem, Se: SoundAtomCue, SocketName: name, PlayRate: number, 1xScale: boolean)
PrepareDeadActionData(DeadType: E_BTL_DEAD_EFFECT)
Begin_DeathAction(InOption: integer, DeadTimingOverride: boolean, DeadTiming: number)
TImeLine_Summon_EndofSummon()
Begin_RapidSummonAction(CurrentStatus: integer, IsSymbol: boolean, Immediately: boolean)
Begin_RapidReturnAction(PlayRate: number)
TimeLine_Return_Finished()
TimeLine_Return_ParticleOff()
TimeLine_Return_Update(Value: number)
TimeLine_Summon_Finished()
TimeLine_Summon_ApplyBadStatus()
TimeLine_Summon_Update(Value: number)
Begin_ReturnAction(PlayRate: number, IsInstantEvent: boolean)
Begin_SummonAction(CurrentStatus: integer, IsSymbol: boolean, Immediately: boolean, IsInstantEvent: boolean)
TimeLine_Revive_Finished_Nakama()
TimeLine_Revive_ParticleOn_Nakama()
TimeLine_Revive_Update_Nakama(Value: number)
TimeLine_Revive_Finished_Enemy()
TimeLine_Revive_ParticleOn_Enemy()
TimeLine_Revive_Update_Enemy(Value: number)
Begin_ReviveAction(IsSymbol: boolean)
TimeLine_Spawn_SpawnEffectVisibleOn()
TimeLine_Spawn_SpawnMotion()
TimeLine_Spawn_SpawnEffect()
TimeLine_Spawn_SpawnDecal()
TimeLine_Spawn_Finished()
TimeLine_Spawn_Update(Value: number)
PerformSpawnDecal()
PerformSpawn()
Begin_PlayStartEffect(IsSymbol: boolean, PlayMotion: boolean, IsInstantEvent: boolean)
SetLoadingOther(IsLoading: boolean)
GetDeadActionParticle(DeadType: E_BTL_DEAD_EFFECT) -> Particle: list of ParticleSystem, SE: SoundAtomCue, IsValid: boolean, SocketName: name
GetDestructibleMesh(DeadType: E_BTL_DEAD_EFFECT) -> DM: DestructibleMesh, isExist: boolean
InitializeDMMaterial(DM: DestructibleMesh, DM Component: DestructibleComponent) -> DM Component: DestructibleComponent
UpdateDeadMaterialAnimation(DeadMaterialValue: number, StateMaterialValue: number, BadStatus: list of E_BAD_STATUS) -> BadStatus: list of E_BAD_STATUS
UpdateDeadMaterialAnimationDM(DeadMaterialValue: number, StateMaterialValue: number, BadStatus: list of E_BAD_STATUS, BaseMaterials: list of MaterialInstanceDynamic, StateMaterials: list of MaterialInstanceDynamic) -> BadStatus: list of E_BAD_STATUS, StateMaterials: list of MaterialInstanceDynamic
Initialize(Mesh: SkeletalMeshComponent, Destructible: DestructibleComponent, WaitDead: number, ReturnPerformance: E_DEVIL_PERFORMANCE_TYPE, SummonPerformance: E_DEVIL_PERFORMANCE_TYPE, SpawnPerformance: E_DEVIL_PERFORMANCE_TYPE, SpawnMotion: AnimSequenceBase, SpawnTimeLine: TimelineComponent, Spawn1xEffectScale: boolean)
BreakDestructibleMesh()
DeadActionOtherFinalize()
PrepareOtherDeadActionData()
SpawnDeadActionParticle()
AdjustMeshScale(IsReset: boolean, IsSymbol: boolean)
AttachedParticleVisibleOn()
AttachedParticleVisibleOff()
ResetDeadMaterial()
GetSpawnMotion() -> Motion: AnimSequenceBase, IsValid: boolean
IsExistNotify(Motion: AnimSequenceBase, NotifyName: string) -> IsExist: boolean
PerformSpawnMotion()
PerformSpawnMaterialAnim(WeightValue: number)
PerformSpawnEffect()
PerformSpawnFinalize()
AddDeadMaterialParamName(ParamName: name)
UpdateDMDitherRate(DitherRate: number)
UpdateDeadMaterialAnimationCharaBase(DeadMaterialValue: number, StateMaterialValue: number, BadStatus: list of E_BAD_STATUS) -> BadStatus: list of E_BAD_STATUS
GetDeadActionMaterial(DeadType: E_BTL_DEAD_EFFECT) -> ProgressCurve: CurveFloat, ParamApplier: MaterialParameterApplier, IsValid: boolean
ApplyDeadMaterialParam()
PlayDeadVoice()
DeadActionPrimalFinalize()
DecideWaitDeadSec(DeadTimingOverride: boolean, DeadTiming: number)
PerformReturnFinalize()
DecideDeadPosition()
AttachedParticleDeactivate()
SetSpawnPerformance(Performance: E_DEVIL_PERFORMANCE_TYPE)
PerformSpawnFirstHide()
PerformSummonMotion()
PerformReturnMotion()
PerformSummonMaterialAnim(Value: number)
PerformReturnMaterialAnim(Value: number)
DeadActionSetVisibility()
SetDeadMaterialParamName(ParamName: name, DeathOption: integer)
GetMaterialAnimTimeRange(Anim: MaterialAnimSetting_T) -> Anim: MaterialAnimSetting_T, Min: number, Max: number
```

### DevilSpawnDecal_C

The mark on the ground where a demon appears.

`/Game/Blueprints/Character/Base/DevilSpawnDecal.DevilSpawnDecal_C`, a kind of `DecalActor`.

```lua
StartDecalAnim(PlayRate: number)
GetMaxTimeRange(Param: MaterialAnimSetting_T) -> MaxRange: number
```

### MaterialAnimCoreComponent_C

Changes the look of a figure's materials for a time.

`/Game/Blueprints/Character/Base/MaterialAnimCoreComponent.MaterialAnimCoreComponent_C`, a kind of `ActorComponent`.

```lua
CreateMeshMID(MeshComp: MeshComponent)
ApplyInitialize()
```

### MaterialAnimDecalComponent_C

The same for a mark on the ground.

`/Game/Blueprints/Character/Base/MaterialAnimDecalComponent.MaterialAnimDecalComponent_C`, a kind of `ActorComponent`.

```lua
Attach Decal()
GetMaxTimeRange(CurrentMax: number, MaterialAnimSetting: MaterialAnimSetting_T) -> Max: number
UpdateDecalMaterial()
```

### NPCOnlyCollision_C

Keeps the player from walking through a person.

`/Game/Blueprints/Character/Base/NPCOnlyCollision.NPCOnlyCollision_C`, a kind of `Actor`.

```lua
SetShouldSkipDistCamCheck(ShouldSkipDistanceCheck: boolean)
TempHidden()
OnEndPlay_イベント_0(Actor: Actor, EndPlayReason: EEndPlayReason)
```

### PlayerBase_C

What all figures the player steers have in common. It also has the functions of [`CustomPawn`](../classes/CustomPawn.md).

`/Game/Blueprints/Character/Base/PlayerBase.PlayerBase_C`, a kind of `CharaBase_C`.

```lua
ImmediateFootIK()
TickForceTraport()
TickCampMenu()
PlayerPawnTeleport(NewLocation: Vector, NewRotation: Rotator)
TickPostAnimBP()
Debug_CameraMode_Dungeon()
Debug_CameraMode_Daath()
OnDeactivatePlayerPawn()
OnActivatePlayerPawn()
BeginPlayFocusPoint()
OnEncount()
End_FootStamp()
TickWaterSurface(DeltaSeconds: number)
OnLanding_FootStamp(LandingHeight: number)
SetEnableFootStamp(bEnable: boolean)
OnFootGrounding(bLeftFoot: boolean, bSlip: boolean, Location: Vector, Normal: Vector, SurfaceType: EPhysicalSurface)
BeginPlay_FootStamp()
GetMovementState() -> E_PLAYER_MOVEMENT_STATE
PostUpdateAnimation(DeltaTime: number)
TickGaze(DeltaSeconds: number)
TickWalkRun(DeltaSeconds: number)
SetPausePlayer(bPause: boolean)
TickBadStatus(PlayerType: E_PLAYER_TYPE)
TickLanding()
IsAttackable() -> bAttackable: boolean
TickCameraOffset(DeltaSeconds: number)
TickCameraLag(DeltaTime: number)
GetIsMovingOnGround() -> IsMovingOnGround: boolean
PlayerCameraInit()
ResetMovementVelocity()
GetFootStampState() -> OutState: ECharaStampMovementState
TickMoonAge(DeltaSeconds: number)
CheckPlayFootEffect() -> bPlay: boolean
ActivatePlayerPawn()
ConditionalAdjustPlayerCamera()
DebugLogPlayerVisibility()
```

### PlayerDevilBase_C

A demon the player steers. It also has the functions of [`CustomPawn`](../classes/CustomPawn.md).

`/Game/Blueprints/Character/Base/PlayerDevilBase.PlayerDevilBase_C`, a kind of `PlayerBase_C`.

```lua
ActPadEvt_Map_Traport_K2Node_ActionPadEvent_0(Key: Key)
Start()
End()
HoveringGrass(IsHover: boolean)
```
