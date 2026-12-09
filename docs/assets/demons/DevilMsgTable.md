# DevilMsgTable

Links a talk type to the message asset with the demon's fusion and level-up lines. A demon with its own lines needs its own row.

Asset: `/Game/Blueprints/Event/Common/DevilMsgTable.DevilMsgTable`  
Row struct: `/Game/Blueprints/Event/Common/DevilMsgStruct.DevilMsgStruct`

Fields:

- `MsgAsset_2_BE129CF040410E30C604E1A9FAB1549C`: soft object, your `DevilMsg_*` message asset

```json
{
  "schema_version": 1,
  "asset_type": "data_table",
  "table": "/Game/Blueprints/Event/Common/DevilMsgTable.DevilMsgTable",
  "row_struct": "/Game/Blueprints/Event/Common/DevilMsgStruct.DevilMsgStruct",
  "rows": [
    {
      "row": {
        "$id": "talk"
      },
      "fields": {
        "MsgAsset_2_BE129CF040410E30C604E1A9FAB1549C": {
          "$type": "soft_object",
          "value": "/Game/Blueprints/Gamedata/BinTable/Devil/DevilMsg_Zanni.DevilMsg_Zanni"
        }
      }
    }
  ]
}
```

The row name is `{"$id": "talk"}`, not a number. Infinifusion picks a free talk type and the demon's NKM record uses the same label in its `writes`:

```json
[
  {"property": "talk_type", "value": {"$id": "talk"}},
  {"property": "replacement_talk_type", "value": 10}
]
```

A new talk type only gives fusion and level-up lines. The Demon Haunt has none for it, so the game falls back to `replacement_talk_type`. Set that to a shared tone, for example 6 (Ijin) or 10 (Lady), or the haunt shows "No message to display". Details in [New entries](concepts/new-entries.md).

See also: [DevilAssetTable](assets/demons/DevilAssetTable.md), [GardenDevilUniqueMsgTable](assets/garden/GardenDevilUniqueMsgTable.md), [Script messages](concepts/script-messages.md).
