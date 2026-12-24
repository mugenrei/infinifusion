# MRMesh

Every function of Unreal's module `MRMesh` in the game, with what it takes and gives. `--` marks those the game's own Blueprints use.

## MeshReconstructorBase

A kind of [`Object`](CoreUObject.md#object). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/MRMesh/UMeshReconstructorBase?application_version=4.27).

```lua
ConnectMRMesh(Mesh: MRMeshComponent)
DisconnectMRMesh()
IsReconstructionPaused() -> boolean
IsReconstructionStarted() -> boolean
PauseReconstruction()
StartReconstruction()
StopReconstruction()
```

## MockDataMeshTrackerComponent

A kind of [`SceneComponent`](Engine.md#scenecomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/MRMesh/UMockDataMeshTrackerComponent?application_version=4.27).

```lua
ConnectMRMesh(InMRMeshPtr: MRMeshComponent)
DisconnectMRMesh(InMRMeshPtr: MRMeshComponent)
OnMockDataMeshTrackerUpdated__DelegateSignature(Index: integer, Vertices: list of Vector, Triangles: list of integer, Normals: list of Vector, Confidence: list of number)
```

Values: [`Vector`](../values.md#vector).

## MRMeshComponent

A kind of [`PrimitiveComponent`](Engine.md#primitivecomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/MRMesh/UMRMeshComponent?application_version=4.27).

```lua
Clear()
ForceNavMeshUpdate()
GetEnableMeshOcclusion() -> boolean
GetUseWireframe() -> boolean
GetWireframeColor() -> LinearColor
IsConnected() -> boolean
SetEnableMeshOcclusion(bEnable: boolean)
SetUseWireframe(bUseWireframe: boolean)
SetWireframeColor(InColor: LinearColor)
SetWireframeMaterial(InMaterial: MaterialInterface)
```

Values: [`LinearColor`](../values.md#linearcolor).
