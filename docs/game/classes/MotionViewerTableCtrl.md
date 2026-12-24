# The makers' list of animations

`/Script/Project.MotionViewerTableCtrl`, a kind of `Object`.

Belongs to a page of the makers that shows a figure's animations.

| Function | What it does |
| --- | --- |
| [`isRunCreateTable`](#isruncreatetable) | Tells whether it is still at it. |
| [`StartCreateTable`](#startcreatetable) | Makes the list, in the background. |
| [`StartCreateTableBlocking`](#startcreatetableblocking) | Makes the list at once. |

### isRunCreateTable

Tells whether it is still at it.

```lua
isRunCreateTable() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### StartCreateTable

Makes the list, in the background.

```lua
StartCreateTable(PackagePath: list of name)
```

| Takes | Type | |
| --- | --- | --- |
| `PackagePath` | list of name | the folders |

**Called by** no Blueprint of the game.

*Read in its code.*

### StartCreateTableBlocking

Makes the list at once.

```lua
StartCreateTableBlocking(PackagePath: list of name)
```

| Takes | Type | |
| --- | --- | --- |
| `PackagePath` | list of name | the folders |

**Called by** 1 function of the game's Blueprints, in `Lv_MotionViewerTableCreate`.

*Read in its code. From the game's own Blueprints that use it.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `m_TableData` | DataTable | the table of the makers' viewer for movements |  |
