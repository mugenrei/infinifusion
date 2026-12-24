# What Magatsuhi an Estoma costs

`/Script/Project.EstomaData_Base`, a kind of `Object`.

`MapCommonCtrl` and `BP_EstomaCtrl` read it. In percent of the gauge.


## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `m_Magatsuhi_WhenUsed` | integer | taken when it is used: 30 | `BP_EstomaCtrl`, `MapCommonCtrl` |
| `m_Magatsuhi_WhenChangeMoon` | integer | taken at each phase of the moon while it works: 20 | `BP_EstomaCtrl` |
| `m_LightMagatsuhi_WhenUsed` | integer | the same with the Miracle that makes it cheaper: 24 and 16 | `BP_EstomaCtrl`, `MapCommonCtrl` |
| `m_LightMagatsuhi_WhenChangeMoon` | integer | the same with the Miracle that makes it cheaper: 24 and 16 | `BP_EstomaCtrl` |
