# A button for the mouse

`/Script/Project.ButtonS5`, a kind of `Button`.

The button the menus use for clicks, holds and drags.

| Function | What it does |
| --- | --- |
| [`GetButtonS5ExclusiveDragging`](#getbuttons5exclusivedragging) | Tells whether something is dragged that must be let go first. |
| [`IsMouseDragging`](#ismousedragging) | Tells whether something is dragged now. |
| [`SetButtonS5DebugColor`](#setbuttons5debugcolor) | Does nothing in the retail game. |

### GetButtonS5ExclusiveDragging

Tells whether something is dragged that must be let go first.

```lua
GetButtonS5ExclusiveDragging() -> boolean
```

**Gives** boolean

**Called by** 20 functions of the game's Blueprints, among them `BP_StatusUICtrl`, `BP_LvUpEvent`, `BP_Result_TopCtrl`, `BP_CopyrightCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### IsMouseDragging

Tells whether something is dragged now.

```lua
IsMouseDragging() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### SetButtonS5DebugColor

Does nothing in the retail game.

```lua
SetButtonS5DebugColor(bEnableDebugColor: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `bEnableDebugColor` | boolean | true for on |

**Called by** 2 functions of the game's Blueprints, in `BP_UIDebug_HideButton`, `BP_UIDebug_ShowButton`.

*Read in its code.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `bExclusiveDragMode` | boolean | whether nothing else can be dragged meanwhile |  |
| `OnClickedS5` | function | called when it is clicked, when the pointer comes over it, when it is dragged, when something is dropped on it, and when that is given up |  |
| `OnSelectedS5` | function | called when it is clicked, when the pointer comes over it, when it is dragged, when something is dropped on it, and when that is given up |  |
| `OnDraggedS5` | function | called when it is clicked, when the pointer comes over it, when it is dragged, when something is dropped on it, and when that is given up |  |
| `OnDroppedS5` | function | called when it is clicked, when the pointer comes over it, when it is dragged, when something is dropped on it, and when that is given up |  |
| `OnDropCanceledS5` | function | called when it is clicked, when the pointer comes over it, when it is dragged, when something is dropped on it, and when that is given up |  |
