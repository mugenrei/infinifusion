# ItemTable

Items: what they do, what they cost and where they stand. It is a [binary table](../../concepts/tbcr-records.md), so the service is `smtvv.tbcr`.

`"asset": "item"` (the full path is `/Game/Blueprints/Gamedata/BinTable/Item/ItemTable`)

| `table` | Items | `entry` is |
| --- | --- | --- |
| `usable` | 1 to 220, those you use | The item's number minus 1. Medicine (11) is 10 |
| `skill_items` | 221 to 310, those that teach a skill; the game sells none | The number minus 221 |
| `essences` | 311 to 615 | The number minus 311 |
| `key_items` | 656 to 855 | The number minus 656 |

[Item IDs](../../ids/items.md) has the numbers. The names and descriptions are [game text](../../concepts/script-messages.md).

Medicine for 1 Macca that heals 345 HP:

```json
{ "smtvv.tbcr": [
    { "asset": "item", "table": "usable", "entry": 10, "set": { "buying_price": 1, "hp_recovery": 345 } } ] }
```

The game reads this table once, when it starts, so a change counts from the next start. What the shop has is in [ShopTable](ShopTable.md).

## Table `usable`

| Field | Type | What it does | In the game |
| --- | --- | --- | --- |
| `action` | text, up to 15 characters | The scene it plays in battle |  |
| `id` | i32 | The item's number; -1 when the number is no such item | 1 to 220 |
| `skill_id` | i32 | The skill it does when used; 0 when it works by its own numbers below | 0 to 949 |
| `sort_id` | i32 | Its place in the menu | -1 to 180 |
| `name_sort_id` | i32 | Its place in a list by name | -1 to 107 |
| `hp_recovery` | i32 | How much HP it gives back | 0 to 300 |
| `mp_recovery` | i32 | How much MP it gives back | 0 to 200 |
| `hp_recovery_rate` | u8 | The part of the maximum HP it gives back, in percent | 0 to 100 |
| `mp_recovery_rate` | u8 | The part of the maximum MP it gives back, in percent | 0 to 100 |
| `cures` | u8 | What it cures: 1 brings back who has fallen, 100 cures poison, confusion, charm, sleep, seal and mirage; 0 nothing | 0 to 100 |
| `targets_all` | u8 | 1 if it works on everyone | 0 to 1 |
| `icon` | u8 | Its icon, by its number in [E_ITEM_ICON_ID](../../game/enums.md#e_item_icon_id) | 0 to 19 |
| `use_scene` | u8 | Where it can be used, by its number in [E_ITEM_ENABLE_SCENE](../../game/enums.md#e_item_enable_scene): 1 on the map, 2 in battle, 7 everywhere, 0 nowhere | 0 to 7 |
| `is_infinite` | u8 | 1 if it is never used up | 0 to 1 |
| `max_hp` | u8 | How much it raises the maximum HP for good | 0 to 10 |
| `max_mp` | u8 | How much it raises the maximum MP for good | 0 to 10 |
| `stats.strength` | u8 | How much it raises strength for good | 0 to 1 |
| `stats.vitality` | u8 | How much it raises vitality for good | 0 to 1 |
| `stats.magic` | u8 | How much it raises magic for good | 0 to 1 |
| `stats.agility` | u8 | How much it raises agility for good | 0 to 1 |
| `stats.luck` | u8 | How much it raises luck for good | 0 to 1 |
| `not_sellable` | u8 | 1 if it cannot be sold | 0 to 1 |
| `max_count` | u8 | How many the party can carry | 0 to 99 |
| `exp_rate` | u8 | The experience it gives, in percent of a level | 0 to 100 |
| `nahobino_motion` | u8 | How the Nahobino moves when using it, by its number in [E_NAHOBINO_ITEM_MOTION](../../game/enums.md#e_nahobino_item_motion) | 0 to 2 |
| `usable_by` | u8 | Who can use it: 1 the Nahobino, 2 demons, 3 both | 1 to 3 |
| `skill_potential.physical`, `.fire`, `.ice`, `.electric`, `.force`, `.light`, `.dark`, `.almighty` | u8 | How much it raises the potential for this element | 0 to 1 |
| `skill_potential.ailment` | u8 | How much it raises the potential for ailments | 0 to 1 |
| `skill_potential.support` | u8 | How much it raises the potential for support | 0 to 1 |
| `skill_potential.recovery` | u8 | How much it raises the potential for healing | 0 to 1 |
| `glory` | u8 | The Glory it gives | 0 to 100 |
| `use_condition` | u8 | What is special about it, by its number in [E_ITEM_USECONDITION](../../game/enums.md#e_item_usecondition): 1 goes to the last Leyline Fount, 3 raises a potential, 5 gives Glory, 6 works by itself when the Nahobino falls, 9 cannot be used several at a time | 0 to 9 |
| `shop_list_id` | i8 | Its place in the shop's list; -1 when the shop does not list it | -1 to 51 |
| `battle_sort_type` | u8 | Its group in the battle menu: 1 attacks, 2 support, 3 everything else; 0 for healing and what battle does not have | 0 to 3 |
| `buying_price` | i32 | What it costs in the shop | 0 to 999999 |
| `selling_price` | i32 | What a shop pays for it | 0 to 12500 |

The table also has `kind`, `not_buyable`, `demon_use_type`, `moon_time`, `skill_potential.ailment_recovery`, `valid_turns`, `valid_time`, `skill_source`. All of the game's records have the same there, so I can't say what a change does.

## Table `essences`

| Field | Type | What it does | In the game |
| --- | --- | --- | --- |
| `id` | i32 | The item's number | 311 to 615 |
| `demon_id` | i32 | Whose essence it is, by [demon ID](../../ids/demons.md); 0 none | 0 to 1118 |
| `sort_id` | i32 | Its place in the menu | -1 to 300 |
| `name_sort_id` | i32 | Its place in a list by name | -1 to 299 |
| `buying_price` | i32 | What it costs in the shop | 0 to 150000 |
| `shop_list_id` | i8 | Its place in the shop's list; -1 when the shop never sells it | -1 to 117 |

## Table `key_items`

| Field | Type | What it does | In the game |
| --- | --- | --- | --- |
| `id` | i32 | The item's number | 656 to 855 |
| `kind` | u8 | 4, a key item, by its number in [E_ITEM_KIND](../../game/enums.md#e_item_kind) | 4 in all |
| `max_count` | u8 | How many the party can carry | 1 to 99 |
| `magatsuhi_race` | u8 | The race whose Magatsuhi skill it opens; 0 none | 0 to 48 |
| `sort_id` | i32 | Its place in the menu | -1 to 328 |
| `name_sort_id` | i32 | Its place in a list by name | -1 to 133 |

## Table `skill_items`

| Field | Type | What it does | In the game |
| --- | --- | --- | --- |
| `id` | i32 | The item's number; -1 none | 221 to 310 |
| `skill_id` | i32 | The skill it teaches | 201 to 250 |
| `sort_id` | i32 | Its place in the menu | -1 to 143 |
| `name_sort_id` | i32 | Its place in a list by name | -1 to 143 |
| `kind` | u8 | Its kind | 1 in all |
| `max_count` | u8 | How many the party can carry | 0 in all |
| `needed_items.1.item_id` to `.5.item_id` | i32 | The item's number | 0 in all |
| `needed_items.1.count` to `.5.count` | i32 | How many of it | 0 in all |
| `buying_price` | i32 | What it costs | 500 in all |
| `selling_price` | i32 | What a shop pays for it | 250 in all |

## Relics have no names

Table 4 of this asset has the relics, and it is the one table here without names. Its own header says 100 records of 16 bytes, but the game steps through it by 20 bytes and
reads past its end, so a "record" of it is not a relic. Changing one by bytes changes parts of two. Leave it alone.
