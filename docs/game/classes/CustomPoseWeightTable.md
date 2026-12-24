# How strongly a pose shows

`/Script/Project.CustomPoseWeightTable`, a kind of `Object`.




## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `Map` | map of name to number | a weight for each pose, by its name; 0 leaves it out | `CharaBodyComponent`, `Pla603_AnimBP` |
