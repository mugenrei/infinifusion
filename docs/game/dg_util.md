# Numbers for things in dungeons

`smtvv.dg_util`, the game's `BPL_DG_Util`, a Blueprint the game loads when it needs it.

Counts the things of a kind in a level and gives each its number, while the makers build the level. A Blueprint.

| Function | What it does |
| --- | --- |
| [`BPL_DG_CalcDataId_ChangeArea`](#bpl_dg_calcdataid_changearea) | Gives a way to another area its number. |
| [`BPL_DG_CalcDataId_class`](#bpl_dg_calcdataid_class) | Gives a thing its number among those of a class. |
| [`BPL_DG_CalcDataId_class2`](#bpl_dg_calcdataid_class2) | Gives a thing its number among those of two classes. |
| [`BPL_DG_CalcDataId_class3`](#bpl_dg_calcdataid_class3) | Gives a thing its number among those of three classes. |
| [`BPL_DG_CalcDataId_m035_obj`](#bpl_dg_calcdataid_m035_obj) | Gives a thing of map 35 its number. |
| [`BPL_DG_CalcDataId_Time`](#bpl_dg_calcdataid_time) | Gives a switch for time its number. |

### BPL_DG_CalcDataId_ChangeArea

Gives a way to another area its number.

```lua
smtvv.dg_util.BPL_DG_CalcDataId_ChangeArea(Actor: Actor)
```

| Takes | Type | |
| --- | --- | --- |
| `Actor` | Actor | the way |

**Called by** 5 functions of the game's Blueprints, among them `BP_AreaChange_AAction`, `MEC_MAP_MOVE_AACTION`, `MEC_MAP_MOVE_AACTION_WithEffect`, `MEC_MAP_MOVE_SHIT_Fall`.

*From the game's own Blueprints that use it.*

### BPL_DG_CalcDataId_class

Gives a thing its number among those of a class.

```lua
smtvv.dg_util.BPL_DG_CalcDataId_class(Actor: Actor, Class: class of Object)
```

| Takes | Type | |
| --- | --- | --- |
| `Actor` | Actor | the thing |
| `Class` | class of Object | the class |

**Called by** 8 functions of the game's Blueprints, among them `BP_DG_RotateSwitch`, `BP_CoasterGimmick`, `BP_AreaChange_NoLoading`, `BP_wheel_gateA`.

*From the game's own Blueprints that use it.*

### BPL_DG_CalcDataId_class2

Gives a thing its number among those of two classes.

```lua
smtvv.dg_util.BPL_DG_CalcDataId_class2(Actor: Actor, Class: class of Object, Class2: class of Object)
```

| Takes | Type | |
| --- | --- | --- |
| `Actor` | Actor | the thing |
| `Class` | class of Object | the first class |
| `Class2` | class of Object | the second class |

**Called by** 1 function of the game's Blueprints, in `BP_DG_Shooter`.

*From the game's own Blueprints that use it.*

### BPL_DG_CalcDataId_class3

Gives a thing its number among those of three classes.

```lua
smtvv.dg_util.BPL_DG_CalcDataId_class3(Actor: Actor, Class: class of Object, Class2: class of Object, Class3: class of Object)
```

| Takes | Type | |
| --- | --- | --- |
| `Actor` | Actor | the thing |
| `Class` | class of Object | the first class |
| `Class2` | class of Object | the second class |
| `Class3` | class of Object | the third class |

**Called by** 1 function of the game's Blueprints, in `BP_School_Classroom_Door`.

*From the game's own Blueprints that use it.*

### BPL_DG_CalcDataId_m035_obj

Gives a thing of map 35 its number.

```lua
smtvv.dg_util.BPL_DG_CalcDataId_m035_obj(Actor: Actor)
```

| Takes | Type | |
| --- | --- | --- |
| `Actor` | Actor | the thing |

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### BPL_DG_CalcDataId_Time

Gives a switch for time its number.

```lua
smtvv.dg_util.BPL_DG_CalcDataId_Time(Actor: Actor)
```

| Takes | Type | |
| --- | --- | --- |
| `Actor` | Actor | the switch |

**Called by** 2 functions of the game's Blueprints, in `BP_DG_ToMove`, `BP_DG_ToStop`.

*From the game's own Blueprints that use it.*
