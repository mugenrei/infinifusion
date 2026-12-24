# A bar of experience

`/Script/Project.ResultExpBarBase`, a kind of `UserWidget`.

A line of the result's first page, and how much HP and MP a level gives.

| Function | What it does |
| --- | --- |
| [`CalcUpHP`](#calcuphp) | Works out how much more HP somebody has after level ups. |
| [`CalcUpMP`](#calcupmp) | Works out how much more MP somebody has after level ups. |
| [`GetInterval_EndRatio`](#getinterval_endratio) | Gives how long the bar moves to a part of its length, in pictures: 100 for all of it. |
| [`GetInterval_LvUp`](#getinterval_lvup) | Gives how long it stops at a level up: 44 pictures. |
| [`GetInterval_Top2ExpMove`](#getinterval_top2expmove) | Gives how long the page stands before the bars move: 60 pictures. |
| [`GetInterval_Zero2Max`](#getinterval_zero2max) | Gives how long a full bar takes: 100 pictures. |

### CalcUpHP

Works out how much more HP somebody has after level ups.

```lua
CalcUpHP(DevilID: integer, beforeMaxHP: integer, beforeLv: integer, afterLv: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the demon; below 0 for the protagonist |
| `beforeMaxHP` | integer | the HP before |
| `beforeLv` | integer | the level before |
| `afterLv` | integer | the level after |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### CalcUpMP

Works out how much more MP somebody has after level ups.

```lua
CalcUpMP(DevilID: integer, beforeMaxMP: integer, beforeLv: integer, afterLv: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the demon; below 0 for the protagonist |
| `beforeMaxMP` | integer | the MP before |
| `beforeLv` | integer | the level before |
| `afterLv` | integer | the level after |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### GetInterval_EndRatio

Gives how long the bar moves to a part of its length, in pictures: 100 for all of it.

```lua
GetInterval_EndRatio(endRatio: number) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `endRatio` | number | how far, 0 to 1 |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### GetInterval_LvUp

Gives how long it stops at a level up: 44 pictures.

```lua
GetInterval_LvUp() -> integer
```

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### GetInterval_Top2ExpMove

Gives how long the page stands before the bars move: 60 pictures.

```lua
GetInterval_Top2ExpMove() -> integer
```

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### GetInterval_Zero2Max

Gives how long a full bar takes: 100 pictures.

```lua
GetInterval_Zero2Max() -> integer
```

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*
