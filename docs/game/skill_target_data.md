# Whom a skill is for, in words

`smtvv.skill_target_data`, the game's `BPL_SkillTargetData`.

| Function | What it does |
| --- | --- |
| [`GetSkillTargetName`](#getskilltargetname) | Gives the words for whom a skill is for, such as "1 foe". |

### GetSkillTargetName

Gives the words for whom a skill is for, such as "1 foe".

```lua
smtvv.skill_target_data.GetSkillTargetName(argindex: integer) -> text
```

| Takes | Type | |
| --- | --- | --- |
| `argindex` | integer | the kind of target |

**Gives** text

In the game: `GetSkillTargetName(1)` gave `"1 foe"` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*
