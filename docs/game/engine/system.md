# Loading, waiting and console commands

What every program needs, under `unreal.system`, and what a Blueprint needs and a script does otherwise.

```lua
-- Loads a class the map does not have yet.
local done
infinifusion.tick.on(function()
    if done or not unreal.gameplay_statics.GetPlayerPawn(0) then return end
    done = true
    infinifusion.log(unreal.system.LoadClassAsset_Blocking("/Game/Blueprints/Character/Devil/Dev025/Dev025.Dev025_C"))
end)
```

## KismetSystemLibrary

The system library, `unreal.system`. [All its 250 functions](all/Engine.md#kismetsystemlibrary). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Kismet/UKismetSystemLibrary?application_version=4.27).

The functions that look along a line are on the page [what is where](collision.md).

### Loading

| Function | What it does | Used |
| --- | --- | ---: |
| `LoadAsset_Blocking(Asset: Object) -> Object`<br>`LoadClassAsset_Blocking(AssetClass: class of Object) -> class of Object` | Loads an asset or a class now and gives its path, or `nil` when there is none. The game stands still for so long, so load large things while the screen is dark. Unreal lets it go again when nothing uses it. | 17 |
| `LoadAsset(Asset: Object, OnLoaded: function, LatentInfo: LatentActionInfo)`<br>`LoadAssetClass(AssetClass: class of Object, OnLoaded: function, LatentInfo: LatentActionInfo)` | The same without standing still. They tell a Blueprint when it is done, which a script cannot be told. | 629 |
| `UnloadPrimaryAsset(PrimaryAssetId: PrimaryAssetId)`<br>`UnloadPrimaryAssetList(PrimaryAssetIdList: list of PrimaryAssetId)` | Lets go of assets the game loaded by name in groups. | 1 |
| `IsValidPrimaryAssetId(PrimaryAssetId: PrimaryAssetId) -> boolean` | Whether such a name is one. | 3 |
| `IsValidSoftObjectReference(SoftObjectReference: Object) -> boolean`<br>`IsValidSoftClassReference(SoftClassReference: class of Object) -> boolean` | Whether a reference names something at all. It does not have to be loaded. | 19 |
| `Conv_SoftObjectReferenceToString(SoftObjectReference: Object) -> string`<br>`Conv_SoftClassReferenceToString(SoftClassReference: class of Object) -> string` | The path in a reference. In a script a reference is its path already. | 10 |
| `Conv_SoftObjectReferenceToObject(SoftObject: Object) -> Object`<br>`Conv_SoftClassReferenceToClass(SoftClass: class of Object) -> class of Object` | What it names, if that is loaded. | 51 |
| `EqualEqual_SoftClassReference(A: class of Object, B: class of Object) -> boolean` | Whether two name the same class: `a == b`. | 1 |

### Objects

| Function | What it does | Used |
| --- | --- | ---: |
| `IsValid(Object: Object) -> boolean`<br>`IsValidClass(Class: class of Object) -> boolean` | Whether there is an object, or a class. A script gets `nil` when there is none. | 3034 |
| `GetObjectName(Object: Object) -> string`<br>`GetDisplayName(Object: Object) -> string` | Its name without its path. | 187 |
| `GetClassDisplayName(Class: class of Object) -> string` | The name of a class without its path. | 6 |
| `Conv_InterfaceToObject(Interface: Interface) -> Object` | The object behind an interface. A script has only the object. | 25 |

### Waiting
Unreal's waiting functions go on in a Blueprint. In a script they come back at once and nothing waits; count the seconds of a tick:

```lua
local seconds = 0
infinifusion.tick.on(function(frame)
    seconds = seconds + frame.seconds
    if seconds < 5 then return end
    seconds = 0
    infinifusion.log("five seconds later")
end)
```

| Function | What it does | Used |
| --- | --- | ---: |
| `Delay(Duration: number, LatentInfo: LatentActionInfo)`<br>`RetriggerableDelay(Duration: number, LatentInfo: LatentActionInfo)` | Waits, in a Blueprint. The second begins again when it is asked once more. | 1006 |
| `K2_SetTimerDelegate(Delegate: function, Time: number, bLooping: boolean, InitialStartDelay: number, InitialStartDelayVariance: number) -> TimerHandle` | Calls a Blueprint's function after a time, or again and again. | 40 |
| `GetGameTimeInSeconds() -> number` | Seconds since the map began, without pauses. | 9 |
| `GetFrameCount() -> integer` | How many frames the game has painted. | 1 |

### Console commands

| Function | What it does | Used |
| --- | --- | ---: |
| `ExecuteConsoleCommand(Command: string, SpecificPlayer: PlayerController)` | Runs a command, such as `"Shot showui"`, which saves a picture of the screen into the game's `Saved/Screenshots`. The finished game does not have all of Unreal's commands. For a setting such as `r.ScreenPercentage` take [`unreal.console_variable`](../../REFERENCE.md#unrealconsole_variable), which puts it back. | 76 |
| `GetConsoleVariableFloatValue(VariableName: string) -> number`<br>`GetConsoleVariableIntValue(VariableName: string) -> integer` | What such a setting is. 0 when there is none with this name. | 10 |

### The game

| Function | What it does | Used |
| --- | --- | ---: |
| `QuitGame(SpecificPlayer: PlayerController, QuitPreference: EQuitPreference, bIgnorePlatformRestrictions: boolean)` | Ends the game. Nothing is saved. | 2 |
| `GetProjectSavedDirectory() -> string` | The folder of the game's settings and pictures. | 2 |

### Nothing happens

| Function | What it does | Used |
| --- | --- | ---: |
| `PrintString(inString: string, bPrintToScreen: boolean, bPrintToLog: boolean, TextColor: LinearColor, Duration: number)`<br>`PrintText(InText: text, bPrintToScreen: boolean, bPrintToLog: boolean, TextColor: LinearColor, Duration: number)`<br>`PrintWarning(inString: string)` | Write onto the screen while the game is being made. The finished game does nothing. A script writes with `infinifusion.log`. | 749 |
| `DrawDebugLine(LineStart: Vector, LineEnd: Vector, LineColor: LinearColor, Duration: number, Thickness: number)`<br>`DrawDebugBox`<br>`DrawDebugSphere`<br>`DrawDebugCapsule`<br>`DrawDebugCylinder`<br>`DrawDebugString` | Draw lines and texts into the map while the game is being made. The finished game does nothing. | 10 |
| `BeginTransaction(Context: string, Description: text, PrimaryObject: Object) -> integer`<br>`EndTransaction() -> integer`<br>`TransactObject(Object: Object)` | The editor's undo. The finished game does nothing. | 2 |

### Values

| Function | What it does | Used |
| --- | --- | ---: |
| `MakeLiteralInt(Value: integer) -> integer`<br>`MakeLiteralFloat(Value: number) -> number`<br>`MakeLiteralBool(Value: boolean) -> boolean`<br>`MakeLiteralByte(Value: integer) -> integer`<br>`MakeLiteralName(Value: name) -> name`<br>`MakeLiteralString(Value: string) -> string`<br>`MakeLiteralText(Value: text) -> text` | Give back what they get. | 384 |
| `SetBoolPropertyByName`, `SetBytePropertyByName`, `SetIntPropertyByName`, `SetFloatPropertyByName`, `SetNamePropertyByName`, `SetStringPropertyByName`, `SetTextPropertyByName`, `SetVectorPropertyByName`, `SetRotatorPropertyByName`, `SetTransformPropertyByName`, `SetObjectPropertyByName`, `SetClassPropertyByName`, `SetInterfacePropertyByName` | Set a value of an object by its name. The compiler of Blueprints writes these calls when it makes a new actor. A script uses [`unreal.object`](../../REFERENCE.md#unrealobject), which puts it back. | 611 |
| `SetStructurePropertyByName(Object: Object, PropertyName: name, Value: GenericStruct)` | The same for a value with several parts. Not for a script: it takes a value of any type. | 53 |

Values: [`EQuitPreference`](values.md#equitpreference), [`GenericStruct`](values.md#genericstruct), [`LatentActionInfo`](values.md#latentactioninfo), [`LinearColor`](values.md#linearcolor), [`PrimaryAssetId`](values.md#primaryassetid), [`Rotator`](values.md#rotator), [`TimerHandle`](values.md#timerhandle), [`Transform`](values.md#transform), [`Vector`](values.md#vector).

## KismetNodeHelperLibrary

Names of choices, `unreal.node_helper`. [All its 13 functions](all/Engine.md#kismetnodehelperlibrary). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Kismet/UKismetNodeHelperLibrary?application_version=4.27).

A script gives and gets such values by name already.

| Function | What it does | Used |
| --- | --- | ---: |
| `GetEnumeratorName(Enum: Enum, EnumeratorValue: integer) -> name` | The name of a number in a set of names, with the set before it: `E_BAD_STATUS::E_BAD_STATUS_DEAD`. | 4 |
| `GetEnumeratorUserFriendlyName(Enum: Enum, EnumeratorValue: integer) -> string` | The name alone. | 73 |
| `GetEnumeratorValueFromIndex(Enum: Enum, EnumeratorIndex: integer) -> integer` | The number of the first, second, … of them, counted from 0. | 19 |
| `GetValidValue(Enum: Enum, EnumeratorValue: integer) -> integer` | The number itself if it belongs to the set, otherwise the last one of it. | 118 |
| `MarkBit(Index: integer) -> Data: integer`<br>`ClearAllBits() -> Data: integer`<br>`HasUnmarkedBit(Data: integer, NumBits: integer) -> boolean`<br>`GetUnmarkedBit(Data: integer, StartIdx: integer, NumBits: integer, bRandom: boolean) -> integer` | What a Blueprint uses to choose each way once before one comes again. | 5 |

## DataTableFunctionLibrary

Tables, `unreal.data_table_library`. [All its 5 functions](all/Engine.md#datatablefunctionlibrary). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Kismet/UDataTableFunctionLibrary?application_version=4.27).

To change a row, take [`unreal.data_table`](../../REFERENCE.md#unrealdata_table).

| Function | What it does | Used |
| --- | --- | ---: |
| `GetDataTableRowNames(Table: DataTable) -> OutRowNames: list of name` | The names of all rows. | 137 |
| `GetDataTableRowFromName(Table: DataTable, RowName: name) -> boolean, OutRow: TableRowBase` | One row. Not for a script: it gives a value of any type. | 285 |

Values: [`TableRowBase`](values.md#tablerowbase).

## AssetRegistryHelpers

The list of all assets. [All its 13 functions](all/AssetRegistry.md#assetregistryhelpers). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AssetRegistry/AssetRegistry/UAssetRegistryHelpers?application_version=4.27).

| Function | What it does | Used |
| --- | --- | ---: |
| `GetAssetRegistry() -> Interface` | The list itself, for the functions below. | 2 |
| `GetAsset(InAssetData: AssetData) -> Object` | Loads what an entry of the list names. | 1 |

Values: [`AssetData`](values.md#assetdata).

## AssetRegistry

The list of all assets. [All its 20 functions](all/AssetRegistry.md#assetregistry). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/AssetRegistry/AssetRegistry/UAssetRegistry?application_version=4.27).

| Function | What it does | Used |
| --- | --- | ---: |
| `GetAssetsByClass(ClassName: name, bSearchSubClasses: boolean) -> boolean, OutAssetData: list of AssetData` | All entries of one class, such as `CharaMotionTable`, loaded or not. | 1 |
| `GetSubPaths(InBasePath: string, bInRecurse: boolean) -> OutPathList: list of string` | The folders below a folder. | 1 |
| `IsLoadingAssets() -> boolean` | Whether the list is still being read. | 1 |

Values: [`AssetData`](values.md#assetdata).

## AsyncActionLoadPrimaryAsset

Loading a group. [What it takes and gives](all/Engine.md#asyncactionloadprimaryasset). It has the functions of [`BlueprintAsyncActionBase`](system.md#blueprintasyncactionbase) too.

| Function | What it does | Used |
| --- | --- | ---: |
| `AsyncLoadPrimaryAsset(PrimaryAsset: PrimaryAssetId, LoadBundles: list of name) -> AsyncActionLoadPrimaryAsset` | Loads an asset with what belongs to it, without standing still. `Activate` starts it. | 1 |

Values: [`PrimaryAssetId`](values.md#primaryassetid).

## AsyncActionLoadPrimaryAssetList

Loading several groups. [What it takes and gives](all/Engine.md#asyncactionloadprimaryassetlist). It has the functions of [`BlueprintAsyncActionBase`](system.md#blueprintasyncactionbase) too.

| Function | What it does | Used |
| --- | --- | ---: |
| `AsyncLoadPrimaryAssetList(PrimaryAssetList: list of PrimaryAssetId, LoadBundles: list of name) -> AsyncActionLoadPrimaryAssetList` | The same for a list. | 1 |

Values: [`PrimaryAssetId`](values.md#primaryassetid).

## BlueprintAsyncActionBase

Work that takes some frames. [What it takes and gives](all/Engine.md#blueprintasyncactionbase). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Kismet/UBlueprintAsyncActionBase?application_version=4.27).

| Function | What it does | Used |
| --- | --- | ---: |
| `Activate()` | Starts it. | 2 |

## SkeletalMesh

A mesh with bones, as an asset. [All its 24 functions](all/Engine.md#skeletalmesh). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Engine/USkeletalMesh?application_version=4.27).

| Function | What it does | Used |
| --- | --- | ---: |
| `GetMaterials() -> list of SkeletalMaterial` | Its own materials, with the names of its parts. | 2 |
| `GetPhysicsAsset() -> PhysicsAsset` | The shapes its bones have for falling and being hit. | 1 |

Values: [`SkeletalMaterial`](values.md#skeletalmaterial).

## NetPushModelHelpers

Play over a network, `unreal.net_push_model_helpers`. [All its 2 functions](all/Engine.md#netpushmodelhelpers). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Net/UNetPushModelHelpers?application_version=4.27).

| Function | What it does | Used |
| --- | --- | ---: |
| `MarkPropertyDirtyFromRepIndex(Object: Object, RepIndex: integer, PropertyName: name)` | Tells the network that a value changed. This game has none. | 1 |

## HeadMountedDisplayFunctionLibrary

Glasses, `unreal.head_mounted_display`. [All its 45 functions](all/HeadMountedDisplay.md#headmounteddisplayfunctionlibrary).

| Function | What it does | Used |
| --- | --- | ---: |
| `GetPixelDensity() -> number` | How finely the picture for glasses is painted. Only a menu of the makers asks. | 1 |
