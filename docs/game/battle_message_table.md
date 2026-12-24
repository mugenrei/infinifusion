# The battle's messages

`smtvv.battle_message_table`, the game's `BPL_BattleMessageTable`.

| Function | What it does |
| --- | --- |
| [`BattleMessageTableClearInst`](#battlemessagetableclearinst) | Lets the battle's messages go. |
| [`BattleMessageTableCreateInst`](#battlemessagetablecreateinst) | Loads the battle's messages. |
| [`BattleMessageTableGetInst`](#battlemessagetablegetinst) | Gives the battle's messages, or `nil` outside of one. |

### BattleMessageTableClearInst

Lets the battle's messages go.

```lua
smtvv.battle_message_table.BattleMessageTableClearInst()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### BattleMessageTableCreateInst

Loads the battle's messages.

```lua
smtvv.battle_message_table.BattleMessageTableCreateInst(pMessage: ScriptMessageAsset) -> BattleMessageTable
```

| Takes | Type | |
| --- | --- | --- |
| `pMessage` | ScriptMessageAsset | the message file |

**Gives** BattleMessageTable

**Called by** no Blueprint of the game.

*Read in its code.*

### BattleMessageTableGetInst

Gives the battle's messages, or `nil` outside of one.

```lua
smtvv.battle_message_table.BattleMessageTableGetInst() -> BattleMessageTable
```

**Gives** BattleMessageTable

In the game: `BattleMessageTableGetInst()` gave `nil` on the map and in a battle

**Called by** no Blueprint of the game.

*Seen in the running game.*
