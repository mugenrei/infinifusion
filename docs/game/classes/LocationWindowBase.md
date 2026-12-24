# The name of a place

`/Script/Project.LocationWindowBase`, a kind of `Actor`.

The words that appear when you enter a place. The Blueprint is `BP_LocationWinCtrl_C`.

| Function | What it does |
| --- | --- |
| [`GetCurrentName`](#getcurrentname) | The Blueprint gives the name shown now. |
| [`GetFacilityName`](#getfacilityname) | Gives it. |
| [`GetTokyoLargeMapPlaceName`](#gettokyolargemapplacename) | Gives it. |
| [`GetType`](#gettype) | Tells where it stands. |
| [`setFacilityName`](#setfacilityname) | Sets the facility's name. |
| [`setTokyoLargeMapPlaceName`](#settokyolargemapplacename) | Sets the name of a place on the large map of Tokyo. |
| [`setType`](#settype) | Sets where it stands: on the map, in a facility, on the 2D map, or on the large map. |

### GetCurrentName

The Blueprint gives the name shown now.

```lua
GetCurrentName() -> text
```

**Gives** text

**Called by** 1 function of the game's Blueprints, in `BP_LocationWinCtrl`.

*Only from its name and types: a guess.*

### GetFacilityName

Gives it.

```lua
GetFacilityName() -> text
```

**Gives** text

**Called by** 1 function of the game's Blueprints, in `BP_LocationWinCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetTokyoLargeMapPlaceName

Gives it.

```lua
GetTokyoLargeMapPlaceName() -> text
```

**Gives** text

**Called by** 1 function of the game's Blueprints, in `BP_LocationWinCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetType

Tells where it stands.

```lua
GetType() -> E_LOCATION_WINDOW_TYPE
```

**Gives** [E_LOCATION_WINDOW_TYPE](../enums.md#e_location_window_type)

**Called by** 1 function of the game's Blueprints, in `BP_LocationWinCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### setFacilityName

Sets the facility's name.

```lua
setFacilityName(InText: text)
```

| Takes | Type | |
| --- | --- | --- |
| `InText` | text | the name |

**Called by** 1 function of the game's Blueprints, in `BP_LocationWinCtrl`.

*From the game's own Blueprints that use it.*

### setTokyoLargeMapPlaceName

Sets the name of a place on the large map of Tokyo.

```lua
setTokyoLargeMapPlaceName(InText: text)
```

| Takes | Type | |
| --- | --- | --- |
| `InText` | text | the name |

**Called by** 1 function of the game's Blueprints, in `BP_LocationWinCtrl`.

*From the game's own Blueprints that use it.*

### setType

Sets where it stands: on the map, in a facility, on the 2D map, or on the large map.

```lua
setType(InType: E_LOCATION_WINDOW_TYPE)
```

| Takes | Type | |
| --- | --- | --- |
| `InType` | [E_LOCATION_WINDOW_TYPE](../enums.md#e_location_window_type) | which |

**Called by** 1 function of the game's Blueprints, in `BP_LocationWinCtrl`.

*Read in its code. From the game's own Blueprints that use it.*
