# Names

`smtvv.chara_name_data`, the game's `BPL_CharaNameData`.



| Function | What it does |
| --- | --- |
| [`GetCharaName`](#getcharaname) | Gives a demon's or a person's name in the player's language. |

### GetCharaName

Gives a demon's or a person's name in the player's language.

```lua
smtvv.chara_name_data.GetCharaName(ID: integer) -> text
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the kind of demon, by its number |

**Gives** text

In the game: `GetCharaName(1)` gave `"Satan"` on the map and in a battle

**Called by** 6 functions of the game's Blueprints, among them `BtlAI_DemiFiendNkmBase`, `BtlAI_e139`, `BPL_Garden`, `BP_MapDebug_Garden_SetParty`.

**See** [`smtvv.devil_data.GetDevilName`](devil_data.md#getdevilname)

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*
