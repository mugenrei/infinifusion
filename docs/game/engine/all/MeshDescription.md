# MeshDescription

Every function of Unreal's module `MeshDescription` in the game, with what it takes and gives. `--` marks those the game's own Blueprints use.

## MeshDescriptionBase

A kind of [`Object`](CoreUObject.md#object). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/MeshDescription/UMeshDescriptionBase?application_version=4.27).

```lua
ComputePolygonTriangulation(PolygonID: PolygonID)
CreateEdge(VertexID0: VertexID, VertexID1: VertexID) -> EdgeID
CreateEdgeWithID(EdgeID: EdgeID, VertexID0: VertexID, VertexID1: VertexID)
CreatePolygon(PolygonGroupID: PolygonGroupID) -> PolygonID, VertexInstanceIDs: list of VertexInstanceID, NewEdgeIDs: list of EdgeID
CreatePolygonGroup() -> PolygonGroupID
CreatePolygonGroupWithID(PolygonGroupID: PolygonGroupID)
CreatePolygonWithID(PolygonID: PolygonID, PolygonGroupID: PolygonGroupID) -> VertexInstanceIDs: list of VertexInstanceID, NewEdgeIDs: list of EdgeID
CreateTriangle(PolygonGroupID: PolygonGroupID, VertexInstanceIDs: list of VertexInstanceID) -> TriangleID, NewEdgeIDs: list of EdgeID
CreateTriangleWithID(TriangleID: TriangleID, PolygonGroupID: PolygonGroupID, VertexInstanceIDs: list of VertexInstanceID) -> NewEdgeIDs: list of EdgeID
CreateVertex() -> VertexID
CreateVertexInstance(VertexID: VertexID) -> VertexInstanceID
CreateVertexInstanceWithID(VertexInstanceID: VertexInstanceID, VertexID: VertexID)
CreateVertexWithID(VertexID: VertexID)
DeleteEdge(EdgeID: EdgeID) -> OrphanedVertices: list of VertexID
DeletePolygon(PolygonID: PolygonID) -> OrphanedEdges: list of EdgeID, OrphanedVertexInstances: list of VertexInstanceID, OrphanedPolygonGroups: list of PolygonGroupID
DeletePolygonGroup(PolygonGroupID: PolygonGroupID)
DeleteTriangle(TriangleID: TriangleID) -> OrphanedEdges: list of EdgeID, OrphanedVertexInstances: list of VertexInstanceID, OrphanedPolygonGroupsPtr: list of PolygonGroupID
DeleteVertex(VertexID: VertexID)
DeleteVertexInstance(VertexInstanceID: VertexInstanceID) -> OrphanedVertices: list of VertexID
Empty()
GetEdgeConnectedPolygons(EdgeID: EdgeID) -> OutConnectedPolygonIDs: list of PolygonID
GetEdgeConnectedTriangles(EdgeID: EdgeID) -> OutConnectedTriangleIDs: list of TriangleID
GetEdgeVertex(EdgeID: EdgeID, VertexNumber: integer) -> VertexID
GetEdgeVertices(EdgeID: EdgeID) -> OutVertexIDs: list of VertexID
GetNumEdgeConnectedPolygons(EdgeID: EdgeID) -> integer
GetNumEdgeConnectedTriangles(EdgeID: EdgeID) -> integer
GetNumPolygonGroupPolygons(PolygonGroupID: PolygonGroupID) -> integer
GetNumPolygonInternalEdges(PolygonID: PolygonID) -> integer
GetNumPolygonTriangles(PolygonID: PolygonID) -> integer
GetNumPolygonVertices(PolygonID: PolygonID) -> integer
GetNumVertexConnectedEdges(VertexID: VertexID) -> integer
GetNumVertexConnectedPolygons(VertexID: VertexID) -> integer
GetNumVertexConnectedTriangles(VertexID: VertexID) -> integer
GetNumVertexInstanceConnectedPolygons(VertexInstanceID: VertexInstanceID) -> integer
GetNumVertexInstanceConnectedTriangles(VertexInstanceID: VertexInstanceID) -> integer
GetNumVertexVertexInstances(VertexID: VertexID) -> integer
GetPolygonAdjacentPolygons(PolygonID: PolygonID) -> OutPolygonIDs: list of PolygonID
GetPolygonGroupPolygons(PolygonGroupID: PolygonGroupID) -> OutPolygonIDs: list of PolygonID
GetPolygonInternalEdges(PolygonID: PolygonID) -> OutEdgeIDs: list of EdgeID
GetPolygonPerimeterEdges(PolygonID: PolygonID) -> OutEdgeIDs: list of EdgeID
GetPolygonPolygonGroup(PolygonID: PolygonID) -> PolygonGroupID
GetPolygonTriangles(PolygonID: PolygonID) -> OutTriangleIDs: list of TriangleID
GetPolygonVertexInstances(PolygonID: PolygonID) -> OutVertexInstanceIDs: list of VertexInstanceID
GetPolygonVertices(PolygonID: PolygonID) -> OutVertexIDs: list of VertexID
GetTriangleAdjacentTriangles(TriangleID: TriangleID) -> OutTriangleIDs: list of TriangleID
GetTriangleEdges(TriangleID: TriangleID) -> OutEdgeIDs: list of EdgeID
GetTrianglePolygon(TriangleID: TriangleID) -> PolygonID
GetTrianglePolygonGroup(TriangleID: TriangleID) -> PolygonGroupID
GetTriangleVertexInstance(TriangleID: TriangleID, Index: integer) -> VertexInstanceID
GetTriangleVertexInstances(TriangleID: TriangleID) -> OutVertexInstanceIDs: list of VertexInstanceID
GetTriangleVertices(TriangleID: TriangleID) -> OutVertexIDs: list of VertexID
GetVertexAdjacentVertices(VertexID: VertexID) -> OutAdjacentVertexIDs: list of VertexID
GetVertexConnectedEdges(VertexID: VertexID) -> OutEdgeIDs: list of EdgeID
GetVertexConnectedPolygons(VertexID: VertexID) -> OutConnectedPolygonIDs: list of PolygonID
GetVertexConnectedTriangles(VertexID: VertexID) -> OutConnectedTriangleIDs: list of TriangleID
GetVertexInstanceConnectedPolygons(VertexInstanceID: VertexInstanceID) -> OutConnectedPolygonIDs: list of PolygonID
GetVertexInstanceConnectedTriangles(VertexInstanceID: VertexInstanceID) -> OutConnectedTriangleIDs: list of TriangleID
GetVertexInstanceForPolygonVertex(PolygonID: PolygonID, VertexID: VertexID) -> VertexInstanceID
GetVertexInstanceForTriangleVertex(TriangleID: TriangleID, VertexID: VertexID) -> VertexInstanceID
GetVertexInstancePairEdge(VertexInstanceID0: VertexInstanceID, VertexInstanceID1: VertexInstanceID) -> EdgeID
GetVertexInstanceVertex(VertexInstanceID: VertexInstanceID) -> VertexID
GetVertexPairEdge(VertexID0: VertexID, VertexID1: VertexID) -> EdgeID
GetVertexPosition(VertexID: VertexID) -> Vector
GetVertexVertexInstances(VertexID: VertexID) -> OutVertexInstanceIDs: list of VertexInstanceID
IsEdgeInternal(EdgeID: EdgeID) -> boolean
IsEdgeInternalToPolygon(EdgeID: EdgeID, PolygonID: PolygonID) -> boolean
IsEdgeValid(EdgeID: EdgeID) -> boolean
IsEmpty() -> boolean
IsPolygonGroupValid(PolygonGroupID: PolygonGroupID) -> boolean
IsPolygonValid(PolygonID: PolygonID) -> boolean
IsTrianglePartOfNgon(TriangleID: TriangleID) -> boolean
IsTriangleValid(TriangleID: TriangleID) -> boolean
IsVertexInstanceValid(VertexInstanceID: VertexInstanceID) -> boolean
IsVertexOrphaned(VertexID: VertexID) -> boolean
IsVertexValid(VertexID: VertexID) -> boolean
ReserveNewEdges(NumberOfNewEdges: integer)
ReserveNewPolygonGroups(NumberOfNewPolygonGroups: integer)
ReserveNewPolygons(NumberOfNewPolygons: integer)
ReserveNewTriangles(NumberOfNewTriangles: integer)
ReserveNewVertexInstances(NumberOfNewVertexInstances: integer)
ReserveNewVertices(NumberOfNewVertices: integer)
ReversePolygonFacing(PolygonID: PolygonID)
SetPolygonPolygonGroup(PolygonID: PolygonID, PolygonGroupID: PolygonGroupID)
SetPolygonVertexInstance(PolygonID: PolygonID, PerimeterIndex: integer, VertexInstanceID: VertexInstanceID)
SetVertexPosition(VertexID: VertexID, Position: Vector)
```

Values: [`EdgeID`](../values.md#edgeid), [`PolygonGroupID`](../values.md#polygongroupid), [`PolygonID`](../values.md#polygonid), [`TriangleID`](../values.md#triangleid), [`Vector`](../values.md#vector), [`VertexID`](../values.md#vertexid), [`VertexInstanceID`](../values.md#vertexinstanceid).
