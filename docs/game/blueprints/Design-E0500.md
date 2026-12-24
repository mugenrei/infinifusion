# Blueprints: Design / E0500

The scenes of the story, one level each; the number is the scene's, and the [flags](../../ids/flags.md) `MAP_FLAG_E...` with the same number belong to it. The level's Blueprint plays the scene step by step: figures, motions, voices, music, fades. *Texts* are the message files it takes its lines from, *with* are the figures it moves.

How to call or watch them is under [the game's classes](../classes.md).

### LV_E0510_C

Texts: `e0510`. With: `Pla603`.

`/Game/Design/Event/E0510/LV_E0510.LV_E0510_C`, a kind of `LevelScriptActor`.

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
MouseClick(Index: integer)
MouseSelect(Index: integer)
AddSequenceStep(Next: boolean) -> IsAction: boolean
EventStart(MessageAsset: ScriptMessageAsset, EventID: string) -> Start: boolean
EventFinish()
PlaySequence(Sequencer: LevelSequenceActor, CineCamera: CineCameraActor, FadeEnd: boolean)
WaitSequence(PrintTime: boolean) -> Finish: boolean
SearchEventBase()
EventInitialize()
```

### LV_E0530_C

Texts: `e0530`. With: `Pla601`.

`/Game/Design/Event/E0530/LV_E0530.LV_E0530_C`, a kind of `LevelScriptActor`.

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

### LV_E0580_C

Texts: `e0580`. With: Power (`Dev256`), Abdiel (`Dev421`), Ichiro Dazai (`Npc611`), `Pla603`.

`/Game/Design/Event/E0580/LV_E0580.LV_E0580_C`, a kind of `LevelScriptActor`.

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
ReturnGame2()
ReturnGame()
Dev254_EffectActivate()
AddSequenceStep(Next: boolean) -> IsAction: boolean
EventStart(MessageAsset: ScriptMessageAsset, EventID: string) -> Start: boolean
EventFinish()
PlaySequence(Sequencer: LevelSequenceActor, CineCamera: CineCameraActor, FadeEnd: boolean)
WaitSequence(PrintTime: boolean) -> Finish: boolean
SearchEventBase()
EventInitialize()
```

### LV_E0590M_C

Texts: `e0590`.

`/Game/Design/Event/E0590/LV_E0590M.LV_E0590M_C`, a kind of `LevelScriptActor`.

```lua
OnEventPoint_Mana(EventPointInfo: ManaEventPointInfo)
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

### LV_E0595_C

Texts: `e0595`. With: `Pla603`.

`/Game/Design/Event/E0595/LV_E0595.LV_E0595_C`, a kind of `LevelScriptActor`.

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

### LV_E0598_C

Texts: `e0598`. With: `Pla603`.

`/Game/Design/Event/E0598/LV_E0598.LV_E0598_C`, a kind of `LevelScriptActor`.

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
