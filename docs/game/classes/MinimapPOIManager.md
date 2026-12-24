# The icons on the map

`/Script/Project.MinimapPOIManager`, a kind of `Object`.

The list behind the icons. [`MinimapManager`](MinimapManager.md) has the same and says more: icons of your own, with an example.

| Function | What it does |
| --- | --- |
| [`ChangeDynamicPOIIconByOwner`](#changedynamicpoiiconbyowner) | Changes the picture of an actor's icon. |
| [`ClearControlActorFromStatic`](#clearcontrolactorfromstatic) | Ends that. |
| [`Delete3DIconByDataId`](#delete3diconbydataid) | Takes the icon away that floats over a thing of the map. |
| [`Delete3DIconByOwner`](#delete3diconbyowner) | Takes the icon away that floats over an actor. |
| [`GetRenderEntries`](#getrenderentries) | Lists the icons to draw now. |
| [`GetRenderEntriesMax`](#getrenderentriesmax) | Gives how many can be drawn at once. |
| [`RegisterDynamicPOI`](#registerdynamicpoi) | Adds an icon that belongs to an actor. |
| [`ResetDynamicPOI`](#resetdynamicpoi) | Takes all of them away. |
| [`SetControlActorToStatic`](#setcontrolactortostatic) | Connects an icon that is always there with an actor. |
| [`UnregisterDynamicPOIByOwner`](#unregisterdynamicpoibyowner) | Takes an actor's icon away. |

### ChangeDynamicPOIIconByOwner

Changes the picture of an actor's icon.

```lua
ChangeDynamicPOIIconByOwner(POIType: E_MINIMAP_POI_TYPE, Owner: Actor, NewIcon: E_MINIMAP_POI_ICON) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `POIType` | [E_MINIMAP_POI_TYPE](../enums.md#e_minimap_poi_type) | the kind |
| `Owner` | Actor | the actor |
| `NewIcon` | [E_MINIMAP_POI_ICON](../enums.md#e_minimap_poi_icon) | the new picture |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### ClearControlActorFromStatic

Ends that.

```lua
ClearControlActorFromStatic(mapId: integer, AreaId: integer, POIType: E_MINIMAP_POI_TYPE, DataId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `mapId` | integer | the map |
| `AreaId` | integer | the area |
| `POIType` | [E_MINIMAP_POI_TYPE](../enums.md#e_minimap_poi_type) | the kind |
| `DataId` | integer | the thing's number |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### Delete3DIconByDataId

Takes the icon away that floats over a thing of the map.

```lua
Delete3DIconByDataId(mapId: integer, AreaId: integer, POIType: E_MINIMAP_POI_TYPE, DataId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `mapId` | integer | the map |
| `AreaId` | integer | the area |
| `POIType` | [E_MINIMAP_POI_TYPE](../enums.md#e_minimap_poi_type) | the kind |
| `DataId` | integer | the thing's number |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### Delete3DIconByOwner

Takes the icon away that floats over an actor.

```lua
Delete3DIconByOwner(mapId: integer, AreaId: integer, POIType: E_MINIMAP_POI_TYPE, Owner: Actor) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `mapId` | integer | the map |
| `AreaId` | integer | the area |
| `POIType` | [E_MINIMAP_POI_TYPE](../enums.md#e_minimap_poi_type) | the kind |
| `Owner` | Actor | the actor |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### GetRenderEntries

Lists the icons to draw now.

```lua
GetRenderEntries() -> list of MinimapPOIEntry
```

**Gives** list of [MinimapPOIEntry](../structs.md#minimappoientry)

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### GetRenderEntriesMax

Gives how many can be drawn at once.

```lua
GetRenderEntriesMax() -> integer
```

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### RegisterDynamicPOI

Adds an icon that belongs to an actor.

```lua
RegisterDynamicPOI(InParam: MinimapPOIParam, Owner: Actor, Show3D: boolean, WorldLocationOffset: Vector)
```

| Takes | Type | |
| --- | --- | --- |
| `InParam` | [MinimapPOIParam](../structs.md#minimappoiparam) | what the icon is |
| `Owner` | Actor | the actor |
| `Show3D` | boolean | true to let it float in the world too |
| `WorldLocationOffset` | [Vector](../engine/values.md#vector) | how far from the actor |

**Called by** no Blueprint of the game.

*Read in its code.*

### ResetDynamicPOI

Takes all of them away.

```lua
ResetDynamicPOI()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### SetControlActorToStatic

Connects an icon that is always there with an actor.

```lua
SetControlActorToStatic(mapId: integer, AreaId: integer, POIType: E_MINIMAP_POI_TYPE, DataId: integer, ControlActor: Actor) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `mapId` | integer | the map |
| `AreaId` | integer | the area |
| `POIType` | [E_MINIMAP_POI_TYPE](../enums.md#e_minimap_poi_type) | the kind |
| `DataId` | integer | the thing's number |
| `ControlActor` | Actor | the actor |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### UnregisterDynamicPOIByOwner

Takes an actor's icon away.

```lua
UnregisterDynamicPOIByOwner(Owner: Actor) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Owner` | Actor | the actor |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `m_DynamicEntries` | list of [MinimapPOIEntry](../structs.md#minimappoientry) | icons that belong to a living actor |  |
| `m_StaticMapEntries` | list of [MinimapPOIOneMapData](../structs.md#minimappoionemapdata) | the icons of each map from the tables |  |
| `m_RenderEntries` | list of [MinimapPOIEntry](../structs.md#minimappoientry) | those that are drawn now |  |
| `m_ImageArray` | list of Image | the images they are drawn with |  |
| `m_OnOffEffectArray` | list of [Vector](../engine/values.md#vector) | how far each is in appearing or going away |  |
