# How faces are lit and drawn in a scene

`/Script/Project.FacialAnimationPreset`, a kind of `Object`.

Every value has a mark `b…_Enable`: whether the scene changes it.


## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `EVT01` | [FacialAnimationPreset_EVT01_PresetData](../structs.md#facialanimationpreset_evt01_presetdata) | the glow at the edge |  |
| `EVT02` | [FacialAnimationPreset_EVT02_PresetData](../structs.md#facialanimationpreset_evt02_presetdata) | the outline's colour |  |
| `EVT03` | [FacialAnimationPreset_EVT03_PresetData](../structs.md#facialanimationpreset_evt03_presetdata) | two lights: colour, place, how far they reach and how hard their edge is |  |
| `EVT04` | [FacialAnimationPreset_EVT04_PresetData](../structs.md#facialanimationpreset_evt04_presetdata) | two lights: colour, place, how far they reach and how hard their edge is |  |
| `EVT05` | [FacialAnimationPreset_EVT05_PresetData](../structs.md#facialanimationpreset_evt05_presetdata) | the shadow's colour |  |
| `EVT06` | [FacialAnimationPreset_EVT06_PresetData](../structs.md#facialanimationpreset_evt06_presetdata) | two pictures over the face, such as a blush |  |
| `EVT07` | [FacialAnimationPreset_EVT07_PresetData](../structs.md#facialanimationpreset_evt07_presetdata) | two pictures over the face, such as a blush |  |
| `EVT08` | [FacialAnimationPreset_EVT08_PresetData](../structs.md#facialanimationpreset_evt08_presetdata) | sweat: three layers that move |  |
