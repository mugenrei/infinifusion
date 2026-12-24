# The words for a bad status

`/Script/Project.BattleMessageTable`, a kind of `Object`.

The texts of a battle.

| Function | What it does |
| --- | --- |
| [`GetBstMessage`](#getbstmessage) | Gives the text for a bad status. |

### GetBstMessage

Gives the text for a bad status.

```lua
GetBstMessage(status: E_BAD_STATUS) -> text
```

| Takes | Type | |
| --- | --- | --- |
| `status` | [E_BAD_STATUS](../enums.md#e_bad_status) | the bad status |

**Gives** text

**Called by** no Blueprint of the game.

*Read in its code.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `m_BstMessage` | list of text | the messages of the ailments, by their number |  |
