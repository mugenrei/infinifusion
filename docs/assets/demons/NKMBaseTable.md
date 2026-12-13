# NKMBaseTable

This is where a demon's numbers live: level, race, HP, stats, skills, resistances, how it talks. If you change how a demon fights, this is the file. If you add a new demon, it needs a record here too.

Asset: `/Game/Blueprints/Gamedata/BinTable/Devil/NKMBaseTable.NKMBaseTable`  
Alias: `nkm_base`  
Type: binary table (TBCR), `"asset_type": "tbcr"`. See [Binary tables](concepts/tbcr-records.md).

It holds two tables I care about:

| `table` | Record size | What it is |
| --- | --- | --- |
| `base` | 464 bytes | The demon as your ally and in the compendium. |
| `enemy` | 368 bytes | The same demon as an enemy in battle: its own HP, stats, EXP, Macca and drops. |

Both have 1201 records, one per demon ID (0 to 1200). The record number is the demon ID: `entry.index` 59 is Pixie, `entry.index` 1003 is the reserve slot Zanni uses. The `id` field inside each record always equals its record number in the base game.

## How to use it

Pick a record with `entry.index` and write only the fields you want to change. Everything you leave out keeps its value.

- **Changing a demon** is an edit with `entry`. That's what you want 99% of the time.
- **Adding a new demon** is also an edit with `entry`. Every ID from 0 to 1200 already has a record, and the other per-demon tables stop at 1200 too. A new demon takes one of the unused reserve slots (1003 to 1100 are free). A reserve slot starts as a level 1 Jack Frost clone (`name_id` 58, race 10, HP 34), so write everything that makes your demon different. See [Add a new demon](cases/new-demon.md) for the whole thing.
- **Appending**: an edit without `entry` appends a record after the last one (ID 1201). That record must cover every byte, including the ones without a field name (see the gaps at the end), so it needs raw writes next to the named ones. It's not the way to make a demon.
- **`$id`** gives you a free demon ID without picking one: `"entry": { "index": { "$id": "demon" } }`. `base` and `enemy` can use the same label. See [New entries](concepts/new-entries.md).

Values must fit the field. A `u8` field takes 0 to 255, an `i32` field takes any 32-bit number. Two writes in one edit can't touch the same bytes.

Field names with dots are plain names: `stats.magic`, `affinities.fire`, `learned_skills.3.skill`. Fields with a count take a list, and slots you leave off the end become 0.

## Table `base`

Offsets are bytes inside the record, for raw writes. Named fields are better.

### Identity

| Field | Offset | Type | What it does | Values |
| --- | ---: | --- | --- | --- |
| `id` | 0 | i32 | Demon ID. | Equals the record number. Only write it if you append. |
| `name_id` | 4 | i32 | Which `CharacterName` entry is the demon's name. | Entry number. Reserve slots have the label `NotUsed_CHR_NAME_<id>` and you give it text, see [Add a new demon](cases/new-demon.md). The placeholder uses 58 (Jack Frost). |
| `race` | 8 | u8 | Race (fusion group). | 2 to 49 in the base game, see [Races](#races). |
| `alignment_light_dark` | 15 | u8 | Light/dark alignment. | 1 neutral, 2 light, 3 dark. |
| `alignment_law_chaos` | 16 | u8 | Law/chaos alignment. | 1 neutral, 4 law, 5 chaos. |
| `level` | 20 | i32 | Base level. | 1 to 99 in the base game. |
| `is_recruitable` | 24 | u8 | Whether the demon can join you. | 0 or 1. 277 base records are 1. |
| `description_demon_id` | 44 | i32 | Demon whose compendium description is shown. | 0 means its own. A few variants point at another ID (Saki Mitama 159 uses 163). |
| `location_label.old_route_1` | 448 | i32 | Where-found label, first entry, original route. | A label number. 120 in most records, which means no location. The table it indexes is not confirmed. |
| `location_label.old_route_2` | 452 | i32 | Same, second entry. | 0 if unused. |
| `location_label.new_route_1` | 456 | i32 | Same as `old_route_1` for the new route. | Almost always equals `old_route_1`. |
| `location_label.new_route_2` | 460 | i32 | Same as `old_route_2` for the new route. | Almost always equals `old_route_2`. |

### Stats

| Field | Offset | Type | What it does | Values |
| --- | ---: | --- | --- | --- |
| `hp` | 48 | i32 | Base HP. | 1 to 199031 (the high end is bosses). |
| `mp` | 52 | i32 | Base MP. | 40 to 10378. 9999 is common. |
| `hp_growth` | 56 | i32 | HP growth when the demon levels up. | 0 to 28. The exact formula is not confirmed. |
| `mp_growth` | 60 | i32 | MP growth. | 0 to 27. Same note. |
| `stats.strength` | 64 | i32 | Strength. | 2 to 400. |
| `stats.vitality` | 68 | i32 | Vitality. | 3 to 198. |
| `stats.magic` | 72 | i32 | Magic. | 2 to 140. |
| `stats.agility` | 76 | i32 | Agility. | 2 to 132. |
| `stats.luck` | 80 | i32 | Luck. | 2 to 132. |
| `stats.strength_growth` | 84 | i32 | Strength growth. | 0 to 33. Formula not confirmed. |
| `stats.vitality_growth` | 88 | i32 | Vitality growth. | 0 to 33. |
| `stats.magic_growth` | 92 | i32 | Magic growth. | 0 to 38. |
| `stats.agility_growth` | 96 | i32 | Agility growth. | 0 to 36. |
| `stats.luck_growth` | 100 | i32 | Luck growth. | 0 to 29. |

### Skills

Skill IDs are the numbers in [Skills](ids/skills.md): 1 to 400, 401 to 800 (passives), 801 to 950. 0 is an empty slot.

| Field | Offset | Type | What it does | Values |
| --- | ---: | --- | --- | --- |
| `skills` | 132 | i32 x 8 | Skills the demon has from the start. | Up to 8 skill IDs. Base demons use 0 to 8 slots. |
| `auto_skills` | 164 | i32 x 4 | Innate automatic skills. | 0 in every base record. What the game does with them is not confirmed. |
| `learned_skills.1.level` to `.8.level` | 180, 188 ... 236 | i32 | Level at which the learned skill in the same slot is gained. | 0 for an empty slot. Base demons use up to 3 slots, in rising level order, each at or above the demon's level. |
| `learned_skills.1.skill` to `.8.skill` | 184, 192 ... 240 | i32 | The skill gained at that level. | Skill ID. |
| `learned_auto_skills.1.level` to `.4.level` | 244, 252, 260, 268 | i32 | Same idea for automatic skills. | 0 in every base record. Not confirmed. |
| `learned_auto_skills.1.skill` to `.4.skill` | 248, 256, 264, 272 | i32 | | 0 in every base record. Not confirmed. |
| `unique_skill` | 276 | i32 | The demon's unique skill (its own passive). | 0 for none, otherwise 531 to 712 in the base game (the 401 to 800 block). |

Use `skills` to give the whole list at once (`"value": [97, 107, 31]`), or write the learned skills one by one (`learned_skills.3.level`, `learned_skills.3.skill`).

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

The base game only varies physical, the seven elements, poison, confusion, charm, sleep, mute and mirage. The ailments that are 100 everywhere can still be written. Whether the game reads them in battle is not confirmed.

### Skill potential

Skill potential is how good the demon is with each kind of skill. Positive is better, negative is worse. The game shows it as "Fire Potential" and so on. I haven't measured the exact formula.

| Field | Offset | Type | Values |
| --- | ---: | --- | --- |
| `skill_potential.physical` | 392 | i32 | -8 to 9 in the base game. |
| `skill_potential.fire` | 396 | i32 | |
| `skill_potential.ice` | 400 | i32 | |
| `skill_potential.electric` | 404 | i32 | |
| `skill_potential.force` | 408 | i32 | |
| `skill_potential.light` | 412 | i32 | |
| `skill_potential.dark` | 416 | i32 | |
| `skill_potential.almighty` | 420 | i32 | |
| `skill_potential.ailment` | 424 | i32 | |
| `skill_potential.support` | 428 | i32 | |
| `skill_potential.recovery` | 432 | i32 | |

The game reads a twelfth slot at offset 436 (ailment recovery potential). In all 1201 base records it equals `recovery`. It has no name here. If you want it to follow, write it raw: `{ "offset": 436, "type": "i32", "value": 3 }` (and give the edit `"record_size": 464`).

### Talking and gifts

| Field | Offset | Type | What it does | Values |
| --- | ---: | --- | --- | --- |
| `talk_type` | 108 | u8 | Which set of lines the demon uses after fusion, on level-up and so on. A row number in `DevilMsgTable`. | 0 is none. See [Talk types](#talk-types). |
| `replacement_talk_type` | 109 | u8 | Fallback tone when `talk_type` has no Demon Haunt lines. | 0 for most demons. Needed when `talk_type` is a new type of your own. |
| `gift_event` | 104 | u8 | Gift setting. | 0, 5, 10 or 11 in the base game. Meaning not confirmed. |
| `gift_type` | 105 | u8 | Gift setting. | 1 to 11 in the base game. Meaning not confirmed. |

### Bytes without a field name

These are not named, but raw writes reach them and an append has to cover them: 9 to 14 (attack-style flags), 17 to 19 (guest and join level), 25 to 43 (normal attack), 106 to 107, 110 to 131 (voice, flags and slot counts), 372 to 391 (reserved affinity slots, 100 everywhere), 436 to 447 (the twelfth potential, delete flags).

## Table `enemy`

Record N is demon N as an enemy: `id` equals the record number in every base record, and the level equals the `base` level in 1144 of 1201. The enemy record has no name of its own, it uses the demon's. HP is its own number (no base record has the same HP as its enemy), MP equals the `base` MP in 1011 records, and bosses (Lucifer, Michael, Demeter...) have different stats here. If you make a demon that fights you, write this table too. Morrigan's mod does.

| Field | Offset | Type | What it does | Values |
| --- | ---: | --- | --- | --- |
| `id` | 0 | i32 | Demon ID. | Equals the record number. |
| `level` | 4 | i32 | Enemy level. | 1 to 99. |
| `hp` | 8 | i32 | Enemy HP. | 15 to 200000. |
| `mp` | 12 | i32 | Enemy MP. | 40 to 9999. |
| `stats.strength` | 16 | i32 | Strength. | 2 to 400. |
| `stats.vitality` | 20 | i32 | Vitality. | 3 to 198. |
| `stats.magic` | 24 | i32 | Magic. | 2 to 140. |
| `stats.agility` | 28 | i32 | Agility. | 2 to 132. |
| `stats.luck` | 32 | i32 | Luck. | 2 to 132. |
| `exp` | 72 | i32 | EXP given when it dies. | 0 to 296080. |
| `macca` | 76 | i32 | Macca given. | 0 to 61800. |
| `item_drops.1.item_id` | 104 | i32 | First item drop. | Item ID, 0 for none. 0 to 866 in the base game. |
| `item_drops.1.chance` | 108 | i32 | Its chance in percent. | 0 to 100. |
| `item_drops.2.item_id` | 116 | i32 | Second item drop. | As above. |
| `item_drops.2.chance` | 120 | i32 | | |
| `item_drops.3.item_id` | 128 | i32 | Third item drop. | As above. |
| `item_drops.3.chance` | 132 | i32 | | |
| `skills` | 140 | i32 x 8 | Enemy skills. | Up to 8 skill IDs. |
| `auto_skills` | 172 | i32 x 4 | Automatic skills. | 0 in every base record. Not confirmed. |
| `unique_skill` | 188 | i32 | Unique skill. | 0 or 531 to 712. |
| `affinities.<name>` | 192 + 4k | i32 | Same 23 fields and order as in `base`: `physical` at 192 up to `darkness` at 280. | See [Affinity codes](#affinity-codes). |
| `skill_potential.<name>` | 304 + 4k | i32 | Same 11 fields as in `base`: `physical` at 304 up to `recovery` at 344. | -8 to 9. |

Bytes without a name: 36 to 71, 80 to 103 (except the drop items and chances), the third number of each item drop (112 to 115, 124 to 127, 136 to 139), 284 to 303 and 348 to 367. 348 is the twelfth potential, like 436 in `base`. Enemy affinities are equal to the `base` ones in 1199 of 1201 records, but they're separate fields, so you write both.

## Value codes

### Affinity codes

Used by every `affinities.*` field of both tables. For the elements and physical:

| Value | Meaning |
| ---: | --- |
| 100 | Normal |
| 125 | Weak |
| 50 | Resist |
| 0 | Null (blocks it) |
| 999 | Repel |
| 1000 | Drain |

I read these from the data: fire elementals have fire 50 and ice 125 (and the other way round), Efreet, Surt and Thor drain their own element with 1000, Jack-o'-Lantern nulls fire with 0. 999 is on bosses like Lucifer and on Mother Harlot. I'm sure of 100, 125, 50 and 0. That 999 is repel and 1000 is drain is read from which demons carry them, not from game code.

Two more numbers show up in the base game: 900 (fire to dark on the Mitama) and 300 (Tehom, and the test copies 940 to 946). They are not normal codes. They look like much stronger weaknesses, but that's not confirmed.

For the ailments, 100 is normal, 125 weak and 0 immune. The base game also uses 10, 20, 40 and 50, which are lower and lower chances to be hit (40 is the common one), and 150 and 300 once each. What exactly they multiply is not confirmed.

### Races

`race` is the game's own race list. Names are the English ones. IDs 0, 1 and 9 are unused. The full list with the demons of each race is in [Races](ids/races.md).

2 Herald, 3 Megami, 4 Avian, 5 Divine, 6 Yoma, 7 Vile, 8 Raptor, 10 Deity, 11 Wargod, 12 Avatar, 13 Holy, 14 Genma, 15 Element, 16 Mitama, 17 Fairy, 18 Beast, 19 Jirae, 20 Fiend, 21 Jaki, 22 Wilder, 23 Fury, 24 Lady, 25 Dragon, 26 Kishin, 27 Kunitsu, 28 Femme, 29 Brute, 30 Fallen, 31 Night, 32 Snake, 33 Tyrant, 34 Drake, 35 Haunt, 36 Foul, 37 Chaos, 38 Devil, 39 Meta, 40 Nahobino, 41 Proto-fiend, 42 Matter, 43 Panagia, 44 Enigma, 45 UMA, 46 Qadištu, 47 Human, 48 Primal, 49 Void.

Fusion works on these. A new demon that should fuse with others needs a race the fusion tables know. Zanni is 20 (Fiend), Morrigan 31 (Night).

### Alignment

`alignment_light_dark` is 1 neutral, 2 light, 3 dark. `alignment_law_chaos` is 1 neutral, 4 law, 5 chaos. Lucifer is dark and chaos (3, 5), Michael is light and law (2, 4), Pixie is neutral and neutral (1, 1).

### Talk types

`talk_type` and `replacement_talk_type` are row numbers of `DevilMsgTable`:

- 0: no lines.
- Shared tones, used by many demons: 1 Boy, 2 Young, 3 Hero, 5 Gentle, 6 Ijin, 7 OldMan, 8 Girl, 9 Gal, 10 Lady, 11 Witch, 12 Beast, 13 Heeho, 14 Kaijin. 6 and 10 are sure. The rest follow the order of the game's tone assets and match the demons that use them (Jack Frost 13 says "Heeho", Pixie 8, Succubus 9).
- 15 Loup-garou, 16 Kayano and 19 Mermaid are tones used by one demon each.
- 22 is the tutorial tone.
- 32 to 111: mostly one named character each (Lucifer 90, Satan 89, Michael 75).
- Free for your own: 4, 17, 18, 20, 21, 23 to 31, 96. Use `$id` instead of picking.

A new talk type only has fusion and level-up lines. Give the demon a `replacement_talk_type` with a shared tone, or the Demon Haunt shows "No message to display". Zanni does exactly that, see [Add a new demon](cases/new-demon.md).

## Examples

Make Pixie (demon 59) tougher, teach her Zio and Agilao, and change her resistances. She starts at level 2, race Fairy, HP 32, with Dia and Patra:

```json
{
  "schema_version": 1,
  "asset_type": "tbcr",
  "asset": "nkm_base",
  "edits": [
    {
      "id": "pixie-base",
      "table": "base",
      "entry": { "index": 59 },
      "writes": [
        { "property": "hp", "value": 60 },
        { "property": "mp", "value": 100 },
        { "property": "stats.magic", "value": 12 },
        { "property": "skills", "value": [97, 107, 31] },
        { "property": "learned_skills.3.level", "value": 8 },
        { "property": "learned_skills.3.skill", "value": 3 },
        { "property": "affinities.fire", "value": 50 },
        { "property": "affinities.electric", "value": 0 },
        { "property": "affinities.dark", "value": 100 },
        { "property": "skill_potential.electric", "value": 3 }
      ]
    }
  ]
}
```

97 is Dia, 107 is Patra, 31 is Zio, 3 is Agilao. Her fire becomes Resist, electric Null, and the dark weakness is gone. Everything else stays.

The same demon as an enemy. Edits for different tables can sit in one file:

```json
{
  "schema_version": 1,
  "asset_type": "tbcr",
  "asset": "nkm_base",
  "edits": [
    {
      "id": "pixie-enemy",
      "table": "enemy",
      "entry": { "index": 59 },
      "writes": [
        { "property": "hp", "value": 90 },
        { "property": "exp", "value": 100 },
        { "property": "macca", "value": 40 },
        { "property": "item_drops.2.item_id", "value": 9 },
        { "property": "item_drops.2.chance", "value": 100 },
        { "property": "skills", "value": [103, 31] },
        { "property": "affinities.fire", "value": 50 },
        { "property": "affinities.electric", "value": 0 },
        { "property": "affinities.dark", "value": 100 }
      ]
    }
  ]
}
```

Item 9 is the Amrita Soda. Her first drop (Life Stone at 8%) is untouched.

A new demon in a free slot, with the number picked for you:

```json
{
  "schema_version": 1,
  "asset_type": "tbcr",
  "asset": "nkm_base",
  "edits": [
    {
      "id": "mine-base",
      "table": "base",
      "entry": { "index": { "$id": "demon", "prefer": 1003 } },
      "writes": [
        { "property": "name_id", "value": 1003 },
        { "property": "race", "value": 20 },
        { "property": "level", "value": 10 },
        { "property": "is_recruitable", "value": 1 },
        { "property": "hp", "value": 445 },
        { "property": "mp", "value": 260 }
      ]
    },
    {
      "id": "mine-enemy",
      "table": "enemy",
      "entry": { "index": { "$id": "demon" } },
      "writes": [
        { "property": "level", "value": 10 },
        { "property": "hp", "value": 445 }
      ]
    }
  ]
}
```

That is only the start of a demon. `name_id` points at the `CharacterName` label you give text to, here `NotUsed_CHR_NAME_1003`. It doesn't have to be the same number as the demon ID, so it stays right whatever number `$id` gives you. The full file with stats, skills, resistances and talk type is Zanni's `nkm-base.json`, explained step by step in [Add a new demon](cases/new-demon.md). Her model, name, portrait and cameras are in other tables listed there.

See also: [Binary tables](concepts/tbcr-records.md), [New entries](concepts/new-entries.md), [DevilAssetTable](assets/demons/DevilAssetTable.md), [Demon IDs](ids/demons.md).
