# What to do next

`smtvv.purpose_data`, the game's `BPL_PurposeData`.

| Function | What it does |
| --- | --- |
| [`GetCurrentPurposeData`](#getcurrentpurposedata) | Tells the label of the line that says what to do next, in the message file `PurposeMess`. |

### GetCurrentPurposeData

Tells the label of the line that says what to do next, in the message file `PurposeMess`.

```lua
smtvv.purpose_data.GetCurrentPurposeData() -> name
```

**Gives** name

In the game: `GetCurrentPurposeData()` gave `"PurposeMess_002"` on the map and in a battle

**Called by** 4 functions of the game's Blueprints, in `MapCommonCtrl`, `BP_CampQuestCtrl2`, `BP_CampTopCtrl`.

*From the game's own Blueprints that use it. Seen in the running game.*
