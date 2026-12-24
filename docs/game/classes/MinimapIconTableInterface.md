# What has icons on the 2D map

`/Script/Project.MinimapIconTableInterface`, a kind of `Interface`.

Everything that adds icons of its own answers this.

| Function | What it does |
| --- | --- |
| [`SetMinimapIconTableRow`](#setminimapicontablerow) | Fills in an icon. |

### SetMinimapIconTableRow

Fills in an icon.

```lua
SetMinimapIconTableRow(Index: integer) -> OutRow: MinimapIconTableRow, NeedToAddMore: boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Index` | integer | which, from 0 |

**Gives** the icon, and whether there are more

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*
