# NKMBaseTable

A demon's numbers: level, race, HP, stats, skills, affinities, how it talks. If you change how a demon fights, this is the
table. It is a [binary table](../../concepts/tbcr-records.md), so the service is `smtvv.tbcr`.

`"asset": "nkm_base"` (the full path is `/Game/Blueprints/Gamedata/BinTable/Devil/NKMBaseTable`)

| `table` | What it is |
| --- | --- |
| `base` | The demon as your ally and in the compendium |
| `enemy` | The same demon as an enemy: its own HP, stats, EXP, Macca and drops |
| `enemy_levels` | What an enemy of each level is worth, when it fights at another level than its own |
| `godborn` | The level of the enemies in a Godborn game, and how often they drop items |

`base` and `enemy` have 1201 records, one for each demon ID from 0 to 1200. `entry` is the [demon ID](../../ids/demons.md): 59 is Pixie.

Pixie, tougher and with Zio:

```json
{ "smtvv.tbcr": [
    { "asset": "nkm_base", "table": "base", "entry": 59,
      "set": { "hp": 60, "mp": 100, "stats.magic": 12,
               "skills": [97, 107, 31],
               "affinities.fire": 50, "affinities.electric": 0, "affinities.dark": 100 } } ] }
```

97 is Dia, 107 is Patra and 31 is Zio. She now resists Fire, blocks Electric, and is no longer weak to Dark. Everything else stays as
it was.

On this page: [a demon of your own](#a-demon-of-your-own), every field of [`base`](#table-base), [`enemy`](#table-enemy), [`enemy_levels`](#table-enemy_levels) and [`godborn`](#table-godborn), and what the numbers mean:
[affinities](#affinity-codes), [races](#races), [alignment](#alignment), [talk types](#talk-types).

> [!NOTE]
> The values in the tables below are what the game's own records have. They are not limits. Offsets are only for
> [writing raw bytes](../../concepts/tbcr-records.md#tables-without-names).

## A demon of your own

`smtvv.devil_data` gives you a new demon. It starts as a copy of one the game has, in every place where the game keeps something about a demon, and you say what is different. Here is Mira,
made from Jack Frost (58). Pixie and Erthys make her:

```json
{ "smtvv.devil_data": [
    { "name": "my_mod_mira", "from": 58,
      "title": { "en": "Mira", "ja": "ミラ" },
      "profile": "A small storm that decided to\nwalk around.",
      "set": { "level": 11, "skills": [31, 97] },
      "enemy": { "level": 11, "hp": 90 },
      "fusion": [59, 158] } ] }
```

```lua
smtvv.devil_data {
    name = "my_mod_mira", from = 58,
    title = { en = "Mira", ja = "ミラ" },
    profile = "A small storm that decided to\nwalk around.",
    set = { level = 11, skills = { 31, 97 } },
    enemy = { level = 11, hp = 90 },
    fusion = { 59, 158 },
}
```

```cpp
mod.define("smtvv.devil_data",
    sdk::object({{"name", "my_mod_mira"}, {"from", 58},
                 {"title", sdk::object({{"en", "Mira"}, {"ja", "ミラ"}})},
                 {"profile", "A small storm that decided to\nwalk around."},
                 {"set", sdk::object({{"level", 11}, {"skills", sdk::list({31, 97})}})},
                 {"enemy", sdk::object({{"level", 11}, {"hp", 90}})},
                 {"fusion", sdk::list({59, 158})}}));
```

| Field | Required | Meaning |
| --- | --- | --- |
| `name` | yes | Your name for it. Recipes, battles and scripts use it. Begin it with a short name of your mod. |
| `from` | yes | The number of the demon it starts from, one of the game's. What you leave out is as that one has it; where that one has nothing, yours has nothing. |
| `title` | no | The name in the game: a text, or one for each language. Without it, the other demon's. |
| `profile` | no | What the Compendium says about it. Put `\n` where a line ends. Without it, the other demon's. |
| `set` | no | What is different as an ally: the fields of [`base`](#table-base), except `id`. |
| `enemy` | no | What is different as an enemy: the fields of [`enemy`](#table-enemy), except `id`. |
| `fusion` | no | The two to four demons of its special fusion, by number. |
| `figure` | no | The Blueprint of its own model, from your pak: `/Game/Blueprints/Character/Devil/Dev1042/Dev1042`. Without it, it looks like the other demon. |
| `portrait` | no | The name of its picture in `/Game/Design/UI/CharaIcon/Textures`, from your pak. |
| `tables` | no | What is different in one of [the other places](#the-other-places), by the table's name. |
| `prefer` | no | A number you would like, if it is free. You need it only when saves already have your demon from a pak, or when your pak's files need a number of their own. |

- **`{"$id": "my_mod_mira"}`** is its number wherever a demon's number goes: another recipe's `ingredients`, the `enemies` of a battle. A script has it from `infinifusion.id("my_mod_mira")`, a native plugin from
  `mod.id("my_mod_mira")`.
- **There is room for 265 new demons**, of all mods together: that many numbers have no demon in the game. A save keeps the number, and the same mod gets the same number in another installation
  ([how](../../REFERENCE.md#new-entries-id)).
- **What two demons make**: with any other demon it makes what the demon it comes from makes. So Mira and Pixie make what Jack Frost and Pixie make. `"no_compendium_summon": 1` or `"guest": 1` in `set` keeps it out of fusions, as the
  game does it.
- **Normal fusions never make it**, only its recipe does. The game's list of pairs has no place for that yet.
- As an enemy it is as strong as the other demon until you say so: `level` in `set` does not change `enemy`.
- **The voice belongs to the figure.** It is that of the demon whose number the figure's Blueprint has in `CharacterId`. With a figure of the game there is nothing to do. For your own, leave
  the number of the demon whose voice it should have; your new demon's own number gives it the voice of the one it comes from.
- With `figure`, the cameras are still made for the other demon. Look at yours on each screen, and change what is off in `tables`.

### The other places

`tables` takes these, each with the fields of its rows. What it is not given is a copy too:

| Table | What it says |
| --- | --- |
| `DevilUIGraphicsTable` | [Its portrait and its place in lists](DevilUIGraphicsTable.md) |
| `DevilAssetTable` | [Its figure](../demon-setup.md): `figure` sets the Blueprint. `DMAssetID` is the mesh it breaks into when it falls as ice or stone: with a `figure`, give its own here, or it breaks into the other demon's |
| `EventUnitePosition` | [Its place in the fusion scene](../demon-setup.md) |
| `StatusCameraSetUpTable`, `StatusBattleCameraSetUpTable`, `PartyStatusCameraOffsetTable`, `TalkCameraOffsetTable`, `TalkQuizCameraTable` | [Cameras](../cameras.md) of the status screen, the party and a talk. The first two only with a `figure` |
| `GardenDevilParamTable`, `Garden_DevilCollisionTable`, `Garden_DevilTalkAreaSizeTable`, `GardenTalkHeightOverrideTable`, `GardenSitHeightAdjustTable`, `Garden_FCCollisionAdjustDevilTable`, `GardenFCCollisionAdjustLLTable`, `GardenDevilUniqueMsgTable`, `GardenDevilReplacementIDTable` | [The Demon Haunt](../demon-haunt.md) |
| `MapSymbolParamTable` | How it walks on the map |
| `DevilUIGraphicsLocalizedNameSortIdTable` | Its place when a list is sorted by name: `NameSortId`. The copy has the place of the demon it comes from, so Mira stands beside Jack Frost, not under M. Give it the `NameSortId` of the demon she should stand beside |

```json
"tables": { "EventUnitePosition": { "Scale": 0.8 }, "GardenDevilParamTable": { "DevilScale": 0.9 } }
```

## Table `base`

### Identity

| Field | Offset | Type | What it does | Values |
| --- | ---: | --- | --- | --- |
| `id` | 0 | i32 | Demon ID. | The record's own number. Leave it alone. |
| `name_id` | 4 | i32 | Which `CharacterName` entry is the demon's name. | The number in the label: 59 for `CHR_NAME_059_PIXIE`. An empty slot has 58, Jack Frost. See [Names](../names-and-profiles.md). |
| `race` | 8 | u8 | Race (fusion group). | 2 to 49, see [Races](#races). |
| `alignment_light_dark` | 15 | u8 | Light/dark alignment. | 1 neutral, 2 light, 3 dark. |
| `alignment_law_chaos` | 16 | u8 | Law/chaos alignment. | 1 neutral, 4 law, 5 chaos. |
| `level` | 20 | i32 | Base level. | 1 to 99 in the base game. |
| `is_recruitable` | 24 | u8 | Whether the demon can join you. | 0 or 1. 277 records have 1. |
| `description_demon_id` | 44 | i32 | Demon whose compendium description is shown. | 0 means its own. A few variants point at another ID (Saki Mitama 159 uses 163). |
| `location_label.old_route_1` | 448 | i32 | Where it is found in the Canon of Creation: the area. | A label number. 120 in most records, which means none. I don't know which list it counts in. |
| `location_label.old_route_2` | 452 | i32 | The same, the place. | 0 if unused. |
| `location_label.new_route_1` | 456 | i32 | The area in the Canon of Vengeance. | Almost always equals `old_route_1`. |
| `location_label.new_route_2` | 460 | i32 | The place in the Canon of Vengeance. | Almost always equals `old_route_2`. |

### Stats

How a level-up works them out, with the sums: [the rules of a level-up](../../game/rules/level-up.md).

| Field | Offset | Type | What it does | Values |
| --- | ---: | --- | --- | --- |
| `hp` | 48 | i32 | Base HP. | 1 to 199031 (the high end is bosses). |
| `mp` | 52 | i32 | Base MP. | 40 to 10378. 9999 is common. |
| `hp_growth` | 56 | i32 | How fast its HP grow with its level: [the sum](../../game/rules/level-up.md#hp-and-mp). | 0 to 28. |
| `mp_growth` | 60 | i32 | How fast its MP grow. | 0 to 27. |
| `stats.strength` | 64 | i32 | Strength. | 2 to 400. |
| `stats.vitality` | 68 | i32 | Vitality. | 3 to 198. |
| `stats.magic` | 72 | i32 | Magic. | 2 to 140. |
| `stats.agility` | 76 | i32 | Agility. | 2 to 132. |
| `stats.luck` | 80 | i32 | Luck. | 2 to 132. |
| `stats.strength_growth` | 84 | i32 | How likely a new level's points [go to this stat](../../game/rules/level-up.md#a-demons-stats), against the other four. | 0 to 33. |
| `stats.vitality_growth` | 88 | i32 | The same for Vitality. | 0 to 33. |
| `stats.magic_growth` | 92 | i32 | The same for Magic. | 0 to 38. |
| `stats.agility_growth` | 96 | i32 | The same for Agility. | 0 to 36. |
| `stats.luck_growth` | 100 | i32 | The same for Luck. | 0 to 29. |

### Skills

Skill IDs are the numbers in [Skill IDs](../../ids/skills.md). 0 is an empty slot.

| Field | Offset | Type | What it does | Values |
| --- | ---: | --- | --- | --- |
| `skills` | 132 | i32 x 8 | Skills the demon has from the start. | Up to 8 skill IDs. Base demons use 0 to 8 slots. |
| `auto_skills` | 164 | i32 x 4 | Automatic skills in a list of their own. | 0 in every record: the game keeps a demon's automatic skills in `skills`, with the others. |
| `learned_skills.1.level` to `.8.level` | 180, 188 ... 236 | i32 | Level at which the learned skill in the same slot is gained. | 0 for an empty slot. Base demons use up to 3 slots, in rising level order, each at or above the demon's level. |
| `learned_skills.1.skill` to `.8.skill` | 184, 192 ... 240 | i32 | The skill gained at that level. | Skill ID. |
| `learned_auto_skills.1.level` to `.4.level` | 244, 252, 260, 268 | i32 | Same idea for automatic skills. | 0 in every record, as above. |
| `learned_auto_skills.1.skill` to `.4.skill` | 248, 256, 264, 272 | i32 | | 0 in every record. |
| `unique_skill` | 276 | i32 | The demon's Innate Skill. | 0 for none, otherwise 531 to 712 in the base game. |

`skills` takes the whole list: `"skills": [97, 107, 31]`. The skills it learns later are written one by one: `"learned_skills.3.level": 8, "learned_skills.3.skill": 3`.

### Affinities

One field per element or ailment, written as `affinities.<name>`. The value is the same code for all of them, see [Affinity codes](#affinity-codes).

| Field | Offset | Notes |
| --- | ---: | --- |
| `affinities.physical` | 280 | |
| `affinities.fire` | 284 | |
| `affinities.ice` | 288 | |
| `affinities.electric` | 292 | |
| `affinities.force` | 296 | |
| `affinities.light` | 300 | |
| `affinities.dark` | 304 | |
| `affinities.almighty` | 308 | 100 in every base record except the Mitama (50). |
| `affinities.poison` | 312 | |
| `affinities.vertigo` | 316 | Stun, going by the name. 100 in every base record. |
| `affinities.confusion` | 320 | |
| `affinities.charm` | 324 | |
| `affinities.sleep` | 328 | |
| `affinities.mute` | 332 | The Seal ailment in English. |
| `affinities.stray` | 336 | 100 in every base record. |
| `affinities.burn` | 340 | 100 in every base record but one. |
| `affinities.freeze` | 344 | 100 in every base record but two. |
| `affinities.shock` | 348 | 100 in every base record. |
| `affinities.laceration` | 352 | 100 in every base record. |
| `affinities.stone` | 356 | 100 in every base record but one. |
| `affinities.mirage` | 360 | |
| `affinities.mud` | 364 | 100 in every base record. |
| `affinities.darkness` | 368 | 100 in every base record. Shroud in English. |

The base game only varies physical, the seven elements, poison, confusion, charm, sleep, mute and mirage. The ailments that are 100 everywhere can still be written; I haven't tried whether that does anything.

### Skill potential

Skill potential is how good the demon is with each kind of skill. Positive is better, negative is worse. The game shows it as "Fire Potential" and so on. +1 is worth 10 % more damage and +9 55 %; ailments, healing and MP costs have numbers of their own: [skill potential](../../game/rules/battle.md#skill-potential).

| Field | Offset | Type | Values |
| --- | ---: | --- | --- |
| `skill_potential.physical` | 392 | i32 | -8 to 9 in the base game. The game knows -9 to 9. |
| `skill_potential.fire` | 396 | i32 | |
| `skill_potential.ice` | 400 | i32 | |
| `skill_potential.electric` | 404 | i32 | |
| `skill_potential.force` | 408 | i32 | |
| `skill_potential.light` | 412 | i32 | |
| `skill_potential.dark` | 416 | i32 | |
| `skill_potential.almighty` | 420 | i32 | |
| `skill_potential.ailment` | 424 | i32 | |
| `skill_potential.support` | 428 | i32 | From 5 on it stays the same. |
| `skill_potential.recovery` | 432 | i32 | The same. |
| `skill_potential.ailment_recovery` | 436 | i32 | The same as `recovery` in every demon. |

### Talking and gifts

| Field | Offset | Type | What it does | Values |
| --- | ---: | --- | --- | --- |
| `talk_type` | 108 | u8 | Its voice: which lines it has after a fusion, on a level-up and so on, and [at which moon it likes to talk](../../game/rules/negotiation.md#its-mood-and-the-moon). A row number in `DevilMsgTable`. | 0 is none. See [Talk types](#talk-types). |
| `replacement_talk_type` | 109 | u8 | Fallback tone when `talk_type` has no Demon Haunt lines. | 0 for most demons. Needed when `talk_type` is a new type of your own. |
| `gift_event` | 104 | u8 | I don't know. | 0, 5, 10 or 11 in the base game. |
| `gift_type` | 105 | u8 | Which group of items it can [give you on a level-up](../../game/rules/level-up.md#a-gift). | 1 to 11. |

### Its normal attack

| Field | Offset | Type | What it does | In the game |
| --- | ---: | --- | --- | --- |
| `attack_styles.weapon` | 9 | u8 | 1 if it has a weapon, a sting, a bite or claws. Meant for skills that need one; no skill of the game asks for it. | 0 to 1. |
| `attack_styles.physical` | 10 | u8 | 1 in every demon. | 1 in all. |
| `attack_styles.needle` | 11 | u8 | 1 if it has a weapon, a sting, a bite or claws. Meant for skills that need one; no skill of the game asks for it. | 0 to 1. |
| `attack_styles.bite` | 12 | u8 | 1 if it has a weapon, a sting, a bite or claws. Meant for skills that need one; no skill of the game asks for it. | 0 to 1. |
| `attack_styles.claw` | 13 | u8 | 1 if it has a weapon, a sting, a bite or claws. Meant for skills that need one; no skill of the game asks for it. | 0 to 1. |
| `attack_styles.magic` | 14 | u8 | 1 in every demon. | 1 in all. |
| `normal_attack_target` | 25 | u8 | Whom its normal attack hits: 0 one enemy, 1 all of them. Only Yamata-no-Orochi has 1. | 0 to 1. |
| `normal_attack_min_hits` | 26 | u8 | How often its normal attack hits at least; 1 in every demon. | 1 in all. |
| `normal_attack_max_hits` | 27 | u8 | How often it hits at most; 1 in every demon. | 1 in all. |
| `normal_attack_element` | 28 | u8 | The element of its normal attack; 0, physical, in every demon. | 0 in all. |
| `normal_attack_accuracy` | 29 | u8 | The chance of its normal attack to hit, in percent. | 98 to 100. |
| `normal_attack_ailment` | 30 | u8 | An ailment its normal attack causes. | 0 to 2. |
| `normal_attack_add_hit_rate` | 31 | u8 | 5 in nearly every demon. I don't know what it does. | 0 to 5. |
| `normal_attack_power` | 32 | i32 | The power of its normal attack in percent; 100 in nearly every demon. | 50 to 150. |
| `stun_hp` | 36 | i32 | 70 in every demon. I don't know what it does. | 70 in all. |
| `wait_recovery` | 40 | i32 | 100 in nearly every demon. | 50 to 150. |
| `critical_bonus` | 114 | u8 | Added to its chance of a critical hit, in percent. | 0 to 200. |

### Fusion, the Compendium and guests

| Field | Offset | Type | What it does | In the game |
| --- | ---: | --- | --- | --- |
| `guest` | 17 | u8 | Who the guest is: 1 Atsuta, 2 Dazai, 3 Tao, 4 Yoko, 5 the Demi-fiend; 0 no guest. | 0 to 5. |
| `guest_level` | 18 | u8 | The level a guest is made for when joining; 0 for all others. | 0 to 99. |
| `special_fusion_only` | 106 | u8 | 1 if only a special fusion makes it, or none. | 0 to 1. |
| `no_fusion_accident` | 107 | u8 | 1 if a fusion accident never makes it. | 0 to 1. |
| `non_talk_type` | 110 | u8 | No record sets it, so I can't say. | 0 in all. |
| `norito_voice` | 111 | u8 | No record sets it, so I can't say. | 0 in all. |
| `voice_type` | 112 | u8 | No record sets it, so I can't say. | 0 in all. |
| `bad_voice` | 113 | u8 | No record sets it, so I can't say. | 0 in all. |
| `no_compendium_summon` | 115 | u8 | 1 if the Compendium cannot summon it. | 0 to 1. |
| `fusion_event_flag` | 116 | i32 | The event flag that must be set before you can fuse it; 0 none. | 0 to 7925. |
| `compendium_price_rate` | 120 | i32 | A factor of its price in the Compendium, in percent. | 0 to 1000. |
| `skill_slots` | 124 | i32 | 4 in every demon. | 4 in all. |
| `auto_skill_slots` | 128 | i32 | No record sets it, so I can't say. | 0 in all. |
| `no_dismiss_event_flag` | 440 | i32 | The event flag that keeps it from being dismissed; 511 for Tao, 512 for Yoko. | 0 to 512. |
| `dismiss_event_flag` | 444 | i32 | The event flag that lets it be dismissed again. | 0 in all. |

`affinities.reserved` (372, i32 x 5) are places for ailments the game does not have, 100 in every demon. If you write them, write all five.

## Table `enemy`

The same demon when it fights you. The name comes from `base`, and everything else is separate: if Pixie resists Fire as your ally, she
doesn't as an enemy until you write it here too.

A tougher enemy Pixie, with a better drop:

```json
{ "smtvv.tbcr": [
    { "asset": "nkm_base", "table": "enemy", "entry": 59,
      "set": { "hp": 90, "exp": 100, "macca": 40,
               "item_drops.2.item_id": 9, "item_drops.2.chance": 100,
               "skills": [103, 31],
               "affinities.fire": 50, "affinities.electric": 0, "affinities.dark": 100 } } ] }
```

Item 9 is the Amrita Soda. Her first drop stays as it is.

| Field | Offset | Type | What it does | Values |
| --- | ---: | --- | --- | --- |
| `id` | 0 | i32 | Demon ID. | Equals the record number. |
| `level` | 4 | i32 | Enemy level. In a Godborn game it is [worked out anew](../../game/rules/battle.md#the-level-of-an-enemy). | 1 to 99. |
| `hp` | 8 | i32 | Enemy HP. | 15 to 200000. |
| `mp` | 12 | i32 | Enemy MP. | 40 to 9999. |
| `stats.strength` | 16 | i32 | Strength. | 2 to 400. |
| `stats.vitality` | 20 | i32 | Vitality. | 3 to 198. |
| `stats.magic` | 24 | i32 | Magic. | 2 to 140. |
| `stats.agility` | 28 | i32 | Agility. | 2 to 132. |
| `stats.luck` | 32 | i32 | Luck. | 2 to 132. |
| `is_recruitable` | 38 | u8 | Whether it can be talked into joining. Also decides which half of `enemy_levels` counts. | 0 or 1. |
| `is_boss` | 44 | u8 | Whether it is a boss. | 0 or 1. |
| `turn_icons` | 47 | u8 | How many [Press Turn icons](../../game/rules/battle.md#press-turn-icons) it brings. | 1, bosses 2 to 8. |
| `normal_attack_power` | 56 | i32 | Strength of its normal attack in percent. | 100 for most. |
| `exp` | 72 | i32 | EXP given when it dies. | 0 to 296080. |
| `macca` | 76 | i32 | Macca given. | 0 to 61800. |
| `ai` | 84 | i32 | Who decides its turns: the number of the Blueprint `BtlAI_e<ai>`. See [what an enemy does](../../game/rules/battle.md#what-an-enemy-does). | 55 for the common demons. |
| `critical_bonus` | 102 | u8 | Added to its chance of a critical hit, in percent. | 0, but for Satan (10) and Matador (100). |
| `item_drops.1.item_id` | 104 | i32 | First item drop. | Item ID, 0 for none. 0 to 866 in the base game. |
| `item_drops.1.chance` | 108 | i32 | Its chance in percent. | 0 to 100. |
| `item_drops.1.event_flag` | 112 | i32 | It drops only once this [event flag](../../ids/flags.md) is set. | 0 for always. |
| `item_drops.2.item_id` | 116 | i32 | Second item drop. | As above. |
| `item_drops.2.chance`, `.event_flag` | 120, 124 | i32 | | |
| `item_drops.3.item_id` | 128 | i32 | Third item drop. | As above. |
| `item_drops.3.chance`, `.event_flag` | 132, 136 | i32 | | |
| `skills` | 140 | i32 x 8 | Enemy skills. | Up to 8 skill IDs. |
| `auto_skills` | 172 | i32 x 4 | Automatic skills in a list of their own. | 0 in every record, as in `base`. |
| `unique_skill` | 188 | i32 | Innate Skill. | 0 or 531 to 712. |
| `affinities.<name>` | 192 + 4k | i32 | Same 23 fields and order as in `base`: `physical` at 192 up to `darkness` at 280. | See [Affinity codes](#affinity-codes). |
| `skill_potential.<name>` | 304 + 4k | i32 | Same 12 fields as in `base`: `physical` at 304 up to `ailment_recovery` at 348. | -8 to 9. |

The rest of what makes an enemy:

| Field | Offset | Type | What it does | In the game |
| --- | ---: | --- | --- | --- |
| `analysis_display` | 36 | u8 | 0 or 1 for most, 2 for the parts of Ishtar, 3 for the Thunder Bits. I don't know what it does. | 0 to 3. |
| `never_begs` | 37 | u8 | 1 if it never begs for its life. | 0 to 1. |
| `never_spares` | 39 | u8 | 1 if it never offers to let you go. | 0 to 1. |
| `talks_to_its_kind` | 41 | u8 | 1 if it talks to you when you have one of its kind. | 0 to 1. |
| `random_affinities` | 46 | u8 | 1 if its resistances are drawn anew for each battle, as the Mitama's are. | 0 to 1. |
| `action_count` | 48 | u8 | 2 for 15 bosses, such as the Fiends, 1 for all others. I don't know what it does. | 1 to 2. |
| `normal_attack_target` | 49 | u8 | Whom its normal attack hits: 0 one, 1 all. Only Yamata-no-Orochi has 1. | 0 to 1. |
| `normal_attack_min_hits` | 50 | u8 | How often its normal attack hits at least; 1 in every demon. | 1 in all. |
| `normal_attack_max_hits` | 51 | u8 | How often it hits at most; 1 in every demon. | 1 in all. |
| `normal_attack_element` | 52 | u8 | The element of its normal attack; 0, physical, in every demon. | 0 in all. |
| `normal_attack_accuracy` | 53 | u8 | The chance of its normal attack to hit, in percent; 98 in every demon. | 98 in all. |
| `normal_attack_ailment` | 54 | u8 | An ailment its normal attack causes. | 0 in all. |
| `normal_attack_add_hit_rate` | 55 | u8 | 5 in every demon. I don't know what it does. | 5 in all. |
| `stun_hp` | 60 | i32 | 50 to 450, 100 for most. I don't know what it does. | 50 to 450. |
| `magatsuhi_skill` | 64 | i32 | The Magatsuhi skill it uses in place of its race's; 0 none. | 0 to 945. |
| `earlier_form_demon_id` | 68 | i32 | The demon it was before: what you know of that one's resistances counts for it. For bosses that change their form. | 0 to 939. |
| `reichi` | 80 | i32 | 0 to 350. I don't know what it does. | 0 to 350. |
| `model_id` | 88 | i32 | No record sets it, so I can't say. | 0 in all. |
| `analysis_demon_id` | 92 | i32 | The demon whose page the analysis shows; 0 its own. | 0 to 576. |
| `acquaintance_demon_id` | 96 | i32 | A demon it knows, such as Jack Frost for Jack-o'-Lantern; 0 none. | 0 to 297. |
| `worship_heal_rate` | 100 | u8 | 10 in every demon. | 10 in all. |
| `blackmail_rate` | 101 | u8 | 10 in every demon. | 10 in all. |
| `instant_death_rate` | 103 | u8 | How much of the chance to be defeated at once reaches it, in percent; 0 for most bosses. | 0 to 100. |
| `map_size` | 352 | u8 | How large it is on the map: 0 for most, 1 to 4 for some. | 0 to 4. |
| `quiz_demons` | 356 | i32 x 3 | The three demons of its question "Who am I?", by number; the first is right. | 0 to 1200. |

`skill_potential.ailment_recovery` (348) and `affinities.reserved` (284) are as in `base`. Byte 45 has no name: nothing I found reads it.

What of all this a battle makes, with the bonus for battles in a row and for a cloud of Magatsuhi: [what a battle gives](../../game/rules/battle.md#what-a-battle-gives).

## Table `enemy_levels`

One record for each level: `entry` 0 to 149 are the levels 1 to 150, then come 200, 300 and so on to 900, and 999. An enemy that fights at another level than its own, as all do in a Godborn game and in Challenge Mode, keeps its share: its HP there are its own HP × `hp` of the new level ÷ `hp` of its own level. The same goes for its stats, EXP and Macca.

| Field | Offset | Type | What it does |
| --- | ---: | --- | --- |
| `recruitable.level`, `.exp`, `.macca`, `.hp`, `.stats` | 0 to 16 | i32 | For demons that can be recruited. `stats` counts for all five, which stop at 999 |
| `other.level`, `.exp`, `.macca`, `.hp`, `.stats` | 20 to 36 | i32 | The same for all others, such as bosses |

## Table `godborn`

One record, `entry` 0: the enemies of a Godborn game.

| Field | Offset | Type | What it does |
| --- | ---: | --- | --- |
| `lowest_level`, `highest_level` | 0, 4 | i32 | An enemy's level there is `lowest_level` + (`highest_level` - `lowest_level`) × its own level ÷ 100. The game has 150 and 150, so all are level 150. Keep to levels that have a record in `enemy_levels`: at any other the enemy gets the values of level 1 |
| `item_drop_rate` | 8 | i32 | Chance of every item drop there, in percent of the usual. The game has 200 |

A Godborn game where every enemy is 50 levels above its own instead:

```json
{ "smtvv.tbcr": [
    { "asset": "nkm_base", "table": "godborn", "entry": 0,
      "set": { "lowest_level": 50, "highest_level": 150 } } ] }
```

## Value codes

### Affinity codes

Used by every `affinities.*` field of both tables. The number is how much of the damage it takes, in percent, with two for more than that:

| Value | Meaning |
| ---: | --- |
| 100 | Normal |
| 125 | Weak |
| 50 | Resist |
| 0 | Null (blocks it) |
| 999 | Repel |
| 1000 | Drain |

Any other percent works too: Tehom has 300, three times the damage. 900, on the Mitama from fire to dark, is no percent: the game draws a new affinity for each battle.

For the ailments the number is the percent of [the ailment's chance](../../game/rules/battle.md#ailments): 100 is normal, 125 weak, 0 immune. The base game also uses 10, 20, 40 and 50 (40 is the common one), and 150 and 300 once each.

### Races

`race` is a number of the game's own list, 2 Herald to 49 Void: [Race IDs](../../ids/races.md). Normal fusion works with these, so give a new demon a race that other demons have too.

### Alignment

`alignment_light_dark` is 1 neutral, 2 light, 3 dark. `alignment_law_chaos` is 1 neutral, 4 law, 5 chaos. Lucifer is dark and chaos (3, 5), Michael is light and law (2, 4), Pixie is neutral and neutral (1, 1).

### Talk types

`talk_type` and `replacement_talk_type` are rows of [DevilMsgTable](../demon-setup.md#devilmsgtable). 1 to 16 and 19 are voices that demons share, such as 6 (Ijin) and 10 (Lady). 32 to 111 are mostly one named character each, and 0 has no lines. [Talk type IDs](../../ids/talk-types.md) has them all, with the free ones; let [`$id`](../../concepts/new-entries.md) pick one of those.

A new talk type only has fusion and level-up lines. Give the demon a `replacement_talk_type` with a shared tone, or the Demon Haunt shows "No message to display". [Adding a new demon](../../cases/new-demon.md#lines-of-her-own-if-you-have-them) shows how.
