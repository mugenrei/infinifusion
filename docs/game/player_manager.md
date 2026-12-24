# Which figure the player is

`smtvv.player_manager`, the game's `BPL_PlayerManager`, a Blueprint the game loads when it needs it.

The map has four figures for the player and shows one: `"E_SYOUNEN"` the human, `"E_NITIJYO"` the human of everyday life, `"E_NAHOBINO"` the Nahobino, `"E_HEPPIRI"` another figure of the human. A Blueprint.

| Function | What it does |
| --- | --- |
| [`GetActivePlayer`](#getactiveplayer) | Gives the figure the player is now, and which of the four it is. |
| [`GetPlayer`](#getplayer) | Gives one of the four figures, or `nil`. |
| [`IsActive`](#isactive) | Tells whether one of the four figures is shown. |
| [`PlayerChange`](#playerchange) | Makes the player another of the four figures. |
| [`PlayerCharaActive`](#playercharaactive) | Shows one of the four figures at a place. |
| [`PlayerCharaDeactive`](#playercharadeactive) | Puts one of the four figures away. |
| [`PlayerCharaReActive`](#playercharareactive) | Shows one of the four figures where it was put away. |
| [`SaveTokyoPlayer`](#savetokyoplayer) | Remembers where the player stands on the map of Tokyo. |
| [`SetController`](#setcontroller) | Gives the player's keys to one of the four figures. |
| [`TokyoPlayerCh`](#tokyoplayerch) | Makes the player another of the four figures on the map of Tokyo. |

### GetActivePlayer

Gives the figure the player is now, and which of the four it is.

```lua
smtvv.player_manager.GetActivePlayer() -> Player: PlayerBase_C, E_Type: E_PLAYER_MANAGER_TYPE
```

**Gives** `Player` (PlayerBase_C), `E_Type` ([E_PLAYER_MANAGER_TYPE](enums.md#e_player_manager_type))

```lua
local figure, which = smtvv.player_manager.GetActivePlayer()
```

**Called by** 53 functions of the game's Blueprints, among them `PlayerPlaceInField`, `BP_EventBase`, `BP_EventScript`, `BP_DG_m038_KeyFreeParticle`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetPlayer

Gives one of the four figures, or `nil`.

```lua
smtvv.player_manager.GetPlayer(Selection: E_PLAYER_MANAGER_TYPE) -> AsPlayer Base: PlayerBase_C
```

| Takes | Type | |
| --- | --- | --- |
| `Selection` | [E_PLAYER_MANAGER_TYPE](enums.md#e_player_manager_type) | which of the four |

**Gives** `AsPlayer Base` (PlayerBase_C)

**Called by** 9 functions of the game's Blueprints, in `BattlePartySystem`, `BPL_PlayerManager`, `PlayerManager`, `MapDevilSpawnerCtrl`.

*From the game's own Blueprints that use it. Seen in the running game.*

### IsActive

Tells whether one of the four figures is shown.

```lua
smtvv.player_manager.IsActive(PlayerType: E_PLAYER_MANAGER_TYPE) -> IsActive: boolean
```

| Takes | Type | |
| --- | --- | --- |
| `PlayerType` | [E_PLAYER_MANAGER_TYPE](enums.md#e_player_manager_type) | which of the four |

**Gives** `IsActive` (boolean)

In the game: `IsActive("E_SYOUNEN")` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### PlayerChange

Makes the player another of the four figures.

```lua
smtvv.player_manager.PlayerChange(Select: E_PLAYER_MANAGER_TYPE, IsBattle: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `Select` | [E_PLAYER_MANAGER_TYPE](enums.md#e_player_manager_type) | which of the four |
| `IsBattle` | boolean | true during a battle |

**Called by** 10 functions of the game's Blueprints, among them `BattlePartySystem`, `Pla630`, `Pla901`, `BP_MapDebug_PlayerAlice`.

*From the game's own Blueprints that use it.*

### PlayerCharaActive

Shows one of the four figures at a place.

```lua
smtvv.player_manager.PlayerCharaActive(Selection: E_PLAYER_MANAGER_TYPE, NewTransform: Transform) -> Ret: Pawn
```

| Takes | Type | |
| --- | --- | --- |
| `Selection` | [E_PLAYER_MANAGER_TYPE](enums.md#e_player_manager_type) | which of the four |
| `NewTransform` | [Transform](engine/values.md#transform) | the place |

**Gives** `Ret` (Pawn)

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### PlayerCharaDeactive

Puts one of the four figures away.

```lua
smtvv.player_manager.PlayerCharaDeactive(Selection: E_PLAYER_MANAGER_TYPE) -> Ret: Pawn
```

| Takes | Type | |
| --- | --- | --- |
| `Selection` | [E_PLAYER_MANAGER_TYPE](enums.md#e_player_manager_type) | which of the four |

**Gives** `Ret` (Pawn)

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### PlayerCharaReActive

Shows one of the four figures where it was put away.

```lua
smtvv.player_manager.PlayerCharaReActive(PlayerType: E_PLAYER_MANAGER_TYPE)
```

| Takes | Type | |
| --- | --- | --- |
| `PlayerType` | [E_PLAYER_MANAGER_TYPE](enums.md#e_player_manager_type) | which of the four |

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### SaveTokyoPlayer

Remembers where the player stands on the map of Tokyo.

```lua
smtvv.player_manager.SaveTokyoPlayer()
```

**Called by** 1 function of the game's Blueprints, in `MapCommonCtrl`.

*From the game's own Blueprints that use it.*

### SetController

Gives the player's keys to one of the four figures.

```lua
smtvv.player_manager.SetController(type: E_PLAYER_MANAGER_TYPE)
```

| Takes | Type | |
| --- | --- | --- |
| `type` | [E_PLAYER_MANAGER_TYPE](enums.md#e_player_manager_type) | which of the four |

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### TokyoPlayerCh

Makes the player another of the four figures on the map of Tokyo.

```lua
smtvv.player_manager.TokyoPlayerCh(Select: E_PLAYER_MANAGER_TYPE, TokyoReturn: boolean, IsBtl: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `Select` | [E_PLAYER_MANAGER_TYPE](enums.md#e_player_manager_type) | which of the four |
| `TokyoReturn` | boolean | true when they come back to it |
| `IsBtl` | boolean | true during a battle |

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*
