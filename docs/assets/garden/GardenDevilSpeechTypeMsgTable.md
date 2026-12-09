# GardenDevilSpeechTypeMsgTable

Gives a speech type its Demon Haunt chatter. Each demon has a speech type; its lines come from the message asset in this row.

Asset: `/Game/Blueprints/Map/Garden/Tables/GardenDevilSpeechTypeMsgTable.GardenDevilSpeechTypeMsgTable`  
Row struct: `/Game/Blueprints/Event/Common/DevilMsgStruct.DevilMsgStruct`

Fields:

- `MsgAsset_2_BE129CF040410E30C604E1A9FAB1549C`: soft object, your `GardenSpeechMsg_*` message asset

```json
{
  "schema_version": 1,
  "asset_type": "data_table",
  "table": "/Game/Blueprints/Map/Garden/Tables/GardenDevilSpeechTypeMsgTable.GardenDevilSpeechTypeMsgTable",
  "row_struct": "/Game/Blueprints/Event/Common/DevilMsgStruct.DevilMsgStruct",
  "rows": [
    {
      "row": "94",
      "fields": {
        "MsgAsset_2_BE129CF040410E30C604E1A9FAB1549C": {
          "$type": "soft_object",
          "value": "/Game/Blueprints/Gamedata/BinTable/Garden/SpeechType/GardenSpeechMsg_094_Zanni.GardenSpeechMsg_094_Zanni"
        }
      }
    }
  ]
}
```

The row name is the speech type number. My Zanni mod uses row `94`. The message asset comes from your pak.

See also: [GardenDevilUniqueMsgTable](assets/garden/GardenDevilUniqueMsgTable.md), [DevilMsgTable](assets/demons/DevilMsgTable.md), [Script messages](concepts/script-messages.md).
