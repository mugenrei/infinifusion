# SkillData

A skill's numbers: MP cost, power, hits, target, ailments, healing. This is where you rebalance a skill, and my Skill EX Buffs mod is
made with it. It is a [binary table](../../concepts/tbcr-records.md), so the service is `smtvv.tbcr`.

`"asset": "skill_data"` (the full path is `/Game/Blueprints/Gamedata/BinTable/Battle/Skill/SkillData`)

| `table` | Skill IDs | `entry` is |
| --- | --- | --- |
| `skills` | 1 to 400 | The skill ID minus 1. Zio (31) is 30 |
| `skills_801` | 801 to 950 | The skill ID minus 801. Queen's Decree (880) is 79 |

[Skill IDs](../../ids/skills.md) has the `entry` of every skill, so you don't have to count.

Zio for 6 MP instead of 10, a bit stronger, and with a 30 percent chance of Sleep:

```json
{ "smtvv.tbcr": [
    { "asset": "skill_data", "table": "skills", "entry": 30,
      "set": { "mp_cost": 6, "power": 150, "ailments.sleep": 1, "ailment_chance": 30 } } ] }
```

Queen's Decree, 12 hits at power 25, as my Skill EX Buffs mod changes it:

```json
{ "smtvv.tbcr": [
    { "asset": "skill_data", "table": "skills_801", "entry": 79,
      "set": { "critical_rate": 50, "power": 45 } } ] }
```

The passive skills, 401 to 800, are in another table of this asset. It has no field names yet, so you can only change it
[by bytes](../../concepts/tbcr-records.md#tables-without-names).

## Fields

"In the game" means what the game's own skills have. It is not a limit.

| Field | Type | What it does | In the game |
| --- | --- | --- | --- |
| `action` | text, up to 31 characters | Name of the battle action Blueprint that plays the skill | `sk_100` for Agi. Skills can share one action: Dia (ID 97) and its copy ID 103 both use `sk_900` |
| `id` | i32 | The skill's own ID | Leave it alone |
| `mp_cost` | u8 | MP cost | 0 to 255. Base data goes from 0 to 250. Zio, Agi and Bufu cost 10 |
| `skill_type` | u8 | What kind of skill this is, and what its damage depends on | See [skill type](#skill-type) |
| `icon` | u8 | The icon in the skill menu | See [icon](#icon). For attack skills it is also the element the game shows |
| `target` | u8 | Who the skill can hit | See [target](#target) |
| `min_hits` | u8 | Fewest hits | 1 to 15 in base data |
| `max_hits` | u8 | Most hits. The game picks a number from `min_hits` to `max_hits` | Same as `min_hits` for a fixed number. Keep `min_hits` <= `max_hits` |
| `critical_rate` | u8 | Chance to land a critical | 0 for none, 20 or 30 for "high critical rate", 200 for "always critical when it hits" |
| `power` | i32 | Base power of the attack | 0 for skills that don't deal damage, up to 9999. Agi 130, Agilao 160, Agidyne 215, Agibarion 265 |
| `accuracy` | u8 | Hit rate | 98 is the normal value. 108, 118 or 178 hit more, 50 hits less. 255 never misses (healing, buffs) |
| `ailments.death` | u8 | 1 if the skill can inflict instant death | 0 or 1 |
| `ailments.poison` | u8 | Poison | 0 or 1 |
| `ailments.stun` | u8 | Stun | 0 or 1. No base skill sets it |
| `ailments.confusion` | u8 | Confusion | 0 or 1 |
| `ailments.charm` | u8 | Charm | 0 or 1 |
| `ailments.sleep` | u8 | Sleep | 0 or 1 |
| `ailments.mute` | u8 | Mute (the game's "Seal") | 0 or 1 |
| `ailments.stray` | u8 | Stray | 0 or 1. No base skill sets it |
| `ailments.stone` | u8 | Stone | 0 or 1. No base skill sets it |
| `ailments.mirage` | u8 | Mirage | 0 or 1 |
| `ailments.burn` | u8 | Burn | 0 or 1. No base skill sets it |
| `ailments.freeze` | u8 | Freeze | 0 or 1. No base skill sets it |
| `ailments.shock` | u8 | Shock | 0 or 1. No base skill sets it |
| `ailments.laceration` | u8 | Laceration | 0 or 1. No base skill sets it |
| `ailments.mud` | u8 | Mud | 0 or 1 |
| `ailments.darkness` | u8 | Darkness (the game's "Shroud") | 0 or 1 |
| `ailment_chance` | u8 | Chance of the ailments you set above | 0 for none. Base data goes from 25 to 100, plus 150, 200 and 255 on a few skills. What the values above 100 do exactly: not confirmed |
| `recovery_value` | i32 | Fixed amount of recovery | 0 for none. 4000 is used for "full recovery" (Diarahan, Samarecarm) |
| `recovery_rate` | u8 | Recovery as a percentage | Recarm has 50 and its description says "revive with half HP". How it adds to `recovery_value` on the heals that use both (Dia has 35 and 15): not confirmed |
| `hp_drain_rate` | u8 | Share of the damage that comes back as HP | 100 on Life Drain, 30 on Eat Whole, 250 on Abyssal Beckoning. The exact formula: not confirmed |
| `mp_drain_rate` | u8 | Share that comes back as MP | 100 on Spirit Drain. Same caveat |

Ailment fields are flags, and every ailment you set on a skill shares the one `ailment_chance`. In the base data every skill with an ailment flag has a chance above 0.

### Skill type

| Value | Kind | Seen on |
| --- | --- | --- |
| 0 | Physical attack (Strength) | Lunge, Heat Wave, Freikugel |
| 1 | Magic attack (Magic) | Agi, Bufu, Zio, Maragi |
| 2 | Ailment skill with no damage | Dormina, Poisma, Pulinpa |
| 3 | Recovery | Dia, Diarama, Media |
| 4 | Support (buffs, debuffs, removal) | Tarukaja, Rakukaja, Dekaja |
| 7 | Summon a downed ally (Nahobino) | Revival Chant |
| 8 | Special command | Do nothing, Escape, Trafuri, Estoma |
| 9 | Call (summon a demon) | Call Angel, Call Allies |
| 13 | Level-based attack | Big Bang, Soul Drain |
| 14 | Attack that grows with the user's remaining HP | Beatdown, Power Punch |

5, 6, 10, 11, 12 and 15 are not used by any skill that exists. The meaning of a value is read from the skills that use it and from their descriptions ("Strength-based", "level-based"). The type names in the game's own code are `PHYSICAL_ATK`, `MAGIC_ATK`, `NODAMAGE_ATK`, `RECOVERY`, `AID`, `SUMMON`, `SPECIAL_ATK`, `CALL`, `EXTRA_ATK` and `PHYSICAL_RATE_ATK` for 0, 1, 2, 3, 4, 7, 8, 9, 13 and 14. For 8 and 13 I only trust what the skills do, not the name.

### Icon

For attack skills the icon is also the element number used by the element names of the game's `Attribute` text:

| Value | Icon | Example |
| --- | --- | --- |
| 0 | Physical | Lunge |
| 1 | Fire | Agi |
| 2 | Ice | Bufu |
| 3 | Electric | Zio |
| 4 | Force | Zan |
| 5 | Light | Hama |
| 6 | Dark | Mudo |
| 7 | Almighty | Megido |
| 8 | Ailment | Dormina |
| 9 | Support | Tarukaja |
| 10 | Recovery | Dia |
| 11 | Special | Escape, Call Angel |
| 12 | "Two" icon | not used by any skill |

`icon` only changes the picture. For another element, see [Changing the element](#changing-the-element).

### Target

| Value | Who | Seen on |
| --- | --- | --- |
| 0 | One enemy | Agi, Zio |
| 1 | All enemies | Mazio, Maragi |
| 2 | One ally | Dia, Tarukaja |
| 3 | All allies | Media, Matarukaja |
| 4 | Self | Charge, Concentrate, Escape |
| 5 | Everyone, both sides | not used by any skill |
| 6 | Random enemies (hits spread over the enemies) | Ragnarok, Fire Breath, Queen's Decree |
| 7 | One downed ally | Recarm, Samarecarm, Revival Chant |
| 8 | All allies including the downed and the stock | Eternal Prayer |
| 9, 10 | "Stan" targets (one, all), used by no skill | not confirmed |

0 to 6 are the labels of the game's `SkillTarget` text (message number minus 1). 7 to 10 have no text label. I read 7 and 8 from the skills and descriptions that use them.

### Changing the element

`icon` is only the picture. The element the skill really uses is a byte at offset 44 that has no name yet. The numbers are the same as in
the icon table above. To make Zio an Ice skill, write both:

```json
{ "smtvv.tbcr": [
    { "asset": "skill_data", "table": "skills", "entry": 30,
      "record_size": 196,
      "set": { "icon": 2 },
      "raw": [ { "offset": 44, "type": "u8", "value": 2 } ] } ] }
```

I haven't tried this in the game. The skill's description says `<skill_elm 0>`, so it should follow by itself.

A skill can have up to three more elements in the bytes at 45 to 47, and 32 there means "none".

## Text that goes with a skill

The name and the description are [game text](../../concepts/script-messages.md), not part of SkillData:

| Text | Asset | Label |
| --- | --- | --- |
| Name | `/Game/Blueprints/Gamedata/BinTable/Battle/Skill/SkillName` | `SKILL_NAME_SKILL_ID_031` |
| Description | `/Game/Blueprints/Gamedata/BinTable/Battle/Skill/SkillHelpMess` | `SKILL_ID_031_HELP` |

The description has `<skill_tgt>`, `<skill_elm 0>`, `<skill_minhit>`, `<skill_maxhit>` and `<skill_bst 0>` tags. The game fills them from the fields above, so a changed target, element, hit count or ailment shows up in the text by itself. Words like "heavy" or "high critical rate" are plain text, so rewrite them when you change `power` or `critical_rate`. [Rebalancing skills](../../cases/skill-tweaks.md) does it step by step.
