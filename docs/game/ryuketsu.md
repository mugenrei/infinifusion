# Calling a Leyline Fount

`smtvv.ryuketsu`, the game's `BPL_Ryuketsu`, a Blueprint the game loads when it needs it.

A Blueprint.

| Function | What it does |
| --- | --- |
| [`CallRyuketsu`](#callryuketsu) | Starts a Leyline Fount as if the player had used it, from anywhere on its map. |

### CallRyuketsu

Starts a Leyline Fount as if the player had used it, from anywhere on its map.

```lua
smtvv.ryuketsu.CallRyuketsu(RyuketsuIndex: integer) -> Success: boolean
```

| Takes | Type | |
| --- | --- | --- |
| `RyuketsuIndex` | integer | `m_Index` of the fount's row in [`smtvv.ryuketsu_data`](ryuketsu_data.md), such as 100 for Tamachi; not the row's own number |

**Gives** whether it is on this map

**Called by** 1 function of the game's Blueprints, in `BP_EventMissionBaseCommon`.

*From the game's own Blueprints that use it. Seen in the running game.*
