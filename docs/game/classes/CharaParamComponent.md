# How large a character is and how it moves in a battle

`/Script/Project.CharaParamComponent`, a kind of `ActorComponent`.

Every character has one, and each kind of demon sets its own: `unreal.object.get(demon, "CharaParam")`. In a name, `Nkm` is the demon on your side, `Enc` the same demon as an enemy.


## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `m_charatype` | [E_BTL_CHAR_TYPE](../enums.md#e_btl_char_type) | on which side it is | `BattleActionTask`, `BattleCamActorFactory`, `BattleEventSystem`, `BattlePartySystem` and 68 more |
| `m_Id` | integer | the demon's number; -1 while it is not set | `BattleActionTask`, `BattleEventSystem`, `BattleMain`, `BattlePartySystem` and 74 more |
| `m_PlaceIndex` | integer | its place among those who appear on the map | `MapDevilSpawner` |
| `m_DefenseArea` | number | how wide it is, in centimetres: others stop there to strike it | `BattleSkillActionBase`, `BP_GardenDevil`, `CharaBase`, `DevilBase` and 1 more |
| `m_AttackReach` | number | from how far it strikes, in centimetres | `BattleSkillActionBase`, `CharaBase` |
| `m_BattleMoveSpeed` | number | how fast it runs up to a target, in centimetres a second | `BattleSkillActionBase` |
| `m_MoveSpeedRatio` | number | a factor for that | `BattleSkillActionBase`, `CharaBase` |
| `m_IsInterpAttackMotion` | boolean | whether its strike goes over smoothly from running, and in how many seconds | `CharaBase`, `MapSymbolBaseCompornent` |
| `m_InterpAttackMotionBlendTime` | number | whether its strike goes over smoothly from running, and in how many seconds | `CharaBase`, `MapSymbolBaseCompornent` |
| `m_OffsetZ` | number | how high above the ground it stands |  |
| `m_NkmScale` | number | its size on your side | `BattleSkillActionBase`, `BP_CMV_Ctrl`, `BP_GardenDevil`, `DevilPerformanceComponent` |
| `m_EncMaxScale` | number | the largest and smallest size as an enemy | `BP_CMV_Ctrl`, `BP_EventScriptBase`, `BP_GardenTalkArea`, `DevilPerformanceComponent` |
| `m_EncMinScale` | number | the largest and smallest size as an enemy | `BP_GardenTalkArea`, `DevilPerformanceComponent` |
| `m_CameraAndEffectScale` | number | factors for how far cameras stand away and how large effects on it are |  |
| `m_NkmCameraScale` | number | factors for how far cameras stand away and how large effects on it are | `CharaBase` |
| `m_NkmEffectScale` | number | factors for how far cameras stand away and how large effects on it are | `CharaBase` |
| `m_EncCameraScale` | number | factors for how far cameras stand away and how large effects on it are | `CharaBase` |
| `m_EncEffectScale` | number | factors for how far cameras stand away and how large effects on it are | `CharaBase` |
| `m_EnableBadStatusEffectScale` | boolean | whether the effects of ailments have a factor of their own, and which | `CharaBase`, `MapDevilSpawner` |
| `m_BadStatusEffectScale` | number | whether the effects of ailments have a factor of their own, and which | `CharaBase` |
| `m_NkmUpliftingEffectScale` | number | the same for the effect of a Magatsuhi skill | `CharaBase` |
| `m_EncUpliftingEffectScale` | number | the same for the effect of a Magatsuhi skill | `CharaBase` |
| `m_NkmBoundsScale` | number | a factor for the box in which it is drawn; too small, and it vanishes at the edge of the screen | `BP_CMV_Ctrl`, `DevilPerformanceComponent` |
| `m_EncBoundsScale` | number | a factor for the box in which it is drawn; too small, and it vanishes at the edge of the screen | `BP_CMV_Ctrl`, `DevilPerformanceComponent` |
| `m_GardenBoundsScale` | number | a factor for the box in which it is drawn; too small, and it vanishes at the edge of the screen | `BP_GardenDevil`, `BP_GardenTalk` |
| `m_EncHugeBattleCameraScale` | number | the camera's factor in battles with very large enemies | `CharaBase` |
| `m_BattleCamCategory` | text | which set of cameras its actions use, by its size | `BattleCamActorFactory`, `CharaBase` |
| `m_UITexture` | Texture2D | its picture for menus; empty in all looked at |  |
| `m_MoveValid` | boolean | whether it runs up to a target, for strikes and for skills from afar | `BattleCamActorFactory`, `BattleSkillActionBase`, `Dev451` |
| `m_MoveValid_RangedSkill` | boolean | whether it runs up to a target, for strikes and for skills from afar | `BattleSkillActionBase`, `sk_727` |
| `m_IsLeader` | boolean | whether it leads the enemies | `BattlePartySystem`, `BP_EncountAreaSpawner`, `C_MakeBattleActor`, `D_MakeBattleActor` and 4 more |
| `m_IsAvoidDistanceOverride` | boolean | how far it steps aside when it evades, in how many seconds, and whether it has values of its own for that | `CharaBase` |
| `m_AvoidDistance` | number | how far it steps aside when it evades, in how many seconds, and whether it has values of its own for that | `CharaBase` |
| `m_AvoidDurationSec` | number | how far it steps aside when it evades, in how many seconds, and whether it has values of its own for that | `CharaBase` |
| `m_AttackHitStampType` | [E_SKILL_HIT_STAMP_TYPE](../enums.md#e_skill_hit_stamp_type) | the mark its strike leaves | `BattleSkillActionBase`, `Npc609` |
| `m_AttackPerformanceName` | string | the scene of its strike | `BattleEffectManager`, `BattleSkillActionBase`, `Npc609`, `Npc609_Simple` |
| `m_ChantCameraOptionName` | string | the camera while it casts, as the end of a name `sk_chant_ft_…` | `BattleSkillActionBase` |
| `m_SkillAnimCameraTallSocketName` | name | the point of its body the camera of a skill looks at | `BattleSkillActionBase` |
| `m_IsChangeCameraOnApplyHit` | boolean | whether the camera changes at a hit | `BattleSkillActionBase` |
| `m_TalkEyeOffsetDevilUp` | [Vector](../engine/values.md#vector) | how the camera and the player are moved while you talk to it | `BP_TalkCamera` |
| `m_TalkLookOffsetDevilUp` | [Vector](../engine/values.md#vector) | how the camera and the player are moved while you talk to it | `BP_TalkCamera` |
| `m_TalkHeroLocationOffset` | [Vector](../engine/values.md#vector) | how the camera and the player are moved while you talk to it | `BP_GardenTalkArea`, `BP_TalkCtrl` |
| `m_IsWarpAtIntroductionMelee` | boolean | whether it stands before its target at once | `BattleSkillActionBase`, `Dev451` |
| `m_IsOverrideShortRangeAttackCamera` | boolean | whether its strike has cameras of its own | `BattleSkillActionBase` |
| `m_FixedRangeSkillDistanceScale` | number | a factor for how far it stands away for some skills | `BattleSkillActionBase` |
| `m_IsMagatsuhiDevil` | boolean | whether it glows with Magatsuhi | `CharaBase`, `D_MakeBattleActor`, `DevilBase`, `DevilBaseLight` and 1 more |
