# Which music a map plays

`/Script/Project.MapSoundSelectorBase`, a kind of `ActorComponent`.

Chooses the map's music: that of a Magatsuka the player is at, else that of the area with the highest priority they are in, else the map's own. The Blueprint is `BPC_MapSoundSelector_C`. [Playing your own music](ProjectSoundManager.md).

| Function | What it does |
| --- | --- |
| [`InBGMArea`](#inbgmarea) | The player enters an area with its own music. |
| [`InMagatsukaArea`](#inmagatsukaarea) | The player comes to a Magatsuka. |
| [`MapInitialize`](#mapinitialize) | Starts with the map's own music. |
| [`OutBGMArea`](#outbgmarea) | The player leaves it. |
| [`OutMagatsukaArea`](#outmagatsukaarea) | The player leaves it. |
| [`SetMapDefaultBGM`](#setmapdefaultbgm) | Changes the map's own music. |

### InBGMArea

The player enters an area with its own music.

```lua
InBGMArea(Cue: SoundAtomCue, Priority: integer, FadeType: EFadeType)
```

| Takes | Type | |
| --- | --- | --- |
| `Cue` | SoundAtomCue | the music |
| `Priority` | integer | how important it is |
| `FadeType` | [EFadeType](../enums.md#efadetype) | how it changes |

**Called by** 1 function of the game's Blueprints, in `BP_BGMArea`.

*From the game's own Blueprints that use it.*

### InMagatsukaArea

The player comes to a Magatsuka.

```lua
InMagatsukaArea(Cue: SoundAtomCue)
```

| Takes | Type | |
| --- | --- | --- |
| `Cue` | SoundAtomCue | the music |

**Called by** no Blueprint of the game.

*Read in its code.*

### MapInitialize

Starts with the map's own music.

```lua
MapInitialize(InMapDefaultBGM: SoundAtomCue, FadeType: EFadeType)
```

| Takes | Type | |
| --- | --- | --- |
| `InMapDefaultBGM` | SoundAtomCue | the music |
| `FadeType` | [EFadeType](../enums.md#efadetype) | how it changes |

**Called by** 1 function of the game's Blueprints, in `BPC_MapSoundSelector`.

*Read in its code. From the game's own Blueprints that use it.*

### OutBGMArea

The player leaves it.

```lua
OutBGMArea(Cue: SoundAtomCue, Priority: integer, FadeType: EFadeType)
```

| Takes | Type | |
| --- | --- | --- |
| `Cue` | SoundAtomCue | the music |
| `Priority` | integer | how important it is |
| `FadeType` | [EFadeType](../enums.md#efadetype) | how it changes |

**Called by** 1 function of the game's Blueprints, in `BP_BGMArea`.

*From the game's own Blueprints that use it.*

### OutMagatsukaArea

The player leaves it.

```lua
OutMagatsukaArea()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### SetMapDefaultBGM

Changes the map's own music.

```lua
SetMapDefaultBGM(InMapDefaultBGM: SoundAtomCue, FadeType: EFadeType)
```

| Takes | Type | |
| --- | --- | --- |
| `InMapDefaultBGM` | SoundAtomCue | the music |
| `FadeType` | [EFadeType](../enums.md#efadetype) | how it changes |

**Called by** no Blueprint of the game.

*Read in its code.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `MapDefaultBGM` | SoundAtomCue | the map's music |  |
| `MagatsukaBGM` | SoundAtomCue | its music near an Abscess |  |
| `BGMStateArray` | list of [BGMState](../structs.md#bgmstate) | the music other places of the map asked for, by rank |  |
