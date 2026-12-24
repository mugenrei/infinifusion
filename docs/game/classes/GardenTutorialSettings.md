# The first visit to the Demon Haunt

`/Script/Project.GardenTutorialSettings`, a kind of `Actor`.




## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `InitialViewTutorialCameraSetting` | [GardenTutorialCameraSetting](../structs.md#gardentutorialcamerasetting) | the first picture: where the camera is, how wide it sees and for how long |  |
| `SmallGardenTutorialSpotSettings` | [GardenTutorialSpotSettings](../structs.md#gardentutorialspotsettings) | the places it shows then, for the small and the large Demon Haunt | `BP_GardenManager`, `BP_GardenTutorial` |
| `BigGardenTutorialSpotSettings` | [GardenTutorialSpotSettings](../structs.md#gardentutorialspotsettings) | the places it shows then, for the small and the large Demon Haunt | `BP_GardenManager`, `BP_GardenTutorial` |
