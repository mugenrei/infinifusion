# SkillData

Every number of a skill that isn't text: MP cost, power, hit count, target, ailments, healing. This is where you rebalance a skill. I use it in my Skill EX Buffs mod. The name and the description are separate game text, see the end of this page.

SkillData is one of the game's binary tables (TBCR), so you patch it with `"asset_type": "tbcr"`. See [Binary tables (TBCR)](concepts/tbcr-records.md) for how those patches work in general.

Asset: `/Game/Blueprints/Gamedata/BinTable/Battle/Skill/SkillData.SkillData`  
Alias: `skill_data`

| `table` | Holds | Record size |
| --- | --- | --- |
| `skills` | skill IDs 1 to 400 | 196 bytes |
| `skills_801` | skill IDs 801 to 950 | 196 bytes |

Both tables have the same layout, so the fields below work in either. The asset has other tables (IDs 401 to 800 and some small ones). They have no field names yet, so you can only change them by byte offset. See [Binary tables (TBCR)](concepts/tbcr-records.md#tables-without-names).

## Picking a record

`entry.index` counts from 0 inside the table you named:

- `skills`: index = skill ID - 1. Agi (ID 1) is index 0, Zio (ID 31) is index 30, Dreadful Gleam (ID 312) is index 311.
- `skills_801`: index = skill ID - 801. Queen's Decree (ID 880) is index 79.

I checked this against every record of the original asset: the `id` field of each record matches the rule. IDs are listed on [Skill IDs](ids/skills.md).

Some IDs are unused in the base game (2, 4, 6, 15...). Their records exist, but the game has no skill there. Their name labels say `NotUsed_SKILL_NAME_SKILL_ID_002`.

## Fields

You can't add a new skill record with names alone, because a skill record has bytes that don't have a name yet, and a new record has to write every byte. Change existing records.

| Field | Type | What it does | Values |
| --- | --- | --- | --- |
| `action` | text, up to 31 characters | Name of the battle action Blueprint that plays the skill | `sk_100` for Agi. Skills can share one action: Dia (ID 97) and its copy ID 103 both use `sk_900` |
| `id` | i32 | The skill's own ID | The same as the ID the table position gives. Leave it alone |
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

`icon` only changes the icon. The element the skill really uses is a separate number in the record that has no name yet (see below). Change both if you want a new element.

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

### Bytes without a name

The element of a skill (the game's code calls it the affinity type) is a byte at offset 44 (u8), and up to three more follow at 45 to 47. 32 means "none". The number is the same as the icon table above for the damage elements, and for ailments it is the game's `Attribute` message number minus 1 (sleep is 12, mirage is 20). If you need to change the element you can write it by offset:

```json
{ "id": "zio-becomes-ice", "table": "skills", "record_size": 196, "entry": { "index": 30 },
  "writes": [
    { "property": "icon", "value": 2 },
    { "offset": 44, "type": "u8", "value": 2 }
  ] }
```

I haven't tried this in the game. The skill's description uses `<skill_elm 0>`, so it follows the element number automatically.

## Examples

Make Zio cheaper and a bit stronger. In the base game Zio costs 10 MP and has 130 power:

```json
{
  "schema_version": 1,
  "asset_type": "tbcr",
  "asset": "skill_data",
  "edits": [
    {
      "id": "zio-cheaper",
      "table": "skills",
      "entry": { "index": 30 },
      "writes": [
        { "property": "mp_cost", "value": 6 },
        { "property": "power", "value": 150 }
      ]
    }
  ]
}
```

Rebalance a skill in the 801 table. Queen's Decree (880) is 12 random hits at power 25. This is what my Skill EX Buffs mod does to it:

```json
{
  "schema_version": 1,
  "asset_type": "tbcr",
  "asset": "skill_data",
  "edits": [
    {
      "id": "skill-880-queens-decree",
      "table": "skills_801",
      "entry": { "index": 79 },
      "writes": [
        { "property": "critical_rate", "value": 50 },
        { "property": "power", "value": 45 }
      ]
    }
  ]
}
```

Add an ailment to an attack. Zio gets a 30 percent chance of sleep:

```json
{
  "schema_version": 1,
  "asset_type": "tbcr",
  "asset": "skill_data",
  "edits": [
    {
      "id": "zio-puts-to-sleep",
      "table": "skills",
      "entry": { "index": 30 },
      "writes": [
        { "property": "ailments.sleep", "value": 1 },
        { "property": "ailment_chance", "value": 30 }
      ]
    }
  ]
}
```

Healing works the same way. My buff mod sets Light of Order (ID 326) to `recovery_value` 130 and `recovery_rate` 22, up from 50 and 8.

## Text that goes with a skill

The name and the description are game text, not part of SkillData:

- Name: `/Game/Blueprints/Gamedata/BinTable/Battle/Skill/SkillName.SkillName`, label `SKILL_NAME_SKILL_ID_031`
- Description: `/Game/Blueprints/Gamedata/BinTable/Battle/Skill/SkillHelpMess.SkillHelpMess`, label `SKILL_ID_031_HELP`

The description has `<skill_tgt>`, `<skill_elm 0>`, `<skill_minhit>`, `<skill_maxhit>` and `<skill_bst 0>` tags. The game fills them from the fields above, so a changed target, element, hit count or ailment shows up in the text by itself. Words like "heavy" or "high critical rate" are plain text, so rewrite them when you change `power` or `critical_rate`. See [Rebalancing skills](cases/skill-tweaks.md) and [Game text](concepts/script-messages.md).

See also: [Binary tables (TBCR)](concepts/tbcr-records.md), [Skill IDs](ids/skills.md), [Demon IDs](ids/demons.md).
