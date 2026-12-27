# Rebalancing skills

My Skill EX Buffs mod makes some unique skills stronger. The numbers of a skill are in `SkillData`, one of the
game's binary tables. Infinifusion knows its fields by name, so you need no hex editor.

`skill-buffs/mod.json`:

```json
{ "id": "yourname.skill-buffs", "name": "Skill buffs" }
```

## The numbers

`skill-buffs/skills.json`:

```json
{ "smtvv.tbcr": [
    { "asset": "skill_data", "table": "skills", "entry": 311,
      "set": { "power": 230 } },
    { "asset": "skill_data", "table": "skills_801", "entry": 79,
      "expect": { "id": 880 },
      "set": { "critical_rate": 50, "power": 45 } } ] }
```

The first is Dreadful Gleam, skill 312, up from power 165. The second is Queen's Decree, skill 880: 12 hits at
power 25, now 45, with a critical rate of 50.

- `asset` is a short name for the SkillData asset.
- `table` picks a table in it. `skills` has the skills 1 to 400, `skills_801` has 801 to 950.
- `entry` is the **position** in that table, counted from 0, and not the skill's ID. Skill 312 is entry 311.
  [Skill IDs](../ids/skills.md) has a column for it, so you don't have to count.
- `expect` makes sure of it: the record must be the one with `id` 880, or nothing is changed. I like it here,
  because a wrong position would quietly change some other skill.
- Only the fields in `set` change.

Everything you can set, with what the values mean: [SkillData](../assets/skills/SkillData.md).

## The text

If a skill gets stronger, its description should say so. Descriptions are game text, labelled by skill ID.

`skill-buffs/help.json`:

```json
{ "smtvv.script_message": [
    { "asset": "/Game/Blueprints/Gamedata/BinTable/Battle/Skill/SkillHelpMess",
      "label": "SKILL_ID_880_HELP",
      "set": { "MessageTextPages": [
        "(Unique) <skill_maxhit> heavy <skill_elm 0> attacks to <skill_tgt>. High critical rate." ] } } ] }
```

The `<skill_...>` parts are filled in by the game from the skill's numbers. Keep them, and the hit count, the
element and the target stay right by themselves.

> [!NOTE]
> This gives every language the English text. For your own language too, write it
> [per language](../concepts/languages.md).

## A new skill instead

You can also leave the game's skill alone and make one of your own from it, with its own name and number.
[A skill of your own](../assets/skills/SkillData.md#a-skill-of-your-own) shows how, for passive skills too.

## Check it

In the log, `TBCR asset=.../SkillData.SkillData ... state=Applied` means the numbers are in. Then use the skill.
If you changed the MP cost, the skill menu shows it, which is the quickest thing to look at.

If your change says `Rejected` with `ExpectationFailed`, the record is not the skill you thought it was.
