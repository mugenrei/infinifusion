# The first list of commands

`/Script/Project.BtlMainCommandWidgetBase`, a kind of `BtlCommandWidgetBase`.

It has what these have too: [`BtlCommandWidgetBase`](BtlCommandWidgetBase.md), [`UIWidgetBase`](UIWidgetBase.md).

Skills, items, talk and the rest: what a fighter can choose first. It builds on [`BtlCommandWidgetBase`](BtlCommandWidgetBase.md). The Blueprint fills it.

| Function | What it does |
| --- | --- |
| [`AddCommandUIData`](#addcommanduidata) | Adds a line. |
| [`GetCommandUIDataArray`](#getcommanduidataarray) | Gives the lines. |
| [`IsUseItemCommand`](#isuseitemcommand) | Tells whether the player has any item to use. |
| [`MakeNkmCommandData`](#makenkmcommanddata) | The Blueprint makes a demon's list. |
| [`MakePlayerCommandData`](#makeplayercommanddata) | The Blueprint makes the protagonist's list. |
| [`Setting`](#setting) | The Blueprint makes it ready for a fighter. |

### AddCommandUIData

Adds a line.

```lua
AddCommandUIData(Data: BtlMainCommandUIData)
```

| Takes | Type | |
| --- | --- | --- |
| `Data` | [BtlMainCommandUIData](../structs.md#btlmaincommanduidata) | the command and its button |

**Called by** no Blueprint of the game.

*Read in its code.*

### GetCommandUIDataArray

Gives the lines.

```lua
GetCommandUIDataArray() -> list of BtlMainCommandUIData
```

**Gives** list of [BtlMainCommandUIData](../structs.md#btlmaincommanduidata)

**Called by** no Blueprint of the game.

*Read in its code.*

### IsUseItemCommand

Tells whether the player has any item to use.

```lua
IsUseItemCommand() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### MakeNkmCommandData

The Blueprint makes a demon's list.

```lua
MakeNkmCommandData(NkmIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's number in the party |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### MakePlayerCommandData

The Blueprint makes the protagonist's list.

```lua
MakePlayerCommandData()
```

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### Setting

The Blueprint makes it ready for a fighter.

```lua
Setting(PartyData: BtlParty) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `PartyData` | [BtlParty](../structs.md#btlparty) | the fighter |

**Gives** whether there is anything to show

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `m_CommandUIDataArray` | list of [BtlMainCommandUIData](../structs.md#btlmaincommanduidata) | the commands it shows |  |
