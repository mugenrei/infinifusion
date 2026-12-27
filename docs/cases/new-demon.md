# Adding a new demon

A new demon needs stats, a name, a profile, a portrait, a recipe, cameras, a place in the Demon Haunt and more: about 20 tables
know something about each demon. You don't fill them one by one. You start from a demon the game has, get a copy of it in all of
these tables, and say what is different.

The demon here is Mira. She starts as Jack Frost.

## A demon in one file

`mira/mod.json`:

```json
{ "id": "yourname.mira", "name": "Mira", "version": "0.1.0" }
```

`mira/mira.json`:

```json
{ "smtvv.devil_data": [
    { "name": "yourname_mira",
      "from": 58,
      "title": { "en": "Mira", "ja": "ミラ" },
      "profile": "A small storm that decided to\nwalk around. She collects lost\nbuttons and gives every one of\nthem a name.",
      "set": {
        "level": 11,
        "hp": 64, "mp": 92,
        "stats.strength": 7, "stats.vitality": 9, "stats.magic": 15, "stats.agility": 13, "stats.luck": 11,
        "skills": [31, 97],
        "learned_skills.1.level": 12, "learned_skills.1.skill": 107,
        "learned_skills.2.level": 13, "learned_skills.2.skill": 124,
        "affinities.electric": 50, "affinities.force": 125,
        "skill_potential.electric": 2, "skill_potential.force": -2 },
      "enemy": {
        "level": 11, "hp": 90, "skills": [31, 97],
        "affinities.electric": 50, "affinities.force": 125 },
      "fusion": [59, 158] } ] }
```

That is a whole demon. Start the game, go to Special Fusion, and Pixie and Erthys make her. She still looks like Jack Frost.

- `name` is your name for her, for recipes, battles and scripts. Begin it with something of yours.
- `from` is the number of the demon she starts from: [Demon IDs](../ids/demons.md). Take one that is about as big and moves the way
  you want.
- `set` is what is different when she is yours, `enemy` when you fight her. The game keeps the two apart, so what counts for both,
  such as her affinities, is in both. The fields are on [NKMBaseTable](../assets/demons/NKMBaseTable.md). What you leave out is as
  Jack Frost has it.
- `skills` are Zio and Dia, and she learns Patra at 12 and Rakukaja at 13: [Skill IDs](../ids/skills.md).
- An affinity of 50 resists, 125 is weak, 100 is normal.
- The profile box does not break long lines by itself. Put `\n` where a line should end.

For numbers that feel right, look at two or three demons of the same level and stay near them.

## Her number

Infinifusion finds a free number for her, and it is always the same one, because it is made from your mod's `id` and her `name`. So
don't change these two after a release: a save knows her by that number.

Wherever a demon's number goes, `{ "$id": "yourname_mira" }` is hers. This puts her next to a Pixie into
[battle 71](../assets/battle/EncountData.md), so that you can meet her:

`mira/battle.json`:

```json
{ "smtvv.tbcr": [
    { "asset": "encount_data", "table": "battles", "entry": 71,
      "set": { "enemies": [59, { "$id": "yourname_mira" }] } } ] }
```

It only works in the same mod. In a script it is `infinifusion.id("yourname_mira")`.

There is room for 265 new demons, of all mods together.

## A model of her own

JSON can't make a model. That is a `.pak`, with the Blueprint, the model, the animations, the textures and the portrait. Two lines
tell the game about them:

```json
"figure": "/Game/Blueprints/Character/Devil/Dev1042/Dev1042",
"portrait": "dev1042"
```

`portrait` is the name of a texture in `/Game/Design/UI/CharaIcon/Textures`. The number in these names is yours to choose, and it
does not have to be the demon's. Take one from [the free ones](../ids/demons.md#free-demon-slots), and not the first in the list,
or your files will have the same names as somebody else's.

Leave `CharacterId` in your Blueprint on the demon whose voice she should have.

The cameras are still made for Jack Frost. Look at her on every screen and change what is off, in `tables`:

```json
"tables": {
  "EventUnitePosition": { "Scale": 0.8 },
  "GardenDevilParamTable": { "DevilScale": 0.9 },
  "StatusCameraSetUpTable": { "pos": { "X": 28, "Y": 400, "Z": 56 } } }
```

| Where you see it | Tables and fields |
| --- | --- |
| Status screens, party screen, talking | [Cameras](../assets/cameras.md) |
| The fusion scene | [Model, lines and fusion scene](../assets/demon-setup.md) |
| The Demon Haunt | [Demon Haunt](../assets/demon-haunt.md) |

All the tables it takes: [the other places](../assets/demons/NKMBaseTable.md#the-other-places).

## Lines of her own, if you have them

She talks like Jack Frost. For her own lines, your pak needs a message asset, here `DevilMsg_Mira`, and she needs a talk type of
her own. Put this into `set`:

```json
"talk_type": { "$id": "talk" }, "replacement_talk_type": 10
```

And this file makes the talk type:

`mira/lines.json`:

```json
{ "unreal.data_table": [
    { "asset": "/Game/Blueprints/Event/Common/DevilMsgTable",
      "row": { "$id": "talk" },
      "set": { "MsgAsset": "/Game/Blueprints/Gamedata/BinTable/Devil/DevilMsg_Mira.DevilMsg_Mira" } } ] }
```

Both places say `"talk"`, so both get the same number.

The catch: a new talk type has lines for the fusion and for level-ups only. In the Demon Haunt the game uses
`replacement_talk_type` instead. Without it, the Haunt shows "No message to display".

## Check it

1. The log: no `left out`, no `Rejected`.
2. Special Fusion: the recipe is in the list, and the fusion works.
3. After the fusion: the scene looks right, and her line has her name.
4. Compendium: name, profile and portrait.
5. Demon Haunt: she is there, has a good size, and you can talk to her.
6. The status screens and a battle: the cameras show all of her.

A demon like this one, made from Jack Frost, went through all of these in my game, and a second one with a figure of her own. I have
not heard the voices, and I have not played on for long with her in a save. Keep a save from before.

Things to know:

- Normal fusions never make her, only her recipe does. When you fuse **with** her, she makes what Jack Frost would.
- A save with Mira in it needs the mod.
- If you made a demon by hand before, as this page used to show, it still works. Leave it as it is: its number is in people's saves. If
  you want to move it over, ask for the number you had with `"prefer": 1042`.

Everything else: [a demon of your own](../assets/demons/NKMBaseTable.md#a-demon-of-your-own).
