# Things along a line

`/Script/Project.DaathMeshPlacerSpline`, a kind of `Actor`.

Sets meshes along a line, such as the lamps of a road: one at the start, one at the end and others between.


## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `bInstancing` | boolean | whether the meshes are drawn together, which is faster |  |
| `SplineComponent` | SplineComponent | the line |  |
| `SplineLinkActor` | Actor | another actor whose line it takes |  |
| `StartMesh` | [DaathMeshPlacerSplineMeshData](../structs.md#daathmeshplacersplinemeshdata) | the first and the last mesh |  |
| `EndMesh` | [DaathMeshPlacerSplineMeshData](../structs.md#daathmeshplacersplinemeshdata) | the first and the last mesh |  |
| `LoopMeshes` | list of [DaathMeshPlacerSplineMeshData](../structs.md#daathmeshplacersplinemeshdata) | the meshes between, in turn |  |
| `StartComponentIndex` | integer | the parts that hold the first and the last mesh; -1 none |  |
| `EndComponentIndex` | integer | the parts that hold the first and the last mesh; -1 none |  |
| `Interval` | number | how far apart they are, in centimetres |  |
| `RightOffseet` | number | how far beside and above the line |  |
| `UpOffseet` | number | how far beside and above the line |  |
| `bAlignForward` | boolean | whether they look along the line |  |
