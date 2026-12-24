# What the game asks an area with demons

`/Script/Project.BPI_EncountAreaCpp`, a kind of `Interface`.

Every area with demons answers these. How an area chooses its demons is in [the rules of the demons on the map](../rules/map-demons.md).

| Function | What it does |
| --- | --- |
| [`BPI_AreaIn_cpp`](#bpi_areain_cpp) | Lets the area's demons appear. |
| [`BPI_AreaOut_cpp`](#bpi_areaout_cpp) | Lets them go. |
| [`BPI_CalcReturnSymbol_cpp`](#bpi_calcreturnsymbol_cpp) | Lets those that must go disappear. |
| [`BPI_CalcSpawnSymbol_cpp`](#bpi_calcspawnsymbol_cpp) | Lets one more appear, if one is missing. |
| [`BPI_CheckAreaIn_cpp`](#bpi_checkareain_cpp) | Tells whether they are there. |
| [`BPI_CheckDaathSpawnType_cpp`](#bpi_checkdaathspawntype_cpp) | Tells whether they come by how near the player is, as in Da'at. |
| [`BPI_CheckGenerator_cpp`](#bpi_checkgenerator_cpp) | Tells whether something there makes new ones all the time. |
| [`BPI_CheckIgnorePause_cpp`](#bpi_checkignorepause_cpp) | Tells whether they go on while the map stands still: always no. |
| [`BPI_CheckRoomGuardian_cpp`](#bpi_checkroomguardian_cpp) | Tells whether one guards a room. |
| [`BPI_CheckTimeAttack_cpp`](#bpi_checktimeattack_cpp) | Tells whether the area belongs to a mission against the clock. |
| [`BPI_GetNowSymbolNum_cpp`](#bpi_getnowsymbolnum_cpp) | Counts them. |
| [`BPI_ProcGenerator_cpp`](#bpi_procgenerator_cpp) | Lets that work on. |
| [`BPI_ProcTimeAttack_cpp`](#bpi_proctimeattack_cpp) | Closes the area when that mission is over. |

### BPI_AreaIn_cpp

Lets the area's demons appear.

```lua
BPI_AreaIn_cpp() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### BPI_AreaOut_cpp

Lets them go.

```lua
BPI_AreaOut_cpp() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### BPI_CalcReturnSymbol_cpp

Lets those that must go disappear.

```lua
BPI_CalcReturnSymbol_cpp()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### BPI_CalcSpawnSymbol_cpp

Lets one more appear, if one is missing.

```lua
BPI_CalcSpawnSymbol_cpp()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### BPI_CheckAreaIn_cpp

Tells whether they are there.

```lua
BPI_CheckAreaIn_cpp() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### BPI_CheckDaathSpawnType_cpp

Tells whether they come by how near the player is, as in Da'at.

```lua
BPI_CheckDaathSpawnType_cpp() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### BPI_CheckGenerator_cpp

Tells whether something there makes new ones all the time.

```lua
BPI_CheckGenerator_cpp() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### BPI_CheckIgnorePause_cpp

Tells whether they go on while the map stands still: always no.

```lua
BPI_CheckIgnorePause_cpp() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### BPI_CheckRoomGuardian_cpp

Tells whether one guards a room.

```lua
BPI_CheckRoomGuardian_cpp() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### BPI_CheckTimeAttack_cpp

Tells whether the area belongs to a mission against the clock.

```lua
BPI_CheckTimeAttack_cpp() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### BPI_GetNowSymbolNum_cpp

Counts them.

```lua
BPI_GetNowSymbolNum_cpp() -> integer
```

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### BPI_ProcGenerator_cpp

Lets that work on.

```lua
BPI_ProcGenerator_cpp(DeltaTime: number) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `DeltaTime` | number | seconds since the last picture |

**Gives** always false

**Called by** no Blueprint of the game.

*Read in its code.*

### BPI_ProcTimeAttack_cpp

Closes the area when that mission is over.

```lua
BPI_ProcTimeAttack_cpp() -> boolean
```

**Gives** always false

**Called by** no Blueprint of the game.

*Read in its code.*
