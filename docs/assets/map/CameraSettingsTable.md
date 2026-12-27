# CameraSettingsTable

The camera while you walk on a map: how far away it is, how wide it sees, how high it is, and how far it turns up and down. It is a [binary table](../../concepts/tbcr-records.md), so the service is `smtvv.tbcr`.

`"asset": "camera_settings"` (the full path is `/Game/Blueprints/Gamedata/BinTable/Map/CameraSettingsTable`), with three tables:

| `table` | One entry is | Entries |
| --- | --- | ---: |
| `map_presets` | the camera on one kind of map | 7 |
| `player_presets` | how far it turns, for who is played | 2 |
| `maps` | which of these a map has | 57 |

See wider on every map, with the usual camera:

```json
{ "smtvv.tbcr": [
    { "asset": "camera_settings", "table": "map_presets", "entry": "all", "set": { "standard.fov": 80 } } ] }
```

The game reads this table once, when it starts, so a change counts from the next start.

## Table `map_presets`

`entry` is the kind of map, 0 to 6.

| Field | Type | What it does | In the game |
| --- | --- | --- | --- |
| `map_type` | u8, one of the names below | Which kind of map the entry is for | each once |
| `height` | i32 | How high above the player it looks, in centimetres | 45 in all |
| `radius` | i32 | How much room it keeps to walls, in centimetres | 10 or 30 |
| `trace_speed` | i32 | How fast it follows; 0 at once | 0, 10 or 20 |
| `narrow.distance`, `standard.distance`, `wide.distance` | i32 | How far away it is, in centimetres | 175 to 700 |
| `narrow.fov`, `standard.fov`, `wide.fov` | i32 | How wide it sees, in degrees across a 16:9 picture; a wider window sees more | 55 to 75 |
| `narrow.root_height`, `standard.root_height`, `wide.root_height` | i32 | How high its arm begins, in centimetres | 20 to 90 |

`narrow`, `standard` and `wide` are the three cameras the player has in the game's options.

| `entry` | `map_type` | Maps | `narrow` | `standard` | `wide` |
| ---: | --- | --- | --- | --- | --- |
| 0 | `E_DEFAULT` | none | 175 cm, 72° | 300 cm, 70° | 425 cm, 68° |
| 1 | `E_DAATH` | 60 to 64, the large maps | 460 cm, 55° | 580 cm, 60° | 600 cm, 70° |
| 2 | `E_DUNGEON` | 16, 17, 35, 36, 38, 88, 94, 96 to 98, 103, 107, 114, 203 | 460 cm, 55° | 650 cm, 60° | 700 cm, 65° |
| 3 | `E_TOKYO` | 28 in `maps`, among them 31, 50, 80 and 81, and every map that is not there | 175 cm, 72° | 300 cm, 70° | 425 cm, 68° |
| 4 | `E_SP_AREA1` | 82, 83, 85 | 175 cm, 72° | 300 cm, 70° | 425 cm, 68° |
| 5 | `E_SP_AREA2` | 30, 92, 101 | 200 cm, 75° | 400 cm, 70° | 550 cm, 65° |
| 6 | `E_SP_AREA3` | 115 to 118 | 175 cm, 72° | 240 cm, 70° | 300 cm, 70° |

## Table `player_presets`

| Field | Type | What it does | In the game |
| --- | --- | --- | --- |
| `player_type` | u8 | `E_NAHOBINO`, or `E_SYONEN`, the boy he was | each once |
| `min_pitch` | i32 | The lowest angle, in degrees | -60 and -20 |
| `max_pitch` | i32 | The highest angle, in degrees | 70 and 5 |

## Table `maps`

| Field | Type | What it does |
| --- | --- | --- |
| `map_id` | i32 | The map's number. What 0 has counts for every map that is not in the table |
| `map_type` | u8 | The kind of map, a name from above |
| `player_type` | u8 | Who is played there |

One map with a camera of its own: a new kind of map, with a number the game does not use, and the map's entry points at it. Here map 62 starts from what the large maps have:

```json
{ "smtvv.tbcr": [
    { "asset": "camera_settings", "table": "map_presets", "id": "my-camera", "from": 1, "set": { "map_type": 7, "standard.fov": 45 } },
    { "asset": "camera_settings", "table": "maps", "entry": "all", "where": { "map_id": 62 }, "set": { "map_type": 7 } } ] }
```

Lua asks for what a map has with [`smtvv.camera_settings_data.GetCameraPresetData`](../../game/camera_settings_data.md).

`/Game/Blueprints/Character/Base/PlayerCameraInitParamTbl`, a data table with fields such as `Camera_FOV`, is a leftover: only the game's debug menu reads it, and a change there shows nowhere.
