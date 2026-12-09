# StatusBattleCameraSetUpTable

Sets the camera for a demon in the status screen you open during battle.

Asset: `/Game/Blueprints/Camp/Status/StatusBattleCameraSetUpTable.StatusBattleCameraSetUpTable`  
Row struct: `/Game/Blueprints/Camp/Status/ST_StBattleCameraSetUp.ST_StBattleCameraSetUp`

Fields:

- `DevilId_9_8C0340A64A890D9C2F1AAFBB1B4A9E38`: the demon ID
- `CAM_Talk_2_7F63F6B94ADF92264876418CFE5FB4C8`: camera position, a vector with X, Y, Z
- `EyeOffset_4_7730D0344689F4A22CD70795324E94DD`: eye offset vector
- `LookOffset_6_A86A184B49612156E02A419BF78C2D57`: look-at offset vector
- `CameraScale_12_0BAFB56A4B776DC086D8DAA38E50A625`: camera scale

```json
{
  "schema_version": 1,
  "asset_type": "data_table",
  "table": "/Game/Blueprints/Camp/Status/StatusBattleCameraSetUpTable.StatusBattleCameraSetUpTable",
  "row_struct": "/Game/Blueprints/Camp/Status/ST_StBattleCameraSetUp.ST_StBattleCameraSetUp",
  "rows": [
    {
      "row": "Dev1003_C",
      "fields": {
        "DevilId_9_8C0340A64A890D9C2F1AAFBB1B4A9E38": 1003,
        "CAM_Talk_2_7F63F6B94ADF92264876418CFE5FB4C8": {
          "X": 5.0,
          "Y": 0.0,
          "Z": 153.0
        },
        "EyeOffset_4_7730D0344689F4A22CD70795324E94DD": {
          "X": 0.0,
          "Y": 0.0,
          "Z": 0.0
        },
        "LookOffset_6_A86A184B49612156E02A419BF78C2D57": {
          "X": 0.0,
          "Y": 0.0,
          "Z": 0.0
        },
        "CameraScale_12_0BAFB56A4B776DC086D8DAA38E50A625": 1.0
      }
    }
  ]
}
```

The row name is the demon's Blueprint class name, `Dev<ID>_C`. A vector field takes the whole `{X, Y, Z}` value; you cannot change just one axis.

See also: [StatusCameraSetUpTable](assets/cameras/StatusCameraSetUpTable.md), [PartyStatusCameraOffsetTable](assets/cameras/PartyStatusCameraOffsetTable.md), [Data tables](concepts/data-tables.md).
