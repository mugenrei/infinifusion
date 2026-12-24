# Names of places

`smtvv.map_area_name`, the game's `BPL_MapAreaName`.

| Function | What it does |
| --- | --- |
| [`GetMapAreaNameText`](#getmapareanametext) | Gives a place's name in the player's language. |

### GetMapAreaNameText

Gives a place's name in the player's language.

```lua
smtvv.map_area_name.GetMapAreaNameText(Label: name) -> text
```

| Takes | Type | |
| --- | --- | --- |
| `Label` | name | its label in the message file `MapAreaName` |

**Gives** text

In the game: `GetMapAreaNameText("test")` gave `""` on the map and in a battle

**Called by** 21 functions of the game's Blueprints, among them `BPL_MapDebug`, `BP_MapDebugManualWarpActor`, `WB_ManualWarp_Ryuketsu`, `MM_M060_E0767`.

*From the game's own Blueprints that use it. Seen in the running game.*
