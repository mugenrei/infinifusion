# The rails on the map

`/Script/Project.MinimapCoasterLineManager`, a kind of `Object`.




## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `m_Lines` | list of [MinimapCoasterLine](../structs.md#minimapcoasterline) | the lines of the Magatsu Rails |  |
| `m_RenderEntries` | list of [MinimapCoasterLineRenderEntry](../structs.md#minimapcoasterlinerenderentry) | those that are drawn now |  |
| `m_ImageArray` | list of Image | the images they are drawn with |  |
