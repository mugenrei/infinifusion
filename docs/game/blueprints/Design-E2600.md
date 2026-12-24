# Blueprints: Design / E2600

The scenes of the story, one level each; the number is the scene's, and the [flags](../../ids/flags.md) `MAP_FLAG_E...` with the same number belong to it. The level's Blueprint plays the scene step by step: figures, motions, voices, music, fades. *Texts* are the message files it takes its lines from, *with* are the figures it moves.

How to call or watch them is under [the game's classes](../classes.md).

### LV_E2605_C

Texts: `e2605`. With: `Pla601`.

`/Game/Design/Event/E2605/LV_E2605.LV_E2605_C`, a kind of `LevelScriptActor`.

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

### LV_E2623_C

Texts: `e2623`. With: `Pla603`.

`/Game/Design/Event/E2623/LV_E2623.LV_E2623_C`, a kind of `LevelScriptActor`.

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

### LV_E2633_C

Texts: `e2633`. With: `Pla601`.

`/Game/Design/Event/E2633/LV_E2633.LV_E2633_C`, a kind of `LevelScriptActor`.

```lua
MouseClick2(Index: integer)
MouseSelect2(Index: integer)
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

### LV_E2640_C

Texts: `e2640`. With: `Pla603`.

`/Game/Design/Event/E2640/LV_E2640.LV_E2640_C`, a kind of `LevelScriptActor`.

```lua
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
Name_ON()
PlayVoice(VoiceID: name, CharaTag: name)
Name_OFF()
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

### LV_E2643_C

Texts: `e2643`. With: `Pla603`.

`/Game/Design/Event/E2643/LV_E2643.LV_E2643_C`, a kind of `LevelScriptActor`.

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
EMC_Npc611_EVT_effect()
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

### LV_E2645_C

Texts: `e2645`. With: `Pla603`.

`/Game/Design/Event/E2645/LV_E2645.LV_E2645_C`, a kind of `LevelScriptActor`.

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
EMC_Npc611_EVT_effect()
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

### LV_E2648_C

Texts: `e2648`. With: `Pla603`.

`/Game/Design/Event/E2648/LV_E2648.LV_E2648_C`, a kind of `LevelScriptActor`.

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

### LV_E2680_C

Texts: `e2680`. With: `Pla603`.

`/Game/Design/Event/E2680/LV_E2680.LV_E2680_C`, a kind of `LevelScriptActor`.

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

### LV_E2685_C

Texts: `e2685`. With: `Pla603`.

`/Game/Design/Event/E2685/LV_E2685.LV_E2685_C`, a kind of `LevelScriptActor`.

```lua
MouseClick2(Index: integer)
MouseSelect2(Index: integer)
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
PlayMotionConv(Tag: string, AnimSequence: string, IsLoop: boolean, BlendTime: number, OffsetTime: number, EventTime: number, PlayRate: number)
AddSequenceStep(Next: boolean) -> IsAction: boolean
EventStart(MessageAsset: ScriptMessageAsset, EventID: string) -> Start: boolean
EventFinish()
PlaySequence(Sequencer: LevelSequenceActor, CineCamera: CineCameraActor, FadeEnd: boolean)
WaitSequence(PrintTime: boolean) -> Finish: boolean
SearchEventBase()
EventInitialize()
```
