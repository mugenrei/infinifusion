# Blueprints: UI / List

How to call or watch them is under [the game's classes](../classes.md).

### WB_ListItem_C

One line of a plain list.

`/Game/Blueprints/UI/List/WB_ListItem.WB_ListItem_C`, a kind of `UserWidget`.

```lua
PlayAnimSelect()
PlayAnimDefault()
GetItemName() -> Name: text
GetListSize() -> Size: Vector2D
ResetTextPos(Anchor: Anchors, Alignment: Vector2D)
```
