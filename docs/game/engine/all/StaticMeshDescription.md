# StaticMeshDescription

Every function of Unreal's module `StaticMeshDescription` in the game, with what it takes and gives. `--` marks those the game's own Blueprints use.

## StaticMeshDescription

A kind of [`MeshDescriptionBase`](MeshDescription.md#meshdescriptionbase). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/StaticMeshDescription/UStaticMeshDescription?application_version=4.27).

```lua
CreateCube(Center: Vector, HalfExtents: Vector, PolygonGroup: PolygonGroupID) -> PolygonID_PlusX: PolygonID, PolygonID_MinusX: PolygonID, PolygonID_PlusY: PolygonID, PolygonID_MinusY: PolygonID, PolygonID_PlusZ: PolygonID, PolygonID_MinusZ: PolygonID
GetVertexInstanceUV(VertexInstanceID: VertexInstanceID, UVIndex: integer) -> Vector2D
SetPolygonGroupMaterialSlotName(PolygonGroupID: PolygonGroupID, SlotName: name)
SetVertexInstanceUV(VertexInstanceID: VertexInstanceID, UV: Vector2D, UVIndex: integer)
```

Values: [`PolygonGroupID`](../values.md#polygongroupid), [`PolygonID`](../values.md#polygonid), [`Vector`](../values.md#vector), [`Vector2D`](../values.md#vector2d), [`VertexInstanceID`](../values.md#vertexinstanceid).
