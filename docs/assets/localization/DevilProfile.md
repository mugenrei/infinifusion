# DevilProfile

Holds the description text on a demon's status and compendium page. A new demon takes a reserve label and gets its text there.

Asset: `/Game/Blueprints/Gamedata/BinTable/Camp/Status/DevilProfile.DevilProfile`  

Fields:

- `MessageTextPages`: one `text` value per page

```json
{
  "schema_version": 1,
  "asset_type": "script_message",
  "asset": "/Game/Blueprints/Gamedata/BinTable/Camp/Status/DevilProfile.DevilProfile",
  "definitions": [
    {
      "label": "NotUsed_DEVIL_ID_1003",
      "fields": {
        "MessageTextPages": [
          {
            "$type": "text",
            "value": {
              "ja": "時計のように正確無比な\n モンテッリ家の銀行員。\n\n 揺るぎない日課と完璧な業務。\n その厳格な姿の裏で、彼女は\n 秩序そのものに愉悦を見出している。",
              "en": "She is a staff member of the\r\nMontelli Family's Averardo Bank, Ragunna.\r\nAs a serious and reliable Montelli\r\nemployee, Zani follows a strict routine\r\nand manages tasks with ease.\r\n \r\nFor years, she has clocked in on time\r\nwithout fail, finding as much enjoyment\r\nin her well-ordered life as in her\r\ncarefully planned moments of leisure.",
              "default": "She is a staff member of the\r\nMontelli Family's Averardo Bank, Ragunna.\r\nAs a serious and reliable Montelli\r\nemployee, Zani follows a strict routine\r\nand manages tasks with ease.\r\n \r\nFor years, she has clocked in on time\r\nwithout fail, finding as much enjoyment\r\nin her well-ordered life as in her\r\ncarefully planned moments of leisure."
            }
          }
        ]
      }
    }
  ]
}
```

Reserve labels are called `NotUsed_DEVIL_ID_<ID>`. The game breaks lines where the text does, so put the line breaks in yourself (`\n` or `\r\n`); my Zanni mod does this to fit the profile box.

Like [CharacterName](assets/localization/CharacterName.md), this is one patch on the original asset with the text given per language. Never target `/Game/L10N/...`. See [Languages](concepts/languages.md).

See also: [CharacterName](assets/localization/CharacterName.md), [Script messages](concepts/script-messages.md), [Languages](concepts/languages.md).
