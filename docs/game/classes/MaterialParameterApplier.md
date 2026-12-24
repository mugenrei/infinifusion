# Values for a character's materials

`/Script/Project.MaterialParameterApplier`, a kind of `Object`.

An asset with values that are set together, such as those with which a body dissolves.


## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `ScalarParams` | list of [MaterialParameterApplier_ScalarParam](../structs.md#materialparameterapplier_scalarparam) | numbers, by the name of the material's value |  |
| `VectorParams` | list of [MaterialParameterApplier_VectorParam](../structs.md#materialparameterapplier_vectorparam) | colours, by the name of the material's value |  |
