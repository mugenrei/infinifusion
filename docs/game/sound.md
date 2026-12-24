# Voices and sounds in the world

`smtvv.sound`, the game's `ProjectSoundStatics`.

| Function | What it does |
| --- | --- |
| [`AddResidentSoundComponent`](#addresidentsoundcomponent) | Gives an object a sound that stays with it. |
| [`ForceUpdateAtomListenersImmediately`](#forceupdateatomlistenersimmediately) | Moves the ears of the sound to the camera at once. |
| [`GetPlacementSeFoliageTransforms`](#getplacementsefoliagetransforms) | Lists where the larger plants of a kind stand, to give them a sound. |
| [`PlayCharacterVoice`](#playcharactervoice) | Lets a figure speak a sound. |
| [`PlayDevilVoice`](#playdevilvoice) | Lets a demon's figure speak with its own voice. |

### AddResidentSoundComponent

Gives an object a sound that stays with it.

```lua
smtvv.sound.AddResidentSoundComponent(ComponentClass: class of SceneComponent, Owner: Actor) -> SceneComponent
```

| Takes | Type | |
| --- | --- | --- |
| `ComponentClass` | class of SceneComponent | the sound's class |
| `Owner` | Actor | the object |

**Gives** SceneComponent

**Called by** 1 function of the game's Blueprints, in `AnimNotifyState_PlayLoopSound`.

*From the game's own Blueprints that use it.*

### ForceUpdateAtomListenersImmediately

Moves the ears of the sound to the camera at once.

```lua
smtvv.sound.ForceUpdateAtomListenersImmediately()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### GetPlacementSeFoliageTransforms

Lists where the larger plants of a kind stand, to give them a sound.

```lua
smtvv.sound.GetPlacementSeFoliageTransforms(TargetMesh: StaticMesh, MinScale: number, LevelGetActor: Actor) -> list of Transform
```

| Takes | Type | |
| --- | --- | --- |
| `TargetMesh` | StaticMesh | the plant's mesh |
| `MinScale` | number | the smallest that counts |
| `LevelGetActor` | Actor | something in the same level |

**Gives** list of [Transform](engine/values.md#transform)

**Called by** 1 function of the game's Blueprints, in `BP_m064_FusigiTreeSePlacer`.

*From the game's own Blueprints that use it.*

### PlayCharacterVoice

Lets a figure speak a sound.

```lua
smtvv.sound.PlayCharacterVoice(Talker: Actor, Cue: SoundAtomCue, Socket: name, bDontAttachToTalker: boolean) -> AtomComponent
```

| Takes | Type | |
| --- | --- | --- |
| `Talker` | Actor | the figure |
| `Cue` | SoundAtomCue | the sound |
| `Socket` | name | the part of the figure the voice comes from; the game uses "Gaze_Target" |
| `bDontAttachToTalker` | boolean | true leaves the voice where it began |

**Gives** the sound that plays

**Called by** 4 functions of the game's Blueprints, in `AnimNotify_CharacterVoice`, `AnimNotify_DevilSkillVoice`, `AnimNotify_PlayerSkillVoice`, `BP_NaviDevilGimmick_IgnorePause`.

*From the game's own Blueprints that use it.*

### PlayDevilVoice

Lets a demon's figure speak with its own voice.

```lua
smtvv.sound.PlayDevilVoice(Talker: Actor, DevilVoiceType: EDevilVoiceType, Socket: name, bDontAttachToTalker: boolean) -> AtomComponent
```

| Takes | Type | |
| --- | --- | --- |
| `Talker` | Actor | the figure |
| `DevilVoiceType` | [EDevilVoiceType](enums.md#edevilvoicetype) | what it says, such as a shout or a laugh |
| `Socket` | name | the part of the figure the voice comes from; the game uses "Gaze_Target" |
| `bDontAttachToTalker` | boolean | true leaves the voice where it began |

**Gives** the sound that plays

**Called by** 13 functions of the game's Blueprints, among them `BattleHitStopCtrl`, `BP_CharaChanger_2DBase`, `BP_CharaChanger_UniteResult`, `AnimNotify_DevilSkillVoice`.

*From the game's own Blueprints that use it.*
