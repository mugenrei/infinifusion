# The makers' menu

`smtvv.debug_menu_admin`, the game's `BPL_DebugMenuAdmin`.

The makers had a menu with hundreds of tests and switches. It is gone from the retail game: nothing is added to it, and every question gives an empty line. The game's Blueprints still ask for its switches in hundreds of places, always by `GetDebugMenuItemFromPathName_Name`, so a hook on that function sees them, but the switches' own code is mostly gone too.

| Function | What it does |
| --- | --- |
| [`AddDebugMenuItem`](#adddebugmenuitem) | Adds a line of any kind. It adds nothing in the retail game. |
| [`AddDebugMenuItemFromId`](#adddebugmenuitemfromid) | Adds a line of any kind under another. It adds nothing in the retail game. |
| [`AddDebugMenuItemTypeCheckBox`](#adddebugmenuitemtypecheckbox) | Adds a line that is on or off. It adds nothing in the retail game. |
| [`AddDebugMenuItemTypeCheckBoxFromId`](#adddebugmenuitemtypecheckboxfromid) | Adds a line that is on or off under another. It adds nothing in the retail game. |
| [`AddDebugMenuItemTypeFuncObj`](#adddebugmenuitemtypefuncobj) | Adds a line that runs a test. It adds nothing in the retail game. |
| [`AddDebugMenuItemTypeFuncObjFromId`](#adddebugmenuitemtypefuncobjfromid) | Adds a line that runs a test under another. It adds nothing in the retail game. |
| [`AddDebugMenuItemTypeJumpPage`](#adddebugmenuitemtypejumppage) | Adds a line that opens a page. It adds nothing in the retail game. |
| [`AddDebugMenuItemTypeJumpPageFromId`](#adddebugmenuitemtypejumppagefromid) | Adds a line that opens a page under another. It adds nothing in the retail game. |
| [`AddDebugMenuItemTypeNameChange`](#adddebugmenuitemtypenamechange) | Adds a line with a number shown as a name. It adds nothing in the retail game. |
| [`AddDebugMenuItemTypeNameChangeFromId`](#adddebugmenuitemtypenamechangefromid) | Adds a line with a number shown as a name under another. It adds nothing in the retail game. |
| [`AddDebugMenuItemTypeNameChangeNoLimit`](#adddebugmenuitemtypenamechangenolimit) | Adds a line with a number shown as a name, without limits. It adds nothing in the retail game. |
| [`AddDebugMenuItemTypeParam`](#adddebugmenuitemtypeparam) | Adds a line with a number. It adds nothing in the retail game. |
| [`AddDebugMenuItemTypeParamFromId`](#adddebugmenuitemtypeparamfromid) | Adds a line with a number under another. It adds nothing in the retail game. |
| [`AddDebugMenuItemTypeParamNoLimit`](#adddebugmenuitemtypeparamnolimit) | Adds a line with a number without limits. It adds nothing in the retail game. |
| [`AddDebugMenuItemTypePullDown`](#adddebugmenuitemtypepulldown) | Adds a line with a choice. It adds nothing in the retail game. |
| [`AddDebugMenuItemTypePullDownFromId`](#adddebugmenuitemtypepulldownfromid) | Adds a line with a choice under another. It adds nothing in the retail game. |
| [`AddDebugMenuItemTypeText`](#adddebugmenuitemtypetext) | Adds a line with a text. It adds nothing in the retail game. |
| [`AddDebugMenuItemTypeTextFromId`](#adddebugmenuitemtypetextfromid) | Adds a line with a text under another. It adds nothing in the retail game. |
| [`CallViewLogAllItem`](#callviewlogallitem) | A help for the makers; it does nothing in the retail game. |
| [`CheckAddMenu`](#checkaddmenu) | Asks a test whether its line is shown now. |
| [`CheckDebugMenuFlag`](#checkdebugmenuflag) | Always gives false in the retail game. |
| [`DebugFuncObj_IsDebugMenuKeyLock`](#debugfuncobj_isdebugmenukeylock) | Asks a test whether it takes the menu's keys. |
| [`DebugFuncObj_IsFuncAlways`](#debugfuncobj_isfuncalways) | Asks a test whether it runs every frame. |
| [`DebugFuncObj_IsUpdateAlways`](#debugfuncobj_isupdatealways) | Asks a test whether it keeps its line up to date. |
| [`DebugNameChangeObj_Destroy`](#debugnamechangeobj_destroy) | Ends what turns a line's number into a name. |
| [`DebugNameChangeObj_GetDispName`](#debugnamechangeobj_getdispname) | Gives the name for a line's number. |
| [`DebugNameChangeObj_Init`](#debugnamechangeobj_init) | Starts what turns a line's number into a name. |
| [`DeleteBtlEndDeleteItemData`](#deletebtlenddeleteitemdata) | A help for the makers; it does nothing in the retail game. |
| [`DeleteDebugMenuItem`](#deletedebugmenuitem) | A help for the makers; it does nothing in the retail game. |
| [`DeleteDebugMenuItemFromName`](#deletedebugmenuitemfromname) | A help for the makers; it does nothing in the retail game. |
| [`DeleteDebugMenuItemFromPathName`](#deletedebugmenuitemfrompathname) | A help for the makers; it does nothing in the retail game. |
| [`DeleteDebugMenuPage`](#deletedebugmenupage) | A help for the makers; it does nothing in the retail game. |
| [`DeleteDebugMenuPageFromName`](#deletedebugmenupagefromname) | A help for the makers; it does nothing in the retail game. |
| [`DeleteDebugMenuPageFromPathName`](#deletedebugmenupagefrompathname) | A help for the makers; it does nothing in the retail game. |
| [`DestroyFuncObj`](#destroyfuncobj) | Ends a test. |
| [`ExecFunc`](#execfunc) | Runs a test of the makers by its class. |
| [`ExecFuncAlways`](#execfuncalways) | Runs the part of a test that runs every frame. |
| [`GetDebugMenuItem`](#getdebugmenuitem) | Gives a line by its number. Always an empty one in the retail game. |
| [`GetDebugMenuItemFromIndex`](#getdebugmenuitemfromindex) | Gives a line of a page. Always an empty one in the retail game. |
| [`GetDebugMenuItemFromName`](#getdebugmenuitemfromname) | Gives a line of the makers' menu by its name. Always an empty one in the retail game. |
| [`GetDebugMenuItemFromPathName`](#getdebugmenuitemfrompathname) | Gives a line of the makers' menu by its path. Always an empty one in the retail game. |
| [`GetDebugMenuItemFromPathName_Name`](#getdebugmenuitemfrompathname_name) | Gives a line of the makers' menu by its path, such as "MapDebug/TopCamera/EnableDebug". Always an empty one, with the number -1, in the retail game. |
| [`GetDebugMenuItemNum`](#getdebugmenuitemnum) | Always gives 0 in the retail game. |
| [`GetDebugMenuPage`](#getdebugmenupage) | Gives a page by its number. Always an empty one in the retail game. |
| [`GetDebugMenuPageFromItemId`](#getdebugmenupagefromitemid) | Gives the page a line opens. Always an empty one in the retail game. |
| [`GetDebugMenuPageFromName`](#getdebugmenupagefromname) | Gives a page by its name. Always an empty one in the retail game. |
| [`GetDebugMenuPageNum`](#getdebugmenupagenum) | Always gives 0 in the retail game. |
| [`GetDebugMenuPageWidth`](#getdebugmenupagewidth) | Always gives false in the retail game. |
| [`GetMenuEndDeleteItem`](#getmenuenddeleteitem) | Lists the lines that go when the menu closes. Always empty in the retail game. |
| [`GetSPData`](#getspdata) | Gives a line's value, or the one that is given. Always the one that is given in the retail game. |
| [`GetSPDataTypeCheckBox`](#getspdatatypecheckbox) | Tells whether a line is on, or gives what is given. Always what is given in the retail game. |
| [`GetSPDataTypeParam`](#getspdatatypeparam) | Gives a line's number, or the one that is given. Always the one that is given in the retail game. |
| [`GetSPDataTypePullDown`](#getspdatatypepulldown) | Gives a line's choice, or the one that is given. Always the one that is given in the retail game. |
| [`GetSPDataTypeText`](#getspdatatypetext) | Gives a line's text, or the one that is given. Always the one that is given in the retail game. |
| [`IsCreateDebugMenuData`](#iscreatedebugmenudata) | Tells whether the makers' menu exists. Always false in the retail game. |
| [`IsDebugMenuActiveItemPage`](#isdebugmenuactiveitempage) | Always gives false in the retail game. |
| [`IsDebugMenuItemExistFromPathName`](#isdebugmenuitemexistfrompathname) | Always gives false in the retail game. |
| [`IsDebugMenuItemExistFromPathName_Name`](#isdebugmenuitemexistfrompathname_name) | Always gives false in the retail game. |
| [`IsOpenDebugMenu`](#isopendebugmenu) | Tells whether the makers' menu is open. Always false in the retail game. |
| [`ResetDebugMenuData`](#resetdebugmenudata) | A help for the makers; it does nothing in the retail game. |
| [`SetCheckBoxParam`](#setcheckboxparam) | A help for the makers; it does nothing in the retail game. |
| [`SetCheckBoxParamFromName`](#setcheckboxparamfromname) | A help for the makers; it does nothing in the retail game. |
| [`SetCheckBoxParamFromPathName`](#setcheckboxparamfrompathname) | A help for the makers; it does nothing in the retail game. |
| [`SetDebugMenuActiveItemPageName`](#setdebugmenuactiveitempagename) | Sets the page that is open. It changes nothing in the retail game. |
| [`SetDebugMenuFlag`](#setdebugmenuflag) | A help for the makers; it does nothing in the retail game. |
| [`SetDebugMenuItemLock`](#setdebugmenuitemlock) | A help for the makers; it does nothing in the retail game. |
| [`SetDebugMenuItemLockItemId`](#setdebugmenuitemlockitemid) | A help for the makers; it does nothing in the retail game. |
| [`SetDebugMenuOnOff`](#setdebugmenuonoff) | A help for the makers; it does nothing in the retail game. |
| [`SetDebugMenuPageWidth`](#setdebugmenupagewidth) | A help for the makers; it does nothing in the retail game. |
| [`SetDebugMenuPageWidthFromLen`](#setdebugmenupagewidthfromlen) | A help for the makers; it does nothing in the retail game. |
| [`SetDispName`](#setdispname) | A help for the makers; it does nothing in the retail game. |
| [`SetDispNameFromName`](#setdispnamefromname) | A help for the makers; it does nothing in the retail game. |
| [`SetDispNameFromPathName`](#setdispnamefrompathname) | A help for the makers; it does nothing in the retail game. |
| [`SetFuncClass`](#setfuncclass) | Sets the test a line runs. It changes nothing in the retail game. |
| [`SetFuncClassFromName`](#setfuncclassfromname) | A help for the makers; it does nothing in the retail game. |
| [`SetIsAddItemEndBtlDelete`](#setisadditemendbtldelete) | A help for the makers; it does nothing in the retail game. |
| [`SetIsAddItemEndDelete`](#setisadditemenddelete) | A help for the makers; it does nothing in the retail game. |
| [`SetParamData`](#setparamdata) | A help for the makers; it does nothing in the retail game. |
| [`SetParamDataFromName`](#setparamdatafromname) | Sets a line's number. It changes nothing in the retail game. |
| [`SetParamDataFromPathName`](#setparamdatafrompathname) | Sets a line's number. It changes nothing in the retail game. |
| [`SetParamDataNoLimit`](#setparamdatanolimit) | A help for the makers; it does nothing in the retail game. |
| [`SetPullDownData`](#setpulldowndata) | Sets a line's choices. It changes nothing in the retail game. |
| [`SetPullDownDataFromName`](#setpulldowndatafromname) | Sets a line's choices. It changes nothing in the retail game. |
| [`SetPullDownDataFromPathName`](#setpulldowndatafrompathname) | Sets a line's choices. It changes nothing in the retail game. |
| [`SetTextData`](#settextdata) | A help for the makers; it does nothing in the retail game. |
| [`SetTextFromName`](#settextfromname) | A help for the makers; it does nothing in the retail game. |
| [`SetTextFromPathName`](#settextfrompathname) | A help for the makers; it does nothing in the retail game. |
| [`SpawnFuncActor`](#spawnfuncactor) | Makes an object for a test. |
| [`TestTestTest`](#testtesttest) | A test of the makers. |
| [`UpdateAlwaysFunc`](#updatealwaysfunc) | Runs the part of a test that keeps its line up to date. |
| [`UpLoadItemData`](#uploaditemdata) | Changes a line. It changes nothing in the retail game. |

### AddDebugMenuItem

Adds a line of any kind. It adds nothing in the retail game.

```lua
smtvv.debug_menu_admin.AddDebugMenuItem(Path: name, typeE: E_D_MENU_TYPE, Data: DebugMenuItemDataParam) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `Path` | name |  |
| `typeE` | [E_D_MENU_TYPE](enums.md#e_d_menu_type) |  |
| `Data` | [DebugMenuItemDataParam](structs.md#debugmenuitemdataparam) | the table that is asked or changed |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### AddDebugMenuItemFromId

Adds a line of any kind under another. It adds nothing in the retail game.

```lua
smtvv.debug_menu_admin.AddDebugMenuItemFromId(ParentID: integer, Name: name, Type: E_D_MENU_TYPE, Data: DebugMenuItemDataParam) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `ParentID` | integer |  |
| `Name` | name |  |
| `Type` | [E_D_MENU_TYPE](enums.md#e_d_menu_type) |  |
| `Data` | [DebugMenuItemDataParam](structs.md#debugmenuitemdataparam) | the table that is asked or changed |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### AddDebugMenuItemTypeCheckBox

Adds a line that is on or off. It adds nothing in the retail game.

```lua
smtvv.debug_menu_admin.AddDebugMenuItemTypeCheckBox(Path: name, dispName: string, isCheck: boolean, objFunc: class of DebugFuncBaseObj) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `Path` | name |  |
| `dispName` | string |  |
| `isCheck` | boolean |  |
| `objFunc` | class of DebugFuncBaseObj |  |

**Gives** integer

**Called by** 49 functions of the game's Blueprints, among them `BPL_BattleDebug`, `BPL_BtlDebugAITempView`, `BPL_BattleDesignDebug`, `BPL_CampDebugMenu`.

*Read in its code. From the game's own Blueprints that use it.*

### AddDebugMenuItemTypeCheckBoxFromId

Adds a line that is on or off under another. It adds nothing in the retail game.

```lua
smtvv.debug_menu_admin.AddDebugMenuItemTypeCheckBoxFromId(ParentID: integer, Name: name, dispName: string, isCheck: boolean, objFunc: class of DebugFuncBaseObj) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `ParentID` | integer |  |
| `Name` | name |  |
| `dispName` | string |  |
| `isCheck` | boolean |  |
| `objFunc` | class of DebugFuncBaseObj |  |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### AddDebugMenuItemTypeFuncObj

Adds a line that runs a test. It adds nothing in the retail game.

```lua
smtvv.debug_menu_admin.AddDebugMenuItemTypeFuncObj(Path: name, dispName: string, objFunc: class of DebugFuncBaseObj) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `Path` | name |  |
| `dispName` | string |  |
| `objFunc` | class of DebugFuncBaseObj |  |

**Gives** integer

**Called by** 48 functions of the game's Blueprints, among them `BP_DebugMenuUI`, `BPL_BattleDebug`, `BPL_BattleDesignDebug`, `BPL_CampDebugMenu`.

*Read in its code. From the game's own Blueprints that use it.*

### AddDebugMenuItemTypeFuncObjFromId

Adds a line that runs a test under another. It adds nothing in the retail game.

```lua
smtvv.debug_menu_admin.AddDebugMenuItemTypeFuncObjFromId(ParentID: integer, Name: name, dispName: string, objFunc: class of DebugFuncBaseObj) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `ParentID` | integer |  |
| `Name` | name |  |
| `dispName` | string |  |
| `objFunc` | class of DebugFuncBaseObj |  |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### AddDebugMenuItemTypeJumpPage

Adds a line that opens a page. It adds nothing in the retail game.

```lua
smtvv.debug_menu_admin.AddDebugMenuItemTypeJumpPage(Path: name, dispName: string) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `Path` | name |  |
| `dispName` | string |  |

**Gives** integer

**Called by** 72 functions of the game's Blueprints, among them `BPL_BattleDebug`, `BPL_BtlDebugAITempView`, `BPL_BattleDesignDebug`, `BPL_CampDebugMenu`.

*Read in its code. From the game's own Blueprints that use it.*

### AddDebugMenuItemTypeJumpPageFromId

Adds a line that opens a page under another. It adds nothing in the retail game.

```lua
smtvv.debug_menu_admin.AddDebugMenuItemTypeJumpPageFromId(ParentID: integer, Name: name, dispName: string) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `ParentID` | integer |  |
| `Name` | name |  |
| `dispName` | string |  |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### AddDebugMenuItemTypeNameChange

Adds a line with a number shown as a name. It adds nothing in the retail game.

```lua
smtvv.debug_menu_admin.AddDebugMenuItemTypeNameChange(Path: name, dispName: string, nameChangeType: E_D_MENU_NAME_CHANGE_TYPE, nameChangeObj: DebugMenuNameChangeObj, Param: integer, Min: integer, Max: integer, limitLock: boolean, objFunc: class of DebugFuncBaseObj) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `Path` | name |  |
| `dispName` | string |  |
| `nameChangeType` | [E_D_MENU_NAME_CHANGE_TYPE](enums.md#e_d_menu_name_change_type) |  |
| `nameChangeObj` | [DebugMenuNameChangeObj](structs.md#debugmenunamechangeobj) |  |
| `Param` | integer |  |
| `Min` | integer |  |
| `Max` | integer |  |
| `limitLock` | boolean |  |
| `objFunc` | class of DebugFuncBaseObj |  |

**Gives** integer

**Called by** 9 functions of the game's Blueprints, among them `BPL_CampDebugMenu`, `BPL_DebugMenuTest`, `BPL_PartyDebug`, `BPL_AchievementDebug`.

*Read in its code. From the game's own Blueprints that use it.*

### AddDebugMenuItemTypeNameChangeFromId

Adds a line with a number shown as a name under another. It adds nothing in the retail game.

```lua
smtvv.debug_menu_admin.AddDebugMenuItemTypeNameChangeFromId(ParentID: integer, Name: name, dispName: string, nameChangeType: E_D_MENU_NAME_CHANGE_TYPE, nameChangeObj: DebugMenuNameChangeObj, Param: integer, Min: integer, Max: integer, limitLock: boolean, objFunc: class of DebugFuncBaseObj) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `ParentID` | integer |  |
| `Name` | name |  |
| `dispName` | string |  |
| `nameChangeType` | [E_D_MENU_NAME_CHANGE_TYPE](enums.md#e_d_menu_name_change_type) |  |
| `nameChangeObj` | [DebugMenuNameChangeObj](structs.md#debugmenunamechangeobj) |  |
| `Param` | integer |  |
| `Min` | integer |  |
| `Max` | integer |  |
| `limitLock` | boolean |  |
| `objFunc` | class of DebugFuncBaseObj |  |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### AddDebugMenuItemTypeNameChangeNoLimit

Adds a line with a number shown as a name, without limits. It adds nothing in the retail game.

```lua
smtvv.debug_menu_admin.AddDebugMenuItemTypeNameChangeNoLimit(Path: name, dispName: string, nameChangeType: E_D_MENU_NAME_CHANGE_TYPE, nameChangeObj: DebugMenuNameChangeObj, Param: integer, Min: integer, Max: integer, limitLock: boolean, objFunc: class of DebugFuncBaseObj, NoLimit: boolean) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `Path` | name |  |
| `dispName` | string |  |
| `nameChangeType` | [E_D_MENU_NAME_CHANGE_TYPE](enums.md#e_d_menu_name_change_type) |  |
| `nameChangeObj` | [DebugMenuNameChangeObj](structs.md#debugmenunamechangeobj) |  |
| `Param` | integer |  |
| `Min` | integer |  |
| `Max` | integer |  |
| `limitLock` | boolean |  |
| `objFunc` | class of DebugFuncBaseObj |  |
| `NoLimit` | boolean |  |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code. From the game's own Blueprints that use it.*

### AddDebugMenuItemTypeParam

Adds a line with a number. It adds nothing in the retail game.

```lua
smtvv.debug_menu_admin.AddDebugMenuItemTypeParam(Path: name, dispName: string, Param: integer, Min: integer, Max: integer, limitLock: boolean, objFunc: class of DebugFuncBaseObj) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `Path` | name |  |
| `dispName` | string |  |
| `Param` | integer |  |
| `Min` | integer |  |
| `Max` | integer |  |
| `limitLock` | boolean |  |
| `objFunc` | class of DebugFuncBaseObj |  |

**Gives** integer

**Called by** 48 functions of the game's Blueprints, among them `BPL_BattleDebug`, `BPL_BtlDebugAITempView`, `BPL_BattleDesignDebug`, `BPL_CampDebugMenu`.

*Read in its code. From the game's own Blueprints that use it.*

### AddDebugMenuItemTypeParamFromId

Adds a line with a number under another. It adds nothing in the retail game.

```lua
smtvv.debug_menu_admin.AddDebugMenuItemTypeParamFromId(ParentID: integer, Name: name, dispName: string, Param: integer, Min: integer, Max: integer, limitLock: boolean, objFunc: class of DebugFuncBaseObj) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `ParentID` | integer |  |
| `Name` | name |  |
| `dispName` | string |  |
| `Param` | integer |  |
| `Min` | integer |  |
| `Max` | integer |  |
| `limitLock` | boolean |  |
| `objFunc` | class of DebugFuncBaseObj |  |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### AddDebugMenuItemTypeParamNoLimit

Adds a line with a number without limits. It adds nothing in the retail game.

```lua
smtvv.debug_menu_admin.AddDebugMenuItemTypeParamNoLimit(Path: name, dispName: string, Param: integer, Min: integer, Max: integer, limitLock: boolean, objFunc: class of DebugFuncBaseObj, NoLimit: boolean) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `Path` | name |  |
| `dispName` | string |  |
| `Param` | integer |  |
| `Min` | integer |  |
| `Max` | integer |  |
| `limitLock` | boolean |  |
| `objFunc` | class of DebugFuncBaseObj |  |
| `NoLimit` | boolean |  |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BPL_BattleDebug`.

*Read in its code. From the game's own Blueprints that use it.*

### AddDebugMenuItemTypePullDown

Adds a line with a choice. It adds nothing in the retail game.

```lua
smtvv.debug_menu_admin.AddDebugMenuItemTypePullDown(Path: name, dispName: string, cursorIndex: integer, arr: list of string, objFunc: class of DebugFuncBaseObj) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `Path` | name |  |
| `dispName` | string |  |
| `cursorIndex` | integer |  |
| `arr` | list of string |  |
| `objFunc` | class of DebugFuncBaseObj |  |

**Gives** integer

**Called by** 19 functions of the game's Blueprints, among them `BPL_BattleDebug`, `BPL_BattleDesignDebug`, `BPL_ConsoleCommand`, `BPL_DebugMenuTest`.

*Read in its code. From the game's own Blueprints that use it.*

### AddDebugMenuItemTypePullDownFromId

Adds a line with a choice under another. It adds nothing in the retail game.

```lua
smtvv.debug_menu_admin.AddDebugMenuItemTypePullDownFromId(ParentID: integer, Name: name, dispName: string, cursorIndex: integer, arr: list of string, objFunc: class of DebugFuncBaseObj) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `ParentID` | integer |  |
| `Name` | name |  |
| `dispName` | string |  |
| `cursorIndex` | integer |  |
| `arr` | list of string |  |
| `objFunc` | class of DebugFuncBaseObj |  |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### AddDebugMenuItemTypeText

Adds a line with a text. It adds nothing in the retail game.

```lua
smtvv.debug_menu_admin.AddDebugMenuItemTypeText(Path: name, dispName: string, Text: string, objFunc: class of DebugFuncBaseObj) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `Path` | name |  |
| `dispName` | string |  |
| `Text` | string |  |
| `objFunc` | class of DebugFuncBaseObj |  |

**Gives** integer

**Called by** 6 functions of the game's Blueprints, among them `BPL_BattleDesignDebug`, `BPL_DebugMenuTest`, `BPL_DebugEvent`, `BPL_SaveLoadDebug`.

*Read in its code. From the game's own Blueprints that use it.*

### AddDebugMenuItemTypeTextFromId

Adds a line with a text under another. It adds nothing in the retail game.

```lua
smtvv.debug_menu_admin.AddDebugMenuItemTypeTextFromId(ParentID: integer, Name: name, dispName: string, Text: string, objFunc: class of DebugFuncBaseObj) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `ParentID` | integer |  |
| `Name` | name |  |
| `dispName` | string |  |
| `Text` | string |  |
| `objFunc` | class of DebugFuncBaseObj |  |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### CallViewLogAllItem

A help for the makers; it does nothing in the retail game.

```lua
smtvv.debug_menu_admin.CallViewLogAllItem()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### CheckAddMenu

Asks a test whether its line is shown now.

```lua
smtvv.debug_menu_admin.CheckAddMenu(funcObj: class of DebugFuncBaseObj) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `funcObj` | class of DebugFuncBaseObj | the test's class |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_DebugMenuUI`.

*From the game's own Blueprints that use it.*

### CheckDebugMenuFlag

Always gives false in the retail game.

```lua
smtvv.debug_menu_admin.CheckDebugMenuFlag(flg: E_DEBUG_MENU_FLAG) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `flg` | [E_DEBUG_MENU_FLAG](enums.md#e_debug_menu_flag) |  |

**Gives** boolean

In the game: `CheckDebugMenuFlag("E_DEBUG_MENU_FLAG_BTLAILOG_ON")` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code.*

### DebugFuncObj_IsDebugMenuKeyLock

Asks a test whether it takes the menu's keys.

```lua
smtvv.debug_menu_admin.DebugFuncObj_IsDebugMenuKeyLock(funcObj: class of DebugFuncBaseObj) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `funcObj` | class of DebugFuncBaseObj | the test's class |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `WB_DebugMenu_Item`.

*From the game's own Blueprints that use it.*

### DebugFuncObj_IsFuncAlways

Asks a test whether it runs every frame.

```lua
smtvv.debug_menu_admin.DebugFuncObj_IsFuncAlways(funcObj: class of DebugFuncBaseObj) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `funcObj` | class of DebugFuncBaseObj | the test's class |

**Gives** boolean

**Called by** 2 functions of the game's Blueprints, in `WB_DebugMenu_Item`.

*From the game's own Blueprints that use it.*

### DebugFuncObj_IsUpdateAlways

Asks a test whether it keeps its line up to date.

```lua
smtvv.debug_menu_admin.DebugFuncObj_IsUpdateAlways(funcObj: class of DebugFuncBaseObj) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `funcObj` | class of DebugFuncBaseObj | the test's class |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `WB_DebugMenu_Item`.

*From the game's own Blueprints that use it.*

### DebugNameChangeObj_Destroy

Ends what turns a line's number into a name.

```lua
smtvv.debug_menu_admin.DebugNameChangeObj_Destroy(nameChangeObj: class of DebugMenuNameChangeBaseObj)
```

| Takes | Type | |
| --- | --- | --- |
| `nameChangeObj` | class of DebugMenuNameChangeBaseObj | its class |

**Called by** 1 function of the game's Blueprints, in `WB_DebugMenu_Item`.

*From the game's own Blueprints that use it.*

### DebugNameChangeObj_GetDispName

Gives the name for a line's number.

```lua
smtvv.debug_menu_admin.DebugNameChangeObj_GetDispName(nameChangeObj: class of DebugMenuNameChangeBaseObj, Param: integer) -> text
```

| Takes | Type | |
| --- | --- | --- |
| `nameChangeObj` | class of DebugMenuNameChangeBaseObj | its class |
| `Param` | integer | the number |

**Gives** text

**Called by** 1 function of the game's Blueprints, in `WB_DebugMenu_Item`.

*From the game's own Blueprints that use it.*

### DebugNameChangeObj_Init

Starts what turns a line's number into a name.

```lua
smtvv.debug_menu_admin.DebugNameChangeObj_Init(nameChangeObj: class of DebugMenuNameChangeBaseObj)
```

| Takes | Type | |
| --- | --- | --- |
| `nameChangeObj` | class of DebugMenuNameChangeBaseObj | its class |

**Called by** 1 function of the game's Blueprints, in `WB_DebugMenu_Item`.

*From the game's own Blueprints that use it.*

### DeleteBtlEndDeleteItemData

A help for the makers; it does nothing in the retail game.

```lua
smtvv.debug_menu_admin.DeleteBtlEndDeleteItemData()
```

**Called by** 1 function of the game's Blueprints, in `BP_DebugMenuUI`.

*Read in its code.*

### DeleteDebugMenuItem

A help for the makers; it does nothing in the retail game.

```lua
smtvv.debug_menu_admin.DeleteDebugMenuItem(ItemId: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `ItemId` | integer | the item's number |

**Called by** 3 functions of the game's Blueprints, in `BP_DebugMenuUI`, `BPL_Garden`, `BP_MapDebug_Garden_SetParty`.

*Read in its code.*

### DeleteDebugMenuItemFromName

A help for the makers; it does nothing in the retail game.

```lua
smtvv.debug_menu_admin.DeleteDebugMenuItemFromName(Name: name)
```

| Takes | Type | |
| --- | --- | --- |
| `Name` | name |  |

**Called by** no Blueprint of the game.

*Read in its code.*

### DeleteDebugMenuItemFromPathName

A help for the makers; it does nothing in the retail game.

```lua
smtvv.debug_menu_admin.DeleteDebugMenuItemFromPathName(pathName: name)
```

| Takes | Type | |
| --- | --- | --- |
| `pathName` | name |  |

**Called by** 2 functions of the game's Blueprints, in `BP_DebugParty_NkmPartyOut`, `BP_DebugDelete`.

*Read in its code.*

### DeleteDebugMenuPage

A help for the makers; it does nothing in the retail game.

```lua
smtvv.debug_menu_admin.DeleteDebugMenuPage(pageId: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `pageId` | integer |  |

**Called by** 1 function of the game's Blueprints, in `BP_DebugMenuUI`.

*Read in its code.*

### DeleteDebugMenuPageFromName

A help for the makers; it does nothing in the retail game.

```lua
smtvv.debug_menu_admin.DeleteDebugMenuPageFromName(Name: name)
```

| Takes | Type | |
| --- | --- | --- |
| `Name` | name |  |

**Called by** 3 functions of the game's Blueprints, in `BPL_MapDebug`.

*Read in its code.*

### DeleteDebugMenuPageFromPathName

A help for the makers; it does nothing in the retail game.

```lua
smtvv.debug_menu_admin.DeleteDebugMenuPageFromPathName(pathName: name)
```

| Takes | Type | |
| --- | --- | --- |
| `pathName` | name |  |

**Called by** 1 function of the game's Blueprints, in `BP_DebugParty_NkmPartyOut`.

*Read in its code.*

### DestroyFuncObj

Ends a test.

```lua
smtvv.debug_menu_admin.DestroyFuncObj(funcObj: class of DebugFuncBaseObj)
```

| Takes | Type | |
| --- | --- | --- |
| `funcObj` | class of DebugFuncBaseObj | the test's class |

**Called by** 1 function of the game's Blueprints, in `WB_DebugMenu_Item`.

*From the game's own Blueprints that use it.*

### ExecFunc

Runs a test of the makers by its class.

```lua
smtvv.debug_menu_admin.ExecFunc(funcObj: class of DebugFuncBaseObj, itemPathName: name) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `funcObj` | class of DebugFuncBaseObj | the test's class |
| `itemPathName` | name | the line's path it is told |

**Gives** boolean

> [!WARNING]
> The tests are still in the game's files; many have lost their code.

**Called by** 10 functions of the game's Blueprints, among them `BP_BattleTestSetting2`, `BP_BattleTestSetting3`, `BP_BattleTestSetting4`, `BP_BattleTestSetting5`.

*From the game's own Blueprints that use it.*

### ExecFuncAlways

Runs the part of a test that runs every frame.

```lua
smtvv.debug_menu_admin.ExecFuncAlways(funcObj: class of DebugFuncBaseObj)
```

| Takes | Type | |
| --- | --- | --- |
| `funcObj` | class of DebugFuncBaseObj | the test's class |

**Called by** 1 function of the game's Blueprints, in `WB_DebugMenu_Item`.

*From the game's own Blueprints that use it.*

### GetDebugMenuItem

Gives a line by its number. Always an empty one in the retail game.

```lua
smtvv.debug_menu_admin.GetDebugMenuItem(ItemId: integer) -> DebugMenuItemData
```

| Takes | Type | |
| --- | --- | --- |
| `ItemId` | integer | the line's number |

**Gives** [DebugMenuItemData](structs.md#debugmenuitemdata)

In the game: `GetDebugMenuItem(1)` gave `{ItemId = -1, Name = "NoItemName", Type = "E_D_MENU_TYPE_NONE", bData01 = false, data01 = 0, data02 = 0, …` on the map and in a battle

**Called by** 9 functions of the game's Blueprints, in `BPL_CampDebugMenu`, `WB_DebugMenu_Item`, `WB_DebugMenu_Page`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetDebugMenuItemFromIndex

Gives a line of a page. Always an empty one in the retail game.

```lua
smtvv.debug_menu_admin.GetDebugMenuItemFromIndex(pageId: integer, Index: integer) -> DebugMenuItemData
```

| Takes | Type | |
| --- | --- | --- |
| `pageId` | integer | the page |
| `Index` | integer | the line |

**Gives** [DebugMenuItemData](structs.md#debugmenuitemdata)

In the game: `GetDebugMenuItemFromIndex(1, 1)` gave `{ItemId = -1, Name = "NoItemName", Type = "E_D_MENU_TYPE_NONE", bData01 = false, data01 = 0, data02 = 0, …` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `WB_DebugMenu_Page`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetDebugMenuItemFromName

Gives a line of the makers' menu by its name. Always an empty one in the retail game.

```lua
smtvv.debug_menu_admin.GetDebugMenuItemFromName(Name: name) -> DebugMenuItemData
```

| Takes | Type | |
| --- | --- | --- |
| `Name` | name | the name |

**Gives** [DebugMenuItemData](structs.md#debugmenuitemdata)

In the game: `GetDebugMenuItemFromName("test")` gave `{ItemId = -1, Name = "NoItemName", Type = "E_D_MENU_TYPE_NONE", bData01 = false, data01 = 0, data02 = 0, …` on the map and in a battle

**Called by** 53 functions of the game's Blueprints, among them `WB_CharaStatus`, `ProjectPlayerController`, `BP_DLCAnnouncer`, `BP_DebugMenuUI`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetDebugMenuItemFromPathName

Gives a line of the makers' menu by its path. Always an empty one in the retail game.

```lua
smtvv.debug_menu_admin.GetDebugMenuItemFromPathName(pathName: string) -> DebugMenuItemData
```

| Takes | Type | |
| --- | --- | --- |
| `pathName` | string | the path |

**Gives** [DebugMenuItemData](structs.md#debugmenuitemdata)

In the game: `GetDebugMenuItemFromPathName("test")` gave `{ItemId = -1, Name = "NoItemName", Type = "E_D_MENU_TYPE_NONE", bData01 = false, data01 = 0, data02 = 0, …` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetDebugMenuItemFromPathName_Name

Gives a line of the makers' menu by its path, such as "MapDebug/TopCamera/EnableDebug". Always an empty one, with the number -1, in the retail game.

```lua
smtvv.debug_menu_admin.GetDebugMenuItemFromPathName_Name(pathName: name) -> DebugMenuItemData
```

| Takes | Type | |
| --- | --- | --- |
| `pathName` | name | the path |

**Gives** [DebugMenuItemData](structs.md#debugmenuitemdata)

In the game: `GetDebugMenuItemFromPathName_Name("test")` gave `{ItemId = -1, Name = "NoItemName", Type = "E_D_MENU_TYPE_NONE", bData01 = false, data01 = 0, data02 = 0, …` on the map and in a battle

**Called by** 406 functions of the game's Blueprints, among them `BattleMain`, `BP_TalkCtrl`, `BPL_BattleField`, `BP_CharaChanger_2DBase`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetDebugMenuItemNum

Always gives 0 in the retail game.

```lua
smtvv.debug_menu_admin.GetDebugMenuItemNum() -> integer
```

**Gives** integer

In the game: `GetDebugMenuItemNum()` gave `0` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code.*

### GetDebugMenuPage

Gives a page by its number. Always an empty one in the retail game.

```lua
smtvv.debug_menu_admin.GetDebugMenuPage(pageId: integer) -> DebugMenuPageData
```

| Takes | Type | |
| --- | --- | --- |
| `pageId` | integer | the page |

**Gives** [DebugMenuPageData](structs.md#debugmenupagedata)

In the game: `GetDebugMenuPage(1)` gave `{Name = "NoPageName", itemNum = 0, pageId = -1, pathName = "None"}` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `WB_DebugMenu_Box`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetDebugMenuPageFromItemId

Gives the page a line opens. Always an empty one in the retail game.

```lua
smtvv.debug_menu_admin.GetDebugMenuPageFromItemId(parentItemId: integer) -> DebugMenuPageData
```

| Takes | Type | |
| --- | --- | --- |
| `parentItemId` | integer | the line's number |

**Gives** [DebugMenuPageData](structs.md#debugmenupagedata)

In the game: `GetDebugMenuPageFromItemId(1)` gave `{Name = "NoPageName", itemNum = 0, pageId = -1, pathName = "None"}` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetDebugMenuPageFromName

Gives a page by its name. Always an empty one in the retail game.

```lua
smtvv.debug_menu_admin.GetDebugMenuPageFromName(Name: name) -> DebugMenuPageData
```

| Takes | Type | |
| --- | --- | --- |
| `Name` | name | the name |

**Gives** [DebugMenuPageData](structs.md#debugmenupagedata)

In the game: `GetDebugMenuPageFromName("test")` gave `{Name = "NoPageName", itemNum = 0, pageId = -1, pathName = "None"}` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetDebugMenuPageNum

Always gives 0 in the retail game.

```lua
smtvv.debug_menu_admin.GetDebugMenuPageNum() -> integer
```

**Gives** integer

In the game: `GetDebugMenuPageNum()` gave `0` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `WB_DebugMenu_Box`.

*Read in its code.*

### GetDebugMenuPageWidth

Always gives false in the retail game.

```lua
smtvv.debug_menu_admin.GetDebugMenuPageWidth(_itemID: integer) -> boolean, _width: number
```

| Takes | Type | |
| --- | --- | --- |
| `_itemID` | integer |  |

**Gives** boolean, `_width` (number)

In the game: `GetDebugMenuPageWidth(1)` gave `false, 0` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `WB_DebugMenu_Page`.

*Read in its code.*

### GetMenuEndDeleteItem

Lists the lines that go when the menu closes. Always empty in the retail game.

```lua
smtvv.debug_menu_admin.GetMenuEndDeleteItem() -> list of DebugMenuItemData
```

**Gives** list of [DebugMenuItemData](structs.md#debugmenuitemdata)

In the game: `GetMenuEndDeleteItem()` gave `{}` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_DebugMenuUI`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetSPData

Gives a line's value, or the one that is given. Always the one that is given in the retail game.

```lua
smtvv.debug_menu_admin.GetSPData(pathName: name, initParam: DebugMenuItemDataParam) -> DebugMenuItemDataParam
```

| Takes | Type | |
| --- | --- | --- |
| `pathName` | name | the line's path |
| `initParam` | [DebugMenuItemDataParam](structs.md#debugmenuitemdataparam) | the value without a line |

**Gives** [DebugMenuItemDataParam](structs.md#debugmenuitemdataparam)

**Called by** no Blueprint of the game.

*Read in its code.*

### GetSPDataTypeCheckBox

Tells whether a line is on, or gives what is given. Always what is given in the retail game.

```lua
smtvv.debug_menu_admin.GetSPDataTypeCheckBox(pathName: name, initParam: boolean) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `pathName` | name | the line's path |
| `initParam` | boolean | the value without a line |

**Gives** boolean

In the game: `GetSPDataTypeCheckBox("test", false)` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetSPDataTypeParam

Gives a line's number, or the one that is given. Always the one that is given in the retail game.

```lua
smtvv.debug_menu_admin.GetSPDataTypeParam(pathName: name, initParam: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `pathName` | name | the line's path |
| `initParam` | integer | the value without a line |

**Gives** integer

In the game: `GetSPDataTypeParam("test", 1)` gave `1` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetSPDataTypePullDown

Gives a line's choice, or the one that is given. Always the one that is given in the retail game.

```lua
smtvv.debug_menu_admin.GetSPDataTypePullDown(pathName: name, initParam: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `pathName` | name | the line's path |
| `initParam` | integer | the value without a line |

**Gives** integer

In the game: `GetSPDataTypePullDown("test", 1)` gave `1` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BPL_MapDebug`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetSPDataTypeText

Gives a line's text, or the one that is given. Always the one that is given in the retail game.

```lua
smtvv.debug_menu_admin.GetSPDataTypeText(pathName: name, initParam: string) -> string
```

| Takes | Type | |
| --- | --- | --- |
| `pathName` | name | the line's path |
| `initParam` | string | the value without a line |

**Gives** string

In the game: `GetSPDataTypeText("test", "test")` gave `"test"` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### IsCreateDebugMenuData

Tells whether the makers' menu exists. Always false in the retail game.

```lua
smtvv.debug_menu_admin.IsCreateDebugMenuData() -> boolean
```

**Gives** boolean

In the game: `IsCreateDebugMenuData()` gave `false` on the map and in a battle

**Called by** 44 functions of the game's Blueprints, among them `BattleSkillActionBase`, `BP_DebugMenuUI`, `BPL_BattleDebug`, `BPL_BattleDesignDebug`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### IsDebugMenuActiveItemPage

Always gives false in the retail game.

```lua
smtvv.debug_menu_admin.IsDebugMenuActiveItemPage(itemPathName: string) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `itemPathName` | string |  |

**Gives** boolean

In the game: `IsDebugMenuActiveItemPage("test")` gave `false` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_DebugMenuUI`.

*Read in its code.*

### IsDebugMenuItemExistFromPathName

Always gives false in the retail game.

```lua
smtvv.debug_menu_admin.IsDebugMenuItemExistFromPathName(pathName: string) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `pathName` | string |  |

**Gives** boolean

In the game: `IsDebugMenuItemExistFromPathName("test")` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code.*

### IsDebugMenuItemExistFromPathName_Name

Always gives false in the retail game.

```lua
smtvv.debug_menu_admin.IsDebugMenuItemExistFromPathName_Name(pathName: name) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `pathName` | name |  |

**Gives** boolean

In the game: `IsDebugMenuItemExistFromPathName_Name("test")` gave `false` on the map and in a battle

**Called by** 4 functions of the game's Blueprints, in `BattleMain`, `BP_DebugMenuTest`, `BPL_MapDebug`.

*Read in its code.*

### IsOpenDebugMenu

Tells whether the makers' menu is open. Always false in the retail game.

```lua
smtvv.debug_menu_admin.IsOpenDebugMenu() -> boolean
```

**Gives** boolean

In the game: `IsOpenDebugMenu()` gave `false` on the map and in a battle

**Called by** 274 functions of the game's Blueprints, among them `BattleMain`, `BP_TalkCamera`, `BP_TalkCtrl`, `BP_CharaChanger_Battle2`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### ResetDebugMenuData

A help for the makers; it does nothing in the retail game.

```lua
smtvv.debug_menu_admin.ResetDebugMenuData()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### SetCheckBoxParam

A help for the makers; it does nothing in the retail game.

```lua
smtvv.debug_menu_admin.SetCheckBoxParam(ItemId: integer, isCheck: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `ItemId` | integer | the item's number |
| `isCheck` | boolean |  |

**Called by** 1 function of the game's Blueprints, in `BPL_BattleDebug`.

*Read in its code.*

### SetCheckBoxParamFromName

A help for the makers; it does nothing in the retail game.

```lua
smtvv.debug_menu_admin.SetCheckBoxParamFromName(Name: name, isCheck: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `Name` | name |  |
| `isCheck` | boolean |  |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetCheckBoxParamFromPathName

A help for the makers; it does nothing in the retail game.

```lua
smtvv.debug_menu_admin.SetCheckBoxParamFromPathName(pathName: name, isCheck: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `pathName` | name |  |
| `isCheck` | boolean |  |

**Called by** 10 functions of the game's Blueprints, among them `ProjectPlayerController`, `BP_BattleTestSetting1`, `BP_BattleTestSetting2`, `BP_BattleTestSetting3`.

*Read in its code.*

### SetDebugMenuActiveItemPageName

Sets the page that is open. It changes nothing in the retail game.

```lua
smtvv.debug_menu_admin.SetDebugMenuActiveItemPageName(pathName: string)
```

| Takes | Type | |
| --- | --- | --- |
| `pathName` | string |  |

**Called by** 1 function of the game's Blueprints, in `WB_DebugMenu_Box`.

*Read in its code. From the game's own Blueprints that use it.*

### SetDebugMenuFlag

A help for the makers; it does nothing in the retail game.

```lua
smtvv.debug_menu_admin.SetDebugMenuFlag(flg: E_DEBUG_MENU_FLAG, sw: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `flg` | [E_DEBUG_MENU_FLAG](enums.md#e_debug_menu_flag) |  |
| `sw` | boolean |  |

**Called by** 1 function of the game's Blueprints, in `BP_BattleDebug_AILog`.

*Read in its code.*

### SetDebugMenuItemLock

A help for the makers; it does nothing in the retail game.

```lua
smtvv.debug_menu_admin.SetDebugMenuItemLock(Path: string, isLock: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `Path` | string |  |
| `isLock` | boolean |  |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetDebugMenuItemLockItemId

A help for the makers; it does nothing in the retail game.

```lua
smtvv.debug_menu_admin.SetDebugMenuItemLockItemId(ItemId: integer, isLock: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `ItemId` | integer | the item's number |
| `isLock` | boolean |  |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetDebugMenuOnOff

A help for the makers; it does nothing in the retail game.

```lua
smtvv.debug_menu_admin.SetDebugMenuOnOff(isOn: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `isOn` | boolean |  |

**Called by** 1 function of the game's Blueprints, in `BP_DebugMenuUI`.

*Read in its code.*

### SetDebugMenuPageWidth

A help for the makers; it does nothing in the retail game.

```lua
smtvv.debug_menu_admin.SetDebugMenuPageWidth(_itemID: integer, _width: number)
```

| Takes | Type | |
| --- | --- | --- |
| `_itemID` | integer |  |
| `_width` | number |  |

**Called by** 5 functions of the game's Blueprints, among them `BPL_BattleDebug`, `BPL_CampDebugMenu`, `BPL_GodParameterDebug`, `BPL_PartyDebug`.

*Read in its code.*

### SetDebugMenuPageWidthFromLen

A help for the makers; it does nothing in the retail game.

```lua
smtvv.debug_menu_admin.SetDebugMenuPageWidthFromLen(_itemID: integer, _length: integer, _space: number)
```

| Takes | Type | |
| --- | --- | --- |
| `_itemID` | integer |  |
| `_length` | integer |  |
| `_space` | number |  |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetDispName

A help for the makers; it does nothing in the retail game.

```lua
smtvv.debug_menu_admin.SetDispName(ItemId: integer, dispName: string)
```

| Takes | Type | |
| --- | --- | --- |
| `ItemId` | integer | the item's number |
| `dispName` | string |  |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetDispNameFromName

A help for the makers; it does nothing in the retail game.

```lua
smtvv.debug_menu_admin.SetDispNameFromName(Name: name, dispName: string)
```

| Takes | Type | |
| --- | --- | --- |
| `Name` | name |  |
| `dispName` | string |  |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetDispNameFromPathName

A help for the makers; it does nothing in the retail game.

```lua
smtvv.debug_menu_admin.SetDispNameFromPathName(pathName: name, dispName: string)
```

| Takes | Type | |
| --- | --- | --- |
| `pathName` | name |  |
| `dispName` | string |  |

**Called by** 16 functions of the game's Blueprints, among them `BPL_BattleDebug`, `BP_BattleDebugAdd`, `BP_BattleDebugAddSummon`, `BP_BattleDebugBarrier`.

*Read in its code.*

### SetFuncClass

Sets the test a line runs. It changes nothing in the retail game.

```lua
smtvv.debug_menu_admin.SetFuncClass(ItemId: integer, funcObj: class of DebugFuncBaseObj)
```

| Takes | Type | |
| --- | --- | --- |
| `ItemId` | integer | the item's number |
| `funcObj` | class of DebugFuncBaseObj |  |

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### SetFuncClassFromName

A help for the makers; it does nothing in the retail game.

```lua
smtvv.debug_menu_admin.SetFuncClassFromName(Name: name, funcObj: class of DebugFuncBaseObj)
```

| Takes | Type | |
| --- | --- | --- |
| `Name` | name |  |
| `funcObj` | class of DebugFuncBaseObj |  |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetIsAddItemEndBtlDelete

A help for the makers; it does nothing in the retail game.

```lua
smtvv.debug_menu_admin.SetIsAddItemEndBtlDelete(ret: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `ret` | boolean |  |

**Called by** 1 function of the game's Blueprints, in `BP_DebugMenuUI`.

*Read in its code.*

### SetIsAddItemEndDelete

A help for the makers; it does nothing in the retail game.

```lua
smtvv.debug_menu_admin.SetIsAddItemEndDelete(ret: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `ret` | boolean |  |

**Called by** 2 functions of the game's Blueprints, in `BP_DebugMenuUI`.

*Read in its code.*

### SetParamData

A help for the makers; it does nothing in the retail game.

```lua
smtvv.debug_menu_admin.SetParamData(ItemId: integer, Param: integer, Min: integer, Max: integer, limitLock: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `ItemId` | integer | the item's number |
| `Param` | integer |  |
| `Min` | integer |  |
| `Max` | integer |  |
| `limitLock` | boolean |  |

**Called by** 6 functions of the game's Blueprints, in `BPL_BattleDebug`, `BPL_CampDebugMenu`, `BPL_Garden`, `BPL_PartyDebug`.

*Read in its code.*

### SetParamDataFromName

Sets a line's number. It changes nothing in the retail game.

```lua
smtvv.debug_menu_admin.SetParamDataFromName(Name: name, Param: integer, Min: integer, Max: integer, limitLock: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `Name` | name |  |
| `Param` | integer |  |
| `Min` | integer |  |
| `Max` | integer |  |
| `limitLock` | boolean |  |

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### SetParamDataFromPathName

Sets a line's number. It changes nothing in the retail game.

```lua
smtvv.debug_menu_admin.SetParamDataFromPathName(pathName: name, Param: integer, Min: integer, Max: integer, limitLock: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `pathName` | name |  |
| `Param` | integer |  |
| `Min` | integer |  |
| `Max` | integer |  |
| `limitLock` | boolean |  |

**Called by** 14 functions of the game's Blueprints, among them `BattleMain`, `BP_CameraDitherComponent`, `ProjectPlayerCameraManager`, `BPL_BattleDebug`.

*From the game's own Blueprints that use it.*

### SetParamDataNoLimit

A help for the makers; it does nothing in the retail game.

```lua
smtvv.debug_menu_admin.SetParamDataNoLimit(ItemId: integer, Param: integer, Min: integer, Max: integer, limitLock: boolean, NoLimit: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `ItemId` | integer | the item's number |
| `Param` | integer |  |
| `Min` | integer |  |
| `Max` | integer |  |
| `limitLock` | boolean |  |
| `NoLimit` | boolean |  |

**Called by** 1 function of the game's Blueprints, in `BPL_BattleDebug`.

*Read in its code.*

### SetPullDownData

Sets a line's choices. It changes nothing in the retail game.

```lua
smtvv.debug_menu_admin.SetPullDownData(ItemId: integer, cursorIndex: integer, arr: list of string)
```

| Takes | Type | |
| --- | --- | --- |
| `ItemId` | integer | the item's number |
| `cursorIndex` | integer |  |
| `arr` | list of string |  |

**Called by** 3 functions of the game's Blueprints, in `BPL_Garden`, `BP_MapDebug_Garden_SetParty`.

*Read in its code. From the game's own Blueprints that use it.*

### SetPullDownDataFromName

Sets a line's choices. It changes nothing in the retail game.

```lua
smtvv.debug_menu_admin.SetPullDownDataFromName(Name: name, cursorIndex: integer, arr: list of string)
```

| Takes | Type | |
| --- | --- | --- |
| `Name` | name |  |
| `cursorIndex` | integer |  |
| `arr` | list of string |  |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetPullDownDataFromPathName

Sets a line's choices. It changes nothing in the retail game.

```lua
smtvv.debug_menu_admin.SetPullDownDataFromPathName(pathName: name, cursorIndex: integer, arr: list of string)
```

| Takes | Type | |
| --- | --- | --- |
| `pathName` | name |  |
| `cursorIndex` | integer |  |
| `arr` | list of string |  |

**Called by** 1 function of the game's Blueprints, in `BPL_MapDebug`.

*Read in its code. From the game's own Blueprints that use it.*

### SetTextData

A help for the makers; it does nothing in the retail game.

```lua
smtvv.debug_menu_admin.SetTextData(ItemId: integer, Text: string)
```

| Takes | Type | |
| --- | --- | --- |
| `ItemId` | integer | the item's number |
| `Text` | string |  |

**Called by** 1 function of the game's Blueprints, in `WB_DebugMenu_Item`.

*Read in its code.*

### SetTextFromName

A help for the makers; it does nothing in the retail game.

```lua
smtvv.debug_menu_admin.SetTextFromName(Name: name, Text: string)
```

| Takes | Type | |
| --- | --- | --- |
| `Name` | name |  |
| `Text` | string |  |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetTextFromPathName

A help for the makers; it does nothing in the retail game.

```lua
smtvv.debug_menu_admin.SetTextFromPathName(pathName: name, Text: string)
```

| Takes | Type | |
| --- | --- | --- |
| `pathName` | name |  |
| `Text` | string |  |

**Called by** no Blueprint of the game.

*Read in its code.*

### SpawnFuncActor

Makes an object for a test.

```lua
smtvv.debug_menu_admin.SpawnFuncActor(class_p: class of Object) -> Actor
```

| Takes | Type | |
| --- | --- | --- |
| `class_p` | class of Object | its class |

**Gives** Actor

**Called by** no Blueprint of the game.

*Read in its code.*

### TestTestTest

A test of the makers.

```lua
smtvv.debug_menu_admin.TestTestTest(Str: DebugFuncBaseObj, str2: class of DebugFuncBaseObj)
```

| Takes | Type | |
| --- | --- | --- |
| `Str` | DebugFuncBaseObj |  |
| `str2` | class of DebugFuncBaseObj |  |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### UpdateAlwaysFunc

Runs the part of a test that keeps its line up to date.

```lua
smtvv.debug_menu_admin.UpdateAlwaysFunc(funcObj: class of DebugFuncBaseObj, itemPathName: name)
```

| Takes | Type | |
| --- | --- | --- |
| `funcObj` | class of DebugFuncBaseObj | the test's class |
| `itemPathName` | name | the line's path it is told |

**Called by** 1 function of the game's Blueprints, in `WB_DebugMenu_Item`.

*From the game's own Blueprints that use it.*

### UpLoadItemData

Changes a line. It changes nothing in the retail game.

```lua
smtvv.debug_menu_admin.UpLoadItemData(ItemData: DebugMenuItemData)
```

| Takes | Type | |
| --- | --- | --- |
| `ItemData` | [DebugMenuItemData](structs.md#debugmenuitemdata) |  |

**Called by** 15 functions of the game's Blueprints, among them `BP_CampDebug_HelpFlag`, `BP_CampDebug_HelpName`, `BP_CampDebug_UseItemName`, `BP_Console_DistanceScalesGetCurrent`.

*Read in its code. From the game's own Blueprints that use it.*
