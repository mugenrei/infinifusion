# Blueprints: Design / E0900

The scenes of the story, one level each; the number is the scene's, and the [flags](../../ids/flags.md) `MAP_FLAG_E...` with the same number belong to it. The level's Blueprint plays the scene step by step: figures, motions, voices, music, fades. *Texts* are the message files it takes its lines from, *with* are the figures it moves.

How to call or watch them is under [the game's classes](../classes.md).

### LV_E0900_C

Texts: `e0900`. With: `Pla603`.

`/Game/Design/Event/E0900/LV_E0900.LV_E0900_C`, a kind of `LevelScriptActor`.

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

### LV_E0905_C

Texts: `e0965`. With: `Pla603`.

`/Game/Design/Event/E0905/LV_E0905.LV_E0905_C`, a kind of `LevelScriptActor`.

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
ReturnGame()
AddSequenceStep(Next: boolean) -> IsAction: boolean
EventStart(MessageAsset: ScriptMessageAsset, EventID: string) -> Start: boolean
EventFinish()
PlaySequence(Sequencer: LevelSequenceActor, CineCamera: CineCameraActor, FadeEnd: boolean)
WaitSequence(PrintTime: boolean) -> Finish: boolean
SearchEventBase()
EventInitialize()
```

### LV_E0910_C

Texts: `e0910`. With: `Pla603`.

`/Game/Design/Event/E0910/LV_E0910.LV_E0910_C`, a kind of `LevelScriptActor`.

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

### LV_E0915_C

Texts: `Event_000`.

`/Game/Design/Event/E0915/LV_E0915.LV_E0915_C`, a kind of `LevelScriptActor`.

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
ReturnGame()
AddSequenceStep(Next: boolean) -> IsAction: boolean
EventStart(MessageAsset: ScriptMessageAsset, EventID: string) -> Start: boolean
EventFinish()
PlaySequence(Sequencer: LevelSequenceActor, CineCamera: CineCameraActor, FadeEnd: boolean)
WaitSequence(PrintTime: boolean) -> Finish: boolean
SearchEventBase()
EventInitialize()
```

### LV_E0920_C

Texts: `e0920`. With: `Pla603`.

`/Game/Design/Event/E0920/LV_E0920.LV_E0920_C`, a kind of `LevelScriptActor`.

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

### LV_E0930_C

Texts: `e0930`. With: `Pla603`.

`/Game/Design/Event/E0930/LV_E0930.LV_E0930_C`, a kind of `LevelScriptActor`.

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
ReturnGame()
AddSequenceStep(Next: boolean) -> IsAction: boolean
EventStart(MessageAsset: ScriptMessageAsset, EventID: string) -> Start: boolean
EventFinish()
PlaySequence(Sequencer: LevelSequenceActor, CineCamera: CineCameraActor, FadeEnd: boolean)
WaitSequence(PrintTime: boolean) -> Finish: boolean
SearchEventBase()
EventInitialize()
```

### LV_E0940_C

Texts: `e0940`. With: `Pla603`.

`/Game/Design/Event/E0940/LV_E0940.LV_E0940_C`, a kind of `LevelScriptActor`.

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

### LV_E0945_C

Texts: `e0945`. With: `Pla603`.

`/Game/Design/Event/E0945/LV_E0945.LV_E0945_C`, a kind of `LevelScriptActor`.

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

### LV_E0950_C

Texts: `e0950`. With: `Pla603`.

`/Game/Design/Event/E0950/LV_E0950.LV_E0950_C`, a kind of `LevelScriptActor`.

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
ReturnGame()
AddSequenceStep(Next: boolean) -> IsAction: boolean
EventStart(MessageAsset: ScriptMessageAsset, EventID: string) -> Start: boolean
EventFinish()
PlaySequence(Sequencer: LevelSequenceActor, CineCamera: CineCameraActor, FadeEnd: boolean)
WaitSequence(PrintTime: boolean) -> Finish: boolean
SearchEventBase()
EventInitialize()
```

### LV_E0955_C

Texts: `E0955`. With: `Pla603`.

`/Game/Design/Event/E0955/LV_E0955.LV_E0955_C`, a kind of `LevelScriptActor`.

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

### LV_E0957_C

Texts: `e0957`. With: `Pla603`.

`/Game/Design/Event/E0957/LV_E0957.LV_E0957_C`, a kind of `LevelScriptActor`.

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

### LV_E0960_C

Texts: `e0960`. With: `Pla603`.

`/Game/Design/Event/E0960/LV_E0960.LV_E0960_C`, a kind of `LevelScriptActor`.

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

### LV_E0965_C

Texts: `e0965`. With: `Pla603`.

`/Game/Design/Event/E0965/LV_E0965.LV_E0965_C`, a kind of `LevelScriptActor`.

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
ReturnGame()
AddSequenceStep(Next: boolean) -> IsAction: boolean
EventStart(MessageAsset: ScriptMessageAsset, EventID: string) -> Start: boolean
EventFinish()
PlaySequence(Sequencer: LevelSequenceActor, CineCamera: CineCameraActor, FadeEnd: boolean)
WaitSequence(PrintTime: boolean) -> Finish: boolean
SearchEventBase()
EventInitialize()
```

### LV_E0970_C

Texts: `e0970`. With: `Pla603`.

`/Game/Design/Event/E0970/LV_E0970.LV_E0970_C`, a kind of `LevelScriptActor`.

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
MouseClick2(Index: integer)
MouseSelect2(Index: integer)
EMC_dev500_EVT_light()
AddSequenceStep(Next: boolean) -> IsAction: boolean
EventStart(MessageAsset: ScriptMessageAsset, EventID: string) -> Start: boolean
EventFinish()
PlaySequence(Sequencer: LevelSequenceActor, CineCamera: CineCameraActor, FadeEnd: boolean)
WaitSequence(PrintTime: boolean) -> Finish: boolean
SearchEventBase()
EventInitialize()
```

### LV_E0975_C

Texts: `e0975`. With: `Pla603`.

`/Game/Design/Event/E0975/LV_E0975.LV_E0975_C`, a kind of `LevelScriptActor`.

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
