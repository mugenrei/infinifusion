# Small movements of the windows

`/Script/Project.UIAnimtionCtrl`, a kind of `Object`.

Moves, turns and fades pieces of a window as a table says.

| Function | What it does |
| --- | --- |
| [`MakeUpAnimtionData`](#makeupanimtiondata) | Makes a movement ready. |
| [`PlayAnimation`](#playanimation) | Moves it on. |
| [`PlayAnimationTask`](#playanimationtask) | Moves one piece on. |

### MakeUpAnimtionData

Makes a movement ready.

```lua
MakeUpAnimtionData(pAnimTblData: UIAnimationTableData, isReverse: boolean) -> animPlayData: UIAnimationPlayData
```

| Takes | Type | |
| --- | --- | --- |
| `pAnimTblData` | [UIAnimationTableData](../structs.md#uianimationtabledata) | the table |
| `isReverse` | boolean | true to play it backwards |

**Gives** the movement

**Called by** no Blueprint of the game.

*Read in its code.*

### PlayAnimation

Moves it on.

```lua
PlayAnimation(animPlayData: UIAnimationPlayData, addTime: number) -> UIAnimationPlayData, isPlayEnd: boolean
```

| Takes | Type | |
| --- | --- | --- |
| `animPlayData` | [UIAnimationPlayData](../structs.md#uianimationplaydata) | the movement |
| `addTime` | number | seconds since the last picture |

**Gives** the movement as it is now, and whether it has ended

**Called by** no Blueprint of the game.

*Read in its code.*

### PlayAnimationTask

Moves one piece on.

```lua
PlayAnimationTask(animTaskData: UIAnimationTaskData, addTime: number) -> UIAnimationTaskData, isPlayEnd: boolean
```

| Takes | Type | |
| --- | --- | --- |
| `animTaskData` | [UIAnimationTaskData](../structs.md#uianimationtaskdata) | the piece |
| `addTime` | number | seconds since the last picture |

**Gives** the piece as it is now, and whether it has ended

**Called by** no Blueprint of the game.

*Read in its code.*
