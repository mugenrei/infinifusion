# GardenDevilParamTable

Sets how a demon shows up in the Demon Haunt: its scale, spawn size class and idle animation.

Asset: `/Game/Blueprints/Map/Garden/Tables/GardenDevilParamTable.GardenDevilParamTable`  
Row struct: `/Script/Project.GardenDevilInfo_Truncated`

Fields:

- `DevilID`: the demon ID
- `DevilScale`: scale in the haunt
- `Size`: enum `E_GARDEN_SPAWN_SIZE`, `E_ALL` in my mods
- `Animation`: enum `E_GARDEN_SPAWN_ANIMATION`, `E_STAND` in my mods

```json
{
  "schema_version": 1,
  "asset_type": "data_table",
  "table": "/Game/Blueprints/Map/Garden/Tables/GardenDevilParamTable.GardenDevilParamTable",
  "row_struct": "/Script/Project.GardenDevilInfo_Truncated",
  "rows": [
    {
      "row": "0225_ネコショウグン",
      "fields": {
        "DevilScale": 1
      }
    }
  ]
}
```

Row names look like `<ID>_<name>`, for example `1003_ザンニー`. This example is from my Mash mod: it shrinks Neko Shogun's haunt scale. A new demon sets all four fields, for example `"DevilID": 1000, "DevilScale": 0.98` for Morrigan.

See also: [Garden_DevilTalkAreaSizeTable](assets/garden/Garden_DevilTalkAreaSizeTable.md), [Garden_DevilCollisionTable](assets/garden/Garden_DevilCollisionTable.md), [GardenDevilUniqueMsgTable](assets/garden/GardenDevilUniqueMsgTable.md).
