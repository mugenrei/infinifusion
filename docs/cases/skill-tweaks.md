# Case: rebalancing skills

My Skill EX Buffs mod makes some unique skills stronger. Skill numbers aren't in a
data table. They're in `SkillData`, one of the game's binary tables (TBCR).
Infinifusion knows its fields by name, so you don't need a hex editor.

## The patch

```json
{
  "schema_version": 1,
  "asset_type": "tbcr",
  "asset": "skill_data",
  "edits": [
    {
      "id": "skill-312-ishtar-dreadful-gleam",
      "table": "skills",
      "entry": { "index": 311 },
      "writes": [ { "property": "power", "value": 230 } ]
    },
    {
      "id": "skill-880-agrat-queens-decree",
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

- `asset: "skill_data"` is a short name for the SkillData asset.
- `id` is just a name for the edit. It shows up in the log, so make it readable.
- `table` picks the table inside the asset. `skills` holds skill IDs 1 to 400 and
  `skills_801` holds 801 to 950.
- `entry.index` counts from 0. Skill 312 is index 311 in `skills`, and skill 880 is
  index 79 in `skills_801` (880 - 801).
- Only the fields you write change. Everything else in the record stays as it was.

The fields you can write are listed in
[TBCR records](concepts/tbcr-records.md): `power`, `mp_cost`, `accuracy`,
`critical_rate`, `min_hits`/`max_hits`, ailment chances and so on.

## Updating the description

If a skill gets stronger, its description should say so. Descriptions are game
text in `SkillHelpMess`, labelled by skill ID:

```json
{
  "schema_version": 1,
  "asset_type": "script_message",
  "asset": "/Game/Blueprints/Gamedata/BinTable/Battle/Skill/SkillHelpMess.SkillHelpMess",
  "definitions": [
    {
      "label": "SKILL_ID_880_HELP",
      "fields": {
        "MessageTextPages": [
          { "$type": "text", "value": "(Unique) <skill_maxhit> heavy <skill_elm 0> attacks to <skill_tgt>. High critical rate." }
        ]
      }
    }
  ]
}
```

The `<skill_...>` tags are the game's own placeholders. Copy them from the
original text in FModel and keep them, or the hit count and element icon
disappear.

## Checking it

`TBCR asset=.../SkillData.SkillData ... state=Applied` in the log means the
numbers are in. Then use the skill in battle. The menu shows MP cost, so that's the
quickest thing to check if you changed it.
