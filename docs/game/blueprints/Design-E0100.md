# Blueprints: Design / E0100

The scenes of the story, one level each; the number is the scene's, and the [flags](../../ids/flags.md) `MAP_FLAG_E...` with the same number belong to it. The level's Blueprint plays the scene step by step: figures, motions, voices, music, fades. *Texts* are the message files it takes its lines from, *with* are the figures it moves.

How to call or watch them is under [the game's classes](../classes.md).

### LV_E0120M_C

Texts: `e0120`.

`/Game/Design/Event/E0120/LV_E0120M.LV_E0120M_C`, a kind of `LevelScriptActor`.

```lua
EventFadeIn(FadeTime: number, White: boolean)
CheckFadeIn()
CheckFadeOut()
EventFadeOut(FadeTime: number, White: boolean)
PlayMotion(Tag: name, AnimSequence: name, IsLoop: boolean, BlendTime: number, OffsetTime: number, EventTime: number)
LookAtActor(CharaTag: name, TargetTag: name, Immediately: boolean)
LookAtChara(CharaTag: name, TargetTag: name, Socket: name, Immediately: boolean)
PlaySE(SoundID: name)
PlayMotionID(Tag: name, ListIndex: integer, IsLoop: boolean, BlendTime: number, OffsetTime: number, EventTime: number)
PlayBGM(SoundID: name)
PlayBGMfade(SoundID: name, FadeTime: number)
Facial(Tag: name, Facial: name)
PlayPriorityBGM(SoundID: name)
PlayPriorityBGMfade(SoundID: name, FadeTime: number)
StopPriorityBGM()
ChangeVolume(Category: EGameVolumeCategory, Volume: number)
PlayVoice(VoiceID: name, CharaTag: name)
FadeEndWait()
AutoMotion(Tag: name, IsLoop: boolean, BlendTime: number, OffsetTime: number, EventTime: number)
PlayCue(SoundID: string, Volume: number, Pitch: number, Time: number)
PlayCueLoop(SoundID: string, Volume: number, Pitch: number)
StopCueLoop(SoundID: string)
SetVolumeCueLoop(SoundID: string, Volume: number)
PlayMotionConv(Tag: string, AnimSequence: string, IsLoop: boolean, BlendTime: number, OffsetTime: number, EventTime: number, PlayRate: number)
PlayMotionProp(Tag: string, AnimSequence: string, IsLoop: boolean, BlendTime: number, OffsetTime: number, EventTime: number, PlayRate: number)
PlayCueBGM(SoundID: string, Volume: number, Pitch: number, Time: number)
StopCueBGM(Time: number, NoBGM: boolean)
ChangeCueVolume(Category: EOptionVolumeCategory, Volume: number)
PlayShake()
StopShake()
PlayMotionMob(Tag: string, AnimSequence: string, IsLoop: boolean, BlendTime: number, OffsetTime: number, EventTime: number, PlayRate: number)
PlayBlink(Tag: name, Facial: name)
StopBlink(Tag: name, Facial: name)
ChangeFadeVolume(Category: EOptionVolumeCategory, Volume: number, Time: number)
SetColorFade(FirstColor: LinearColor, FinalColor: LinearColor, Time: number, Additive: boolean)
ChangeColorFade(FinalColor: LinearColor, Time: number, Additive: boolean)
SetIKEnable(Type: E_IK_TYPE_LIST, Enable: boolean, Immediately: boolean, Tag: name)
EventAttachMesh(Tag: name, SrcMesh: name, DestMesh: name, DestBone: name)
PlayCueENV(SoundID: string, Volume: number, Pitch: number, Time: number)
StopCueENV(Time: number, NoBGM: boolean)
AutoPlaySE(SoundID: string, Volume: number, Pitch: number, Time: number)
FadeOutBattle()
ChangeEaseVolume(Category: EOptionVolumeCategory, Volume: number, Time: number)
MotionBlurOn()
MotionBlurOff()
OnEventPoint_Mana(EventPointInfo: ManaEventPointInfo)
AddSequenceStep(Next: boolean) -> IsAction: boolean
EventStart(MessageAsset: ScriptMessageAsset, EventID: string) -> Start: boolean
EventFinish()
PlaySequence(Sequencer: LevelSequenceActor, CineCamera: CineCameraActor, FadeEnd: boolean)
WaitSequence(PrintTime: boolean) -> Finish: boolean
SearchEventBase()
EventInitialize()
```

### LV_E0170_C

Texts: `e0170`. With: `Pla601`.

`/Game/Design/Event/E0170/LV_E0170.LV_E0170_C`, a kind of `LevelScriptActor`.

```lua
EventFadeIn(FadeTime: number, White: boolean)
CheckFadeIn()
CheckFadeOut()
EventFadeOut(FadeTime: number, White: boolean)
PlayMotion(Tag: name, AnimSequence: name, IsLoop: boolean, BlendTime: number, OffsetTime: number, EventTime: number)
LookAtActor(CharaTag: name, TargetTag: name, Immediately: boolean)
LookAtChara(CharaTag: name, TargetTag: name, Socket: name, Immediately: boolean)
PlaySE(SoundID: name)
PlayMotionID(Tag: name, ListIndex: integer, IsLoop: boolean, BlendTime: number, OffsetTime: number, EventTime: number)
PlayBGM(SoundID: name)
PlayBGMfade(SoundID: name, FadeTime: number)
Facial(Tag: name, Facial: name)
PlayPriorityBGM(SoundID: name)
PlayPriorityBGMfade(SoundID: name, FadeTime: number)
StopPriorityBGM()
ChangeVolume(Category: EGameVolumeCategory, Volume: number)
PlayVoice(VoiceID: name, CharaTag: name)
FadeEndWait()
AutoMotion(Tag: name, IsLoop: boolean, BlendTime: number, OffsetTime: number, EventTime: number)
PlayCue(SoundID: string, Volume: number, Pitch: number, Time: number)
PlayCueLoop(SoundID: string, Volume: number, Pitch: number)
StopCueLoop(SoundID: string)
SetVolumeCueLoop(SoundID: string, Volume: number)
PlayMotionConv(Tag: string, AnimSequence: string, IsLoop: boolean, BlendTime: number, OffsetTime: number, EventTime: number, PlayRate: number)
PlayMotionProp(Tag: string, AnimSequence: string, IsLoop: boolean, BlendTime: number, OffsetTime: number, EventTime: number, PlayRate: number)
PlayCueBGM(SoundID: string, Volume: number, Pitch: number, Time: number)
StopCueBGM(Time: number, NoBGM: boolean)
ChangeCueVolume(Category: EOptionVolumeCategory, Volume: number)
PlayShake()
StopShake()
PlayMotionMob(Tag: string, AnimSequence: string, IsLoop: boolean, BlendTime: number, OffsetTime: number, EventTime: number, PlayRate: number)
PlayBlink(Tag: name, Facial: name)
StopBlink(Tag: name, Facial: name)
ChangeFadeVolume(Category: EOptionVolumeCategory, Volume: number, Time: number)
SetColorFade(FirstColor: LinearColor, FinalColor: LinearColor, Time: number, Additive: boolean)
ChangeColorFade(FinalColor: LinearColor, Time: number, Additive: boolean)
SetIKEnable(Type: E_IK_TYPE_LIST, Enable: boolean, Immediately: boolean, Tag: name)
EventAttachMesh(Tag: name, SrcMesh: name, DestMesh: name, DestBone: name)
PlayCueENV(SoundID: string, Volume: number, Pitch: number, Time: number)
StopCueENV(Time: number, NoBGM: boolean)
AutoPlaySE(SoundID: string, Volume: number, Pitch: number, Time: number)
FadeOutBattle()
ChangeEaseVolume(Category: EOptionVolumeCategory, Volume: number, Time: number)
MotionBlurOn()
MotionBlurOff()
ReturnEntry()
MobBrightness_m099()
MobBrightness_c11()
TabletAOff()
TabletA_Lock1_ON()
Phone1Off()
TabletA_Login1()
AddSequenceStep(Next: boolean) -> IsAction: boolean
EventStart(MessageAsset: ScriptMessageAsset, EventID: string) -> Start: boolean
EventFinish()
PlaySequence(Sequencer: LevelSequenceActor, CineCamera: CineCameraActor, FadeEnd: boolean)
WaitSequence(PrintTime: boolean) -> Finish: boolean
SearchEventBase()
EventInitialize()
```

### LV_E0180_C

Texts: `e0180`. With: `Pla603`.

`/Game/Design/Event/E0180/LV_E0180.LV_E0180_C`, a kind of `LevelScriptActor`.

```lua
EventFadeIn(FadeTime: number, White: boolean)
CheckFadeIn()
CheckFadeOut()
EventFadeOut(FadeTime: number, White: boolean)
PlayMotion(Tag: name, AnimSequence: name, IsLoop: boolean, BlendTime: number, OffsetTime: number, EventTime: number)
LookAtActor(CharaTag: name, TargetTag: name, Immediately: boolean)
LookAtChara(CharaTag: name, TargetTag: name, Socket: name, Immediately: boolean)
PlaySE(SoundID: name)
PlayMotionID(Tag: name, ListIndex: integer, IsLoop: boolean, BlendTime: number, OffsetTime: number, EventTime: number)
PlayBGM(SoundID: name)
PlayBGMfade(SoundID: name, FadeTime: number)
Facial(Tag: name, Facial: name)
PlayPriorityBGM(SoundID: name)
PlayPriorityBGMfade(SoundID: name, FadeTime: number)
StopPriorityBGM()
ChangeVolume(Category: EGameVolumeCategory, Volume: number)
PlayVoice(VoiceID: name, CharaTag: name)
FadeEndWait()
AutoMotion(Tag: name, IsLoop: boolean, BlendTime: number, OffsetTime: number, EventTime: number)
PlayCue(SoundID: string, Volume: number, Pitch: number, Time: number)
PlayCueLoop(SoundID: string, Volume: number, Pitch: number)
StopCueLoop(SoundID: string)
SetVolumeCueLoop(SoundID: string, Volume: number)
PlayMotionConv(Tag: string, AnimSequence: string, IsLoop: boolean, BlendTime: number, OffsetTime: number, EventTime: number, PlayRate: number)
PlayMotionProp(Tag: string, AnimSequence: string, IsLoop: boolean, BlendTime: number, OffsetTime: number, EventTime: number, PlayRate: number)
PlayCueBGM(SoundID: string, Volume: number, Pitch: number, Time: number)
StopCueBGM(Time: number, NoBGM: boolean)
ChangeCueVolume(Category: EOptionVolumeCategory, Volume: number)
PlayShake()
StopShake()
PlayMotionMob(Tag: string, AnimSequence: string, IsLoop: boolean, BlendTime: number, OffsetTime: number, EventTime: number, PlayRate: number)
PlayBlink(Tag: name, Facial: name)
StopBlink(Tag: name, Facial: name)
ChangeFadeVolume(Category: EOptionVolumeCategory, Volume: number, Time: number)
SetColorFade(FirstColor: LinearColor, FinalColor: LinearColor, Time: number, Additive: boolean)
ChangeColorFade(FinalColor: LinearColor, Time: number, Additive: boolean)
SetIKEnable(Type: E_IK_TYPE_LIST, Enable: boolean, Immediately: boolean, Tag: name)
EventAttachMesh(Tag: name, SrcMesh: name, DestMesh: name, DestBone: name)
PlayCueENV(SoundID: string, Volume: number, Pitch: number, Time: number)
StopCueENV(Time: number, NoBGM: boolean)
AutoPlaySE(SoundID: string, Volume: number, Pitch: number, Time: number)
FadeOutBattle()
ChangeEaseVolume(Category: EOptionVolumeCategory, Volume: number, Time: number)
MotionBlurOn()
MotionBlurOff()
AddSequenceStep(Next: boolean) -> IsAction: boolean
EventStart(MessageAsset: ScriptMessageAsset, EventID: string) -> Start: boolean
EventFinish()
PlaySequence(Sequencer: LevelSequenceActor, CineCamera: CineCameraActor, FadeEnd: boolean)
WaitSequence(PrintTime: boolean) -> Finish: boolean
SearchEventBase()
EventInitialize()
```

### LV_E0181_C

Texts: `e0181`. With: `Pla603`.

`/Game/Design/Event/E0181/LV_E0181.LV_E0181_C`, a kind of `LevelScriptActor`.

```lua
ReturnGame()
EventFadeIn(FadeTime: number, White: boolean)
CheckFadeIn()
CheckFadeOut()
EventFadeOut(FadeTime: number, White: boolean)
PlayMotion(Tag: name, AnimSequence: name, IsLoop: boolean, BlendTime: number, OffsetTime: number, EventTime: number)
LookAtActor(CharaTag: name, TargetTag: name, Immediately: boolean)
LookAtChara(CharaTag: name, TargetTag: name, Socket: name, Immediately: boolean)
PlaySE(SoundID: name)
PlayMotionID(Tag: name, ListIndex: integer, IsLoop: boolean, BlendTime: number, OffsetTime: number, EventTime: number)
PlayBGM(SoundID: name)
PlayBGMfade(SoundID: name, FadeTime: number)
Facial(Tag: name, Facial: name)
PlayPriorityBGM(SoundID: name)
PlayPriorityBGMfade(SoundID: name, FadeTime: number)
StopPriorityBGM()
ChangeVolume(Category: EGameVolumeCategory, Volume: number)
PlayVoice(VoiceID: name, CharaTag: name)
FadeEndWait()
AutoMotion(Tag: name, IsLoop: boolean, BlendTime: number, OffsetTime: number, EventTime: number)
PlayCue(SoundID: string, Volume: number, Pitch: number, Time: number)
PlayCueLoop(SoundID: string, Volume: number, Pitch: number)
StopCueLoop(SoundID: string)
SetVolumeCueLoop(SoundID: string, Volume: number)
PlayMotionConv(Tag: string, AnimSequence: string, IsLoop: boolean, BlendTime: number, OffsetTime: number, EventTime: number, PlayRate: number)
PlayMotionProp(Tag: string, AnimSequence: string, IsLoop: boolean, BlendTime: number, OffsetTime: number, EventTime: number, PlayRate: number)
PlayCueBGM(SoundID: string, Volume: number, Pitch: number, Time: number)
StopCueBGM(Time: number, NoBGM: boolean)
ChangeCueVolume(Category: EOptionVolumeCategory, Volume: number)
PlayShake()
StopShake()
PlayMotionMob(Tag: string, AnimSequence: string, IsLoop: boolean, BlendTime: number, OffsetTime: number, EventTime: number, PlayRate: number)
PlayBlink(Tag: name, Facial: name)
StopBlink(Tag: name, Facial: name)
ChangeFadeVolume(Category: EOptionVolumeCategory, Volume: number, Time: number)
SetColorFade(FirstColor: LinearColor, FinalColor: LinearColor, Time: number, Additive: boolean)
ChangeColorFade(FinalColor: LinearColor, Time: number, Additive: boolean)
SetIKEnable(Type: E_IK_TYPE_LIST, Enable: boolean, Immediately: boolean, Tag: name)
EventAttachMesh(Tag: name, SrcMesh: name, DestMesh: name, DestBone: name)
PlayCueENV(SoundID: string, Volume: number, Pitch: number, Time: number)
StopCueENV(Time: number, NoBGM: boolean)
AutoPlaySE(SoundID: string, Volume: number, Pitch: number, Time: number)
FadeOutBattle()
ChangeEaseVolume(Category: EOptionVolumeCategory, Volume: number, Time: number)
MotionBlurOn()
MotionBlurOff()
AddSequenceStep(Next: boolean) -> IsAction: boolean
EventStart(MessageAsset: ScriptMessageAsset, EventID: string) -> Start: boolean
EventFinish()
PlaySequence(Sequencer: LevelSequenceActor, CineCamera: CineCameraActor, FadeEnd: boolean)
WaitSequence(PrintTime: boolean) -> Finish: boolean
SearchEventBase()
EventInitialize()
```

### LV_E0185_C

Texts: `e0185`. With: `Pla602`.

`/Game/Design/Event/E0185/LV_E0185.LV_E0185_C`, a kind of `LevelScriptActor`.

```lua
DispOFF3()
DispOFF()
DispOFF2()
EventFadeIn(FadeTime: number, White: boolean)
CheckFadeIn()
CheckFadeOut()
EventFadeOut(FadeTime: number, White: boolean)
PlayMotion(Tag: name, AnimSequence: name, IsLoop: boolean, BlendTime: number, OffsetTime: number, EventTime: number)
LookAtActor(CharaTag: name, TargetTag: name, Immediately: boolean)
LookAtChara(CharaTag: name, TargetTag: name, Socket: name, Immediately: boolean)
PlaySE(SoundID: name)
PlayMotionID(Tag: name, ListIndex: integer, IsLoop: boolean, BlendTime: number, OffsetTime: number, EventTime: number)
PlayBGM(SoundID: name)
PlayBGMfade(SoundID: name, FadeTime: number)
Facial(Tag: name, Facial: name)
PlayPriorityBGM(SoundID: name)
PlayPriorityBGMfade(SoundID: name, FadeTime: number)
StopPriorityBGM()
ChangeVolume(Category: EGameVolumeCategory, Volume: number)
PlayVoice(VoiceID: name, CharaTag: name)
FadeEndWait()
AutoMotion(Tag: name, IsLoop: boolean, BlendTime: number, OffsetTime: number, EventTime: number)
PlayCue(SoundID: string, Volume: number, Pitch: number, Time: number)
PlayCueLoop(SoundID: string, Volume: number, Pitch: number)
StopCueLoop(SoundID: string)
SetVolumeCueLoop(SoundID: string, Volume: number)
PlayMotionConv(Tag: string, AnimSequence: string, IsLoop: boolean, BlendTime: number, OffsetTime: number, EventTime: number, PlayRate: number)
PlayMotionProp(Tag: string, AnimSequence: string, IsLoop: boolean, BlendTime: number, OffsetTime: number, EventTime: number, PlayRate: number)
PlayCueBGM(SoundID: string, Volume: number, Pitch: number, Time: number)
StopCueBGM(Time: number, NoBGM: boolean)
ChangeCueVolume(Category: EOptionVolumeCategory, Volume: number)
PlayShake()
StopShake()
PlayMotionMob(Tag: string, AnimSequence: string, IsLoop: boolean, BlendTime: number, OffsetTime: number, EventTime: number, PlayRate: number)
PlayBlink(Tag: name, Facial: name)
StopBlink(Tag: name, Facial: name)
ChangeFadeVolume(Category: EOptionVolumeCategory, Volume: number, Time: number)
SetColorFade(FirstColor: LinearColor, FinalColor: LinearColor, Time: number, Additive: boolean)
ChangeColorFade(FinalColor: LinearColor, Time: number, Additive: boolean)
SetIKEnable(Type: E_IK_TYPE_LIST, Enable: boolean, Immediately: boolean, Tag: name)
EventAttachMesh(Tag: name, SrcMesh: name, DestMesh: name, DestBone: name)
PlayCueENV(SoundID: string, Volume: number, Pitch: number, Time: number)
StopCueENV(Time: number, NoBGM: boolean)
AutoPlaySE(SoundID: string, Volume: number, Pitch: number, Time: number)
FadeOutBattle()
ChangeEaseVolume(Category: EOptionVolumeCategory, Volume: number, Time: number)
MotionBlurOn()
MotionBlurOff()
MouseClick(Index: integer)
MouseSelect(Index: integer)
E0185_name3_ON()
E0185_name2_ON()
E0185_name1_OFF()
E0185_name1_ON()
AddSequenceStep(Next: boolean) -> IsAction: boolean
EventStart(MessageAsset: ScriptMessageAsset, EventID: string) -> Start: boolean
EventFinish()
PlaySequence(Sequencer: LevelSequenceActor, CineCamera: CineCameraActor, FadeEnd: boolean)
WaitSequence(PrintTime: boolean) -> Finish: boolean
SearchEventBase()
EventInitialize()
```

### LV_E0190_C

Texts: `e0190`. With: `Pla602`.

`/Game/Design/Event/E0190/LV_E0190.LV_E0190_C`, a kind of `LevelScriptActor`.

```lua
EventFadeIn(FadeTime: number, White: boolean)
CheckFadeIn()
CheckFadeOut()
EventFadeOut(FadeTime: number, White: boolean)
PlayMotion(Tag: name, AnimSequence: name, IsLoop: boolean, BlendTime: number, OffsetTime: number, EventTime: number)
LookAtActor(CharaTag: name, TargetTag: name, Immediately: boolean)
LookAtChara(CharaTag: name, TargetTag: name, Socket: name, Immediately: boolean)
PlaySE(SoundID: name)
PlayMotionID(Tag: name, ListIndex: integer, IsLoop: boolean, BlendTime: number, OffsetTime: number, EventTime: number)
PlayBGM(SoundID: name)
PlayBGMfade(SoundID: name, FadeTime: number)
Facial(Tag: name, Facial: name)
PlayPriorityBGM(SoundID: name)
PlayPriorityBGMfade(SoundID: name, FadeTime: number)
StopPriorityBGM()
ChangeVolume(Category: EGameVolumeCategory, Volume: number)
PlayVoice(VoiceID: name, CharaTag: name)
FadeEndWait()
AutoMotion(Tag: name, IsLoop: boolean, BlendTime: number, OffsetTime: number, EventTime: number)
PlayCue(SoundID: string, Volume: number, Pitch: number, Time: number)
PlayCueLoop(SoundID: string, Volume: number, Pitch: number)
StopCueLoop(SoundID: string)
SetVolumeCueLoop(SoundID: string, Volume: number)
PlayMotionConv(Tag: string, AnimSequence: string, IsLoop: boolean, BlendTime: number, OffsetTime: number, EventTime: number, PlayRate: number)
PlayMotionProp(Tag: string, AnimSequence: string, IsLoop: boolean, BlendTime: number, OffsetTime: number, EventTime: number, PlayRate: number)
PlayCueBGM(SoundID: string, Volume: number, Pitch: number, Time: number)
StopCueBGM(Time: number, NoBGM: boolean)
ChangeCueVolume(Category: EOptionVolumeCategory, Volume: number)
PlayShake()
StopShake()
PlayMotionMob(Tag: string, AnimSequence: string, IsLoop: boolean, BlendTime: number, OffsetTime: number, EventTime: number, PlayRate: number)
PlayBlink(Tag: name, Facial: name)
StopBlink(Tag: name, Facial: name)
ChangeFadeVolume(Category: EOptionVolumeCategory, Volume: number, Time: number)
SetColorFade(FirstColor: LinearColor, FinalColor: LinearColor, Time: number, Additive: boolean)
ChangeColorFade(FinalColor: LinearColor, Time: number, Additive: boolean)
SetIKEnable(Type: E_IK_TYPE_LIST, Enable: boolean, Immediately: boolean, Tag: name)
EventAttachMesh(Tag: name, SrcMesh: name, DestMesh: name, DestBone: name)
PlayCueENV(SoundID: string, Volume: number, Pitch: number, Time: number)
StopCueENV(Time: number, NoBGM: boolean)
AutoPlaySE(SoundID: string, Volume: number, Pitch: number, Time: number)
FadeOutBattle()
ChangeEaseVolume(Category: EOptionVolumeCategory, Volume: number, Time: number)
MotionBlurOn()
MotionBlurOff()
AddSequenceStep(Next: boolean) -> IsAction: boolean
EventStart(MessageAsset: ScriptMessageAsset, EventID: string) -> Start: boolean
EventFinish()
PlaySequence(Sequencer: LevelSequenceActor, CineCamera: CineCameraActor, FadeEnd: boolean)
WaitSequence(PrintTime: boolean) -> Finish: boolean
SearchEventBase()
EventInitialize()
```
