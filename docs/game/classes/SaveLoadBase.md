# The window to save and load

`/Script/Project.SaveLoadBase`, a kind of `Actor`.

Lists the slots, saves and loads. The Blueprint is `BP_SaveLoadCtrl_2_C`. To save or load without the window, take [`smtvv.save_load`](../save_load.md).

| Function | What it does |
| --- | --- |
| [`EntryBibleByShiseijo`](#entrybiblebyshiseijo) | Writes one of them into the Compendium. |
| [`GetDefaultFamilyName`](#getdefaultfamilyname) | Gives the family name the game offers. |
| [`GetDefaultGivenName`](#getdefaultgivenname) | Gives the first name the game offers. |
| [`GetHeaderData`](#getheaderdata) | Gives what the window shows of a slot. |
| [`GetHeaderSlotLength`](#getheaderslotlength) | Counts the slots; 0 until they are read. |
| [`GetLastSelectSlotIndex`](#getlastselectslotindex) | Gives the slot the player chose last, else the newest one. |
| [`GetLatestTimeStampSlotIndex`](#getlatesttimestampslotindex) | Gives the slot that was saved last. |
| [`GetLocationMessageID`](#getlocationmessageid) | The Blueprint gives the text of the place where the player saves. |
| [`GetSlotIndexForActivityStart`](#getslotindexforactivitystart) | Gives the newest slot of a route. The PlayStation starts there from its own menu. |
| [`IsCompatibleLanguageData`](#iscompatiblelanguagedata) | Tells whether a save fits the language of this game. |
| [`IsEnableCreationMode`](#isenablecreationmode) | Tells whether clear data can start a Godborn game too: its flag `scriptflagp0755_001_SATAN` is set. |
| [`IsEndDataLoad`](#isenddataload) | Tells whether that is done. |
| [`IsEndDataSave`](#isenddatasave) | Tells whether that is done. |
| [`IsEndHeaderLoad`](#isendheaderload) | Tells whether that is done. |
| [`IsEnoughDlcContents`](#isenoughdlccontents) | Tells whether the player has all extras a save needs. |
| [`IsInheritSlot`](#isinheritslot) | Tells whether a slot holds clear data. |
| [`IsInstalledAreaSave`](#isinstalledareasave) | Tells whether the area of a save is installed. |
| [`IsNotLimitedByTrialVersion`](#isnotlimitedbytrialversion) | Tells whether this version of the game can load a save; only a trial version refuses some. |
| [`IsSavedSlot`](#issavedslot) | Tells whether a slot holds a save. |
| [`IsTokyoKeyFreeSave`](#istokyokeyfreesave) | The Blueprint answers whether the story lets the player save here, on the large map of Tokyo (map 50). |
| [`IsUnlockedShiseijoBible`](#isunlockedshiseijobible) | Tells whether one of them is unlocked. |
| [`IsValidHeaderSlotIndex`](#isvalidheaderslotindex) | Tells whether there is such a slot. |
| [`NeedShiseijoBibleMsg`](#needshiseijobiblemsg) | Tells whether the player must still be told so. |
| [`ResetLuciferDefeatedForSystemData`](#resetluciferdefeatedforsystemdata) | Takes that back, if the file could not be saved. |
| [`StartDataLoad`](#startdataload) | Starts to load a slot. |
| [`StartDataSave`](#startdatasave) | Starts to save to a slot. |
| [`StartHeaderLoad`](#startheaderload) | Starts to read what the window shows of every slot. |
| [`StartHeaderLoadNonAsync`](#startheaderloadnonasync) | Reads it at once. |
| [`UnlockShiseijoBible`](#unlockshiseijobible) | Unlocks Tao and Yoko in the Compendium by the endings the player has seen. |
| [`UpdateLuciferDefeatedForSystemData`](#updateluciferdefeatedforsystemdata) | Notes in the options' file that Lucifer was defeated. |

### EntryBibleByShiseijo

Writes one of them into the Compendium.

```lua
EntryBibleByShiseijo(shiseijo: E_SHISEIJO)
```

| Takes | Type | |
| --- | --- | --- |
| `shiseijo` | [E_SHISEIJO](../enums.md#e_shiseijo) | Tao or Yoko |

**Called by** 1 function of the game's Blueprints, in `BP_SaveLoadCtrl_2`.

*Read in its code. From the game's own Blueprints that use it.*

### GetDefaultFamilyName

Gives the family name the game offers.

```lua
GetDefaultFamilyName() -> string
```

**Gives** string

**Called by** no Blueprint of the game.

*Read in its code.*

### GetDefaultGivenName

Gives the first name the game offers.

```lua
GetDefaultGivenName() -> string
```

**Gives** string

**Called by** no Blueprint of the game.

*Read in its code.*

### GetHeaderData

Gives what the window shows of a slot.

```lua
GetHeaderData(Index: integer) -> SaveLoadHeaderData
```

| Takes | Type | |
| --- | --- | --- |
| `Index` | integer | the slot |

**Gives** [SaveLoadHeaderData](../structs.md#saveloadheaderdata)

**Called by** 1 function of the game's Blueprints, in `BP_SaveLoadCtrl_2`.

*Read in its code. From the game's own Blueprints that use it.*

### GetHeaderSlotLength

Counts the slots; 0 until they are read.

```lua
GetHeaderSlotLength() -> integer
```

**Gives** integer

**Called by** 5 functions of the game's Blueprints, in `BP_SaveLoadCtrl_2`.

*Read in its code. From the game's own Blueprints that use it.*

### GetLastSelectSlotIndex

Gives the slot the player chose last, else the newest one.

```lua
GetLastSelectSlotIndex() -> integer
```

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_SaveLoadCtrl_2`.

*Read in its code. From the game's own Blueprints that use it.*

### GetLatestTimeStampSlotIndex

Gives the slot that was saved last.

```lua
GetLatestTimeStampSlotIndex() -> integer
```

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_SaveLoadCtrl_2`.

*Read in its code. From the game's own Blueprints that use it.*

### GetLocationMessageID

The Blueprint gives the text of the place where the player saves.

```lua
GetLocationMessageID() -> integer
```

**Gives** integer

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### GetSlotIndexForActivityStart

Gives the newest slot of a route. The PlayStation starts there from its own menu.

```lua
GetSlotIndexForActivityStart(route: E_OldNewRoute) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `route` | [E_OldNewRoute](../enums.md#e_oldnewroute) | the route |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_ActivityStartDataLoader`.

*Read in its code. From the game's own Blueprints that use it.*

### IsCompatibleLanguageData

Tells whether a save fits the language of this game.

```lua
IsCompatibleLanguageData(Index: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Index` | integer | the slot |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_SaveLoadCtrl_2`.

*Read in its code. From the game's own Blueprints that use it.*

### IsEnableCreationMode

Tells whether clear data can start a Godborn game too: its flag `scriptflagp0755_001_SATAN` is set.

```lua
IsEnableCreationMode() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_SaveLoadCtrl_2`.

*Read in its code. From the game's own Blueprints that use it.*

### IsEndDataLoad

Tells whether that is done.

```lua
IsEndDataLoad() -> complete: boolean, Success: boolean
```

**Gives** whether it is done, and whether it worked

**Called by** 2 functions of the game's Blueprints, in `BP_ActivityStartDataLoader`, `BP_SaveLoadCtrl_2`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### IsEndDataSave

Tells whether that is done.

```lua
IsEndDataSave() -> complete: boolean, Success: boolean
```

**Gives** whether it is done, and whether it worked

**Called by** 1 function of the game's Blueprints, in `BP_SaveLoadCtrl_2`.

*Read in its code. From the game's own Blueprints that use it.*

### IsEndHeaderLoad

Tells whether that is done.

```lua
IsEndHeaderLoad() -> complete: boolean, Success: boolean
```

**Gives** whether it is done, and whether it worked

**Called by** 2 functions of the game's Blueprints, in `BP_ActivityStartDataLoader`, `BP_SaveLoadCtrl_2`.

*Read in its code. From the game's own Blueprints that use it.*

### IsEnoughDlcContents

Tells whether the player has all extras a save needs.

```lua
IsEnoughDlcContents(Index: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Index` | integer | the slot |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_SaveLoadCtrl_2`.

*Read in its code. From the game's own Blueprints that use it.*

### IsInheritSlot

Tells whether a slot holds clear data.

```lua
IsInheritSlot(Index: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Index` | integer | the slot |

**Gives** boolean

**Called by** 2 functions of the game's Blueprints, in `BP_SaveLoadCtrl_2`.

*Read in its code. From the game's own Blueprints that use it.*

### IsInstalledAreaSave

Tells whether the area of a save is installed.

```lua
IsInstalledAreaSave(Index: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Index` | integer | the slot |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_SaveLoadCtrl_2`.

*Read in its code. From the game's own Blueprints that use it.*

### IsNotLimitedByTrialVersion

Tells whether this version of the game can load a save; only a trial version refuses some.

```lua
IsNotLimitedByTrialVersion(Index: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Index` | integer | the slot |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_SaveLoadCtrl_2`.

*Read in its code. From the game's own Blueprints that use it.*

### IsSavedSlot

Tells whether a slot holds a save.

```lua
IsSavedSlot(Index: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Index` | integer | the slot |

**Gives** boolean

**Called by** 3 functions of the game's Blueprints, in `BP_SaveLoadCtrl_2`.

*Read in its code. From the game's own Blueprints that use it.*

### IsTokyoKeyFreeSave

The Blueprint answers whether the story lets the player save here, on the large map of Tokyo (map 50).

```lua
IsTokyoKeyFreeSave() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### IsUnlockedShiseijoBible

Tells whether one of them is unlocked.

```lua
IsUnlockedShiseijoBible(shiseijo: E_SHISEIJO) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `shiseijo` | [E_SHISEIJO](../enums.md#e_shiseijo) | Tao or Yoko |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_SaveLoadCtrl_2`.

*Read in its code. From the game's own Blueprints that use it.*

### IsValidHeaderSlotIndex

Tells whether there is such a slot.

```lua
IsValidHeaderSlotIndex(Index: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Index` | integer | the slot |

**Gives** boolean

**Called by** 4 functions of the game's Blueprints, in `BP_SaveLoadCtrl_2`.

*Read in its code. From the game's own Blueprints that use it.*

### NeedShiseijoBibleMsg

Tells whether the player must still be told so.

```lua
NeedShiseijoBibleMsg(shiseijo: E_SHISEIJO) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `shiseijo` | [E_SHISEIJO](../enums.md#e_shiseijo) | Tao or Yoko |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_SaveLoadCtrl_2`.

*Read in its code. From the game's own Blueprints that use it.*

### ResetLuciferDefeatedForSystemData

Takes that back, if the file could not be saved.

```lua
ResetLuciferDefeatedForSystemData()
```

**Called by** 1 function of the game's Blueprints, in `BP_SaveLoadCtrl_2`.

*Read in its code. From the game's own Blueprints that use it.*

### StartDataLoad

Starts to load a slot.

```lua
StartDataLoad(Index: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `Index` | integer | the slot |

**Called by** 2 functions of the game's Blueprints, in `BP_ActivityStartDataLoader`, `BP_SaveLoadCtrl_2`.

*From the game's own Blueprints that use it.*

### StartDataSave

Starts to save to a slot.

```lua
StartDataSave(Index: integer, isInheritSave: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `Index` | integer | the slot |
| `isInheritSave` | boolean | true for clear data, from which a new game plus starts |

> [!WARNING]
> It overwrites the slot without asking.

**Called by** 1 function of the game's Blueprints, in `BP_SaveLoadCtrl_2`.

*From the game's own Blueprints that use it.*

### StartHeaderLoad

Starts to read what the window shows of every slot.

```lua
StartHeaderLoad()
```

**Called by** 2 functions of the game's Blueprints, in `BP_ActivityStartDataLoader`, `BP_SaveLoadCtrl_2`.

*From the game's own Blueprints that use it.*

### StartHeaderLoadNonAsync

Reads it at once.

```lua
StartHeaderLoadNonAsync()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### UnlockShiseijoBible

Unlocks Tao and Yoko in the Compendium by the endings the player has seen.

```lua
UnlockShiseijoBible()
```

**Called by** 1 function of the game's Blueprints, in `BP_SaveLoadCtrl_2`.

*Read in its code. From the game's own Blueprints that use it.*

### UpdateLuciferDefeatedForSystemData

Notes in the options' file that Lucifer was defeated.

```lua
UpdateLuciferDefeatedForSystemData() -> boolean
```

**Gives** true if that is new, so the file must be saved

**Called by** 1 function of the game's Blueprints, in `BP_SaveLoadCtrl_2`.

*Read in its code. From the game's own Blueprints that use it.*
