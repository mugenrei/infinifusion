# Saving and loading

`smtvv.save_load`, the game's `BPL_SaveLoad`.

Writes, reads and deletes save files. A slot from 0 to 19 is one the player chooses, 20 to 22 are the automatic ones, 23 is the file of the options. Each task exists twice: at once, which stops the game meanwhile, or in the background (`…Async`), which is asked with `Wait…` until it is done and then for its result.

| Function | What it does |
| --- | --- |
| [`BindSaveGameInfo`](#bindsavegameinfo) | Lets the PlayStation show a save's title and place. The game does it as it starts. |
| [`Check`](#check) | Tells whether a slot holds a save that can be read. |
| [`CheckAsync`](#checkasync) | Starts to look in the background whether a slot holds a save. |
| [`CheckSystemAsync`](#checksystemasync) | Starts to look in the background whether there is a file of the options. |
| [`debugLoadSlot`](#debugloadslot) | Loads a save file by its name. |
| [`debugResaveAll`](#debugresaveall) | A help for the makers: loads every save and saves it again. |
| [`debugSaveExist`](#debugsaveexist) | Tells whether there is a save file with a name. |
| [`debugSetClearAlignment`](#debugsetclearalignment) | Notes whether an ending was reached. |
| [`debugSetClearRound`](#debugsetclearround) | Sets how often the game was finished. |
| [`debugSetGameStartMode`](#debugsetgamestartmode) | Sets how this game was started (new, Newborn, Reborn, Godborn), with its flag. |
| [`Delete`](#delete) | Deletes a slot and waits for it. |
| [`DeleteAsync`](#deleteasync) | Starts to delete a slot in the background. |
| [`DeleteLoadAllSaveDataHeaderTask`](#deleteloadallsavedataheadertask) | Clears up after reading what the save window shows. |
| [`GetCheckResult`](#getcheckresult) | Tells what the last look in the background found. |
| [`GetDeleteResult`](#getdeleteresult) | Tells whether the last delete in the background worked. |
| [`GetLoadAllSaveDataHeaderResult`](#getloadallsavedataheaderresult) | Tells whether reading what the save window shows worked. |
| [`GetLoadResult`](#getloadresult) | Tells whether the last load in the background worked. |
| [`GetMaxDateTimeSlotIndex`](#getmaxdatetimeslotindex) | Tells the slot that was saved last. |
| [`GetMinDateTimeAutoSaveIndex`](#getmindatetimeautosaveindex) | Tells which of the automatic slots is the oldest and is used next, 0 to 2. |
| [`GetSaveFileIndex`](#getsavefileindex) | Tells the slot behind the name of a save file, or -1. |
| [`GetSaveLoadHeaderDataArray`](#getsaveloadheaderdataarray) | Lists what the save window shows of every slot, as it was read last. |
| [`GetSaveResult`](#getsaveresult) | Tells whether the last save in the background worked. |
| [`isAnySlotSaveData`](#isanyslotsavedata) | Tells whether any slot holds a save. |
| [`IsCompletePrepareGettingSaveName`](#iscompletepreparegettingsavename) | Always true in the retail game. |
| [`Load`](#load) | Loads a slot into the game's data and waits for it. |
| [`LoadAllSaveDataHeader`](#loadallsavedataheader) | Reads what the save window shows of every slot: names, levels, time, place. |
| [`LoadAllSaveDataHeaderAsync`](#loadallsavedataheaderasync) | Starts to read what the save window shows of every slot, in the background. |
| [`LoadAsync`](#loadasync) | Starts to load a slot in the background. |
| [`LoadSystemAsync`](#loadsystemasync) | Starts to load the options in the background. |
| [`Save`](#save) | Saves the game to a slot and waits for it. |
| [`SaveAsync`](#saveasync) | Starts to save the game to a slot in the background. |
| [`SaveLoadAsyncTaskDelete`](#saveloadasynctaskdelete) | Clears up after a save, load or look in the background. |
| [`SaveSystemAsync`](#savesystemasync) | Starts to save the options in the background. |
| [`WaitCheckAsync`](#waitcheckasync) | Tells whether looking in the background is done. |
| [`WaitDeleteAsync`](#waitdeleteasync) | Tells whether deleting in the background is done. |
| [`WaitLoadAllSaveDataHeaderAsync`](#waitloadallsavedataheaderasync) | Tells whether reading what the save window shows is done. |
| [`WaitLoadAsync`](#waitloadasync) | Tells whether loading in the background is done. |
| [`WaitSaveAsync`](#waitsaveasync) | Tells whether saving in the background is done. |

### BindSaveGameInfo

Lets the PlayStation show a save's title and place. The game does it as it starts.

```lua
smtvv.save_load.BindSaveGameInfo()
```

**Called by** 2 functions of the game's Blueprints, in `BP_BootCtrl`, `Lv_LevelBoot`.

*From the game's own Blueprints that use it.*

### Check

Tells whether a slot holds a save that can be read.

```lua
smtvv.save_load.Check(ListIndex: integer) -> E_SaveExistsResult
```

| Takes | Type | |
| --- | --- | --- |
| `ListIndex` | integer | the slot |

**Gives** such as `"E_OK"` or `"E_DoesNotExist"`

In the game: `Check(1)` gave `"E_OK"` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `WB_GameOver`, `WB_DebugBattleSaveData`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### CheckAsync

Starts to look in the background whether a slot holds a save.

```lua
smtvv.save_load.CheckAsync(ListIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `ListIndex` | integer | the slot |

**Called by** no Blueprint of the game.

*Read in its code.*

### CheckSystemAsync

Starts to look in the background whether there is a file of the options.

```lua
smtvv.save_load.CheckSystemAsync()
```

**Called by** 3 functions of the game's Blueprints, in `BP_BootCtrl`, `DebugBattleLevel`, `Lv_LevelBoot`.

*From the game's own Blueprints that use it.*

### debugLoadSlot

Loads a save file by its name.

```lua
smtvv.save_load.debugLoadSlot(SaveName: string) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `SaveName` | string | the file's name without its ending |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### debugResaveAll

A help for the makers: loads every save and saves it again.

```lua
smtvv.save_load.debugResaveAll()
```

**Called by** 1 function of the game's Blueprints, in `BP_DebugResaveAll_Game`.

*Read in its code. From the game's own Blueprints that use it.*

### debugSaveExist

Tells whether there is a save file with a name.

```lua
smtvv.save_load.debugSaveExist(SaveName: string) -> E_SaveExistsResult
```

| Takes | Type | |
| --- | --- | --- |
| `SaveName` | string | the file's name without its ending |

**Gives** [E_SaveExistsResult](enums.md#e_saveexistsresult)

**Called by** 2 functions of the game's Blueprints, in `BPL_SaveLoadDebug`.

*Read in its code. From the game's own Blueprints that use it.*

### debugSetClearAlignment

Notes whether an ending was reached.

```lua
smtvv.save_load.debugSetClearAlignment(Alignment: E_ALIGNMENT, flag: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `Alignment` | [E_ALIGNMENT](enums.md#e_alignment) |  |
| `flag` | boolean | true for reached |

**Called by** 1 function of the game's Blueprints, in `BP_DebugSettingCreat`.

*Read in its code. From the game's own Blueprints that use it.*

### debugSetClearRound

Sets how often the game was finished.

```lua
smtvv.save_load.debugSetClearRound(Count: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `Count` | integer | how often |

**Called by** 1 function of the game's Blueprints, in `BP_DebugSettingCreat`.

*Read in its code. From the game's own Blueprints that use it.*

### debugSetGameStartMode

Sets how this game was started (new, Newborn, Reborn, Godborn), with its flag.

```lua
smtvv.save_load.debugSetGameStartMode(startMode: E_GAME_START_MODE)
```

| Takes | Type | |
| --- | --- | --- |
| `startMode` | [E_GAME_START_MODE](enums.md#e_game_start_mode) |  |

**Called by** 1 function of the game's Blueprints, in `BP_DebugSettingCreat`.

*Read in its code. From the game's own Blueprints that use it.*

### Delete

Deletes a slot and waits for it.

```lua
smtvv.save_load.Delete(ListIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `ListIndex` | integer | the slot |

**Gives** whether it worked; on the Switch it gave `false` for a save that was gone afterwards, so ask `Check`

> [!WARNING]
> It does not ask, and the save is gone.

**Called by** 3 functions of the game's Blueprints, in `BP_DebugSysSaveLoad`, `SysMenu_DeleteCtrl`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### DeleteAsync

Starts to delete a slot in the background.

```lua
smtvv.save_load.DeleteAsync(ListIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `ListIndex` | integer | the slot |

**Called by** no Blueprint of the game.

*Read in its code.*

### DeleteLoadAllSaveDataHeaderTask

Clears up after reading what the save window shows.

```lua
smtvv.save_load.DeleteLoadAllSaveDataHeaderTask()
```

**Called by** 2 functions of the game's Blueprints, in `BP_TitleCtrl`, `LV_ActivityTitle`.

*From the game's own Blueprints that use it.*

### GetCheckResult

Tells what the last look in the background found.

```lua
smtvv.save_load.GetCheckResult() -> E_SaveExistsResult
```

**Gives** [E_SaveExistsResult](enums.md#e_saveexistsresult)

In the game: `GetCheckResult()` gave `"E_UnspecifiedError"` on the map and in a battle

**Called by** 3 functions of the game's Blueprints, in `BP_BootCtrl`, `DebugBattleLevel`, `Lv_LevelBoot`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetDeleteResult

Tells whether the last delete in the background worked.

```lua
smtvv.save_load.GetDeleteResult() -> boolean
```

**Gives** boolean

In the game: `GetDeleteResult()` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetLoadAllSaveDataHeaderResult

Tells whether reading what the save window shows worked.

```lua
smtvv.save_load.GetLoadAllSaveDataHeaderResult() -> boolean
```

**Gives** boolean

In the game: `GetLoadAllSaveDataHeaderResult()` gave `true` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_TitleCtrl`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetLoadResult

Tells whether the last load in the background worked.

```lua
smtvv.save_load.GetLoadResult() -> boolean
```

**Gives** boolean

In the game: `GetLoadResult()` gave `true` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_BootCtrl`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetMaxDateTimeSlotIndex

Tells the slot that was saved last.

```lua
smtvv.save_load.GetMaxDateTimeSlotIndex() -> integer
```

**Gives** integer

In the game: `GetMaxDateTimeSlotIndex()` gave `10` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `WB_GameOver`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetMinDateTimeAutoSaveIndex

Tells which of the automatic slots is the oldest and is used next, 0 to 2.

```lua
smtvv.save_load.GetMinDateTimeAutoSaveIndex() -> integer
```

**Gives** integer

In the game: `GetMinDateTimeAutoSaveIndex()` gave `0` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetSaveFileIndex

Tells the slot behind the name of a save file, or -1.

```lua
smtvv.save_load.GetSaveFileIndex(Filename: string) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `Filename` | string | such as "GameSave01" |

**Gives** integer

In the game: `GetSaveFileIndex("test")` gave `-1` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetSaveLoadHeaderDataArray

Lists what the save window shows of every slot, as it was read last.

```lua
smtvv.save_load.GetSaveLoadHeaderDataArray() -> list of SaveLoadHeaderData
```

**Gives** list of [SaveLoadHeaderData](structs.md#saveloadheaderdata)

In the game: `GetSaveLoadHeaderDataArray()` gave `{{m_BattlePartyData = {{m_Id = 370, m_Level = 99}, {m_Id = 195, m_Level = 39}, {m_Id = 411, m_Level = 99}, …` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `BP_DebugSysSaveLoad`, `WB_SampleSaveList`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetSaveResult

Tells whether the last save in the background worked.

```lua
smtvv.save_load.GetSaveResult() -> boolean
```

**Gives** boolean

In the game: `GetSaveResult()` gave `false` on the map and in a battle

**Called by** 4 functions of the game's Blueprints, in `BP_DLCAnnouncer`, `BP_BootCtrl`, `BP_OptionCtrl_2`, `BP_SaveLoadCtrl_2`.

*From the game's own Blueprints that use it. Seen in the running game.*

### isAnySlotSaveData

Tells whether any slot holds a save.

```lua
smtvv.save_load.isAnySlotSaveData() -> boolean
```

**Gives** boolean

In the game: `isAnySlotSaveData()` gave `true` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_TitleCtrl`.

*From the game's own Blueprints that use it. Seen in the running game.*

### IsCompletePrepareGettingSaveName

Always true in the retail game.

```lua
smtvv.save_load.IsCompletePrepareGettingSaveName() -> boolean
```

**Gives** boolean

In the game: `IsCompletePrepareGettingSaveName()` gave `true` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_BootCtrl`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### Load

Loads a slot into the game's data and waits for it.

```lua
smtvv.save_load.Load(ListIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `ListIndex` | integer | the slot |

**Gives** whether it worked

> [!WARNING]
> The game goes on where it is with the data of the save; the load window also takes the player to the right map.

**Called by** 6 functions of the game's Blueprints, among them `BP_EventView_LoadSaveData_Game`, `BP_DebugSysSaveLoad`, `MapCommonCtrl`, `SysMenu_LoadCtrl`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### LoadAllSaveDataHeader

Reads what the save window shows of every slot: names, levels, time, place.

```lua
smtvv.save_load.LoadAllSaveDataHeader(SaveListType: E_SaveListType) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `SaveListType` | [E_SaveListType](enums.md#e_savelisttype) |  |

**Gives** whether it worked

**Called by** 2 functions of the game's Blueprints, in `BP_DebugChangeLocalSaveMode`, `BP_DebugDelete`.

*Read in its code. From the game's own Blueprints that use it.*

### LoadAllSaveDataHeaderAsync

Starts to read what the save window shows of every slot, in the background.

```lua
smtvv.save_load.LoadAllSaveDataHeaderAsync(SaveListType: E_SaveListType)
```

| Takes | Type | |
| --- | --- | --- |
| `SaveListType` | [E_SaveListType](enums.md#e_savelisttype) |  |

**Called by** 7 functions of the game's Blueprints, among them `BP_DebugSysSaveLoad`, `SysMenu_DeleteCtrl`, `SysMenu_LoadCtrl`, `SysMenu_SaveCtrl`.

*From the game's own Blueprints that use it.*

### LoadAsync

Starts to load a slot in the background.

```lua
smtvv.save_load.LoadAsync(ListIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `ListIndex` | integer | the slot |

**Called by** no Blueprint of the game.

*Read in its code.*

### LoadSystemAsync

Starts to load the options in the background.

```lua
smtvv.save_load.LoadSystemAsync()
```

**Called by** 3 functions of the game's Blueprints, in `BP_BootCtrl`, `DebugBattleLevel`, `Lv_LevelBoot`.

*From the game's own Blueprints that use it.*

### Save

Saves the game to a slot and waits for it.

```lua
smtvv.save_load.Save(ListIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `ListIndex` | integer | the slot |

**Gives** whether it worked

> [!WARNING]
> It overwrites the slot without asking. It leaves out the place and the language, which the save window adds: the load window shows a wrong place and has the player enter a new name before it loads, as after a change of language.

**Called by** 5 functions of the game's Blueprints, in `BP_DebugDLC_ClearAllSaveFlag`, `BP_DebugDefeatedLuciferFlag`, `BP_DebugSysSaveLoad`, `SysMenu_SaveCtrl`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### SaveAsync

Starts to save the game to a slot in the background.

```lua
smtvv.save_load.SaveAsync(ListIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `ListIndex` | integer | the slot |

> [!WARNING]
> It overwrites the slot without asking. It leaves out the place and the language, which the save window adds: the load window shows a wrong place and has the player enter a new name before it loads, as after a change of language.

**Called by** no Blueprint of the game.

*Read in its code.*

### SaveLoadAsyncTaskDelete

Clears up after a save, load or look in the background.

```lua
smtvv.save_load.SaveLoadAsyncTaskDelete()
```

**Called by** 4 functions of the game's Blueprints, in `BP_DLCAnnouncer`, `BP_BootCtrl`, `BP_OptionCtrl_2`, `BP_SaveLoadCtrl_2`.

*From the game's own Blueprints that use it.*

### SaveSystemAsync

Starts to save the options in the background.

```lua
smtvv.save_load.SaveSystemAsync()
```

**Called by** 5 functions of the game's Blueprints, among them `BP_DLCAnnouncer`, `BP_BootCtrl`, `BP_OptionCtrl_2`, `BP_SaveLoadCtrl_2`.

*From the game's own Blueprints that use it.*

### WaitCheckAsync

Tells whether looking in the background is done.

```lua
smtvv.save_load.WaitCheckAsync() -> boolean
```

**Gives** boolean

**Called by** 3 functions of the game's Blueprints, in `BP_BootCtrl`, `DebugBattleLevel`, `Lv_LevelBoot`.

**See** [`GetCheckResult`](#getcheckresult)

*Read in its code. From the game's own Blueprints that use it.*

### WaitDeleteAsync

Tells whether deleting in the background is done.

```lua
smtvv.save_load.WaitDeleteAsync() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### WaitLoadAllSaveDataHeaderAsync

Tells whether reading what the save window shows is done.

```lua
smtvv.save_load.WaitLoadAllSaveDataHeaderAsync() -> boolean
```

**Gives** boolean

**Called by** 7 functions of the game's Blueprints, among them `BP_DebugSysSaveLoad`, `SysMenu_DeleteCtrl`, `SysMenu_LoadCtrl`, `SysMenu_SaveCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### WaitLoadAsync

Tells whether loading in the background is done.

```lua
smtvv.save_load.WaitLoadAsync() -> boolean
```

**Gives** boolean

**Called by** 3 functions of the game's Blueprints, in `BP_BootCtrl`, `DebugBattleLevel`, `Lv_LevelBoot`.

**See** [`GetLoadResult`](#getloadresult)

*Read in its code. From the game's own Blueprints that use it.*

### WaitSaveAsync

Tells whether saving in the background is done.

```lua
smtvv.save_load.WaitSaveAsync() -> boolean
```

**Gives** boolean

**Called by** 5 functions of the game's Blueprints, among them `BP_DLCAnnouncer`, `BP_BootCtrl`, `BP_OptionCtrl_2`, `BP_SaveLoadCtrl_2`.

**See** [`GetSaveResult`](#getsaveresult)

*From the game's own Blueprints that use it.*
