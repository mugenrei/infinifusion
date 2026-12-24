# The staff roll, by its table

`smtvv.staff_roll_ctrl`, the game's `BPL_StaffRollCtrl`, a Blueprint the game loads when it needs it.

The same as [`staff_roll_data`](staff_roll_data.md), read from the table. A Blueprint the game keeps only during the staff roll; at another time your first call loads it.

| Function | What it does |
| --- | --- |
| [`CalcSpeedFromTime`](#calcspeedfromtime) | Tells how fast it must run to take a time. |
| [`CalcStartDataId`](#calcstartdataid) | Tells the first line that is seen at a length. |
| [`CalcTimeFromSpeed`](#calctimefromspeed) | Tells how many seconds it takes at a speed. |
| [`GetAddLength`](#getaddlength) | Tells how much a line adds to the whole length. |
| [`GetIntervalValue`](#getintervalvalue) | Tells the space below a line. |
| [`GetLengthFromRate`](#getlengthfromrate) | Turns a part of the way into a length. |
| [`GetOrganizationName`](#getorganizationname) | Gives a line's company or part. |
| [`GetPersonName`](#getpersonname) | Gives a line's two names. |
| [`GetPositionName`](#getpositionname) | Gives a line's title. |
| [`GetRateFromLength`](#getratefromlength) | Turns a length into a part of the way, 0 to 1. |
| [`GetStaffRollData`](#getstaffrolldata) | Gives a line. |
| [`GetStaffRollDataMax`](#getstaffrolldatamax) | Tells how many lines there are. |
| [`GetStaffRollLength`](#getstaffrolllength) | Tells the whole length. |
| [`GetTextureRef`](#gettextureref) | Gives a line's picture, or `nil`. |

### CalcSpeedFromTime

Tells how fast it must run to take a time.

```lua
smtvv.staff_roll_ctrl.CalcSpeedFromTime(FullTime: number) -> Speed: number
```

| Takes | Type | |
| --- | --- | --- |
| `FullTime` | number | the seconds |

**Gives** `Speed` (number)

In the game: `CalcSpeedFromTime(0.5)` gave `147552` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `BP_StaffRollCtrl`, `BP_StaffRollCtrl_2`.

*From the game's own Blueprints that use it.*

### CalcStartDataId

Tells the first line that is seen at a length.

```lua
smtvv.staff_roll_ctrl.CalcStartDataId(StartLength: number, WindowHeight: number) -> StartId: integer
```

| Takes | Type | |
| --- | --- | --- |
| `StartLength` | number | the length |
| `WindowHeight` | number | the height of the screen |

**Gives** `StartId` (integer)

In the game: `CalcStartDataId(0.5, 0.5)` gave `0` on the map and in a battle

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### CalcTimeFromSpeed

Tells how many seconds it takes at a speed.

```lua
smtvv.staff_roll_ctrl.CalcTimeFromSpeed(Speed: number) -> FullTime: number
```

| Takes | Type | |
| --- | --- | --- |
| `Speed` | number | the speed |

**Gives** `FullTime` (number)

In the game: `CalcTimeFromSpeed(0.5)` gave `147552` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `BP_StaffRollCtrl`, `BP_StaffRollCtrl_2`.

*From the game's own Blueprints that use it.*

### GetAddLength

Tells how much a line adds to the whole length.

```lua
smtvv.staff_roll_ctrl.GetAddLength(Id: integer, RevLength: number) -> Length: number
```

| Takes | Type | |
| --- | --- | --- |
| `Id` | integer |  |
| `RevLength` | number | what is taken off |

**Gives** `Length` (number)

In the game: `GetAddLength(1, 0.5)` gave `72.5` on the map and in a battle

**Called by** 5 functions of the game's Blueprints, in `BPL_StaffRollCtrl`, `WB_StaffRoll`, `WB_StaffRoll_2`.

*From the game's own Blueprints that use it.*

### GetIntervalValue

Tells the space below a line.

```lua
smtvv.staff_roll_ctrl.GetIntervalValue(Id: integer) -> Interval: number
```

| Takes | Type | |
| --- | --- | --- |
| `Id` | integer |  |

**Gives** `Interval` (number)

In the game: `GetIntervalValue(1)` gave `72` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BPL_StaffRollCtrl`.

*From the game's own Blueprints that use it.*

### GetLengthFromRate

Turns a part of the way into a length.

```lua
smtvv.staff_roll_ctrl.GetLengthFromRate(Rate: number) -> Length: number
```

| Takes | Type | |
| --- | --- | --- |
| `Rate` | number | the part, 0 to 1 |

**Gives** `Length` (number)

In the game: `GetLengthFromRate(0.5)` gave `36888` on the map and in a battle

**Called by** 4 functions of the game's Blueprints, in `BP_StaffRollCtrl`, `BP_StaffRollCtrl_2`.

*From the game's own Blueprints that use it.*

### GetOrganizationName

Gives a line's company or part.

```lua
smtvv.staff_roll_ctrl.GetOrganizationName(Id: integer) -> OrganizationName: string
```

| Takes | Type | |
| --- | --- | --- |
| `Id` | integer |  |

**Gives** `OrganizationName` (string)

In the game: `GetOrganizationName(1)` gave `""` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `WB_StaffRoll`, `WB_StaffRoll_2`.

*From the game's own Blueprints that use it.*

### GetPersonName

Gives a line's two names.

```lua
smtvv.staff_roll_ctrl.GetPersonName(Id: integer) -> PersonName_1: string, PersonName_2: string
```

| Takes | Type | |
| --- | --- | --- |
| `Id` | integer |  |

**Gives** `PersonName_1` (string), `PersonName_2` (string)

In the game: `GetPersonName(1)` gave `"Kouhei Yanagi", "Casey Mongillo"` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `WB_StaffRoll`.

*From the game's own Blueprints that use it.*

### GetPositionName

Gives a line's title.

```lua
smtvv.staff_roll_ctrl.GetPositionName(Id: integer) -> PositionName: string
```

| Takes | Type | |
| --- | --- | --- |
| `Id` | integer |  |

**Gives** `PositionName` (string)

In the game: `GetPositionName(1)` gave `"Protagonist"` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `WB_StaffRoll`.

*From the game's own Blueprints that use it.*

### GetRateFromLength

Turns a length into a part of the way, 0 to 1.

```lua
smtvv.staff_roll_ctrl.GetRateFromLength(Length: number) -> Rate: number
```

| Takes | Type | |
| --- | --- | --- |
| `Length` | number | the length |

**Gives** `Rate` (number)

In the game: `GetRateFromLength(0.5)` gave `6.77727e-06` on the map and in a battle

**Called by** 6 functions of the game's Blueprints, in `BP_StaffRollCtrl`, `BP_StaffRollCtrl_2`.

*From the game's own Blueprints that use it.*

### GetStaffRollData

Gives a line.

```lua
smtvv.staff_roll_ctrl.GetStaffRollData(Id: integer) -> RetData: StaffRollTableStruct
```

| Takes | Type | |
| --- | --- | --- |
| `Id` | integer |  |

**Gives** `RetData` (StaffRollTableStruct)

In the game: `GetStaffRollData(1)` gave `{Interval = 72, Name1 = "Kouhei Yanagi", Name2 = "Casey Mongillo", Organization = "", …` on the map and in a battle

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### GetStaffRollDataMax

Tells how many lines there are.

```lua
smtvv.staff_roll_ctrl.GetStaffRollDataMax() -> RetMax: integer
```

**Gives** `RetMax` (integer)

In the game: `GetStaffRollDataMax()` gave `1086` on the map and in a battle

**Called by** 7 functions of the game's Blueprints, among them `BPL_StaffRollCtrl`, `BP_StaffRollCtrl`, `BP_StaffRollCtrl_2`, `WB_StaffRoll`.

*From the game's own Blueprints that use it.*

### GetStaffRollLength

Tells the whole length.

```lua
smtvv.staff_roll_ctrl.GetStaffRollLength() -> Length: number
```

**Gives** `Length` (number)

In the game: `GetStaffRollLength()` gave `73776` on the map and in a battle

**Called by** 9 functions of the game's Blueprints, among them `BPL_StaffRollCtrl`, `BP_StaffRollCtrl`, `BP_StaffRollCtrl_2`, `WB_StaffRoll`.

*From the game's own Blueprints that use it.*

### GetTextureRef

Gives a line's picture, or `nil`.

```lua
smtvv.staff_roll_ctrl.GetTextureRef(Id: integer) -> TextureRef: Texture2D
```

| Takes | Type | |
| --- | --- | --- |
| `Id` | integer |  |

**Gives** `TextureRef` (Texture2D)

In the game: `GetTextureRef(1)` gave `nil` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `WB_StaffRoll`, `WB_StaffRoll_2`.

*From the game's own Blueprints that use it.*
