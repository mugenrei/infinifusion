# The movements of a character

`/Script/Project.CharaMotionTable`, a kind of `Object`.




## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `Map` | map of [E_CHARA_MOTION_ID](../enums.md#e_chara_motion_id) to [CharaMotion](../structs.md#charamotion) | for each movement its animations: how it starts, goes on and ends, and how fast it goes over | `BattleSkillActionBase`, `BP_CMV_Ctrl`, `BP_EncountAreaBase`, `BPC_CharaFollower_Flying` and 10 more |
