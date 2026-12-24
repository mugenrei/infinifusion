# A mesh bent along a line

`/Script/Project.DaathSplineMesh`, a kind of `Actor`.

Bends meshes along a line, such as a road or a cable.


## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `SplineComponent` | SplineComponent | the line |  |
| `StartMesh` | [DaathSplineMeshData](../structs.md#daathsplinemeshdata) | the first and the last piece |  |
| `EndMesh` | [DaathSplineMeshData](../structs.md#daathsplinemeshdata) | the first and the last piece |  |
| `LoopMeshes` | list of [DaathSplineMeshData](../structs.md#daathsplinemeshdata) | the pieces between, in turn |  |
| `ReplaceMeshes` | map of integer to [DaathSplineMeshData](../structs.md#daathsplinemeshdata) | other pieces for single places |  |
| `StartComponentIndex` | integer | the parts that hold the first and the last piece; -1 none |  |
| `EndComponentIndex` | integer | the parts that hold the first and the last piece; -1 none |  |
| `bEulerFilter` | boolean | keeps the pieces from turning over where the line turns |  |
| `SplineUpOverride` | [Vector](../engine/values.md#vector) | which way is up; 0 for the line's own |  |
