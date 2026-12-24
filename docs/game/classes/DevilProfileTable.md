# The demons' stories

`/Script/Project.DevilProfileTable`, a kind of `Object`.

The texts about each demon in the menu and the Compendium.

| Function | What it does |
| --- | --- |
| [`Finalize`](#finalize) | Lets it go. |
| [`GetDevilProfile`](#getdevilprofile) | Gives a demon's text. |
| [`MakeUp`](#makeup) | Reads the file. |

### Finalize

Lets it go.

```lua
Finalize()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### GetDevilProfile

Gives a demon's text.

```lua
GetDevilProfile(ID: integer) -> text
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the demon's number |

**Gives** text

**Called by** no Blueprint of the game.

*Read in its code.*

### MakeUp

Reads the file.

```lua
MakeUp(pDevilProfile: ScriptMessageAsset) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `pDevilProfile` | ScriptMessageAsset | the file |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `m_DevilProfileMsg` | list of text | the texts about the demons, by their number |  |
