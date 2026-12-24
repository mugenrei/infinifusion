# Finding a demon by a skill

`/Script/Project.SkillSearchSortWindowBase`, a kind of `Actor`.

The list of skills to look for, in fusion.

| Function | What it does |
| --- | --- |
| [`GetSearchSkillIDList`](#getsearchskillidlist) | Lists the skills of an element. |
| [`GetSearchSkillNum`](#getsearchskillnum) | Counts them. |

### GetSearchSkillIDList

Lists the skills of an element.

```lua
GetSearchSkillIDList(InTargetElement: integer) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `InTargetElement` | integer | the element |

**Gives** list of integer

**Called by** 4 functions of the game's Blueprints, in `BP_SkillSearchSortCtrl`.

*From the game's own Blueprints that use it.*

### GetSearchSkillNum

Counts them.

```lua
GetSearchSkillNum(InTargetElement: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `InTargetElement` | integer | the element |

**Gives** integer

**Called by** 18 functions of the game's Blueprints, in `BP_SkillSearchSortCtrl`.

*From the game's own Blueprints that use it.*
