# Names and profiles

A demon's name and its profile are [game text](../concepts/script-messages.md), in one asset each.

## CharacterName

Every demon and character name the game shows.

Asset: `/Game/Blueprints/Gamedata/BinTable/Common/CharacterName`

| Label | For |
| --- | --- |
| `CHR_NAME_059_PIXIE` | A demon of the game. [Demon IDs](../ids/demons.md) has them all |
| `NotUsed_CHR_NAME_1042` | An empty slot, for a new demon |

```json
{ "smtvv.script_message": [
    { "asset": "/Game/Blueprints/Gamedata/BinTable/Common/CharacterName",
      "label": "NotUsed_CHR_NAME_1042",
      "set": { "MessageTextPages": [
        { "$type": "text", "value": { "ja": "ミラ", "default": "Mira" } } ] } } ] }
```

Which name a demon has is decided by `name_id` in [NKMBaseTable](demons/NKMBaseTable.md). It is the number in the label. In an empty slot
it is still 58, Jack Frost, until you set it. [`smtvv.devil_data`](../cases/new-demon.md) sets it for you, with a `title` and a `profile`.

The game reads the names when it starts, so restart it to see a new one.

## DevilProfile

The text about the demon in the compendium.

Asset: `/Game/Blueprints/Gamedata/BinTable/Camp/Status/DevilProfile`

| Label | For |
| --- | --- |
| `DEVIL_ID_059_PIXIE` | A demon of the game |
| `NotUsed_DEVIL_ID_1042` | An empty slot, for a new demon |

```json
{ "smtvv.script_message": [
    { "asset": "/Game/Blueprints/Gamedata/BinTable/Camp/Status/DevilProfile",
      "label": "NotUsed_DEVIL_ID_1042",
      "set": { "MessageTextPages": [
        "A small storm that decided to\nwalk around. She collects lost\nbuttons and gives every one of\nthem a name." ] } } ] }
```

The box does not break long lines by itself. Put `\n` where a line should end, and look at one of the game's own for how long a
line can be.

A demon can show another demon's profile: `description_demon_id` in [NKMBaseTable](demons/NKMBaseTable.md).

## Other text

Skill names and descriptions are on [SkillData](skills/SkillData.md#text-that-goes-with-a-skill). Every common text asset, with its
labels, is on [Game text](../concepts/script-messages.md#where-the-common-ones-are). For a different text in each language, see
[Languages](../concepts/languages.md).
