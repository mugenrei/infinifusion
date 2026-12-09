# Case: resizing a demon and fixing its cameras

Mash's model replaces Neko Shogun, but Neko Shogun is a tiny cat and Mash is a
nice girl! The game scales Neko Shogun up a bit, frames it with cameras made for a
cat, and uses a short attack reach. So the Mash mod fixes four things. None of
them are in the same place, which is pretty typical for SMT V.

## 1. Scale and attack reach (Blueprint component)

Each demon has a Blueprint, `Dev225` for Neko Shogun, with a `CharaParam`
component holding its scale, battle camera size and attack settings. This edits
the component's template, so every Neko Shogun the game spawns afterwards gets
the new values:

```json
{
  "schema_version": 1,
  "asset_type": "blueprint_properties",
  "object": "/Game/Blueprints/Character/Devil/Dev225/Dev225.Dev225_C",
  "selector": "component:CharaParam",
  "class": "/Script/Project.CharaParamComponent",
  "edits": [
    { "property": "m_NkmScale", "value": 1.0 },
    { "property": "m_AttackReach", "value": 250 },
    { "property": "m_AttackHitStampType", "value": "E_SKILL_HIT_STAMP_TYPE::E_SKILL_HIT_STAMP_TYPE_SLASH" },
    {
      "property": "m_BattleCamCategory",
      "value": { "$type": "localized_text", "namespace": "", "key": "A107B06544F2BCF12C4DBE813F2FA8B2", "source": "M" }
    }
  ]
}
```

- `object` is the Blueprint class (note the `_C` at the end).
- `selector: "component:CharaParam"` picks the component by name.
- `class` is a safety check: if the thing found isn't a `CharaParamComponent`, nothing is written.
- Enums are plain strings in the `Type::Value` form.
- `m_BattleCamCategory` is a text value. To switch it from S to M I reused the
  game's own "M" text, key and all, which I copied from another demon in FModel.

Demons already standing in the world keep their old values; new spawns get the
new ones. When in doubt, change area or restart. See [Blueprint properties](concepts/blueprint-properties.md).

## 2. Demon Haunt scale (data table)

The Demon Haunt has its own scale per demon in `GardenDevilParamTable`:

```json
{
  "schema_version": 1,
  "asset_type": "data_table",
  "table": "/Game/Blueprints/Map/Garden/Tables/GardenDevilParamTable.GardenDevilParamTable",
  "row_struct": "/Script/Project.GardenDevilInfo_Truncated",
  "rows": [
    { "row": "0225_ネコショウグン", "fields": { "DevilScale": 1 } }
  ]
}
```

Yes, the row names are in Japanese. Copy them from FModel.

## 3. Status screen cameras (data tables)

The camp status screen and the battle status screen each have a camera table,
keyed by the Blueprint class name (`Dev225_C`). Mash is taller than the cat, so
the camera moves up and back:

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
        "pos_20_8B57EFBC4128EF74F26243977FA0A16E": { "X": 28.4489994, "Y": 407.716003, "Z": 56.7140007 }
      }
    }
  ]
}
```

A struct field like `pos` is always given whole, X, Y and Z together. You can't
write just `pos.Z` in a data table.

The battle one, `StatusBattleCameraSetUpTable`, works the same way. See the
[camera table pages](assets/cameras/StatusCameraSetUpTable.md) for what each
field moves.

## How I find good numbers

Honestly: trial and error with the game open. Change a value, save, press F6,
reopen the status screen and look. If a change doesn't show, change area or
restart, since the game may have kept its own copy.
