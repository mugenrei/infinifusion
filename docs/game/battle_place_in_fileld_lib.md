# Places for units on the battlefield

`smtvv.battle_place_in_fileld_lib`, the game's `BPL_BattlePlaceInFileldLib`.

The battlefield is a grid, and every unit takes some of its squares. These look for places. The battle uses them in its own code.

| Function | What it does |
| --- | --- |
| [`BattleNewPlaceInField`](#battlenewplaceinfield) | Finds a place for every unit on a battlefield of a kind. |
| [`BattleNewPlaceInFieldFree`](#battlenewplaceinfieldfree) | Finds a place for every unit on a grid of a size. |
| [`BattlePlaceInFieldGetInfo`](#battleplaceinfieldgetinfo) | Tells how many squares a unit needs, and how tall it is. |
| [`BattlePlaceInFieldGetPostIndex`](#battleplaceinfieldgetpostindex) | Lists the squares a unit takes when it stands on one. |
| [`BattlePlaceInFieldSetPost`](#battleplaceinfieldsetpost) | Puts a unit onto a square. |

### BattleNewPlaceInField

Finds a place for every unit on a battlefield of a kind.

```lua
smtvv.battle_place_in_fileld_lib.BattleNewPlaceInField(Type: E_BTL_FIELD_TYPE, unitArray: list of BattleUnitPlaceOne) -> pFinished: boolean, pSuccess: boolean, pResult: list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `Type` | [E_BTL_FIELD_TYPE](enums.md#e_btl_field_type) | the kind of battlefield |
| `unitArray` | list of [BattleUnitPlaceOne](structs.md#battleunitplaceone) | the units and the squares each needs |

**Gives** `pFinished` (boolean), `pSuccess` (boolean), `pResult` (list of integer)

**Called by** no Blueprint of the game.

*Read in its code.*

### BattleNewPlaceInFieldFree

Finds a place for every unit on a grid of a size.

```lua
smtvv.battle_place_in_fileld_lib.BattleNewPlaceInFieldFree(fieldGrid_X: integer, fieldGrid_Y: integer, unitArray: list of BattleUnitPlaceOne, isReplace: boolean) -> pFinished: boolean, pSuccess: boolean, pResult: list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `fieldGrid_X` | integer | the squares from left to right |
| `fieldGrid_Y` | integer | the squares from front to back |
| `unitArray` | list of [BattleUnitPlaceOne](structs.md#battleunitplaceone) | the units and the squares each needs |
| `isReplace` | boolean | true may move units to make room |

**Gives** `pFinished` (boolean), `pSuccess` (boolean), `pResult` (list of integer)

**Called by** no Blueprint of the game.

*Read in its code.*

### BattlePlaceInFieldGetInfo

Tells how many squares a unit needs, and how tall it is.

```lua
smtvv.battle_place_in_fileld_lib.BattlePlaceInFieldGetInfo(place: BattleUnitPlaceOne) -> vertical: integer, horizontal: integer, tall: integer
```

| Takes | Type | |
| --- | --- | --- |
| `place` | [BattleUnitPlaceOne](structs.md#battleunitplaceone) | the unit |

**Gives** `vertical` (integer), `horizontal` (integer), `tall` (integer)

**Called by** no Blueprint of the game.

*Read in its code.*

### BattlePlaceInFieldGetPostIndex

Lists the squares a unit takes when it stands on one.

```lua
smtvv.battle_place_in_fileld_lib.BattlePlaceInFieldGetPostIndex(fieldGrid_X: integer, fieldGrid_Y: integer, place: BattleUnitPlaceOne, postIndex: integer) -> integer, pResult: list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `fieldGrid_X` | integer | the squares from left to right |
| `fieldGrid_Y` | integer | the squares from front to back |
| `place` | [BattleUnitPlaceOne](structs.md#battleunitplaceone) | the unit |
| `postIndex` | integer | the square's number |

**Gives** integer, `pResult` (list of integer)

**Called by** no Blueprint of the game.

*Read in its code.*

### BattlePlaceInFieldSetPost

Puts a unit onto a square.

```lua
smtvv.battle_place_in_fileld_lib.BattlePlaceInFieldSetPost(fieldGrid_X: integer, fieldGrid_Y: integer, place: BattleUnitPlaceOne, postIndex: integer) -> boolean, pResult: list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `fieldGrid_X` | integer | the squares from left to right |
| `fieldGrid_Y` | integer | the squares from front to back |
| `place` | [BattleUnitPlaceOne](structs.md#battleunitplaceone) | the unit |
| `postIndex` | integer | the square's number |

**Gives** boolean, `pResult` (list of integer)

**Called by** no Blueprint of the game.

*Read in its code.*
