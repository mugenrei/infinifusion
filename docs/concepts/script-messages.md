# Game text

Names, profiles, skill descriptions and dialogue are in message assets. Each is a list of entries, and an entry has a
label and some pages of text. FModel shows them as `ScriptMessageAsset`.

```json
{ "smtvv.script_message": [
    { "asset": "/Game/Blueprints/Gamedata/BinTable/Common/CharacterName",
      "label": "CHR_NAME_225_NEKOSHOGUN",
      "set": { "MessageTextPages": [ "Mash" ] } } ] }
```

It works like a [data table](data-tables.md), with `label` in place of `row`. `expect`, `from` and `remove` do the same.

`MessageTextPages` is replaced whole. Give every page you want, one text for each. Your text can be longer than the
original.

## Where the common ones are

| Text | Asset | Label for number N |
| --- | --- | --- |
| Demon and character names | `/Game/Blueprints/Gamedata/BinTable/Common/CharacterName` | See [Demon IDs](../ids/demons.md) |
| Demon profiles | `/Game/Blueprints/Gamedata/BinTable/Camp/Status/DevilProfile` | `DEVIL_ID_059_PIXIE` |
| Skill names | `/Game/Blueprints/Gamedata/BinTable/Battle/Skill/SkillName` | `SKILL_NAME_SKILL_ID_031` |
| Skill descriptions | `/Game/Blueprints/Gamedata/BinTable/Battle/Skill/SkillHelpMess` | `SKILL_ID_031_HELP` |
| Item names | `/Game/Blueprints/Gamedata/BinTable/Item/ItemName` | See [Item IDs](../ids/items.md) |
| Miracle names | `/Game/Blueprints/Gamedata/BinTable/GodParameter/Message/GodParameterName` | `GP_NAME_145` |
| Miracle descriptions | `/Game/Blueprints/Gamedata/BinTable/GodParameter/Message/GodParameterHelpMessage` | `GP_HM_145` |

A slot the game doesn't use has `NotUsed_` in front of the label, such as `NotUsed_CHR_NAME_1042`.

## Things to watch

- **Name the original asset**, never a path with `/Game/L10N/`. The game picks the language copy itself:
  [Languages](languages.md).
- **Keep the game's tags.** `<skill_elm 0>` or `<skill_tgt>` are filled in by the game. Copy them from the original.
- **Line breaks are yours.** `\n` starts a new line. Profile boxes don't break long lines by themselves.
- **A new label is not shown by itself.** You can add `MY_NEW_LINE` to an asset, but something in the game has to ask for
  it.

All fields and rules: [smtvv.script_message](../TEXT-SERVICES.md).
