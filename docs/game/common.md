# Shared helpers

`smtvv.common`, the game's `BPL_Common`, a Blueprint the game loads when it needs it.

Small helpers the game's Blueprints share. A Blueprint.

| Function | What it does |
| --- | --- |
| [`ApplyNahobinoOpen`](#applynahobinoopen) | Makes the player the Nahobino, as the story's start does: the event flag and the first Miracle. |
| [`Flatten`](#flatten) | Gives a direction without its height, with the length 1. |
| [`GetDistance`](#getdistance) | Tells how far two places are from each other on the ground, without their height. |
| [`GetMapCommon`](#getmapcommon) | Gives the object that runs the map, a `MapCommonCtrl`, or `nil`. |
| [`GetMapUICtrl`](#getmapuictrl) | Gives the object that runs the map's windows, or `nil`. |
| [`HayataroPartyIn`](#hayataropartyin) | Puts Hayataro into the party. |
| [`IsPlayer`](#isplayer) | Tells whether the player steers a figure. |
| [`MaouPartyIn`](#maoupartyin) | Puts a demon into the party that comes by itself, as the story does. |
| [`RemoveHayataro`](#removehayataro) | Takes Hayataro out of the party. |
| [`RotMaskXY`](#rotmaskxy) | Gives a rotation with only its turn to the side. |
| [`SetPlayerIgnoreLookInput`](#setplayerignorelookinput) | Stops the player from turning the camera, or lets them again. |
| [`SetPlayerIgnoreMoveInput`](#setplayerignoremoveinput) | Stops the player from walking, or lets them again. |
| [`SetPlayerLevelFlat`](#setplayerlevelflat) | Sets the player's experience to what their level needs. |
| [`TraceGround`](#traceground) | Looks for the ground from a place on. |

### ApplyNahobinoOpen

Makes the player the Nahobino, as the story's start does: the event flag and the first Miracle.

```lua
smtvv.common.ApplyNahobinoOpen()
```

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### Flatten

Gives a direction without its height, with the length 1.

```lua
smtvv.common.Flatten(InVec: Vector) -> Vector
```

| Takes | Type | |
| --- | --- | --- |
| `InVec` | [Vector](engine/values.md#vector) | the direction |

**Gives** [Vector](engine/values.md#vector)

In the game: `Flatten({X = 1, Y = 2, Z = 3})` gave `{X = 0.447214, Y = 0.894427, Z = 0}` on the map and in a battle

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetDistance

Tells how far two places are from each other on the ground, without their height.

```lua
smtvv.common.GetDistance(From: Vector, To: Vector) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `From` | [Vector](engine/values.md#vector) | the first place |
| `To` | [Vector](engine/values.md#vector) | the second place |

**Gives** number

In the game: `GetDistance({X = 1, Y = 2, Z = 3}, {X = 1, Y = 2, Z = 3})` gave `0` on the map and in a battle

**Called by** 8 functions of the game's Blueprints, among them `EnemyPlaceInField`, `PlayerBase`, `ProjectPlayerCameraManager`, `NkmPlaceInFieldActor`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetMapCommon

Gives the object that runs the map, a `MapCommonCtrl`, or `nil`.

```lua
smtvv.common.GetMapCommon() -> rerutn: Actor
```

**Gives** `rerutn` (Actor)

**Called by** 552 functions of the game's Blueprints, among them `EB0210_MODECHANGE_1`, `EB0210_MODECHANGE_2`, `BattleMain`, `BP_TalkCtrl`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetMapUICtrl

Gives the object that runs the map's windows, or `nil`.

```lua
smtvv.common.GetMapUICtrl() -> MapUICtrl: Actor
```

**Gives** `MapUICtrl` (Actor)

**Called by** 179 functions of the game's Blueprints, among them `MapSubLevelManager`, `BP_MapDebug_HideMapUI`, `BP_MapDebug_KillDBase`, `BP_MapDebug_ResetDBase`.

*From the game's own Blueprints that use it. Seen in the running game.*

### HayataroPartyIn

Puts Hayataro into the party.

```lua
smtvv.common.HayataroPartyIn() -> isEntry: boolean, isBattleIn: boolean
```

**Gives** whether it could, and whether Hayataro is in the battle party

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### IsPlayer

Tells whether the player steers a figure.

```lua
smtvv.common.IsPlayer(Actor: Actor) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Actor` | Actor | the figure |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `LV_TokyoCommon`.

*From the game's own Blueprints that use it.*

### MaouPartyIn

Puts a demon into the party that comes by itself, as the story does.

```lua
smtvv.common.MaouPartyIn(devilID: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `devilID` | integer | the kind of demon, by its number |

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### RemoveHayataro

Takes Hayataro out of the party.

```lua
smtvv.common.RemoveHayataro()
```

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### RotMaskXY

Gives a rotation with only its turn to the side.

```lua
smtvv.common.RotMaskXY(Rotation: Rotator) -> Rotator
```

| Takes | Type | |
| --- | --- | --- |
| `Rotation` | [Rotator](engine/values.md#rotator) | the rotation |

**Gives** [Rotator](engine/values.md#rotator)

In the game: `RotMaskXY({Pitch = 0, Roll = 0, Yaw = 90})` gave `{Pitch = 0, Roll = 0, Yaw = 90}` on the map and in a battle

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### SetPlayerIgnoreLookInput

Stops the player from turning the camera, or lets them again.

```lua
smtvv.common.SetPlayerIgnoreLookInput(Ignore: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `Ignore` | boolean | true stops them |

> [!WARNING]
> The game counts these: every `true` needs its own `false`.

**Called by** 7 functions of the game's Blueprints, among them `BP_DebugNameEntry`, `BP_DebugResultSpawner`, `MapCommonCtrl`, `MapSymbolBaseCompornent`.

*From the game's own Blueprints that use it.*

### SetPlayerIgnoreMoveInput

Stops the player from walking, or lets them again.

```lua
smtvv.common.SetPlayerIgnoreMoveInput(Ignore: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `Ignore` | boolean | true stops them |

> [!WARNING]
> The game counts these: every `true` needs its own `false`.

```lua
smtvv.common.SetPlayerIgnoreMoveInput(true)
```

**Called by** 10 functions of the game's Blueprints, among them `BP_DebugNameEntry`, `BP_DebugResultSpawner`, `MapCommonCtrl`, `BP_DG_ShooterManager`.

*From the game's own Blueprints that use it.*

### SetPlayerLevelFlat

Sets the player's experience to what their level needs.

```lua
smtvv.common.SetPlayerLevelFlat()
```

**Called by** 1 function of the game's Blueprints, in `BPL_DebugParty`.

*From the game's own Blueprints that use it.*

### TraceGround

Looks for the ground from a place on.

```lua
smtvv.common.TraceGround(Base: Vector, Direction: Vector, Length: number, Radius: number, DrawDebugType: EDrawDebugTrace) -> Hit: boolean, Location: Vector, Normal: Vector, Surface: EPhysicalSurface
```

| Takes | Type | |
| --- | --- | --- |
| `Base` | [Vector](engine/values.md#vector) | where it starts |
| `Direction` | [Vector](engine/values.md#vector) | which way, such as `{X = 0, Y = 0, Z = -1}` |
| `Length` | number | how far at most |
| `Radius` | number | how thick the ray is; 0 for a thin one |
| `DrawDebugType` | [EDrawDebugTrace](engine/values.md#edrawdebugtrace) | `"None"` |

**Gives** whether there is something, where, which way it faces, and what it is made of

**Called by** 28 functions of the game's Blueprints, among them `BattleField`, `BattleFieldChecker`, `BattleFieldCheckerBase`, `PlayerPlaceInField`.

*From the game's own Blueprints that use it.*
