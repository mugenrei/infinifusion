# The part that opens the windows

`/Script/Project.ProjectUIManager`, a kind of `Object`.

One object that makes and keeps every window that is not part of a menu: messages, notices, Macca, the moon. `Get` gives it. The work is done by the Blueprint `BP_UIManager_C`, so nearly all of these are its own; a mod opens windows with [`smtvv.ui_manager`](../ui_manager.md) and the libraries of the group [Menus](../README.md).

| Function | What it does |
| --- | --- |
| [`AddToScreenWidget`](#addtoscreenwidget) | The Blueprint puts the frame on the screen. |
| [`CancelMissionMapInfo`](#cancelmissionmapinfo) | The Blueprint takes a quest's notice away. |
| [`CheckNameEntryErrorDialogConfirmed_Internal`](#checknameentryerrordialogconfirmed_internal) | The Blueprint answers whether the player closed that. |
| [`CreateBtnHelpCtrl2`](#createbtnhelpctrl2) | The Blueprint makes the help for the buttons. |
| [`CreateCategoryWindowCtrl`](#createcategorywindowctrl) | The Blueprint makes the window that lists groups. |
| [`CreateCommonHelpWindowCtrl`](#createcommonhelpwindowctrl) | The Blueprint makes the line of help. |
| [`CreateCommonWindowCtrl`](#createcommonwindowctrl) | The Blueprint makes the window with a question and answers. |
| [`CreateDialogWindowCtrl`](#createdialogwindowctrl) | The Blueprint makes the window with a notice. |
| [`CreateInfoWindowCtrl`](#createinfowindowctrl) | The Blueprint makes the short notices, such as an item found. |
| [`CreateItemWindowCtrl`](#createitemwindowctrl) | The Blueprint makes the window that lists items. |
| [`CreateLocationWindowCtrl`](#createlocationwindowctrl) | The Blueprint makes the name of the place. |
| [`CreateMagatsuhiGaugeCtrl`](#createmagatsuhigaugectrl) | The Blueprint makes the Magatsuhi gauge. |
| [`CreateMakkaWindowCtrl2`](#createmakkawindowctrl2) | The Blueprint makes the Macca. |
| [`CreateMessageWidget`](#createmessagewidget) | The Blueprint makes the window people speak in. |
| [`CreateMiitsuWindowCtrl`](#createmiitsuwindowctrl) | The Blueprint makes the Glory. |
| [`CreateMoonAgeCtrl`](#createmoonagectrl) | The Blueprint makes the moon's phase. |
| [`CreateMsgCtrl`](#createmsgctrl) | The Blueprint makes the part that runs conversations. |
| [`CreateRichTextInsertWidgetPool`](#createrichtextinsertwidgetpool) | The Blueprint makes the store of little pictures for texts. |
| [`CreateScreenFadeObj`](#createscreenfadeobj) | The Blueprint makes the part that turns the screen dark. |
| [`CreateScreenFadeWidget`](#createscreenfadewidget) | The Blueprint makes the picture that turns the screen dark. |
| [`CreateScreenTransitionCtrl`](#createscreentransitionctrl) | The Blueprint makes the change from one picture to another. |
| [`CreateSkillSearchSortWindowCtrl2`](#createskillsearchsortwindowctrl2) | The Blueprint makes the window for sorting and searching by skill. |
| [`CreateSortWindowCtrl2`](#createsortwindowctrl2) | The Blueprint makes the window for sorting. |
| [`CreateSystemMess`](#createsystemmess) | The Blueprint makes the messages of the system. |
| [`CreateWidget`](#createwidget) | The Blueprint makes the frame everything is drawn into. |
| [`DestroyBtnHelpCtrl2`](#destroybtnhelpctrl2) | The Blueprint takes the help for the buttons away. |
| [`DestroyCategoryWindowCtrl`](#destroycategorywindowctrl) | The Blueprint takes the window that lists groups away. |
| [`DestroyCommonHelpWindowCtrl`](#destroycommonhelpwindowctrl) | The Blueprint takes the line of help away. |
| [`DestroyCommonWindowCtrl`](#destroycommonwindowctrl) | The Blueprint takes the window with a question and answers away. |
| [`DestroyDialogWindowCtrl`](#destroydialogwindowctrl) | The Blueprint takes the window with a notice away. |
| [`DestroyInfoWindowCtrl`](#destroyinfowindowctrl) | The Blueprint takes the short notices, such as an item found away. |
| [`DestroyItemWindowCtrl`](#destroyitemwindowctrl) | The Blueprint takes the window that lists items away. |
| [`DestroyLocationWindowCtrl`](#destroylocationwindowctrl) | The Blueprint takes the name of the place away. |
| [`DestroyMagatsuhiGaugeCtrl`](#destroymagatsuhigaugectrl) | The Blueprint takes the Magatsuhi gauge away. |
| [`DestroyMakkaWindowCtrl2`](#destroymakkawindowctrl2) | The Blueprint takes the Macca away. |
| [`DestroyMessageWidget`](#destroymessagewidget) | The Blueprint takes the window people speak in away. |
| [`DestroyMiitsuWindowCtrl`](#destroymiitsuwindowctrl) | The Blueprint takes the Glory away. |
| [`DestroyMoonAgeCtrl`](#destroymoonagectrl) | The Blueprint takes the moon's phase away. |
| [`DestroyMsgCtrl`](#destroymsgctrl) | The Blueprint takes the part that runs conversations away. |
| [`DestroyRichTextInsertWidgetPool`](#destroyrichtextinsertwidgetpool) | The Blueprint takes the store of little pictures for texts away. |
| [`DestroyScreenFadeObj`](#destroyscreenfadeobj) | The Blueprint takes the part that turns the screen dark away. |
| [`DestroyScreenFadeWidget`](#destroyscreenfadewidget) | The Blueprint takes the picture that turns the screen dark away. |
| [`DestroyScreenTransitionCtrl`](#destroyscreentransitionctrl) | The Blueprint takes the change from one picture to another away. |
| [`DestroySkillSearchSortWindowCtrl2`](#destroyskillsearchsortwindowctrl2) | The Blueprint takes the window for sorting and searching by skill away. |
| [`DestroySortWindowCtrl2`](#destroysortwindowctrl2) | The Blueprint takes the window for sorting away. |
| [`DestroySystemMess`](#destroysystemmess) | The Blueprint takes the messages of the system away. |
| [`DestroyWidget`](#destroywidget) | The Blueprint takes the frame everything is drawn into away. |
| [`Get`](#get) | Gives the part. |
| [`GetMessageWidget`](#getmessagewidget) | Gives the window people speak in. |
| [`GetRichTextInsertWidgetPool`](#getrichtextinsertwidgetpool) | Gives the store of little pictures for texts. |
| [`GetScreenFadeObj`](#getscreenfadeobj) | Gives the part that turns the screen dark. |
| [`GetScreenFadeWidget`](#getscreenfadewidget) | Gives the picture that turns the screen dark. |
| [`GetSystemMess`](#getsystemmess) | Gives the messages of the system. |
| [`Initialize`](#initialize) | Starts it with the game. |
| [`OpenMapInfo`](#openmapinfo) | The Blueprint shows a notice on the map. |
| [`ShowNameEntryErrorDialog_Internal`](#shownameentryerrordialog_internal) | The Blueprint says that a name cannot be used. |

### AddToScreenWidget

The Blueprint puts the frame on the screen.

```lua
AddToScreenWidget()
```

**Called by** 1 function of the game's Blueprints, in `ProjectGameMode`.

*Only from its name and types: a guess.*

### CancelMissionMapInfo

The Blueprint takes a quest's notice away.

```lua
CancelMissionMapInfo(MissionId: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `MissionId` | integer | the quest |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### CheckNameEntryErrorDialogConfirmed_Internal

The Blueprint answers whether the player closed that.

```lua
CheckNameEntryErrorDialogConfirmed_Internal() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### CreateBtnHelpCtrl2

The Blueprint makes the help for the buttons.

```lua
CreateBtnHelpCtrl2()
```

**Called by** 1 function of the game's Blueprints, in `BP_UIManager`.

*Only from its name and types: a guess.*

### CreateCategoryWindowCtrl

The Blueprint makes the window that lists groups.

```lua
CreateCategoryWindowCtrl()
```

**Called by** 1 function of the game's Blueprints, in `BP_UIManager`.

*Only from its name and types: a guess.*

### CreateCommonHelpWindowCtrl

The Blueprint makes the line of help.

```lua
CreateCommonHelpWindowCtrl()
```

**Called by** 1 function of the game's Blueprints, in `BP_UIManager`.

*Only from its name and types: a guess.*

### CreateCommonWindowCtrl

The Blueprint makes the window with a question and answers.

```lua
CreateCommonWindowCtrl()
```

**Called by** 1 function of the game's Blueprints, in `BP_UIManager`.

*Only from its name and types: a guess.*

### CreateDialogWindowCtrl

The Blueprint makes the window with a notice.

```lua
CreateDialogWindowCtrl()
```

**Called by** 1 function of the game's Blueprints, in `BP_UIManager`.

*Only from its name and types: a guess.*

### CreateInfoWindowCtrl

The Blueprint makes the short notices, such as an item found.

```lua
CreateInfoWindowCtrl()
```

**Called by** 1 function of the game's Blueprints, in `BP_UIManager`.

*Only from its name and types: a guess.*

### CreateItemWindowCtrl

The Blueprint makes the window that lists items.

```lua
CreateItemWindowCtrl()
```

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### CreateLocationWindowCtrl

The Blueprint makes the name of the place.

```lua
CreateLocationWindowCtrl()
```

**Called by** 1 function of the game's Blueprints, in `BP_UIManager`.

*Only from its name and types: a guess.*

### CreateMagatsuhiGaugeCtrl

The Blueprint makes the Magatsuhi gauge.

```lua
CreateMagatsuhiGaugeCtrl()
```

**Called by** 1 function of the game's Blueprints, in `BP_UIManager`.

*Only from its name and types: a guess.*

### CreateMakkaWindowCtrl2

The Blueprint makes the Macca.

```lua
CreateMakkaWindowCtrl2()
```

**Called by** 1 function of the game's Blueprints, in `BP_UIManager`.

*Only from its name and types: a guess.*

### CreateMessageWidget

The Blueprint makes the window people speak in.

```lua
CreateMessageWidget()
```

**Called by** 1 function of the game's Blueprints, in `BP_UIManager`.

*Only from its name and types: a guess.*

### CreateMiitsuWindowCtrl

The Blueprint makes the Glory.

```lua
CreateMiitsuWindowCtrl()
```

**Called by** 1 function of the game's Blueprints, in `BP_UIManager`.

*Only from its name and types: a guess.*

### CreateMoonAgeCtrl

The Blueprint makes the moon's phase.

```lua
CreateMoonAgeCtrl()
```

**Called by** 1 function of the game's Blueprints, in `BP_UIManager`.

*Only from its name and types: a guess.*

### CreateMsgCtrl

The Blueprint makes the part that runs conversations.

```lua
CreateMsgCtrl()
```

**Called by** 1 function of the game's Blueprints, in `BP_UIManager`.

*Only from its name and types: a guess.*

### CreateRichTextInsertWidgetPool

The Blueprint makes the store of little pictures for texts.

```lua
CreateRichTextInsertWidgetPool()
```

**Called by** 1 function of the game's Blueprints, in `BP_UIManager`.

*Only from its name and types: a guess.*

### CreateScreenFadeObj

The Blueprint makes the part that turns the screen dark.

```lua
CreateScreenFadeObj()
```

**Called by** 1 function of the game's Blueprints, in `BP_UIManager`.

*Only from its name and types: a guess.*

### CreateScreenFadeWidget

The Blueprint makes the picture that turns the screen dark.

```lua
CreateScreenFadeWidget()
```

**Called by** 1 function of the game's Blueprints, in `BP_UIManager`.

*Only from its name and types: a guess.*

### CreateScreenTransitionCtrl

The Blueprint makes the change from one picture to another.

```lua
CreateScreenTransitionCtrl()
```

**Called by** 1 function of the game's Blueprints, in `BP_UIManager`.

*Only from its name and types: a guess.*

### CreateSkillSearchSortWindowCtrl2

The Blueprint makes the window for sorting and searching by skill.

```lua
CreateSkillSearchSortWindowCtrl2()
```

**Called by** 1 function of the game's Blueprints, in `BP_UIManager`.

*Only from its name and types: a guess.*

### CreateSortWindowCtrl2

The Blueprint makes the window for sorting.

```lua
CreateSortWindowCtrl2()
```

**Called by** 1 function of the game's Blueprints, in `BP_UIManager`.

*Only from its name and types: a guess.*

### CreateSystemMess

The Blueprint makes the messages of the system.

```lua
CreateSystemMess()
```

**Called by** 1 function of the game's Blueprints, in `BP_UIManager`.

*Only from its name and types: a guess.*

### CreateWidget

The Blueprint makes the frame everything is drawn into.

```lua
CreateWidget()
```

**Called by** 1 function of the game's Blueprints, in `ProjectGameMode`.

*Only from its name and types: a guess.*

### DestroyBtnHelpCtrl2

The Blueprint takes the help for the buttons away.

```lua
DestroyBtnHelpCtrl2()
```

**Called by** 1 function of the game's Blueprints, in `BP_UIManager`.

*Only from its name and types: a guess.*

### DestroyCategoryWindowCtrl

The Blueprint takes the window that lists groups away.

```lua
DestroyCategoryWindowCtrl()
```

**Called by** 1 function of the game's Blueprints, in `BP_UIManager`.

*Only from its name and types: a guess.*

### DestroyCommonHelpWindowCtrl

The Blueprint takes the line of help away.

```lua
DestroyCommonHelpWindowCtrl()
```

**Called by** 1 function of the game's Blueprints, in `BP_UIManager`.

*Only from its name and types: a guess.*

### DestroyCommonWindowCtrl

The Blueprint takes the window with a question and answers away.

```lua
DestroyCommonWindowCtrl()
```

**Called by** 1 function of the game's Blueprints, in `BP_UIManager`.

*Only from its name and types: a guess.*

### DestroyDialogWindowCtrl

The Blueprint takes the window with a notice away.

```lua
DestroyDialogWindowCtrl()
```

**Called by** 1 function of the game's Blueprints, in `BP_UIManager`.

*Only from its name and types: a guess.*

### DestroyInfoWindowCtrl

The Blueprint takes the short notices, such as an item found away.

```lua
DestroyInfoWindowCtrl()
```

**Called by** 1 function of the game's Blueprints, in `BP_UIManager`.

*Only from its name and types: a guess.*

### DestroyItemWindowCtrl

The Blueprint takes the window that lists items away.

```lua
DestroyItemWindowCtrl()
```

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### DestroyLocationWindowCtrl

The Blueprint takes the name of the place away.

```lua
DestroyLocationWindowCtrl()
```

**Called by** 1 function of the game's Blueprints, in `BP_UIManager`.

*Only from its name and types: a guess.*

### DestroyMagatsuhiGaugeCtrl

The Blueprint takes the Magatsuhi gauge away.

```lua
DestroyMagatsuhiGaugeCtrl()
```

**Called by** 1 function of the game's Blueprints, in `BP_UIManager`.

*Only from its name and types: a guess.*

### DestroyMakkaWindowCtrl2

The Blueprint takes the Macca away.

```lua
DestroyMakkaWindowCtrl2()
```

**Called by** 1 function of the game's Blueprints, in `BP_UIManager`.

*Only from its name and types: a guess.*

### DestroyMessageWidget

The Blueprint takes the window people speak in away.

```lua
DestroyMessageWidget()
```

**Called by** 1 function of the game's Blueprints, in `BP_UIManager`.

*Only from its name and types: a guess.*

### DestroyMiitsuWindowCtrl

The Blueprint takes the Glory away.

```lua
DestroyMiitsuWindowCtrl()
```

**Called by** 1 function of the game's Blueprints, in `BP_UIManager`.

*Only from its name and types: a guess.*

### DestroyMoonAgeCtrl

The Blueprint takes the moon's phase away.

```lua
DestroyMoonAgeCtrl()
```

**Called by** 1 function of the game's Blueprints, in `BP_UIManager`.

*Only from its name and types: a guess.*

### DestroyMsgCtrl

The Blueprint takes the part that runs conversations away.

```lua
DestroyMsgCtrl()
```

**Called by** 1 function of the game's Blueprints, in `BP_UIManager`.

*Only from its name and types: a guess.*

### DestroyRichTextInsertWidgetPool

The Blueprint takes the store of little pictures for texts away.

```lua
DestroyRichTextInsertWidgetPool()
```

**Called by** 1 function of the game's Blueprints, in `BP_UIManager`.

*Only from its name and types: a guess.*

### DestroyScreenFadeObj

The Blueprint takes the part that turns the screen dark away.

```lua
DestroyScreenFadeObj()
```

**Called by** 1 function of the game's Blueprints, in `BP_UIManager`.

*Only from its name and types: a guess.*

### DestroyScreenFadeWidget

The Blueprint takes the picture that turns the screen dark away.

```lua
DestroyScreenFadeWidget()
```

**Called by** 1 function of the game's Blueprints, in `BP_UIManager`.

*Only from its name and types: a guess.*

### DestroyScreenTransitionCtrl

The Blueprint takes the change from one picture to another away.

```lua
DestroyScreenTransitionCtrl()
```

**Called by** 1 function of the game's Blueprints, in `BP_UIManager`.

*Only from its name and types: a guess.*

### DestroySkillSearchSortWindowCtrl2

The Blueprint takes the window for sorting and searching by skill away.

```lua
DestroySkillSearchSortWindowCtrl2()
```

**Called by** 1 function of the game's Blueprints, in `BP_UIManager`.

*Only from its name and types: a guess.*

### DestroySortWindowCtrl2

The Blueprint takes the window for sorting away.

```lua
DestroySortWindowCtrl2()
```

**Called by** 1 function of the game's Blueprints, in `BP_UIManager`.

*Only from its name and types: a guess.*

### DestroySystemMess

The Blueprint takes the messages of the system away.

```lua
DestroySystemMess()
```

**Called by** 1 function of the game's Blueprints, in `BP_UIManager`.

*Only from its name and types: a guess.*

### DestroyWidget

The Blueprint takes the frame everything is drawn into away.

```lua
DestroyWidget()
```

**Called by** 1 function of the game's Blueprints, in `ProjectGameMode`.

*Only from its name and types: a guess.*

### Get

Gives the part.

```lua
Get() -> ProjectUIManager
```

**Gives** ProjectUIManager

**Called by** 522 functions of the game's Blueprints, among them `BattleCommand`, `BattleMain`, `BattleUIManager`, `BP_TalkCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetMessageWidget

Gives the window people speak in.

```lua
GetMessageWidget() -> UserWidget
```

**Gives** UserWidget

**Called by** 1 function of the game's Blueprints, in `BPL_Message`.

*Only from its name and types: a guess.*

### GetRichTextInsertWidgetPool

Gives the store of little pictures for texts.

```lua
GetRichTextInsertWidgetPool() -> Actor
```

**Gives** Actor

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### GetScreenFadeObj

Gives the part that turns the screen dark.

```lua
GetScreenFadeObj() -> UIFadeBase
```

**Gives** UIFadeBase

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### GetScreenFadeWidget

Gives the picture that turns the screen dark.

```lua
GetScreenFadeWidget() -> UserWidget
```

**Gives** UserWidget

**Called by** 1 function of the game's Blueprints, in `ProjectGameInstance`.

*Only from its name and types: a guess.*

### GetSystemMess

Gives the messages of the system.

```lua
GetSystemMess() -> SystemMess
```

**Gives** SystemMess

**Called by** 4 functions of the game's Blueprints, in `BP_CopyrightCtrl`, `WB_CategoryWindow`, `WB_TutorialWindow2`.

*Only from its name and types: a guess.*

### Initialize

Starts it with the game.

```lua
Initialize(GameInstance: ProjectGameInstanceBase)
```

| Takes | Type | |
| --- | --- | --- |
| `GameInstance` | ProjectGameInstanceBase | the [game's own object](ProjectGameInstanceBase.md) |

**Called by** 1 function of the game's Blueprints, in `BP_UIManager`.

*From the game's own Blueprints that use it.*

### OpenMapInfo

The Blueprint shows a notice on the map.

```lua
OpenMapInfo(Label: name, tagParams: list of integer, OpenSE_Type: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `Label` | name | the name of its text |
| `tagParams` | list of integer | the numbers in the text |
| `OpenSE_Type` | integer | which sound it makes |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### ShowNameEntryErrorDialog_Internal

The Blueprint says that a name cannot be used.

```lua
ShowNameEntryErrorDialog_Internal(ErrorType: integer, ProgramTagValue: string)
```

| Takes | Type | |
| --- | --- | --- |
| `ErrorType` | integer | why |
| `ProgramTagValue` | string | the part that is wrong |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `MessageWidget` | UserWidget | the window for talks: the widget and its actor | `BP_UIManager` |
| `ScreennFadeWidget` | UserWidget | what makes the screen dark | `BP_UIManager` |
| `BtnHelpCtrl2` | Actor | the help with the buttons | `BP_UIManager` |
| `ScreennFadeObj` | UIFadeBase | what makes the screen dark | `BP_UIManager` |
| `SystemMess` | SystemMess | the short texts of the system, such as that it saves | `BP_UIManager` |
| `MsgCtrl` | Actor | the window for talks: the widget and its actor | `BP_EventPause`, `BP_MovieCtrl`, `BP_UIManager` |
| `CommonWindowCtrl` | Actor | the windows: for a choice, for a help, for a question, for news, for items, for kinds of things, for the place's name, and for Glory | `BP_UIManager` |
| `CommonHelpWindowCtrl` | Actor | the windows: for a choice, for a help, for a question, for news, for items, for kinds of things, for the place's name, and for Glory | `BP_UIManager` |
| `DialogWindowCtrl` | Actor | the windows: for a choice, for a help, for a question, for news, for items, for kinds of things, for the place's name, and for Glory | `BP_EventPause`, `BP_MovieCtrl`, `BP_UIManager` |
| `InfoWindowCtrl` | Actor | the windows: for a choice, for a help, for a question, for news, for items, for kinds of things, for the place's name, and for Glory | `BP_UIManager` |
| `ItemWindowCtrl` | Actor | the windows: for a choice, for a help, for a question, for news, for items, for kinds of things, for the place's name, and for Glory | `BP_UIManager` |
| `MapCharaPanelCtrl` | Actor | the panels of the party on the map | `BP_UIManager` |
| `TutorialWindowCtrl2` | Actor | the tutorials | `BP_UIManager` |
| `DLCAnnouncer` | Actor | the news about extras | `BP_UIManager` |
| `CommonUI_EventCtrl` | Actor | what menus do in events | `BP_UIManager` |
| `MakkaWindowCtrl2` | Actor | the Macca | `BP_UIManager` |
| `MoonAgeCtrl` | Actor | the moon | `BP_UIManager` |
| `SortWindowCtrl2` | Actor | the windows for the order of a list and for a search by skills | `BP_UIManager` |
| `SkillSearchSortWindowCtrl` | Actor | the windows for the order of a list and for a search by skills | `BP_UIManager` |
| `RichTextInsertWidgetPool` | Actor | the pictures inside texts | `BP_UIManager` |
| `CategoryWindowCtrl` | Actor | the windows: for a choice, for a help, for a question, for news, for items, for kinds of things, for the place's name, and for Glory | `BP_UIManager` |
| `ScreenTransitionCtrl` | Actor | the change from one screen to another | `BP_UIManager` |
| `LocationWindowCtrl` | Actor | the windows: for a choice, for a help, for a question, for news, for items, for kinds of things, for the place's name, and for Glory | `BP_UIManager` |
| `MiitsuWindowCtrl` | Actor | the windows: for a choice, for a help, for a question, for news, for items, for kinds of things, for the place's name, and for Glory | `BP_UIManager` |
| `MagatsuhiGaugeCtrl` | Actor | the Magatsuhi gauge | `BP_UIManager` |
