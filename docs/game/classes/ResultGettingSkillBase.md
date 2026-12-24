# What a demon learns, in the result

`/Script/Project.ResultGettingSkillBase`, a kind of `Actor`.

Shows how well a demon suits the elements.

| Function | What it does |
| --- | --- |
| [`GetSkillIconType`](#getskillicontype) | Gives an element's picture. |
| [`Sort_SkillTekisei`](#sort_skilltekisei) | Puts the potentials in the order they are shown, without those that are 0. |

### GetSkillIconType

Gives an element's picture.

```lua
GetSkillIconType(category: E_SKILL_TEKISEI_CATEGORY) -> E_SKILL_ICON
```

| Takes | Type | |
| --- | --- | --- |
| `category` | [E_SKILL_TEKISEI_CATEGORY](../enums.md#e_skill_tekisei_category) | the element |

**Gives** [E_SKILL_ICON](../enums.md#e_skill_icon)

**Called by** no Blueprint of the game.

*Read in its code.*

### Sort_SkillTekisei

Puts the potentials in the order they are shown, without those that are 0.

```lua
Sort_SkillTekisei(SkillTekisei: list of StatusSkillTekisei) -> list of StatusSkillTekisei
```

| Takes | Type | |
| --- | --- | --- |
| `SkillTekisei` | list of [StatusSkillTekisei](../structs.md#statusskilltekisei) | the potentials |

**Gives** list of [StatusSkillTekisei](../structs.md#statusskilltekisei)

**Called by** no Blueprint of the game.

*Read in its code.*
