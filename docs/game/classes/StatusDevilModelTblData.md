# The bodies the status screen shows

`/Script/Project.StatusDevilModelTblData`, a kind of `Object`.

A tool of the makers' that writes the table with the bodies. The game itself does not run it.


## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `m_InTableData` | DataTable | the table it reads and the one it writes |  |
| `m_OutTableData` | DataTable | the table it reads and the one it writes |  |
| `m_DevilNameMess` | ScriptMessageAsset | the demons' names |  |
| `m_DevilNameArray` | list of text | the demons' names |  |
| `m_StartDevilId` | integer | from which demon to which |  |
| `m_EndDevilId` | integer | from which demon to which |  |
| `m_IsCallCreate` | boolean | whether it shall start |  |
