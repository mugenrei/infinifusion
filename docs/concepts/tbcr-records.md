# Binary tables (TBCR)

A demon's stats, skills, fusion recipes, portraits and Miracles are not in data tables. They are in binary tables that Atlus
packs inside an asset. FModel shows an `MMIAsset` with a block of bytes. Each asset has one or more tables, each table has
records of one size, and a record is found by its position, counted from 0.

For the tables people change most, Infinifusion knows the fields by name:

| `asset` | `table` | One record for each |
| --- | --- | --- |
| `nkm_base` | `base` | Demon ID, as your ally: stats, skills, affinities. [NKMBaseTable](../assets/demons/NKMBaseTable.md) |
| `nkm_base` | `enemy` | Demon ID, as an enemy: stats, EXP, Macca, drops. The same page |
| `nkm_base` | `enemy_levels`, `godborn` | Level: what an enemy of it is worth. And one record for the enemies of a Godborn game. The same page |
| `skill_data` | `skills`, `skills_801` | Skill 1-400 and 801-950. [SkillData](../assets/skills/SkillData.md) |
| `skill_data` | `passives` | Passive skill 401-800. The same page |
| `skill_data` | `extra_effects` | Special effect, such as Charge: how strong it is. The same page |
| `devil_ui_graphics` | `devils` | Demon ID: portrait and order in lists. [DevilUIGraphicsTable](../assets/demons/DevilUIGraphicsTable.md) |
| `unite` | `special_fusion` | Special fusion recipe. [UniteTable](../assets/fusion/UniteTable.md) |
| `god_parameter_data` | `god_parameters` | Miracle. [GodParameterDataTable](../assets/miracles/GodParameterDataTable.md) |
| `battle_calc` | `magatsuhi_gauge` | Thing that fills the Magatsuhi gauge. [BattleCalcTable](../assets/battle/BattleCalcTable.md) |
| `talk_base` | `balance`, `macca`, `when_given` and three more | Rule of negotiation. [TalkBaseData](../assets/battle/TalkBaseData.md) |
| `mission` | `missions` | Quest. To add one, use [`smtvv.mission_data`](../EVENT-SERVICES.md#smtvvmission_data). [MissionTable](../assets/quests/MissionTable.md) |
| `encount_data` | `packs`, `battles` | Group of demons on the map, and the battle it starts. [EncountData](../assets/battle/EncountData.md) |
| `event_encount_data` | `battles` | Battle of the story. [EventEncountData](../assets/battle/EventEncountData.md) |
| `boss_flag` | `bosses` | Boss: its special rules. [BossFlag](../assets/battle/BossFlag.md) |
| `item` | `usable`, `skill_items`, `essences`, `key_items` | Item. [ItemTable](../assets/items/ItemTable.md) |
| `shop` | `items`, `miman_rewards` | Thing in the shop, and what the Miman bring. [ShopTable](../assets/items/ShopTable.md) |
| `camera_settings` | `map_presets`, `player_presets`, `maps` | Kind of map: its camera. [CameraSettingsTable](../assets/map/CameraSettingsTable.md) |
| `event_flag` | `script` | Flag. To add one, use [`smtvv.event_flag`](../EVENT-SERVICES.md#smtvvevent_flag) |

There are a few more, on [smtvv.tbcr](../TBCR-SERVICES.md#named-tables).

## Changing a record

```json
{ "smtvv.tbcr": [
    { "asset": "skill_data", "table": "skills", "entry": 0,
      "expect": { "mp_cost": 10 },
      "set": { "mp_cost": 4 } } ] }
```

- `entry` is the record's position. For demons it is the demon's ID. For skills it is not the skill's ID:
  [Skill IDs](../ids/skills.md) has a column for it.
- `set` has the fields to change. The rest of the record stays.
- `expect` is optional: the record must hold this, or it is left alone.

A name with a dot is one name: `stats.magic`, `affinities.fire`, `learned_skills.3.skill`. A field that holds several numbers,
like `skills`, takes a list, and the places you leave off the end become 0.

## Changing many at once

`entry` can be a list, or `"all"`, and `where` picks by what a record holds. Every skill that costs 10 MP now costs 8:

```json
{ "smtvv.tbcr": [
    { "asset": "skill_data", "table": "skills", "entry": "all",
      "where": { "mp_cost": 10 }, "set": { "mp_cost": 8 } } ] }
```

In Lua `set` can be a function that works out the new value from the old one. More on
[many entries at once](../TBCR-SERVICES.md#many-entries-at-once).

## Adding a record

Give an `id`, a name of your own, and no `entry`. The record goes at the end of the table. It has to write **every** field,
because there is nothing below it to keep, or start `from` another record.

```json
{ "smtvv.tbcr": [
    { "asset": "unite", "table": "special_fusion", "id": "my-recipe",
      "set": { "sort_id": { "$id": "recipe" }, "ingredients": [59, 53], "result_id": 56 } } ] }
```

That works for recipes and Miracles. For a new [demon](../cases/new-demon.md) or a new
[skill](../assets/skills/SkillData.md#a-skill-of-your-own) there is a service that fills all their tables for you.

## Tables without names

The game has 115 of these assets, and most have no field names yet. You can still change any byte, if you know the layout.
godofknife's 010 Editor templates are great for that.

```json
{ "smtvv.tbcr": [
    { "asset": "/Game/Blueprints/Gamedata/BinTable/Battle/Skill/SkillData", "table": 0,
      "entry": 0, "record_size": 196,
      "raw": [ { "offset": 72, "type": "i32", "value": 150 } ] } ] }
```

- `asset` is the full path and `table` its position in the asset.
- `record_size` must be right, or nothing is written.
- `type` is `u8`, `i8`, `u16`, `i16`, `u32`, `i32`, `f32` or `bytes`.

Use names where they exist. They are checked against the real size of the field, and you can still read them a month later.

Which assets there are, with the number and size of their records:
[smtvv.tbcr](../TBCR-SERVICES.md#tables-without-names). What the bytes of fusion and of skill potentials mean is in
[the rules](../game/README.md#how-the-game-works-things-out).
