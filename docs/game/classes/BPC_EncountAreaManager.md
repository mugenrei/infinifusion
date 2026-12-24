# The areas with demons

`/Script/Project.BPC_EncountAreaManager`, a kind of `ActorComponent`.

The list of the map's areas with demons, and the clock that drives them.

| Function | What it does |
| --- | --- |
| [`CheckAfterLoaded`](#checkafterloaded) | Tells whether that time still runs. |
| [`ClearEncountAreaActor`](#clearencountareaactor) | Empties the list. |
| [`GetEncountAreaActors`](#getencountareaactors) | Lists the areas. |
| [`RegisterEncountAreaActor`](#registerencountareaactor) | Adds an area. |
| [`RegisterEncountAreaActors`](#registerencountareaactors) | Sets the list. |
| [`SetPause`](#setpause) | Stops all of them, or lets them go on. |
| [`StartAfterLoadedCounter`](#startafterloadedcounter) | Starts a short time after loading. |
| [`UnregisterEncountAreaActor`](#unregisterencountareaactor) | Takes an area out. |

### CheckAfterLoaded

Tells whether that time still runs.

```lua
CheckAfterLoaded() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `MapCommonCtrl`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### ClearEncountAreaActor

Empties the list.

```lua
ClearEncountAreaActor()
```

**Called by** 1 function of the game's Blueprints, in `MapCommonCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetEncountAreaActors

Lists the areas.

```lua
GetEncountAreaActors() -> list of Actor
```

**Gives** list of Actor

**Called by** 1 function of the game's Blueprints, in `MapCommonCtrl`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### RegisterEncountAreaActor

Adds an area.

```lua
RegisterEncountAreaActor(Actor: Actor)
```

| Takes | Type | |
| --- | --- | --- |
| `Actor` | Actor | the area |

**Called by** 1 function of the game's Blueprints, in `MapCommonCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### RegisterEncountAreaActors

Sets the list.

```lua
RegisterEncountAreaActors(Actors: list of Actor)
```

| Takes | Type | |
| --- | --- | --- |
| `Actors` | list of Actor | the areas |

**Called by** 1 function of the game's Blueprints, in `MapCommonCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetPause

Stops all of them, or lets them go on.

```lua
SetPause(Pause: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `Pause` | boolean | true to stop |

**Called by** 1 function of the game's Blueprints, in `MapCommonCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### StartAfterLoadedCounter

Starts a short time after loading.

```lua
StartAfterLoadedCounter(startTime: number)
```

| Takes | Type | |
| --- | --- | --- |
| `startTime` | number | seconds |

**Called by** 1 function of the game's Blueprints, in `MapCommonCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### UnregisterEncountAreaActor

Takes an area out.

```lua
UnregisterEncountAreaActor(Actor: Actor)
```

| Takes | Type | |
| --- | --- | --- |
| `Actor` | Actor | the area |

**Called by** 1 function of the game's Blueprints, in `MapCommonCtrl`.

*Read in its code. From the game's own Blueprints that use it.*
