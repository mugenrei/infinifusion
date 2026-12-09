# CharacterName

Holds every character and demon name the game shows. A new demon takes a reserve label and gets its name there.

Asset: `/Game/Blueprints/Gamedata/BinTable/Common/CharacterName.CharacterName`  

Fields:

- `MessageTextPages`: one `text` value per page; a name needs one page

```json
{
  "schema_version": 1,
  "asset_type": "script_message",
  "asset": "/Game/Blueprints/Gamedata/BinTable/Common/CharacterName.CharacterName",
  "definitions": [
    {
      "label": "NotUsed_CHR_NAME_1003",
      "fields": {
        "MessageTextPages": [
          {
            "$type": "text",
            "value": {
              "ja": "ザンニー",
              "en": "Zani",
              "ko": "젠니",
              "default": "Zani"
            }
          }
        ]
      }
    }
  ]
}
```

This is script message text, so the entry is a `label` rather than a row. Reserve labels are called `NotUsed_CHR_NAME_<ID>`; the demon's NKM `name_id` is that ID.

One patch on the original asset is enough. Do not target `/Game/L10N/...`: the game loads its own language copy and Infinifusion writes the string for the current language. Give the text per language as above; `default` covers any language you leave out. See [Languages](concepts/languages.md).

To rename an existing demon use the real label, for example `CHR_NAME_225_NEKOSHOGUN`. See [Rename a demon](cases/rename-a-demon.md).

See also: [DevilProfile](assets/localization/DevilProfile.md), [Script messages](concepts/script-messages.md), [Languages](concepts/languages.md).
