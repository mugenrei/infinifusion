# Game text (script messages)

Names, profiles, skill descriptions and dialogue are in message assets: lists of
entries, each with a label and some pages of text. `CharacterName`,
`DevilProfile` and `SkillHelpMess` are the ones you'll use most.

```json
{
  "schema_version": 1,
  "asset_type": "script_message",
  "asset": "/Game/Blueprints/Gamedata/BinTable/Common/CharacterName.CharacterName",
  "definitions": [
    {
      "label": "CHR_NAME_225_NEKOSHOGUN",
      "fields": { "MessageTextPages": [ { "$type": "text", "value": "Mash" } ] }
    }
  ]
}
```

It works like [data tables](concepts/data-tables.md), with `asset` instead of
`table`, `definitions` instead of `rows` and `label` instead of `row`. `from`
and `"op": "remove"` work the same way.

`MessageTextPages` is replaced whole: list every page you want, one `text` value
per page. Your text can be longer than the original.

## Things to watch

- **Point at the original asset**, never `/Game/L10N/...`. The game picks the
  language copy itself. See [Languages](concepts/languages.md).
- **Keep the game's tags.** Text like `<skill_elm 0>` or `<skill_tgt>` is filled
  in by the game. Copy it from the original.
- **A new label isn't shown by magic.** Adding `MY_NEW_LINE` to an asset is fine,
  but something in the game has to ask for that label. For new demons, use the
  reserve labels the game already looks up (`NotUsed_CHR_NAME_1003`,
  `NotUsed_DEVIL_ID_1003`).
