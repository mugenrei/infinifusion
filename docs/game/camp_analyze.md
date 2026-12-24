# Demons whose data the player may see

`smtvv.camp_analyze`, the game's `BPL_CampAnalyze`.

| Function | What it does |
| --- | --- |
| [`CampAnalyze_GetAnalyzeOpenList`](#campanalyze_getanalyzeopenlist) | Lists the kinds of demon about which everything is known. |

### CampAnalyze_GetAnalyzeOpenList

Lists the kinds of demon about which everything is known.

```lua
smtvv.camp_analyze.CampAnalyze_GetAnalyzeOpenList() -> list of integer
```

**Gives** list of integer

In the game: `CampAnalyze_GetAnalyzeOpenList()` gave `{430, 431}` on the map and in a battle

**Called by** no Blueprint of the game.

**See** [`smtvv.analyze.Analyze_CheckIsOpenAnalyze`](analyze.md#analyze_checkisopenanalyze)

*Read in its code. Seen in the running game.*
