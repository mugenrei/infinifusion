# Small counters around battles

`smtvv.battle_common`, the game's `BPL_BattleCommon`.

| Function | What it does |
| --- | --- |
| [`BattleCommonClearInochigoiCnt`](#battlecommonclearinochigoicnt) | Starts that wait again, as after an enemy begged. The length is one of the game's constants. |
| [`BattleCommonDelInochigoiCnt`](#battlecommondelinochigoicnt) | Lets that wait be shorter. The game takes off 1 after every battle. |
| [`BattleCommonGetCurrentHeroType`](#battlecommongetcurrentherotype) | Tells the player's form at the end of the last battle: 1 the Nahobino, 0 another form. It is 0 too until a battle has ended. |
| [`BattleCommonGetInochigoiCnt`](#battlecommongetinochigoicnt) | Tells how many battles have to pass before an enemy may beg for its life again. |
| [`BattleCommonGetPreFirstActor`](#battlecommongetprefirstactor) | Tells who would act first in a battle, and the kind of demon. |
| [`BattleCommonSetCurrentHeroType`](#battlecommonsetcurrentherotype) | Notes the player's form at the end of a battle. |
| [`BattleUIDrawWidgetToTarget`](#battleuidrawwidgettotarget) | Draws a window into a picture. |
| [`GetUpliftingGaugeConsumptionValue`](#getupliftinggaugeconsumptionvalue) | Tells what a Magatsuhi skill takes from the gauge: always 100. |
| [`GetUpliftingGaugeMax`](#getupliftinggaugemax) | Tells when the Magatsuhi gauge is full: always 100. |
| [`RetrieveCameraNameInner`](#retrievecameranameinner) | Lists the cameras that fit a skill. |
| [`TalkQuizNotCountAdd`](#talkquiznotcountadd) | Counts a talk with a demon that had no quiz. The more, the more likely is one. |

### BattleCommonClearInochigoiCnt

Starts that wait again, as after an enemy begged. The length is one of the game's constants.

```lua
smtvv.battle_common.BattleCommonClearInochigoiCnt()
```

**Called by** 1 function of the game's Blueprints, in `BP_TalkCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### BattleCommonDelInochigoiCnt

Lets that wait be shorter. The game takes off 1 after every battle.

```lua
smtvv.battle_common.BattleCommonDelInochigoiCnt(Value: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `Value` | integer | by how many battles |

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*Read in its code. From the game's own Blueprints that use it.*

### BattleCommonGetCurrentHeroType

Tells the player's form at the end of the last battle: 1 the Nahobino, 0 another form. It is 0 too until a battle has ended.

```lua
smtvv.battle_common.BattleCommonGetCurrentHeroType() -> integer
```

**Gives** integer

In the game: `BattleCommonGetCurrentHeroType()` gave `0` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### BattleCommonGetInochigoiCnt

Tells how many battles have to pass before an enemy may beg for its life again.

```lua
smtvv.battle_common.BattleCommonGetInochigoiCnt() -> integer
```

**Gives** integer

In the game: `BattleCommonGetInochigoiCnt()` gave `0` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### BattleCommonGetPreFirstActor

Tells who would act first in a battle, and the kind of demon.

```lua
smtvv.battle_common.BattleCommonGetPreFirstActor(encountID: integer, isEvent: boolean) -> Type: E_BTL_CHAR_TYPE, DevilID: integer
```

| Takes | Type | |
| --- | --- | --- |
| `encountID` | integer | the battle's number |
| `isEvent` | boolean | true for a battle of the story |

**Gives** `Type` ([E_BTL_CHAR_TYPE](enums.md#e_btl_char_type)), `DevilID` (integer)

In the game: `BattleCommonGetPreFirstActor(1, false)` gave `"E_BTL_CHAR_UNION_HERO", 0` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### BattleCommonSetCurrentHeroType

Notes the player's form at the end of a battle.

```lua
smtvv.battle_common.BattleCommonSetCurrentHeroType(Type: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `Type` | integer | 1 the Nahobino, 0 another form |

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*Read in its code. From the game's own Blueprints that use it.*

### BattleUIDrawWidgetToTarget

Draws a window into a picture.

```lua
smtvv.battle_common.BattleUIDrawWidgetToTarget(target: TextureRenderTarget2D, WidgetToRender: UserWidget, DrawSize: Vector2D, UseGamma: boolean, Filter: TextureFilter, DeltaTime: number)
```

| Takes | Type | |
| --- | --- | --- |
| `target` | TextureRenderTarget2D | the picture |
| `WidgetToRender` | UserWidget | the window |
| `DrawSize` | [Vector2D](engine/values.md#vector2d) | its size |
| `UseGamma` | boolean | true for the screen's colours |
| `Filter` | [TextureFilter](engine/values.md#texturefilter) | how the picture is smoothed |
| `DeltaTime` | number | the seconds since the last time |

**Called by** no Blueprint of the game.

*Read in its code.*

### GetUpliftingGaugeConsumptionValue

Tells what a Magatsuhi skill takes from the gauge: always 100.

```lua
smtvv.battle_common.GetUpliftingGaugeConsumptionValue() -> integer
```

**Gives** integer

In the game: `GetUpliftingGaugeConsumptionValue()` gave `100` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetUpliftingGaugeMax

Tells when the Magatsuhi gauge is full: always 100.

```lua
smtvv.battle_common.GetUpliftingGaugeMax() -> integer
```

**Gives** integer

In the game: `GetUpliftingGaugeMax()` gave `100` on the map and in a battle

**Called by** 3 functions of the game's Blueprints, in `BattleMain`, `BPL_BattleDebug`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### RetrieveCameraNameInner

Lists the cameras that fit a skill.

```lua
smtvv.battle_common.RetrieveCameraNameInner(CameraTable: DataTable, CoreName: string, FB: integer, LR: integer, IsNoWildCard: boolean) -> list of string
```

| Takes | Type | |
| --- | --- | --- |
| `CameraTable` | DataTable | the table of cameras |
| `CoreName` | string | the start of their name |
| `FB` | integer | 0 for the front, 1 for behind, -1 for either |
| `LR` | integer | 0 for left, 1 for right, -1 for either |
| `IsNoWildCard` | boolean | true only the exact name |

**Gives** list of string

**Called by** 3 functions of the game's Blueprints, in `BattleCamActorFactory`.

*From the game's own Blueprints that use it.*

### TalkQuizNotCountAdd

Counts a talk with a demon that had no quiz. The more, the more likely is one.

```lua
smtvv.battle_common.TalkQuizNotCountAdd()
```

**Called by** 1 function of the game's Blueprints, in `BP_TalkCtrl`.

*Read in its code. From the game's own Blueprints that use it.*
