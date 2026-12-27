# SkillData

A skill's numbers: MP cost, power, hits, target, ailments, healing. This is where you rebalance a skill, and my Skill EX Buffs mod is
made with it. It is a [binary table](../../concepts/tbcr-records.md), so the service is `smtvv.tbcr`.

`"asset": "skill_data"` (the full path is `/Game/Blueprints/Gamedata/BinTable/Battle/Skill/SkillData`)

| `table` | Skill IDs | `entry` is |
| --- | --- | --- |
| `skills` | 1 to 400 | The skill ID minus 1. Zio (31) is 30 |
| `skills_801` | 801 to 950 | The skill ID minus 801. Queen's Decree (880) is 79 |
| `passives` | 401 to 800 | The skill ID minus 401. Life Spring (437) is 36: [its fields](#table-passives) |
| `extra_effects` | | One special effect that skills have, such as Charge: [its strength](#table-extra_effects) |
| `potential_bonuses` | | What a skill potential is worth: [the numbers](#table-potential_bonuses) |

[Skill IDs](../../ids/skills.md) has the `entry` of every skill, so you don't have to count.

This page is about changing a skill the game has. For one more skill, [active](#a-skill-of-your-own) or [passive](#a-passive-skill-of-your-own), there is `smtvv.skill_data`, with the same fields.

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

## A skill of your own

`smtvv.skill_data` gives you a new skill. It starts as a copy of one the game has, and you say what is different. Here is a Fire skill made from
Zanbarion (52) that calls a second new skill when it hits, and Pixie learns it as her first one:

```json
{ "smtvv.skill_data": [
    { "name": "my_mod_blaze", "from": 52,
      "title": { "en": "Test Blaze", "ja": "テスト" }, "help": "My own <skill_elm 0> skill.",
      "set": { "mp_cost": 3, "power": 300, "elements": [1], "icon": 1, "potentials": [1], "action": "sk_103",
               "follow_up_skill": { "$id": "my_mod_spark" } } },
    { "name": "my_mod_spark", "from": 37, "title": "Spark", "set": { "mp_cost": 0, "extra_effects": [19] } } ],
  "smtvv.tbcr": [
    { "asset": "nkm_base", "table": "base", "entry": 59,
      "set": { "learned_skills.1.skill": { "$id": "my_mod_blaze" } } } ] }
```

```lua
smtvv.skill_data { name = "my_mod_spark", from = 37, title = "Spark", set = { mp_cost = 0, extra_effects = { 19 } } }
smtvv.skill_data {
    name = "my_mod_blaze", from = 52,
    title = { en = "Test Blaze", ja = "テスト" }, help = "My own <skill_elm 0> skill.",
    set = { mp_cost = 3, power = 300, elements = { 1 }, icon = 1, potentials = { 1 }, action = "sk_103",
            follow_up_skill = { ["$id"] = "my_mod_spark" } },
}
smtvv.tbcr { asset = "nkm_base", table = "base", entry = 59,
             set = { ["learned_skills.1.skill"] = { ["$id"] = "my_mod_blaze" } } }
```

```cpp
mod.define("smtvv.skill_data", sdk::object({{"name", "my_mod_spark"}, {"from", 37}, {"title", "Spark"},
    {"set", sdk::object({{"mp_cost", 0}, {"extra_effects", sdk::list({19})}})}}));
mod.define("smtvv.skill_data",
    sdk::object({{"name", "my_mod_blaze"}, {"from", 52},
                 {"title", sdk::object({{"en", "Test Blaze"}, {"ja", "テスト"}})},
                 {"help", "My own <skill_elm 0> skill."},
                 {"set", sdk::object({{"mp_cost", 3}, {"power", 300}, {"elements", sdk::list({1})}, {"icon", 1},
                                      {"potentials", sdk::list({1})}, {"action", "sk_103"},
                                      {"follow_up_skill", sdk::object({{"$id", "my_mod_spark"}})}})}}));
```

| Field | Required | Meaning |
| --- | --- | --- |
| `name` | yes | Your name for it. Demons and scripts use it. Begin it with a short name of your mod. |
| `from` | yes | The number of the skill it starts from. What you do not `set` stays as that one has it. From a passive skill, 401 to 800, yours is [a passive one](#a-passive-skill-of-your-own) too. |
| `title` | yes | The name in the game: a text, or one for each language. |
| `help` | no | The description. Without it, it has the other skill's. |
| `set` | no | What is different: the [fields](#fields) below, except `id`; for a passive skill [those of `passives`](#table-passives). |
| `prefer` | no | A number you would like, if it is free. You need it only when saves already have your skills from a pak ([below](#the-number)). |

- **`{"$id": "my_mod_blaze"}`** is its number wherever a skill's number goes: a demon's `skills`, `learned_skills` and `unique_skill`, an enemy's, and
  `follow_up_skill`. A script has it from `infinifusion.id("my_mod_blaze")`, a native plugin from `mod.id("my_mod_blaze")`. In a text, `{skill}` is the number.
- **There is no limit to how many skills you add but the number itself**: active ones get 2001 to 3071 and passive ones 3072 to 4095, so there is room for 1,071 and 1,024 of all mods together. The game's own code
  says 950 is the highest; Infinifusion moves that with the table, also when a pak brought the longer one.
- **`action` is a scene, and some fit only one demon.** I gave a copy of Queen's Decree to the Nahobino and the battle never went on after it, and the game's own Queen's Decree does the
  same with him. So try the skill with everybody who can know it. `unique_type` says whose the original is.
- The picture and the element are different fields: [Changing the element](#changing-the-element).

### A skill that follows

`follow_up_skill` is the game's own way for one skill to bring another, and three of its skills use it. In the example, Test Blaze hits for 184 with Fire and Spark right after it for 622
with Electric. What I saw in the game:

- It hits the same enemy. If that one fell, it hits another one, and if nobody is left, nobody.
- When the first skill misses, nothing follows.
- There is one scene, the first skill's. The second one's `action` is not played.
- Without its `set`, the second one costs as much as a skill of its own: its MP, and **its own Press Turn icon**. `"mp_cost": 0` and `"extra_effects": [19]` make it free.
- **Do not leave out the 19.** The game's own second skills only heal or strengthen, and cost no icon on top of the first one's. When mine did cost one, and it hit a weakness after a first hit that did not, an icon
  stayed on the screen at the end of the turn, and the enemy's turn never came. With 19 that did not happen again, with any mix of weak and resisting hits.
- Enemies that have the skill use it the same way.

### A passive skill of your own

Start `from` a passive skill and yours is one too: the game lists it with the passives, and it works by itself. Giant's Blood is made of the game's own values. Grudge has none of them,
a script says what it does. Pixie knows both from the start:

```json
{ "smtvv.skill_data": [
    { "name": "my_mod_giant", "from": 437, "title": "Giant's Blood", "help": "Raises maximum HP by 50% and Strength by 10.",
      "set": { "max_hp_rate": 50, "stats.strength": 10 } },
    { "name": "my_mod_grudge", "from": 437, "title": "Grudge", "help": "Does more damage the fewer HP are left.",
      "set": { "max_hp_rate": 0 } } ],
  "smtvv.tbcr": [
    { "asset": "nkm_base", "table": "base", "entry": 59,
      "set": { "skills": [31, 97, { "$id": "my_mod_giant" }, { "$id": "my_mod_grudge" }] } } ] }
```

```lua
smtvv.skill_data { name = "my_mod_giant", from = 437, title = "Giant's Blood", help = "Raises maximum HP by 50% and Strength by 10.",
                   set = { max_hp_rate = 50, ["stats.strength"] = 10 } }
smtvv.skill_data { name = "my_mod_grudge", from = 437, title = "Grudge", help = "Does more damage the fewer HP are left.",
                   set = { max_hp_rate = 0 } }
smtvv.tbcr { asset = "nkm_base", table = "base", entry = 59,
             set = { skills = { 31, 97, { ["$id"] = "my_mod_giant" }, { ["$id"] = "my_mod_grudge" } } } }

-- What Grudge does: up to twice the damage. JSON has no such part, so this goes with the JSON above too.
local grudge = infinifusion.id("my_mod_grudge")
smtvv.battle.hit.on("post", function(hit)
    for _, skill in ipairs(hit.unit.skills) do
        if skill == grudge then hit.damage = hit.damage * (2 - math.min(1, hit.unit.hp / hit.unit.max_hp)) end
    end
end)
```

```cpp
mod.define("smtvv.skill_data", sdk::object({{"name", "my_mod_giant"}, {"from", 437}, {"title", "Giant's Blood"},
    {"set", sdk::object({{"max_hp_rate", 50}, {"stats.strength", 10}})}}));
mod.define("smtvv.skill_data", sdk::object({{"name", "my_mod_grudge"}, {"from", 437}, {"title", "Grudge"},
    {"set", sdk::object({{"max_hp_rate", 0}})}}));
```

- **What it can do by itself** is in [the fields of `passives`](#table-passives): HP, MP and stats, an element, striking back, surviving, and
  [190 effects](../../game/enums.md#e_auto_skill_extra_effect) the game's own passives use. For everything else ask in a [moment of the battle](../../game/rules/battle.md#the-moments-of-a-battle)
  or at a [hit](../../game/rules/battle.md#the-numbers-of-a-hit) whether who acts, or who is hit, has the skill, as Grudge does.
- **When a script teaches one**, the stats count after the game has worked them out again, as with its own passives. The Nahobino's third skill becomes Giant's Blood:

  ```lua
  smtvv.party_data.SetPlayerSkill("E_PLAYER_NAHOBINO", 3, infinifusion.id("my_mod_giant"), "E_LEARN_SKILL_DEFAULT")
  smtvv.party_data.UpdatePlayerParam("E_PLAYER_NAHOBINO")
  ```

  For a demon it is `NkmSkillGet` and `UpdateNkmParam`, with its number in the stock.
- **An Innate Skill is a passive too**, 531 to 712 in the game: start from one, and a demon's [`unique_skill`](../demons/NKMBaseTable.md) takes yours. Only its effects count there, not HP, MP and stats.

### The number

Infinifusion gives the skill its number from the mod's id and `name`: 2001 to 3071 for an active skill, 3072 to 4095 for a passive one, and the game knows by the number which it is. It is the same on another PC, because the save keeps it with the demon that knows the
skill. If you change the name or the mod's id, a demon who had it has something else, so leave them as they are once people play it.

When somebody removes your mod, the demon still has the number. The game shows its own empty skill there, and using it does nothing: the battle goes on.

`prefer` is for a mod that was a pak with a longer `SkillData` before. Its players' saves have 951, 952 and so on, and with `"prefer": 951` the same skill stays the same skill. A pak's own passives stand on
numbers between 401 and 800 that the game does not use; those you change [by `entry`](#table-passives), with the lines of [their text](#text-that-goes-with-a-skill).

How the game works with these numbers, from the damage to who acts first: [the rules of battle](../../game/rules/battle.md).

## Fields

These are for `set`, in `smtvv.tbcr` and in `smtvv.skill_data`. "In the game" means what the game's own skills have. It is not a limit.

| Field | Type | What it does | In the game |
| --- | --- | --- | --- |
| `action` | text, up to 31 characters | Name of the battle action Blueprint that plays the skill | `sk_100` for Agi. Skills can share one action: Dia (ID 97) and its copy ID 103 both use `sk_900` |
| `id` | i32 | The skill's own ID | Leave it alone |
| `mp_cost` | u8 | MP cost, before the user's [potential](../../game/rules/battle.md#skill-potential) | 0 to 255. Base data goes from 0 to 250. Zio, Agi and Bufu cost 10 |
| `skill_type` | u8 | What kind of skill this is, and what its damage depends on | See [skill type](#skill-type) |
| `icon` | u8 | The icon in the skill menu | See [icon](#icon). For attack skills it is also the element the game shows |
| `target` | u8 | Who the skill can hit | See [target](#target) |
| `min_hits` | u8 | Fewest hits | 1 to 15 in base data |
| `max_hits` | u8 | Most hits. The game picks a number from `min_hits` to `max_hits` | Same as `min_hits` for a fixed number. Keep `min_hits` <= `max_hits` |
| `critical_rate` | u8 | Added to [the chance of a critical hit](../../game/rules/battle.md#critical-hits), in percent | 0 for none, 20 or 30 for "high critical rate", 200 for "always critical when it hits" |
| `power` | i32 | Power of the attack, in percent of [the base](../../game/rules/battle.md#damage) | 0 for skills that don't deal damage, up to 9999. Agi 130, Agilao 160, Agidyne 215, Agibarion 265 |
| `accuracy` | u8 | [Chance to hit](../../game/rules/battle.md#hitting), in percent | 98 is the normal value. 108, 118 or 178 hit more, 50 hits less. 255 always hits (healing, buffs) |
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
| `ailment_chance` | u8 | [Chance of the ailments](../../game/rules/battle.md#ailments) you set above, before luck, potential and affinity | 0 for none. 25 to 100, and 150, 200 and 255 on a few skills. More than 100 helps against a target that resists: only the result stops at 100 |
| `recovery_value` | i32 | HP [it heals](../../game/rules/battle.md#healing) | 0 for none. 4000 heals fully (Diarahan, Samarecarm) |
| `recovery_rate` | u8 | The part of the target's maximum HP it heals on top, in percent | Dia has 35 and 15: 35 HP and 15 % of the maximum. Recarm has only 50, "revive with half HP" |
| `hp_drain_rate` | u8 | How much of the damage comes back as HP, in percent | 100 on Life Drain, 30 on Eat Whole, 250 on Abyssal Beckoning |
| `mp_drain_rate` | u8 | The same as MP | 100 on Spirit Drain |

And the rest of what a skill is. A script reads the same with [`GetSkillBaseData`](../../game/skill_data.md#getskillbasedata), under the name in the last column:

| Field | Type | What it does | In a script |
| --- | --- | --- | --- |
| `elements` | u8, up to 4 | The [elements](#icon) or ailments it hits with; those you leave out are none | `m_AtkAttr` |
| `potentials` | u8, up to 2 | The [potentials](../../game/enums.md#e_skill_tekisei_category) that can count for it; the higher one does | `m_TekiseiCategory` |
| `potential_effects` | u8, up to 3 | What the potential changes: 1 damage, 2 the chance of an ailment, 3 healing, 4 the MP cost of healing and support, 5 that of attacks and ailment skills | `m_TekiseiType` |
| `pierce` | u8 | 1 if it pierces | `m_Kantuu` |
| `extra_effects` | u8, up to 4 | [Special effects](../../game/enums.md#e_skill_extra_effect), by their number; [how strong they are](#table-extra_effects) | `m_ExtraEffect` |
| `follow_up_skill` | i32 | A second skill that hits along with it, or 0 ([how](#a-skill-that-follows)) | `m_HitCallSkillID` |
| `overwrites.1.condition` | u8 | [When](../../game/enums.md#e_overwrite_condition) something about it changes, such as on a weakness. `overwrites.2` is a second one | `m_OverwriteInfo` |
| `overwrites.1.sub_condition` | u8 | The [ailment](../../game/enums.md#e_bad_status) the target must have, if the condition is about one | |
| `overwrites.1.formula` | u8 | [What](../../game/enums.md#e_overwrite_formula) changes, such as its power | |
| `overwrites.1.value` | i32 | The new number | |
| `buffs.magic_attack`, `buffs.physical_attack`, `buffs.defense`, `buffs.accuracy_evasion` | i32 | Ranks it adds: 1, 2, 4 or -1. -9 lowers to the least, -11 raises to the most, -12 takes raises away and lowers by one | `m_Maka`, `m_Taru`, `m_Raku`, `m_Suku` |
| `buff_turns` | u8 | How many turns they last | `m_AidTime` |
| `barrier.physical`, `.fire`, `.ice`, `.electric`, `.force`, `.light`, `.dark` | u8 | What its barrier does with the element: 2 blocks it, 3 repels it | `m_Phisics`, `m_Fire`, ... |
| `barrier.turns` | u8 | How many turns the barrier lasts | `m_TetMakTurn` |
| `cures` | u8 | What it cures: an [ailment](../../game/enums.md#e_bad_status); 1 brings back who has fallen, 100 cures the common six, 103 those and the fallen | `m_RecBst` |
| `hp_up_rate` | u8 | How far it can raise HP above their maximum, in percent of it | `m_HPUpRate` |
| `use_scene` | u8 | Where it can be used: 1 on the map, 2 in battle, 3 in both | `m_UseScene` |
| `usable_sealed`, `usable_confused` | u8 | 1 if who has Seal, or who is confused or charmed, can use it | `m_UnaffectedClose`, `m_UnaffectedConfuseAndCharm` |
| `unique_type` | i32 | Whose it is: 0 anybody's, a demon's number for that demon's own, -1 the Nahobino's, -3 an enemy's | `m_UniqueType` |
| `rank` | u8 | Its rank, 0 to 31. [Fusion](../../game/rules/fusion.md) uses it to choose and to price | `m_Rank` |
| `inheritable` | u8 | 1 if fusion can hand it on | `m_Keishou` |
| `learnable` | u8 | 1 if it counts as a skill the player can know | `m_LibEntry` |
| `magatsuhi` | u8 | 1 for the player's Magatsuhi skills, 2 for the enemies' | `m_IsMagatsuhiSkill` |
| `magatsuhi_races` | i32, up to 2 | The races whose Magatsuhi skill it is | `m_UseGroupMagatsuhiSkill` |
| `nahobino_motion` | u8 | How the Nahobino [moves](../../game/enums.md#e_nahobino_skill_motion) for it | `m_NahobinoMotion` |
| `hit_stamp` | u8 | The [mark](../../game/enums.md#e_skill_hit_stamp_type) a hit leaves on the screen | `m_HitStamp` |
| `defeat_effect` | u8 | How somebody it defeats [falls](../../game/enums.md#e_btl_dead_effect) | `m_DeadEffect` |
| `unskippable`, `hide_name` | u8 | 1 if its scene cannot be skipped, or its name does not appear | the opposite of `m_EnableSkip`, `m_EnableShowSkillName` |
| `item_scene` | u8 | 1 if it plays the scene of an item | `m_ConvertItemEffect` |
| `name_sort_id`, `list_sort_id` | i32 | Its place in a list by name, and in the game's own order | `m_NameSortId`, `m_ListSortId` |
| `master_cost` | i32 | A price; what is paid with it I don't know | `m_MasterCost` |

A record has 196 bytes. These have no name because nothing I found uses them, or no skill has more than 0 there: 36 to 39, 41, 76 to 83, 103, 106, 124 to 127 and 164 to 167.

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

`icon` is only the picture. The element the skill really uses is in `elements`, with the same numbers as in the icon table above. To make Zio an Ice skill:

```json
{ "smtvv.tbcr": [
    { "asset": "skill_data", "table": "skills", "entry": 30,
      "set": { "icon": 2, "elements": [2], "potentials": [2] } } ] }
```

`potentials` is the potential that counts: without it Zio would still use the user's potential for Electric. The skill's description says `<skill_elm 0>`, so it follows by itself. The scene
is `action`: `sk_200` is Bufu's.

A skill can have up to four elements. `"elements": [1, 2]` is Fire and Ice.

## Table `passives`

The skills that work by themselves have fields of their own: the game's 401 to 800, and [yours](#a-passive-skill-of-your-own). Life Spring with 50 percent more HP instead of its own share:

```json
{ "smtvv.tbcr": [
    { "asset": "skill_data", "table": "passives", "entry": 36, "set": { "max_hp_rate": 50 } } ] }
```

A script asks what one of them does with [`GetSkillAutoEruptData`](../../game/skill_data.md#getskillautoeruptdata).

| Field | Type | What it does | In the game |
| --- | --- | --- | --- |
| `max_hp_rate` | u8 | How much it adds to the maximum HP, in percent | 0 to 30 |
| `max_mp_rate` | u8 | How much it adds to the maximum MP, in percent | 0 to 30 |
| `stats.strength`, `.vitality`, `.magic`, `.agility`, `.luck` | u8 | Points it adds to the stat, which stops at 999 | 0 in every one, but it works |
| `counter_chance` | u8 | The chance to strike back, in percent. The skill it does that with is an effect: number 26, `value` the skill | 0 to 100 |
| `endure` | u8 | How it survives a deadly attack: 1 with 1 HP, 2 with all HP | 0 to 2 |
| `element` | u8 | The element it is about, by its number in [E_ATTRIBUTE_TYPE](../../game/enums.md#e_attribute_type); 29 healing | 0 to 29 |
| `element_effect` | u8 | What it does with that element, by its number in [E_AUTO_SKILL_EFT_TYPE](../../game/enums.md#e_auto_skill_eft_type): 1 resists, 2 blocks, 3 repels, 4 drains | 0 to 4 |
| `extra_effects.1.effect` to `.2.effect` | u8 | Which of [the game's effects](../../game/enums.md#e_auto_skill_extra_effect) it has. Most of what passives do is here | 0 to 190 |
| `extra_effects.1.value` to `.2.value` | u16 | Its strength; for most a percent, 120 for a fifth more. For 31 and 32 HP and MP in points | 0 to 920 |
| `unique_type` | i32 | Whose it is: 0 anybody's, a demon's number for that demon's own, -1 the Nahobino's, -2 a demon's | -2 to 38 |
| `is_innate` | i32 | 1 for an Innate Skill | 0 to 1 |
| `rank` | u8 | Its rank, 0 to 31. [Fusion](../../game/rules/fusion.md) uses it to choose and to price | 0 to 31 |
| `inheritable` | u8 | 1 if fusion can hand it on | 0 to 1 |
| `list_sort_id` | i32 | Its place in the game's own order | 78000 to 99999 |
| `id` | i32 | The skill's number. Leave it alone | 401 to 800 |
| `action` | text, up to 31 characters | `0` in every one: a passive skill has no scene |  |

**These do nothing.** They are left from an older design: the game copies them with the rest and never looks at them.

| Field | Use instead |
| --- | --- |
| `critical_rate` | Effect 5, as Bloody Glee (480) has it |
| `victory_recovery` | Effects 27 and 28, HP and MP after a battle, as Life Aid (430) and Mana Aid (432) have them |
| `exp_rate` | Effect 1, more experience for a demon below the Nahobino's level, as Inspiring Leader (477) has it |
| `resists.*` | `element` and `element_effect` |
| `ailment_rate` | `ailment_chance` at a [hit](../../game/rules/battle.md#the-numbers-of-a-hit) |
| `pierce` | The counter that pierces, in [`smtvv.unit`](../../REFERENCE.md#smtvvunit) |
| `counter_rate`, `ally_counter_chance`, `ailments.*`, `skill_type`, `learnable`, `skill_source`, `name_sort_id` | |

## Table `extra_effects`

The strength of the special effects skills have (table 3, records of 8 bytes). `value` (i32) is the number; `effect` (u32) says which effect the record is and
stays as it is.

| Entry | Effect | `value` | What it is |
| ---: | --- | ---: | --- |
| 0, 1 | 1, 2 | 180 | The next physical or magic attack after Charge or Concentrate, in percent |
| 11, 12 | 16, 17 | 150 | The same for the weaker kind |
| 3 | 4 | 80 | How much of the hit chance a turn of evasion takes away, in percent |
| 4 | 5 | 25 | Added to the chance of an ailment when such a skill hits critically |
| 7 | 10 | 50 | How many times higher the chance of a critical hit is against somebody with an ailment, before the skill's own chance is added |
| 9, 24 | 13, 46 | 30, 90 | How much of the damage a shield takes away, in percent |
| 14 | 21 | 95 | How much of a skill's damage is taken away while its target has Shroud, in percent |
| 17 | 25 | 200 | The next healing skill after it was strengthened, in percent |
| 18 | 26 | 125 | How far HP can go above their maximum, in percent |
| 22, 25 | 36, 47 | 130, 340 | The next attack that also pierces, in percent |
| 26, 27 | 49, 50 | 250 | The chance to hit, and the chance of an ailment, under a Magatsuhi skill, in percent |
| 28 | 51 | 340 | Damage and healing at 0 HP under a Magatsuhi skill that grows them as the user's HP fall, in percent |
| 30 | 56 | 200 | Damage and MP cost under a Magatsuhi skill that raises both, in percent |
| 31, 32 | 57, 58 | 200, 400 | Experience and Macca under a Magatsuhi skill, in percent |
| 33 | 67 | 210 | Damage on a weakness under a Magatsuhi skill, in percent |

The remaining entries belong to effects of single skills, or are 0. Charge that doubles
the damage:

```json
{ "smtvv.tbcr": [
    { "asset": "skill_data", "table": "extra_effects", "entry": 0,
      "expect": { "effect": 1 }, "set": { "value": 200 } } ] }
```

## Table `potential_bonuses`

What [a skill potential](../../game/rules/battle.md#skill-potential) is worth in percent. `entry` 1 is damage, 2 the chance of ailments, 3 healing, 4 the MP cost of healing and support, 5 that of
the others. The fields are the potentials: `minus_9` to `minus_1`, `zero`, `plus_1` to `plus_9`, all i32. +1 worth 20 percent more damage instead of 10:

```json
{ "smtvv.tbcr": [
    { "asset": "skill_data", "table": "potential_bonuses", "entry": 1, "set": { "plus_1": 20 } } ] }
```

## Text that goes with a skill

The name and the description are [game text](../../concepts/script-messages.md), not part of SkillData:

| Text | Asset | Label |
| --- | --- | --- |
| Name | `/Game/Blueprints/Gamedata/BinTable/Battle/Skill/SkillName` | `SKILL_NAME_SKILL_ID_031` |
| Description | `/Game/Blueprints/Gamedata/BinTable/Battle/Skill/SkillHelpMess` | `SKILL_ID_031_HELP` |

The description has `<skill_tgt>`, `<skill_elm 0>`, `<skill_minhit>`, `<skill_maxhit>` and `<skill_bst 0>` tags. The game fills them from the fields above, so a changed target, element, hit count or ailment shows up in the text by itself. Words like "heavy" or "high critical rate" are plain text, so rewrite them when you change `power` or `critical_rate`. [Rebalancing skills](../../cases/skill-tweaks.md) does it step by step.
