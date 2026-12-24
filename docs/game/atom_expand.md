# Playing sounds

`smtvv.atom_expand`, the game's `AtomExpand`.

| Function | What it does |
| --- | --- |
| [`IsInCategory`](#isincategory) | Tells whether a sound belongs to a category, such as music or voices. |
| [`IsPreparedStreamSound`](#ispreparedstreamsound) | Tells whether the start of a long sound is loaded. |
| [`PlaySound2DRooted`](#playsound2drooted) | Plays a sound that goes on while the map changes. |
| [`PrepareStreamSound`](#preparestreamsound) | Loads the start of a long sound, so that it can play at once. |

### IsInCategory

Tells whether a sound belongs to a category, such as music or voices.

```lua
smtvv.atom_expand.IsInCategory(Cue: SoundAtomCue, CategoryName: string) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Cue` | SoundAtomCue | the sound |
| `CategoryName` | string | the category's name |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### IsPreparedStreamSound

Tells whether the start of a long sound is loaded.

```lua
smtvv.atom_expand.IsPreparedStreamSound(Comp: AtomComponent) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Comp` | AtomComponent | the sound's component |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_MovieCtrl`.

*From the game's own Blueprints that use it.*

### PlaySound2DRooted

Plays a sound that goes on while the map changes.

```lua
smtvv.atom_expand.PlaySound2DRooted(Cue: SoundAtomCue, bAutoDestroy: boolean) -> AtomComponent
```

| Takes | Type | |
| --- | --- | --- |
| `Cue` | SoundAtomCue | the sound |
| `bAutoDestroy` | boolean | true lets the player of the sound go when it ends |

**Gives** the sound that plays

**Called by** 4 functions of the game's Blueprints, in `BP_MapWarpEffect`, `BP_SaveLoadCtrl_2`.

*From the game's own Blueprints that use it.*

### PrepareStreamSound

Loads the start of a long sound, so that it can play at once.

```lua
smtvv.atom_expand.PrepareStreamSound(Comp: AtomComponent)
```

| Takes | Type | |
| --- | --- | --- |
| `Comp` | AtomComponent | the sound's component |

**Called by** 1 function of the game's Blueprints, in `BP_MovieCtrl`.

*From the game's own Blueprints that use it.*
