# Blueprints: Character / AnimNotify

Marks in an animation that make a sound at that moment.

How to call or watch them is under [the game's classes](../classes.md).

### AnimNotify_DevilSkillVoice_C

A demon's voice as it uses a skill, by the skill's element.

`/Game/Blueprints/Character/AnimNotify/AnimNotify_DevilSkillVoice.AnimNotify_DevilSkillVoice_C`, a kind of `AnimNotify`.

```lua
OverrideVoiceTypeBySkillType(Object: Object) -> Type: EDevilVoiceType, AttrVoice: SoundAtomCue
GetAttrVoice(SkillAttr: E_ATTRIBUTE_TYPE) -> AttrVoice: SoundAtomCue
GetSkillUniqueVoice(SkillID: integer) -> AttrVoice: SoundAtomCue
```

### AnimNotify_PlayerSkillVoice_C

The protagonist's voice as they use a skill.

`/Game/Blueprints/Character/AnimNotify/AnimNotify_PlayerSkillVoice.AnimNotify_PlayerSkillVoice_C`, a kind of `AnimNotify`.

```lua
OverrideVoiceTypeBySkillType(Object: Object) -> AttrVoice: SoundAtomCue
GetAttrVoice(SkillAttr: E_ATTRIBUTE_TYPE) -> AttrVoice: SoundAtomCue
```

### PlayAtomCue_OnWater_Player_C

A step's sound, another one in water.

`/Game/Blueprints/Character/AnimNotify/PlayAtomCue_OnWater_Player.PlayAtomCue_OnWater_Player_C`, a kind of `PlayAtomCue_C`.

```lua
Received_Notify(MeshComp: SkeletalMeshComponent, Animation: AnimSequenceBase) -> boolean
GetNotifyName() -> string
```
