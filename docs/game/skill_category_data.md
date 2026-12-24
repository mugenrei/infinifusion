# Names of elements and attributes

`smtvv.skill_category_data`, the game's `BPL_SkillCategoryData`.

Gives the names as the player reads them, in their language.

| Function | What it does |
| --- | --- |
| [`GetAbilityName`](#getabilityname) | Gives an attribute's name, such as "MAX HP". |
| [`GetAttrName`](#getattrname) | Gives an element's name, such as "Physical". |
| [`GetBadStatusName`](#getbadstatusname) | Gives an ailment's name. |
| [`GetEndureName`](#getendurename) | Gives the name of a resistance to an element. |
| [`GetSkillTekiseiName`](#getskilltekiseiname) | Gives a potential's name, such as "Phys Potential". |

### GetAbilityName

Gives an attribute's name, such as "MAX HP".

```lua
smtvv.skill_category_data.GetAbilityName(InType: E_ABILITYNAME_TYPE) -> text
```

| Takes | Type | |
| --- | --- | --- |
| `InType` | [E_ABILITYNAME_TYPE](enums.md#e_abilityname_type) | the attribute |

**Gives** text

In the game: `GetAbilityName("E_ABILITYNAME_MAXHP")` gave `"MAX HP"` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `BP_LvUpEvent`, `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetAttrName

Gives an element's name, such as "Physical".

```lua
smtvv.skill_category_data.GetAttrName(argrType: E_ATTRIBUTE_TYPE) -> text
```

| Takes | Type | |
| --- | --- | --- |
| `argrType` | [E_ATTRIBUTE_TYPE](enums.md#e_attribute_type) | the element |

**Gives** text

In the game: `GetAttrName("E_ATTRIBUTE_TYPE_PHISICS")` gave `"Physical"` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `WB_ElementCategory`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetBadStatusName

Gives an ailment's name.

```lua
smtvv.skill_category_data.GetBadStatusName(InType: E_BAD_STATUS) -> text
```

| Takes | Type | |
| --- | --- | --- |
| `InType` | [E_BAD_STATUS](enums.md#e_bad_status) | the ailment |

**Gives** text

In the game: `GetBadStatusName("E_BAD_STATUS_DEAD")` gave `"Incapacitated"` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetEndureName

Gives the name of a resistance to an element.

```lua
smtvv.skill_category_data.GetEndureName(argrType: E_ENDURE_TYPE) -> text
```

| Takes | Type | |
| --- | --- | --- |
| `argrType` | [E_ENDURE_TYPE](enums.md#e_endure_type) | the element |

**Gives** text

In the game: `GetEndureName("E_ENDURE_TYPE_PHYSICAL")` gave `"Physical"` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetSkillTekiseiName

Gives a potential's name, such as "Phys Potential".

```lua
smtvv.skill_category_data.GetSkillTekiseiName(InType: E_SKILL_TEKISEI_CATEGORY) -> text
```

| Takes | Type | |
| --- | --- | --- |
| `InType` | [E_SKILL_TEKISEI_CATEGORY](enums.md#e_skill_tekisei_category) | the potential |

**Gives** text

In the game: `GetSkillTekiseiName("E_SKILL_TEKISEI_CATEGORY_PHISICS")` gave `"Phys Potential"` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `BP_LvUpEvent`, `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*
