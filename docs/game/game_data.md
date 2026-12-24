# The game as a whole

`smtvv.game_data`, the game's `BPL_GameData`.

How a new game starts, the time played, the moon, the route of the story, and what the menus remember.

| Function | What it does |
| --- | --- |
| [`AddMoonAge`](#addmoonage) | Lets the moon go on by some steps. After 16 it starts again. |
| [`ClearTotalGameTime`](#cleartotalgametime) | Sets the time played to 0. |
| [`Get_Debug_DLC_ClearAnnounceFlag`](#get_debug_dlc_clearannounceflag) | A help for the makers: always false in the retail game. |
| [`GetBtnHelpIconModeTick`](#getbtnhelpiconmodetick) | Tells whether the button help follows what the player uses. |
| [`GetBtnHelpInitIconMode`](#getbtnhelpiniticonmode) | Tells whether the button help starts with the signs of a controller. |
| [`GetCampHelpAllOnFlag`](#getcamphelpallonflag) | Tells whether the menu lists all pages of the tutorials, seen or not. |
| [`GetCampUtsusemiSortAscendingType`](#getcamputsusemisortascendingtype) | Tells whether the Essences in the menu are sorted upwards. |
| [`GetCampUtsusemiSortType`](#getcamputsusemisorttype) | Tells how the Essences in the menu are sorted. |
| [`GetCampWheelValue`](#getcampwheelvalue) | Tells how far the mouse wheel has turned in the menu. |
| [`GetIconHelpStatus`](#geticonhelpstatus) | Tells how far the window that explains icons is: 0 closed, 1 asked for, 2 open, 3 closing. |
| [`GetMoonAge`](#getmoonage) | Tells the age of the moon, from the new moon (`SILENT`) over `HALF` and `FULL` and back (`_REV`). |
| [`GetNeedDlcCheckAndAnnounceFlag`](#getneeddlccheckandannounceflag) | Tells whether the add-ons still have to be looked up and announced. |
| [`GetOldNewRoute`](#getoldnewroute) | Tells the route of the story: Canon of Creation (`E_OldRoute`), Canon of Vengeance (`E_NewRoute`) or still before the choice (`E_CommonRoute`). |
| [`GetReleaseAllBuyItemFlag`](#getreleaseallbuyitemflag) | A help for the makers: always false in the retail game. |
| [`GetTotalGameTime`](#gettotalgametime) | Tells how long this save was played. |
| [`GetUIListAnimationFadeType`](#getuilistanimationfadetype) | Tells how the lines of a list in the windows appear. |
| [`GetUtsusemiSortSkillId`](#getutsusemisortskillid) | Tells the skill the Essences are searched for, or 0. |
| [`GetUtsusemiSortUnusedFlag`](#getutsusemisortunusedflag) | Tells whether the search for Essences shows only unused ones. |
| [`InitCreationNewGame`](#initcreationnewgame) | Sets everything to the start of a Godborn game: it keeps what a Reborn game keeps, and the enemies are much stronger. |
| [`InitializeUtsusemiSortSkillBuffer`](#initializeutsusemisortskillbuffer) | Makes room for the skills of one element in the sorting of Essences. |
| [`InitializeUtsusemiSortSkillBuffer_AllAttr`](#initializeutsusemisortskillbuffer_allattr) | Makes room for the skills of every element in the sorting of Essences. The game does it as it starts. |
| [`InitNewGame`](#initnewgame) | Sets everything to the start of a new game. |
| [`InitReincarnationNewGame`](#initreincarnationnewgame) | Sets everything to the start of a Reborn game, which keeps the levels, party, items, Macca and Glory. |
| [`InitRenewalNewGame`](#initrenewalnewgame) | Sets everything to the start of a Newborn game, which keeps little: the Compendium, what is known about enemies, some Miracles. |
| [`IsBootingIconHelp`](#isbootingiconhelp) | Tells whether the window that explains icons is open. |
| [`IsCampHelpNewIconFlag`](#iscamphelpnewiconflag) | Tells whether a page of the tutorials was read in the menu, so that it has no "new" sign. |
| [`IsCampHelpOpened`](#iscamphelpopened) | Tells whether a page of the tutorials was seen, so that the menu lists it. |
| [`IsCampHelpOpenedByIndex`](#iscamphelpopenedbyindex) | Tells whether a page of the tutorials was seen, by its row in the table. |
| [`IsCampMenuNewIconOpened`](#iscampmenunewiconopened) | Tells whether a line of the menu was opened once, so that it has no "new" sign. |
| [`ResetUtsusemiSortSkillBuffer`](#resetutsusemisortskillbuffer) | Empties the skills of one element in the sorting of Essences. |
| [`ResetUtsusemiSortSkillBuffer_AllAttr`](#resetutsusemisortskillbuffer_allattr) | Empties the skills of every element in the sorting of Essences. |
| [`RestoreActivityIDfromGameData`](#restoreactivityidfromgamedata) | Takes the PlayStation's current activity from the save. On Windows it does nothing, but the game calls it at the end of loading a save, so `on` tells a mod that one is loaded. |
| [`Set_Debug_DLC_ClearAnnounceFlag`](#set_debug_dlc_clearannounceflag) | A help for the makers: it always sets false in the retail game. |
| [`SetBtnHelpIconModeTick`](#setbtnhelpiconmodetick) | A help for the makers; it does nothing in the retail game. |
| [`SetBtnHelpInitIconMode`](#setbtnhelpiniticonmode) | Chooses whether the button help starts with the signs of a controller. |
| [`SetCampHelpAllClosed`](#setcamphelpallclosed) | Lets the menu list only the pages of the tutorials that were seen. |
| [`SetCampHelpAllOnFlag`](#setcamphelpallonflag) | Lets the menu list all pages of the tutorials, seen or not. |
| [`SetCampHelpAllOpened`](#setcamphelpallopened) | Lets the menu list all pages of the tutorials. |
| [`SetCampHelpClosedByIndex`](#setcamphelpclosedbyindex) | Notes that a page of the tutorials was not seen, by its row in the table. |
| [`SetCampHelpNewIconFlag`](#setcamphelpnewiconflag) | Notes whether a page of the tutorials was read in the menu. |
| [`SetCampHelpOpened`](#setcamphelpopened) | Notes that a page of the tutorials was seen, so that the menu lists it. |
| [`SetCampHelpOpenedByIndex`](#setcamphelpopenedbyindex) | Notes that a page of the tutorials was seen, by its row in the table. |
| [`SetCampMenuNewIconFlag`](#setcampmenunewiconflag) | Notes that a line of the menu was opened, so that it has no "new" sign. |
| [`SetCampUtsusemiSortAscendingType`](#setcamputsusemisortascendingtype) | Chooses whether the Essences in the menu are sorted upwards. |
| [`SetCampUtsusemiSortType`](#setcamputsusemisorttype) | Chooses how the Essences in the menu are sorted. |
| [`SetCampWheelValue`](#setcampwheelvalue) | Sets how far the mouse wheel has turned in the menu. |
| [`SetIconHelpStatus`](#seticonhelpstatus) | Sets how far the window that explains icons is. |
| [`SetMoonAge`](#setmoonage) | Sets the age of the moon and starts its step anew. |
| [`SetNeedDlcCheckAndAnnounceFlag`](#setneeddlccheckandannounceflag) | Notes that the add-ons were looked up and announced. In the retail game it always notes this, whatever it is given. |
| [`SetOldNewRoute`](#setoldnewroute) | Notes the route of the story. |
| [`SetOldNewRouteFromEventFlag`](#setoldnewroutefromeventflag) | Notes the route of the story as its flags say. |
| [`SetReleaseAllBuyItemFlag`](#setreleaseallbuyitemflag) | A help for the makers; it does nothing in the retail game. |
| [`SetUIListAnimationFadeType`](#setuilistanimationfadetype) | Chooses how the lines of a list in the windows appear. |
| [`SetUtsusemiSortSkillBuffer`](#setutsusemisortskillbuffer) | Collects a demon's skills for the sorting of Essences by skill. |
| [`SetUtsusemiSortSkillId`](#setutsusemisortskillid) | Chooses the skill the Essences are searched for. |
| [`SetUtsusemiSortUnusedFlag`](#setutsusemisortunusedflag) | Chooses whether the search for Essences shows only unused ones. |
| [`StoreActivityIDtoGameData`](#storeactivityidtogamedata) | Notes the PlayStation's current activity in the save. |
| [`UpdateTotalGameTime`](#updatetotalgametime) | Adds to the time played, up to 9,999 hours. |
| [`UtsusemiSortSkillBufferSort`](#utsusemisortskillbuffersort) | Sorts the collected skills of one element. |

### AddMoonAge

Lets the moon go on by some steps. After 16 it starts again.

```lua
smtvv.game_data.AddMoonAge(addValue: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `addValue` | integer | how many steps |

**Called by** 1 function of the game's Blueprints, in `BP_MoonAgeCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### ClearTotalGameTime

Sets the time played to 0.

```lua
smtvv.game_data.ClearTotalGameTime()
```

**Called by** 1 function of the game's Blueprints, in `BP_DebugGameData_PlayTimeEdit`.

*Read in its code. From the game's own Blueprints that use it.*

### Get_Debug_DLC_ClearAnnounceFlag

A help for the makers: always false in the retail game.

```lua
smtvv.game_data.Get_Debug_DLC_ClearAnnounceFlag() -> boolean
```

**Gives** boolean

In the game: `Get_Debug_DLC_ClearAnnounceFlag()` gave `false` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `BP_DLCAnnouncer`, `BPL_DebugDLC`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetBtnHelpIconModeTick

Tells whether the button help follows what the player uses.

```lua
smtvv.game_data.GetBtnHelpIconModeTick() -> boolean
```

**Gives** boolean

In the game: `GetBtnHelpIconModeTick()` gave `true` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `BPL_UIDebugMenu`, `WB_BtnHelp_ActionMappingIcon`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetBtnHelpInitIconMode

Tells whether the button help starts with the signs of a controller.

```lua
smtvv.game_data.GetBtnHelpInitIconMode() -> boolean
```

**Gives** boolean

In the game: `GetBtnHelpInitIconMode()` gave `true` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `WB_BtnHelp_ActionMappingIcon`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetCampHelpAllOnFlag

Tells whether the menu lists all pages of the tutorials, seen or not.

```lua
smtvv.game_data.GetCampHelpAllOnFlag() -> boolean
```

**Gives** boolean

In the game: `GetCampHelpAllOnFlag()` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetCampUtsusemiSortAscendingType

Tells whether the Essences in the menu are sorted upwards.

```lua
smtvv.game_data.GetCampUtsusemiSortAscendingType() -> boolean
```

**Gives** boolean

In the game: `GetCampUtsusemiSortAscendingType()` gave `true` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetCampUtsusemiSortType

Tells how the Essences in the menu are sorted.

```lua
smtvv.game_data.GetCampUtsusemiSortType() -> integer
```

**Gives** integer

In the game: `GetCampUtsusemiSortType()` gave `0` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetCampWheelValue

Tells how far the mouse wheel has turned in the menu.

```lua
smtvv.game_data.GetCampWheelValue() -> number
```

**Gives** number

In the game: `GetCampWheelValue()` gave `0` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetIconHelpStatus

Tells how far the window that explains icons is: 0 closed, 1 asked for, 2 open, 3 closing.

```lua
smtvv.game_data.GetIconHelpStatus() -> integer
```

**Gives** integer

In the game: `GetIconHelpStatus()` gave `0` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BPL_UIManager`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetMoonAge

Tells the age of the moon, from the new moon (`SILENT`) over `HALF` and `FULL` and back (`_REV`).

```lua
smtvv.game_data.GetMoonAge() -> E_MOON_AGE
```

**Gives** [E_MOON_AGE](enums.md#e_moon_age)

```lua
if smtvv.game_data.GetMoonAge() == "E_MOON_AGE_FULL" then infinifusion.log("full moon") end
```

In the game: `GetMoonAge()` gave `"E_MOON_AGE_3_8"` on the map and in a battle

**Called by** 11 functions of the game's Blueprints, among them `BP_TalkCtrl`, `BPL_MapDebug`, `BP_MapDebug_MoonAge`, `MM_M060_EM2332`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetNeedDlcCheckAndAnnounceFlag

Tells whether the add-ons still have to be looked up and announced.

```lua
smtvv.game_data.GetNeedDlcCheckAndAnnounceFlag() -> boolean
```

**Gives** boolean

In the game: `GetNeedDlcCheckAndAnnounceFlag()` gave `false` on the map and in a battle

**Called by** 5 functions of the game's Blueprints, among them `BPL_DebugDLC`, `MEC_Ryuketsu`, `BP_DifficulitySelectCtrl_2`, `BP_OptionCtrl_2`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetOldNewRoute

Tells the route of the story: Canon of Creation (`E_OldRoute`), Canon of Vengeance (`E_NewRoute`) or still before the choice (`E_CommonRoute`).

```lua
smtvv.game_data.GetOldNewRoute() -> E_OldNewRoute
```

**Gives** [E_OldNewRoute](enums.md#e_oldnewroute)

In the game: `GetOldNewRoute()` gave `"E_NewRoute"` on the map and in a battle

**Called by** 143 functions of the game's Blueprints, among them `MM_M060_EM2700`, `MM_M060_EM2701`, `MM_M061_EM2705`, `MM_M062_EM2704`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetReleaseAllBuyItemFlag

A help for the makers: always false in the retail game.

```lua
smtvv.game_data.GetReleaseAllBuyItemFlag() -> boolean
```

**Gives** boolean

In the game: `GetReleaseAllBuyItemFlag()` gave `false` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_ShopCtrl2`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetTotalGameTime

Tells how long this save was played.

```lua
smtvv.game_data.GetTotalGameTime() -> integer
```

**Gives** the seconds

In the game: `GetTotalGameTime()` gave `199552` on the map; `GetTotalGameTime()` gave `199559` in a battle

**Called by** 1 function of the game's Blueprints, in `BP_DebugGameData_PlayTimeEdit`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetUIListAnimationFadeType

Tells how the lines of a list in the windows appear.

```lua
smtvv.game_data.GetUIListAnimationFadeType() -> integer
```

**Gives** integer

In the game: `GetUIListAnimationFadeType()` gave `0` on the map and in a battle

**Called by** 9 functions of the game's Blueprints, in `WB_CharaStatus`, `BPL_UIDebugMenu`, `WB_ResultTop`, `WB_Option_2`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetUtsusemiSortSkillId

Tells the skill the Essences are searched for, or 0.

```lua
smtvv.game_data.GetUtsusemiSortSkillId() -> integer
```

**Gives** integer

In the game: `GetUtsusemiSortSkillId()` gave `0` on the map and in a battle

**Called by** 5 functions of the game's Blueprints, in `BPL_UIDebugMenu`, `BPL_SkillSearchSortWindow`, `BP_SkillSearchSortCtrl`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetUtsusemiSortUnusedFlag

Tells whether the search for Essences shows only unused ones.

```lua
smtvv.game_data.GetUtsusemiSortUnusedFlag() -> boolean
```

**Gives** boolean

In the game: `GetUtsusemiSortUnusedFlag()` gave `false` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BPL_UIDebugMenu`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### InitCreationNewGame

Sets everything to the start of a Godborn game: it keeps what a Reborn game keeps, and the enemies are much stronger.

```lua
smtvv.game_data.InitCreationNewGame()
```

> [!WARNING]
> The game that is running is lost if it was not saved.

**Called by** 1 function of the game's Blueprints, in `BP_SaveLoadCtrl_2`.

*Read in its code. From the game's own Blueprints that use it.*

### InitializeUtsusemiSortSkillBuffer

Makes room for the skills of one element in the sorting of Essences.

```lua
smtvv.game_data.InitializeUtsusemiSortSkillBuffer(InPriority: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InPriority` | integer | the element's number |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### InitializeUtsusemiSortSkillBuffer_AllAttr

Makes room for the skills of every element in the sorting of Essences. The game does it as it starts.

```lua
smtvv.game_data.InitializeUtsusemiSortSkillBuffer_AllAttr() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `ProjectGameInstance`.

*From the game's own Blueprints that use it.*

### InitNewGame

Sets everything to the start of a new game.

```lua
smtvv.game_data.InitNewGame()
```

> [!WARNING]
> The game that is running is lost if it was not saved.

**Called by** 2 functions of the game's Blueprints, in `BP_SaveLoadCtrl_2`, `LV_Title`.

*From the game's own Blueprints that use it.*

### InitReincarnationNewGame

Sets everything to the start of a Reborn game, which keeps the levels, party, items, Macca and Glory.

```lua
smtvv.game_data.InitReincarnationNewGame()
```

> [!WARNING]
> The game that is running is lost if it was not saved.

**Called by** 1 function of the game's Blueprints, in `BP_SaveLoadCtrl_2`.

*Read in its code. From the game's own Blueprints that use it.*

### InitRenewalNewGame

Sets everything to the start of a Newborn game, which keeps little: the Compendium, what is known about enemies, some Miracles.

```lua
smtvv.game_data.InitRenewalNewGame()
```

> [!WARNING]
> The game that is running is lost if it was not saved.

**Called by** 1 function of the game's Blueprints, in `BP_SaveLoadCtrl_2`.

*Read in its code. From the game's own Blueprints that use it.*

### IsBootingIconHelp

Tells whether the window that explains icons is open.

```lua
smtvv.game_data.IsBootingIconHelp() -> boolean
```

**Gives** boolean

In the game: `IsBootingIconHelp()` gave `false` on the map and in a battle

**Called by** 3 functions of the game's Blueprints, in `BP_CampTopCtrl`, `BP_BattleCharaPanelCtrl`, `BP_UniteCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### IsCampHelpNewIconFlag

Tells whether a page of the tutorials was read in the menu, so that it has no "new" sign.

```lua
smtvv.game_data.IsCampHelpNewIconFlag(InMessageId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InMessageId` | integer | the page's number |

**Gives** boolean

In the game: `IsCampHelpNewIconFlag(1)` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### IsCampHelpOpened

Tells whether a page of the tutorials was seen, so that the menu lists it.

```lua
smtvv.game_data.IsCampHelpOpened(InMessageId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InMessageId` | integer | the page's number |

**Gives** boolean

In the game: `IsCampHelpOpened(1)` gave `true` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### IsCampHelpOpenedByIndex

Tells whether a page of the tutorials was seen, by its row in the table.

```lua
smtvv.game_data.IsCampHelpOpenedByIndex(InIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the row, from 0 |

**Gives** boolean

In the game: `IsCampHelpOpenedByIndex(1)` gave `true` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `BP_CampDebug_HelpName`, `BP_SaveLoadCtrl_2`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### IsCampMenuNewIconOpened

Tells whether a line of the menu was opened once, so that it has no "new" sign.

```lua
smtvv.game_data.IsCampMenuNewIconOpened(InMenuIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InMenuIndex` | integer | the line's place in the menu, from 0 |

**Gives** boolean

In the game: `IsCampMenuNewIconOpened(1)` gave `true` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `BP_CampTopCtrl`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### ResetUtsusemiSortSkillBuffer

Empties the skills of one element in the sorting of Essences.

```lua
smtvv.game_data.ResetUtsusemiSortSkillBuffer(InPriority: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InPriority` | integer | the element's number |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### ResetUtsusemiSortSkillBuffer_AllAttr

Empties the skills of every element in the sorting of Essences.

```lua
smtvv.game_data.ResetUtsusemiSortSkillBuffer_AllAttr() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### RestoreActivityIDfromGameData

Takes the PlayStation's current activity from the save. On Windows it does nothing, but the game calls it at the end of loading a save, so `on` tells a mod that one is loaded.

```lua
smtvv.game_data.RestoreActivityIDfromGameData()
```

**Called by** 3 functions of the game's Blueprints, in `BP_DebugLoad`, `BP_ActivityStartDataLoader`, `BP_SaveLoadCtrl_2`.

*Read in its code. From the game's own Blueprints that use it.*

### Set_Debug_DLC_ClearAnnounceFlag

A help for the makers: it always sets false in the retail game.

```lua
smtvv.game_data.Set_Debug_DLC_ClearAnnounceFlag(InParam: boolean) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InParam` | boolean | not used |

**Gives** boolean

**Called by** 2 functions of the game's Blueprints, in `BP_DLCAnnouncer`, `BP_DebugDLC_SetFlag_DispDisableAnnounce`.

*Read in its code. From the game's own Blueprints that use it.*

### SetBtnHelpIconModeTick

A help for the makers; it does nothing in the retail game.

```lua
smtvv.game_data.SetBtnHelpIconModeTick(IsActiveTick: boolean) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `IsActiveTick` | boolean | not used |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_UIDebug_BtnHelp_AutoUpdateIcon`.

*Read in its code. From the game's own Blueprints that use it.*

### SetBtnHelpInitIconMode

Chooses whether the button help starts with the signs of a controller.

```lua
smtvv.game_data.SetBtnHelpInitIconMode(IsGamePad: boolean) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `IsGamePad` | boolean | true for a controller, false for a keyboard |

**Gives** boolean

**Called by** 2 functions of the game's Blueprints, in `BP_UIDebug_BtnHelp_SetIcon_GamePad`, `BP_UIDebug_BtnHelp_SetIcon_KeyBoard`.

*Read in its code. From the game's own Blueprints that use it.*

### SetCampHelpAllClosed

Lets the menu list only the pages of the tutorials that were seen.

```lua
smtvv.game_data.SetCampHelpAllClosed() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampDebug_HelpOff`.

*Read in its code. From the game's own Blueprints that use it.*

### SetCampHelpAllOnFlag

Lets the menu list all pages of the tutorials, seen or not.

```lua
smtvv.game_data.SetCampHelpAllOnFlag(inFlag: boolean) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `inFlag` | boolean | true lists them all |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### SetCampHelpAllOpened

Lets the menu list all pages of the tutorials.

```lua
smtvv.game_data.SetCampHelpAllOpened() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampDebug_HelpOn`.

*Read in its code. From the game's own Blueprints that use it.*

### SetCampHelpClosedByIndex

Notes that a page of the tutorials was not seen, by its row in the table.

```lua
smtvv.game_data.SetCampHelpClosedByIndex(InIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the row, from 0 |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampDebug_HelpFlag`.

*Read in its code. From the game's own Blueprints that use it.*

### SetCampHelpNewIconFlag

Notes whether a page of the tutorials was read in the menu.

```lua
smtvv.game_data.SetCampHelpNewIconFlag(InMessageId: integer, inFlag: boolean) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InMessageId` | integer | the page's number |
| `inFlag` | boolean | true for read |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### SetCampHelpOpened

Notes that a page of the tutorials was seen, so that the menu lists it.

```lua
smtvv.game_data.SetCampHelpOpened(InMessageId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InMessageId` | integer | the page's number |

**Gives** boolean

**Called by** 3 functions of the game's Blueprints, in `WB_TutorialWindow2`.

*Read in its code. From the game's own Blueprints that use it.*

### SetCampHelpOpenedByIndex

Notes that a page of the tutorials was seen, by its row in the table.

```lua
smtvv.game_data.SetCampHelpOpenedByIndex(InIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the row, from 0 |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampDebug_HelpFlag`.

*Read in its code. From the game's own Blueprints that use it.*

### SetCampMenuNewIconFlag

Notes that a line of the menu was opened, so that it has no "new" sign.

```lua
smtvv.game_data.SetCampMenuNewIconFlag(InMenuIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InMenuIndex` | integer | the line's place in the menu, from 0 |

**Gives** boolean

**Called by** 2 functions of the game's Blueprints, in `BP_CampTopCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetCampUtsusemiSortAscendingType

Chooses whether the Essences in the menu are sorted upwards.

```lua
smtvv.game_data.SetCampUtsusemiSortAscendingType(InAscendingType: boolean) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InAscendingType` | boolean | true for upwards |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetCampUtsusemiSortType

Chooses how the Essences in the menu are sorted.

```lua
smtvv.game_data.SetCampUtsusemiSortType(InSortKind: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InSortKind` | integer | the number of the sorting |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetCampWheelValue

Sets how far the mouse wheel has turned in the menu.

```lua
smtvv.game_data.SetCampWheelValue(InValue: number) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InValue` | number | how far |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### SetIconHelpStatus

Sets how far the window that explains icons is.

```lua
smtvv.game_data.SetIconHelpStatus(InStatus: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InStatus` | integer | 0 closes it, 1 asks for it |

**Gives** boolean

**Called by** 22 functions of the game's Blueprints, among them `BPL_UIManager`, `BP_CampItemCtrl`, `BP_CampSkillCtrl`, `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetMoonAge

Sets the age of the moon and starts its step anew.

```lua
smtvv.game_data.SetMoonAge(moonAge: E_MOON_AGE)
```

| Takes | Type | |
| --- | --- | --- |
| `moonAge` | [E_MOON_AGE](enums.md#e_moon_age) |  |

**Called by** 2 functions of the game's Blueprints, in `BP_MapDebug_MoonAge`, `BP_MoonAgeCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetNeedDlcCheckAndAnnounceFlag

Notes that the add-ons were looked up and announced. In the retail game it always notes this, whatever it is given.

```lua
smtvv.game_data.SetNeedDlcCheckAndAnnounceFlag(IsNeed: boolean, IsForce: boolean) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `IsNeed` | boolean | not used |
| `IsForce` | boolean | not used |

**Gives** boolean

**Called by** 2 functions of the game's Blueprints, in `BP_DLCAnnouncer`, `BP_DebugDLC_SetFlag_NeedDLCCheck`.

*Read in its code. From the game's own Blueprints that use it.*

### SetOldNewRoute

Notes the route of the story.

```lua
smtvv.game_data.SetOldNewRoute(inOldNewRoute: E_OldNewRoute)
```

| Takes | Type | |
| --- | --- | --- |
| `inOldNewRoute` | [E_OldNewRoute](enums.md#e_oldnewroute) |  |

> [!WARNING]
> The flags of the story stay as they are; `SetOldNewRouteFromEventFlag` follows them.

**Called by** no Blueprint of the game.

*Read in its code.*

### SetOldNewRouteFromEventFlag

Notes the route of the story as its flags say.

```lua
smtvv.game_data.SetOldNewRouteFromEventFlag()
```

**Called by** 4 functions of the game's Blueprints, in `BPL_DebugEvent`, `BP_DebugEventNewRoute`, `BP_DebugEventOldRoute`, `LV_E2000`.

*From the game's own Blueprints that use it.*

### SetReleaseAllBuyItemFlag

A help for the makers; it does nothing in the retail game.

```lua
smtvv.game_data.SetReleaseAllBuyItemFlag(IsRelease: boolean) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `IsRelease` | boolean | not used |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_ShopDebug_ReleaseItemAll`.

*Read in its code. From the game's own Blueprints that use it.*

### SetUIListAnimationFadeType

Chooses how the lines of a list in the windows appear.

```lua
smtvv.game_data.SetUIListAnimationFadeType(InType: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InType` | integer | the number of the way |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_UIDebug_ListAnimation`.

*Read in its code. From the game's own Blueprints that use it.*

### SetUtsusemiSortSkillBuffer

Collects a demon's skills for the sorting of Essences by skill.

```lua
smtvv.game_data.SetUtsusemiSortSkillBuffer(InDevilId: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InDevilId` | integer | the kind of demon, by its number |

**Gives** how many were added

**Called by** no Blueprint of the game.

*Read in its code.*

### SetUtsusemiSortSkillId

Chooses the skill the Essences are searched for.

```lua
smtvv.game_data.SetUtsusemiSortSkillId(InSkillId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InSkillId` | integer | the skill's number |

**Gives** boolean

**Called by** 4 functions of the game's Blueprints, in `BP_UIDebug_UtsusemiSort`, `BPL_SkillSearchSortWindow`, `BP_SkillSearchSortCtrl`, `BP_CampCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### SetUtsusemiSortUnusedFlag

Chooses whether the search for Essences shows only unused ones.

```lua
smtvv.game_data.SetUtsusemiSortUnusedFlag(inFlag: boolean) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `inFlag` | boolean | true for unused ones only |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_UIDebug_UtsusemiSortFlag`.

*Read in its code. From the game's own Blueprints that use it.*

### StoreActivityIDtoGameData

Notes the PlayStation's current activity in the save.

```lua
smtvv.game_data.StoreActivityIDtoGameData()
```

**Called by** 3 functions of the game's Blueprints, in `BP_DebugSaveCreat`, `BP_DebugSaveOverwrite`, `BP_SaveLoadCtrl_2`.

*Read in its code. From the game's own Blueprints that use it.*

### UpdateTotalGameTime

Adds to the time played, up to 9,999 hours.

```lua
smtvv.game_data.UpdateTotalGameTime(DeltaTime: number)
```

| Takes | Type | |
| --- | --- | --- |
| `DeltaTime` | number | the seconds |

**Called by** 2 functions of the game's Blueprints, in `BP_DebugGameData_PlayTimeEdit`, `ProjectGameMode`.

*Read in its code. From the game's own Blueprints that use it.*

### UtsusemiSortSkillBufferSort

Sorts the collected skills of one element.

```lua
smtvv.game_data.UtsusemiSortSkillBufferSort(InSortKind: integer, InSortType: integer, InPriority: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InSortKind` | integer | by what |
| `InSortType` | integer | upwards or downwards |
| `InPriority` | integer | the element's number |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*
