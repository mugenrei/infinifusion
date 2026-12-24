# Blueprints: Design / E0600

The scenes of the story, one level each; the number is the scene's, and the [flags](../../ids/flags.md) `MAP_FLAG_E...` with the same number belong to it. The level's Blueprint plays the scene step by step: figures, motions, voices, music, fades. *Texts* are the message files it takes its lines from, *with* are the figures it moves.

How to call or watch them is under [the game's classes](../classes.md).

### LV_E0600_C

Texts: `e0600`. With: Zeus (`Dev008`), Odin (`Dev009`), Vasuki (`Dev111`), Abdiel (`Dev421`), Khonsu (`Dev426`), `Npc617`, `Pla603`.

`/Game/Design/Event/E0600/LV_E0600.LV_E0600_C`, a kind of `LevelScriptActor`.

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

### LV_E0603_C

Texts: `e0603`. With: `Pla603`.

`/Game/Design/Event/E0603/LV_E0603.LV_E0603_C`, a kind of `LevelScriptActor`.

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

### LV_E0604_C

Texts: `e0604`. With: `Pla603`.

`/Game/Design/Event/E0604/LV_E0604.LV_E0604_C`, a kind of `LevelScriptActor`.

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

### LV_E0610M_C

Belongs to quest 93, *Defeat the Demon King's Armies*. Texts: `e0610`.

`/Game/Design/Event/E0610/LV_E0610M.LV_E0610M_C`, a kind of `LevelScriptActor`.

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

### LV_E0620_C

Texts: `e0620`. With: `Pla603`.

`/Game/Design/Event/E0620/LV_E0620.LV_E0620_C`, a kind of `LevelScriptActor`.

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

### LV_E0630_C

Texts: `e0630`. With: `Pla603`.

`/Game/Design/Event/E0630/LV_E0630.LV_E0630_C`, a kind of `LevelScriptActor`.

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

### LV_E0660_C

Texts: `e0660`. With: Arioch (`Dev082`), `Pla603`.

`/Game/Design/Event/E0660/LV_E0660.LV_E0660_C`, a kind of `LevelScriptActor`.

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
