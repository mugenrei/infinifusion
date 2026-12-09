# Garden_DevilCollisionTable

Sets the collision shape of a demon in the Demon Haunt, so you cannot walk through it.

Asset: `/Game/Blueprints/Map/Garden/Tables/Garden_DevilCollisionTable.Garden_DevilCollisionTable`  
Row struct: `/Script/Project.GardenTalkCollision`

Fields:

- `m_DevilID`: the demon ID
- `m_CollisionHalfHeight`: half height
- `m_CollisionRadius`: radius
- `m_CollisionLocationZ`: Z offset

```json
{
  "schema_version": 1,
  "asset_type": "data_table",
  "table": "/Game/Blueprints/Map/Garden/Tables/Garden_DevilCollisionTable.Garden_DevilCollisionTable",
  "row_struct": "/Script/Project.GardenTalkCollision",
  "rows": [
    {
      "row": "1003_ザンニー",
      "fields": {
        "m_DevilID": 1003,
        "m_CollisionHalfHeight": 0.0,
        "m_CollisionRadius": 0.0,
        "m_CollisionLocationZ": -300.0
      }
    }
  ]
}
```

Row names look like `<ID>_<name>`. These are the values my Zanni mod uses.

See also: [Garden_DevilTalkAreaSizeTable](assets/garden/Garden_DevilTalkAreaSizeTable.md), [GardenDevilParamTable](assets/garden/GardenDevilParamTable.md), [Data tables](concepts/data-tables.md).
