# Demon Haunt

The game's name for the Demon Haunt is "garden", and its tables are in `/Game/Blueprints/Map/Garden/Tables/`. Five of them
are about how a demon looks, stands and talks there. All are [data tables](../concepts/data-tables.md).

| You want to change | Table |
| --- | --- |
| Its size and how it stands | [GardenDevilParamTable](#gardendevilparamtable) |
| How close you must be to talk | [Garden_DevilTalkAreaSizeTable](#garden_deviltalkareasizetable) |
| Where you bump into it | [Garden_DevilCollisionTable](#garden_devilcollisiontable) |
| Its own dialogue | [GardenDevilUniqueMsgTable](#gardendeviluniquemsgtable) |
| The chatter of a talk type | [GardenDevilSpeechTypeMsgTable](#gardendevilspeechtypemsgtable) |

What makes a demon want to talk there, and what the talk gives, is in [the rules of the Demon Haunt](../game/rules/demon-haunt.md).

The rows are named with four digits and the name in Japanese, `0059_ピクシー`. The first three tables have 287 rows and none
for the free slots, so a new demon needs a new row in each. [`smtvv.devil_data`](../cases/new-demon.md) makes them for you. The free camera there is a Blueprint:
[the free camera](../cases/freecam.md).

## GardenDevilParamTable

| Field | What it is |
| --- | --- |
| `DevilID` | The demon's ID |
| `DevilScale` | Its scale in the Haunt. Pixie and Neko Shogun have 1.28 |
| `Size` | `E_SMALL` (106 demons) or `E_ALL` (181) |
| `Animation` | `E_STAND` (268 demons) or `E_CHAIR` (19, such as Jack Frost and Lilim) |

```json
{ "unreal.data_table": [
    { "asset": "/Game/Blueprints/Map/Garden/Tables/GardenDevilParamTable",
      "row": "0225_ネコショウグン", "set": { "DevilScale": 1 } },
    { "asset": "/Game/Blueprints/Map/Garden/Tables/GardenDevilParamTable",
      "row": "1042_ミラ", "from": "0027_パールヴァティ",
      "set": { "DevilID": 1042, "DevilScale": 1.0 } } ] }
```

The first makes Neko Shogun smaller. The second is a new row for a new demon.

## Garden_DevilTalkAreaSizeTable

The area around the demon in which you can talk to it.

| Field | What it is |
| --- | --- |
| `m_DevilID` | The demon's ID |
| `m_TalkAreaXYScale` | Its size on the ground. 1 for Pixie |
| `m_TalkAreaZScale` | Its height. 1 for Pixie |

```json
{ "unreal.data_table": [
    { "asset": "/Game/Blueprints/Map/Garden/Tables/Garden_DevilTalkAreaSizeTable",
      "row": "1042_ミラ", "from": "0027_パールヴァティ",
      "set": { "m_DevilID": 1042, "m_TalkAreaZScale": 1.3 } } ] }
```

## Garden_DevilCollisionTable

The capsule you can't walk through.

| Field | What it is | Pixie |
| --- | --- | --- |
| `m_DevilID` | The demon's ID | 59 |
| `m_CollisionHalfHeight` | Half of its height | 100 |
| `m_CollisionRadius` | How thick it is | 50 |
| `m_CollisionLocationZ` | How far up it sits | 20 |

```json
{ "unreal.data_table": [
    { "asset": "/Game/Blueprints/Map/Garden/Tables/Garden_DevilCollisionTable",
      "row": "1042_ミラ", "from": "0027_パールヴァティ",
      "set": { "m_DevilID": 1042, "m_CollisionRadius": 40 } } ] }
```

## GardenDevilUniqueMsgTable

Dialogue that only this demon has. Here all 1201 IDs have a row, and an empty slot is `1042_リザーブ`. 292 of the rows have a message
asset.

| Field | What it is |
| --- | --- |
| `MsgAsset` | The message asset, `GardenMsg_0059_Pixie` for Pixie |

```json
{ "unreal.data_table": [
    { "asset": "/Game/Blueprints/Map/Garden/Tables/GardenDevilUniqueMsgTable",
      "row": "1042_リザーブ",
      "set": { "MsgAsset": "/Game/Blueprints/Gamedata/BinTable/Garden/Unique/GardenMsg_1042_Mira.GardenMsg_1042_Mira" } } ] }
```

The message asset comes from your pak.

## GardenDevilSpeechTypeMsgTable

The chatter for a whole talk type. The rows are the talk type as text, `"93"`.

| Field | What it is |
| --- | --- |
| `MsgAsset` | The message asset, `GardenSpeechMsg_093_Anansi` for 93 |

A demon that got a talk type of its own with [`$id`](../concepts/new-entries.md) can have a row here with the same `$id`. The number is
picked in `DevilMsgTable`, so that one must be in the mod too:

```json
{ "unreal.data_table": [
    { "asset": "/Game/Blueprints/Event/Common/DevilMsgTable",
      "row": { "$id": "talk" },
      "set": { "MsgAsset": "/Game/Blueprints/Gamedata/BinTable/Devil/DevilMsg_Mira.DevilMsg_Mira" } },
    { "asset": "/Game/Blueprints/Map/Garden/Tables/GardenDevilSpeechTypeMsgTable",
      "row": { "$id": "talk" },
      "set": { "MsgAsset": "/Game/Blueprints/Gamedata/BinTable/Garden/SpeechType/GardenSpeechMsg_Mira.GardenSpeechMsg_Mira" } } ] }
```

I haven't got a new talk type to speak in the Haunt with this row alone. Give the demon a `replacement_talk_type` in any case:
[NKMBaseTable](demons/NKMBaseTable.md#talk-types).
