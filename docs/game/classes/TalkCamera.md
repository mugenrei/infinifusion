# The camera of a talk

`/Script/Project.TalkCamera`, a kind of `CameraActor`.

How the camera stands when somebody speaks to a demon: tables with a distance, a height and an angle for low, middle and tall demons. The Blueprint is `BP_TalkCamera_C`.

| Function | What it does |
| --- | --- |
| [`CalcUniqueSkillCamera`](#calcuniqueskillcamera) | Works out where the camera stands for a demon that shows its own skill. |
| [`GetCameraTableData`](#getcameratabledata) | Gives a line of the table. |
| [`GetCameraTableDataType`](#getcameratabledatatype) | Tells whom a line looks at: your side, the demon, or your side close by. |
| [`GetCameraTableModelHide`](#getcameratablemodelhide) | Tells who is hidden in a line. |
| [`GetMythFriendUpParam`](#getmythfriendupparam) | Gives the settings of a line for a close look at your side. |
| [`MakeUpCameraTable`](#makeupcameratable) | Reads the tables. |
| [`PrintOffsetCameraTable`](#printoffsetcameratable) | A help for the makers: prints a line of the table. |
| [`SetOffset`](#setoffset) | Adds something to all of them. |
| [`UpdateParam`](#updateparam) | Takes the settings for a demon's height; between two heights it mixes them. |
| [`UpdateTableParam`](#updatetableparam) | Takes the settings of a line. |

### CalcUniqueSkillCamera

Works out where the camera stands for a demon that shows its own skill.

```lua
CalcUniqueSkillCamera(DataTable: DataTable, UniqueSkillDevilId: integer, TargetHeight: number) -> OutLocation: Vector, OutRotation: Vector
```

| Takes | Type | |
| --- | --- | --- |
| `DataTable` | DataTable | the table with those |
| `UniqueSkillDevilId` | integer | the demon |
| `TargetHeight` | number | how tall it is |

**Gives** the place and the direction

**Called by** 1 function of the game's Blueprints, in `BP_TalkCamera`.

*Read in its code. From the game's own Blueprints that use it.*

### GetCameraTableData

Gives a line of the table.

```lua
GetCameraTableData(tableIndex: integer) -> TalkCameraParam
```

| Takes | Type | |
| --- | --- | --- |
| `tableIndex` | integer | the line |

**Gives** [TalkCameraParam](../structs.md#talkcameraparam)

**Called by** 1 function of the game's Blueprints, in `BP_TalkCamera`.

*Read in its code. From the game's own Blueprints that use it.*

### GetCameraTableDataType

Tells whom a line looks at: your side, the demon, or your side close by.

```lua
GetCameraTableDataType(tableIndex: integer) -> E_TALK_CAMERA_DATA_TYPE
```

| Takes | Type | |
| --- | --- | --- |
| `tableIndex` | integer | the line |

**Gives** [E_TALK_CAMERA_DATA_TYPE](../enums.md#e_talk_camera_data_type)

**Called by** 1 function of the game's Blueprints, in `BP_TalkCamera`.

*Read in its code. From the game's own Blueprints that use it.*

### GetCameraTableModelHide

Tells who is hidden in a line.

```lua
GetCameraTableModelHide(tableIndex: integer) -> E_TALK_CAMERA_MODEL_HIDE
```

| Takes | Type | |
| --- | --- | --- |
| `tableIndex` | integer | the line |

**Gives** [E_TALK_CAMERA_MODEL_HIDE](../enums.md#e_talk_camera_model_hide)

**Called by** 1 function of the game's Blueprints, in `BP_TalkCamera`.

*Read in its code. From the game's own Blueprints that use it.*

### GetMythFriendUpParam

Gives the settings of a line for a close look at your side.

```lua
GetMythFriendUpParam(tableIndex: integer) -> TalkCameraParam
```

| Takes | Type | |
| --- | --- | --- |
| `tableIndex` | integer | the line |

**Gives** [TalkCameraParam](../structs.md#talkcameraparam)

**Called by** 1 function of the game's Blueprints, in `BP_TalkCamera`.

*Read in its code. From the game's own Blueprints that use it.*

### MakeUpCameraTable

Reads the tables.

```lua
MakeUpCameraTable(pObject: Object)
```

| Takes | Type | |
| --- | --- | --- |
| `pObject` | Object | the table's file |

**Called by** 2 functions of the game's Blueprints, in `BP_TalkCtrl`, `BP_GardenTalkArea`.

*From the game's own Blueprints that use it.*

### PrintOffsetCameraTable

A help for the makers: prints a line of the table.

```lua
PrintOffsetCameraTable(tableIndex: integer, DebugDataType: E_TALK_CAMERA_DATA_TYPE, DebugModelHide: E_TALK_CAMERA_MODEL_HIDE)
```

| Takes | Type | |
| --- | --- | --- |
| `tableIndex` | integer | the line |
| `DebugDataType` | [E_TALK_CAMERA_DATA_TYPE](../enums.md#e_talk_camera_data_type) | whom it looks at |
| `DebugModelHide` | [E_TALK_CAMERA_MODEL_HIDE](../enums.md#e_talk_camera_model_hide) | who is hidden |

**Called by** 1 function of the game's Blueprints, in `BP_TalkCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetOffset

Adds something to all of them.

```lua
SetOffset(Offset: TalkCameraParam)
```

| Takes | Type | |
| --- | --- | --- |
| `Offset` | [TalkCameraParam](../structs.md#talkcameraparam) | what to add |

**Called by** 2 functions of the game's Blueprints, in `BP_TalkCamera`.

*Read in its code. From the game's own Blueprints that use it.*

### UpdateParam

Takes the settings for a demon's height; between two heights it mixes them.

```lua
UpdateParam(TargetHeight: number)
```

| Takes | Type | |
| --- | --- | --- |
| `TargetHeight` | number | how tall it is |

**Called by** 3 functions of the game's Blueprints, in `BP_TalkCamera`.

*Read in its code. From the game's own Blueprints that use it.*

### UpdateTableParam

Takes the settings of a line.

```lua
UpdateTableParam(tableIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `tableIndex` | integer | the line |

**Called by** 1 function of the game's Blueprints, in `BP_TalkCamera`.

*Read in its code. From the game's own Blueprints that use it.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `ParamFinal` | [TalkCameraParam](../structs.md#talkcameraparam) | how the camera stands now | `BP_TalkCamera` |
| `ParamTable` | [TalkCameraParam](../structs.md#talkcameraparam) | what the running camera asks for | `BP_TalkCamera` |
| `ParamInterpolated` | [TalkCameraParam](../structs.md#talkcameraparam) | that, for a demon of this size |  |
| `Params` | [TalkCameraParam](../structs.md#talkcameraparam) | the same camera for a small, middle and large demon |  |
| `ParamM` | [TalkCameraParam](../structs.md#talkcameraparam) | the same camera for a small, middle and large demon |  |
| `ParamL` | [TalkCameraParam](../structs.md#talkcameraparam) | the same camera for a small, middle and large demon |  |
| `ParamOffset` | [TalkCameraParam](../structs.md#talkcameraparam) | what is added for this demon |  |
| `TableArray` | list of [TalkCameraParam](../structs.md#talkcameraparam) | all cameras of the talk |  |
