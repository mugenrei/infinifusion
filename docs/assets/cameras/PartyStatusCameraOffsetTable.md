# PartyStatusCameraOffsetTable

Moves the camera for each party member in the Party Status screen. Touch it when your demon is cropped or too far away there.

Asset: `/Game/Blueprints/Camp/Status/PartyStatusCameraOffsetTable.PartyStatusCameraOffsetTable`  
Row struct: `/Game/Blueprints/Camp/Status/ST_TalkCameraOffset.ST_TalkCameraOffset`

Fields:

- `EyeOffset_X_18_7730D0344689F4A22CD70795324E94DD`: camera eye offset, X
- `EyeOffset_Y_20_A86A184B49612156E02A419BF78C2D57`: camera eye offset, Y
- `EyeOffset_Z_21_620A3F37476072D48B6531B4FF332616`: camera eye offset, Z
- `LookOffset_Y_23_DD3F46574885E6F8CB0F849B06DBFB91`: look-at offset, Y
- `LookOffset_Z_24_587AD18940879791E8A3919C4CAD1B23`: look-at offset, Z

```json
{
  "schema_version": 1,
  "asset_type": "data_table",
  "table": "/Game/Blueprints/Camp/Status/PartyStatusCameraOffsetTable.PartyStatusCameraOffsetTable",
  "row_struct": "/Game/Blueprints/Camp/Status/ST_TalkCameraOffset.ST_TalkCameraOffset",
  "rows": [
    {
      "row": "1003",
      "fields": {
        "EyeOffset_X_18_7730D0344689F4A22CD70795324E94DD": 20.0,
        "EyeOffset_Y_20_A86A184B49612156E02A419BF78C2D57": -10.0,
        "EyeOffset_Z_21_620A3F37476072D48B6531B4FF332616": -70.0,
        "LookOffset_Y_23_DD3F46574885E6F8CB0F849B06DBFB91": 10.0,
        "LookOffset_Z_24_587AD18940879791E8A3919C4CAD1B23": -40.0
      }
    }
  ]
}
```

The row name is the demon ID as a string. You only need to list the fields you want to change. This is the same row struct as TalkCameraOffsetTable.

See also: [TalkCameraOffsetTable](assets/cameras/TalkCameraOffsetTable.md), [StatusCameraSetUpTable](assets/cameras/StatusCameraSetUpTable.md), [Data tables](concepts/data-tables.md).
