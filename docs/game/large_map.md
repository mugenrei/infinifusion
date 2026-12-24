# Is this Da'at?

`smtvv.large_map`, the game's `BPL_LargeMap`.

| Function | What it does |
| --- | --- |
| [`CurrentMapIsDaath`](#currentmapisdaath) | Tells whether the map the player is on is one of Da'at: 60 to 79. |
| [`CurrentMapShouldPlayMoonAgeSE`](#currentmapshouldplaymoonagese) | Tells whether the moon's sound plays on this map: 16, 35, 36, 38, 60 to 64, 92 and 101. |
| [`MapIdIsDaath`](#mapidisdaath) | Tells whether a map is one of Da'at: 60 to 79. |
| [`SetLandscapeMaterial_InDevelop`](#setlandscapematerial_indevelop) | A help for the makers; it does nothing in the retail game. |

### CurrentMapIsDaath

Tells whether the map the player is on is one of Da'at: 60 to 79.

```lua
smtvv.large_map.CurrentMapIsDaath() -> boolean
```

**Gives** boolean

In the game: `CurrentMapIsDaath()` gave `true` on the map and in a battle

**Called by** 12 functions of the game's Blueprints, among them `BPL_MapCommon`, `BP_MapDebugManualWarpActor`, `ProjectGameMode`, `MapCommonCtrl`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### CurrentMapShouldPlayMoonAgeSE

Tells whether the moon's sound plays on this map: 16, 35, 36, 38, 60 to 64, 92 and 101.

```lua
smtvv.large_map.CurrentMapShouldPlayMoonAgeSE() -> boolean
```

**Gives** boolean

In the game: `CurrentMapShouldPlayMoonAgeSE()` gave `true` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_MoonAgeCtrl`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### MapIdIsDaath

Tells whether a map is one of Da'at: 60 to 79.

```lua
smtvv.large_map.MapIdIsDaath(mapId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `mapId` | integer | the map's number, such as 60 (Minato) or 61 |

**Gives** boolean

In the game: `MapIdIsDaath(60)` gave `true` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `WB_Minimap`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### SetLandscapeMaterial_InDevelop

A help for the makers; it does nothing in the retail game.

```lua
smtvv.large_map.SetLandscapeMaterial_InDevelop(InLandscape: Landscape, InNewMaterial: MaterialInterface)
```

| Takes | Type | |
| --- | --- | --- |
| `InLandscape` | Landscape |  |
| `InNewMaterial` | MaterialInterface |  |

**Called by** 1 function of the game's Blueprints, in `BP_ViewGroundSlope`.

*Read in its code.*
