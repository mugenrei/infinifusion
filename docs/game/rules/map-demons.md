# The rules of the demons on the map

**Read in the map's Blueprints and in the code; which demons appear was checked in the running game** (Windows). Read only: when they notice you, when they come back, and the extras of the Mitama.

A map has areas with demons. Each area belongs to a *place*, a number on that map (`m_Index`), and each place has a *pack*: up to 7 battles with their shares, and the chances below. The game has 2,082 packs and 3,001 battles; [`smtvv.encount_data`](../encount_data.md) gives them.

## Who appears

An area draws its demons anew each time you come near it, within 100 metres; at 130 it lets them go. It does so for each of its demons, in this order:

1. **Is the place open?** Its start flag must be set and its end flag not. A flag 0 does not count.
2. **A Mitama?** The chance is `m_MitamaRate_NotDLC` in a thousand: mostly 2 to 20, so 0.2 to 2 %. Which of the four is drawn by their shares.
3. **Else a Mitama by the extras?** Only with a Mitama Dance that is switched on, and with `m_MitamaRate` in a hundred: 5 to 80 %. The four count alike then, but only those of the Dances: Wealth brings Saki Mitama, EXP Kushi and Ara Mitama, Miracles Nigi Mitama.
4. **Which battle?** Drawn from the pack by the shares; they make 100 together. A Mitama's battle comes from the pack of its own place.
5. **Which demon do you see?** The pack's `m_SymbolId`, if it is among the enemies of that battle, else the first of them.
6. **Magatsuhi?** If it is not a Mitama: `m_MagatsuhiRate` in a thousand, mostly 3 to 20. Not while the flag `MAP_FLAG_MagatsuhiDevilLock` is set, as it is early in the story.

Demons that stand on the map only once have their own list instead: [`smtvv.unique_symbol_data`](../unique_symbol_data.md).

## Who notices you

A demon of your level or up to 4 levels lower notices you, and any demon above you. Weaker ones flee. With the Miracle Majestic Aura those 2 or more levels lower flee already.

- Of demons that act together, the highest level counts.
- Under Riberama every demon notices you, and so does one with Magatsuhi.
- Under [Estoma](../estoma.md) they do not.
- An area can do without all this (`CheckLevelDifference`): on map 61, demons of 72 of the 201 areas notice you at any level, unless you have Majestic Aura.

The two numbers, -5 and -2, are `Discovery_LevelDifference` and `Discovery_LevelDifference_Kamui` in the row `Normal` of the table `/Game/Blueprints/Map/Encount/Mover/ParamTable/MapSymbolHoseiTable`. [How a demon moves](../classes/MapSymbolComponentCPP.md).

## When they come back

- In Da'at beaten demons come back at [new moon](moon.md). Those that are beaten once and for all have a flag in the save and stay away.
- If you run from the battle, the demon stays. A Mitama or one with Magatsuhi is gone until you leave the area and come back.
- In a dungeon the new moon does not bring them back. The save does not keep who is beaten there, so they are back when the map is loaded again.

## What a mod can do

Decide it while the game runs. Every area asks these two functions, so a hook reaches all of them (**checked in the game**):

```lua
local encounters = smtvv.encount_data

-- Ten times as many Mitama as usual.
encounters.GetEncountPackData_Dungeon.on("post", function(call)
    local pack = call.ReturnValue
    pack.m_MitamaRate_NotDLC = pack.m_MitamaRate_NotDLC * 10
    call.ReturnValue = pack
end)

-- Battle 1225, a group of Ara Mitama, at place 108 of map 61.
encounters.GetRandomEncountId_Dungeon.on("post", function(call)
    if call.mapId == 61 and call.Index == 108 then
        call.ReturnValue = 1225
    end
end)
```

An area asks for its pack only once after the map has loaded, and for a battle at each drawing. If a pack has no place for a Mitama (`m_MitamaIndex_Makka` and the others are 0), a Mitama's chance only leaves its place empty.

Or change the pack itself. The game reads the table when it starts, so this counts from the next start (**checked in the game**):

```json
{ "smtvv.tbcr": [
    { "asset": "/Game/Blueprints/Gamedata/BinTable/Map/EncountData", "table": 0, "entry": 342, "record_size": 100,
      "raw": [ { "offset": 26, "type": "i16", "value": 1000 } ] } ] }
```

`entry` is the pack's number; `GetEncountPackData_Dungeon(map, place)` gives it as its second value.

### A pack in the table

Table 0 of `EncountData`, 100 bytes for each pack:

| Offset | Type | Field | What it is |
| ---: | --- | --- | --- |
| 0 | i16 | `m_MapID` | The map |
| 2 | i16 | `m_Index` | The place on it |
| 4 | i16 | `m_SymbolId` | The demon you see; 0 for the first enemy |
| 6 | u8 | `m_ChainEncountRate` | The base chance of [another battle at once](battle.md#another-battle-at-once), in a hundred |
| 7 | u8 | `m_ChainEncount_NotEntry`, `m_NoChainEncount`, `m_AllSymbolKill` | 32: it does not join other battles; 64: no other battle follows; 128: all demons of the area are beaten with it |
| 8, 12 | i32 | `m_StartFlag`, `m_EndFlag` | The flags that open and close it |
| 16, 18, 20, 22 | i16 | `m_MitamaIndex_Makka`, `_Hero`, `_Nkm`, `_Miitsu` | The places of Saki, Kushi, Ara and Nigi Mitama |
| 24 | i16 | `m_MitamaRate` | The chance of a Mitama by the extras, in a hundred |
| 26 | i16 | `m_MitamaRate_NotDLC` | The chance of a Mitama, in a thousand |
| 28, 30, 32, 34 | i16 | `m_MitamaRate_Makka`, `_Hero`, `_Nkm`, `_Miitsu` | The shares of the four |
| 36 | i32 | `m_MagatsuhiRate` | The chance of Magatsuhi, in a thousand |
| 40 + 4 × n | i16 | `m_List`: `m_Encount_id` | Battle n, from 0 to 14 |
| 42 + 4 × n | i16 | `m_List`: `m_Rate` | its share |

### A battle in the table

Table 1, 28 bytes for each battle:

| Offset | Type | Field | What it is |
| ---: | --- | --- | --- |
| 1 | u8 | `m_BGM` | Its music |
| 2 | u8 | `m_OverrideBGM` | Its music while the Prime Minister's Nahobino fights; 0 for the usual |
| 3 | u8 | `m_EnemyNotAutoUplifting` | How the enemies gather Magatsuhi; not looked into |
| 4 + 2 × n | i16 | `m_EnemyID` | Enemy n, from 0 to 7 |
| 20, 24 | i16 | `m_RowEncountRate`, `m_RowEncountRate2` | The chance of the battle that follows, for battles of the story |
| 22, 26 | i16 | `m_RowEncountId`, `m_RowEncountId2` | Which battle follows |

[What each field does](../encount_data.md#getencountdata).
