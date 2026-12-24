# The signs over demons

`/Script/Project.PopUpIconManager`, a kind of `Object`.

The signs that appear over a demon when it notices you or gives up, and over the demon navigator.

| Function | What it does |
| --- | --- |
| [`CountShowingEntriesMax`](#countshowingentriesmax) | Counts the signs. |
| [`GetPopUpIconManager`](#getpopupiconmanager) | Gives it. |
| [`GetRenderEntries`](#getrenderentries) | Lists the signs. |
| [`GetRenderEntriesMax`](#getrenderentriesmax) | Gives how many can be shown at once. |
| [`Register`](#register) | Shows a sign over a figure. |
| [`UnregisterByIndex`](#unregisterbyindex) | Takes a sign away. |
| [`UnregisterByOwner`](#unregisterbyowner) | Takes a figure's sign away. |
| [`UpdateRender`](#updaterender) | Works out where the signs are and which are seen. |

### CountShowingEntriesMax

Counts the signs.

```lua
CountShowingEntriesMax() -> integer
```

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### GetPopUpIconManager

Gives it.

```lua
GetPopUpIconManager() -> PopUpIconManager
```

**Gives** PopUpIconManager

**Called by** 7 functions of the game's Blueprints, in `MapSymbolBaseCompornent`, `BP_NaviDevilGimmick_IgnorePause`, `WB_PopUpIcon`, `WB_PopUpSs`.

*Read in its code. From the game's own Blueprints that use it.*

### GetRenderEntries

Lists the signs.

```lua
GetRenderEntries() -> list of PopUpIconEntry
```

**Gives** list of [PopUpIconEntry](../structs.md#popupiconentry)

**Called by** 2 functions of the game's Blueprints, in `WB_PopUpIcon`.

*Read in its code. From the game's own Blueprints that use it.*

### GetRenderEntriesMax

Gives how many can be shown at once.

```lua
GetRenderEntriesMax() -> integer
```

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### Register

Shows a sign over a figure.

```lua
Register(Owner: CustomPawn, IconType: E_POP_UP_ICON_TYPE) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Owner` | CustomPawn | the figure |
| `IconType` | [E_POP_UP_ICON_TYPE](../enums.md#e_pop_up_icon_type) | which sign |

**Gives** boolean

**Called by** 3 functions of the game's Blueprints, in `MapSymbolBaseCompornent`, `BP_NaviDevilGimmick_IgnorePause`.

*Read in its code. From the game's own Blueprints that use it.*

### UnregisterByIndex

Takes a sign away.

```lua
UnregisterByIndex(Index: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Index` | integer | its line in the list |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `WB_PopUpSs`.

*Read in its code. From the game's own Blueprints that use it.*

### UnregisterByOwner

Takes a figure's sign away.

```lua
UnregisterByOwner(Owner: CustomPawn) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Owner` | CustomPawn | the figure |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### UpdateRender

Works out where the signs are and which are seen.

```lua
UpdateRender(PlayerLocation: Vector)
```

| Takes | Type | |
| --- | --- | --- |
| `PlayerLocation` | [Vector](../engine/values.md#vector) | where the player is |

**Called by** 1 function of the game's Blueprints, in `WB_PopUpIcon`.

*Read in its code. From the game's own Blueprints that use it.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `m_RenderEntries` | list of [PopUpIconEntry](../structs.md#popupiconentry) | the signs over heads, such as that of a demon that has seen you |  |
