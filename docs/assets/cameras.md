# Cameras

Five [data tables](../concepts/data-tables.md) decide where the camera stands. One is for walking around, four are for the
screens that show a demon.

| You look at | Table |
| --- | --- |
| The field, while you walk | [PlayerCameraInitParamTbl](#playercamerainitparamtbl) |
| The status screen in the camp menu | [StatusCameraSetUpTable](#statuscamerasetuptable) |
| The status screen in battle | [StatusBattleCameraSetUpTable](#statusbattlecamerasetuptable) |
| The party screen | [PartyStatusCameraOffsetTable](#partystatuscameraoffsettable) |
| A demon you talk to | [TalkCameraOffsetTable](#talkcameraoffsettable) |

To find good numbers, change one, save, close the screen and open it again. For a new demon, copy the row of one that is
about as big, and start from there.

## PlayerCameraInitParamTbl

The camera behind the Nahobino.

Asset: `/Game/Blueprints/Character/Base/PlayerCameraInitParamTbl`

The table has two rows, `NewRow` and `NewRow_`. I haven't worked out when the game reads which, so I change both.

| Field | What it is | `NewRow` | `NewRow_` |
| --- | --- | --- | --- |
| `Camera_Length` | Distance in the field | 600 | 450 |
| `Camera_FOV` | Field of view in the field | 60 | 65 |
| `Root_Height` | Height of the point it turns around | 65 | 90 |
| `Tokyo_CameraLength`, `Tokyo_FOV`, `Tokyo_Root_Height` | The same in Tokyo | 300, 70, 35 | 450, 50, 90 |
| `Dungeon_CameraLength`, `Dungeon_FOV`, `Dungeon_RootHeight` | The same in dungeons | 600, 60, 65 | 1000, 50, 450 |

What they are is what their names say; I have not measured each one. There are more fields for dashing (`Dush_...`), attacking and sliding.
FModel shows them all.

A wider view, further back:

```json
{ "unreal.data_table": [
    { "asset": "/Game/Blueprints/Character/Base/PlayerCameraInitParamTbl",
      "row": "NewRow", "expect": { "Camera_FOV": 60 },
      "set": { "Camera_FOV": 80, "Camera_Length": 700 } },
    { "asset": "/Game/Blueprints/Character/Base/PlayerCameraInitParamTbl",
      "row": "NewRow_", "expect": { "Camera_FOV": 65 },
      "set": { "Camera_FOV": 85, "Camera_Length": 550 } } ] }
```

## StatusCameraSetUpTable

Where the camera stands and how the demon is lit, on the status screen in the camp menu.

Asset: `/Game/Blueprints/Camp/Status/StatusCameraSetUpTable`
Rows: the demon's Blueprint class, `Dev225_C`. 335 of them.

| Field | What it is |
| --- | --- |
| `DevilID` | The demon's ID |
| `pos` | Where the camera is: `X`, `Y`, `Z`. A bigger `Y` is further away |
| `rot` | Where it looks: `Pitch`, `Yaw`, `Roll` |
| `spot_intensity` | How bright the spotlight is. 5 for Pixie, 15 for Parvati |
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
