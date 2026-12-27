# Model, lines and fusion scene

Three [data tables](../concepts/data-tables.md) that a new demon needs. They say which model belongs to an ID, which message
asset has its lines, and how it stands in the fusion scene. [`smtvv.devil_data`](../cases/new-demon.md) fills the first and the last
for you. The slot 1042 in the examples here is for a mod that does it by hand.

## DevilAssetTable

Which Blueprint and which model belong to a demon.

Asset: `/Game/Blueprints/Common/AssetTable/DevilAssetTable`
Rows: the ID and the name in Japanese, `059_ピクシー`. An empty slot is `1042_リザーブ`. [Demon IDs](../ids/demons.md) has them
all.

| Field | What it is |
| --- | --- |
| `DevilID` | The demon's ID |
| `ClassAssetID` | Its Blueprint class |
| `DMAssetID` | Its model asset, `DM_dev059` for Pixie |
| `PlayerBaseAssetID` | None in the rows I looked at |
| `DevilPostData` | The space it takes up on a grid of 25 cells |

`DevilPostData` is a struct:

| Field | What it is |
| --- | --- |
| `PostChip` | 25 numbers, one for each cell. 0 is a free cell; the others have the demon's height |
| `ValidArea` | How many cells are used |
| `VerticalMax` | How many cells it takes side by side |
| `HorizontalMax` | 4 to 9. I don't know what it counts |
| `TallMax` | The highest number in `PostChip` |

Copy it from a demon of the same size:

```json
{ "unreal.data_table": [
    { "asset": "/Game/Blueprints/Common/AssetTable/DevilAssetTable",
      "row": "1042_リザーブ", "from": "027_パールヴァティ",
      "set": { "DevilID": 1042,
               "ClassAssetID": "/Game/Blueprints/Character/Devil/Dev1042/Dev1042.Dev1042_C",
               "DMAssetID": "/Game/Blueprints/Character/Devil/Dev1042/DM_dev1042.DM_dev1042" } } ] }
```

The Blueprint and the model come from your pak.

## DevilMsgTable

Which message asset has the lines for a talk type: after a fusion, on a level-up and so on.

Asset: `/Game/Blueprints/Event/Common/DevilMsgTable`
Rows: the talk type as text, `"10"`. [Talk types](../ids/talk-types.md) lists them.

| Field | What it is |
| --- | --- |
| `MsgAsset` | The message asset, `DevilMsg_Lady` for 10 |

You need a row here only if your demon has lines of its own. Let Infinifusion pick the number, and give the demon the same `$id`:

```json
{ "unreal.data_table": [
    { "asset": "/Game/Blueprints/Event/Common/DevilMsgTable",
      "row": { "$id": "talk" },
      "set": { "MsgAsset": "/Game/Blueprints/Gamedata/BinTable/Devil/DevilMsg_Mira.DevilMsg_Mira" } } ],
  "smtvv.tbcr": [
    { "asset": "nkm_base", "table": "base", "entry": 1042,
      "set": { "talk_type": { "$id": "talk" }, "replacement_talk_type": 10 } } ] }
```

A new talk type has no lines in the Demon Haunt. There the game uses `replacement_talk_type`, so give it a shared tone, such as
6 (Ijin) or 10 (Lady). Without one, the Haunt shows "No message to display".

## EventUnitePosition

How the demon stands in the fusion scene.

Asset: `/Game/Blueprints/Gamedata/BinTable/Event/EventUnitePosition`
Rows: the demon's ID as text, `"27"`. 281 of them, for the demons that can be fused.

| Field | What it is |
| --- | --- |
| `Size` | A size class, see below |
| `Scale` | Scale of the model |
| `PosY`, `PosZ` | Moves it |
| `Rot` | Turns it |
| `Slide` | 0 for most. I haven't tried it |

The size classes have no real names, only `NewEnumerator` and a number. These are the demons that use them:

| `Size` | Demons | For example |
| --- | --- | --- |
| `NewEnumerator1` | 21 | Pixie, Jack Frost |
| `NewEnumerator2` | 42 | Ishtar, Succubus |
| `NewEnumerator3` | 60 | Khonsu, Cu Chulainn, Parvati |
| `NewEnumerator4` | 68 | Horus, Oberon |
| `NewEnumerator5` | 43 | Surt, Beelzebub |
| `NewEnumerator6` | 47 | Zeus, Odin, Vishnu |

```json
{ "unreal.data_table": [
    { "asset": "/Game/Blueprints/Gamedata/BinTable/Event/EventUnitePosition",
      "row": "1042", "from": "27",
      "set": { "Scale": 1.1, "PosZ": 40 } } ] }
```
