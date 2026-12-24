# Add-ons and what the game does with them

`smtvv.dlc_check`, the game's `BPL_DlcCheck`, a Blueprint the game loads when it needs it.

Looks which add-ons are there, sets their event flags and tells the player. A Blueprint. For the add-ons themselves see [`download_content`](download_content.md).

| Function | What it does |
| --- | --- |
| [`BPL_DlcAnnouncer_GetDelegateCheckActor`](#bpl_dlcannouncer_getdelegatecheckactor) | Gives the object that tells when this is over. |
| [`BPL_DlcAnnouncer_IsActiveAnnounceTask`](#bpl_dlcannouncer_isactiveannouncetask) | Tells whether the player is being told right now. |
| [`BPL_DlcAnnouncer_StartTask_DlcReflectAndAnnounce`](#bpl_dlcannouncer_starttask_dlcreflectandannounce) | Looks for add-ons again and tells the player what is new or gone. |
| [`BPL_DlcAnnouncer_StartTask_OnlyAnnounce`](#bpl_dlcannouncer_starttask_onlyannounce) | Tells the player what is new or gone. |
| [`BPL_DlcAnnouncer_StartTask_OnlyDlcReflect`](#bpl_dlcannouncer_starttask_onlydlcreflect) | Looks for add-ons again and tells the player nothing. |
| [`GetDlcCheck`](#getdlccheck) | Gives the game's table of add-ons, a `DlcTableData`. |
| [`UpdateDlcEventFlag`](#updatedlceventflag) | Sets the event flag of every add-on by whether it is there. |

### BPL_DlcAnnouncer_GetDelegateCheckActor

Gives the object that tells when this is over.

```lua
smtvv.dlc_check.BPL_DlcAnnouncer_GetDelegateCheckActor() -> OutActor: BP_DLCAnnouncer_DelegateChecker_C
```

**Gives** `OutActor` (BP_DLCAnnouncer_DelegateChecker_C)

**Called by** 4 functions of the game's Blueprints, in `BP_BootCtrl`, `BP_DifficulitySelectCtrl_2`, `BP_OptionCtrl_2`, `BP_SaveLoadCtrl_2`.

*From the game's own Blueprints that use it. Seen in the running game.*

### BPL_DlcAnnouncer_IsActiveAnnounceTask

Tells whether the player is being told right now.

```lua
smtvv.dlc_check.BPL_DlcAnnouncer_IsActiveAnnounceTask() -> IsActiveTask: boolean
```

**Gives** `IsActiveTask` (boolean)

In the game: `BPL_DlcAnnouncer_IsActiveAnnounceTask()` gave `false` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `MEC_Ryuketsu`.

*From the game's own Blueprints that use it. Seen in the running game.*

### BPL_DlcAnnouncer_StartTask_DlcReflectAndAnnounce

Looks for add-ons again and tells the player what is new or gone.

```lua
smtvv.dlc_check.BPL_DlcAnnouncer_StartTask_DlcReflectAndAnnounce(IsBoot: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `IsBoot` | boolean | true while the game starts |

**Called by** 3 functions of the game's Blueprints, in `BP_DebugDLC_StartAnnounceTask`, `MEC_Ryuketsu`, `BP_BootCtrl`.

*From the game's own Blueprints that use it.*

### BPL_DlcAnnouncer_StartTask_OnlyAnnounce

Tells the player what is new or gone.

```lua
smtvv.dlc_check.BPL_DlcAnnouncer_StartTask_OnlyAnnounce()
```

**Called by** 3 functions of the game's Blueprints, in `BP_DifficulitySelectCtrl_2`, `BP_OptionCtrl_2`, `BP_SaveLoadCtrl_2`.

*From the game's own Blueprints that use it.*

### BPL_DlcAnnouncer_StartTask_OnlyDlcReflect

Looks for add-ons again and tells the player nothing.

```lua
smtvv.dlc_check.BPL_DlcAnnouncer_StartTask_OnlyDlcReflect(IsBoot: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `IsBoot` | boolean | true while the game starts |

**Called by** 3 functions of the game's Blueprints, in `BP_DifficulitySelectCtrl_2`, `BP_OptionCtrl_2`, `BP_SaveLoadCtrl_2`.

*From the game's own Blueprints that use it.*

### GetDlcCheck

Gives the game's table of add-ons, a `DlcTableData`.

```lua
smtvv.dlc_check.GetDlcCheck() -> output: DlcTableData
```

**Gives** `output` (DlcTableData)

In the game: `GetDlcCheck()` gave `"/Game/Blueprints/DLC/DlcTable.DlcTable"` on the map and in a battle

**Called by** 17 functions of the game's Blueprints, among them `BPL_DlcCheck`, `BP_DLCAnnouncer`, `BPL_DebugDLC`, `BP_DebugDLC_ClearAllSaveFlag`.

*From the game's own Blueprints that use it. Seen in the running game.*

### UpdateDlcEventFlag

Sets the event flag of every add-on by whether it is there.

```lua
smtvv.dlc_check.UpdateDlcEventFlag()
```

**Called by** 5 functions of the game's Blueprints, in `BP_DLCAnnouncer`, `MapCommonCtrl`, `BP_SaveLoadCtrl_2`, `LV_Title`.

*From the game's own Blueprints that use it.*
