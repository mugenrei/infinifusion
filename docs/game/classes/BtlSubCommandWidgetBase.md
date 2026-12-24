# The second list of commands

`/Script/Project.BtlSubCommandWidgetBase`, a kind of `BtlCommandWidgetBase`.

It has what these have too: [`BtlCommandWidgetBase`](BtlCommandWidgetBase.md), [`UIWidgetBase`](UIWidgetBase.md).

The list behind a command of a battle. It builds on [`BtlCommandWidgetBase`](BtlCommandWidgetBase.md). The Blueprint fills it.

| Function | What it does |
| --- | --- |
| [`AddCommandUIData`](#addcommanduidata) | Adds a line. |
| [`CreateCommandData`](#createcommanddata) | Chooses which of the lists below to make. |
| [`GetCommandUIDataArray`](#getcommanduidataarray) | Gives the lines. |
| [`MakeCounterListCommand`](#makecounterlistcommand) | The Blueprint makes the list for the answer to an attack. |
| [`MakeNkmCommand`](#makenkmcommand) | The Blueprint makes a demon's list. |
| [`MakeNkmListCommand`](#makenkmlistcommand) | The Blueprint makes a demon's short list. |
| [`MakePlayerCommand`](#makeplayercommand) | The Blueprint makes the protagonist's list. |
| [`MakePlayerListCommand`](#makeplayerlistcommand) | The Blueprint makes the protagonist's short list. |
| [`Setting`](#setting) | The Blueprint makes it ready for a fighter. |

### AddCommandUIData

Adds a line.

```lua
AddCommandUIData(Data: BtlSubCommandUIData)
```

| Takes | Type | |
| --- | --- | --- |
| `Data` | [BtlSubCommandUIData](../structs.md#btlsubcommanduidata) | the command and its button |

**Called by** no Blueprint of the game.

*Read in its code.*

### CreateCommandData

Chooses which of the lists below to make.

```lua
CreateCommandData(isList: boolean, isPlayer: boolean, isCounter: boolean, isChangeCharaUse: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `isList` | boolean | true for the short form |
| `isPlayer` | boolean | true for the protagonist |
| `isCounter` | boolean | true for the answer to an attack |
| `isChangeCharaUse` | boolean | true if they can change places |

**Called by** no Blueprint of the game.

*Read in its code.*

### GetCommandUIDataArray

Gives the lines.

```lua
GetCommandUIDataArray() -> list of BtlSubCommandUIData
```

**Gives** list of [BtlSubCommandUIData](../structs.md#btlsubcommanduidata)

**Called by** no Blueprint of the game.

*Read in its code.*

### MakeCounterListCommand

The Blueprint makes the list for the answer to an attack.

```lua
MakeCounterListCommand(isChangeCharaUse: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `isChangeCharaUse` | boolean | true if they can change places |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### MakeNkmCommand

The Blueprint makes a demon's list.

```lua
MakeNkmCommand(isChangeCharaUse: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `isChangeCharaUse` | boolean | true if they can change places |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### MakeNkmListCommand

The Blueprint makes a demon's short list.

```lua
MakeNkmListCommand(isChangeCharaUse: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `isChangeCharaUse` | boolean | true if they can change places |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### MakePlayerCommand

The Blueprint makes the protagonist's list.

```lua
MakePlayerCommand(isChangeCharaUse: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `isChangeCharaUse` | boolean | true if they can change places |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### MakePlayerListCommand

The Blueprint makes the protagonist's short list.

```lua
MakePlayerListCommand(isChangeCharaUse: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `isChangeCharaUse` | boolean | true if they can change places |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### Setting

The Blueprint makes it ready for a fighter.

```lua
Setting(PartyData: BtlParty, isUseCharaChange: boolean, isCounter: boolean, isList: boolean) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `PartyData` | [BtlParty](../structs.md#btlparty) | the fighter |
| `isUseCharaChange` | boolean | true if they can change places |
| `isCounter` | boolean | true for the answer to an attack |
| `isList` | boolean | true for the short form |

**Gives** whether there is anything to show

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `m_CommandUIDataArray` | list of [BtlSubCommandUIData](../structs.md#btlsubcommanduidata) | the lines it shows, such as skills |  |
