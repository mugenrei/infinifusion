# EventUnitePosition

Places the demon in the fusion cutscene: size class, scale, position and turn. Touch it when a big or small demon clips or floats there.

Asset: `/Game/Blueprints/Gamedata/BinTable/Event/EventUnitePosition.EventUnitePosition`  
Row struct: `/Game/Blueprints/Event/Common/EventUnitePositionTable.EventUnitePositionTable`

Fields:

- `Size_14_C13FF7E94CE8A4742AC9D5A5A542F93A`: enum `E_EVENT_UNITE_DEVIL_SIZE`
- `Scale_8_01607B0C4ADEA0DB98654F8D06FDF068`: model scale
- `PosY_11_06B494C043A4FFBE3AC9EC9B22206B32`: position, Y
- `PosZ_13_7EAFC03C4811A80062A05F84CDD151C8`: position, Z
- `Rot_20_F98A3DDC4DC5BF0ACA436981E5C9E18F`: rotation
- `Slide_21_15E6FEDB4A1A62B62D58918DAF4B83DC`: slide

```json
{
  "schema_version": 1,
  "asset_type": "data_table",
  "table": "/Game/Blueprints/Gamedata/BinTable/Event/EventUnitePosition.EventUnitePosition",
  "row_struct": "/Game/Blueprints/Event/Common/EventUnitePositionTable.EventUnitePositionTable",
  "rows": [
    {
      "row": "1003",
      "fields": {
        "Size_14_C13FF7E94CE8A4742AC9D5A5A542F93A": {
          "$type": "enum",
          "value": "E_EVENT_UNITE_DEVIL_SIZE::NewEnumerator6"
        },
        "Scale_8_01607B0C4ADEA0DB98654F8D06FDF068": 1.0,
        "PosY_11_06B494C043A4FFBE3AC9EC9B22206B32": -30,
        "PosZ_13_7EAFC03C4811A80062A05F84CDD151C8": 30,
        "Rot_20_F98A3DDC4DC5BF0ACA436981E5C9E18F": 0.0,
        "Slide_21_15E6FEDB4A1A62B62D58918DAF4B83DC": 0
      }
    }
  ]
}
```

The row name is the demon ID as a string. The size enum values are named `NewEnumerator<n>`, so check what the game uses for a demon of similar size and copy it.

See also: [DevilAssetTable](assets/demons/DevilAssetTable.md), [Resize a demon](cases/resize-a-demon.md), [Data tables](concepts/data-tables.md).
