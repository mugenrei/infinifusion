# Short texts of the system

`/Script/Project.SystemMess`, a kind of `Actor`.

The texts many windows share, such as the names of the buttons.

| Function | What it does |
| --- | --- |
| [`Finalize`](#finalize) | Lets it go. |
| [`GetText`](#gettext) | Gives a text. |
| [`MakeUp`](#makeup) | Reads the file. |

### Finalize

Lets it go.

```lua
Finalize()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### GetText

Gives a text.

```lua
GetText(Index: integer) -> text
```

| Takes | Type | |
| --- | --- | --- |
| `Index` | integer | its number |

**Gives** text

**Called by** 4 functions of the game's Blueprints, in `BP_CopyrightCtrl`, `WB_CategoryWindow`, `WB_TutorialWindow2`.

*From the game's own Blueprints that use it.*

### MakeUp

Reads the file.

```lua
MakeUp(pText: ScriptMessageAsset) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `pText` | ScriptMessageAsset | the file |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_UIManager`.

*Read in its code. From the game's own Blueprints that use it.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `m_Texts` | list of text | its texts |  |
