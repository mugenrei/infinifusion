# The camera's settings for each map

`smtvv.camera_settings_data`, the game's `BPL_CameraSettingsData`.

| Function | What it does |
| --- | --- |
| [`GetCameraPresetData`](#getcamerapresetdata) | Gives a map's camera settings: how far away and how high it is for each of the player's choices, how fast it follows. |

### GetCameraPresetData

Gives a map's camera settings: how far away and how high it is for each of the player's choices, how fast it follows.

```lua
smtvv.camera_settings_data.GetCameraPresetData(mapId: integer) -> CameraMapData: CameraMapData
```

| Takes | Type | |
| --- | --- | --- |
| `mapId` | integer | the map's number, such as 60 (Minato) or 61 |

**Gives** `CameraMapData` ([CameraMapData](structs.md#cameramapdata))

In the game: `GetCameraPresetData(60)` gave `{MapPreset = {m_CameraHeight = 45, m_CameraRadius = 30, m_CameraTraceSpeed = 10, …` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `PlayerBase`, `ProjectPlayerCameraManager`.

*From the game's own Blueprints that use it. Seen in the running game.*
