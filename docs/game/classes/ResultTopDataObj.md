# The first page of the result

`/Script/Project.ResultTopDataObj`, a kind of `Object`.

What the bars of experience show. The page lists 12 at once and turns by 4. The Blueprint of the page is `BP_Result_TopCtrl_C`.

| Function | What it does |
| --- | --- |
| [`CheckLvUpHelpTiming`](#checklvuphelptiming) | Tells whether the sign for a level up appears now. |
| [`EnablePageChange`](#enablepagechange) | Tells whether there are more than 12. |
| [`ExistLvUpChara`](#existlvupchara) | Tells whether anybody gained a level. |
| [`GetInterval_LvUp`](#getinterval_lvup) | Gives how long it stops at a level up: 44 pictures. |
| [`GetInterval_Top2ExpMove`](#getinterval_top2expmove) | Gives how long the page stands before the bars move: 60 pictures. |
| [`GetInterval_Zero2Max`](#getinterval_zero2max) | Gives how long a full bar takes: 100 pictures. |
| [`PageScrollBarRate`](#pagescrollbarrate) | Gives how far the bar at the side is, 0 to 1, or -1 for none. |
| [`PageScrollLastIndex`](#pagescrolllastindex) | Gives the last page. |
| [`UpdateExpBarState`](#updateexpbarstate) | Works out a bar at a moment. |

### CheckLvUpHelpTiming

Tells whether the sign for a level up appears now.

```lua
CheckLvUpHelpTiming(Index: integer, pastDeltaSeconds: number) -> AllEnd: boolean, EnablePop: boolean, DevilID: integer
```

| Takes | Type | |
| --- | --- | --- |
| `Index` | integer | the line to go on from |
| `pastDeltaSeconds` | number | seconds since the last picture |

**Gives** whether all have been shown, whether one appears, and whose

**Called by** 1 function of the game's Blueprints, in `WB_ResultTop`.

*From the game's own Blueprints that use it.*

### EnablePageChange

Tells whether there are more than 12.

```lua
EnablePageChange() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### ExistLvUpChara

Tells whether anybody gained a level.

```lua
ExistLvUpChara() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_Result_TopCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetInterval_LvUp

Gives how long it stops at a level up: 44 pictures.

```lua
GetInterval_LvUp() -> integer
```

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `WB_ResultTop`.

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

### PageScrollBarRate

Gives how far the bar at the side is, 0 to 1, or -1 for none.

```lua
PageScrollBarRate(Index: integer) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `Index` | integer | the page |

**Gives** number

**Called by** no Blueprint of the game.

*Read in its code.*

### PageScrollLastIndex

Gives the last page.

```lua
PageScrollLastIndex() -> integer
```

**Gives** integer

**Called by** 2 functions of the game's Blueprints, in `BP_Result_TopCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### UpdateExpBarState

Works out a bar at a moment.

```lua
UpdateExpBarState(Index: integer, pastTime: number) -> IsEnd: boolean, lvUp: boolean, barRate: integer, Lv: integer
```

| Takes | Type | |
| --- | --- | --- |
| `Index` | integer | the line |
| `pastTime` | number | how long the bars have been moving |

**Gives** whether it has ended, whether the level goes up now, how far the bar is, and the level

**Called by** 2 functions of the game's Blueprints, in `WB_ResultTop`.

*From the game's own Blueprints that use it.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `m_AnimTime` | integer | how long the numbers have been running |  |
| `m_MoneyRatex10` | integer | how many times the Macca and the experience counted, in tenths: 10 is once | `WB_ResultTop` |
| `m_ExpRatex10` | integer | how many times the Macca and the experience counted, in tenths: 10 is once | `WB_ResultTop` |
| `m_Money` | integer | the Macca | `WB_ResultTop` |
| `m_Items` | list of [ResultTopItem](../structs.md#resulttopitem) | the items | `WB_ResultTop` |
| `m_PartyExp` | list of [ResultTopCharaData](../structs.md#resulttopcharadata) | those who fought | `WB_ResultTop` |
| `m_StockExp` | list of [ResultTopCharaData](../structs.md#resulttopcharadata) | the others of the party | `WB_ResultTop` |
