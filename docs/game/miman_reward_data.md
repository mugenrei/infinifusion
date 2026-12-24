# Names of sets of rewards

`smtvv.miman_reward_data`, the game's `BPL_MimanRewardData`.

| Function | What it does |
| --- | --- |
| [`GetMimanRewardItemSetName`](#getmimanrewarditemsetname) | Gives the name of a set of rewards for Miman, such as "Incense Set". |

### GetMimanRewardItemSetName

Gives the name of a set of rewards for Miman, such as "Incense Set".

```lua
smtvv.miman_reward_data.GetMimanRewardItemSetName(itemSetID: integer) -> text
```

| Takes | Type | |
| --- | --- | --- |
| `itemSetID` | integer | the set's number |

**Gives** text

In the game: `GetMimanRewardItemSetName(1)` gave `"Incense Set"` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*
