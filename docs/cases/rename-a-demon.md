# Case: renaming a demon

My Mash mod turns Neko Shogun into Mash from FGO. The rename is the easy part,
so let's start there.

## Find the label

Demon names live in one message asset, `CharacterName`. Open it in FModel and
search for the demon. Neko Shogun's entry is `CHR_NAME_225_NEKOSHOGUN` (225 is
its demon ID). Every entry has `MessageTextPages`, a list of pages of text.
Names have one page.

## The patch

```json
{
  "schema_version": 1,
  "asset_type": "script_message",
  "asset": "/Game/Blueprints/Gamedata/BinTable/Common/CharacterName.CharacterName",
  "definitions": [
    {
      "label": "CHR_NAME_225_NEKOSHOGUN",
      "fields": {
        "MessageTextPages": [ { "$type": "text", "value": "Mash" } ]
      }
    }
  ]
}
```

`fields` is what I want in there, and that's the whole rename.

## Other languages

Notice the patch names the plain `/Game/Blueprints/...` asset, even though I play
in English. The game itself swaps in `/Game/L10N/en/...` when you play in English,
and Infinifusion follows it there. So **never point a patch at an L10N path**;
it gets refused.

If the name should differ per language, give one string per language:

```json
{ "$type": "text", "value": { "ja": "マシュ", "default": "Mash" } }
```

`default` covers every language you didn't list. My Morrigan mod does exactly
this: Japanese gets モリガン, everyone else gets Morrigan. More in
[Languages](concepts/languages.md).

## Checking it worked

Look for this in `infinifusion.log`:

```text
TABLE asset=/Game/Blueprints/Gamedata/BinTable/Common/CharacterName.CharacterName ... state=Applied ... updated=1
```

Then open the demon list. If that line doesn't say `Applied`, the reason is on
the same line. If it says `added labels`, there's a typo in your label.

Next: [resizing the demon](cases/resize-a-demon.md), the rest of the Mash mod.
