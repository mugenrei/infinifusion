# The title screen

`smtvv.title`, the game's `BPL_Title`.

| Function | What it does |
| --- | --- |
| [`CheckDisplayCopyrightFromPlatform`](#checkdisplaycopyrightfromplatform) | Tells whether a page of the copyright notes is for this platform. |
| [`CheckEnableConvertSaveData`](#checkenableconvertsavedata) | Always gives false in the retail game. |
| [`EnableCountUpNoInputTime`](#enablecountupnoinputtime) | Tells whether the title counts the time without a key, after which the film plays. |
| [`GetActivityTargetSaveDataType`](#getactivitytargetsavedatatype) | Tells which story the platform's activity cards ask for. A PC has none: always the first. |
| [`GetGamertag`](#getgamertag) | Gives an Xbox player's name. Empty on a PC. |
| [`GetTitleTopSelection`](#gettitletopselection) | Lists the choices of the title screen: new game, load, options and so on. |
| [`IsActivityStart`](#isactivitystart) | Always gives false in the retail game. |
| [`IsRequestedTitleMovie`](#isrequestedtitlemovie) | Tells whether the film plays before the title. |
| [`SetRequestTitleMovie`](#setrequesttitlemovie) | Sets whether the film plays before the title. |
| [`UseGamertag`](#usegamertag) | Always gives false in the retail game. |
| [`UsePCTitle`](#usepctitle) | Tells whether the title is the one for a PC. Always yes on a PC. |

### CheckDisplayCopyrightFromPlatform

Tells whether a page of the copyright notes is for this platform.

```lua
smtvv.title.CheckDisplayCopyrightFromPlatform(order: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `order` | integer | the page, from 0 |

**Gives** boolean

In the game: `CheckDisplayCopyrightFromPlatform(1)` gave `true` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `WB_Copyright`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### CheckEnableConvertSaveData

Always gives false in the retail game.

```lua
smtvv.title.CheckEnableConvertSaveData() -> boolean
```

**Gives** boolean

In the game: `CheckEnableConvertSaveData()` gave `false` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_TitleCtrl`.

*Read in its code.*

### EnableCountUpNoInputTime

Tells whether the title counts the time without a key, after which the film plays.

```lua
smtvv.title.EnableCountUpNoInputTime() -> boolean
```

**Gives** boolean

In the game: `EnableCountUpNoInputTime()` gave `true` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_TitleCtrl`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetActivityTargetSaveDataType

Tells which story the platform's activity cards ask for. A PC has none: always the first.

```lua
smtvv.title.GetActivityTargetSaveDataType() -> E_OldNewRoute
```

**Gives** [E_OldNewRoute](enums.md#e_oldnewroute)

In the game: `GetActivityTargetSaveDataType()` gave `"E_OldRoute"` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_ActivityStartDataLoader`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetGamertag

Gives an Xbox player's name. Empty on a PC.

```lua
smtvv.title.GetGamertag(inFontData: EnableCheckGamertagFontData, modern: boolean, modernSuffix: boolean, repCharforGarbledChar: string) -> string
```

| Takes | Type | |
| --- | --- | --- |
| `inFontData` | [EnableCheckGamertagFontData](structs.md#enablecheckgamertagfontdata) | the letters the game can show |
| `modern` | boolean | true for the new kind of names |
| `modernSuffix` | boolean | true with the number behind it |
| `repCharforGarbledChar` | string | what stands for a letter it cannot show |

**Gives** string

**Called by** 1 function of the game's Blueprints, in `BP_BootCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetTitleTopSelection

Lists the choices of the title screen: new game, load, options and so on.

```lua
smtvv.title.GetTitleTopSelection(enableConvert: boolean) -> retSelection: list of E_TITLE_TOP_SELECTION
```

| Takes | Type | |
| --- | --- | --- |
| `enableConvert` | boolean | true adds the choice to take over the save of the first game |

**Gives** `retSelection` (list of [E_TITLE_TOP_SELECTION](enums.md#e_title_top_selection))

In the game: `GetTitleTopSelection(false)` gave `{"E_TITLE_TOP_SELECTION_NEWGAME", "E_TITLE_TOP_SELECTION_LOADGAME", "E_TITLE_TOP_SELECTION_OPTIONS", …` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_TitleCtrl`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### IsActivityStart

Always gives false in the retail game.

```lua
smtvv.title.IsActivityStart() -> boolean
```

**Gives** boolean

In the game: `IsActivityStart()` gave `false` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `LV_TitleBoot_Common`.

*Read in its code.*

### IsRequestedTitleMovie

Tells whether the film plays before the title.

```lua
smtvv.title.IsRequestedTitleMovie() -> boolean
```

**Gives** boolean

In the game: `IsRequestedTitleMovie()` gave `false` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `LV_Title`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### SetRequestTitleMovie

Sets whether the film plays before the title.

```lua
smtvv.title.SetRequestTitleMovie(useFirstMovie: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `useFirstMovie` | boolean | true for yes |

**Called by** 2 functions of the game's Blueprints, in `BP_LogoGameMode`, `LV_Title`.

*Read in its code. From the game's own Blueprints that use it.*

### UseGamertag

Always gives false in the retail game.

```lua
smtvv.title.UseGamertag() -> boolean
```

**Gives** boolean

In the game: `UseGamertag()` gave `false` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_BootCtrl`.

*Read in its code.*

### UsePCTitle

Tells whether the title is the one for a PC. Always yes on a PC.

```lua
smtvv.title.UsePCTitle() -> boolean
```

**Gives** boolean

In the game: `UsePCTitle()` gave `true` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*
