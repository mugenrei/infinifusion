# Abscesses on the map

`smtvv.magatsuka`, the game's `BPL_Magatsuka`, a Blueprint the game loads when it needs it.

Switches the look and the music around Abscesses. A Blueprint.

| Function | What it does |
| --- | --- |
| [`ChangeBGM_MagatsukaOrMap`](#changebgm_magatsukaormap) | Plays the music of an Abscess or of the map, by whether one is near. |
| [`MagatsukaFound_To_OtherScene`](#magatsukafound_to_otherscene) | Lets the look of a found Abscess rest, as when the menu opens. |
| [`OtherScene_To_MagatsukaFound`](#otherscene_to_magatsukafound) | Brings the look of a found Abscess back, as when the menu closes. |
| [`RecalcMagatsukaGaze`](#recalcmagatsukagaze) | Lets Abscesses look for the player. |
| [`ReleaseMagatsukaGaze`](#releasemagatsukagaze) | Lets Abscesses lose the player. |
| [`ShowMagatsukaAll`](#showmagatsukaall) | Shows or hides Abscesses. |

### ChangeBGM_MagatsukaOrMap

Plays the music of an Abscess or of the map, by whether one is near.

```lua
smtvv.magatsuka.ChangeBGM_MagatsukaOrMap(FadeType: EFadeType)
```

| Takes | Type | |
| --- | --- | --- |
| `FadeType` | [EFadeType](enums.md#efadetype) | how the music changes |

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### MagatsukaFound_To_OtherScene

Lets the look of a found Abscess rest, as when the menu opens.

```lua
smtvv.magatsuka.MagatsukaFound_To_OtherScene()
```

**Called by** 4 functions of the game's Blueprints, in `BP_CampCotrol_2`, `MapCommonCtrl`, `BP_Traport`, `BP_RyuketsuHealCtrl`.

*From the game's own Blueprints that use it.*

### OtherScene_To_MagatsukaFound

Brings the look of a found Abscess back, as when the menu closes.

```lua
smtvv.magatsuka.OtherScene_To_MagatsukaFound()
```

**Called by** 3 functions of the game's Blueprints, in `BP_CampCotrol_2`, `MapCommonCtrl`, `BP_RyuketsuHealCtrl`.

*From the game's own Blueprints that use it.*

### RecalcMagatsukaGaze

Lets Abscesses look for the player.

```lua
smtvv.magatsuka.RecalcMagatsukaGaze(Actors: list of Actor) -> Actors: list of Actor
```

| Takes | Type | |
| --- | --- | --- |
| `Actors` | list of Actor | the Abscesses |

**Gives** `Actors` (list of Actor)

**Called by** 1 function of the game's Blueprints, in `MapCommonCtrl`.

*From the game's own Blueprints that use it.*

### ReleaseMagatsukaGaze

Lets Abscesses lose the player.

```lua
smtvv.magatsuka.ReleaseMagatsukaGaze(Actors: list of Actor) -> Actors: list of Actor
```

| Takes | Type | |
| --- | --- | --- |
| `Actors` | list of Actor | the Abscesses |

**Gives** `Actors` (list of Actor)

**Called by** 1 function of the game's Blueprints, in `MapCommonCtrl`.

*From the game's own Blueprints that use it.*

### ShowMagatsukaAll

Shows or hides Abscesses.

```lua
smtvv.magatsuka.ShowMagatsukaAll(Actors: list of Actor, Show: boolean) -> Actors: list of Actor
```

| Takes | Type | |
| --- | --- | --- |
| `Actors` | list of Actor | the Abscesses |
| `Show` | boolean | true shows them |

**Gives** `Actors` (list of Actor)

**Called by** 1 function of the game's Blueprints, in `MapCommonCtrl`.

*From the game's own Blueprints that use it.*
