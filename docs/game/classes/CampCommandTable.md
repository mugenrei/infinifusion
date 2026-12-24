# The pages of the menu

`/Script/Project.CampCommandTable`, a kind of `Object`.

The menu's pages with their names and help texts.

| Function | What it does |
| --- | --- |
| [`Finalize`](#finalize) | Lets it go. |
| [`GetCampCommandData`](#getcampcommanddata) | Gives a page. |
| [`GetCampCommandDataAll`](#getcampcommanddataall) | Lists all pages. |
| [`GetCampCommandHelp`](#getcampcommandhelp) | Gives a page's help text. |
| [`GetCampCommandName`](#getcampcommandname) | Gives a page's name. |
| [`MakeUp`](#makeup) | Reads the table. |

### Finalize

Lets it go.

```lua
Finalize()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### GetCampCommandData

Gives a page.

```lua
GetCampCommandData(ID: E_CAMP_COMMAND_ID) -> CampCommandData
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | [E_CAMP_COMMAND_ID](../enums.md#e_camp_command_id) | the page |

**Gives** [CampCommandData](../structs.md#campcommanddata)

**Called by** no Blueprint of the game.

*Read in its code.*

### GetCampCommandDataAll

Lists all pages.

```lua
GetCampCommandDataAll() -> list of CampCommandData
```

**Gives** list of [CampCommandData](../structs.md#campcommanddata)

**Called by** no Blueprint of the game.

*Read in its code.*

### GetCampCommandHelp

Gives a page's help text.

```lua
GetCampCommandHelp(ID: E_CAMP_COMMAND_ID) -> text
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | [E_CAMP_COMMAND_ID](../enums.md#e_camp_command_id) | the page |

**Gives** text

**Called by** no Blueprint of the game.

*Read in its code.*

### GetCampCommandName

Gives a page's name.

```lua
GetCampCommandName(ID: E_CAMP_COMMAND_ID) -> text
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | [E_CAMP_COMMAND_ID](../enums.md#e_camp_command_id) | the page |

**Gives** text

**Called by** no Blueprint of the game.

*Read in its code.*

### MakeUp

Reads the table.

```lua
MakeUp(pAsset: MMIAsset, pCommandName: ScriptMessageAsset, pCommandHelp: ScriptMessageAsset) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `pAsset` | MMIAsset | the table's file |
| `pCommandName` | ScriptMessageAsset | the names |
| `pCommandHelp` | ScriptMessageAsset | the help texts |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `m_CommandData` | list of [CampCommandData](../structs.md#campcommanddata) | the lines of the camp menu |  |
| `m_CommandName` | list of text | their names and helps |  |
| `m_CommandHelp` | list of text | their names and helps |  |
