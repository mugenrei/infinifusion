# Moving things on the map

`smtvv.move_piece`, the game's `BPL_MovePiece`, a Blueprint the game loads when it needs it.

A Blueprint.

| Function | What it does |
| --- | --- |
| [`HideMovePieceAll`](#hidemovepieceall) | Hides the things that move on the map, as before a scene. |
| [`ShowAgainMovePieceAll`](#showagainmovepieceall) | Shows them again. |

### HideMovePieceAll

Hides the things that move on the map, as before a scene.

```lua
smtvv.move_piece.HideMovePieceAll()
```

**Called by** 2 functions of the game's Blueprints, in `MapCommonCtrl`, `BP_RyuketsuHealCtrl`.

*From the game's own Blueprints that use it.*

### ShowAgainMovePieceAll

Shows them again.

```lua
smtvv.move_piece.ShowAgainMovePieceAll()
```

**Called by** 2 functions of the game's Blueprints, in `MapCommonCtrl`, `BP_RyuketsuHealCtrl`.

*From the game's own Blueprints that use it.*
