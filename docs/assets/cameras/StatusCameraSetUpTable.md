# StatusCameraSetUpTable

Sets where the camera sits and how the demon is lit on the main status screen. Use it when a bigger or smaller demon does not fit the frame.

Asset: `/Game/Blueprints/Camp/Status/StatusCameraSetUpTable.StatusCameraSetUpTable`  
Row struct: `/Game/Blueprints/Camp/Status/ST_StCameraSetUp.ST_StCameraSetUp`

Fields:

- `DevilID_6_FAE519B140DA0756EABB94B12A40963D`: the demon ID
- `pos_20_8B57EFBC4128EF74F26243977FA0A16E`: camera position, X, Y, Z
- `rot_8_D44A797D40EB11429886489DFEF39310`: camera rotation, Pitch, Yaw, Roll
- `spot_intensity_22_23AC367F40CCE7A11E3345B4C091C82E`: spotlight brightness
- `spot_color_15_903A4B8B4EBC7506A8D16790DAF82298`: spotlight colour, R, G, B, A

```json
{
  "schema_version": 1,
  "asset_type": "data_table",
  "table": "/Game/Blueprints/Camp/Status/StatusCameraSetUpTable.StatusCameraSetUpTable",
  "row_struct": "/Game/Blueprints/Camp/Status/ST_StCameraSetUp.ST_StCameraSetUp",
  "rows": [
    {
      "row": "Dev225_C",
      "fields": {
        "pos_20_8B57EFBC4128EF74F26243977FA0A16E": {
          "X": 28.4489994,
          "Y": 407.716003,
          "Z": 56.7140007
        },
        "rot_8_D44A797D40EB11429886489DFEF39310": {
          "Pitch": 0,
          "Yaw": -89.9999924,
          "Roll": 0
        }
      }
    }
  ]
}
```

The row name is the demon's Blueprint class name, `Dev<ID>_C`. This example is from my Mash mod: it moves the camera back for the larger model. For a new demon, set `DevilID` too.

See also: [StatusBattleCameraSetUpTable](assets/cameras/StatusBattleCameraSetUpTable.md), [PartyStatusCameraOffsetTable](assets/cameras/PartyStatusCameraOffsetTable.md), [Resize a demon](cases/resize-a-demon.md).
