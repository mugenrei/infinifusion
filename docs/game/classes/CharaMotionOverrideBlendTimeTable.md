# How fast one movement goes over into another

`/Script/Project.CharaMotionOverrideBlendTimeTable`, a kind of `Object`.




## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `BlendMap` | map of [E_CHARA_MOTION_ID](../enums.md#e_chara_motion_id) to [CharaMotionOverrideBlendTime](../structs.md#charamotionoverrideblendtime) | for a movement, the seconds from each other movement | `CharaBase` |
