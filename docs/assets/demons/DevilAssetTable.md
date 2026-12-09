# DevilAssetTable

Tells the game which Blueprint class and display model belong to a demon ID, and how many grid cells the demon takes up. A new demon needs a row here.

Asset: `/Game/Blueprints/Common/AssetTable/DevilAssetTable.DevilAssetTable`  
Row struct: `/Script/Project.DevilAssetTable_Raw`

Fields:

- `ClassAssetID`: soft object, the demon's Blueprint class
- `DMAssetID`: soft object, the demon's display model
- `DevilPostData`: struct with `ValidArea`, `VerticalMax`, `HorizontalMax`, `TallMax` and `PostChip`, the 25 grid cells the demon occupies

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
        "ClassAssetID": {
          "$type": "soft_object",
          "value": "/Game/Blueprints/Character/Devil/Dev1003/Dev1003.Dev1003_C"
        },
        "DMAssetID": {
          "$type": "soft_object",
          "value": "/Game/Blueprints/Character/Devil/Dev1003/DM_dev1003.DM_dev1003"
        },
        "DevilPostData": {
          "ValidArea": 12,
          "VerticalMax": 3,
          "HorizontalMax": 9,
          "TallMax": 294,
          "PostChip": [
            0,
            0,
            0,
            0,
            0,
            0,
            294,
            294,
            294,
            0,
            0,
            294,
            294,
            294,
            0,
            0,
            294,
            294,
            294,
            0,
            0,
            0,
            0,
            0,
            0
          ]
        }
      }
    }
  ]
}
```

The base game has unused rows named `<ID>_リザーブ` (reserve). You give a new demon one of them by setting its fields, as above. This is the row for demon 1003. The Blueprint and model assets themselves come from your pak. See [Add a new demon](cases/new-demon.md).

See also: [EventUnitePosition](assets/demons/EventUnitePosition.md), [DevilMsgTable](assets/demons/DevilMsgTable.md), [Data tables](concepts/data-tables.md).
