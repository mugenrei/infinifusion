# Garden_DevilTalkAreaSizeTable

Sets how large the area is around a demon in the Demon Haunt where you can talk to it.

Asset: `/Game/Blueprints/Map/Garden/Tables/Garden_DevilTalkAreaSizeTable.Garden_DevilTalkAreaSizeTable`  
Row struct: `/Script/Project.GardenTalkArea`

Fields:

- `m_DevilID`: the demon ID
- `m_TalkAreaXYScale`: scale on the ground plane
- `m_TalkAreaZScale`: scale in height

```json
{
  "schema_version": 1,
  "asset_type": "data_table",
  "table": "/Game/Blueprints/Map/Garden/Tables/Garden_DevilTalkAreaSizeTable.Garden_DevilTalkAreaSizeTable",
  "row_struct": "/Script/Project.GardenTalkArea",
  "rows": [
    {
      "row": "1003_ザンニー",
      "fields": {
        "m_DevilID": 1003,
        "m_TalkAreaXYScale": 1.0,
        "m_TalkAreaZScale": 1.2999999523162842
      }
    }
  ]
}
```

Row names look like `<ID>_<name>`.

See also: [Garden_DevilCollisionTable](assets/garden/Garden_DevilCollisionTable.md), [GardenDevilParamTable](assets/garden/GardenDevilParamTable.md), [Data tables](concepts/data-tables.md).
