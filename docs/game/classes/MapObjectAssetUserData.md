# What a battle does with a mesh of the map

`/Script/Project.MapObjectAssetUserData`, a kind of `AssetUserData`.




## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `m_DataType` | [E_MAP_OBJ_BATTLE_TYPE](../enums.md#e_map_obj_battle_type) | what a battle does with it: nothing, hides it, or lets it fade |  |
