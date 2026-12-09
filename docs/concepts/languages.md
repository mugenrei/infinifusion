# Languages

This tripped me up for a long time, so here's how it actually works.

The game is written in Japanese. When you play in English, every time the game
loads an asset like `/Game/Blueprints/Gamedata/BinTable/Common/CharacterName`, it
looks for `/Game/L10N/en/Blueprints/Gamedata/BinTable/Common/CharacterName`
first and loads that instead. Same for Korean (`ko`) and the others.

So:

- **Patches always name the original asset**, `/Game/Blueprints/...`. Infinifusion
  edits whichever copy the game actually loaded. A patch aimed at `/Game/L10N/...`
  is refused.
- **Asset links in tables also name the original.** If your pak has
  `DevilMsg_Zanni` plus an English copy under `L10N/en/`, the table still points at
  `/Game/Blueprints/Gamedata/BinTable/Devil/DevilMsg_Zanni.DevilMsg_Zanni` and the
  game finds the English one.

## Text in your own mod

If your text is the same in every language, write one string:

```json
{ "$type": "text", "value": "Mash" }
```

If it differs, write one per language:

```json
{ "$type": "text", "value": { "ja": "ザンニー", "en": "Zani", "ko": "젠니", "default": "Zani" } }
```

When the asset loads, Infinifusion asks the game which language it's in and
writes that string. `default` is used for any language you didn't list. Without a
`default`, languages you didn't list keep the game's original text.

Codes are the game's: `ja`, `en`, `ko`, `zh-Hans` and so on. A longer code
falls back to a shorter one: `zh-Hans-CN`, then `zh-Hans`, then `zh`.

Per-language values work in data table and script message fields. They don't work
in Blueprint property edits.

## Mods that also ship paks

If your pak contains localized copies, put them in the pak under the same
`L10N/<language>/...` paths the game uses, next to the original. Infinifusion makes
sure the game looks in the L10N folders for every asset a JSON mod names, even
when the pak has no asset registry of its own.
