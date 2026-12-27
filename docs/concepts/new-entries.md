# New entries with `$id`

Some things in the game are numbered: demons, skills, quests, flags, talk types. A new one needs a number that nobody else has.

If my mod takes talk type 17 and yours takes 17 too, one of us loses, and neither of us can know what the other picked. So don't
pick. Give it a name, and Infinifusion finds a free number.

## Things that have a name

These services do it by themselves:

| New | Service |
| --- | --- |
| Demon | [`smtvv.devil_data`](../cases/new-demon.md) |
| Skill, active or passive | [`smtvv.skill_data`](../assets/skills/SkillData.md#a-skill-of-your-own) |
| Quest | [`smtvv.mission_data`](../EVENT-SERVICES.md#smtvvmission_data) |
| Flag | [`smtvv.event_flag`](../EVENT-SERVICES.md#smtvvevent_flag) |

Where a number goes, write `{ "$id": "the name" }`. Here Pixie learns a new skill:

```json
{ "smtvv.skill_data": [
    { "name": "yourname_blaze", "from": 52, "title": "Test Blaze", "set": { "mp_cost": 3, "power": 300 } } ],
  "smtvv.tbcr": [
    { "asset": "nkm_base", "table": "base", "entry": 59,
      "set": { "learned_skills.1.skill": { "$id": "yourname_blaze" } } } ] }
```

In a script it is `infinifusion.id("yourname_blaze")`.

## Things in a table

For the others, write `{ "$id": "a name" }` in the place where the entry is made, too:

```json
{ "unreal.data_table": [
    { "asset": "/Game/Blueprints/Event/Common/DevilMsgTable",
      "row": { "$id": "talk" },
      "set": { "MsgAsset": "/Game/Blueprints/Gamedata/BinTable/Devil/DevilMsg_Mira.DevilMsg_Mira" } } ],
  "smtvv.tbcr": [
    { "asset": "nkm_base", "table": "base", "entry": 58,
      "set": { "talk_type": { "$id": "talk" }, "replacement_talk_type": 10 } } ] }
```

The first change **makes** the entry, so there the number is picked. The second one **uses** it. Every place in your mod that
says `"talk"` gets the same number. Another mod's `"talk"` is another entry.

| New | It is made in | Free in the game |
| --- | --- | --- |
| Talk type | `row` of `DevilMsgTable` | 4, 17, 18, 20, 21, 23-31, 96 |
| Special fusion | `sort_id` of a new `special_fusion` record | 62 and up |

It works as the name of a row, as the value of a row's field, and in binary tables. It does **not** work in the label of a text, or
inside a struct or a list of a row. Miracles have [no `$id`](../cases/new-miracle.md#good-to-know) either.

## The number stays

The number is written to `infinifusion-ids.json`, next to `infinifusion.ini`. From then on your mod gets the same one, whatever other
mods come and go. The log shows it:

```text
[API] yourname.mira: $id: $id "talk" is talk_type 17 (recorded)
```

- Demons, skills, quests and flags are in the player's save. So their number is made from your mod's `id` and the name, and is the same on
  every PC, unless another mod is already there.
- Don't change your mod's `id` or these names after a release.
- Players should keep that file.
- A save brings its numbers along. If they are others than here, the log says `this save was made with other numbers`. Start the
  game again before you play on, then it is right.

If you want one certain number, but another will do, ask for it with `prefer`: `{ "$id": "talk", "prefer": 17 }`.

The exact rules: [the reference](../REFERENCE.md#new-entries-id).
