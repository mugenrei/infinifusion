# A table of the game's data

`/Script/Project.MMIAsset`, a kind of `Object`.

Holds one of the tables that `smtvv.tbcr` changes.


## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `MyFmtData` | list of integer | the file, byte by byte. Do not change it here: the game has read it already |  |
