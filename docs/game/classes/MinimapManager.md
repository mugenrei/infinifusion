# Everything drawn on the map

`/Script/Project.MinimapManager`, a kind of `Object`.

The small map, the large map and the marks that float in the world. `GetMinimapManager` gives the one there is. It keeps the icons, the fog over what you have not seen, the footprints and the lines of the rails. The Blueprints `WB_Minimap_C`, `WB_MinimapPointOfInterest_C` and `WB_Map3DIcon_C` draw what it lists.

Icons come from two places. Most stand in the tables of the map: the chests, founts, shops. They are named by the kind of thing and its number (`POIType`, `DataId`). The rest are put there while the game runs, for a living actor, and are named by that actor (`Owner`).

A mod puts its own mark over somebody like this; it was seen in the game over the protagonist's head:

```lua
local call = unreal.object.call
local map = unreal.class("/Script/Project.MinimapManager").GetMinimapManager()
local who = unreal.class("/Script/Engine.GameplayStatics").GetPlayerPawn(0)
local map_id, area = call(map, "GetPlayerId")
call(map, "RegisterDynamicPOI", {
    m_POIType = "E_MINIMAP_POI_TYPE_ACTOR", m_MinimapIcon = "E_MINIMAP_POI_ICON_DELIVERY",
    m_MapID = map_id, m_AreaId = area, m_HideInOtherMap = true,
}, who, true, { X = 0, Y = 0, Z = 0 })
-- and later: call(map, "UnregisterDynamicPOIByOwner", who)
```

An icon belongs to the running game, not to the mod: take it away again when the mod no longer wants it.

| Function | What it does |
| --- | --- |
| [`Add3DIcon`](#add3dicon) | Lets an icon of the tables float in the world. |
| [`ApplyOverrideToAreaTable`](#applyoverridetoareatable) | Changes those settings where the story asks for others. |
| [`CalcAllZoomArray`](#calcallzoomarray) | Works out how close it must be to show a list of places. |
| [`CalcAllZoomDefault`](#calcallzoomdefault) | Works out how close the large map starts. |
| [`CalcScreenLocation`](#calcscreenlocation) | Works out where a place in the world is on the map. |
| [`ChangeDynamicPOIIconByOwner`](#changedynamicpoiiconbyowner) | Changes the picture of an actor's icon. |
| [`ClearControlActorFromStatic`](#clearcontrolactorfromstatic) | Ends that. |
| [`Delete3DIconByDataId`](#delete3diconbydataid) | Ends that. |
| [`Delete3DIconByOwner`](#delete3diconbyowner) | Ends that for an actor. |
| [`FinishCoasterLineMinimapMode`](#finishcoasterlineminimapmode) | Ends that. |
| [`FinishCoasterLineMode`](#finishcoasterlinemode) | Ends that. |
| [`FogGridEnable`](#foggridenable) | Turns the fog off or on for every map. The save stays as it is. |
| [`FogGridOpen`](#foggridopen) | Lifts the fog around the player. |
| [`FogGridSetOpenAll`](#foggridsetopenall) | Lifts the fog of a whole map, or brings it back. |
| [`GetAreaInMapNum`](#getareainmapnum) | Counts the areas of the map shown. |
| [`GetBGTextureManager`](#getbgtexturemanager) | Gives the part for the maps' pictures. |
| [`GetCoasterLineImageArray`](#getcoasterlineimagearray) | Lists the images the rails are drawn into. |
| [`GetCoasterLineMinimapImage`](#getcoasterlineminimapimage) | Gives the image of the small map's rail. |
| [`GetCoasterLineMinimapMode`](#getcoasterlineminimapmode) | Tells whether it is shown. |
| [`GetCoasterLineMode`](#getcoasterlinemode) | Tells whether they are shown. |
| [`GetCoasterLineRenderEntries`](#getcoasterlinerenderentries) | Lists the pieces of the rails. |
| [`GetFogGridTexture`](#getfoggridtexture) | Gives that picture. |
| [`GetFootprintEntries`](#getfootprintentries) | Lists the footprints. |
| [`GetFootprintManager`](#getfootprintmanager) | Gives the part for the footprints. |
| [`GetIconFogGridFlagFromUniqueId`](#geticonfoggridflagfromuniqueid) | Tells whether an icon shows through the fog. |
| [`GetIconHelpManager`](#geticonhelpmanager) | Gives the part for the legend. |
| [`GetIconImageArray`](#geticonimagearray) | Lists the images the icons are drawn into. |
| [`GetIconMaterial`](#geticonmaterial) | Gives where a kind of icon is in the picture with all icons, and its colour. |
| [`GetIconMaterial3D`](#geticonmaterial3d) | The same for the marks in the world. |
| [`GetIconMaterialTopCamera`](#geticonmaterialtopcamera) | The same for the view from above. |
| [`GetIconToRenderMission`](#geticontorendermission) | Tells which icon a quest has: new, under way or ready to report. |
| [`GetMap3DIconEntries`](#getmap3diconentries) | Lists the marks that float in the world. |
| [`GetMapName`](#getmapname) | Gives the name of a map in the player's language. |
| [`GetMapSelectManager`](#getmapselectmanager) | Gives the part for the choice of maps. |
| [`GetMapSelectReachFlag`](#getmapselectreachflag) | Tells whether the player was on a map. |
| [`GetMinimapManager`](#getminimapmanager) | Gives the manager. |
| [`GetNextAreaInMap`](#getnextareainmap) | Gives the area the player gets to by turning the pages of the large map. |
| [`GetOnOffEffectArray`](#getonoffeffectarray) | Lists the places of one kind of icon, for the effect when it is turned on. |
| [`GetOnOffEffectArrayAll`](#getonoffeffectarrayall) | Lists the places of all icons, for that effect. |
| [`GetOnOffEffectArrayRyuketsu`](#getonoffeffectarrayryuketsu) | Lists the places of the Leyline Founts, for that effect. |
| [`GetPlayerId`](#getplayerid) | Tells which map the player is on. |
| [`GetPlayerScreenLocation`](#getplayerscreenlocation) | Gives where the player is on the map. |
| [`GetPOIRenderEntries`](#getpoirenderentries) | Lists the icons as they are drawn now. |
| [`GetPopUpIconManager`](#getpopupiconmanager) | Gives the part for the icons that pop up. |
| [`GetRadarEntries`](#getradarentries) | Lists them. |
| [`GetRadarRegisteredCount`](#getradarregisteredcount) | Counts the icons with waves. |
| [`GetSaveUniqueId`](#getsaveuniqueid) | Works out the number the save uses for a thing on the map: 320 for each area. |
| [`GetSaveUniqueIdFromDataId`](#getsaveuniqueidfromdataid) | Gives the number the save uses for an icon. |
| [`GetShowFlagFromMapId`](#getshowflagfrommapid) | The same by map and number. |
| [`GetShowFlagFromUniqueId`](#getshowflagfromuniqueid) | Tells whether something was found, as the save remembers it. |
| [`GetShowingId`](#getshowingid) | Tells which map the screen shows. |
| [`GetStaticMinimapEntry`](#getstaticminimapentry) | Gives an icon of the tables. |
| [`GetStaticMinimapEntryBySaveUniqueId`](#getstaticminimapentrybysaveuniqueid) | The same by the number the save uses. |
| [`GetTopCameraIconEntries`](#gettopcameraiconentries) | Lists the icons of the view from above. |
| [`GetTopCameraPlayerIcon`](#gettopcameraplayericon) | Gives the player's own icon there. |
| [`InitAfterResource`](#initafterresource) | Puts the parts together once the tables are read. |
| [`IsIconHideByUI`](#isiconhidebyui) | Tells whether the player hid a kind of icon in the map's legend. |
| [`IsPlayerId`](#isplayerid) | Tells whether the player is on a map. An area of -1 fits every area. |
| [`IsShowingPlayerId`](#isshowingplayerid) | Tells whether the screen shows the map the player is on. |
| [`IsVisibleByFogGrid`](#isvisiblebyfoggrid) | Tells whether a place is no longer in the fog. |
| [`IsVisibleByFogGridRadius`](#isvisiblebyfoggridradius) | Tells whether a circle is no longer in the fog. |
| [`MakeUpAreaTable`](#makeupareatable) | Reads the settings of the maps when the game starts. |
| [`MakeUpIconHelp`](#makeupiconhelp) | Reads the legend when the game starts. |
| [`MakeUpMapSelect`](#makeupmapselect) | Reads the choice of maps when the game starts. |
| [`PrintLog`](#printlog) | A help for the makers; it does nothing in the retail game. |
| [`RegisterDynamicPOI`](#registerdynamicpoi) | Puts an icon on the map for an actor. It follows the actor. |
| [`RegisterMinimapIconTableAll`](#registerminimapicontableall) | Reads the tables with the icons when the game starts. |
| [`RegisterRadarByDataId`](#registerradarbydataid) | Lets waves go out from an icon, as for a quest's goal. |
| [`RegisterRadarBySaveUniqueId`](#registerradarbysaveuniqueid) | The same by the number the save uses. |
| [`RemoveRadarAll`](#removeradarall) | Ends all waves. |
| [`RemoveRadarByDataId`](#removeradarbydataid) | Ends the waves of an icon. |
| [`RemoveRadarBySaveUniqueId`](#removeradarbysaveuniqueid) | The same by the number the save uses. |
| [`ResetDynamicPOI`](#resetdynamicpoi) | Takes all icons of actors away. |
| [`SearchItem`](#searchitem) | Gives the settings of a map: its size, zoom and picture. |
| [`SetCoasterLineMaterial`](#setcoasterlinematerial) | Sets the material the rails are drawn with. |
| [`SetCoasterLineMinimapImageAndMaterial`](#setcoasterlineminimapimageandmaterial) | The same for the small map. |
| [`SetControlActorToStatic`](#setcontrolactortostatic) | Lets an icon of the tables follow an actor. |
| [`SetFootprintDistance`](#setfootprintdistance) | Sets how far apart the footprints are. |
| [`SetIconFogGridFlagFromDataId`](#seticonfoggridflagfromdataid) | The same by the thing's kind and number. |
| [`SetIconFogGridFlagFromUniqueId`](#seticonfoggridflagfromuniqueid) | Lets an icon show through the fog, or not. |
| [`SetIconHideByUI`](#seticonhidebyui) | Hides or shows a kind of icon. |
| [`SetIconHideByUIAll`](#seticonhidebyuiall) | Hides or shows all kinds. |
| [`SetIconMaterial`](#seticonmaterial) | Sets the material the icons are drawn with. |
| [`SetMapSelectReachFlag`](#setmapselectreachflag) | Notes that the player was on a map. |
| [`SetMapSelectReachFlagAll`](#setmapselectreachflagall) | Notes that for every map. |
| [`SetPlayerId`](#setplayerid) | Notes which map the player is on. |
| [`SetShowFlagAll`](#setshowflagall) | Notes that everything on every map was found, or nothing. |
| [`SetShowFlagFromMapId`](#setshowflagfrommapid) | The same by map and number. |
| [`SetShowFlagFromUniqueId`](#setshowflagfromuniqueid) | Notes that something was found. |
| [`SetShowingId`](#setshowingid) | Changes which map the screen shows. |
| [`StartCoasterLineMinimapMode`](#startcoasterlineminimapmode) | Shows the rail the player rides on the small map. |
| [`StartCoasterLineMode`](#startcoasterlinemode) | Shows the rails of the Magatsu Rails on the large map. |
| [`ToggleIconHideByUI`](#toggleiconhidebyui) | Turns a kind of icon on or off. |
| [`UnregisterDynamicPOIByOwner`](#unregisterdynamicpoibyowner) | Takes the icon of an actor away. |
| [`UpdateByPlayerMovement`](#updatebyplayermovement) | Lifts the fog and notes the footprints while the player walks. The map calls it every picture. |
| [`UpdateFogGridTexture`](#updatefoggridtexture) | Draws the fog of a map into a picture. |
| [`UpdateFootprintByPlayerMovement`](#updatefootprintbyplayermovement) | Only the footprints. |
| [`UpdateIconRenderImages`](#updateiconrenderimages) | Moves those images to where the icons are. |
| [`UpdateMap3DIcon`](#updatemap3dicon) | Works out which of them are near enough. |
| [`UpdateRender`](#updaterender) | Works out what the map shows now. |
| [`UpdateTopCameraIcon`](#updatetopcameraicon) | Works out where they are. |
| [`WorldToScreenScale`](#worldtoscreenscale) | Works out how much of the screen a piece of the world takes. |

### Add3DIcon

Lets an icon of the tables float in the world.

```lua
Add3DIcon(mapId: integer, AreaId: integer, POIType: E_MINIMAP_POI_TYPE, DataId: integer, Owner: Actor, WorldLocationOffset: Vector) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `mapId` | integer | the map |
| `AreaId` | integer | the area |
| `POIType` | [E_MINIMAP_POI_TYPE](../enums.md#e_minimap_poi_type) | the kind of thing |
| `DataId` | integer | its number |
| `Owner` | Actor | the actor it floats over |
| `WorldLocationOffset` | [Vector](../engine/values.md#vector) | how far from it |

**Gives** boolean

**Called by** 2 functions of the game's Blueprints, in `BP_EventAreaActor`, `MM_M062_EM2446`.

*Read in its code. From the game's own Blueprints that use it.*

### ApplyOverrideToAreaTable

Changes those settings where the story asks for others.

```lua
ApplyOverrideToAreaTable(mapId: integer, AreaId: integer, AreaTableItem: MinimapAreaTableItem) -> MinimapAreaTableItem
```

| Takes | Type | |
| --- | --- | --- |
| `mapId` | integer | the map |
| `AreaId` | integer | the area |
| `AreaTableItem` | [MinimapAreaTableItem](../structs.md#minimapareatableitem) | the settings |

**Gives** [MinimapAreaTableItem](../structs.md#minimapareatableitem)

**Called by** 1 function of the game's Blueprints, in `WB_Minimap`.

*Read in its code. From the game's own Blueprints that use it.*

### CalcAllZoomArray

Works out how close it must be to show a list of places.

```lua
CalcAllZoomArray(mapId: integer, AreaId: integer, Locations: list of Vector) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `mapId` | integer | the map |
| `AreaId` | integer | the area |
| `Locations` | list of [Vector](../engine/values.md#vector) | the places |

**Gives** number

**Called by** no Blueprint of the game.

*Read in its code.*

### CalcAllZoomDefault

Works out how close the large map starts.

```lua
CalcAllZoomDefault(mapId: integer, AreaId: integer, AreaTableItem: MinimapAreaTableItem) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `mapId` | integer | the map |
| `AreaId` | integer | the area |
| `AreaTableItem` | [MinimapAreaTableItem](../structs.md#minimapareatableitem) | the map's settings |

**Gives** number

**Called by** 1 function of the game's Blueprints, in `WB_Minimap`.

*Read in its code. From the game's own Blueprints that use it.*

### CalcScreenLocation

Works out where a place in the world is on the map.

```lua
CalcScreenLocation(LocationInWorld: Vector, DrawOffset: Vector2D, RenderParam: MinimapRenderParam, IsShowFar: boolean, IsCalcOuter: boolean) -> E_MINIMAP_VISIBILITY, OutScreenLocation: Vector, OutDist2: number
```

| Takes | Type | |
| --- | --- | --- |
| `LocationInWorld` | [Vector](../engine/values.md#vector) | the place |
| `DrawOffset` | [Vector2D](../engine/values.md#vector2d) | added on the screen |
| `RenderParam` | [MinimapRenderParam](../structs.md#minimaprenderparam) | what the screen shows |
| `IsShowFar` | boolean | true to keep it at the edge |
| `IsCalcOuter` | boolean | true to work that out |

**Gives** whether it is visible, where, and how far away

**Called by** 1 function of the game's Blueprints, in `WB_MinimapPointOfInterest`.

*Read in its code. From the game's own Blueprints that use it.*

### ChangeDynamicPOIIconByOwner

Changes the picture of an actor's icon.

```lua
ChangeDynamicPOIIconByOwner(POIType: E_MINIMAP_POI_TYPE, Owner: Actor, NewIcon: E_MINIMAP_POI_ICON) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `POIType` | [E_MINIMAP_POI_TYPE](../enums.md#e_minimap_poi_type) | the kind of thing |
| `Owner` | Actor | the actor |
| `NewIcon` | [E_MINIMAP_POI_ICON](../enums.md#e_minimap_poi_icon) | the picture |

**Gives** false if it has none

**Called by** 4 functions of the game's Blueprints, in `MapSymbolBaseCompornent`, `BP_GardenTalk`, `BP_Garden_PlayerTalk`.

*Read in its code. From the game's own Blueprints that use it.*

### ClearControlActorFromStatic

Ends that.

```lua
ClearControlActorFromStatic(mapId: integer, AreaId: integer, POIType: E_MINIMAP_POI_TYPE, DataId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `mapId` | integer | the map |
| `AreaId` | integer | the area |
| `POIType` | [E_MINIMAP_POI_TYPE](../enums.md#e_minimap_poi_type) | the kind of thing |
| `DataId` | integer | its number |

**Gives** boolean

**Called by** 3 functions of the game's Blueprints, in `BP_DG_RotateSwitch`, `Gimic_Chest_Base`, `BP_wheel_gateA`.

*Read in its code. From the game's own Blueprints that use it.*

### Delete3DIconByDataId

Ends that.

```lua
Delete3DIconByDataId(mapId: integer, AreaId: integer, POIType: E_MINIMAP_POI_TYPE, DataId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `mapId` | integer | the map |
| `AreaId` | integer | the area |
| `POIType` | [E_MINIMAP_POI_TYPE](../enums.md#e_minimap_poi_type) | the kind of thing |
| `DataId` | integer | its number |

**Gives** boolean

**Called by** 2 functions of the game's Blueprints, in `BP_EventAreaActor`, `MM_M062_EM2446`.

*Read in its code. From the game's own Blueprints that use it.*

### Delete3DIconByOwner

Ends that for an actor.

```lua
Delete3DIconByOwner(mapId: integer, AreaId: integer, POIType: E_MINIMAP_POI_TYPE, Owner: Actor) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `mapId` | integer | the map |
| `AreaId` | integer | the area |
| `POIType` | [E_MINIMAP_POI_TYPE](../enums.md#e_minimap_poi_type) | the kind of thing |
| `Owner` | Actor | the actor |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### FinishCoasterLineMinimapMode

Ends that.

```lua
FinishCoasterLineMinimapMode()
```

**Called by** 1 function of the game's Blueprints, in `WB_Minimap`.

*Read in its code. From the game's own Blueprints that use it.*

### FinishCoasterLineMode

Ends that.

```lua
FinishCoasterLineMode()
```

**Called by** 1 function of the game's Blueprints, in `WB_Minimap`.

*Read in its code. From the game's own Blueprints that use it.*

### FogGridEnable

Turns the fog off or on for every map. The save stays as it is.

```lua
FogGridEnable(isEnable: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `isEnable` | boolean | false for no fog |

**Called by** 1 function of the game's Blueprints, in `BP_MinimapDebug_FogGridEnable`.

*Read in its code. From the game's own Blueprints that use it.*

### FogGridOpen

Lifts the fog around the player.

```lua
FogGridOpen(PlayerTransform: Transform, mapId: integer, AreaId: integer, Radius: number)
```

| Takes | Type | |
| --- | --- | --- |
| `PlayerTransform` | [Transform](../engine/values.md#transform) | where the player is and looks |
| `mapId` | integer | the map |
| `AreaId` | integer | the area |
| `Radius` | number | how wide |

**Called by** no Blueprint of the game.

*Read in its code.*

### FogGridSetOpenAll

Lifts the fog of a whole map, or brings it back.

```lua
FogGridSetOpenAll(mapId: integer, AreaId: integer, IsOpen: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `mapId` | integer | the map |
| `AreaId` | integer | the area |
| `IsOpen` | boolean | true to lift it |

> [!WARNING]
> The save keeps it.

**Called by** 2 functions of the game's Blueprints, in `BP_MinimapDebug_FogGridCloseAll`, `BP_MinimapDebug_FogGridOpenAll`.

*Read in its code. From the game's own Blueprints that use it.*

### GetAreaInMapNum

Counts the areas of the map shown.

```lua
GetAreaInMapNum() -> integer
```

**Gives** integer

**Called by** 3 functions of the game's Blueprints, in `WB_Minimap`.

*Read in its code. From the game's own Blueprints that use it.*

### GetBGTextureManager

Gives the part for the maps' pictures.

```lua
GetBGTextureManager() -> MinimapBGTextureManager
```

**Gives** MinimapBGTextureManager

**Called by** 4 functions of the game's Blueprints, in `BP_MapUICtrl`, `WB_Minimap`.

*From the game's own Blueprints that use it.*

### GetCoasterLineImageArray

Lists the images the rails are drawn into.

```lua
GetCoasterLineImageArray() -> list of Image
```

**Gives** list of Image

**Called by** 2 functions of the game's Blueprints, in `WB_MinimapCoasterLIne`.

*From the game's own Blueprints that use it.*

### GetCoasterLineMinimapImage

Gives the image of the small map's rail.

```lua
GetCoasterLineMinimapImage() -> Image
```

**Gives** Image

**Called by** no Blueprint of the game.

*Read in its code.*

### GetCoasterLineMinimapMode

Tells whether it is shown.

```lua
GetCoasterLineMinimapMode() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### GetCoasterLineMode

Tells whether they are shown.

```lua
GetCoasterLineMode() -> boolean
```

**Gives** boolean

**Called by** 2 functions of the game's Blueprints, in `WB_Minimap`.

*From the game's own Blueprints that use it.*

### GetCoasterLineRenderEntries

Lists the pieces of the rails.

```lua
GetCoasterLineRenderEntries() -> list of MinimapCoasterLineRenderEntry
```

**Gives** list of [MinimapCoasterLineRenderEntry](../structs.md#minimapcoasterlinerenderentry)

**Called by** no Blueprint of the game.

*Read in its code.*

### GetFogGridTexture

Gives that picture.

```lua
GetFogGridTexture() -> Texture
```

**Gives** Texture

**Called by** 2 functions of the game's Blueprints, in `WB_Minimap`.

*Read in its code. From the game's own Blueprints that use it.*

### GetFootprintEntries

Lists the footprints.

```lua
GetFootprintEntries() -> list of MinimapFootprintEntry
```

**Gives** list of [MinimapFootprintEntry](../structs.md#minimapfootprintentry)

**Called by** 1 function of the game's Blueprints, in `WB_MinimapPointOfInterest`.

*Read in its code. From the game's own Blueprints that use it.*

### GetFootprintManager

Gives the part for the footprints.

```lua
GetFootprintManager() -> MinimapFootprintManager
```

**Gives** MinimapFootprintManager

**Called by** 1 function of the game's Blueprints, in `BP_MapUICtrl`.

*From the game's own Blueprints that use it.*

### GetIconFogGridFlagFromUniqueId

Tells whether an icon shows through the fog.

```lua
GetIconFogGridFlagFromUniqueId(SaveUniqueId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `SaveUniqueId` | integer | its number in the save |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### GetIconHelpManager

Gives the part for the legend.

```lua
GetIconHelpManager() -> MinimapIconHelpManager
```

**Gives** MinimapIconHelpManager

**Called by** 1 function of the game's Blueprints, in `WB_MapIconHelpWindow`.

*Read in its code. From the game's own Blueprints that use it.*

### GetIconImageArray

Lists the images the icons are drawn into.

```lua
GetIconImageArray() -> list of Image
```

**Gives** list of Image

**Called by** 1 function of the game's Blueprints, in `WB_MinimapPointOfInterest`.

*From the game's own Blueprints that use it.*

### GetIconMaterial

Gives where a kind of icon is in the picture with all icons, and its colour.

```lua
GetIconMaterial(icon: E_MINIMAP_POI_ICON) -> OutU: number, OutV: number, OutColor: LinearColor
```

| Takes | Type | |
| --- | --- | --- |
| `icon` | [E_MINIMAP_POI_ICON](../enums.md#e_minimap_poi_icon) | the kind of icon |

**Gives** the place in the picture and the colour

**Called by** 4 functions of the game's Blueprints, in `WB_MapIconHelpOne`, `WB_MsgSelect`, `WB_CharaPanel`.

*Read in its code. From the game's own Blueprints that use it.*

### GetIconMaterial3D

The same for the marks in the world.

```lua
GetIconMaterial3D(icon: E_MINIMAP_POI_ICON) -> OutU: number, OutV: number, OutColor: LinearColor
```

| Takes | Type | |
| --- | --- | --- |
| `icon` | [E_MINIMAP_POI_ICON](../enums.md#e_minimap_poi_icon) | the kind of icon |

**Gives** the place in the picture and the colour

**Called by** 1 function of the game's Blueprints, in `WB_Map3DICon`.

*Read in its code. From the game's own Blueprints that use it.*

### GetIconMaterialTopCamera

The same for the view from above.

```lua
GetIconMaterialTopCamera(icon: E_MINIMAP_POI_ICON) -> OutU: number, OutV: number, OutColor: LinearColor
```

| Takes | Type | |
| --- | --- | --- |
| `icon` | [E_MINIMAP_POI_ICON](../enums.md#e_minimap_poi_icon) | the kind of icon |

**Gives** the place in the picture and the colour

**Called by** 1 function of the game's Blueprints, in `WB_TopCameraIcon`.

*Read in its code. From the game's own Blueprints that use it.*

### GetIconToRenderMission

Tells which icon a quest has: new, under way or ready to report.

```lua
GetIconToRenderMission(MissionId: integer) -> E_MINIMAP_POI_ICON
```

| Takes | Type | |
| --- | --- | --- |
| `MissionId` | integer | the quest |

**Gives** [E_MINIMAP_POI_ICON](../enums.md#e_minimap_poi_icon)

**Called by** 1 function of the game's Blueprints, in `WB_TokyoMap_Icon`.

*Read in its code. From the game's own Blueprints that use it.*

### GetMap3DIconEntries

Lists the marks that float in the world.

```lua
GetMap3DIconEntries() -> list of Map3DIconEntry
```

**Gives** list of [Map3DIconEntry](../structs.md#map3diconentry)

**Called by** 1 function of the game's Blueprints, in `WB_Map3DICon`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetMapName

Gives the name of a map in the player's language.

```lua
GetMapName(mapId: integer, AreaId: integer) -> text
```

| Takes | Type | |
| --- | --- | --- |
| `mapId` | integer | the map |
| `AreaId` | integer | the area |

**Gives** text

**Called by** 3 functions of the game's Blueprints, in `BP_MapUICtrl`, `WB_Minimap`.

*From the game's own Blueprints that use it.*

### GetMapSelectManager

Gives the part for the choice of maps.

```lua
GetMapSelectManager() -> MapSelectManager
```

**Gives** MapSelectManager

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### GetMapSelectReachFlag

Tells whether the player was on a map.

```lua
GetMapSelectReachFlag(mapId: integer, AreaId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `mapId` | integer | the map |
| `AreaId` | integer | the area |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### GetMinimapManager

Gives the manager.

```lua
GetMinimapManager() -> MinimapManager
```

**Gives** MinimapManager

**Called by** 187 functions of the game's Blueprints, among them `BP_MinimapDebug_FogGridCloseAll`, `BP_MinimapDebug_FogGridEnable`, `BP_MinimapDebug_FogGridOpenAll`, `BP_MinimapDebug_FootprintDistance`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetNextAreaInMap

Gives the area the player gets to by turning the pages of the large map.

```lua
GetNextAreaInMap(MyMapId: integer, MyAreaId: integer, Direction: integer, IsTrigger: boolean) -> boolean, OutMapId: integer, OutAreaId: integer
```

| Takes | Type | |
| --- | --- | --- |
| `MyMapId` | integer | the map |
| `MyAreaId` | integer | the area shown now |
| `Direction` | integer | above 0 for the next, below 0 for the one before |
| `IsTrigger` | boolean | true for the shoulder buttons |

**Gives** whether there is one, its map and its area

**Called by** 1 function of the game's Blueprints, in `WB_Minimap`.

*Read in its code. From the game's own Blueprints that use it.*

### GetOnOffEffectArray

Lists the places of one kind of icon, for the effect when it is turned on.

```lua
GetOnOffEffectArray(icon: E_MINIMAP_POI_ICON) -> list of Vector, OutNum: integer
```

| Takes | Type | |
| --- | --- | --- |
| `icon` | [E_MINIMAP_POI_ICON](../enums.md#e_minimap_poi_icon) | the kind of icon |

**Gives** the places and how many

**Called by** 1 function of the game's Blueprints, in `WB_MinimapOnOffList`.

*Read in its code. From the game's own Blueprints that use it.*

### GetOnOffEffectArrayAll

Lists the places of all icons, for that effect.

```lua
GetOnOffEffectArrayAll() -> list of Vector, OutNum: integer
```

**Gives** the places and how many

**Called by** 1 function of the game's Blueprints, in `WB_MinimapOnOffList`.

*Read in its code. From the game's own Blueprints that use it.*

### GetOnOffEffectArrayRyuketsu

Lists the places of the Leyline Founts, for that effect.

```lua
GetOnOffEffectArrayRyuketsu() -> list of Vector, OutNum: integer
```

**Gives** the places and how many

**Called by** 1 function of the game's Blueprints, in `WB_MinimapOnOffList`.

*Read in its code. From the game's own Blueprints that use it.*

### GetPlayerId

Tells which map the player is on.

```lua
GetPlayerId() -> OutMapId: integer, OutAreaId: integer
```

**Gives** the map and the area

**Called by** 8 functions of the game's Blueprints, in `BP_GardenManager`, `WB_Minimap`, `WB_Ryuketsu`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetPlayerScreenLocation

Gives where the player is on the map.

```lua
GetPlayerScreenLocation() -> Vector
```

**Gives** [Vector](../engine/values.md#vector)

**Called by** no Blueprint of the game.

*Read in its code.*

### GetPOIRenderEntries

Lists the icons as they are drawn now.

```lua
GetPOIRenderEntries() -> list of MinimapPOIEntry
```

**Gives** list of [MinimapPOIEntry](../structs.md#minimappoientry)

**Called by** no Blueprint of the game.

*Read in its code.*

### GetPopUpIconManager

Gives the part for the icons that pop up.

```lua
GetPopUpIconManager() -> PopUpIconManager
```

**Gives** PopUpIconManager

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### GetRadarEntries

Lists them.

```lua
GetRadarEntries() -> list of MinimapRadarEntry
```

**Gives** list of [MinimapRadarEntry](../structs.md#minimapradarentry)

**Called by** 1 function of the game's Blueprints, in `WB_MinimapRadar`.

*Read in its code. From the game's own Blueprints that use it.*

### GetRadarRegisteredCount

Counts the icons with waves.

```lua
GetRadarRegisteredCount() -> integer
```

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `WB_Minimap`.

*From the game's own Blueprints that use it.*

### GetSaveUniqueId

Works out the number the save uses for a thing on the map: 320 for each area.

```lua
GetSaveUniqueId(mapId: integer, AreaId: integer, SaveId: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `mapId` | integer | the map |
| `AreaId` | integer | the area |
| `SaveId` | integer | its number within the area |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### GetSaveUniqueIdFromDataId

Gives the number the save uses for an icon.

```lua
GetSaveUniqueIdFromDataId(mapId: integer, AreaId: integer, POIType: E_MINIMAP_POI_TYPE, icon: E_MINIMAP_POI_ICON, DataId: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `mapId` | integer | the map |
| `AreaId` | integer | the area |
| `POIType` | [E_MINIMAP_POI_TYPE](../enums.md#e_minimap_poi_type) | the kind of thing |
| `icon` | [E_MINIMAP_POI_ICON](../enums.md#e_minimap_poi_icon) | must not be `"E_MINIMAP_POI_ICON_NONE"` |
| `DataId` | integer | its number |

**Gives** the number; -1 if there is none

**Called by** 23 functions of the game's Blueprints, among them `MM_M016_E0890_Direct`, `MM_M061_E0243`, `MM_M061_E0250_2`, `BP_EventMiman`.

*Read in its code. From the game's own Blueprints that use it.*

### GetShowFlagFromMapId

The same by map and number.

```lua
GetShowFlagFromMapId(mapId: integer, AreaId: integer, SaveId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `mapId` | integer | the map |
| `AreaId` | integer | the area |
| `SaveId` | integer | its number within the area |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### GetShowFlagFromUniqueId

Tells whether something was found, as the save remembers it.

```lua
GetShowFlagFromUniqueId(SaveUniqueId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `SaveUniqueId` | integer | its number in the save |

**Gives** boolean

**Called by** 2 functions of the game's Blueprints, in `BP_EventMiman`, `MapDaathEnemyBase`.

*Read in its code. From the game's own Blueprints that use it.*

### GetShowingId

Tells which map the screen shows.

```lua
GetShowingId() -> OutMapId: integer, OutAreaId: integer
```

**Gives** the map and the area

**Called by** 22 functions of the game's Blueprints, among them `BP_MinimapDebug_FogGridCloseAll`, `BP_MinimapDebug_FogGridOpenAll`, `BP_GardenManager`, `BP_GardenTalk`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetStaticMinimapEntry

Gives an icon of the tables.

```lua
GetStaticMinimapEntry(mapId: integer, AreaId: integer, POIType: E_MINIMAP_POI_TYPE, DataId: integer) -> MinimapPOIEntry, Found: boolean
```

| Takes | Type | |
| --- | --- | --- |
| `mapId` | integer | the map |
| `AreaId` | integer | the area |
| `POIType` | [E_MINIMAP_POI_TYPE](../enums.md#e_minimap_poi_type) | the kind of thing |
| `DataId` | integer | its number |

**Gives** the icon and whether there is one

**Called by** 6 functions of the game's Blueprints, in `BP_MapDebugManualWarpActor`, `BP_EventScriptBase`.

*From the game's own Blueprints that use it.*

### GetStaticMinimapEntryBySaveUniqueId

The same by the number the save uses.

```lua
GetStaticMinimapEntryBySaveUniqueId(mapId: integer, AreaId: integer, SaveUniqueId: integer) -> MinimapPOIEntry, Found: boolean
```

| Takes | Type | |
| --- | --- | --- |
| `mapId` | integer | the map |
| `AreaId` | integer | the area |
| `SaveUniqueId` | integer | its number in the save |

**Gives** the icon and whether there is one

**Called by** no Blueprint of the game.

*Read in its code.*

### GetTopCameraIconEntries

Lists the icons of the view from above.

```lua
GetTopCameraIconEntries() -> list of Map3DIconEntry
```

**Gives** list of [Map3DIconEntry](../structs.md#map3diconentry)

**Called by** 1 function of the game's Blueprints, in `WB_TopCameraIcon`.

*Read in its code. From the game's own Blueprints that use it.*

### GetTopCameraPlayerIcon

Gives the player's own icon there.

```lua
GetTopCameraPlayerIcon() -> Map3DIconEntry
```

**Gives** [Map3DIconEntry](../structs.md#map3diconentry)

**Called by** 2 functions of the game's Blueprints, in `WB_TopCameraIcon`.

*Read in its code. From the game's own Blueprints that use it.*

### InitAfterResource

Puts the parts together once the tables are read.

```lua
InitAfterResource()
```

**Called by** 1 function of the game's Blueprints, in `ProjectGameInstance`.

*From the game's own Blueprints that use it.*

### IsIconHideByUI

Tells whether the player hid a kind of icon in the map's legend.

```lua
IsIconHideByUI(icon: E_MINIMAP_POI_ICON) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `icon` | [E_MINIMAP_POI_ICON](../enums.md#e_minimap_poi_icon) | the kind of icon |

**Gives** boolean

**Called by** 2 functions of the game's Blueprints, in `WB_MinimapPointOfInterest`, `WB_TopCameraIcon`.

*Read in its code. From the game's own Blueprints that use it.*

### IsPlayerId

Tells whether the player is on a map. An area of -1 fits every area.

```lua
IsPlayerId(mapId: integer, AreaId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `mapId` | integer | the map |
| `AreaId` | integer | the area |

**Gives** boolean

**Called by** 3 functions of the game's Blueprints, in `WB_Minimap`.

*Read in its code. From the game's own Blueprints that use it.*

### IsShowingPlayerId

Tells whether the screen shows the map the player is on.

```lua
IsShowingPlayerId() -> boolean
```

**Gives** boolean

**Called by** 6 functions of the game's Blueprints, in `WB_Minimap`, `WB_MinimapPointOfInterest`.

*From the game's own Blueprints that use it.*

### IsVisibleByFogGrid

Tells whether a place is no longer in the fog.

```lua
IsVisibleByFogGrid(mapId: integer, AreaId: integer, Location: Vector) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `mapId` | integer | the map |
| `AreaId` | integer | the area |
| `Location` | [Vector](../engine/values.md#vector) | the place |

**Gives** boolean

**Called by** 11 functions of the game's Blueprints, among them `MM_M030_EM1780`, `MM_M062_EM1806`, `MM_M062_EM1806_NewRoute`, `MM_M060_EM2700`.

*Read in its code. From the game's own Blueprints that use it.*

### IsVisibleByFogGridRadius

Tells whether a circle is no longer in the fog.

```lua
IsVisibleByFogGridRadius(mapId: integer, AreaId: integer, Location: Vector, Radius: number) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `mapId` | integer | the map |
| `AreaId` | integer | the area |
| `Location` | [Vector](../engine/values.md#vector) | the place |
| `Radius` | number | how wide |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### MakeUpAreaTable

Reads the settings of the maps when the game starts.

```lua
MakeUpAreaTable(pObject: Object, pOverrideObject: Object)
```

| Takes | Type | |
| --- | --- | --- |
| `pObject` | Object | the table |
| `pOverrideObject` | Object | the table with the story's changes |

**Called by** 1 function of the game's Blueprints, in `ProjectGameInstance`.

*From the game's own Blueprints that use it.*

### MakeUpIconHelp

Reads the legend when the game starts.

```lua
MakeUpIconHelp(pTable: Object, pNameMessage: ScriptMessageAsset, pHelpMessage: ScriptMessageAsset)
```

| Takes | Type | |
| --- | --- | --- |
| `pTable` | Object | the table |
| `pNameMessage` | ScriptMessageAsset | the names |
| `pHelpMessage` | ScriptMessageAsset | the explanations |

**Called by** 1 function of the game's Blueprints, in `ProjectGameInstance`.

*From the game's own Blueprints that use it.*

### MakeUpMapSelect

Reads the choice of maps when the game starts.

```lua
MakeUpMapSelect(pObject: Object)
```

| Takes | Type | |
| --- | --- | --- |
| `pObject` | Object | the table |

**Called by** 1 function of the game's Blueprints, in `ProjectGameInstance`.

*From the game's own Blueprints that use it.*

### PrintLog

A help for the makers; it does nothing in the retail game.

```lua
PrintLog()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### RegisterDynamicPOI

Puts an icon on the map for an actor. It follows the actor.

```lua
RegisterDynamicPOI(InParam: MinimapPOIParam, Owner: Actor, Show3D: boolean, WorldLocationOffset: Vector)
```

| Takes | Type | |
| --- | --- | --- |
| `InParam` | [MinimapPOIParam](../structs.md#minimappoiparam) | the icon: `m_POIType` the kind of thing, `m_MinimapIcon` the picture, `m_MapID` and `m_AreaId` the map, `m_HideInOtherMap` true to show it only there, `m_ShowFar` true to keep it at the edge when it is far away, `m_WorldLocation` where |
| `Owner` | Actor | the actor |
| `Show3D` | boolean | true to let it float in the world too |
| `WorldLocationOffset` | [Vector](../engine/values.md#vector) | how far from the actor it floats |

**Called by** 7 functions of the game's Blueprints, among them `BP_EncountAreaSpawner`, `BP_GardenManager`, `BP_GardenTalk`, `BP_Garden_PlayerTalk`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### RegisterMinimapIconTableAll

Reads the tables with the icons when the game starts.

```lua
RegisterMinimapIconTableAll(DataTable: DataTable)
```

| Takes | Type | |
| --- | --- | --- |
| `DataTable` | DataTable | the table that lists them |

**Called by** 1 function of the game's Blueprints, in `ProjectGameInstance`.

*From the game's own Blueprints that use it.*

### RegisterRadarByDataId

Lets waves go out from an icon, as for a quest's goal.

```lua
RegisterRadarByDataId(mapId: integer, AreaId: integer, POIType: E_MINIMAP_POI_TYPE, DataId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `mapId` | integer | the map |
| `AreaId` | integer | the area |
| `POIType` | [E_MINIMAP_POI_TYPE](../enums.md#e_minimap_poi_type) | the kind of thing |
| `DataId` | integer | its number |

**Gives** boolean

**Called by** 9 functions of the game's Blueprints, among them `MM_M061_E0242`, `MM_M061_EM0028`, `MM_M200_EN0100`, `MM_M062_EM1132`.

*From the game's own Blueprints that use it.*

### RegisterRadarBySaveUniqueId

The same by the number the save uses.

```lua
RegisterRadarBySaveUniqueId(mapId: integer, AreaId: integer, SaveUniqueId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `mapId` | integer | the map |
| `AreaId` | integer | the area |
| `SaveUniqueId` | integer | its number in the save |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### RemoveRadarAll

Ends all waves.

```lua
RemoveRadarAll() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `WB_Minimap`.

*Read in its code. From the game's own Blueprints that use it.*

### RemoveRadarByDataId

Ends the waves of an icon.

```lua
RemoveRadarByDataId(mapId: integer, AreaId: integer, POIType: E_MINIMAP_POI_TYPE, DataId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `mapId` | integer | the map |
| `AreaId` | integer | the area |
| `POIType` | [E_MINIMAP_POI_TYPE](../enums.md#e_minimap_poi_type) | the kind of thing |
| `DataId` | integer | its number |

**Gives** boolean

**Called by** 9 functions of the game's Blueprints, among them `MM_M063_EM0070`, `MM_M061_E0242`, `MM_M061_EM0028`, `MM_M200_EN0100`.

*From the game's own Blueprints that use it.*

### RemoveRadarBySaveUniqueId

The same by the number the save uses.

```lua
RemoveRadarBySaveUniqueId(mapId: integer, AreaId: integer, SaveUniqueId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `mapId` | integer | the map |
| `AreaId` | integer | the area |
| `SaveUniqueId` | integer | its number in the save |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### ResetDynamicPOI

Takes all icons of actors away.

```lua
ResetDynamicPOI()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### SearchItem

Gives the settings of a map: its size, zoom and picture.

```lua
SearchItem(mapId: integer, AreaId: integer) -> MinimapAreaTableItem
```

| Takes | Type | |
| --- | --- | --- |
| `mapId` | integer | the map |
| `AreaId` | integer | the area |

**Gives** [MinimapAreaTableItem](../structs.md#minimapareatableitem)

**Called by** 1 function of the game's Blueprints, in `WB_Minimap`.

*Read in its code. From the game's own Blueprints that use it.*

### SetCoasterLineMaterial

Sets the material the rails are drawn with.

```lua
SetCoasterLineMaterial(MaterialInterface: MaterialInterface)
```

| Takes | Type | |
| --- | --- | --- |
| `MaterialInterface` | MaterialInterface | the material |

**Called by** 1 function of the game's Blueprints, in `WB_MinimapCoasterLIne`.

*Read in its code. From the game's own Blueprints that use it.*

### SetCoasterLineMinimapImageAndMaterial

The same for the small map.

```lua
SetCoasterLineMinimapImageAndMaterial(Image: Image, MaterialInterface: MaterialInterface)
```

| Takes | Type | |
| --- | --- | --- |
| `Image` | Image | the image it is drawn into |
| `MaterialInterface` | MaterialInterface | the material |

**Called by** 1 function of the game's Blueprints, in `WB_MinimapCoasterLIne`.

*Read in its code. From the game's own Blueprints that use it.*

### SetControlActorToStatic

Lets an icon of the tables follow an actor.

```lua
SetControlActorToStatic(mapId: integer, AreaId: integer, POIType: E_MINIMAP_POI_TYPE, DataId: integer, ControlActor: Actor) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `mapId` | integer | the map |
| `AreaId` | integer | the area |
| `POIType` | [E_MINIMAP_POI_TYPE](../enums.md#e_minimap_poi_type) | the kind of thing |
| `DataId` | integer | its number |
| `ControlActor` | Actor | the actor |

**Gives** boolean

**Called by** 3 functions of the game's Blueprints, in `BP_DG_RotateSwitch`, `Gimic_Chest_Base`, `BP_wheel_gateA`.

*Read in its code. From the game's own Blueprints that use it.*

### SetFootprintDistance

Sets how far apart the footprints are.

```lua
SetFootprintDistance(targetDistance: number)
```

| Takes | Type | |
| --- | --- | --- |
| `targetDistance` | number | the distance |

**Called by** 2 functions of the game's Blueprints, in `BP_MinimapDebug_FootprintDistance`, `WB_Minimap`.

*From the game's own Blueprints that use it.*

### SetIconFogGridFlagFromDataId

The same by the thing's kind and number.

```lua
SetIconFogGridFlagFromDataId(mapId: integer, AreaId: integer, POIType: E_MINIMAP_POI_TYPE, DataId: integer, ShowFlag: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `mapId` | integer | the map |
| `AreaId` | integer | the area |
| `POIType` | [E_MINIMAP_POI_TYPE](../enums.md#e_minimap_poi_type) | the kind of thing |
| `DataId` | integer | its number |
| `ShowFlag` | boolean | true for yes |

**Called by** 71 functions of the game's Blueprints, among them `BP_JakyoEvent`, `MM_EM2330`, `MM_EM2350`, `MM_EM2570`.

*Read in its code. From the game's own Blueprints that use it.*

### SetIconFogGridFlagFromUniqueId

Lets an icon show through the fog, or not.

```lua
SetIconFogGridFlagFromUniqueId(SaveUniqueId: integer, ShowFlag: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `SaveUniqueId` | integer | its number in the save |
| `ShowFlag` | boolean | true for yes |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetIconHideByUI

Hides or shows a kind of icon.

```lua
SetIconHideByUI(icon: E_MINIMAP_POI_ICON, IsHide: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `icon` | [E_MINIMAP_POI_ICON](../enums.md#e_minimap_poi_icon) | the kind of icon |
| `IsHide` | boolean | true to hide it |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetIconHideByUIAll

Hides or shows all kinds.

```lua
SetIconHideByUIAll(IsHide: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `IsHide` | boolean | true to hide it |

**Called by** 1 function of the game's Blueprints, in `WB_MapIconHelpList`.

*Read in its code. From the game's own Blueprints that use it.*

### SetIconMaterial

Sets the material the icons are drawn with.

```lua
SetIconMaterial(MaterialInterface: MaterialInterface)
```

| Takes | Type | |
| --- | --- | --- |
| `MaterialInterface` | MaterialInterface | the material |

**Called by** 1 function of the game's Blueprints, in `WB_MinimapPointOfInterest`.

*From the game's own Blueprints that use it.*

### SetMapSelectReachFlag

Notes that the player was on a map.

```lua
SetMapSelectReachFlag(mapId: integer, AreaId: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `mapId` | integer | the map |
| `AreaId` | integer | the area |

**Called by** 1 function of the game's Blueprints, in `MapCommonCtrl`.

*From the game's own Blueprints that use it.*

### SetMapSelectReachFlagAll

Notes that for every map.

```lua
SetMapSelectReachFlagAll(Value: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `Value` | boolean | true for yes |

> [!WARNING]
> The save keeps it.

**Called by** 2 functions of the game's Blueprints, in `BP_MinimapDebug_MapSelectCloseAll`, `BP_MinimapDebug_MapSelectOpenAll`.

*Read in its code. From the game's own Blueprints that use it.*

### SetPlayerId

Notes which map the player is on.

```lua
SetPlayerId(mapId: integer, AreaId: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `mapId` | integer | the map |
| `AreaId` | integer | the area |

**Called by** 4 functions of the game's Blueprints, in `MapCommonCtrl`, `BP_GardenManager`, `BP_MapUICtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetShowFlagAll

Notes that everything on every map was found, or nothing.

```lua
SetShowFlagAll(ShowFlag: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `ShowFlag` | boolean | true for yes |

> [!WARNING]
> The save keeps it.

**Called by** 2 functions of the game's Blueprints, in `BP_MinimapDebug_SaveCloseAll`, `BP_MinimapDebug_SaveOpenAll`.

*Read in its code. From the game's own Blueprints that use it.*

### SetShowFlagFromMapId

The same by map and number.

```lua
SetShowFlagFromMapId(mapId: integer, AreaId: integer, SaveId: integer, ShowFlag: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `mapId` | integer | the map |
| `AreaId` | integer | the area |
| `SaveId` | integer | its number within the area |
| `ShowFlag` | boolean | true for yes |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetShowFlagFromUniqueId

Notes that something was found.

```lua
SetShowFlagFromUniqueId(SaveUniqueId: integer, ShowFlag: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `SaveUniqueId` | integer | its number in the save |
| `ShowFlag` | boolean | true for yes |

**Called by** 23 functions of the game's Blueprints, among them `MM_M016_E0890_Direct`, `MM_M061_E0243`, `MM_M061_E0250_2`, `BP_EventMiman`.

*Read in its code. From the game's own Blueprints that use it.*

### SetShowingId

Changes which map the screen shows.

```lua
SetShowingId(mapId: integer, AreaId: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `mapId` | integer | the map |
| `AreaId` | integer | the area |

**Called by** 2 functions of the game's Blueprints, in `BP_MapUICtrl`, `WB_Minimap`.

*Read in its code. From the game's own Blueprints that use it.*

### StartCoasterLineMinimapMode

Shows the rail the player rides on the small map.

```lua
StartCoasterLineMinimapMode(DataId: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `DataId` | integer | the rail |

**Called by** 1 function of the game's Blueprints, in `WB_Minimap`.

*Read in its code. From the game's own Blueprints that use it.*

### StartCoasterLineMode

Shows the rails of the Magatsu Rails on the large map.

```lua
StartCoasterLineMode()
```

**Called by** 1 function of the game's Blueprints, in `WB_Minimap`.

*Read in its code. From the game's own Blueprints that use it.*

### ToggleIconHideByUI

Turns a kind of icon on or off.

```lua
ToggleIconHideByUI(icon: E_MINIMAP_POI_ICON)
```

| Takes | Type | |
| --- | --- | --- |
| `icon` | [E_MINIMAP_POI_ICON](../enums.md#e_minimap_poi_icon) | the kind of icon |

**Called by** 2 functions of the game's Blueprints, in `WB_MapIconHelpList`.

*Read in its code. From the game's own Blueprints that use it.*

### UnregisterDynamicPOIByOwner

Takes the icon of an actor away.

```lua
UnregisterDynamicPOIByOwner(Owner: Actor) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Owner` | Actor | the actor |

**Gives** false if it had none

**Called by** 7 functions of the game's Blueprints, among them `MapSymbolBaseCompornent`, `BP_GardenDevil`, `BP_GardenManager`, `BP_NaviDevilGimmick_IgnorePause`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### UpdateByPlayerMovement

Lifts the fog and notes the footprints while the player walks. The map calls it every picture.

```lua
UpdateByPlayerMovement(PlayerTransform: Transform, DeltaTime: number, mapId: integer, AreaId: integer, FogGridOpenRadius: number, CanvasSize: Vector)
```

| Takes | Type | |
| --- | --- | --- |
| `PlayerTransform` | [Transform](../engine/values.md#transform) | where the player is and looks |
| `DeltaTime` | number | seconds since the last picture |
| `mapId` | integer | the map |
| `AreaId` | integer | the area |
| `FogGridOpenRadius` | number | how far the fog lifts |
| `CanvasSize` | [Vector](../engine/values.md#vector) | the size on the screen |

**Called by** 1 function of the game's Blueprints, in `WB_Minimap`.

*Read in its code. From the game's own Blueprints that use it.*

### UpdateFogGridTexture

Draws the fog of a map into a picture.

```lua
UpdateFogGridTexture(TargetTexture: Texture, mapId: integer, AreaId: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `TargetTexture` | Texture | the picture |
| `mapId` | integer | the map |
| `AreaId` | integer | the area |

**Called by** 1 function of the game's Blueprints, in `WB_Minimap`.

*Read in its code. From the game's own Blueprints that use it.*

### UpdateFootprintByPlayerMovement

Only the footprints.

```lua
UpdateFootprintByPlayerMovement(PlayerTransform: Transform, DeltaTime: number, mapId: integer, AreaId: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `PlayerTransform` | [Transform](../engine/values.md#transform) | where the player is and looks |
| `DeltaTime` | number | seconds since the last picture |
| `mapId` | integer | the map |
| `AreaId` | integer | the area |

**Called by** no Blueprint of the game.

*Read in its code.*

### UpdateIconRenderImages

Moves those images to where the icons are.

```lua
UpdateIconRenderImages()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### UpdateMap3DIcon

Works out which of them are near enough.

```lua
UpdateMap3DIcon(PlayerLocation: Vector)
```

| Takes | Type | |
| --- | --- | --- |
| `PlayerLocation` | [Vector](../engine/values.md#vector) | where the player is |

**Called by** 1 function of the game's Blueprints, in `WB_Map3DICon`.

*Read in its code. From the game's own Blueprints that use it.*

### UpdateRender

Works out what the map shows now.

```lua
UpdateRender(RenderParam: MinimapRenderParam)
```

| Takes | Type | |
| --- | --- | --- |
| `RenderParam` | [MinimapRenderParam](../structs.md#minimaprenderparam) | what the screen shows: the size, the middle and the zoom |

**Called by** 2 functions of the game's Blueprints, in `WB_Minimap`.

*Read in its code. From the game's own Blueprints that use it.*

### UpdateTopCameraIcon

Works out where they are.

```lua
UpdateTopCameraIcon(CameraLocation: Vector, CameraRotateZ: number, HeroLocation: Vector, HeroRotateZ: number)
```

| Takes | Type | |
| --- | --- | --- |
| `CameraLocation` | [Vector](../engine/values.md#vector) | where the camera is |
| `CameraRotateZ` | number | where it looks |
| `HeroLocation` | [Vector](../engine/values.md#vector) | where the protagonist is |
| `HeroRotateZ` | number | where the protagonist looks |

**Called by** 1 function of the game's Blueprints, in `WB_TopCameraIcon`.

*Read in its code. From the game's own Blueprints that use it.*

### WorldToScreenScale

Works out how much of the screen a piece of the world takes.

```lua
WorldToScreenScale(Dimensions: Vector, CanvasSize: Vector, Zoom: number) -> Vector
```

| Takes | Type | |
| --- | --- | --- |
| `Dimensions` | [Vector](../engine/values.md#vector) | the size of the map in the world |
| `CanvasSize` | [Vector](../engine/values.md#vector) | the size on the screen |
| `Zoom` | number | how close |

**Gives** [Vector](../engine/values.md#vector)

**Called by** no Blueprint of the game.

*Read in its code.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `m_Map3DIconNum` | integer | how many marks float in the world now |  |
| `m_FogGridManager` | MinimapFogGridManager | its parts: the fog, the icons, the footprints, the pictures, the choice of a map, the legend, the arrows at the edge, the signs over heads, the rails on the large map and on the small one |  |
| `m_Map3DIconEntries` | list of [Map3DIconEntry](../structs.md#map3diconentry) | these marks |  |
| `m_POIManager` | MinimapPOIManager | its parts: the fog, the icons, the footprints, the pictures, the choice of a map, the legend, the arrows at the edge, the signs over heads, the rails on the large map and on the small one |  |
| `m_FootprintManager` | MinimapFootprintManager | its parts: the fog, the icons, the footprints, the pictures, the choice of a map, the legend, the arrows at the edge, the signs over heads, the rails on the large map and on the small one |  |
| `m_BGTextureManager` | MinimapBGTextureManager | its parts: the fog, the icons, the footprints, the pictures, the choice of a map, the legend, the arrows at the edge, the signs over heads, the rails on the large map and on the small one |  |
| `m_MapSelectManager` | MapSelectManager | its parts: the fog, the icons, the footprints, the pictures, the choice of a map, the legend, the arrows at the edge, the signs over heads, the rails on the large map and on the small one |  |
| `m_IconHelpManager` | MinimapIconHelpManager | its parts: the fog, the icons, the footprints, the pictures, the choice of a map, the legend, the arrows at the edge, the signs over heads, the rails on the large map and on the small one |  |
| `m_RadarManager` | MinimapRadarManager | its parts: the fog, the icons, the footprints, the pictures, the choice of a map, the legend, the arrows at the edge, the signs over heads, the rails on the large map and on the small one |  |
| `m_PopUpIconManager` | PopUpIconManager | its parts: the fog, the icons, the footprints, the pictures, the choice of a map, the legend, the arrows at the edge, the signs over heads, the rails on the large map and on the small one |  |
| `m_CoasterLineManager` | MinimapCoasterLineManager | its parts: the fog, the icons, the footprints, the pictures, the choice of a map, the legend, the arrows at the edge, the signs over heads, the rails on the large map and on the small one |  |
| `m_CoasterLineMinimap` | MinimapCoasterLineMinimap | its parts: the fog, the icons, the footprints, the pictures, the choice of a map, the legend, the arrows at the edge, the signs over heads, the rails on the large map and on the small one |  |
| `m_AreaTable` | [MinimapAreaTable](../structs.md#minimapareatable) | how each area of each map is drawn |  |
| `m_TopCameraIconEntries` | list of [Map3DIconEntry](../structs.md#map3diconentry) | the marks in the view from above |  |
| `m_PlayerScreenLocation` | [Vector](../engine/values.md#vector) | where the player's mark is on the screen |  |
