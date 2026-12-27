# EncountData

Which demons you meet on the map, and in which battle. It is a [binary table](../../concepts/tbcr-records.md), so the service is `smtvv.tbcr`.

`"asset": "encount_data"` (the full path is `/Game/Blueprints/Gamedata/BinTable/Map/EncountData`)

| `table` | What a record is | `entry` is |
| --- | --- | --- |
| `packs` | A place on a map: its battles with their shares, and the chances of a Mitama and of Magatsuhi | The pack's number. `smtvv.encount_data.GetEncountPackData_Dungeon(map, place)` gives it as its second value |
| `battles` | One battle: its enemies and its music | The battle's number, the one in a pack |

Two Pixies and a Beelzebub in battle 71, and a Mitama at every turn in pack 342:

```json
{ "smtvv.tbcr": [
    { "asset": "encount_data", "table": "battles", "entry": 71, "set": { "enemies": [59, 59, 81] } },
    { "asset": "encount_data", "table": "packs", "entry": 342, "set": { "mitama_chance": 1000 } } ] }
```

The game reads this table once, when it starts, so a change counts from the next start. How the game draws from it: [the demons on the map](../../game/rules/map-demons.md). The battles of the story are in
[EventEncountData](EventEncountData.md).

## Table `battles`

| Field | Type | What it does | In the game |
| --- | --- | --- | --- |
| `music` | u8 | Its music, by number; 0 the usual | 0 to 75 |
| `override_music` | u8 | Its music while the Prime Minister's Nahobino fights; 0 the usual | 0 to 7 |
| `enemy_not_auto_uplifting` | u8 | 0 in every battle but one, 1 in that. I don't know what it does | 0 to 1 |
| `enemies` | u16 x 8 | Up to 8 enemies, by their number; 0 none | 0 to 933 |
| `next_battles.1.chance` to `.2.chance` | u16 | The chance of the first battle that follows; 100 in one battle, 0 in all others | 0 to 100 |
| `next_battles.1.id` to `.2.id` | u16 | The first battle that follows | 0 to 8 |

The table also has `surprise`. All of the game's records have the same there, so I can't say what a change does.

`enemies` takes the whole list: leave out the places at the end that are empty. The numbers are [demon IDs](../../ids/demons.md); what each enemy
is worth is in [`nkm_base` `enemy`](../demons/NKMBaseTable.md#table-enemy), and changes there count for every battle that has it.

## Table `packs`

| Field | Type | What it does | In the game |
| --- | --- | --- | --- |
| `map_id` | u16 | The map | 0 to 999 |
| `place` | u16 | The place on it | 0 to 999 |
| `shown_demon_id` | u16 | The demon you see; 0 the first enemy of the battle | 0 to 891 |
| `next_battle_chance` | u8 | The base chance of [another battle at once](../../game/rules/battle.md#another-battle-at-once), in a hundred | 0 to 60 |
| `options` | u8 | Added together: 32 it does not join other battles, 64 no other battle follows, 128 all demons of the area are beaten with it | 0 to 224 |
| `start_event_flag` | i32 | The event flag that opens it; 0 none | 0 to 4147 |
| `end_event_flag` | i32 | The event flag that closes it; 0 none | 0 to 4243 |
| `mitama_places.saki` | u16 | The place whose pack has the Saki Mitama; 0 none | 0 to 904 |
| `mitama_places.kushi` | u16 | The place whose pack has the Kushi Mitama; 0 none | 0 to 903 |
| `mitama_places.ara` | u16 | The place whose pack has the Ara Mitama; 0 none | 0 to 901 |
| `mitama_places.nigi` | u16 | The place whose pack has the Nigi Mitama; 0 none | 0 to 902 |
| `mitama_extra_chance` | u16 | The chance of a Mitama by the extras of the game, in a hundred | 0 to 80 |
| `mitama_chance` | u16 | The chance of a Mitama, in a thousand | 0 to 20 |
| `mitama_shares.saki` | u16 | The share of the Saki Mitama | 0 to 65 |
| `mitama_shares.kushi` | u16 | The share of the Kushi Mitama | 0 to 60 |
| `mitama_shares.ara` | u16 | The share of the Ara Mitama | 0 to 65 |
| `mitama_shares.nigi` | u16 | The share of the Nigi Mitama | 0 to 10 |
| `magatsuhi_chance` | i32 | The chance that a demon has Magatsuhi, in a thousand | 0 to 200 |
| `battles.1.id` to `.15.id` | u16 | The battle's number; 0 none | 0 to 2932 |
| `battles.1.share` to `.15.share` | u16 | Its share against the others | 0 to 100 |

The shares of a pack's battles make 100 together, and so do those of the four Mitama. A pack without a place for a Mitama has none, whatever its chance is.
