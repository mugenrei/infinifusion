# A room that turns

`/Script/Project.DG_RoomRotator`, a kind of `Actor`.

A cube of a dungeon that a switch turns by a quarter, with everything in it. How it stands is kept in the save, as two numbers: how often it was turned around either axis. The Blueprint is `BP_DG_RoomRotator_C`.

| Function | What it does |
| --- | --- |
| [`ApplyGameData`](#applygamedata) | Turns it to how the save has it, at once. |
| [`CollectObjects`](#collectobjects) | Finds what stands in it. |
| [`CollectStaticMeshActors`](#collectstaticmeshactors) | Finds its walls. |
| [`ForceFinishRotate`](#forcefinishrotate) | Ends it at once. |
| [`GetDataId`](#getdataid) | Gives its number in the save. |
| [`GetEventFlagName`](#geteventflagname) | Gives the name of that flag. |
| [`GetEventFlagValue`](#geteventflagvalue) | Gives the number of its flag, 5301 to 5309. |
| [`GetRotateCountX`](#getrotatecountx) | Gives how often it was turned around one axis. |
| [`GetRotateCountY`](#getrotatecounty) | Gives how often it was turned around the other. |
| [`GetRotateRate`](#getrotaterate) | Gives how far it has turned, 0 to 1. |
| [`IsInOriginalState`](#isinoriginalstate) | Tells whether it stands as in the beginning. |
| [`RegisterDynamicActors`](#registerdynamicactors) | Notes what moves with it, such as the player. |
| [`RemoveAllObjects`](#removeallobjects) | Forgets what stands in it. |
| [`RemoveAllStaticMesh`](#removeallstaticmesh) | Forgets its walls. |
| [`RemoveDynamicActors`](#removedynamicactors) | Lets those go. |
| [`SetRotateCountX`](#setrotatecountx) | Sets how often it was turned around one axis. |
| [`SetRotateCountY`](#setrotatecounty) | Sets how often it was turned around the other. |
| [`StartRotate`](#startrotate) | Starts to turn it. |
| [`UpdateHitBox`](#updatehitbox) | Fits the box around it. |
| [`UpdateRotate`](#updaterotate) | Turns it further. |

### ApplyGameData

Turns it to how the save has it, at once.

```lua
ApplyGameData(bDoStaticMesh: boolean, bDoObject: boolean, bDoPhysics: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `bDoStaticMesh` | boolean | true for the walls |
| `bDoObject` | boolean | true for what stands in it |
| `bDoPhysics` | boolean | true so that things bump into it afterwards |

**Called by** 2 functions of the game's Blueprints, in `BP_DG_RoomRotator`, `BP_Traport`.

*Read in its code. From the game's own Blueprints that use it.*

### CollectObjects

Finds what stands in it.

```lua
CollectObjects()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### CollectStaticMeshActors

Finds its walls.

```lua
CollectStaticMeshActors()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### ForceFinishRotate

Ends it at once.

```lua
ForceFinishRotate()
```

**Called by** 2 functions of the game's Blueprints, in `BP_DG_RotateSwitch`.

*Read in its code. From the game's own Blueprints that use it.*

### GetDataId

Gives its number in the save.

```lua
GetDataId() -> integer
```

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### GetEventFlagName

Gives the name of that flag.

```lua
GetEventFlagName() -> name
```

**Gives** name

**Called by** 3 functions of the game's Blueprints, in `BP_DG_RotateSwitch`, `Gimic_Chest_Base`, `BP_wheel_gateA`.

*Read in its code. From the game's own Blueprints that use it.*

### GetEventFlagValue

Gives the number of its flag, 5301 to 5309.

```lua
GetEventFlagValue() -> integer
```

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### GetRotateCountX

Gives how often it was turned around one axis.

```lua
GetRotateCountX() -> integer
```

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### GetRotateCountY

Gives how often it was turned around the other.

```lua
GetRotateCountY() -> integer
```

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### GetRotateRate

Gives how far it has turned, 0 to 1.

```lua
GetRotateRate() -> number
```

**Gives** number

**Called by** 1 function of the game's Blueprints, in `BP_DG_RotateSwitch`.

*Read in its code. From the game's own Blueprints that use it.*

### IsInOriginalState

Tells whether it stands as in the beginning.

```lua
IsInOriginalState() -> boolean
```

**Gives** boolean

**Called by** 3 functions of the game's Blueprints, in `Gimic_Chest_Base`, `BP_wheel_gateA`, `BP_wheel_gateA_static`.

*Read in its code. From the game's own Blueprints that use it.*

### RegisterDynamicActors

Notes what moves with it, such as the player.

```lua
RegisterDynamicActors(dynamicActors: list of Actor)
```

| Takes | Type | |
| --- | --- | --- |
| `dynamicActors` | list of Actor | the actors |

**Called by** 1 function of the game's Blueprints, in `BP_DG_RoomRotator`.

*Read in its code. From the game's own Blueprints that use it.*

### RemoveAllObjects

Forgets what stands in it.

```lua
RemoveAllObjects()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### RemoveAllStaticMesh

Forgets its walls.

```lua
RemoveAllStaticMesh()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### RemoveDynamicActors

Lets those go.

```lua
RemoveDynamicActors()
```

**Called by** 1 function of the game's Blueprints, in `BP_DG_RoomRotator`.

*Read in its code. From the game's own Blueprints that use it.*

### SetRotateCountX

Sets how often it was turned around one axis.

```lua
SetRotateCountX(Count: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `Count` | integer | how often |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetRotateCountY

Sets how often it was turned around the other.

```lua
SetRotateCountY(Count: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `Count` | integer | how often |

**Called by** no Blueprint of the game.

*Read in its code.*

### StartRotate

Starts to turn it.

```lua
StartRotate()
```

**Called by** 1 function of the game's Blueprints, in `BP_DG_RoomRotator`.

*Read in its code. From the game's own Blueprints that use it.*

### UpdateHitBox

Fits the box around it.

```lua
UpdateHitBox()
```

**Called by** 1 function of the game's Blueprints, in `BP_DG_RoomRotator`.

*Read in its code. From the game's own Blueprints that use it.*

### UpdateRotate

Turns it further.

```lua
UpdateRotate(DeltaSeconds: number)
```

| Takes | Type | |
| --- | --- | --- |
| `DeltaSeconds` | number | seconds since the last picture |

**Called by** 1 function of the game's Blueprints, in `BP_DG_RoomRotator`.

*Read in its code. From the game's own Blueprints that use it.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `StaticMeshList` | list of StaticMeshActor | what turns with the room: meshes, actors that belong to it, and actors that are in it now |  |
| `ObjectList` | list of Actor | what turns with the room: meshes, actors that belong to it, and actors that are in it now | `BP_DG_RoomRotator` |
| `DynamicActorList` | list of [DG_RoomRotatorDynamicActor](../structs.md#dg_roomrotatordynamicactor) | what turns with the room: meshes, actors that belong to it, and actors that are in it now |  |
| `RotateDirection` | [E_DG_ROOM_ROTATOR_STATE](../enums.md#e_dg_room_rotator_state) | around which axis it turns |  |
| `AreaId` | integer | its number on the map |  |
| `DataId` | integer | its number on the map |  |
| `RotateState` | [E_DG_ROOM_ROTATOR_STATE](../enums.md#e_dg_room_rotator_state) | the axis it turns around now; `E_NONE` at rest | `BP_DG_RoomRotator` |
| `HitSize` | [Vector](../engine/values.md#vector) | how large the box is that finds what is in the room, and the box |  |
| `RotateSecondsDuration` | number | how long a turn takes, in seconds |  |
| `HitBox` | BoxComponent | how large the box is that finds what is in the room, and the box |  |
| `RotateAngleNow` | [Vector](../engine/values.md#vector) | the angle now, at the start and at the end of the turn |  |
| `RotateAngleStart` | [Vector](../engine/values.md#vector) | the angle now, at the start and at the end of the turn |  |
| `RotateAngleTarget` | [Vector](../engine/values.md#vector) | the angle now, at the start and at the end of the turn |  |
| `RotateAngleOffsetNow` | [Vector](../engine/values.md#vector) | how far it has turned, and how far it will | `BP_DG_RotateSwitch` |
| `RotateAngleOffsetTarget` | [Vector](../engine/values.md#vector) | how far it has turned, and how far it will |  |
| `RotateCurve` | CurveFloat | how the turn goes over its time |  |
