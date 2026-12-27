# Cameras

Four [data tables](../concepts/data-tables.md) decide where the camera stands on the screens that show a demon. The one for walking
around is a binary table with a page of its own.

| You look at | Table |
| --- | --- |
| The map, while you walk | [CameraSettingsTable](map/CameraSettingsTable.md) |
| The status screen in the camp menu | [StatusCameraSetUpTable](#statuscamerasetuptable) |
| The status screen in battle | [StatusBattleCameraSetUpTable](#statusbattlecamerasetuptable) |
| The party screen | [PartyStatusCameraOffsetTable](#partystatuscameraoffsettable) |
| A demon you talk to | [TalkCameraOffsetTable](#talkcameraoffsettable) |

To find good numbers, change one, save, close the screen and open it again. A [new demon](../cases/new-demon.md) starts with the
rows of the demon it is made from; what you change goes into its `tables`.

> [!WARNING]
> There is also `/Game/Blueprints/Character/Base/PlayerCameraInitParamTbl`, with fields such as `Camera_FOV`. This page used to
> tell you to change it. That does nothing: only the game's debug menu reads it. I'm sorry if you lost an evening to it.

## StatusCameraSetUpTable

Where the camera stands and how the demon is lit, on the status screen in the camp menu.

Asset: `/Game/Blueprints/Camp/Status/StatusCameraSetUpTable`
Rows: the demon's Blueprint class, `Dev225_C`. 335 of them.

| Field | What it is |
| --- | --- |
| `DevilID` | The demon's ID |
| `pos` | Where the camera is: `X`, `Y`, `Z`. A bigger `Y` is further away |
| `rot` | Where it looks: `Pitch`, `Yaw`, `Roll` |
| `spot_intensity` | How bright the spotlight should be. 5 for Pixie, 15 for Parvati. I put 200 where 20 was and saw no difference |
| `spot_color` | Its color: `R`, `G`, `B`, `A`, each from 0 to 1 |

My Mash mod moves the camera back, because Mash is taller than Neko Shogun:

```json
{ "unreal.data_table": [
    { "asset": "/Game/Blueprints/Camp/Status/StatusCameraSetUpTable",
      "row": "Dev225_C",
      "set": { "pos": { "X": 28.45, "Y": 407.72, "Z": 56.71 } } } ] }
```

## StatusBattleCameraSetUpTable

The same for the status screen you open in battle.

Asset: `/Game/Blueprints/Camp/Status/StatusBattleCameraSetUpTable`
Rows: the demon's Blueprint class, `Dev225_C`. 335 of them.

| Field | What it is |
| --- | --- |
| `DevilId` | The demon's ID |
| `CAM_Talk` | Where the camera is: `X`, `Y`, `Z` |
| `EyeOffset` | Moves the camera: `X`, `Y`, `Z` |
| `LookOffset` | Moves the point it looks at: `X`, `Y`, `Z` |
| `CameraScale` | A scale for the camera. About 1 |

```json
{ "unreal.data_table": [
    { "asset": "/Game/Blueprints/Camp/Status/StatusBattleCameraSetUpTable",
      "row": "Dev1042_C", "from": "Dev027_C",
      "set": { "DevilId": 1042, "CAM_Talk": { "Z": 160 } } } ] }
```

## PartyStatusCameraOffsetTable

Moves the camera for each member on the party screen. Use it when your demon is cut off or too far away there.

Asset: `/Game/Blueprints/Camp/Status/PartyStatusCameraOffsetTable`
Rows: the demon's ID as text, `"1042"`. All 1201 IDs have one.

| Field | What it is |
| --- | --- |
| `DevilId` | The demon's ID |
| `EyeOffset_X`, `EyeOffset_Y`, `EyeOffset_Z` | Moves the camera |
| `LookOffset_X`, `LookOffset_Y`, `LookOffset_Z` | Moves the point it looks at |
| `DyingOffset_X`, `DyingOffset_Y`, `DyingOffset_Z` | 0 in the rows I looked at. I haven't tried it |

```json
{ "unreal.data_table": [
    { "asset": "/Game/Blueprints/Camp/Status/PartyStatusCameraOffsetTable",
      "row": "1042",
      "set": { "EyeOffset_X": 20, "EyeOffset_Y": -10, "EyeOffset_Z": -70,
               "LookOffset_Y": 10, "LookOffset_Z": -40 } } ] }
```

## TalkCameraOffsetTable

Moves the camera while you talk to a demon. Same rows and fields as the party screen's table.

Asset: `/Game/Blueprints/Camp/Status/TalkCameraOffsetTable`
Rows: the demon's ID as text, `"1042"`. All 1201 IDs have one.

```json
{ "unreal.data_table": [
    { "asset": "/Game/Blueprints/Camp/Status/TalkCameraOffsetTable",
      "row": "1042",
      "set": { "EyeOffset_X": -10, "EyeOffset_Z": -70, "LookOffset_Y": 10, "LookOffset_Z": -30 } } ] }
```
