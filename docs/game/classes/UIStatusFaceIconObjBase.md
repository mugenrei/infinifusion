# The row of faces on a demon's page

`/Script/Project.UIStatusFaceIconObjBase`, a kind of `Object`.

What the row at the top of the page asks to know which faces to show.

| Function | What it does |
| --- | --- |
| [`GetCenterIndex`](#getcenterindex) | Gives which face is in the middle. |
| [`GetIconID`](#geticonid) | Gives the face at a place of the row. |

### GetCenterIndex

Gives which face is in the middle.

```lua
GetCenterIndex() -> integer
```

**Gives** integer

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### GetIconID

Gives the face at a place of the row.

```lua
GetIconID(posNum: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `posNum` | integer | the place |

**Gives** integer

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*
