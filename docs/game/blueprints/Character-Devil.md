# Blueprints: Character / Devil

The figures of single demons that need more than others. A demon's figure is in the column *Figure* of [the demons](../../ids/demons.md); those not here have nothing of their own.

How to call or watch them is under [the game's classes](../classes.md).

### Dev008_C

The figure of Zeus (8), Zeus (469), Zeus (481), Zeus (838). It also has the functions of [`CustomPawn`](../classes/CustomPawn.md).

`/Game/Blueprints/Character/Devil/Dev008/Dev008.Dev008_C`, a kind of `DevilBase_C`.

```lua
RunInCheck(Motion: E_CHARA_MOTION_ID) -> DurationOverride: boolean
```

### Dev008_Simple_C

A simpler figure of Zeus (8), Zeus (469), Zeus (481), Zeus (838). It also has the functions of [`CustomPawn`](../classes/CustomPawn.md).

`/Game/Blueprints/Character/Devil/Dev008/Dev008_Simple.Dev008_Simple_C`, a kind of `DevilBaseLight_C`.

```lua
RunInCheck(Motion: E_CHARA_MOTION_ID) -> DurationOverride: boolean
```

### Dev009_C

The figure of Odin (9), Odin (470), Odin (482). It also has the functions of [`CustomPawn`](../classes/CustomPawn.md).

`/Game/Blueprints/Character/Devil/Dev009/Dev009.Dev009_C`, a kind of `DevilBase_C`.

```lua
ResetAttachedWeapon()
```

### Dev009_Simple_C

A simpler figure of Odin (9), Odin (470), Odin (482). It also has the functions of [`CustomPawn`](../classes/CustomPawn.md).

`/Game/Blueprints/Character/Devil/Dev009/Dev009_Simple.Dev009_Simple_C`, a kind of `DevilBaseLight_C`.

```lua
ResetAttachedWeapon()
```

### Dev038_C

The figure of Amanozako (38). It also has the functions of [`CustomPawn`](../classes/CustomPawn.md).

`/Game/Blueprints/Character/Devil/Dev038/Dev038.Dev038_C`, a kind of `DevilBase_C`.

```lua
ActivateDyingParticle()
```

### Dev076_C

The figure of Amon (76), Amon (831). It also has the functions of [`CustomPawn`](../classes/CustomPawn.md).

`/Game/Blueprints/Character/Devil/Dev076/Dev076.Dev076_C`, a kind of `DevilBase_C`.

```lua
BattleMotionDirection(MotionID: E_CHARA_MOTION_ID)
VisibleBody()
```

### Dev076_Simple_C

A simpler figure of Amon (76), Amon (831). It also has the functions of [`CustomPawn`](../classes/CustomPawn.md).

`/Game/Blueprints/Character/Devil/Dev076/Dev076_Simple.Dev076_Simple_C`, a kind of `DevilBaseLight_C`.

```lua
BattleMotionDirection(MotionID: E_CHARA_MOTION_ID)
VisibleBody()
```

### Dev080_C

The figure of Surt (80), Surt (587). It also has the functions of [`CustomPawn`](../classes/CustomPawn.md).

`/Game/Blueprints/Character/Devil/Dev080/Dev080.Dev080_C`, a kind of `DevilBase_C`.

```lua
AfterAdjustSacle()
```

### Dev152_C

The figure of Hayataro (152), Hayataro (400), Hayataro (562), Hayataro (563). It also has the functions of [`CustomPawn`](../classes/CustomPawn.md).

`/Game/Blueprints/Character/Devil/Dev152/Dev152.Dev152_C`, a kind of `DevilBase_C`.

```lua
SkillInitial2 End CallBack(MotionID: E_CHARA_MOTION_ID)
SetAttackCtrlDuration()
UpdateAttackCtrl(DeltaSec: number)
CalcHayaRelativeTrans(MoveBoneCtrl: Vector) -> Transform
PlayMotionImpl(MotionID: E_CHARA_MOTION_ID, IsUseDuration: boolean, Duration: number, IsUseBlendTimeOverride: boolean, BlendTimeOverride: number, StartOffsetTime: number)
BattlePlayMotionImpl(MotionID: E_CHARA_MOTION_ID, IsUseDuration: boolean, Duration: number, IsUseBlendTimeOverride: boolean, BlendTimeOverride: number, StartOffsetTIme: number)
CalcAttackCtrlLocation()
CalcMotion(PrevMotionID: E_CHARA_MOTION_ID, NowMotionID: E_CHARA_MOTION_ID) -> Motion: CharaMotion, IsValid: boolean
SetAttackCtrlLocation(m_AttackCtrlLocationBase: Vector)
GetAttackMoveDestLocation() -> Dest: Vector
```

### Dev152_Simple_C

A simpler figure of Hayataro (152), Hayataro (400), Hayataro (562), Hayataro (563). It also has the functions of [`CustomPawn`](../classes/CustomPawn.md).

`/Game/Blueprints/Character/Devil/Dev152/Dev152_Simple.Dev152_Simple_C`, a kind of `DevilBaseLight_C`.

```lua
SkillInitial2 End CallBack(MotionID: E_CHARA_MOTION_ID)
SetAttackCtrlDuration()
UpdateAttackCtrl(DeltaSec: number)
CalcHayaRelativeTrans(MoveBoneCtrl: Vector) -> Transform
PlayMotionImpl(MotionID: E_CHARA_MOTION_ID, IsUseDuration: boolean, Duration: number, IsUseBlendTimeOverride: boolean, BlendTimeOverride: number, StartOffsetTime: number)
BattlePlayMotionImpl(MotionID: E_CHARA_MOTION_ID, IsUseDuration: boolean, Duration: number, IsUseBlendTimeOverride: boolean, BlendTimeOverride: number, StartOffsetTIme: number)
CalcAttackCtrlLocation()
CalcMotion(PrevMotionID: E_CHARA_MOTION_ID, NowMotionID: E_CHARA_MOTION_ID) -> Motion: CharaMotion, IsValid: boolean
SetAttackCtrlLocation(m_AttackCtrlLocationBase: Vector)
GetAttackMoveDestLocation() -> Dest: Vector
```

### Dev178_C

The figure of Shiva (178), Shiva (845), Shiva (897). It also has the functions of [`CustomPawn`](../classes/CustomPawn.md).

`/Game/Blueprints/Character/Devil/Dev178/Dev178.Dev178_C`, a kind of `DevilBase_C`.

```lua
ResetAttachedWeapon()
```

### Dev214_C

The figure of Sukuna-Hikona (214), Sukuna-Hikona (421), Sukuna-Hikona (592), Sukuna-Hikona (823). It also has the functions of [`CustomPawn`](../classes/CustomPawn.md).

`/Game/Blueprints/Character/Devil/Dev214/Dev214.Dev214_C`, a kind of `DevilBase_C`.

```lua
Dev214_AttackEndCallBack(MotionID: E_CHARA_MOTION_ID)
UpdateWaterSurfacer()
SetAttackCtrlLocation(Location: Vector)
UpdateAttackCtrl(DeltaSec: number)
CalcAttackCtrlLocation()
ResetMoveBone()
CalcAttackDurationSec()
```

### Dev214_Simple_C

A simpler figure of Sukuna-Hikona (214), Sukuna-Hikona (421), Sukuna-Hikona (592), Sukuna-Hikona (823). It also has the functions of [`CustomPawn`](../classes/CustomPawn.md).

`/Game/Blueprints/Character/Devil/Dev214/Dev214_Simple.Dev214_Simple_C`, a kind of `DevilBaseLight_C`.

```lua
Dev214_AttackEndCallBack(MotionID: E_CHARA_MOTION_ID)
UpdateWaterSurfacer()
SetAttackCtrlLocation(Location: Vector)
UpdateAttackCtrl(DeltaSec: number)
CalcAttackCtrlLocation()
ResetMoveBone()
CalcAttackDurationSec()
```

### Dev304_C

The figure of Mermaid (304), Mermaid (610). It also has the functions of [`CustomPawn`](../classes/CustomPawn.md).

`/Game/Blueprints/Character/Devil/Dev304/Dev304.Dev304_C`, a kind of `DevilBase_C`.

```lua
SetEffectVolume(Volume: number)
SwitchMotionTable()
IsIdleMotion(Motion: E_CHARA_MOTION_ID) -> IsIdle: boolean
DirectionCtrl(Motion: E_CHARA_MOTION_ID)
Visible_RockAndWater()
Visible_Skull()
Visible_Body()
Invisible_RockAndWater()
Invisible_Skull()
Invisible_Body()
Encount_RockAndWater()
Encount_Skull()
ParticleCtrl(ComponentNames: list of string, Visible: boolean) -> ComponentNames: list of string
DecalCtrl(ComponentNames: list of string, Visible: boolean) -> ComponentNames: list of string
```

### Dev304_Simple_C

A simpler figure of Mermaid (304), Mermaid (610). It also has the functions of [`CustomPawn`](../classes/CustomPawn.md).

`/Game/Blueprints/Character/Devil/Dev304/Dev304_Simple.Dev304_Simple_C`, a kind of `DevilBaseLight_C`.

```lua
SetEffectVolume(Volume: number)
SwitchMotionTable()
IsIdleMotion(Motion: E_CHARA_MOTION_ID) -> IsIdle: boolean
DirectionCtrl(Motion: E_CHARA_MOTION_ID)
Visible_RockAndWater()
Visible_Skull()
Visible_Body()
Invisible_RockAndWater()
Invisible_Skull()
Invisible_Body()
Encount_RockAndWater()
Encount_Skull()
ParticleCtrl(ComponentNames: list of string, Visible: boolean) -> ComponentNames: list of string
DecalCtrl(ComponentNames: list of string, Visible: boolean) -> ComponentNames: list of string
```

### Dev391_AnimBP_C

Moves the figure of the same number.

`/Game/Blueprints/Character/Devil/Dev391/Dev391_AnimBP.Dev391_AnimBP_C`, a kind of `AnimInstance`.

```lua
CustomEvent_1(Index: integer, LidExpressionAttenuate: number, LipExpressionAttenuate: number)
CustomEvent(Index: integer, Enable: boolean)
```

### Dev392_AnimBP_C

Moves the figure of the same number.

`/Game/Blueprints/Character/Devil/Dev392/Dev392_AnimBP.Dev392_AnimBP_C`, a kind of `AnimInstance`.

```lua
CustomEvent_1(Index: integer, LidExpressionAttenuate: number, LipExpressionAttenuate: number)
CustomEvent(Index: integer, Enable: boolean)
```

### Dev393_AnimBP_C

Moves the figure of the same number.

`/Game/Blueprints/Character/Devil/Dev393/Dev393_AnimBP.Dev393_AnimBP_C`, a kind of `AnimInstance`.

```lua
CustomEvent_1(Index: integer, LidExpressionAttenuate: number, LipExpressionAttenuate: number)
CustomEvent(Index: integer, Enable: boolean)
```

### Dev394_AnimBP_C

Moves the figure of the same number.

`/Game/Blueprints/Character/Devil/Dev394/Dev394_AnimBP.Dev394_AnimBP_C`, a kind of `AnimInstance`.

```lua
CustomEvent_1(Index: integer, LidExpressionAttenuate: number, LipExpressionAttenuate: number)
CustomEvent(Index: integer, Enable: boolean)
```

### Dev395_AnimBP_C

Moves the figure of the same number.

`/Game/Blueprints/Character/Devil/Dev395/Dev395_AnimBP.Dev395_AnimBP_C`, a kind of `AnimInstance`.

```lua
CustomEvent_1(Index: integer, LidExpressionAttenuate: number, LipExpressionAttenuate: number)
CustomEvent(Index: integer, Enable: boolean)
```

### Dev396_AnimBP_C

Moves the figure of the same number.

`/Game/Blueprints/Character/Devil/Dev396/Dev396_AnimBP.Dev396_AnimBP_C`, a kind of `AnimInstance`.

```lua
CustomEvent_1(Index: integer, LidExpressionAttenuate: number, LipExpressionAttenuate: number)
CustomEvent(Index: integer, Enable: boolean)
```

### BossWithMinionsBase_C

A boss whose helpers hang on its body. It also has the functions of [`CustomPawn`](../classes/CustomPawn.md).

`/Game/Blueprints/Character/Devil/Dev401/BossWithMinionsBase.BossWithMinionsBase_C`, a kind of `DevilBase_C`.

```lua
AttachChara(CharaBase: CharaBase_C)
```

### Dev402_C

Figure 402, which no demon of the list has. It also has the functions of [`CustomPawn`](../classes/CustomPawn.md).

`/Game/Blueprints/Character/Devil/Dev402/Dev402.Dev402_C`, a kind of `DevilBase_C`.

```lua
UpdateLocationAndRotate()
```

### Dev403_C

The figure of Lahmu's Tentacle (558). It also has the functions of [`CustomPawn`](../classes/CustomPawn.md).

`/Game/Blueprints/Character/Devil/Dev403/Dev403.Dev403_C`, a kind of `DevilTentacleBase_C`.

```lua
UpdateRotate()
```

### DevilTentacleBase_C

A tentacle that follows a curve, with its own colors for what it is about to do. It also has the functions of [`CustomPawn`](../classes/CustomPawn.md).

`/Game/Blueprints/Character/Devil/Dev403/DevilTentacleBase.DevilTentacleBase_C`, a kind of `DevilBase_C`.

```lua
StartAuraMaterial(Type: E_CHARA_AURA_TYPE, VolumeParamName: name, VolumeCurve: CurveFloat, IsForward: boolean)
StartAuraMaterial_kaishin(VolumeParamName: name, VolumeCurve: CurveFloat, IsForward: boolean)
StartAuraMaterial_Vigilance(VolumeParamName: name, VolumeCurve: CurveFloat, IsForward: boolean)
StartAuraMaterial_Charge(VolumeParamName: name, VolumeCurve: CurveFloat, IsForward: boolean)
FallingCtrl(Delta: number)
CalcTentalcSplineTrans(Trans: list of Transform, UsedBoneIndex: list of integer, Progress: number) -> Trans: list of Transform, UsedBoneIndex: list of integer
CalcTransTentacleBoneIndex(ProgressMax: number, UsedBoneIndex: list of integer) -> UsedBoneIndex: list of integer
CalcOverrideAnimBoneNum(Alpha: number) -> integer
SendDataToAnimBP()
SetTargetSwitch(sw: boolean)
```

### DevilTentaclePerformanceComponent_C

How such a tentacle dies.

`/Game/Blueprints/Character/Devil/Dev403/DevilTentaclePerformanceComponent.DevilTentaclePerformanceComponent_C`, a kind of `DevilPerformanceComponent_C`.

```lua
InitializeTentacleDeadMaterial()
GetDMI() -> DMI: list of MaterialInstanceDynamic
```

### Dev404_C

Figure 404, which no demon of the list has. It also has the functions of [`CustomPawn`](../classes/CustomPawn.md).

`/Game/Blueprints/Character/Devil/Dev404/Dev404.Dev404_C`, a kind of `DevilTentacleBase_C`.

```lua
UpdateRotate()
```

### Dev405_C

Figure 405, which no demon of the list has. It also has the functions of [`CustomPawn`](../classes/CustomPawn.md).

`/Game/Blueprints/Character/Devil/Dev405/Dev405.Dev405_C`, a kind of `DevilTentacleBase_C`.

```lua
UpdateRotate()
```

### Dev406_C

Figure 406, which no demon of the list has. It also has the functions of [`CustomPawn`](../classes/CustomPawn.md).

`/Game/Blueprints/Character/Devil/Dev406/Dev406.Dev406_C`, a kind of `DevilTentacleBase_C`.

```lua
UpdateRotate()
```

### Dev407_C

Figure 407, which no demon of the list has. It also has the functions of [`CustomPawn`](../classes/CustomPawn.md).

`/Game/Blueprints/Character/Devil/Dev407/Dev407.Dev407_C`, a kind of `DevilTentacleBase_C`.

```lua
UpdateRotate()
```

### Dev408_C

Figure 408, which no demon of the list has. It also has the functions of [`CustomPawn`](../classes/CustomPawn.md).

`/Game/Blueprints/Character/Devil/Dev408/Dev408.Dev408_C`, a kind of `DevilTentacleBase_C`.

```lua
UpdateRotate()
```

### Dev409_C

The figure of Lahmu (236), Lahmu (557). It also has the functions of [`CustomPawn`](../classes/CustomPawn.md).

`/Game/Blueprints/Character/Devil/Dev409/Dev409.Dev409_C`, a kind of `DevilBase_C`.

```lua
AttachChara(CharaBase: CharaBase_C)
```

### Dev410_C

The figure of Jack Frost (230). It also has the functions of [`CustomPawn`](../classes/CustomPawn.md).

`/Game/Blueprints/Character/Devil/Dev410/Dev410.Dev410_C`, a kind of `DevilBase_C`.

```lua
AttachChara(CharaBase: CharaBase_C)
```

### Dev416_C

The figure of Nuwa (75), Adramelech (416), Nuwa (550). It also has the functions of [`CustomPawn`](../classes/CustomPawn.md).

`/Game/Blueprints/Character/Devil/Dev416/Dev416.Dev416_C`, a kind of `DevilBase_C`.

```lua
IsNewRouteBattleDeathAction(Action: E_CHARA_ACTION_TYPE) -> boolean
```

### BPI_Dev417_Doll_Anim_C

A small figure that runs, beside figure 417. Answered by `Dev417_Dall1_AnimBP`, `Dev417_Doll2_AnimBP`.

`/Game/Blueprints/Character/Devil/Dev417/BPI_Dev417_Doll_Anim.BPI_Dev417_Doll_Anim_C`, a kind of `Interface`.

```lua
StartRun()
```

### Dev417_Doll_C

A small figure that runs, beside figure 417.

`/Game/Blueprints/Character/Devil/Dev417/Dev417_Doll.Dev417_Doll_C`, a kind of `Pawn`.

```lua
MoveForward(MoveSpeed: number, MoveDistance: number)
KAMIKAZE()
SetPlayRate(PlayRate: number)
```

### Dev431_C

The figure of Hydra (115). It also has the functions of [`CustomPawn`](../classes/CustomPawn.md).

`/Game/Blueprints/Character/Devil/Dev431/Dev431.Dev431_C`, a kind of `DevilBase_C`.

```lua
PlayHeadLoss2()
PlayHeadLoss1()
CallBack_HeadLoss2(Motion: E_CHARA_MOTION_ID)
CallBack_HeadLoss1(Motion: E_CHARA_MOTION_ID)
```

### Dev432_C

The figure of Hydra (432). It also has the functions of [`CustomPawn`](../classes/CustomPawn.md).

`/Game/Blueprints/Character/Devil/Dev432/Dev432.Dev432_C`, a kind of `DevilBase_C`.

```lua
CallBack_HeadLoss1(Motion: E_CHARA_MOTION_ID)
PlayHeadLoss1()
CallBack_HeadLoss2(Motion: E_CHARA_MOTION_ID)
PlayHeadLoss2()
DestroySceneComponent(InputPin: SceneComponent) -> InputPin: SceneComponent
```

### Dev451_C

The figure of Lucifer (529), Lucifer (534), Lucifer (535), Lucifer (537). It also has the functions of [`CustomPawn`](../classes/CustomPawn.md).

`/Game/Blueprints/Character/Devil/Dev451/Dev451.Dev451_C`, a kind of `DevilBase_C`.

```lua
Evt_TransBlackToWhite()
Evt_TransWhiteToBlack()
PrepareWhiteMode()
PrepareBlackMode()
```

### Dev451_StarBase_C

What belongs to figure 451 besides its body. It also has the functions of [`CustomPawn`](../classes/CustomPawn.md).

`/Game/Blueprints/Character/Devil/Dev452/Dev451_StarBase.Dev451_StarBase_C`, a kind of `DevilBase_C`.

```lua
SetIntensityCurve(NewFloatCurve: CurveFloat)
```

### BPI_AnimateDev455Head_C

Moves the heads of figure 455, by name: Tiamat, dragon, camel, goat. Answered by `Dev455_HeadBase`, `dev455_AnimBP`, `dev455`, `dev459_AnimBP`, `dev459`.

`/Game/Blueprints/Character/Devil/Dev455/BPI_AnimateDev455Head.BPI_AnimateDev455Head_C`, a kind of `Interface`.

```lua
Animate_Tiamat(Motion: E_CHARA_MOTION_ID)
Animate_Dragon(Motion: E_CHARA_MOTION_ID)
Animate_Camel(Motion: E_CHARA_MOTION_ID)
Animate_Goat(Motion: E_CHARA_MOTION_ID)
```

### dev455_C

The body of figure 455, with several heads. It also has the functions of [`CustomPawn`](../classes/CustomPawn.md).

`/Game/Blueprints/Character/Devil/Dev455/Dev455.dev455_C`, a kind of `BossWithMinionsBase_C`.

```lua
ReserveParentCall()
```

### dev455_AnimBP_C

Moves the figure of the same number, in layers.

`/Game/Blueprints/Character/Devil/Dev455/dev455_AnimBP.dev455_AnimBP_C`, a kind of `AnimInstance`.

```lua
PlayLayeredAnim(TargetMap: map of E_CHARA_MOTION_ID to AnimMontage, Key: list of E_CHARA_MOTION_ID, IsBlend: boolean, Blend_f: number) -> IsBlend: boolean, Blend_f: number
IsValidLayeredAnim(MotionID: list of E_CHARA_MOTION_ID, Montage: map of E_CHARA_MOTION_ID to AnimMontage) -> MotionID: list of E_CHARA_MOTION_ID, Montage: map of E_CHARA_MOTION_ID to AnimMontage, Valid: boolean
```

### BPI_Dev455_HeadBase_C

One head of figure 455. Answered by `Dev455_HeadBase`.

`/Game/Blueprints/Character/Devil/Dev456/BPI_Dev455_HeadBase.BPI_Dev455_HeadBase_C`, a kind of `Interface`.

```lua
BI_GetDyingParamName() -> ParamName: string
```

### Dev455_HeadBase_C

One head of figure 455. It also has the functions of [`CustomPawn`](../classes/CustomPawn.md).

`/Game/Blueprints/Character/Devil/Dev456/Dev455_HeadBase.Dev455_HeadBase_C`, a kind of `DevilBase_C`.

```lua
StartDeathHeadAnim()
ReserveParentCall()
```

### dev459_AnimBP_C

Moves the figure of the same number, in layers.

`/Game/Blueprints/Character/Devil/Dev459/dev459_AnimBP.dev459_AnimBP_C`, a kind of `AnimInstance`.

```lua
PlayLayeredAnim(TargetMap: map of E_CHARA_MOTION_ID to AnimMontage, Key: list of E_CHARA_MOTION_ID)
```

### Dev618_C

The figure of Shohei Yakumo (409), Shohei Yakumo (465), Shohei Yakumo (567). It also has the functions of [`CustomPawn`](../classes/CustomPawn.md).

`/Game/Blueprints/Character/Devil/Dev618/Dev618.Dev618_C`, a kind of `DevilBase_C`.

```lua
AttachKatanaSheath()
AttachKatanaHand()
IsNewRouteBattleDeathAction(Action: E_CHARA_ACTION_TYPE) -> boolean
```

### Dev625_C

The figure of Tsukuyomi (528), Tsukuyomi (530), Tsukuyomi (540). It also has the functions of [`CustomPawn`](../classes/CustomPawn.md).

`/Game/Blueprints/Character/Devil/Dev625/Dev625.Dev625_C`, a kind of `DevilBase_C`.

```lua
EyeLightCheck()
```

### Dev626_C

The figure of Abdiel (525). It also has the functions of [`CustomPawn`](../classes/CustomPawn.md).

`/Game/Blueprints/Character/Devil/Dev626/Dev626.Dev626_C`, a kind of `BossWithMinionsBase_C`.

```lua
ModeChangeTo1st()
ModeChangeTo2nd()
SetEnableDown(Enable: boolean)
```

### Dev626_ChildBase_C

A part of the figure of the same number that fights on its own. It also has the functions of [`CustomPawn`](../classes/CustomPawn.md).

`/Game/Blueprints/Character/Devil/Dev641/Dev626_ChildBase.Dev626_ChildBase_C`, a kind of `DevilBase_C`.

```lua
ModeChangeTo1st()
ModeChangeTo2nd()
SetEnableDown(Enable: boolean)
```

### Dev641_C

The figure of Depraved Arm (526). It also has the functions of [`CustomPawn`](../classes/CustomPawn.md).

`/Game/Blueprints/Character/Devil/Dev641/Dev641.Dev641_C`, a kind of `Dev626_ChildBase_C`.

```lua
ActivateParticle()
```

### Dev642_C

The figure of Depraved Wing (527). It also has the functions of [`CustomPawn`](../classes/CustomPawn.md).

`/Game/Blueprints/Character/Devil/Dev642/Dev642.Dev642_C`, a kind of `Dev626_ChildBase_C`.

```lua
ActivateParticle()
```

### Dev643_C

Figure 643, which no demon of the list has. It also has the functions of [`CustomPawn`](../classes/CustomPawn.md).

`/Game/Blueprints/Character/Devil/Dev643/Dev643.Dev643_C`, a kind of `DevilBase_C`.

```lua
AttachChara(AttachChara: DevilBase_C)
ModeChangeTo1st()
ModeChangeTo2nd()
SetEnableDown(Enable: boolean)
```

### Dev627_ChildBase_C

A part of the figure of the same number that fights on its own. It also has the functions of [`CustomPawn`](../classes/CustomPawn.md).

`/Game/Blueprints/Character/Devil/Dev646/Dev627_ChildBase.Dev627_ChildBase_C`, a kind of `DevilBase_C`.

```lua
Attach Electrification Effect(Particle: ParticleSystem)
Play Electrification SE(SE: SoundAtomCue)
UpdateElectrification()
```

### Dev650_C

Figure 650, which no demon of the list has. It also has the functions of [`CustomPawn`](../classes/CustomPawn.md).

`/Game/Blueprints/Character/Devil/Dev650/Dev650.Dev650_C`, a kind of `DevilBase_C`.

```lua
AttachChara(chara: DevilBase_C)
```
