# Case: adding a whole new demon

This is the big one. My Zanni mod adds Zani as demon 1003: her own model, stats,
name, compendium entry, portrait, special fusion recipe and her own fusion lines.
Morrigan (demon 1000) is built the same way. I'll go through Zanni and point out
where Morrigan differs.

A new demon is two halves:

- **A `.pak`** with everything that's an actual asset: the Blueprint (`Dev1003`),
  the model, animations, textures, the portrait, and her message assets
  (`DevilMsg_Zanni`). JSON can't make these.
- **An Infinifusion mod** that hooks those assets into the game's tables, which
  is what used to need replacing whole tables.

The pak goes in `~mods` like any pak mod. The JSON folder goes in
`~mods\Infinifusion`.

## Where the new demon goes: reserve slots

The game has a lot of unused demon slots: IDs that exist in every table as
placeholders, like `1003_リザーブ` (リザーブ is "reserve") in `DevilAssetTable`
or `NotUsed_CHR_NAME_1003` in `CharacterName`. A new demon fills one of those
slots instead of adding rows everywhere. I use 1003 for Zanni and 1000 for
Morrigan because the IDs are baked into the pak assets (`Dev1003`).

## 1. The model: DevilAssetTable

This tells the game which Blueprint and model belong to demon 1003:

```json
{
  "schema_version": 1,
  "asset_type": "data_table",
  "table": "/Game/Blueprints/Common/AssetTable/DevilAssetTable.DevilAssetTable",
  "row_struct": "/Script/Project.DevilAssetTable_Raw",
  "rows": [
    {
      "row": "1003_リザーブ",
      "fields": {
        "ClassAssetID": { "$type": "soft_object", "value": "/Game/Blueprints/Character/Devil/Dev1003/Dev1003.Dev1003_C" },
        "DMAssetID": { "$type": "soft_object", "value": "/Game/Blueprints/Character/Devil/Dev1003/DM_dev1003.DM_dev1003" }
      }
    }
  ]
}
```

The real file also sets `DevilPostData`, the grid the demon takes up in
the Demon Haunt. See [DevilAssetTable](assets/demons/DevilAssetTable.md).

## 2. Stats, skills, affinities: NKMBaseTable

Demon stats are in the binary table `NKMBaseTable`. Infinifusion knows its fields
by name, so this reads almost like a character sheet (shortened here):

```json
{
  "schema_version": 1,
  "asset_type": "tbcr",
  "asset": "nkm_base",
  "edits": [
    {
      "id": "zanni-base",
      "table": "base",
      "entry": { "index": 1003 },
      "writes": [
        { "property": "name_id", "value": 1003 },
        { "property": "race", "value": 20 },
        { "property": "level", "value": 10 },
        { "property": "is_recruitable", "value": 1 },
        { "property": "hp", "value": 55 },
        { "property": "mp", "value": 93 },
        { "property": "stats.magic", "value": 14 },
        { "property": "skills", "value": [31] },
        { "property": "learned_skills.1.level", "value": 11 },
        { "property": "learned_skills.1.skill", "value": 97 },
        { "property": "unique_skill", "value": 593 },
        { "property": "affinities.ice", "value": 125 },
        { "property": "affinities.electric", "value": 0 },
        { "property": "talk_type", "value": { "$id": "talk" } },
        { "property": "replacement_talk_type", "value": 10 }
      ]
    }
  ]
}
```

`entry.index` is the demon ID. `name_id` points at the `CharacterName` entry
`NotUsed_CHR_NAME_1003`. The whole field list is in
[TBCR records](concepts/tbcr-records.md). Ignore `talk_type` for now, it comes
in step 5.

## 3. Name and profile

Both are game text on the reserve labels, given per language:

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
          { "$type": "text", "value": { "ja": "ザンニー", "en": "Zani", "ko": "젠니", "default": "Zani" } }
        ]
      }
    }
  ]
}
```

The profile is the same thing in `DevilProfile`, label `NotUsed_DEVIL_ID_1003`.
I put line breaks (`\n`) in the profile text where I want them, the way the
game's own profiles have them. See
[Languages](concepts/languages.md).

## 4. Portrait and fusion recipe

The portrait and list sorting are in `DevilUIGraphicsTable`, record 1003:

```json
{ "id": "zanni-ui-graphics", "table": "devils", "entry": { "index": 1003 },
  "writes": [
    { "property": "face_id", "value": 499 },
    { "property": "portrait", "value": "dev1003" },
    { "property": "name_sort_id", "value": 1029 } ] }
```

(inside a `tbcr` patch with `"asset": "devil_ui_graphics"`).

The special fusion recipe is a new record in `UniteTable`. No `entry` means "add a
record at the end":

```json
{
  "schema_version": 1,
  "asset_type": "tbcr",
  "asset": "unite",
  "edits": [
    {
      "id": "zanni-special-recipe",
      "table": "special_fusion",
      "writes": [
        { "property": "sort_id", "value": { "$id": "recipe" } },
        { "property": "ingredients", "value": [59, 45] },
        { "property": "result_id", "value": 1003 }
      ]
    }
  ]
}
```

`ingredients` and `result_id` are demon IDs. `sort_id` is the recipe's place in
the special fusion list, and it has to be unique. If Zanni took 62 and Morrigan
also took 62, one recipe would vanish. `{"$id": "recipe"}` means "give me a free
number". Infinifusion picks one, writes it down in `infinifusion-ids.json` and
gives the same number every time after. See [New entries](concepts/new-entries.md).

## 5. Her own lines: talk types

Every demon has a `talk_type` that picks which set of lines it uses after fusion,
on level-up and so on. Shared tones like 6 (Ijin) or 10 (Lady) are used by many
demons. Zanni has her own lines in `DevilMsg_Zanni` (in her pak), so she needs a
talk type of her own, which means a new row in `DevilMsgTable`:

```json
{
  "schema_version": 1,
  "asset_type": "data_table",
  "table": "/Game/Blueprints/Event/Common/DevilMsgTable.DevilMsgTable",
  "row_struct": "/Game/Blueprints/Event/Common/DevilMsgStruct.DevilMsgStruct",
  "rows": [
    {
      "row": { "$id": "talk" },
      "fields": {
        "MsgAsset_2_BE129CF040410E30C604E1A9FAB1549C": {
          "$type": "soft_object", "value": "/Game/Blueprints/Gamedata/BinTable/Devil/DevilMsg_Zanni.DevilMsg_Zanni"
        }
      }
    }
  ]
}
```

The row name is `{"$id": "talk"}`, and back in step 2 her `talk_type` is also
`{"$id": "talk"}`. Same label, same mod, so they get the same number, whatever it
turns out to be. On my install it's 17; the log says
`$id "talk" is talk_type 17`.

The catch: a new talk type only covers fusion and level-up lines. The Demon Haunt
has no lines for it, so the game falls back to `replacement_talk_type`. That's
why Zanni has `replacement_talk_type: 10`. Without it the Haunt shows "No message
to display."

**Morrigan does it the simple way:** she sets `talk_type: 6` and uses the Ijin
lines. No `DevilMsgTable` row, no `$id`. If you don't have custom lines, do that.

## 6. Cameras, Haunt and fusion cutscene

The rest is the same kind of row work as in [resizing a demon](cases/resize-a-demon.md),
just for demon 1003. Each has its own page:

- Status screens: [StatusCameraSetUpTable](assets/cameras/StatusCameraSetUpTable.md) and
  [StatusBattleCameraSetUpTable](assets/cameras/StatusBattleCameraSetUpTable.md) (row `Dev1003_C`)
- Party and talk cameras: [PartyStatusCameraOffsetTable](assets/cameras/PartyStatusCameraOffsetTable.md),
  [TalkCameraOffsetTable](assets/cameras/TalkCameraOffsetTable.md) (row `1003`)
- Fusion cutscene placement: [EventUnitePosition](assets/demons/EventUnitePosition.md)
- Demon Haunt: [GardenDevilParamTable](assets/garden/GardenDevilParamTable.md),
  [Garden_DevilTalkAreaSizeTable](assets/garden/Garden_DevilTalkAreaSizeTable.md),
  [Garden_DevilCollisionTable](assets/garden/Garden_DevilCollisionTable.md),
  [GardenDevilUniqueMsgTable](assets/garden/GardenDevilUniqueMsgTable.md),
  [GardenDevilSpeechTypeMsgTable](assets/garden/GardenDevilSpeechTypeMsgTable.md)

## The manifest

```json
{
  "schema_version": 1,
  "id": "com.mugenrei.zanni",
  "name": "Zanni",
  "priority": 200,
  "patches": [
    "devil-asset-rows.json", "devil-message-rows.json", "devil-ui-graphics.json",
    "special-fusion.json", "nkm-base.json", "name.json", "profile.json",
    "party-camera.json", "talk-camera.json", "status-battle-camera-rows.json",
    "status-camera-rows.json", "event-unite-position-rows.json",
    "garden-param-rows.json", "garden-talk-area-rows.json",
    "garden-unique-message-rows.json", "garden-speech-type-message-rows.json",
    "garden-collision-rows.json"
  ]
}
```

One file per table is how I like it. You can put several tables' changes in one
file per asset type too; it makes no difference to the game.

## Testing it

1. Start the game and check the log: no `left out` line, and an `Applied` line for each table.
2. Special Fusion: the recipe is listed and the fusion works.
3. After fusing, her fusion line plays with her name.
4. Compendium: name, profile, portrait.
5. Demon Haunt: she's there, the right size, and talking to her shows the replacement tone's lines.
6. Battle and status screens: cameras frame her right.

Don't save during tests unless you want her in your save.
