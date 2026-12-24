# TalkBaseData

The numbers behind negotiation: what a demon asks for, how much, and what it does with your answer. It is a
[binary table](../../concepts/tbcr-records.md), so the service is `smtvv.tbcr`.

`"asset": "talk_base"` (the full path is `/Game/Blueprints/Gamedata/BinTable/Battle/Talk/Table/TalkBaseData`)

Demons ask half the Macca, and one that got something twice is content:

```json
{ "smtvv.tbcr": [
    { "asset": "talk_base", "table": "balance", "entry": 15, "set": { "value": 40 } },
    { "asset": "talk_base", "table": "balance", "entry": 16, "set": { "value": 50 } },
    { "asset": "talk_base", "table": "balance", "entry": 17, "set": { "value": 60 } },
    { "asset": "talk_base", "table": "when_given", "entry": 1,
      "set": { "success": 100, "ask_again": 0, "leave": 0 } } ] }
```

## Fields

| Table | Field | Entry | Meaning |
| --- | --- | --- | --- |
| `balance` (0, 4 bytes) | `value` | The number of the rule, 0 to 93 | A price rate, chance or limit |
| `macca` (3, 4 bytes) | `value` | The demon's level - 1, to 149 | The Macca a demon of that level asks for, before the rates |
| `when_given` (6, 24 bytes) | `none`, `success`, `ask_again`, `end`, `leave`, `enemy_turn` | How often you gave what it asked for, 1 to 5 times: 0 to 4 | How likely the demon does each of these; the chances are shares of their sum |
| `when_refused` (7, 24 bytes) | the same | How often you refused, 0 to 4 | After "Ask for something else" |
| `when_missing` (8, 24 bytes) | the same | How often you had to say so, 0 to 4 | After "I don't have that" |
| `when_stopped` (9, 24 bytes) | the same | How often you gave something before, 0 to 4 | After "That should be enough" |

What each of the 94 rules does, with the game's own names for them, is in [the rules of negotiation](../../game/rules/negotiation.md).
