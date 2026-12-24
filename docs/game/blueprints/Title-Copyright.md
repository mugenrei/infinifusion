# Blueprints: Title / Copyright

How to call or watch them is under [the game's classes](../classes.md).

### BPI_CopyrightCtrl_C

Answered by `BP_CopyrightCtrl`.

`/Game/Blueprints/Title/Copyright/BPI_CopyrightCtrl.BPI_CopyrightCtrl_C`, a kind of `Interface`.

```lua
Initialize()
StartCtrl()
IsEnd() -> IsEnd: boolean
Finalize()
```

### BP_CopyrightCtrl_C

The pages with the makers' rights.

`/Game/Blueprints/Title/Copyright/BP_CopyrightCtrl.BP_CopyrightCtrl_C`, a kind of `Actor`.

```lua
TickInputPage()
```

### WB_Copyright_C

The pages with the makers' rights.

`/Game/Blueprints/Title/Copyright/WB_Copyright.WB_Copyright_C`, a kind of `UserWidget`.

```lua
UpdateTextLength()
Initialize_Once()
ResetPage()
OnScrolledByMouse(Position: number)
AddPage(add: integer)
Update UIPosition()
SetScrollBarPosition(ScrollRate: number)
GetCopyrightText() -> output: string
```
