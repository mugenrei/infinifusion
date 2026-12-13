# Elements and attributes

Element codes for skills, plus the `Attribute` text list the game uses for elements, ailments and affinity names.

Search with Ctrl+F. There are two numbering schemes and I list both:

- Skill codes start at 0. `skill_data` stores them (the icon byte and the element byte). Code N is `Attribute` entry N+1.
- The `Attribute` text entries start at 1. Those are the IDs of `Attribute.uasset`.

## Skill icon code (what the skill list shows)

Byte at offset 60 of a `skill_data` record.

| Code | Name | Kind |
| --- | --- | --- |
| 0 | Physical | damage element |
| 1 | Fire | damage element |
| 2 | Ice | damage element |
| 3 | Electric | damage element |
| 4 | Force | damage element |
| 5 | Light | damage element |
| 6 | Dark | damage element |
| 7 | Almighty | damage element |
| 8 | Ailment | category |
| 9 | Support | category |
| 10 | Healing | category |
| 11 | Special | category |

## Skill element code

Byte at offset 44 of a `skill_data` record. 32 means no element. Counts are named skills in `skills` and `skills_801`.

| Code | Name | Skills |
| --- | --- | --- |
| 0 | Physical | 100 |
| 1 | Fire | 28 |
| 2 | Ice | 31 |
| 3 | Electric | 27 |
| 4 | Force | 25 |
| 5 | Light | 17 |
| 6 | Dark | 18 |
| 7 | Almighty | 52 |
| 8 | Poison | 5 |
| 10 | Confusion | 3 |
| 11 | Charm | 7 |
| 12 | Sleep | 4 |
| 13 | Seal | 5 |
| 20 | Mirage | 3 |
| 32 | none | 177 |

## Skill target codes

Byte at offset 66. The text is the game's `SkillTarget` entry (ID is code + 1).

| Code | Target |
| --- | --- |
| 0 | 1 foe |
| 1 | all foes |
| 2 | 1 ally |
| 3 | all allies |
| 4 | self |
| 5 | all foes and allies |
| 6 | random foes |
| 7 | SELF_SIDE_CMP_ONE |
| 8 | SELF_SIDE_CMP_ALL |

## Skill type codes

Byte at offset 42, in the order of the game's `E_SKILL_TYPE`.

| Code | Type |
| --- | --- |
| 0 | Physical attack |
| 1 | Magic attack |
| 2 | Ailment attack |
| 3 | Recovery |
| 4 | Support |
| 5 | Auto, attribute eruption |
| 6 | Auto, eruption |
| 7 | Summon |
| 8 | Special attack |
| 9 | Call |
| 10 | No action |
| 11 | Status up |
| 12 | Physical and magic attack |
| 13 | Extra attack |
| 14 | Physical rate attack |
| 15 | Return |

## Attribute entries

### Attack elements

| ID | Name | Attribute label |
| --- | --- | --- |
| 1 | Physical | `ATTR_NAME_PYISICS` |
| 2 | Fire | `ATTR_NAME_FIRE` |
| 3 | Ice | `ATTR_NAME_ICE` |
| 4 | Electric | `ATTR_NAME_THUNDER` |
| 5 | Force | `ATTR_NAME_WIND` |
| 6 | Light | `ATTR_NAME_LIGHT` |
| 7 | Dark | `ATTR_NAME_DARK` |
| 8 | Almighty | `ATTR_NAME_ALL` |
### Ailment attributes

| ID | Name | Attribute label |
| --- | --- | --- |
| 9 | Poison | `ATTR_NAME_POISON` |
| 11 | Confusion | `ATTR_NAME_CONFUSE` |
| 12 | Charm | `ATTR_NAME_CHARM` |
| 13 | Sleep | `ATTR_NAME_SLEEP` |
| 14 | Seal | `ATTR_NAME_CLOSE` |
| 21 | Mirage | `ATTR_NAME_DAZZLE` |
| 22 | Mud | `ATTR_NAME_MUD` |
### Ailment (bad status) names

| ID | Name | Attribute label |
| --- | --- | --- |
| 34 | None | `BADSTATUS_NAME_NONE` |
| 35 | Incapacitated | `BADSTATUS_NAME_DEAD` |
| 36 | Poison | `BADSTATUS_NAME_POISON` |
| 37 | Stun | `BADSTATUS_NAME_STAN` |
| 38 | Confusion | `BADSTATUS_NAME_CONFUSE` |
| 39 | Charm | `BADSTATUS_NAME_CHARM` |
| 40 | Sleep | `BADSTATUS_NAME_SLEEP` |
| 41 | Seal | `BADSTATUS_NAME_CLOSE` |
| 44 | Mirage | `BADSTATUS_NAME_DAZZLE` |
| 49 | Mud | `BADSTATUS_NAME_MUD` |
| 50 | Shroud | `BADSTATUS_NAME_DARKNESS` |
### Affinity (tekisei) categories

| ID | Name | Attribute label |
| --- | --- | --- |
| 51 | None | `TEKISEI_CATEGORY_NAME_NONE` |
| 52 | Phys Potential | `TEKISEI_CATEGORY_NAME_PHISICS` |
| 53 | Fire Potential | `TEKISEI_CATEGORY_NAME_FIRE` |
| 54 | Ice Potential | `TEKISEI_CATEGORY_NAME_ICE` |
| 55 | Elec Potential | `TEKISEI_CATEGORY_NAME_THUNDER` |
| 56 | Force Potential | `TEKISEI_CATEGORY_NAME_WIND` |
| 57 | Light Potential | `TEKISEI_CATEGORY_NAME_LIGHT` |
| 58 | Dark Potential | `TEKISEI_CATEGORY_NAME_DARK` |
| 59 | Almighty Potential | `TEKISEI_CATEGORY_NAME_ALL` |
| 60 | Ailment Potential | `TEKISEI_CATEGORY_NAME_NODAMAGE_ATK` |
| 61 | Support Potential | `TEKISEI_CATEGORY_NAME_AID` |
| 62 | Recover Potential | `TEKISEI_CATEGORY_NAME_RECOVERY_HP` |
| 63 | Ailment Recovery Potential | `TEKISEI_CATEGORY_NAME_RECOVERY_NA` |
### Base parameters

| ID | Name | Attribute label |
| --- | --- | --- |
| 64 | None | `BASE_PARAM_NAME_NONE` |
| 65 | MAX HP | `BASE_PARAM_NAME_HPMAX` |
| 66 | MAX MP | `BASE_PARAM_NAME_MPMAX` |
| 67 | Strength | `BASE_PARAM_NAME_STR` |
| 68 | Vitality | `BASE_PARAM_NAME_VIT` |
| 69 | Magic | `BASE_PARAM_NAME_MGI` |
| 70 | Agility | `BASE_PARAM_NAME_AGI` |
| 71 | Luck | `BASE_PARAM_NAME_LUC` |
### Skill categories

| ID | Name | Attribute label |
| --- | --- | --- |
| 72 | Ailment | `ATTR_NAME_BAD_STATUS` |
| 73 | Healing | `ATTR_NAME_HEAL` |
| 74 | Support | `ATTR_NAME_SUPPORT` |
| 75 | Special | `ATTR_NAME_SPECIAL` |
| 76 | Passive | `ATTR_NAME_PASSIVE` |
