# Adding a new demon

This is the big one. A new demon needs a model, stats, a name, a profile, a portrait, a recipe, cameras and a
place in the Demon Haunt. It is less work than it sounds, because most of it can start as a copy of a demon
of about the same size.

The demon here is Mira. I made her up for this page, so this exact mod has not been in the game: its files are checked, and
the tables are the ones my own new demons use.

A new demon is two halves:

- **A `.pak`** with everything that is a real asset: the Blueprint (`Dev1042`), the model, the animations, the
  textures and the portrait. JSON can't make those.
- **An Infinifusion mod** that tells the game's tables about them. This page is that half.

## Pick a slot

The game has many demon slots that nobody uses. Each has an ID, and it exists in all the tables as a placeholder:
`1042_リザーブ` in one (リザーブ means "reserve"), `NotUsed_CHR_NAME_1042` in another. A new demon takes over one of
them.

[Demon IDs](../ids/demons.md#free-demon-slots) lists the 265 free ones. I use 1042 here. Take another, and not the
first in the list, or your demon will meet somebody else's. If two mods use the same slot, the log says so.

> [!NOTE]
> Infinifusion can pick a free number for you with [`$id`](../concepts/new-entries.md), but not here: the
> names of the tables' rows and of your pak's assets have the number in them, so you must know it.

`mira/mod.json`:

```json
{ "id": "yourname.mira", "name": "Mira", "version": "0.1.0" }
```

## The model

This is the link to your pak: which Blueprint and which model belong to demon 1042.

`mira/model.json`:

```json
{ "unreal.data_table": [
    { "asset": "/Game/Blueprints/Common/AssetTable/DevilAssetTable",
      "row": "1042_リザーブ",
      "from": "027_パールヴァティ",
      "set": {
        "DevilID": 1042,
        "ClassAssetID": "/Game/Blueprints/Character/Devil/Dev1042/Dev1042.Dev1042_C",
        "DMAssetID": "/Game/Blueprints/Character/Devil/Dev1042/DM_dev1042.DM_dev1042" } } ] }
```

`from` copies a whole row first, and `set` changes what is different. I copy from Parvati (027), who is about as tall as a
person. What stays from her is `DevilPostData`, the space she takes up on a grid. If your demon is a giant, copy a
giant. The rows below do the same.

## Stats, skills, affinities

These are in the binary table `NKMBaseTable`, one record for each demon ID. An empty slot is a level 1 copy of Jack
Frost, so set everything that makes your demon different.

`mira/stats.json`:

```json
{ "smtvv.tbcr": [
    { "asset": "nkm_base", "table": "base", "entry": 1042,
      "set": {
        "name_id": 1042,
        "race": 17,
        "level": 11,
        "is_recruitable": 1,
        "hp": 64, "mp": 92, "hp_growth": 19, "mp_growth": 23,
        "stats.strength": 7, "stats.vitality": 9, "stats.magic": 15, "stats.agility": 13, "stats.luck": 11,
        "stats.strength_growth": 13, "stats.vitality_growth": 17, "stats.magic_growth": 26,
        "stats.agility_growth": 23, "stats.luck_growth": 20,
        "skills": [31, 97],
        "learned_skills.1.level": 12, "learned_skills.1.skill": 107,
        "learned_skills.2.level": 13, "learned_skills.2.skill": 124,
        "unique_skill": 593,
        "affinities.electric": 50, "affinities.force": 125,
        "skill_potential.electric": 2, "skill_potential.force": -2,
        "talk_type": 10 } },
    { "asset": "nkm_base", "table": "enemy", "entry": 1042,
      "set": {
        "level": 11, "hp": 90, "mp": 92, "exp": 60, "macca": 30,
        "stats.strength": 7, "stats.vitality": 9, "stats.magic": 15, "stats.agility": 13, "stats.luck": 11,
        "skills": [31, 97],
        "affinities.electric": 50, "affinities.force": 125 } } ] }
```

- `race` 17 is Fairy: [Races](../ids/races.md).
- `skills` are Zio and Dia, and she learns Patra at 12 and Rakukaja at 13: [Skill IDs](../ids/skills.md).
- An affinity of 50 resists, 125 is weak, 100 is normal. The full list of fields and codes is on
  [NKMBaseTable](../assets/demons/NKMBaseTable.md).
- `talk_type` 10 is the shared "Lady" tone, for what she says after a fusion, on a level-up and in the Demon Haunt.
- The `enemy` table is the same demon as an enemy. You need it only if she can be met or fought.

For numbers that feel right, look at two or three demons of the same level and stay near them.

## Name and profile

Text for the two labels that belong to the slot.

`mira/text.json`:

```json
{ "smtvv.script_message": [
    { "asset": "/Game/Blueprints/Gamedata/BinTable/Common/CharacterName",
      "label": "NotUsed_CHR_NAME_1042",
      "set": { "MessageTextPages": [
        { "$type": "text", "value": { "ja": "ミラ", "default": "Mira" } } ] } },
    { "asset": "/Game/Blueprints/Gamedata/BinTable/Camp/Status/DevilProfile",
      "label": "NotUsed_DEVIL_ID_1042",
      "set": { "MessageTextPages": [
        "A small storm that decided to\nwalk around. She collects lost\nbuttons and gives every one of\nthem a name." ] } } ] }
```

The profile box does not break long lines by itself, so put `\n` where a line should end.

## Portrait and recipe

`mira/lists.json`:

```json
{ "smtvv.tbcr": [
    { "asset": "devil_ui_graphics", "table": "devils", "entry": 1042,
      "set": { "face_id": 499, "portrait": "dev1042" } },
    { "asset": "unite", "table": "special_fusion", "id": "mira-recipe",
      "set": { "sort_id": { "$id": "recipe" }, "ingredients": [59, 158], "result_id": 1042 } } ] }
```

`portrait` is the name of a texture in your pak, `/Game/Design/UI/CharaIcon/Textures/dev1042`.

The recipe is Pixie and Erthys. It has an `id` and no `entry`, which means "add a new record". Its `sort_id` must be a
number no other recipe has, and other mods add recipes too. So here I do let Infinifusion pick:
`{ "$id": "recipe" }` means "a free number, and always the same one". See [New entries](../concepts/new-entries.md).

## Cameras, Demon Haunt and fusion scene

Eight more tables say how a demon stands and is seen in one place each. For all of them I copy Parvati and put the new ID in.

`mira/places.json`:

```json
{ "unreal.data_table": [
    { "asset": "/Game/Blueprints/Camp/Status/StatusCameraSetUpTable",
      "row": "Dev1042_C", "from": "Dev027_C", "set": { "DevilID": 1042 } },
    { "asset": "/Game/Blueprints/Camp/Status/StatusBattleCameraSetUpTable",
      "row": "Dev1042_C", "from": "Dev027_C", "set": { "DevilId": 1042 } },
    { "asset": "/Game/Blueprints/Camp/Status/PartyStatusCameraOffsetTable",
      "row": "1042", "from": "27", "set": { "DevilId": 1042 } },
    { "asset": "/Game/Blueprints/Camp/Status/TalkCameraOffsetTable",
      "row": "1042", "from": "27", "set": { "DevilId": 1042 } },
    { "asset": "/Game/Blueprints/Gamedata/BinTable/Event/EventUnitePosition",
      "row": "1042", "from": "27" },
    { "asset": "/Game/Blueprints/Map/Garden/Tables/GardenDevilParamTable",
      "row": "1042_ミラ", "from": "0027_パールヴァティ", "set": { "DevilID": 1042 } },
    { "asset": "/Game/Blueprints/Map/Garden/Tables/Garden_DevilTalkAreaSizeTable",
      "row": "1042_ミラ", "from": "0027_パールヴァティ", "set": { "m_DevilID": 1042 } },
    { "asset": "/Game/Blueprints/Map/Garden/Tables/Garden_DevilCollisionTable",
      "row": "1042_ミラ", "from": "0027_パールヴァティ", "set": { "m_DevilID": 1042 } } ] }
```

Start with the copies, look at your demon in each place, and then change what is off. What the fields do:

| Where you see it | Page |
| --- | --- |
| Status screens, party screen, talking | [Cameras](../assets/cameras.md) |
| The fusion scene | [Model, lines and fusion scene](../assets/demon-setup.md) |
| The Demon Haunt | [Demon Haunt](../assets/demon-haunt.md) |

## Lines of her own, if you have them

With `talk_type` 10 she talks like many other demons. For her own lines, your pak needs a message asset, here
`DevilMsg_Mira`, and she needs a talk type of her own.

Take `talk_type` out of `stats.json` and add this file:

`mira/lines.json`:

```json
{ "unreal.data_table": [
    { "asset": "/Game/Blueprints/Event/Common/DevilMsgTable",
      "row": { "$id": "talk" },
      "set": { "MsgAsset": "/Game/Blueprints/Gamedata/BinTable/Devil/DevilMsg_Mira.DevilMsg_Mira" } } ],
  "smtvv.tbcr": [
    { "asset": "nkm_base", "table": "base", "entry": 1042,
      "set": { "talk_type": { "$id": "talk" }, "replacement_talk_type": 10 } } ] }
```

Both places say `"talk"`, so both get the same number, whatever it turns out to be.

The catch: a new talk type has lines for the fusion and for level-ups only. In the Demon Haunt the game uses
`replacement_talk_type` instead. Without it, the Haunt shows "No message to display".

## Check it

1. The log: no `left out`, no `Rejected`, and `Applied` for every file.
2. Special Fusion: the recipe is in the list, and the fusion works.
3. After the fusion: the scene looks right, and her line has her name.
4. Compendium: name, profile and portrait.
5. Demon Haunt: she is there, has a good size, and you can talk to her.
6. The status screens and a battle: the cameras show all of her.

Keep a save from before. A save with Mira in it needs the mod, and she needs the same slot.
