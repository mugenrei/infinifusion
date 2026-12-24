# Are Estoma and Riberama there?

`smtvv.estoma_riberama`, the game's `BPL_EstomaRiberama`.

| Function | What it does |
| --- | --- |
| [`CheckEstomaUnlock`](#checkestomaunlock) | Tells whether the player can use Estoma on the map: they have learned the Miracle "Estoma Field I". |
| [`CheckRiberamaUnlock`](#checkriberamaunlock) | Tells whether the player can use Riberama on the map, by an event flag. |

### CheckEstomaUnlock

Tells whether the player can use Estoma on the map: they have learned the Miracle "Estoma Field I".

```lua
smtvv.estoma_riberama.CheckEstomaUnlock() -> boolean
```

**Gives** boolean

In the game: `CheckEstomaUnlock()` gave `false` on the map and in a battle

**Called by** 3 functions of the game's Blueprints, in `MapCommonCtrl`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### CheckRiberamaUnlock

Tells whether the player can use Riberama on the map, by an event flag.

```lua
smtvv.estoma_riberama.CheckRiberamaUnlock() -> boolean
```

**Gives** boolean

In the game: `CheckRiberamaUnlock()` gave `true` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*
