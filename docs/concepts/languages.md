# Languages

This tripped me up for a long time, so here is how it works.

The game is written in Japanese. When you play in English and the game loads
`/Game/Blueprints/Gamedata/BinTable/Common/CharacterName`, the engine first looks for
`/Game/L10N/en/Blueprints/Gamedata/BinTable/Common/CharacterName` and takes that instead. The other languages work the
same way.

So:

- **Always name the original asset**, `/Game/Blueprints/...`. Infinifusion changes the copy that the game really loaded. A
  path with `/Game/L10N/` is refused.
- **Links to assets name the original too.** If your pak has `DevilMsg_Mira` and an English copy under `L10N/en/`, the table
  still points at the original, and the game finds the English one.

## Your own text

A plain string is the same in every language:

```json
{ "smtvv.script_message": [
    { "asset": "/Game/Blueprints/Gamedata/BinTable/Common/CharacterName",
      "label": "CHR_NAME_225_NEKOSHOGUN",
      "set": { "MessageTextPages": [ "Mash" ] } } ] }
```

For different text, give one for each language:

```json
{ "smtvv.script_message": [
    { "asset": "/Game/Blueprints/Gamedata/BinTable/Common/CharacterName",
      "label": "CHR_NAME_225_NEKOSHOGUN",
      "set": { "MessageTextPages": [
        { "$type": "text", "value": { "ja": "マシュ", "ko": "마슈", "default": "Mash" } } ] } } ] }
```

- The codes are the game's: `ja`, `en`, `ko`, `zh-Hans` and so on.
- `default` is for every language you did not list. Without it, those languages keep the game's own text.
- It works in data tables and game text, and not in Blueprint properties.

## If your pak has text assets

Put the original at its path and each language copy under `L10N/<language>/`, with the same path below it, as the game does.
Infinifusion makes sure the game looks there for every asset that a JSON mod names.

The exact rules, such as what `zh-Hans-CN` falls back to: [the reference](../REFERENCE.md#text-and-languages).
