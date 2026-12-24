# A part of the track for faces

`/Script/Project.MovieSceneFacialAnimationPresetSection`, a kind of `MovieSceneSection`.




## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `PresetData` | FacialAnimationPreset | the values, a `FacialAnimationPreset` |  |
| `EVT00_Effect` | [MovieSceneFloatChannel](../engine/values.md#moviescenefloatchannel) | how strongly all of them show, by time |  |
| `EVT01_FresnelEffect` | [MovieSceneFloatChannel](../engine/values.md#moviescenefloatchannel) | how strongly this one shows, by time |  |
| `EVT02_SilhouetteEffect` | [MovieSceneFloatChannel](../engine/values.md#moviescenefloatchannel) | how strongly this one shows, by time |  |
| `EVT03_LightEffectA` | [MovieSceneFloatChannel](../engine/values.md#moviescenefloatchannel) | how strongly this one shows, by time |  |
| `EVT04_LightEffectB` | [MovieSceneFloatChannel](../engine/values.md#moviescenefloatchannel) | how strongly this one shows, by time |  |
| `EVT05_ShadowEffect` | [MovieSceneFloatChannel](../engine/values.md#moviescenefloatchannel) | how strongly this one shows, by time |  |
| `EVT06_FaceEffectA` | [MovieSceneFloatChannel](../engine/values.md#moviescenefloatchannel) | how strongly this one shows, by time |  |
| `EVT07_FaceEffectB` | [MovieSceneFloatChannel](../engine/values.md#moviescenefloatchannel) | how strongly this one shows, by time |  |
| `EVT08_FaceSweatA` | [MovieSceneFloatChannel](../engine/values.md#moviescenefloatchannel) | how strongly this one shows, by time |  |
| `EVT08_FaceSweatB` | [MovieSceneFloatChannel](../engine/values.md#moviescenefloatchannel) | how strongly this one shows, by time |  |
| `EVT08_FaceSweatC` | [MovieSceneFloatChannel](../engine/values.md#moviescenefloatchannel) | how strongly this one shows, by time |  |
| `EventData` | [MovieSceneFacialEventSectionData](../structs.md#moviescenefacialeventsectiondata) | functions it calls, by time |  |
