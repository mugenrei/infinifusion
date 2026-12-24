# Pieces in chests

`smtvv.piece_data`, the game's `BPL_PieceData`.

What the small chests on the maps give: items, Macca, healing, Magatsuhi. The game can also count pieces of an item, ten of which make one; it has no Blueprint that uses that.

| Function | What it does |
| --- | --- |
| [`AddPieceHaveNum`](#addpiecehavenum) | Adds pieces of an item. Ten make a whole one. |
| [`GetPieceData`](#getpiecedata) | Gives what a piece is: its kind, the item and how many. |
| [`GetPieceHaveFlag`](#getpiecehaveflag) | Tells whether the party ever got a piece of an item. |
| [`GetPieceHaveNum`](#getpiecehavenum) | Tells how many pieces of an item the party has. |
| [`GetPieceMajorType`](#getpiecemajortype) | Tells whether a piece is kept or works at once. |
| [`GetPieceType`](#getpiecetype) | Tells what kind of thing a piece is. |
| [`SetPieceHaveFlag`](#setpiecehaveflag) | Notes whether the party ever got a piece of an item. |
| [`SetPieceHaveNum`](#setpiecehavenum) | Sets how many pieces of an item the party has. |
| [`SpawnMovePieceActor`](#spawnmovepieceactor) | Puts one of the pieces that fly to the player into the world. |

### AddPieceHaveNum

Adds pieces of an item. Ten make a whole one.

```lua
smtvv.piece_data.AddPieceHaveNum(ItemId: integer, Add: integer) -> changeItemNum: integer, nextPieceNum: integer
```

| Takes | Type | |
| --- | --- | --- |
| `ItemId` | integer | the item's number |
| `Add` | integer | how many |

**Gives** how many whole items the count makes now, and how many pieces are left over

**Called by** no Blueprint of the game.

*Read in its code.*

### GetPieceData

Gives what a piece is: its kind, the item and how many.

```lua
smtvv.piece_data.GetPieceData(ID: integer) -> PieceData
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the piece's number |

**Gives** [PieceData](structs.md#piecedata)

In the game: `GetPieceData(1)` gave `{m_Num = 1, m_Param = 95, m_Type = "E_PIECE_TYPE_ITEM"}` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_Gimic_Chest_Piece`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetPieceHaveFlag

Tells whether the party ever got a piece of an item.

```lua
smtvv.piece_data.GetPieceHaveFlag(ItemId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `ItemId` | integer | the item's number |

**Gives** boolean

In the game: `GetPieceHaveFlag(1)` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetPieceHaveNum

Tells how many pieces of an item the party has.

```lua
smtvv.piece_data.GetPieceHaveNum(ItemId: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `ItemId` | integer | the item's number |

**Gives** integer

In the game: `GetPieceHaveNum(1)` gave `0` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetPieceMajorType

Tells whether a piece is kept or works at once.

```lua
smtvv.piece_data.GetPieceMajorType(ID: integer) -> E_PIECE_MAJOR_TYPE
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the piece's number |

**Gives** [E_PIECE_MAJOR_TYPE](enums.md#e_piece_major_type)

In the game: `GetPieceMajorType(1)` gave `"E_PIECE_MAJOR_HAVE"` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetPieceType

Tells what kind of thing a piece is.

```lua
smtvv.piece_data.GetPieceType(ID: integer) -> E_PIECE_TYPE
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the piece's number |

**Gives** [E_PIECE_TYPE](enums.md#e_piece_type)

In the game: `GetPieceType(1)` gave `"E_PIECE_TYPE_ITEM"` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### SetPieceHaveFlag

Notes whether the party ever got a piece of an item.

```lua
smtvv.piece_data.SetPieceHaveFlag(ItemId: integer, flag: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `ItemId` | integer | the item's number |
| `flag` | boolean | true notes it, false forgets it |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetPieceHaveNum

Sets how many pieces of an item the party has.

```lua
smtvv.piece_data.SetPieceHaveNum(ItemId: integer, Num: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `ItemId` | integer | the item's number |
| `Num` | integer | how many |

**Called by** no Blueprint of the game.

*Read in its code.*

### SpawnMovePieceActor

Puts one of the pieces that fly to the player into the world.

```lua
smtvv.piece_data.SpawnMovePieceActor(pClass: class of Object, Transform: Transform) -> Actor
```

| Takes | Type | |
| --- | --- | --- |
| `pClass` | class of Object | the Blueprint of the piece |
| `Transform` | [Transform](engine/values.md#transform) |  |

**Gives** Actor

**Called by** no Blueprint of the game.

*Read in its code.*
