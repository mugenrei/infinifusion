# Finding assets

`smtvv.asset`, the game's `BPL_Asset`.

| Function | What it does |
| --- | --- |
| [`GetBlueprintGeneratedActorClass`](#getblueprintgeneratedactorclass) | Always gives nothing in the retail game. |
| [`LoadObjectBlocking`](#loadobjectblocking) | Loads an asset, and lets the game stand still until it is there. |
| [`SearchEventLipSync`](#searcheventlipsync) | Finds the mouth's movement for a spoken line by its name. |
| [`SearchEventLipSyncEx`](#searcheventlipsyncex) | Finds the mouth's movement for a spoken line by its name, in one folder if wanted. |
| [`SearchEventVoice`](#searcheventvoice) | Finds the sound of a spoken line by its name. |
| [`SearchEventVoiceEx`](#searcheventvoiceex) | Finds the sound of a spoken line by its name, in one folder if wanted. |

### GetBlueprintGeneratedActorClass

Always gives nothing in the retail game.

```lua
smtvv.asset.GetBlueprintGeneratedActorClass(BPAsset: Object) -> class of Actor
```

| Takes | Type | |
| --- | --- | --- |
| `BPAsset` | Object | not used |

**Gives** class of Actor

**Called by** no Blueprint of the game.

*Read in its code.*

### LoadObjectBlocking

Loads an asset, and lets the game stand still until it is there.

```lua
smtvv.asset.LoadObjectBlocking(SoftObjectReference: Object) -> Object
```

| Takes | Type | |
| --- | --- | --- |
| `SoftObjectReference` | Object | the asset |

**Gives** Object

**Called by** 15 functions of the game's Blueprints, among them `BP_CharaChanger_2DBase`, `BP_CharaChanger_Base`, `BP_CharaChanger_Camp2`, `BP_StatusUICtrl`.

*From the game's own Blueprints that use it.*

### SearchEventLipSync

Finds the mouth's movement for a spoken line by its name.

```lua
smtvv.asset.SearchEventLipSync(Filename: name) -> CharaLipSync
```

| Takes | Type | |
| --- | --- | --- |
| `Filename` | name | the name |

**Gives** CharaLipSync

**Called by** 1 function of the game's Blueprints, in `BP_EventVoice`.

*Read in its code. From the game's own Blueprints that use it.*

### SearchEventLipSyncEx

Finds the mouth's movement for a spoken line by its name, in one folder if wanted.

```lua
smtvv.asset.SearchEventLipSyncEx(Filename: name, Path: name, usePath: boolean) -> CharaLipSync
```

| Takes | Type | |
| --- | --- | --- |
| `Filename` | name | the name |
| `Path` | name | the folder |
| `usePath` | boolean | true looks only there |

**Gives** CharaLipSync

**Called by** no Blueprint of the game.

*Read in its code.*

### SearchEventVoice

Finds the sound of a spoken line by its name.

```lua
smtvv.asset.SearchEventVoice(voiceName: name) -> SoundAtomCue
```

| Takes | Type | |
| --- | --- | --- |
| `voiceName` | name | the name |

**Gives** SoundAtomCue

**Called by** 1 function of the game's Blueprints, in `BP_EventVoice`.

*Read in its code. From the game's own Blueprints that use it.*

### SearchEventVoiceEx

Finds the sound of a spoken line by its name, in one folder if wanted.

```lua
smtvv.asset.SearchEventVoiceEx(voiceName: name, Path: name, usePath: boolean) -> SoundAtomCue
```

| Takes | Type | |
| --- | --- | --- |
| `voiceName` | name | the name |
| `Path` | name | the folder |
| `usePath` | boolean | true looks only there |

**Gives** SoundAtomCue

**Called by** no Blueprint of the game.

*Read in its code.*
