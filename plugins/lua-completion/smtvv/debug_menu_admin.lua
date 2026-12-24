---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---The makers' menu
---@class smtvv.debug_menu_admin
---@field AddDebugMenuItem GameFunction
---@field AddDebugMenuItemFromId GameFunction
---@field AddDebugMenuItemTypeCheckBox GameFunction
---@field AddDebugMenuItemTypeCheckBoxFromId GameFunction
---@field AddDebugMenuItemTypeFuncObj GameFunction
---@field AddDebugMenuItemTypeFuncObjFromId GameFunction
---@field AddDebugMenuItemTypeJumpPage GameFunction
---@field AddDebugMenuItemTypeJumpPageFromId GameFunction
---@field AddDebugMenuItemTypeNameChange GameFunction
---@field AddDebugMenuItemTypeNameChangeFromId GameFunction
---@field AddDebugMenuItemTypeNameChangeNoLimit GameFunction
---@field AddDebugMenuItemTypeParam GameFunction
---@field AddDebugMenuItemTypeParamFromId GameFunction
---@field AddDebugMenuItemTypeParamNoLimit GameFunction
---@field AddDebugMenuItemTypePullDown GameFunction
---@field AddDebugMenuItemTypePullDownFromId GameFunction
---@field AddDebugMenuItemTypeText GameFunction
---@field AddDebugMenuItemTypeTextFromId GameFunction
---@field CallViewLogAllItem GameFunction
---@field CheckAddMenu GameFunction
---@field CheckDebugMenuFlag GameFunction
---@field DebugFuncObj_IsDebugMenuKeyLock GameFunction
---@field DebugFuncObj_IsFuncAlways GameFunction
---@field DebugFuncObj_IsUpdateAlways GameFunction
---@field DebugNameChangeObj_Destroy GameFunction
---@field DebugNameChangeObj_GetDispName GameFunction
---@field DebugNameChangeObj_Init GameFunction
---@field DeleteBtlEndDeleteItemData GameFunction
---@field DeleteDebugMenuItem GameFunction
---@field DeleteDebugMenuItemFromName GameFunction
---@field DeleteDebugMenuItemFromPathName GameFunction
---@field DeleteDebugMenuPage GameFunction
---@field DeleteDebugMenuPageFromName GameFunction
---@field DeleteDebugMenuPageFromPathName GameFunction
---@field DestroyFuncObj GameFunction
---@field ExecFunc GameFunction
---@field ExecFuncAlways GameFunction
---@field GetDebugMenuItem GameFunction
---@field GetDebugMenuItemFromIndex GameFunction
---@field GetDebugMenuItemFromName GameFunction
---@field GetDebugMenuItemFromPathName GameFunction
---@field GetDebugMenuItemFromPathName_Name GameFunction
---@field GetDebugMenuItemNum GameFunction
---@field GetDebugMenuPage GameFunction
---@field GetDebugMenuPageFromItemId GameFunction
---@field GetDebugMenuPageFromName GameFunction
---@field GetDebugMenuPageNum GameFunction
---@field GetDebugMenuPageWidth GameFunction
---@field GetMenuEndDeleteItem GameFunction
---@field GetSPData GameFunction
---@field GetSPDataTypeCheckBox GameFunction
---@field GetSPDataTypeParam GameFunction
---@field GetSPDataTypePullDown GameFunction
---@field GetSPDataTypeText GameFunction
---@field IsCreateDebugMenuData GameFunction
---@field IsDebugMenuActiveItemPage GameFunction
---@field IsDebugMenuItemExistFromPathName GameFunction
---@field IsDebugMenuItemExistFromPathName_Name GameFunction
---@field IsOpenDebugMenu GameFunction
---@field ResetDebugMenuData GameFunction
---@field SetCheckBoxParam GameFunction
---@field SetCheckBoxParamFromName GameFunction
---@field SetCheckBoxParamFromPathName GameFunction
---@field SetDebugMenuActiveItemPageName GameFunction
---@field SetDebugMenuFlag GameFunction
---@field SetDebugMenuItemLock GameFunction
---@field SetDebugMenuItemLockItemId GameFunction
---@field SetDebugMenuOnOff GameFunction
---@field SetDebugMenuPageWidth GameFunction
---@field SetDebugMenuPageWidthFromLen GameFunction
---@field SetDispName GameFunction
---@field SetDispNameFromName GameFunction
---@field SetDispNameFromPathName GameFunction
---@field SetFuncClass GameFunction
---@field SetFuncClassFromName GameFunction
---@field SetIsAddItemEndBtlDelete GameFunction
---@field SetIsAddItemEndDelete GameFunction
---@field SetParamData GameFunction
---@field SetParamDataFromName GameFunction
---@field SetParamDataFromPathName GameFunction
---@field SetParamDataNoLimit GameFunction
---@field SetPullDownData GameFunction
---@field SetPullDownDataFromName GameFunction
---@field SetPullDownDataFromPathName GameFunction
---@field SetTextData GameFunction
---@field SetTextFromName GameFunction
---@field SetTextFromPathName GameFunction
---@field SpawnFuncActor GameFunction
---@field TestTestTest GameFunction
---@field UpdateAlwaysFunc GameFunction
---@field UpLoadItemData GameFunction
smtvv.debug_menu_admin = {}

---Adds a line of any kind. It adds nothing in the retail game.
---@param Path string
---@param typeE E_D_MENU_TYPE
---@param Data table the table that is asked or changed
---@return integer
function smtvv.debug_menu_admin.AddDebugMenuItem(Path, typeE, Data) end

---Adds a line of any kind under another. It adds nothing in the retail game.
---@param ParentID integer
---@param Name string
---@param Type E_D_MENU_TYPE
---@param Data table the table that is asked or changed
---@return integer
function smtvv.debug_menu_admin.AddDebugMenuItemFromId(ParentID, Name, Type, Data) end

---Adds a line that is on or off. It adds nothing in the retail game.
---@param Path string
---@param dispName string
---@param isCheck boolean
---@param objFunc string
---@return integer
function smtvv.debug_menu_admin.AddDebugMenuItemTypeCheckBox(Path, dispName, isCheck, objFunc) end

---Adds a line that is on or off under another. It adds nothing in the retail game.
---@param ParentID integer
---@param Name string
---@param dispName string
---@param isCheck boolean
---@param objFunc string
---@return integer
function smtvv.debug_menu_admin.AddDebugMenuItemTypeCheckBoxFromId(ParentID, Name, dispName, isCheck, objFunc) end

---Adds a line that runs a test. It adds nothing in the retail game.
---@param Path string
---@param dispName string
---@param objFunc string
---@return integer
function smtvv.debug_menu_admin.AddDebugMenuItemTypeFuncObj(Path, dispName, objFunc) end

---Adds a line that runs a test under another. It adds nothing in the retail game.
---@param ParentID integer
---@param Name string
---@param dispName string
---@param objFunc string
---@return integer
function smtvv.debug_menu_admin.AddDebugMenuItemTypeFuncObjFromId(ParentID, Name, dispName, objFunc) end

---Adds a line that opens a page. It adds nothing in the retail game.
---@param Path string
---@param dispName string
---@return integer
function smtvv.debug_menu_admin.AddDebugMenuItemTypeJumpPage(Path, dispName) end

---Adds a line that opens a page under another. It adds nothing in the retail game.
---@param ParentID integer
---@param Name string
---@param dispName string
---@return integer
function smtvv.debug_menu_admin.AddDebugMenuItemTypeJumpPageFromId(ParentID, Name, dispName) end

---Adds a line with a number shown as a name. It adds nothing in the retail game.
---@param Path string
---@param dispName string
---@param nameChangeType E_D_MENU_NAME_CHANGE_TYPE
---@param nameChangeObj table
---@param Param integer
---@param Min integer
---@param Max integer
---@param limitLock boolean
---@param objFunc string
---@return integer
function smtvv.debug_menu_admin.AddDebugMenuItemTypeNameChange(Path, dispName, nameChangeType, nameChangeObj, Param, Min, Max, limitLock, objFunc) end

---Adds a line with a number shown as a name under another. It adds nothing in the retail game.
---@param ParentID integer
---@param Name string
---@param dispName string
---@param nameChangeType E_D_MENU_NAME_CHANGE_TYPE
---@param nameChangeObj table
---@param Param integer
---@param Min integer
---@param Max integer
---@param limitLock boolean
---@param objFunc string
---@return integer
function smtvv.debug_menu_admin.AddDebugMenuItemTypeNameChangeFromId(ParentID, Name, dispName, nameChangeType, nameChangeObj, Param, Min, Max, limitLock, objFunc) end

---Adds a line with a number shown as a name, without limits. It adds nothing in the retail game.
---@param Path string
---@param dispName string
---@param nameChangeType E_D_MENU_NAME_CHANGE_TYPE
---@param nameChangeObj table
---@param Param integer
---@param Min integer
---@param Max integer
---@param limitLock boolean
---@param objFunc string
---@param NoLimit boolean
---@return integer
function smtvv.debug_menu_admin.AddDebugMenuItemTypeNameChangeNoLimit(Path, dispName, nameChangeType, nameChangeObj, Param, Min, Max, limitLock, objFunc, NoLimit) end

---Adds a line with a number. It adds nothing in the retail game.
---@param Path string
---@param dispName string
---@param Param integer
---@param Min integer
---@param Max integer
---@param limitLock boolean
---@param objFunc string
---@return integer
function smtvv.debug_menu_admin.AddDebugMenuItemTypeParam(Path, dispName, Param, Min, Max, limitLock, objFunc) end

---Adds a line with a number under another. It adds nothing in the retail game.
---@param ParentID integer
---@param Name string
---@param dispName string
---@param Param integer
---@param Min integer
---@param Max integer
---@param limitLock boolean
---@param objFunc string
---@return integer
function smtvv.debug_menu_admin.AddDebugMenuItemTypeParamFromId(ParentID, Name, dispName, Param, Min, Max, limitLock, objFunc) end

---Adds a line with a number without limits. It adds nothing in the retail game.
---@param Path string
---@param dispName string
---@param Param integer
---@param Min integer
---@param Max integer
---@param limitLock boolean
---@param objFunc string
---@param NoLimit boolean
---@return integer
function smtvv.debug_menu_admin.AddDebugMenuItemTypeParamNoLimit(Path, dispName, Param, Min, Max, limitLock, objFunc, NoLimit) end

---Adds a line with a choice. It adds nothing in the retail game.
---@param Path string
---@param dispName string
---@param cursorIndex integer
---@param arr string[]
---@param objFunc string
---@return integer
function smtvv.debug_menu_admin.AddDebugMenuItemTypePullDown(Path, dispName, cursorIndex, arr, objFunc) end

---Adds a line with a choice under another. It adds nothing in the retail game.
---@param ParentID integer
---@param Name string
---@param dispName string
---@param cursorIndex integer
---@param arr string[]
---@param objFunc string
---@return integer
function smtvv.debug_menu_admin.AddDebugMenuItemTypePullDownFromId(ParentID, Name, dispName, cursorIndex, arr, objFunc) end

---Adds a line with a text. It adds nothing in the retail game.
---@param Path string
---@param dispName string
---@param Text string
---@param objFunc string
---@return integer
function smtvv.debug_menu_admin.AddDebugMenuItemTypeText(Path, dispName, Text, objFunc) end

---Adds a line with a text under another. It adds nothing in the retail game.
---@param ParentID integer
---@param Name string
---@param dispName string
---@param Text string
---@param objFunc string
---@return integer
function smtvv.debug_menu_admin.AddDebugMenuItemTypeTextFromId(ParentID, Name, dispName, Text, objFunc) end

---A help for the makers; it does nothing in the retail game.
function smtvv.debug_menu_admin.CallViewLogAllItem() end

---Asks a test whether its line is shown now.
---@param funcObj string the test's class
---@return boolean
function smtvv.debug_menu_admin.CheckAddMenu(funcObj) end

---Always gives false in the retail game.
---@param flg E_DEBUG_MENU_FLAG
---@return boolean
function smtvv.debug_menu_admin.CheckDebugMenuFlag(flg) end

---Asks a test whether it takes the menu's keys.
---@param funcObj string the test's class
---@return boolean
function smtvv.debug_menu_admin.DebugFuncObj_IsDebugMenuKeyLock(funcObj) end

---Asks a test whether it runs every frame.
---@param funcObj string the test's class
---@return boolean
function smtvv.debug_menu_admin.DebugFuncObj_IsFuncAlways(funcObj) end

---Asks a test whether it keeps its line up to date.
---@param funcObj string the test's class
---@return boolean
function smtvv.debug_menu_admin.DebugFuncObj_IsUpdateAlways(funcObj) end

---Ends what turns a line's number into a name.
---@param nameChangeObj string its class
function smtvv.debug_menu_admin.DebugNameChangeObj_Destroy(nameChangeObj) end

---Gives the name for a line's number.
---@param nameChangeObj string its class
---@param Param integer the number
---@return string
function smtvv.debug_menu_admin.DebugNameChangeObj_GetDispName(nameChangeObj, Param) end

---Starts what turns a line's number into a name.
---@param nameChangeObj string its class
function smtvv.debug_menu_admin.DebugNameChangeObj_Init(nameChangeObj) end

---A help for the makers; it does nothing in the retail game.
function smtvv.debug_menu_admin.DeleteBtlEndDeleteItemData() end

---A help for the makers; it does nothing in the retail game.
---@param ItemId integer the item's number
function smtvv.debug_menu_admin.DeleteDebugMenuItem(ItemId) end

---A help for the makers; it does nothing in the retail game.
---@param Name string
function smtvv.debug_menu_admin.DeleteDebugMenuItemFromName(Name) end

---A help for the makers; it does nothing in the retail game.
---@param pathName string
function smtvv.debug_menu_admin.DeleteDebugMenuItemFromPathName(pathName) end

---A help for the makers; it does nothing in the retail game.
---@param pageId integer
function smtvv.debug_menu_admin.DeleteDebugMenuPage(pageId) end

---A help for the makers; it does nothing in the retail game.
---@param Name string
function smtvv.debug_menu_admin.DeleteDebugMenuPageFromName(Name) end

---A help for the makers; it does nothing in the retail game.
---@param pathName string
function smtvv.debug_menu_admin.DeleteDebugMenuPageFromPathName(pathName) end

---Ends a test.
---@param funcObj string the test's class
function smtvv.debug_menu_admin.DestroyFuncObj(funcObj) end

---Runs a test of the makers by its class.
---@param funcObj string the test's class
---@param itemPathName string the line's path it is told
---@return boolean
function smtvv.debug_menu_admin.ExecFunc(funcObj, itemPathName) end

---Runs the part of a test that runs every frame.
---@param funcObj string the test's class
function smtvv.debug_menu_admin.ExecFuncAlways(funcObj) end

---Gives a line by its number. Always an empty one in the retail game.
---@param ItemId integer the line's number
---@return table
function smtvv.debug_menu_admin.GetDebugMenuItem(ItemId) end

---Gives a line of a page. Always an empty one in the retail game.
---@param pageId integer the page
---@param Index integer the line
---@return table
function smtvv.debug_menu_admin.GetDebugMenuItemFromIndex(pageId, Index) end

---Gives a line of the makers' menu by its name. Always an empty one in the retail game.
---@param Name string the name
---@return table
function smtvv.debug_menu_admin.GetDebugMenuItemFromName(Name) end

---Gives a line of the makers' menu by its path. Always an empty one in the retail game.
---@param pathName string the path
---@return table
function smtvv.debug_menu_admin.GetDebugMenuItemFromPathName(pathName) end

---Gives a line of the makers' menu by its path, such as "MapDebug/TopCamera/EnableDebug". Always an empty one, with the number -1, in the retail game.
---@param pathName string the path
---@return table
function smtvv.debug_menu_admin.GetDebugMenuItemFromPathName_Name(pathName) end

---Always gives 0 in the retail game.
---@return integer
function smtvv.debug_menu_admin.GetDebugMenuItemNum() end

---Gives a page by its number. Always an empty one in the retail game.
---@param pageId integer the page
---@return table
function smtvv.debug_menu_admin.GetDebugMenuPage(pageId) end

---Gives the page a line opens. Always an empty one in the retail game.
---@param parentItemId integer the line's number
---@return table
function smtvv.debug_menu_admin.GetDebugMenuPageFromItemId(parentItemId) end

---Gives a page by its name. Always an empty one in the retail game.
---@param Name string the name
---@return table
function smtvv.debug_menu_admin.GetDebugMenuPageFromName(Name) end

---Always gives 0 in the retail game.
---@return integer
function smtvv.debug_menu_admin.GetDebugMenuPageNum() end

---Always gives false in the retail game.
---@param _itemID integer
---@return boolean
---@return number _width
function smtvv.debug_menu_admin.GetDebugMenuPageWidth(_itemID) end

---Lists the lines that go when the menu closes. Always empty in the retail game.
---@return table[]
function smtvv.debug_menu_admin.GetMenuEndDeleteItem() end

---Gives a line's value, or the one that is given. Always the one that is given in the retail game.
---@param pathName string the line's path
---@param initParam table the value without a line
---@return table
function smtvv.debug_menu_admin.GetSPData(pathName, initParam) end

---Tells whether a line is on, or gives what is given. Always what is given in the retail game.
---@param pathName string the line's path
---@param initParam boolean the value without a line
---@return boolean
function smtvv.debug_menu_admin.GetSPDataTypeCheckBox(pathName, initParam) end

---Gives a line's number, or the one that is given. Always the one that is given in the retail game.
---@param pathName string the line's path
---@param initParam integer the value without a line
---@return integer
function smtvv.debug_menu_admin.GetSPDataTypeParam(pathName, initParam) end

---Gives a line's choice, or the one that is given. Always the one that is given in the retail game.
---@param pathName string the line's path
---@param initParam integer the value without a line
---@return integer
function smtvv.debug_menu_admin.GetSPDataTypePullDown(pathName, initParam) end

---Gives a line's text, or the one that is given. Always the one that is given in the retail game.
---@param pathName string the line's path
---@param initParam string the value without a line
---@return string
function smtvv.debug_menu_admin.GetSPDataTypeText(pathName, initParam) end

---Tells whether the makers' menu exists. Always false in the retail game.
---@return boolean
function smtvv.debug_menu_admin.IsCreateDebugMenuData() end

---Always gives false in the retail game.
---@param itemPathName string
---@return boolean
function smtvv.debug_menu_admin.IsDebugMenuActiveItemPage(itemPathName) end

---Always gives false in the retail game.
---@param pathName string
---@return boolean
function smtvv.debug_menu_admin.IsDebugMenuItemExistFromPathName(pathName) end

---Always gives false in the retail game.
---@param pathName string
---@return boolean
function smtvv.debug_menu_admin.IsDebugMenuItemExistFromPathName_Name(pathName) end

---Tells whether the makers' menu is open. Always false in the retail game.
---@return boolean
function smtvv.debug_menu_admin.IsOpenDebugMenu() end

---A help for the makers; it does nothing in the retail game.
function smtvv.debug_menu_admin.ResetDebugMenuData() end

---A help for the makers; it does nothing in the retail game.
---@param ItemId integer the item's number
---@param isCheck boolean
function smtvv.debug_menu_admin.SetCheckBoxParam(ItemId, isCheck) end

---A help for the makers; it does nothing in the retail game.
---@param Name string
---@param isCheck boolean
function smtvv.debug_menu_admin.SetCheckBoxParamFromName(Name, isCheck) end

---A help for the makers; it does nothing in the retail game.
---@param pathName string
---@param isCheck boolean
function smtvv.debug_menu_admin.SetCheckBoxParamFromPathName(pathName, isCheck) end

---Sets the page that is open. It changes nothing in the retail game.
---@param pathName string
function smtvv.debug_menu_admin.SetDebugMenuActiveItemPageName(pathName) end

---A help for the makers; it does nothing in the retail game.
---@param flg E_DEBUG_MENU_FLAG
---@param sw boolean
function smtvv.debug_menu_admin.SetDebugMenuFlag(flg, sw) end

---A help for the makers; it does nothing in the retail game.
---@param Path string
---@param isLock boolean
function smtvv.debug_menu_admin.SetDebugMenuItemLock(Path, isLock) end

---A help for the makers; it does nothing in the retail game.
---@param ItemId integer the item's number
---@param isLock boolean
function smtvv.debug_menu_admin.SetDebugMenuItemLockItemId(ItemId, isLock) end

---A help for the makers; it does nothing in the retail game.
---@param isOn boolean
function smtvv.debug_menu_admin.SetDebugMenuOnOff(isOn) end

---A help for the makers; it does nothing in the retail game.
---@param _itemID integer
---@param _width number
function smtvv.debug_menu_admin.SetDebugMenuPageWidth(_itemID, _width) end

---A help for the makers; it does nothing in the retail game.
---@param _itemID integer
---@param _length integer
---@param _space number
function smtvv.debug_menu_admin.SetDebugMenuPageWidthFromLen(_itemID, _length, _space) end

---A help for the makers; it does nothing in the retail game.
---@param ItemId integer the item's number
---@param dispName string
function smtvv.debug_menu_admin.SetDispName(ItemId, dispName) end

---A help for the makers; it does nothing in the retail game.
---@param Name string
---@param dispName string
function smtvv.debug_menu_admin.SetDispNameFromName(Name, dispName) end

---A help for the makers; it does nothing in the retail game.
---@param pathName string
---@param dispName string
function smtvv.debug_menu_admin.SetDispNameFromPathName(pathName, dispName) end

---Sets the test a line runs. It changes nothing in the retail game.
---@param ItemId integer the item's number
---@param funcObj string
function smtvv.debug_menu_admin.SetFuncClass(ItemId, funcObj) end

---A help for the makers; it does nothing in the retail game.
---@param Name string
---@param funcObj string
function smtvv.debug_menu_admin.SetFuncClassFromName(Name, funcObj) end

---A help for the makers; it does nothing in the retail game.
---@param ret boolean
function smtvv.debug_menu_admin.SetIsAddItemEndBtlDelete(ret) end

---A help for the makers; it does nothing in the retail game.
---@param ret boolean
function smtvv.debug_menu_admin.SetIsAddItemEndDelete(ret) end

---A help for the makers; it does nothing in the retail game.
---@param ItemId integer the item's number
---@param Param integer
---@param Min integer
---@param Max integer
---@param limitLock boolean
function smtvv.debug_menu_admin.SetParamData(ItemId, Param, Min, Max, limitLock) end

---Sets a line's number. It changes nothing in the retail game.
---@param Name string
---@param Param integer
---@param Min integer
---@param Max integer
---@param limitLock boolean
function smtvv.debug_menu_admin.SetParamDataFromName(Name, Param, Min, Max, limitLock) end

---Sets a line's number. It changes nothing in the retail game.
---@param pathName string
---@param Param integer
---@param Min integer
---@param Max integer
---@param limitLock boolean
function smtvv.debug_menu_admin.SetParamDataFromPathName(pathName, Param, Min, Max, limitLock) end

---A help for the makers; it does nothing in the retail game.
---@param ItemId integer the item's number
---@param Param integer
---@param Min integer
---@param Max integer
---@param limitLock boolean
---@param NoLimit boolean
function smtvv.debug_menu_admin.SetParamDataNoLimit(ItemId, Param, Min, Max, limitLock, NoLimit) end

---Sets a line's choices. It changes nothing in the retail game.
---@param ItemId integer the item's number
---@param cursorIndex integer
---@param arr string[]
function smtvv.debug_menu_admin.SetPullDownData(ItemId, cursorIndex, arr) end

---Sets a line's choices. It changes nothing in the retail game.
---@param Name string
---@param cursorIndex integer
---@param arr string[]
function smtvv.debug_menu_admin.SetPullDownDataFromName(Name, cursorIndex, arr) end

---Sets a line's choices. It changes nothing in the retail game.
---@param pathName string
---@param cursorIndex integer
---@param arr string[]
function smtvv.debug_menu_admin.SetPullDownDataFromPathName(pathName, cursorIndex, arr) end

---A help for the makers; it does nothing in the retail game.
---@param ItemId integer the item's number
---@param Text string
function smtvv.debug_menu_admin.SetTextData(ItemId, Text) end

---A help for the makers; it does nothing in the retail game.
---@param Name string
---@param Text string
function smtvv.debug_menu_admin.SetTextFromName(Name, Text) end

---A help for the makers; it does nothing in the retail game.
---@param pathName string
---@param Text string
function smtvv.debug_menu_admin.SetTextFromPathName(pathName, Text) end

---Makes an object for a test.
---@param class_p string its class
---@return string
function smtvv.debug_menu_admin.SpawnFuncActor(class_p) end

---A test of the makers.
---@param Str string
---@param str2 string
function smtvv.debug_menu_admin.TestTestTest(Str, str2) end

---Runs the part of a test that keeps its line up to date.
---@param funcObj string the test's class
---@param itemPathName string the line's path it is told
function smtvv.debug_menu_admin.UpdateAlwaysFunc(funcObj, itemPathName) end

---Changes a line. It changes nothing in the retail game.
---@param ItemData table
function smtvv.debug_menu_admin.UpLoadItemData(ItemData) end
