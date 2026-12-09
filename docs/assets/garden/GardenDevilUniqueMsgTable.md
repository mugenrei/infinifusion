# GardenDevilUniqueMsgTable

Gives one demon its own Demon Haunt dialogue.

Asset: `/Game/Blueprints/Map/Garden/Tables/GardenDevilUniqueMsgTable.GardenDevilUniqueMsgTable`  
Row struct: `/Game/Blueprints/Event/Common/DevilMsgStruct.DevilMsgStruct`

Fields:

- `MsgAsset_2_BE129CF040410E30C604E1A9FAB1549C`: soft object, your `GardenMsg_*` message asset

```json
{
  "schema_version": 1,
  "asset_type": "data_table",
  "table": "/Game/Blueprints/Map/Garden/Tables/GardenDevilUniqueMsgTable.GardenDevilUniqueMsgTable",
  "row_struct": "/Game/Blueprints/Event/Common/DevilMsgStruct.DevilMsgStruct",
  "rows": [
    {
      "row": "1003_リザーブ",
      "fields": {
        "MsgAsset_2_BE129CF040410E30C604E1A9FAB1549C": {
          "$type": "soft_object",
          "value": "/Game/Blueprints/Gamedata/BinTable/Garden/Unique/GardenMsg_1003_Zanni.GardenMsg_1003_Zanni"
        }
      }
    }
  ]
}
```

The table has reserve rows named `<ID>_リザーブ`. Set the one for your demon ID, as above. The message asset comes from your pak.

See also: [GardenDevilSpeechTypeMsgTable](assets/garden/GardenDevilSpeechTypeMsgTable.md), [GardenDevilParamTable](assets/garden/GardenDevilParamTable.md), [Script messages](concepts/script-messages.md).
