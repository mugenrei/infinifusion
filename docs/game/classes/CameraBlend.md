# Goes from one camera to another

`/Script/Project.CameraBlend`, a kind of `Actor`.

Where the camera is between two actors. `CameraBlendByPath` moves it along a path.


## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `Blend1Actor` | Actor | the two cameras | `CameraBlendByPath` |
| `Blend2Actor` | Actor | the two cameras | `CameraBlendByPath` |
| `BlendAlpha` | number | 0 for the first, 1 for the second | `CameraBlendByPath` |
