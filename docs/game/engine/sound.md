# Sound and films

The game plays its sound with CRI Atom and its films with CRI Sofdec (Mana). For music, voices and the sounds of the menus take the game's own [`smtvv.sound`](../sound.md), which knows their numbers and what plays already. Here are the pieces it is made of.

There is no source for these here: what follows is read from the names, from how the game uses them, and for some from the running game.

```lua
-- The sound of getting an item, when F6 is pressed.
infinifusion.tick.on(function()
    local player = unreal.gameplay_statics.GetPlayerController(0)
    if player and unreal.object.call(player, "WasInputKeyJustPressed", "F6") then
        unreal.atom_statics.SpawnSound2D("/Game/Sound/CueSheet/Common/sys_12_item.sys_12_item", 1, 0, false, true)
    end
end)
```

A sound is a *cue*: an asset below `/Game/Sound/CueSheet/`. It has to be loaded; those in `Common` always are.

## AtomStatics

Playing a sound, `unreal.atom_statics`. [All its 15 functions](all/CriWareRuntime.md#atomstatics).

| Function | What it does | Used |
| --- | --- | ---: |
| `SpawnSound2D(Sound: SoundAtomCue, PitchMultiplier: number, startTime: number, bPersistAcrossLevelTransition: boolean, bAutoDestroy: boolean) -> AtomComponent` | Plays a sound for the player, wherever they stand, and gives its player. The game's own menus use it with `1, 0, false, true`. `PitchMultiplier` 2 is twice as high. | 488 |
| `SpawnSoundAtLocation(Sound: SoundAtomCue, Location: Vector, Rotation: Rotator, VolumeMultiplier: number, PitchMultiplier: number, startTime: number, AttenuationSettings: SoundAttenuation, ConcurrencySettings: SoundConcurrency, bAutoDestroy: boolean) -> AtomComponent` | Plays it at a place of the map and gives its player. | 14 |
| `PlaySoundAtLocation(Sound: SoundAtomCue, Location: Vector, Rotation: Rotator, VolumeMultiplier: number, PitchMultiplier: number, startTime: number, AttenuationSettings: SoundAttenuation, ConcurrencySettings: SoundConcurrency)` | The same without giving one, so it cannot be stopped. | 58 |
| `SpawnSoundAttached(Sound: SoundAtomCue, AttachToComponent: SceneComponent, AttachPointName: name, Location: Vector, Rotation: Rotator, LocationType: EAttachLocation, bStopWhenAttachedToDestroyed: boolean, VolumeMultiplier: number, PitchMultiplier: number, startTime: number, AttenuationSettings: SoundAttenuation, ConcurrencySettings: SoundConcurrency, bAutoDestroy: boolean) -> AtomComponent` | Plays it on something that moves, such as a hand of a figure. | 6 |
| `PlaySoundForAnimNotify(Sound: SoundAtomCue, AttachToComponent: SceneComponent, AttachPointName: name, Location: Vector, bStopWhenAttachedToDestroyed: boolean, VolumeMultiplier: number, PitchMultiplier: number, startTime: number, AttenuationSettings: SoundAttenuation, bFollow: boolean) -> AtomComponent` | The same for a mark in an animation. `bFollow` lets it move along. | 1 |
| `SetForceCreateAtomComponent(Enable: boolean)` | The game switches it on at the start of a battle and off at its end. By its name, a player is then made for each sound. | 2 |

Values: [`EAttachLocation`](values.md#eattachlocation), [`Rotator`](values.md#rotator), [`Vector`](values.md#vector).

## AtomComponent

What plays a sound. [All its 40 functions](all/CriWareRuntime.md#atomcomponent). It has the functions of [`SceneComponent`](actors.md#scenecomponent), [`ActorComponent`](actors.md#actorcomponent) too.

| Function | What it does | Used |
| --- | --- | ---: |
| `Play(startTime: number)` | Plays its sound from a second on. | 10 |
| `Stop()` | Ends it. | 42 |
| `FadeOut(FadeOutDuration: number, FadeVolumeLevel: number)` | Lets it get quieter for so many seconds and ends it. | 1 |
| `Pause(bPause: boolean)`<br>`IsPaused() -> boolean` | Stops it with `true`, lets it go on with `false`; whether it is stopped. | 8 |
| `IsPlaying() -> boolean` | Whether it plays. | 15 |
| `SetSound(NewSound: SoundAtomCue)` | Another sound. | 5 |
| `GetCueName() -> string` | The name of its sound, such as `BGM_D05`. | 3 |
| `SetVolume(Volume: number)` | How loud it is: 1 is normal. | 8 |
| `SetPitchMultiplier(NewPitchMultiplier: number)` | How high it is: 1 is normal. | 1 |
| `SetAisacByName(ControlName: string, ControlValue: number)` | Turns one of the knobs the makers gave the sound, such as a filter. | 1 |

## SoundAtomCue

A sound. [All its 9 functions](all/CriWareRuntime.md#soundatomcue).

| Function | What it does | Used |
| --- | --- | ---: |
| `GetCullingBoundaryDistanceToUse() -> number` | From how far away it is no longer played. | 4 |

## SoundAtomCueSheet

A file with many sounds. [All its 10 functions](all/CriWareRuntime.md#soundatomcuesheet).

| Function | What it does | Used |
| --- | --- | ---: |
| `LoadAtomCueSheet(CueSheet: SoundAtomCueSheet, bAddToLevel: boolean) -> SoundAtomCueSheet` | Makes its sounds ready. | 1 |
| `GetAtomCueByIndex(CueIndex: integer) -> SoundAtomCue` | One of them by its number. | 1 |

## ManaComponent

What plays a film. [All its 60 functions](all/CriWareRuntime.md#manacomponent). It has the functions of [`ActorComponent`](actors.md#actorcomponent) too.

| Function | What it does | Used |
| --- | --- | ---: |
| `Prepare()`<br>`PreparePlaylistIndex(Index: integer)` | Gets a film ready, so it can start at once; the second takes one of its list. | 7 |
| `IsPreparing() -> boolean` | Whether it is still doing that. | 2 |
| `Play()`<br>`Stop()` | Starts and ends it. | 13 |
| `Pause(bPause: boolean)`<br>`IsPaused() -> boolean` | Stops it with `true`, lets it go on with `false`; whether it is stopped. | 6 |
| `IsPlaying() -> boolean` | Whether it plays. | 2 |
| `GetStatus() -> EManaComponentStatus` | What it is doing. | 3 |
| `Loop(bInLoop: boolean)` | Whether it starts again at its end. | 1 |
| `GetTime() -> Timespan`<br>`GetFrameNumber() -> integer` | How far it is, as a time and in frames. | 8 |
| `SeekToPosition(FrameNumber: integer)` | Goes to a frame. | 1 |
| `ToIndex(Index: integer) -> boolean` | Goes to the film with this number in its list. | 2 |
| `SetTexture(Texture: ManaTexture)` | The picture the film is painted into. | 17 |
| `SetVolume(Volume: number)` | How loud it is. | 3 |

Values: [`EManaComponentStatus`](values.md#emanacomponentstatus), [`Timespan`](values.md#timespan).

## MediaPlayer

Unreal's own player of films. [All its 72 functions](all/MediaAssets.md#mediaplayer). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/MediaAssets/UMediaPlayer?application_version=4.27).

| Function | What it does | Used |
| --- | --- | ---: |
| `OpenSource(MediaSource: MediaSource) -> boolean` | Opens a film. The game does this once. | 1 |
