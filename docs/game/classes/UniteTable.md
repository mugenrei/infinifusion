# The tables of fusion

`/Script/Project.UniteTable`, a kind of `Object`.

They are there while the World of Shadows is open. [How they are used](../rules/fusion.md)


## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `UniteDataTableArray` | list of [UniteDataTable](../structs.md#unitedatatable) | numbers of a fusion accident: the demon that comes when nothing fits, and how far above and below its level another may be |  |
| `UniteNormalTableArray` | list of [UniteNormalTable](../structs.md#unitenormaltable) | which race two races give. The game takes the answer from another table, with every pair of demons |  |
| `UniteSeireiBornTableArray` | list of [UniteSeireiBornTable](../structs.md#uniteseireiborntable) | which Element two demons of one race give, likewise |  |
| `UniteSeireiTableArray` | list of [UniteSeireiTable](../structs.md#uniteseireitable) | whether an Element raises or lowers a race, likewise |  |
| `UniteSpTableArray` | list of [UniteSpTable](../structs.md#unitesptable) | the special fusions |  |
| `UniteAccidentProbTableArray` | list of [UniteAccidentProbTable](../structs.md#uniteaccidentprobtable) | how likely an accident is, by the moon |  |
| `UniteAccidentDevilTableArray` | list of [UniteAccidentDevilTable](../structs.md#uniteaccidentdeviltable) | the demons it can give in its last step |  |
| `UniteAccidentTableArray` | list of [UniteAccidentTable](../structs.md#uniteaccidenttable) | how far above its level an accident's demon is, and how likely each is |  |
| `BibleCdfsArray` | list of integer | the Compendium's price of a skill, by its rank |  |
| `BibleCoeArray` | list of integer | the other numbers of that price |  |
| `InheritSkillTekiseiTableArray` | list of [InheritSkillTekiseiTable](../structs.md#inheritskilltekiseitable) | what a potential adds to a skill's rank when it is passed on |  |
| `UniteDlcDevilTableArray` | list of [UniteDlcDevilTable](../structs.md#unitedlcdeviltable) | demons that need an extra of the game |  |
