# Blueprints: UI / Icon

Small pictures and digits that many windows use.

How to call or watch them is under [the game's classes](../classes.md).

### WB_NBadstatusIcon_C

An ailment.

`/Game/Blueprints/UI/Icon/WB_NBadstatusIcon.WB_NBadstatusIcon_C`, a kind of `UserWidget`.

```lua
ResetBadstatusIcon()
SetBadstatusIcon(InBadstatus: E_BAD_STATUS)
GetButtonUV() -> outuposition: integer, outvposition: integer
SetImageBadstatus(InImage: Image, InUPos: integer, InVPos: integer)
```

### WB_NElementIcon_C

An element.

`/Game/Blueprints/UI/Icon/WB_NElementIcon.WB_NElementIcon_C`, a kind of `UserWidget`.

```lua
ResetElementIcon()
SetElementIcon(InElementNumber: integer)
GetButtonUV() -> OutUPos: integer, OutVPos: integer
SetImageElement(InImage: Image, InUpos: integer, InVPos: integer)
```

### WB_NNumberIcon01_C

A number with one, three or five digits.

`/Game/Blueprints/UI/Icon/WB_NNumberIcon01.WB_NNumberIcon01_C`, a kind of `UserWidget`.

```lua
SetNumber(InParam: integer, InZeroSpace: boolean, InLeft: boolean)
SetNumberDisp(InIndex: integer, InDisp: ESlateVisibility)
GetImageNo(InDigit: integer) -> OutImage: Image
SetFontColor(InColorType: integer)
```

### WB_NNumberIcon03_C

A number with one, three or five digits.

`/Game/Blueprints/UI/Icon/WB_NNumberIcon03.WB_NNumberIcon03_C`, a kind of `UserWidget`.

```lua
SetNumber(InParam: integer, InZeroSpace: boolean, InLeft: boolean)
SetNumberDisp(InIndex: integer, InDisp: ESlateVisibility)
GetImageNo(InDigit: integer) -> OutImage: Image
SetFontColor(InColorType: integer)
SetQuestion(InDigits: integer, InZeroSpace: boolean, InLeft: boolean)
SetBar(InDigits: integer, InZeroSpace: boolean, InLeft: boolean)
```

### WB_NNumberIcon03D8_C

A number with one, three or five digits.

`/Game/Blueprints/UI/Icon/WB_NNumberIcon03D8.WB_NNumberIcon03D8_C`, a kind of `UserWidget`.

```lua
SetNumber(InParam: integer, InZeroSpace: boolean, InLeft: boolean)
SetNumberDisp(InIndex: integer, InDisp: ESlateVisibility)
GetImageNo(InDigit: integer) -> OutImage: Image
SetFontColor(InColorType: integer)
SetQuestion(InDigits: integer, InZeroSpace: boolean, InLeft: boolean)
SetBar(InDigits: integer, InZeroSpace: boolean, InLeft: boolean)
```

### WB_NNumberIcon05_C

A number with one, three or five digits.

`/Game/Blueprints/UI/Icon/WB_NNumberIcon05.WB_NNumberIcon05_C`, a kind of `UserWidget`.

```lua
SetNumber(InParam: integer, InZeroSpace: boolean, InLeft: boolean)
SetNumberDisp(InIndex: integer, InDisp: ESlateVisibility)
GetImageNo(InDigit: integer) -> OutImage: Image
SetFontColor(InColorType: integer)
SetQuestion(InDigits: integer, InZeroSpace: boolean, InLeft: boolean)
```

### WB_NSlashIcon01_C

The line between two numbers.

`/Game/Blueprints/UI/Icon/WB_NSlashIcon01.WB_NSlashIcon01_C`, a kind of `UserWidget`.

```lua
SetFontColor(InColorType: integer)
```

### WB_NSupportIcon_C

Something raised or lowered.

`/Game/Blueprints/UI/Icon/WB_NSupportIcon.WB_NSupportIcon_C`, a kind of `UserWidget`.

```lua
ResetSupportIcon()
SetSupportIcon(InSupportIndex: integer)
GetButtonUV() -> OutUPos: integer, OutVPos: integer
SetImageSupport(InImage: Image, InUPos: integer, InVPos: integer)
```
