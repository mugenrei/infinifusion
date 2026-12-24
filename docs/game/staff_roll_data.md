# The staff roll's text

`smtvv.staff_roll_data`, the game's `BPL_StaffRollData`.

The lines of the staff roll. It has 911, and is 56,004 long.

| Function | What it does |
| --- | --- |
| [`CalcMovieTime`](#calcmovietime) | Tells how many seconds it takes at a speed. |
| [`CalcSpeed`](#calcspeed) | Tells how fast it must run to take a time. |
| [`CalcStartDataNo`](#calcstartdatano) | Tells the first line that is seen at a part of the way, or -1. |
| [`GetAddLength`](#getaddlength) | Tells how much a line adds to the whole length. |
| [`GetLeftName`](#getleftname) | Gives a line's left name. |
| [`GetLineSpace`](#getlinespace) | Tells the space below a line. |
| [`GetNowLength`](#getnowlength) | Turns a part of the way into a length. |
| [`GetNowPosition`](#getnowposition) | Turns a length into a part of the way. |
| [`GetOrganizationName`](#getorganizationname) | Gives a line's company or part. |
| [`GetRightName`](#getrightname) | Gives a line's right name. |
| [`GetStaffRollData`](#getstaffrolldata) | Gives a line: title, company, the two names, the space below, a picture. |
| [`GetStaffRollDataMax`](#getstaffrolldatamax) | Tells how many lines there are: 911. |
| [`GetStaffRollLength`](#getstaffrolllength) | Tells the whole length. |
| [`GetTexture`](#gettexture) | Gives a line's picture, or `nil`. |
| [`GetTitleName`](#gettitlename) | Gives a line's title. |

### CalcMovieTime

Tells how many seconds it takes at a speed.

```lua
smtvv.staff_roll_data.CalcMovieTime(speed: number) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `speed` | number | the speed |

**Gives** number

In the game: `CalcMovieTime(0.5)` gave `112008` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### CalcSpeed

Tells how fast it must run to take a time.

```lua
smtvv.staff_roll_data.CalcSpeed(sec: number) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `sec` | number | the seconds |

**Gives** number

In the game: `CalcSpeed(0.5)` gave `112008` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### CalcStartDataNo

Tells the first line that is seen at a part of the way, or -1.

```lua
smtvv.staff_roll_data.CalcStartDataNo(Position: number, Height: number) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `Position` | number | the part, 0 to 1 |
| `Height` | number | the height of the screen |

**Gives** integer

In the game: `CalcStartDataNo(0.5, 0.5)` gave `-1` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetAddLength

Tells how much a line adds to the whole length.

```lua
smtvv.staff_roll_data.GetAddLength(ID: integer) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer |  |

**Gives** number

In the game: `GetAddLength(0)` gave `1800` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetLeftName

Gives a line's left name.

```lua
smtvv.staff_roll_data.GetLeftName(ID: integer) -> string
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer |  |

**Gives** string

In the game: `GetLeftName(0)` gave `""` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetLineSpace

Tells the space below a line.

```lua
smtvv.staff_roll_data.GetLineSpace(ID: integer) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer |  |

**Gives** number

In the game: `GetLineSpace(0)` gave `1800` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetNowLength

Turns a part of the way into a length.

```lua
smtvv.staff_roll_data.GetNowLength(Position: number) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `Position` | number | the part, 0 to 1 |

**Gives** number

In the game: `GetNowLength(0.5)` gave `28002` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetNowPosition

Turns a length into a part of the way.

```lua
smtvv.staff_roll_data.GetNowPosition(Length: number) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `Length` | number | the length |

**Gives** number

In the game: `GetNowPosition(0.5)` gave `8.92793e-06` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetOrganizationName

Gives a line's company or part.

```lua
smtvv.staff_roll_data.GetOrganizationName(ID: integer) -> string
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer |  |

**Gives** string

In the game: `GetOrganizationName(0)` gave `"Cast"` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetRightName

Gives a line's right name.

```lua
smtvv.staff_roll_data.GetRightName(ID: integer) -> string
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer |  |

**Gives** string

In the game: `GetRightName(0)` gave `""` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetStaffRollData

Gives a line: title, company, the two names, the space below, a picture.

```lua
smtvv.staff_roll_data.GetStaffRollData(ID: integer) -> StaffRollData
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer |  |

**Gives** [StaffRollData](structs.md#staffrolldata)

In the game: `GetStaffRollData(0)` gave `{LeftName = "0", LineSpace = 1800, OrganizationName = "Cast", RightName = "0", TextureRef = "0", …` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetStaffRollDataMax

Tells how many lines there are: 911.

```lua
smtvv.staff_roll_data.GetStaffRollDataMax() -> integer
```

**Gives** integer

In the game: `GetStaffRollDataMax()` gave `911` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetStaffRollLength

Tells the whole length.

```lua
smtvv.staff_roll_data.GetStaffRollLength() -> number
```

**Gives** number

In the game: `GetStaffRollLength()` gave `56004` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetTexture

Gives a line's picture, or `nil`.

```lua
smtvv.staff_roll_data.GetTexture(ID: integer) -> Texture2D
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer |  |

**Gives** Texture2D

In the game: `GetTexture(0)` gave `nil` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetTitleName

Gives a line's title.

```lua
smtvv.staff_roll_data.GetTitleName(ID: integer) -> string
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer |  |

**Gives** string

In the game: `GetTitleName(0)` gave `""` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*
