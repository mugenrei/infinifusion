# Blueprints: Map / MapCreate

How to call or watch them is under [the game's classes](../classes.md).

### EventViewList_C

Lists the makers used to choose a scene or a map.

`/Game/Blueprints/Map/MapCreate/wiget/EventViewList.EventViewList_C`, a kind of `UserWidget`.

```lua
ControlKey()
UpDateArray()
GetNowItem() -> nowitem: integer
MoveCursor(Add: integer, IsLimitStop: boolean) -> IsMove: boolean
ChangeCursor(BackIndex: integer, NextIndex: integer)
```

### LocalTarminal_C

Lists the makers used to choose a scene or a map.

`/Game/Blueprints/Map/MapCreate/wiget/LocalTarminal.LocalTarminal_C`, a kind of `UserWidget`.

```lua
SetDEF()
SetFOUCS()
```
