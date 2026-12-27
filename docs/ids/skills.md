# Skill IDs

Here are all the skill IDs with the names the game shows. I read them from the game data, so they match the retail build.

A demon's `skills` and `learned_skills` take the ID. A change to the skill itself takes the **Entry**: the record's position in its `skill_data` table, which is not the ID. The name is the `SkillName` entry `SKILL_NAME_SKILL_ID_NNN`, the description the `SkillHelpMess` entry `SKILL_ID_NNN_HELP`. How to change a skill: [SkillData](../assets/skills/SkillData.md).

## Where each range lives

| IDs | `skill_data` table | Entry | Notes |
| --- | --- | --- | --- |
| 1-400 | `skills` | ID - 1 | Active skills and some leftovers. 369 have a name. |
| 401-800 | `passives` | ID - 401 | Passive skills, which work by themselves. A script can ask what one does: [`GetSkillAutoEruptData`](../game/skill_data.md#getskillautoeruptdata). 263 have a name. |
| 801-950 | `skills_801` | ID - 801 | Enemy and boss skills. 133 have a name. |

A mod can add more: [a skill of your own](../assets/skills/SkillData.md#a-skill-of-your-own) gets a number from 2001 to 3071, a passive one from 3072 to 4095. The unused gaps (names the game marks `NOT USED`) are at the bottom.

## How to read the columns

- Element is the skill icon code (SkillData byte at offset 60). 0-7 are the damage elements, 8-11 are the other categories. [Element codes](elements.md).
- Type is `skill_type`, MP is `mp_cost`, both as stored in SkillData. The Type names come from the game's own `E_SKILL_TYPE` order.
- Target is `target`. 0-6 use the game's `SkillTarget` text. 7 and 8 have no text in `SkillTarget`, so I print the enum name.
- Scene is what plays when the skill is used, `action` in SkillData: a Blueprint in the game's folder `Battle/Blueprint/SkillAction` ([those with functions of their own](../game/blueprints/Battle-Blueprint.md)).
- Description is `SkillHelpMess` with the tags filled in from the skill's own data: `<skill_tgt>` is the target, `<skill_elm 0>` the element, `<skill_minhit>` / `<skill_maxhit>` the hit counts and `<skill_bst N>` the ailments (the game builds the text the same way at run time).

## Skills 1-400 (`skills`)

| ID | Entry | Name | Element | Type | MP | Target | Description | Scene |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | 0 | Agi | Fire | Magic attack | 10 | 1 foe | Weak Fire attack to 1 foe. | `sk_100` |
| 3 | 2 | Agilao | Fire | Magic attack | 20 | 1 foe | Medium Fire attack to 1 foe. | `sk_101` |
| 5 | 4 | Agidyne | Fire | Magic attack | 35 | 1 foe | Heavy Fire attack to 1 foe. | `sk_102` |
| 7 | 6 | Agibarion | Fire | Magic attack | 50 | 1 foe | Severe Fire attack to 1 foe. | `sk_103` |
| 8 | 7 | Trisagion | Fire | Magic attack | 65 | 1 foe | Heavy Fire attack to 1 foe. Ignores affinity resistance and Pierces through. | `sk_110` |
| 9 | 8 | Maragi | Fire | Magic attack | 15 | all foes | Weak Fire attack to all foes. | `sk_104` |
| 10 | 9 | Maragion | Fire | Magic attack | 30 | all foes | Medium Fire attack to all foes. | `sk_105` |
| 11 | 10 | Maragidyne | Fire | Magic attack | 50 | all foes | Heavy Fire attack to all foes. | `sk_106` |
| 12 | 11 | Maragibarion | Fire | Magic attack | 75 | all foes | Severe Fire attack to all foes. | `sk_107` |
| 13 | 12 | Ragnarok | Fire | Magic attack | 60 | random foes | 2~5 medium Fire attacks to random foes. | `sk_111` |
| 14 | 13 | Fire Breath | Fire | Magic attack | 25 | random foes | 2~5 weak Fire attacks to random foes. | `sk_108` |
| 16 | 15 | Bufu | Ice | Magic attack | 10 | 1 foe | Weak Ice attack to 1 foe. | `sk_200` |
| 18 | 17 | Bufula | Ice | Magic attack | 20 | 1 foe | Medium Ice attack to 1 foe. | `sk_201` |
| 20 | 19 | Bufudyne | Ice | Magic attack | 35 | 1 foe | Heavy Ice attack to 1 foe. | `sk_202` |
| 22 | 21 | Bufubarion | Ice | Magic attack | 50 | 1 foe | Severe Ice attack to 1 foe. | `sk_203` |
| 23 | 22 | Ice Age | Ice | Magic attack | 65 | 1 foe | Heavy Ice attack to 1 foe. Ignores affinity resistance and Pierces through. | `sk_210` |
| 24 | 23 | Mabufu | Ice | Magic attack | 15 | all foes | Weak Ice attack to all foes. | `sk_204` |
| 25 | 24 | Mabufula | Ice | Magic attack | 30 | all foes | Medium Ice attack to all foes. | `sk_205` |
| 26 | 25 | Mabufudyne | Ice | Magic attack | 50 | all foes | Heavy Ice attack to all foes. | `sk_206` |
| 27 | 26 | Mabufubarion | Ice | Magic attack | 75 | all foes | Severe Ice attack to all foes. | `sk_207` |
| 28 | 27 | Glacial Blast | Ice | Magic attack | 60 | random foes | 2~5 medium Ice attacks to random foes. | `sk_211` |
| 29 | 28 | Ice Breath | Ice | Magic attack | 25 | random foes | 2~5 weak Ice attacks to random foes. | `sk_208` |
| 31 | 30 | Zio | Electric | Magic attack | 10 | 1 foe | Weak Electric attack to 1 foe. | `sk_300` |
| 33 | 32 | Zionga | Electric | Magic attack | 20 | 1 foe | Medium Electric attack to 1 foe. | `sk_301` |
| 35 | 34 | Ziodyne | Electric | Magic attack | 35 | 1 foe | Heavy Electric attack to 1 foe. | `sk_302` |
| 37 | 36 | Ziobarion | Electric | Magic attack | 50 | 1 foe | Severe Electric attack to 1 foe. | `sk_303` |
| 38 | 37 | Narukami | Electric | Magic attack | 65 | 1 foe | Heavy Electric attack to 1 foe. Ignores affinity resistance and Pierces through. | `sk_310` |
| 39 | 38 | Mazio | Electric | Magic attack | 15 | all foes | Weak Electric attack to all foes. | `sk_304` |
| 40 | 39 | Mazionga | Electric | Magic attack | 30 | all foes | Medium Electric attack to all foes. | `sk_305` |
| 41 | 40 | Maziodyne | Electric | Magic attack | 50 | all foes | Heavy Electric attack to all foes. | `sk_306` |
| 42 | 41 | Maziobarion | Electric | Magic attack | 75 | all foes | Severe Electric attack to all foes. | `sk_307` |
| 43 | 42 | Thunder Reign | Electric | Magic attack | 60 | random foes | 2~5 medium Electric attacks to random foes. | `sk_311` |
| 44 | 43 | Shockbound | Electric | Magic attack | 25 | random foes | 2~5 weak Electric attacks to random foes. | `sk_308` |
| 46 | 45 | Zan | Force | Magic attack | 10 | 1 foe | Weak Force attack to 1 foe. | `sk_400` |
| 48 | 47 | Zanma | Force | Magic attack | 20 | 1 foe | Medium Force attack to 1 foe. | `sk_401` |
| 50 | 49 | Zandyne | Force | Magic attack | 35 | 1 foe | Heavy Force attack to 1 foe. | `sk_402` |
| 52 | 51 | Zanbarion | Force | Magic attack | 50 | 1 foe | Severe Force attack to 1 foe. | `sk_403` |
| 53 | 52 | Killing Wind | Force | Magic attack | 65 | 1 foe | Heavy Force attack to 1 foe. Ignores affinity resistance and Pierces through. | `sk_410` |
| 54 | 53 | Mazan | Force | Magic attack | 15 | all foes | Weak Force attack to all foes. | `sk_404` |
| 55 | 54 | Mazanma | Force | Magic attack | 30 | all foes | Medium Force attack to all foes. | `sk_405` |
| 56 | 55 | Mazandyne | Force | Magic attack | 50 | all foes | Heavy Force attack to all foes. | `sk_406` |
| 57 | 56 | Mazanbarion | Force | Magic attack | 75 | all foes | Severe Force attack to all foes. | `sk_407` |
| 58 | 57 | Floral Gust | Force | Magic attack | 60 | random foes | 2~5 medium Force attacks to random foes. | `sk_411` |
| 59 | 58 | Wind Breath | Force | Magic attack | 25 | random foes | 2~5 weak Force attacks to random foes. | `sk_408` |
| 60 | 59 | Omagatoki: Critical | Support | Support | 0 | all allies | All attacks, including Magic attacks, will become Critical hits for all allies for 1 turn. | `AllyOOMAGATOKI` |
| 61 | 60 | Mudo | Dark | Magic attack | 15 | 1 foe | Weak Dark attack to 1 foe. Chance of instakill when striking weakness. | `sk_500` |
| 62 | 61 | Mudoon | Dark | Magic attack | 25 | 1 foe | Heavy Dark attack to 1 foe. Chance of instakill when striking weakness. | `sk_501` |
| 63 | 62 | Mudobarion | Dark | Magic attack | 55 | 1 foe | Severe Dark attack to 1 foe. Chance of instakill when striking weakness. | `sk_502` |
| 64 | 63 | Mamudo | Dark | Magic attack | 25 | all foes | Weak Dark attack to all foes. Chance of instakill when striking weakness. | `sk_503` |
| 65 | 64 | Mamudoon | Dark | Magic attack | 40 | all foes | Heavy Dark attack to all foes. Chance of instakill when striking weakness. | `sk_504` |
| 66 | 65 | Mamudobarion | Dark | Magic attack | 80 | all foes | Severe Dark attack to all foes. Chance of instakill when striking weakness. | `sk_505` |
| 67 | 66 | Hama | Light | Magic attack | 15 | 1 foe | Weak Light attack to 1 foe. Chance of instakill when striking weakness. | `sk_600` |
| 68 | 67 | Hamaon | Light | Magic attack | 25 | 1 foe | Heavy Light attack to 1 foe. Chance of instakill when striking weakness. | `sk_601` |
| 69 | 68 | Hamabarion | Light | Magic attack | 55 | 1 foe | Severe Light attack to 1 foe. Chance of instakill when striking weakness. | `sk_602` |
| 70 | 69 | Mahama | Light | Magic attack | 25 | all foes | Weak Light attack to all foes. Chance of instakill when striking weakness. | `sk_603` |
| 71 | 70 | Mahamaon | Light | Magic attack | 40 | all foes | Heavy Light attack to all foes. Chance of instakill when striking weakness. | `sk_604` |
| 72 | 71 | Mahamabarion | Light | Magic attack | 80 | all foes | Severe Light attack to all foes. Chance of instakill when striking weakness. | `sk_605` |
| 73 | 72 | Megido | Almighty | Magic attack | 40 | all foes | Medium Almighty attack to all foes. | `sk_700` |
| 74 | 73 | Megidola | Almighty | Magic attack | 70 | all foes | Heavy Almighty attack to all foes. | `sk_701` |
| 75 | 74 | Megidolaon | Almighty | Magic attack | 120 | all foes | Severe Almighty attack to all foes. | `sk_702` |
| 76 | 75 | Big Bang | Almighty | Extra attack | 0 | all foes | Severe level-based Almighty attack to all foes. | `sk_702` |
| 77 | 76 | Freikugel | Almighty | Physical attack | 60 | 1 foe | Severe Strength-based Almighty attack to 1 foe. High chance of landing Critical hits. | `sk_704` |
| 78 | 77 | Freikugel EX | Almighty | Extra attack | 0 | 1 foe | Severe level-based Almighty attack to 1 foe. | `sk_704` |
| 79 | 78 | Life Drain | Almighty | Magic attack | 10 | 1 foe | Weak Almighty HP drain attack to 1 foe. | `sk_706` |
| 80 | 79 | Spirit Drain | Almighty | Magic attack | 5 | 1 foe | Weak Almighty MP drain attack to 1 foe. | `sk_707` |
| 81 | 80 | Energy Drain | Almighty | Magic attack | 15 | 1 foe | Weak Almighty HP/MP drain attack to 1 foe. | `sk_708` |
| 82 | 81 | Slumber Vortex | Ailment | Ailment attack | 35 | all foes | Chance of inflicting Sleep and Mirage to all foes. | `sk_815` |
| 83 | 82 | Dormina | Ailment | Ailment attack | 10 | 1 foe | Chance of inflicting Sleep to 1 foe. | `sk_800` |
| 84 | 83 | Lullaby | Ailment | Ailment attack | 25 | all foes | Chance of inflicting Sleep to all foes. | `sk_801` |
| 85 | 84 | Poisma | Ailment | Ailment attack | 10 | 1 foe | Chance of inflicting Poison to 1 foe. | `sk_802` |
| 86 | 85 | Toxic Cloud | Ailment | Ailment attack | 25 | all foes | Chance of inflicting Poison to all foes. | `sk_803` |
| 87 | 86 | Soul Drain | Almighty | Extra attack | 0 | 1 foe | Heavy level-based Almighty HP/MP drain attack to 1 foe. | `sk_708` |
| 88 | 87 | Lightning Pulse | Electric | Magic attack | 25 | all foes |  | `sk_805` |
| 89 | 88 | Pulinpa | Ailment | Ailment attack | 10 | 1 foe | Chance of inflicting Confusion to 1 foe. | `sk_806` |
| 90 | 89 | Tentarafoo | Ailment | Ailment attack | 25 | all foes | Chance of inflicting Confusion to all foes. | `sk_807` |
| 91 | 90 | Marin Karin | Ailment | Ailment attack | 10 | 1 foe | Chance of inflicting Charm to 1 foe. | `sk_808` |
| 92 | 91 | Sexy Dance | Ailment | Ailment attack | 25 | all foes | Chance of inflicting Charm to all foes. | `sk_809` |
| 93 | 92 | Makajama | Ailment | Ailment attack | 10 | 1 foe | Chance of inflicting Seal to 1 foe. | `sk_810` |
| 94 | 93 | Makajamaon | Ailment | Ailment attack | 25 | all foes | Chance of inflicting Seal to all foes. | `sk_811` |
| 95 | 94 | Dustoma | Ailment | Ailment attack | 10 | 1 foe | Chance of inflicting Mirage to 1 foe. | `sk_812` |
| 96 | 95 | Fogna | Ailment | Ailment attack | 25 | all foes | Chance of inflicting Mirage to all foes. | `sk_813` |
| 97 | 96 | Dia | Healing | Recovery | 8 | 1 ally | Slight HP recovery to 1 ally. | `sk_900` |
| 98 | 97 | Diarama | Healing | Recovery | 15 | 1 ally | Moderate HP recovery to 1 ally. | `sk_901` |
| 99 | 98 | Diarahan | Healing | Recovery | 35 | 1 ally | Full HP recovery to 1 ally. | `sk_902` |
| 100 | 99 | Media | Healing | Recovery | 30 | all allies | Slight HP recovery to all allies. | `sk_903` |
| 101 | 100 | Mediarama | Healing | Recovery | 60 | all allies | Moderate HP recovery to all allies. | `sk_904` |
| 102 | 101 | Mediarahan | Healing | Recovery | 150 | all allies | Full HP recovery to all allies. | `sk_905` |
| 103 | 102 | Dia | Healing | Recovery | 8 | 1 ally | Slight HP recovery to 1 ally. | `sk_900` |
| 104 | 103 | Diarama | Healing | Recovery | 15 | 1 ally | Moderate HP recovery to 1 ally. | `sk_901` |
| 105 | 104 | Media | Healing | Recovery | 30 | all allies | Slight HP recovery to all allies. | `sk_903` |
| 106 | 105 | Mediarama | Healing | Recovery | 60 | all allies | Moderate HP recovery to all allies. | `sk_904` |
| 107 | 106 | Patra | Healing | Recovery | 8 | 1 ally | Cures status ailments for 1 ally. | `sk_910` |
| 108 | 107 | Me Patra | Healing | Recovery | 30 | all allies | Cures status ailments for all allies. | `sk_911` |
| 109 | 108 | Twilight Wave | Physical | Physical attack | 0 | all foes | Heavy Physical attack to all foes. Chance of inflicting Sleep. | `sk_046` |
| 110 | 109 | Eternal Prayer | Healing | Recovery | 0 | SELF_SIDE_CMP_ALL | Full HP recovery, and recovery from ailments and incapacitation for all allies (stock included). | `sk_912` |
| 111 | 110 | Sea of Stars | Healing | Recovery | 0 | all allies | Moderate MP recovery to all allies. | `sk_913` |
| 112 | 111 | Waters of Youth | Healing | Recovery | 0 | self | Full HP and MP recovery to self. | `sk_914` |
| 113 | 112 | Accursed Poison | Ailment | Ailment attack | 0 | all foes | High chance of inflicting an ailment to all foes and lowers all stats by 1 rank for 3 turns. | `sk_804` |
| 114 | 113 | Rasetsu Feast | Support | Support | 0 | all foes | Lowers all stats to the minimum for all foes for 3 turns. | `sk_950` |
| 115 | 114 | Recarm | Healing | Recovery | 20 | SELF_SIDE_CMP_ONE | Revive one ally with half HP. | `sk_918` |
| 116 | 115 | Samarecarm | Healing | Recovery | 60 | SELF_SIDE_CMP_ONE | Revive one ally with full HP. | `sk_919` |
| 117 | 116 | Heavenly Counter | Dark | Magic attack | 0 | 1 foe |  | `sk_515` |
| 118 | 117 | Tarukaja | Support | Support | 8 | 1 ally | Raises Attack of 1 ally by 1 rank for 3 turns. | `sk_940` |
| 119 | 118 | Matarukaja | Support | Support | 30 | all allies | Raises Attack of all allies by 1 rank for for 3 turns. | `sk_972` |
| 120 | 119 | Fairy Banquet | Support | Support | 0 | all allies | Raises all stats of all allies to the max for 3 turns. | `sk_944` |
| 121 | 120 | Expand: Critical Aura | Support | Support | 0 | all allies | Next Strength-based attack from all allies will be 100% accurate and guaranteed Critical. | `sk_966` |
| 122 | 121 | Sukukaja | Support | Support | 8 | 1 ally | Raises Accuracy/Evasion of 1 ally by 1 rank for 3 turns. | `sk_942` |
| 123 | 122 | Masukukaja | Support | Support | 30 | all allies | Raises Accuracy/Evasion of all allies by 1 rank for 3 turns. | `sk_974` |
| 124 | 123 | Rakukaja | Support | Support | 8 | 1 ally | Raises Defense of 1 ally by 1 rank for 3 turns. | `sk_943` |
| 125 | 124 | Marakukaja | Support | Support | 30 | all allies | Raises Defense of all allies by 1 rank for 3 turns. | `sk_975` |
| 126 | 125 | Luster Candy | Support | Support | 150 | all allies | Raises all stats of all allies by 1 rank for 3 turns. | `sk_944` |
| 127 | 126 | Dekaja | Support | Support | 40 | all foes | Removes stat buff effects on all foes. | `sk_945` |
| 128 | 127 | Tarunda | Support | Support | 8 | 1 foe | Lowers Attack of 1 foe by 1 rank for 3 turns. | `sk_946` |
| 129 | 128 | Matarunda | Support | Support | 30 | all foes | Lowers Attack of all foes by 1 rank for 3 turns. | `sk_976` |
| 130 | 129 | Expand: Piercing Aura | Support | Support | 0 | all allies | Increases the damage of the next attack for all allies and adds Pierce effect. | `sk_967` |
| 131 | 130 | Shield of God | Support | Support | 0 | all allies | Greatly decreases damage to all allies until the next turn. | `sk_973` |
| 132 | 131 | Sukunda | Support | Support | 8 | 1 foe | Lowers Accuracy/Evasion of 1 foe by 1 rank for 3 turns. | `sk_948` |
| 133 | 132 | Masukunda | Support | Support | 30 | all foes | Lowers Accuracy/Evasion of all foes by 1 rank for 3 turns. | `sk_978` |
| 134 | 133 | Rakunda | Support | Support | 8 | 1 foe | Lowers Defense of 1 foe by 1 rank for 3 turns. | `sk_949` |
| 135 | 134 | Marakunda | Support | Support | 30 | all foes | Lowers Defense of all foes by 1 rank for 3 turns. | `sk_979` |
| 136 | 135 | Debilitate | Support | Support | 150 | all foes | Lowers all stats of all foes by 1 rank for 3 turns. | `sk_950` |
| 137 | 136 | Dekunda | Support | Support | 40 | all allies | Removes stat debuff effects on all allies. | `sk_951` |
| 138 | 137 | Impaler's Glory | Support | Support | 0 | self | Greatly increases the damage of the next attack of self and adds Pierce effect. | `sk_960` |
| 139 | 138 | Tetrakarn | Support | Support | 50 | 1 ally | Reflects a Physical attack once for 1 ally for 1 turn. | `sk_953` |
| 140 | 139 | Makarakarn | Support | Support | 50 | 1 ally | Reflects a Magic attack once for 1 ally for 1 turn. | `sk_954` |
| 142 | 141 | Charge | Support | Support | 10 | self | Greatly increases the damage of the next Strength-based attack from self. | `sk_956` |
| 143 | 142 | Concentrate | Support | Support | 10 | self | Greatly increases the damage of the next Magic-based attack from self. | `sk_957` |
| 144 | 143 | Critical Aura | Support | Support | 25 | self | Next Strength-based attack from self will be 100% accurate and guaranteed Critical. | `sk_958` |
| 145 | 144 | Dekajaon | Support | Support | 0 | all foes | Removes all stat buff effects on all foes, and returns ailment resistances to their original states. | `sk_977` |
| 146 | 145 | Omagatoki: Pierce | Support | Support | 0 | all allies | All attacks from all allies will ignore affinity resistances and Pierce through for 1 turn. | `AllyOOMAGATOKI` |
| 147 | 146 | Omagatoki: Hit | Support | Support | 0 | all allies | Greatly raises Accuracy and ailment efficacy of all allies for 1 turn. | `AllyOOMAGATOKI` |
| 148 | 147 | Impaler's Animus | Support | Support | 50 | self | Increases the damage of the next attack for self and adds Pierce effect. | `sk_960` |
| 149 | 148 | Bowl of Hygieia | Support | Support | 20 | self | Greatly increases the effect of the next healing skill cast by self and allows it to heal above MAX HP. | `sk_963` |
| 150 | 149 | Diamrita | Healing | Recovery | 30 | 1 ally | Moderate HP recovery and cures ailments for 1 ally. | `sk_906` |
| 151 | 150 | Do nothing | Special | Special attack | 0 | self |  | `nomove` |
| 152 | 151 | Called an ally | Special | Call | 0 | self |  | `CallReinforcement` |
| 153 | 152 | Wait and see | Special | Special attack | 0 | self |  | `nomove` |
| 154 | 153 | Trafuri | Special | Special attack | 6 | all allies | Guarantees escape from escapable battles. | `sk_981` |
| 155 | 154 | Estoma | Support | Special attack | 35 | all allies | Prevents any enemy encounters until next new moon. |  |
| 156 | 155 | Escape | Special | Special attack | 0 | self | Escape from this battle. | `EnemyEscape` |
| 157 | 156 | Lunge | Physical | Physical attack | 5 | 1 foe | Weak Physical attack to 1 foe. | `sk_000` |
| 158 | 157 | Berserker God | Physical | Physical attack | 15 | 1 foe | Medium Physical attack to 1 foe. | `sk_001` |
| 159 | 158 | Mortal Jihad | Physical | Physical attack | 30 | 1 foe | Heavy Physical attack to 1 foe. | `sk_002` |
| 160 | 159 | Akashic Arts | Physical | Physical attack | 50 | 1 foe | Severe Physical attack to 1 foe. Greater effect if Critical. | `sk_003` |
| 161 | 160 | Heat Wave | Physical | Physical attack | 15 | all foes | Weak Physical attack to all foes. | `sk_004` |
| 162 | 161 | Deathbound | Physical | Physical attack | 35 | all foes | Medium Physical attack to all foes. | `sk_005` |
| 163 | 162 | Hades Blast | Physical | Physical attack | 60 | all foes | Heavy Physical attack to all foes. | `sk_006` |
| 164 | 163 | Brave Blade | Physical | Physical attack | 45 | 1 foe | Heavy Physical attack to 1 foe. High chance of landing Critical hits. | `sk_007` |
| 165 | 164 | Heavy Blow | Physical | Physical attack | 15 | 1 foe | Medium Physical attack to 1 foe. Greater effect if Critical. | `sk_020` |
| 166 | 165 | Hell Thrust | Physical | Physical attack | 45 | 1 foe | Heavy Physical attack to 1 foe. Ignores affinity resistance and Pierces through. | `sk_009` |
| 167 | 166 | Critical Wave | Physical | Physical attack | 25 | all foes | Weak Physical attack to all foes. High chance of landing Critical hits. | `sk_010` |
| 168 | 167 | Titanomachia | Physical | Physical attack | 60 | all foes | Medium Physical attack to all foes. High chance of landing Critical hits. | `sk_011` |
| 169 | 168 | Beatdown | Physical | Physical rate attack | 15 | 1 foe | Weak to heavy Physical attack to 1 foe. The more remaining HP user has, the stronger the attack. | `sk_008` |
| 170 | 169 | Power Punch | Physical | Physical rate attack | 40 | 1 foe | Medium to severe Physical attack to 1 foe. The more remaining HP user has, the stronger the attack. | `sk_021` |
| 171 | 170 | Fang Breaker | Physical | Physical attack | 15 | 1 foe | Weak Physical attack to 1 foe. Lowers Attack by 1 rank for 3 turns. | `sk_012` |
| 172 | 171 | Puncture Punch | Physical | Physical attack | 15 | 1 foe | Medium Physical attack to 1 foe. Ignores affinity resistance and Pierces through. | `sk_013` |
| 173 | 172 | Pierce Armor | Physical | Physical attack | 15 | 1 foe | Weak Physical attack to 1 foe. Lowers Defense by 1 rank for 3 turns. | `sk_014` |
| 174 | 173 | Blinding Strike | Physical | Physical attack | 15 | 1 foe | Weak Physical attack to 1 foe. Lowers Accuracy/Evasion by 1 rank for 3 turns. | `sk_015` |
| 175 | 174 | Dream Fist | Physical | Physical attack | 20 | 1 foe | Weak Physical attack to 1 foe. Greater effect if the target is afflicted with Sleep. | `sk_016` |
| 176 | 175 | Purple Smoke | Physical | Physical attack | 25 | 1 foe | 3 weak Physical attacks to 1 foe. Greater effect if the target is afflicted with Confusion. | `sk_017` |
| 177 | 176 | Omagatoki: Adversity | Support | Support | 0 | all allies | The lower the HP of all allies, the more damage and HP recovered through skills for 1 turn. | `AllyOOMAGATOKI` |
| 178 | 177 | Fire Dracostrike | Fire | Physical attack | 25 | 1 foe | Medium Strength-based Fire attack to 1 foe. | `sk_112` |
| 179 | 178 | Ice Dracostrike | Ice | Physical attack | 25 | 1 foe | Medium Strength-based Ice attack to 1 foe. | `sk_212` |
| 180 | 179 | Storm Dracostrike | Electric | Physical attack | 25 | 1 foe | Medium Strength-based Electric attack to 1 foe. | `sk_312` |
| 181 | 180 | Wind Dracostrike | Force | Physical attack | 25 | 1 foe | Medium Strength-based Force attack to 1 foe. | `sk_412` |
| 182 | 181 | Hysterical Slap | Physical | Physical attack | 20 | 1 foe | 2 weak Physical attacks to 1 foe. Greater effect if the target is afflicted with Charm. | `sk_019` |
| 183 | 182 | Gram Slice | Physical | Physical attack | 10 | 1 foe | Weak Physical attack to 1 foe. High chance of landing Critical hits. | `sk_030` |
| 184 | 183 | Fatal Sword | Physical | Physical attack | 25 | 1 foe | Medium Physical attack to 1 foe. High chance of landing Critical hits. | `sk_031` |
| 185 | 184 | Myriad Slashes | Physical | Physical attack | 55 | 1 foe | 5 weak Physical attacks to 1 foe. Low accuracy. | `sk_032` |
| 186 | 185 | Blight | Physical | Physical attack | 20 | random foes | 2~4 weak Physical attacks to random foes. Chance of inflicting Poison. | `sk_033` |
| 187 | 186 | Omagatoki: Free | Support | Support | 0 | all allies | All skills of all allies will cost 1 MP for 1 turn. | `AllyOOMAGATOKI` |
| 188 | 187 | Dark Sword | Physical | Physical attack | 25 | 1 foe | 2 medium Physical attacks to 1 foe. Chance of inflicting Seal. | `sk_035` |
| 189 | 188 | Mist Rush | Physical | Physical attack | 35 | random foes | 2~4 medium Physical attacks to random foes. Chance of inflicting Mirage. | `sk_036` |
| 190 | 189 | Counter | Physical | Physical attack | 0 | 1 foe |  | `sk_counter` |
| 191 | 190 | Retaliate | Physical | Physical attack | 0 | 1 foe |  | `sk_counter` |
| 192 | 191 | Catastrophe | Physical | Physical attack | 75 | 1 foe | Severe Physical attack to 1 foe. | `sk_022` |
| 193 | 192 | Omagatoki: Doubler | Support | Support | 0 | all allies | Makes buffs and debuffs twice as effective for all allies for 1 turn. | `AllyOOMAGATOKI` |
| 194 | 193 | Figment Slash | Physical | Physical attack | 50 | 1 foe | Severe Physical attack to 1 foe. Low accuracy, but always lands Critical hits. | `sk_040` |
| 195 | 194 | Bouncing Claw | Physical | Physical attack | 12 | 1 foe | 2~3 weak Physical attacks to 1 foe. | `sk_050` |
| 196 | 195 | Damascus Claw | Physical | Physical attack | 24 | 1 foe | 2~3 medium Physical attacks to 1 foe. | `sk_051` |
| 197 | 196 | Nihil Claw | Physical | Physical attack | 36 | 1 foe | 2~3 heavy Physical attacks to 1 foe. | `sk_056` |
| 198 | 197 | Scratch Dance | Physical | Physical attack | 12 | random foes | 2~4 weak Physical attacks to random foes. | `sk_053` |
| 199 | 198 | Axel Claw | Physical | Physical attack | 24 | random foes | 2~4 medium Physical attacks to random foes. | `sk_052` |
| 200 | 199 | Madness Nails | Physical | Physical attack | 36 | random foes | 2~4 heavy Physical attacks to random foes. | `sk_057` |
| 201 | 200 | Omagatoki: Dance | Support | Support | 0 | all allies | All multi-hit moves of all allies will deal the max amount of hits for 1 turn. | `AllyOOMAGATOKI` |
| 202 | 201 | Venom Chaser | Physical | Physical attack | 15 | 1 foe | Weak Physical attack to 1 foe. Greater effect if the target is afflicted with Poison. | `sk_055` |
| 203 | 202 | Bestial Bite | Physical | Physical attack | 5 | 1 foe | Weak Physical attack to 1 foe. Greater effect if Critical. | `sk_060` |
| 204 | 203 | Severing Bite | Physical | Physical attack | 25 | 1 foe | Heavy Physical attack to 1 foe. Greater effect if Critical. | `sk_061` |
| 205 | 204 | Frenzied Chomp | Physical | Physical attack | 25 | 1 foe | Medium Physical attack to 1 foe. Chance of inflicting Poison/Confusion/Charm. | `sk_062` |
| 206 | 205 | Eat Whole | Physical | Physical attack | 20 | 1 foe | Medium Physical HP drain attack to 1 foe. | `sk_063` |
| 207 | 206 | Dream Needle | Physical | Physical attack | 10 | 1 foe | Weak Physical attack to 1 foe. Chance of inflicting Sleep. | `sk_070` |
| 208 | 207 | Toxic Sting | Physical | Physical attack | 10 | 1 foe | Weak Physical attack to 1 foe. Chance of inflicting Poison. | `sk_071` |
| 209 | 208 | Needle Spray | Physical | Physical attack | 15 | 1 foe | 1~4 weak Physical attacks to 1 foe. High chance of landing Critical hits. | `sk_072` |
| 210 | 209 | Madness Needle | Physical | Physical attack | 10 | 1 foe | Weak Physical attack to 1 foe. Chance of inflicting Confusion. | `sk_073` |
| 211 | 210 | Yabusame Shot | Physical | Physical attack | 50 | all foes | Weak Physical attack to all foes. Ignores resistance, Pierces, and always lands Critical hits. | `sk_075` |
| 212 | 211 | Steel Needle | Physical | Physical attack | 25 | 1 foe | 1~4 medium Physical attacks to 1 foe. High chance of landing Critical hits. | `sk_074` |
| 213 | 212 | Crusher Onslaught | Physical | Physical attack | 20 | all foes | Medium Physical attack to all foes. Low accuracy. | `sk_024` |
| 214 | 213 | Megaton Press | Physical | Physical attack | 50 | all foes | Heavy Physical attack to all foes. Low accuracy. | `sk_025` |
| 215 | 214 | Omagatoki: Sincerity | Support | Support | 0 | all allies | Forgives up to 2 failures in a demon negotiation for 1 turn. | `AllyOOMAGATOKI` |
| 216 | 215 | Rampage | Physical | Physical attack | 35 | random foes | 2~5 medium Physical attacks to random foes. Low accuracy. | `sk_027` |
| 217 | 216 | Die For Me! | Dark | Magic attack | 35 | random foes | (Unique) 2~6 medium Dark attacks to random foes. Chance of instakill when striking weakness. | `sk_506` |
| 218 | 217 | King Bufula | Ice | Magic attack | 35 | all foes | (Unique) Medium Ice attack to all foes. Lowers Defense by 1 rank for 3 turns. | `sk_223` |
| 219 | 218 | Eternal Blizzard | Ice | Magic attack | 50 | random foes | (Unique) 3~6 weak Ice attacks to random foes. | `sk_222` |
| 220 | 219 | Jack Bufula | Ice | Magic attack | 20 | 1 foe | (Unique) Medium Ice attack to 1 foe. Lowers Defense by 1 rank for 3 turns. | `sk_209` |
| 221 | 220 | Hellish Brand | Fire | Magic attack | 70 | all foes | (Unique) Heavy Fire attack to all foes. Removes stat buff effects. | `sk_122` |
| 222 | 221 | Raging Hellfire | Fire | Magic attack | 40 | 1 foe | (Unique) Severe Fire attack to 1 foe. | `sk_124` |
| 223 | 222 | Raging Blizzard | Ice | Magic attack | 40 | 1 foe | (Unique) Severe Ice attack to 1 foe. | `sk_224` |
| 224 | 223 | Raging Lightning | Electric | Magic attack | 40 | 1 foe | (Unique) Severe Electric attack to 1 foe. | `sk_320` |
| 225 | 224 | Raging Tempest | Force | Magic attack | 40 | 1 foe | (Unique) Severe Force attack to 1 foe. | `sk_420` |
| 226 | 225 | Fire of Sinai | Almighty | Magic attack | 80 | random foes | (Unique) 3~7 medium Almighty attacks to random foes. | `sk_127` |
| 227 | 226 | Mac an Luin | Physical | Physical attack | 50 | 1 foe | (Unique) Severe Physical attack to 1 foe. Greater effect if Critical. | `sk_018` |
| 228 | 227 | Babylon Goblet | Almighty | Magic attack | 110 | all foes | (Unique) Severe Almighty attack to all foes. Chance of inflicting Confusion. | `sk_702` |
| 229 | 228 | Frolic | Ailment | Ailment attack | 180 | all foes | (Unique) Chance of inflicting Charm to all foes. Lowers Attack/Defense by 2 ranks for 3 turns. | `sk_820` |
| 230 | 229 | Cautious Cheer | Support | Support | 50 | all allies | (Unique) Raises Defense/Accuracy/Evasion of all allies by 1 rank for 3 turns. | `sk_964` |
| 231 | 230 | Ghastfire Rain | Fire | Magic attack | 30 | all foes | (Unique) Medium Fire attack to all foes. | `sk_109` |
| 232 | 231 | Gungnir | Physical | Physical attack | 50 | 1 foe | (Unique) Severe Physical attack to 1 foe. Ignores affinity resistance and Pierces through. | `sk_041` |
| 233 | 232 | Hassou Tobi | Physical | Physical attack | 60 | random foes | (Unique) 8 weak Physical attacks to random foes. Always lands Critical hits. | `sk_023` |
| 234 | 233 | Andalucia | Physical | Physical attack | 20 | random foes | (Unique) 3~6 weak Physical attacks to random foes. | `sk_028` |
| 235 | 234 | Terrorblade | Physical | Physical attack | 60 | random foes | (Unique) 1~3 heavy Physical attacks with Pierce effect to random foes. Chance of inflicting Confusion. | `sk_036` |
| 236 | 235 | Pestilence | Physical | Physical attack | 50 | all foes | (Unique) Heavy Physical attack to all foes. Greater effect if target has an ailment. | `sk_033` |
| 237 | 236 | God's Bow | Light | Magic attack | 60 | 1 foe | (Unique) Weak Light attack to 1 foe. Chance of instakill. | `sk_704` |
| 238 | 237 | Soul Divide | Almighty | Magic attack | 50 | all foes | (Unique) Severe Almighty attack to all foes. Chance of inflicting Seal. Low Accuracy. | `sk_701` |
| 239 | 238 | Evil Melody | Ailment | Ailment attack | 100 | 1 foe | (Unique) Chance of instakill to 1 foe. | `sk_601` |
| 240 | 239 | Mesektet's Path | Special | Special attack | 45 | self | Counters all attacks with a weak Almighty attack for 1 turn. Counterattack also inflicts Shroud. | `sk_711` |
| 242 | 241 | Critical Slash | Physical | Physical attack | 10 | 1 foe | Weak Physical attack to 1 foe. Low accuracy, but always lands Critical hits. | `sk_045` |
| 243 | 242 | Mighty Cleave | Physical | Physical attack | 25 | 1 foe | Heavy Physical attack to 1 foe. Low accuracy, but always lands Critical hits. | `sk_031` |
| 244 | 243 | Black Dracostrike | Dark | Physical attack | 30 | 1 foe | Medium Strength-based Dark attack to 1 foe. Chance of instakill when striking weakness. | `sk_514` |
| 245 | 244 | White Dracostrike | Light | Physical attack | 30 | 1 foe | Medium Strength-based Light attack to 1 foe. Chance of instakill when striking weakness. | `sk_606` |
| 246 | 245 | Donum Gladi | Support | Support | 40 | 1 ally | Greatly increases damage of the next Strength-based attack for 1 ally. | `sk_956` |
| 247 | 246 | Donum Magici | Support | Support | 40 | 1 ally | Greatly increases damage of the next Magic-based attack for 1 ally. | `sk_957` |
| 248 | 247 | Taunt | Support | Support | 10 | self | Draws enemy hostility for 3 turns. | `sk_968` |
| 249 | 248 | Omagatoki: Savage | Support | Support | 0 | all allies | All skills of all allies will cost twice the MP but deal double the damage for 1 turn. | `AllyOOMAGATOKI` |
| 250 | 249 | Toxic Spray | Ailment | Ailment attack | 15 | 1 foe | Chance of inflicting Poison to 1 foe and lowers Defense by 1 rank for 3 turns. | `sk_814` |
| 251 | 250 | Souffle D'éclair | Electric | Magic attack | 55 | 1 foe | (Unique) Severe Electric attack to 1 foe. | `sk_120` |
| 252 | 251 | Hellish Slash | Physical | Physical attack | 5 | 1 foe | (Unique) 4 weak Physical attacks to 1 foe. Low Accuracy. | `sk_047` |
| 253 | 252 | Harvest Dance | Healing | Recovery | 30 | 1 ally | (Unique) Slight HP recovery to 1 ally and raises Defense by 2 ranks for 3 turns. | `sk_921` |
| 254 | 253 | Mirage Shot | Fire | Magic attack | 15 | 1 foe | (Unique) Medium Fire attack to 1 foe. Chance of inflicting Mirage. | `sk_121` |
| 255 | 254 | Moonlight Frost | Ice | Magic attack | 120 | all foes | Severe Ice attack to all foes. Ignores affinity resistance and Pierces through. | `sk_225` |
| 256 | 255 | Stormcaller Song | Ice | Magic attack | 18 | random foes | (Unique) 3~6 weak Ice attacks to random foes. | `sk_220` |
| 257 | 256 | Karnak | Physical | Physical attack | 50 | all foes | (Unique) Heavy Physical attack to all foes. High chance of landing Critical hits. | `sk_034` |
| 258 | 257 | Acrobat Kick | Physical | Physical attack | 25 | 1 foe | Weak Physical attack to 1 foe. Always lands Critical hits. | `sk_029` |
| 259 | 258 | Heliopolis Dawn | Fire | Magic attack | 180 | all foes | (Unique) Severe Fire attack to all foes. Ignores affinity resistance and Pierces through. | `sk_125` |
| 260 | 259 | Fierce Roar | Support | Support | 30 | self | Draws enemy hostility, but raises user's Defense by 1 rank for 3 turns. | `sk_969` |
| 261 | 260 | Tandava | Almighty | Magic attack | 160 | all foes | (Unique) Severe Almighty attack to all foes. Lowers Defense to the minimum for 3 turns. | `sk_719` |
| 262 | 261 | Hellish Spurt | Ice | Magic attack | 25 | all foes | (Unique) Medium Ice attack to all foes. | `sk_221` |
| 263 | 262 | Megido Flame | Fire | Magic attack | 130 | all foes | (Unique) Severe Fire attack to all foes. Ignores affinity resistance and Pierces through. | `sk_123` |
| 264 | 263 | Walpurgisnacht | Dark | Magic attack | 40 | 1 foe | (Unique) Severe Dark attack to 1 foe. Chance of instakill when striking weakness. | `sk_507` |
| 265 | 264 | Carnage Fang | Physical | Physical attack | 20 | 1 foe | (Unique) Heavy Physical attack to 1 foe. Greater effect if Critical. | `sk_064` |
| 266 | 265 | Sun's Radiance | Healing | Recovery | 12 | 1 ally | (Unique) Moderate HP recovery and cures ailments for 1 ally. | `sk_923` |
| 267 | 266 | Witness Me | Support | Support | 5 | self | (Unique) Draws enemy hostility, but raises user's Accuracy/Evasion by 2 ranks for 3 turns. | `sk_970` |
| 268 | 267 | Hell Spin | Physical | Physical attack | 30 | all foes | (Unique) Heavy Physical attack to all foes. | `sk_005` |
| 269 | 268 | Light's Descent | Light | Magic attack | 60 | all foes | (Unique) Severe Light attack to all foes. Chance of instakill when striking weakness. | `sk_607` |
| 270 | 269 | Fallen Destroyer | Dark | Magic attack | 70 | all foes | (Unique) Severe Dark attack to all foes. Chance of instakill when striking weakness. | `sk_512` |
| 271 | 270 | Sanguine Drain | Almighty | Magic attack | 15 | 1 foe | (Unique) Weak Almighty HP drain attack to 1 foe. Lowers Attack by 1 rank for 3 turns. | `sk_705` |
| 272 | 271 | Dancing Strike | Physical | Physical attack | 25 | 1 foe | (Unique) 3 medium Physical attacks to 1 foe. High chance of landing Critical hits. | `sk_037` |
| 273 | 272 | Sacrifice of Clay | Force | Magic attack | 50 | all foes | (Unique) Heavy Force attack to all foes. Lowers Attack/Defense by 1 rank for 3 turns. | `sk_421` |
| 274 | 273 | Omagatoki: Luck | Support | Support | 0 | all allies | EXP and Macca earned greatly increased if the battle ends on this turn. | `AllyOOMAGATOKI` |
| 275 | 274 | Preach | Ailment | Ailment attack | 35 | all foes | (Unique) Chance of inflicting Confusion/Charm/Sleep to all foes. | `sk_807` |
| 276 | 275 | Golden Apple | Healing | Recovery | 180 | all allies | (Unique) Slight HP recovery to all allies and raises all stats by 1 rank for 3 turns. | `sk_922` |
| 277 | 276 | Matriarch's Love | Healing | Recovery | 140 | all allies | (Unique) Moderate HP recovery and removes ailments and debuffs for all allies. | `sk_924` |
| 278 | 277 | Red Capote | Support | Support | 8 | 1 ally | (Unique) Raises Accuracy/Evasion of 1 ally by 2 ranks for 3 turns. | `sk_942` |
| 279 | 278 | Matriarch's Love | Healing | Recovery | 140 | all allies | (Unique) Moderate HP recovery and removes ailments and debuffs for all allies. | `sk_924` |
| 280 | 279 | Humble Blessing | Healing | Recovery | 15 | all allies | (Unique) Slight HP recovery to all allies. | `sk_925` |
| 281 | 280 | Eleusinian Harvest | Healing | Recovery | 150 | all allies | (Unique) Full HP recovery to all allies and heals above MAX HP. | `sk_926` |
| 282 | 281 | Keraunos | Electric | Physical attack | 50 | 1 foe | (Unique) Severe Strength-based Electric attack to 1 foe. Ignores affinity resistance and Pierces through. | `sk_321` |
| 283 | 282 | Frenzy | Physical | Physical attack | 30 | all foes | Medium Physical attack to all foes. | `sk_038` |
| 284 | 283 | Galvanic Slash | Electric | Physical attack | 50 | 1 foe | Heavy Strength-based Electric attack to 1 foe. | `sk_049` |
| 285 | 284 | Electrify | Special | Recovery | 30 | all allies | Greatly increases the damage of the next Rising Storm Dragon for all allies. | `sk_959` |
| 286 | 285 | Rising Storm Dragon | Electric | Magic attack | 120 | all foes | Severe Electric attack to all foes. Ignores affinity resistance and Pierces through. | `sk_322` |
| 287 | 286 | Attack | Physical | Physical attack | 0 | all foes |  | `atk_409` |
| 288 | 287 | Charge | Support | Support | 20 | all allies | Greatly increases the damage of the next Strength-based attack for all allies. | `sk_965` |
| 289 | 288 | Babylon Curse | Almighty | Magic attack | 40 | 1 foe | Weak Almighty attack to 1 foe. Chance of inflicting Mud. | `sk_717` |
| 291 | 290 | Silt of Ruin | Almighty | Magic attack | 45 | all foes | (Unique) Medium Almighty attack to all foes. Lowers Accuracy/Evasion by 1 rank for 3 turns. | `sk_718` |
| 292 | 291 | Sakanagi | Almighty | Physical attack | 20 | 1 foe | (Nahobino) Medium Strength-based Almighty attack to 1 foe. | `sk_090` |
| 293 | 292 | Divine Arrowfall | Almighty | Magic attack | 35 | all foes | (Nahobino) Heavy Almighty attack to all foes. | `sk_091` |
| 294 | 293 | Murakumo | Almighty | Physical attack | 50 | 1 foe | (Nahobino) Severe Strength-based Almighty attack to 1 foe. Greater effect if Critical. | `sk_092` |
| 295 | 294 | Red Capote | Support | Support | 8 | 1 ally | (Unique) Raises Accuracy/Evasion of 1 ally by 2 ranks for 3 turns. | `sk_942` |
| 296 | 295 | Meditation | Almighty | Magic attack | 5 | 1 foe | (Unique) Weak Almighty HP/MP drain attack to 1 foe. | `sk_708` |
| 297 | 296 | Hell Burner | Fire | Physical attack | 40 | all foes | (Unique) Heavy Fire attack to all foes. | `sk_004` |
| 298 | 297 | Aramasa | Physical | Physical attack | 10 | 1 foe | (Nahobino) 8 weak Physical attacks to 1 foe. | `sk_093` |
| 299 | 298 | Wrath Tempest | Physical | Physical attack | 35 | random foes | (Nahobino) 8 weak Physical attacks to random foes. Greater effect if Critical. | `sk_094` |
| 300 | 299 | Ruinous Thunder | Electric | Magic attack | 20 | 1 foe | (Nahobino) Heavy Electric attack to 1 foe. | `sk_990` |
| 301 | 300 | Thalassic Calamity | Ice | Magic attack | 45 | random foes | (Nahobino) 3~7 weak Ice attacks to random foes. | `sk_991` |
| 302 | 301 | Hell Exhaust | Force | Magic attack | 40 | all foes | (Unique) Medium Force attack to all foes. Removes stat buff effects. | `sk_405` |
| 303 | 302 | Death Lust | Almighty | Magic attack | 90 | all foes | (Unique) Heavy Almighty attack to all foes. Chance of inflicting Charm. | `sk_809` |
| 304 | 303 | Headcrush | Physical | Physical attack | 20 | 1 foe | (Unique) Medium Physical attack to 1 foe. Chance of inflicting Confusion. | `sk_020` |
| 305 | 304 | Somersault | Physical | Physical attack | 45 | 1 foe | (Unique) Weak Physical attack to 1 foe. Lowers Defense by 2 ranks for 3 turns. | `sk_002` |
| 306 | 305 | Kannabi Veil | Support | Support | 15 | all allies | (Nahobino) Decreases damage to all allies until the next turn. | `sk_992` |
| 307 | 306 | Profaned Land | Dark | Magic attack | 35 | 1 foe | (Nahobino) Heavy Dark attack to 1 foe. Chance of inflicting Poison. | `sk_993` |
| 308 | 307 | Stagnant Air | Ailment | Ailment attack | 50 | all foes | (Unique) Chance of inflicting Mirage to all foes and lowers Defense/Accuracy/Evasion by 1 rank for 3 turns. | `sk_816` |
| 309 | 308 | Omagatoki: Potential | Support | Support | 0 | all allies | Increases all potentials to the max for all allies for 1 turn. | `AllyOOMAGATOKI` |
| 310 | 309 | Miracle Water | Healing | Recovery | 20 | all allies | (Nahobino) Slight HP recovery to all allies. | `sk_994` |
| 311 | 310 | Revival Chant | Healing | Summon | 100 | SELF_SIDE_CMP_ONE | (Nahobino) Summons 1 ally at full HP. Effective on incapacitated members as well. | `sk_995` |
| 312 | 311 | Dreadful Gleam | Electric | Magic attack | 60 | all foes | Heavy Electric attack to all foes. Ignores affinity and Pierces through. Chance of inflicting Seal. | `sk_311` |
| 313 | 312 | Dreadful Gleam | Electric | Special attack | 60 | self | Heavy Electric attack to all foes. Ignores affinity and Pierces through. Chance of inflicting Seal. | `NoAction` |
| 314 | 313 | Harvest Dance | Healing | Recovery | 14 | 1 ally | (Unique) Slight HP recovery to 1 ally and raises Defense by 2 ranks for 3 turns. | `sk_921` |
| 315 | 314 | Toxic Breath | Dark | Magic attack | 30 | all foes | (Unique) Medium Dark attack to all foes. Chance of inflicting Poison. | `sk_823` |
| 316 | 315 | Call Angel | Special | Call | 66 | self | Summons a demon. | `CallReinforcement` |
| 317 | 316 | Call Soldiers | Special | Call | 66 | self | Summons a demon. | `CallReinforcement` |
| 318 | 317 | Call Souls | Special | Call | 66 | self | Summons a demon. | `CallReinforcement` |
| 319 | 318 | Call Evil | Special | Call | 66 | self | Summons a demon. | `CallReinforcement` |
| 320 | 319 | Purgatorium | Fire | Magic attack | 50 | all foes | Severe Fire attack to all foes. Ignores affinity resistance and Pierces through. | `sk_126` |
| 321 | 320 | Impetus | Physical | Physical attack | 50 | all foes | Severe Physical attack to all foes. | `sk_039` |
| 322 | 321 | Mesektet's Path | Almighty | Magic attack | 45 | 1 foe | Counters all attacks with a weak Almighty attack for 1 turn. Counterattack also inflicts Shroud. | `sk_712` |
| 325 | 324 | Death Flies | Dark | Magic attack | 120 | all foes | (Unique) Severe Dark attack to all foes. Chance of instakill when striking weakness. | `sk_513` |
| 326 | 325 | Light of Order | Healing | Recovery | 200 | all allies | (Unique) Slight HP recovery to all allies. Removes debuffs and raises all stats by 1 rank for 3 turns. | `sk_920` |
| 327 | 326 | Primordial Chaos | Almighty | Magic attack | 150 | all foes | (Unique) Heavy Almighty attack to all foes. Removes buffs and lowers all stats by 1 rank for 3 turns. | `sk_710` |
| 328 | 327 | Astral Saintstrike | Physical | Physical attack | 40 | random foes | (Unique) 15 weak Physical attacks to random foes. | `sk_042` |
| 329 | 328 | Inferno of God | Fire | Magic attack | 90 | all foes | Severe Fire attack to all foes. | `sk_107` |
| 330 | 329 | Hailstorm of God | Ice | Magic attack | 90 | all foes | Severe Ice attack to all foes. | `sk_207` |
| 331 | 330 | Lightning of God | Electric | Magic attack | 90 | all foes | Severe Electric attack to all foes. | `sk_307` |
| 332 | 331 | Tornado of God | Force | Magic attack | 90 | all foes | Severe Force attack to all foes. | `sk_407` |
| 333 | 332 | Cold Dark Matter | Support | Support | 50 | self | Raises Defense to the max for 3 turns. | `sk_943` |
| 334 | 333 | Hot Dark Matter | Support | Support | 50 | self | Raises Attack to the max for 3 turns. | `sk_940` |
| 335 | 334 | Freikugel | Almighty | Physical attack | 80 | 1 foe | Severe Strength-based Almighty attack to 1 foe. High chance of landing Critical hits. | `sk_703` |
| 336 | 335 | Gaea Rage | Physical | Physical attack | 170 | all foes | Severe Physical attack to all foes. | `sk_026` |
| 337 | 336 | Magma Axis | Fire | Magic attack | 75 | random foes | 3~8 medium Fire attacks to random foes. Ignores affinity resistance and Pierces through. | `sk_111` |
| 338 | 337 | Javelin Rain | Physical | Physical attack | 90 | all foes | Heavy Physical attack to all foes. Chance of inflicting Seal. | `sk_011` |
| 339 | 338 | Xeros Beat | Physical | Physical attack | 90 | all foes | Heavy Physical attack to all foes. Chance of inflicting Mirage. | `sk_080` |
| 340 | 339 | Deadly Fury | Physical | Physical attack | 50 | 1 foe | Severe Physical attack to 1 foe. | `sk_003` |
| 341 | 340 | Wild Dance | Ailment | Ailment attack | 45 | all foes | Chance of inflicting Confusion to all foes. | `sk_081` |
| 342 | 341 | Contempt of God | Special | Special attack | 250 | self | Adds 2 Press Turn Icons to user's next turn. | `sk_982` |
| 343 | 342 | Holy Crucifixion | Support | Support | 80 | 1 foe | Lowers all stats of 1 foe to the minimum for 3 turns. | `sk_983` |
| 345 | 344 | Omagatoki: Charge | Support | Support | 0 | all allies | All charge effects will remain for all allies until the next turn. | `AllyOOMAGATOKI` |
| 347 | 346 | Falling Star | Fire | Magic attack | 150 | 1 foe | Severe Fire attack to 1 foe. Ignores affinity resistance and Pierces through. | `sk_128` |
| 348 | 347 | Falling Star | Ice | Magic attack | 150 | 1 foe | Severe Ice attack to 1 foe. Ignores affinity resistance and Pierces through. | `sk_226` |
| 349 | 348 | Morning Star | Almighty | Magic attack | 200 | all foes | Severe Almighty attack to all foes. | `sk_721` |
| 350 | 349 | Attack | Physical | Physical attack | 0 | 1 foe |  | `sk_043` |
| 352 | 351 | Dia | Healing | Recovery | 8 | 1 ally | Slight HP recovery to 1 ally. | `sk_900` |
| 353 | 352 | Diarama | Healing | Recovery | 15 | 1 ally | Moderate HP recovery to 1 ally. | `sk_901` |
| 354 | 353 | Media | Healing | Recovery | 30 | all allies | Slight HP recovery to all allies. | `sk_903` |
| 355 | 354 | Mediarama | Healing | Recovery | 60 | all allies | Moderate HP recovery to all allies. | `sk_904` |
| 356 | 355 | Electrify | Special | Recovery | 30 | 1 ally | Greatly increases the damage of the next Rising Storm Dragon for 1 ally. | `sk_959` |
| 357 | 356 | True Replication | Special | Call | 30 | self | Creates a replica. | `sk_985` |
| 358 | 357 | False Replication | Special | Call | 30 | self | Creates a replica. | `sk_985` |
| 359 | 358 | Rising Storm Dragon | Electric | Magic attack | 120 | all foes |  | `sk_322` |
| 360 | 359 | Rising Storm Dragon | Electric | Magic attack | 120 | all foes |  | `sk_322` |
| 361 | 360 | Rising Storm Dragon | Electric | Magic attack | 120 | all foes |  | `sk_322` |
| 362 | 361 | Rising Storm Dragon | Electric | Magic attack | 120 | all foes |  | `sk_322` |
| 363 | 362 | Phys Block | Support | Support | 70 | all allies | Nullifies a Physical attack against all allies once for 1 turn. | `sk_941` |
| 364 | 363 | Fire Block | Support | Support | 40 | all allies | Nullifies a Fire attack against all allies once for 1 turn. | `sk_947` |
| 365 | 364 | Ice Block | Support | Support | 40 | all allies | Nullifies an Ice attack against all allies once for 1 turn. | `sk_952` |
| 366 | 365 | Elec Block | Support | Support | 40 | all allies | Nullifies an Electric attack against all allies once for 1 turn. | `sk_961` |
| 367 | 366 | Force Block | Support | Support | 40 | all allies | Nullifies a Force attack against all allies once for 1 turn. | `sk_962` |
| 368 | 367 | Light Block | Support | Support | 40 | all allies | Nullifies a Light attack against all allies once for 1 turn. | `sk_971` |
| 369 | 368 | Dark Block | Support | Support | 40 | all allies | Nullifies a Dark attack against all allies once for 1 turn. | `sk_955` |
| 370 | 369 | Freikugel | Almighty | Physical attack | 80 | 1 foe | Severe Strength-based Almighty attack to 1 foe. High chance of landing Critical hits. | `sk_714` |
| 371 | 370 | Gaea Rage | Physical | Physical attack | 170 | all foes | (Unique) Severe Physical attack to all foes. Ignores affinity resistance and Pierces through. | `sk_044` |
| 372 | 371 | Javelin Rain | Physical | Physical attack | 90 | all foes | (Nahobino) Severe Physical attack to all foes. Chance of inflicting Seal. | `sk_011` |
| 373 | 372 | Deadly Fury | Physical | Physical attack | 50 | 1 foe | (Nahobino) Medium Physical attack to 1 foe. Always lands Critical hits. | `sk_003` |
| 374 | 373 | Chaotic Will | Ailment | Ailment attack | 150 | all foes | (Unique) Chance of instakill to all foes. Foe's Press Turn Icons will be halved next turn. | `sk_048` |
| 378 | 377 | Madness Glint | Almighty | Magic attack | 90 | random foes | (Unique) 2~5 weak Almighty attacks to random foes. Chance of inflicting Seal or Confusion. | `sk_807` |
| 379 | 378 | Panta Spane | Physical | Physical attack | 65 | all foes | (Unique) Medium Physical attack to all foes. Lowers Attack/Defense by 1 rank for 3 turns. | `sk_025` |
| 380 | 379 | Magatsuhi Harvest | Special | Special attack | 0 | all allies |  | `EnemyOOMAGATOKI` |
| 381 | 380 | Dia | Healing | Recovery | 8 | 1 ally | Slight HP recovery to 1 ally. | `sk_900` |
| 382 | 381 | Diarama | Healing | Recovery | 15 | 1 ally | Moderate HP recovery to 1 ally. | `sk_901` |
| 383 | 382 | Media | Healing | Recovery | 30 | all allies | Slight HP recovery to all allies. | `sk_903` |
| 384 | 383 | Mediarama | Healing | Recovery | 60 | all allies | Moderate HP recovery to all allies. | `sk_904` |
| 385 | 384 | Dia | Healing | Recovery | 8 | 1 ally | Slight HP recovery to 1 ally. | `sk_900` |
| 386 | 385 | Diarama | Healing | Recovery | 15 | 1 ally | Moderate HP recovery to 1 ally. | `sk_901` |
| 388 | 387 | Violent Rage | Almighty | Magic attack | 80 | all foes | (Unique) Medium Almighty attack to all foes. Chance of inflicting Seal. | `sk_025` |
| 389 | 388 | Pandemonic Crush | Physical | Physical attack | 70 | all foes | (Unique) Medium Physical attack to all foes. Lowers Defense by 1 rank for 3 turns. | `sk_027` |
| 390 | 389 | Evil Gleam | Ailment | Ailment attack | 40 | all foes | Chance of inflicting Charm to all foes. | `sk_809` |
| 392 | 391 | Sonic Boom | Force | Magic attack | 35 | all foes | Medium Force attack to all foes. | `sk_404` |
| 394 | 393 | Gaea Rage | Physical | Physical attack | 170 | all foes | (Nahobino) Severe Physical attack to all foes. Ignores affinity resistance and Pierces through. | `sk_095` |
| 395 | 394 | Chaotic Will | Ailment | Ailment attack | 150 | all foes | (Nahobino) Chance of instakill to all foes. Foe's Press Turn Icons will be halved next turn. | `sk_096` |
| 397 | 396 | Javelin Rain | Physical | Physical attack | 90 | all foes | (Unique) Severe Physical attack to all foes. Chance of inflicting Seal. | `sk_011` |
| 398 | 397 | Deadly Fury | Physical | Physical attack | 50 | 1 foe | (Unique) Medium Physical attack to 1 foe. Always lands Critical hits. | `sk_003` |
| 399 | 398 | Great Lament | Almighty | Magic attack | 140 | all foes | (Unique) Severe Almighty attack to all foes. Greater effect if the target has an ailment. Chance of inflicting Poison or Mirage. | `sk_716` |

## Passive skills 401-800

| ID | Entry | Name | Description |
| --- | --- | --- | --- |
| 401 | 0 | Resist Phys | Strengthens resistance to Physical skills. |
| 402 | 1 | Null Phys | Nullifies Physical skills. |
| 403 | 2 | Drain Phys | Absorbs damage from Physical skills. |
| 404 | 3 | Repel Phys | Reflects Physical skills. |
| 405 | 4 | Resist Fire | Strengthens resistance to Fire skills. |
| 406 | 5 | Null Fire | Nullifies Fire skills. |
| 407 | 6 | Drain Fire | Absorbs damage from Fire skills. |
| 408 | 7 | Repel Fire | Reflects Fire skills. |
| 409 | 8 | Resist Ice | Strengthens resistance to Ice skills. |
| 410 | 9 | Null Ice | Nullifies Ice skills. |
| 411 | 10 | Drain Ice | Absorbs damage from Ice skills. |
| 412 | 11 | Repel Ice | Reflects Ice skills. |
| 413 | 12 | Resist Elec | Strengthens resistance to Electric skills. |
| 414 | 13 | Null Elec | Nullifies Electric skills. |
| 415 | 14 | Drain Elec | Absorbs damage from Electric skills. |
| 416 | 15 | Repel Elec | Reflects Electric skills. |
| 417 | 16 | Resist Force | Strengthens resistance to Force skills. |
| 418 | 17 | Null Force | Nullifies Force skills. |
| 419 | 18 | Drain Force | Absorbs damage from Force skills. |
| 420 | 19 | Repel Force | Reflects Force skills. |
| 421 | 20 | Resist Dark | Strengthens resistance to Dark skills. |
| 422 | 21 | Null Dark | Nullifies Dark skills. |
| 423 | 22 | Drain Dark | Absorbs damage from Dark skills. |
| 424 | 23 | Repel Dark | Reflects Dark skills. |
| 425 | 24 | Resist Light | Strengthens resistance to Light skills. |
| 426 | 25 | Null Light | Nullifies Light skills. |
| 427 | 26 | Drain Light | Absorbs damage from Light skills. |
| 428 | 27 | Repel Light | Reflects Light skills. |
| 429 | 28 | Light Life Aid | Recover a little HP after a battle. |
| 430 | 29 | Life Aid | Recover HP after a battle. |
| 431 | 30 | Light Mana Aid | Recover a little MP after a battle. |
| 432 | 31 | Mana Aid | Recover MP after a battle. |
| 434 | 33 | Counter | Chance to counter Strength-based attacks with a weak Physical attack. |
| 435 | 34 | Retaliate | Chance to counter Strength-based attacks with a medium Physical attack. Does not stack with Counter. |
| 436 | 35 | Heavenly Counter | (Unique) Chance to counter Strength-based attacks with a weak Dark attack. Lowers target's Attack 1 rank for 3 turns. |
| 437 | 36 | Life Spring | Increases MAX HP. |
| 438 | 37 | Great Life Spring | Greatly increases MAX HP. |
| 439 | 38 | Mana Spring | Increases MAX MP. |
| 440 | 39 | Great Mana Spring | Greatly increases MAX MP. |
| 441 | 40 | Curse Siphon | Slight MP recovery when inflicting status ailments. |
| 442 | 41 | Great Curse Siphon | MP recovery when inflicting status ailments. |
| 443 | 42 | Endure | Endures lethal attack with 1 HP once in battle. |
| 444 | 43 | Enduring Soul | Endures lethal attack and fully heals HP once in battle. |
| 447 | 46 | Critical Zealot | Increases Critical damage, but normal damage decreases. |
| 450 | 49 | Rooted Soul | (Nahobino) Increases MAX HP and MP by 30. |
| 451 | 50 | Elusive Eclipse | (Nahobino) Slightly raises evasion. After evading, severe Physical counterattack that ignores resistance and Pierces through. |
| 452 | 51 | Intercalation | (Nahobino) After evading an attack, adds 1 Press Turn Icon at the start of user's next turn. |
| 464 | 63 | Restore | Slight MP recovery when user strikes a foe's weakness or lands a Critical hit. |
| 465 | 64 | High Restore | MP recovery when user strikes a foe's weakness or lands a Critical hit. |
| 468 | 67 | Boon Boost | User's buff and debuff skills last 1 extra turn. |
| 469 | 68 | Boon Boost EX | User's buff and debuff skills last 2 extra turns. |
| 470 | 69 | Poison Adept | Increases effects of Poison. |
| 471 | 70 | Poison Master | Greatly increases effects of Poison. |
| 472 | 71 | Safeguard | Being Evaded/Nulled/Drained/Repelled doesn't consume additional Press Turn Icons. |
| 474 | 73 | Hellish Mask | Decreases chance of getting instakilled or afflicted with ailments. |
| 475 | 74 | Abyssal Mask | Greatly decreases chance of getting instakilled or afflicted with ailments. |
| 477 | 76 | Inspiring Leader | (Demon) EXP earned increases when the demon's Lv is lower than the Nahobino's. |
| 478 | 77 | Beast Eye | Raises Accuracy. |
| 479 | 78 | Dragon Eye | Greatly raises Accuracy. |
| 480 | 79 | Bloody Glee | Increases Critical Rate. |
| 481 | 80 | Murderous Glee | Greatly increases Critical Rate. |
| 489 | 88 | Phys Pleroma | Increases Physical attack damage. |
| 490 | 89 | High Phys Pleroma | Greatly increases Physical attack damage. |
| 491 | 90 | Fire Pleroma | Increases Fire attack damage. |
| 492 | 91 | High Fire Pleroma | Greatly increases Fire attack damage. |
| 493 | 92 | Ice Pleroma | Increases Ice attack damage. |
| 494 | 93 | High Ice Pleroma | Greatly increases Ice attack damage. |
| 495 | 94 | Elec Pleroma | Increases Electric attack damage. |
| 496 | 95 | High Elec Pleroma | Greatly increases Electric attack damage. |
| 497 | 96 | Force Pleroma | Increases Force attack damage. |
| 498 | 97 | High Force Pleroma | Greatly increases Force attack damage. |
| 499 | 98 | Heal Pleroma | Increases Healing magic effects. |
| 500 | 99 | High Heal Pleroma | Greatly increases Healing magic effects. |
| 501 | 100 | Dark Pleroma | Increases Dark attack damage. |
| 502 | 101 | High Dark Pleroma | Greatly increases Dark attack damage. |
| 503 | 102 | Light Pleroma | Increases Light attack damage. |
| 504 | 103 | High Light Pleroma | Greatly increases Light attack damage. |
| 505 | 104 | Almighty Pleroma | Increases Almighty attack damage. |
| 506 | 105 | High Almighty Pleroma | Greatly increases Almighty attack damage. |
| 510 | 109 | Impaler's Revenge | Chance of granting Impaler's Animus after user's attack has been Nulled/Drained/Repelled. |
| 511 | 110 | Lightning Pulse | Counter with a weak Electric attack when a Thunder Bit is defeated. |
| 531 | 130 | Magatsuhi Spring | Slight MP recovery for all allies in the active party when the Magatsuhi Gauge becomes full in battle. |
| 532 | 131 | Forager | While in the active party, the time before relics can be collected again will be shortened. |
| 533 | 132 | Demonic Mediation | While in the active party, if a demon's mood sours mid-negotiation, they may forgive you. |
| 534 | 133 | Allure | While in the active party, may step forward during demon negotiation and ensure lesser demands. |
| 535 | 134 | Mother of Ploys | When switching to a Deity demon, all buffs and support effects on self will be granted to the switched ally. |
| 536 | 135 | Monstrous Offering | When switching to a Fury demon, all buffs and support effects on self will be granted to the switched ally. |
| 537 | 136 | Skyward Withdrawal | When switching to a Genma demon, all buffs and support effects on self will be granted to the switched ally. |
| 538 | 137 | Four Horsemen | When switching to a demon with Four Horsemen, all buffs and support effects on self will be granted to the switched ally. |
| 539 | 138 | Curious Dance | When switching out, all buffs and debuffs on self will be granted to the switched ally. |
| 540 | 139 | Runes of Wisdom | When switching out, greatly increases damage of the next Strength-based attack for the switched ally. |
| 541 | 140 | Eye of Ra | When switching out, greatly increases damage of the next Magic-based attack for the switched ally. |
| 542 | 141 | Brewing Storm | When switching out, the switched ally's next Strength-based attack will be 100% accurate and guaranteed Critical. |
| 543 | 142 | Eye of Horus | When switching out, increases the damage of the next attack for the switched ally and adds Pierce effect. |
| 544 | 143 | Planck of Norn | When returning to the stock on your own turn, a Press Turn Icon will not be consumed. |
| 545 | 144 | Rallying Aid | When summoned from the stock, raises all stats of all allies by 1 rank for 3 turns. (Once per battle) |
| 546 | 145 | Fairy King's Melody | When summoned from the stock, removes stat debuffs from all allies. |
| 547 | 146 | Trumpets of Judgment | When summoned from the stock, removes stat buffs and debuffs from all allies and foes besides self. |
| 548 | 147 | Heavenly Reversal | When summoned from the stock, reverses stat buffs and debuffs for all allies besides self. |
| 549 | 148 | Wanton Rebel | When summoned from the stock, lowers Defense for all allies and foes besides self by 1 rank for 3 turns. |
| 550 | 149 | Power Menace | When summoned from the stock, lowers Attack for all allies and foes besides self by 1 rank for 3 turns. |
| 551 | 150 | Myopic Pressure | When summoned from the stock, lowers Accuracy/Evasion for all allies and foes besides self by 1 rank for 3 turns. |
| 552 | 151 | Nine-Day Restoration | Increases damage when striking a foe's weakness if the Magatsuhi Gauge is not full. |
| 553 | 152 | Dragon's Blood | Raises Accuracy and Critical Rate when a Drake, Dragon, or Snake demon is in the active party. |
| 554 | 153 | Biondetta | Debuff skills will lower stats by 2 ranks when no Herald, Megami, Femme, or Lady demons are in the active party. |
| 555 | 154 | Usurper's Ambition | Magic attacks may become Critical hits when a Tyrant or Snake demon is present on either side of the battle. |
| 556 | 155 | Purging Blade | Increases damage when striking a foe's weakness when a Herald demon is present on either side of the battle. |
| 557 | 156 | Thesmophoria | While in the active party, Magic attacks used by Lady, Megami, and Femme demon allies may become Critical hits. |
| 558 | 157 | Surrogate Guard Hound | While in the active party, Critical hits will deal more damage for user and Avatar, Holy, Beast, and Wilder demon allies. |
| 559 | 158 | Naga-Loka | While in the active party, increases damage when a Drake, Dragon, or Snake demon ally strikes a weakness. |
| 560 | 159 | Flame of 12,000 Angels | While in the active party, increases damage when a Fury, Divine, or Herald demon ally strikes a weakness. |
| 561 | 160 | Fire Star | While in the active party, ally Lucifer's affinity resistance becomes weak to Fire. |
| 562 | 161 | Ice Star | While in the active party, ally Lucifer's affinity resistance becomes weak to Ice. |
| 563 | 162 | Elemental Star | While in the active party, ally Lucifer's affinity resistance becomes weak to Fire/Ice/Electric/Force. |
| 564 | 163 | Paw-to-Paw Combat | Increases damage when another demon in the active party besides user has Paw-to-Paw Combat. |
| 565 | 164 | Auspicious Beast | Skill potentials improve among demons with Auspicious Beast based on how many of them are in the active party. |
| 566 | 165 | Four Oni | Charge effects and Critical hit damage increase based on how many demons with Four Oni are in the active party. |
| 567 | 166 | Four Heavenly Kings | Raises all user's stats by 2 ranks for 3 turns when a demon with Four Heavenly Kings is summoned from the stock. |
| 568 | 167 | Angelic Order | The Magatsuhi Gauge increases on user's action based on the number of demons with Angelic Order in the active party. |
| 569 | 168 | Best Friend | When an ally with Kept Waiting is in the active party, user's stat debuffs will lower stats by 2 ranks. |
| 570 | 169 | Kept Waiting | When an ally with Best Friend is in the active party, slight HP and MP recovery on user's action. |
| 571 | 170 | Okuninushi's Teachings | When user and a Kunitsu demon are in the active party, reduces MP costs for all allies' healing and support skills in battle. |
| 572 | 171 | Warrior Trainer | When an ally with Surrogate Guard Hound is in the active party, user's attacks with positive skill potential will not miss. |
| 573 | 172 | Moirae Measurer | When user, Clotho, and Atropos are in the active party, the time all allies' stat buffs and debuffs are in effect won't decrease. |
| 574 | 173 | Moirae Cutter | When user, Clotho, and Lachesis are in the active party, all allies' attacks that strike weaknesses have a chance to instakill. |
| 575 | 174 | Moirae Spinner | When user, Lachesis, and Atropos are in the active party, MP costs for all allies are reduced in battle. |
| 576 | 175 | Ironclad Defense | When user is in the active party, ally Lahmu cannot be targeted by attacks. |
| 577 | 176 | Alms of Uprising | When user is in the active party, incapacitated allies in the stock will be revived at the end of battle with 1 HP. |
| 578 | 177 | King of Conflagration | While in the active party, all allies' Fire attacks may become Critical hits. |
| 579 | 178 | Vina Raga | While in the active party, all allies' Ice attacks may become Critical hits. |
| 580 | 179 | Fair Weather Prayer | While in the active party, all allies' Electric attacks may become Critical hits. |
| 581 | 180 | Breath of Abundance | While in the active party, all allies' Force attacks may become Critical hits. |
| 582 | 181 | Scales of Dominion | While in the active party, all allies' Light attacks may become Critical hits. |
| 583 | 182 | Dark Star | While in the active party, all allies' Dark attacks may become Critical hits. |
| 584 | 183 | Glorious Invocation | While in the active party, all allies' Almighty attacks may become Critical hits. |
| 585 | 184 | Pernicious Venom | While in the active party, all allies' attacks, including Magic, may become Critical hits against foes that have ailments. |
| 586 | 185 | Divine Decree | While in the active party, all allies' attacks, including Magic, with positive skill potential may become Critical hits. |
| 587 | 186 | Deathly Affliction | While in the active party, raises all allies' Accuracy and Critical Rate against foes that have ailments. |
| 588 | 187 | Compounded Calamity | While in the active party, increases damage for all allies when striking weaknesses of foes that have ailments. |
| 589 | 188 | Burden of Talent | While in the active party, all allies that have ailments take increased damage, but chance of inflicting ailments increases. |
| 590 | 189 | Critical Melody | While in the active party, increases Critical damage of Physical attacks for all allies. |
| 591 | 190 | Fiery Melody | While in the active party, increases damage when striking a Fire weakness for all allies. |
| 592 | 191 | Frigid Melody | While in the active party, increases damage when striking an Ice weakness for all allies. |
| 593 | 192 | Thunderous Melody | While in the active party, increases damage when striking an Electric weakness for all allies. |
| 594 | 193 | Gusting Melody | While in the active party, increases damage when striking a Force weakness for all allies. |
| 595 | 194 | Blessed Melody | While in the active party, increases damage when striking a Light weakness for all allies. |
| 596 | 195 | Twilit Melody | While in the active party, increases damage when striking a Dark weakness for all allies. |
| 597 | 196 | Restorative Melody | While in the active party, reduces MP costs of healing skills for all allies in battle. |
| 598 | 197 | Divine Benevolence | While in the active party, reduces MP costs of support skills for all allies in battle. |
| 599 | 198 | Phys Enhancer | While in the active party, all allies with a lower Physical skill potential than user will have it raised to the same rank as user's. |
| 600 | 199 | Fire Enhancer | While in the active party, all allies with a lower Fire skill potential than user will have it raised to the same rank as user's. |
| 601 | 200 | Ice Enhancer | While in the active party, all allies with a lower Ice skill potential than user will have it raised to the same rank as user's. |
| 602 | 201 | Elec Enhancer | While in the active party, all allies with a lower Electric skill potential than user will have it raised to the same rank as user's. |
| 603 | 202 | Force Enhancer | While in the active party, all allies with a lower Force skill potential than user will have it raised to the same rank as user's. |
| 604 | 203 | Light Enhancer | While in the active party, all allies with a lower Light skill potential than user will have it raised to the same rank as user's. |
| 605 | 204 | Dark Enhancer | While in the active party, all allies with a lower Dark skill potential than user will have it raised to the same rank as user's. |
| 606 | 205 | Crime and Punishment | Adds flashing Press Turn Icons to next turn based on how many times user's weakness was struck/user took a Critical hit. |
| 607 | 206 | Tripura Samhara | While in the active party, reduces MP costs of skills for allies with an active Charge effect. |
| 608 | 207 | Megalomania | While in the active party, allies that attack with a Charge effect may retain the Charge effect. |
| 609 | 208 | Taboo | While in the active party, ailment efficacy and instakill chances will go up for all, and ailment recovery chances will go down. |
| 610 | 209 | Ward Off Evil | While in the active party, increases the chance of natural recovery from ailments for all allies. |
| 611 | 210 | Seven-Headed Beast | While in the active party, chance of slight MP recovery to all allies at the end of a turn where an ally was summoned. |
| 612 | 211 | Chanchala | While in the active party, if an ally's Attack is raised by 2 ranks, their attacks, including Magic, may become Critical hits. |
| 613 | 212 | Bountiful Earth | While in the active party, if an ally's Defense is raised by 2 ranks, attacks that don't strike their weakness will be weakened. |
| 614 | 213 | Divined Fortune | While in the active party, if an ally's Accuracy/Evasion is raised by 2 ranks, their Critical Rate will be increased. |
| 615 | 214 | One-Foot Hop | While in the active party, reduces damage against and raises Evasion for allies who draw enemy hostility. |
| 616 | 215 | Spirited Synergy | While in the active party, allies who draw enemy hostility may survive a fatal blow with 1 HP. |
| 617 | 216 | Affable Hospitality | While in the active party, allies summoned in battle will gain the same support effects as user. |
| 618 | 217 | Saint's Prayer | While in the active party, allies in battle will recover from ailments when returning to the stock. |
| 619 | 218 | Ailed Resurgence | While in the active party, increases damage for allies that have ailments. |
| 620 | 219 | Willpower | While in the active party, allies afflicted with Charm will be more likely to perform the correct action. |
| 621 | 220 | Frontline Adaptability | While in the active party, allies afflicted with Confusion will be more likely to perform the correct action. |
| 622 | 221 | Summer Dream | While in the active party, when the Nahobino's HP reaches 0, an ally in the stock may be sacrificed to restore his full HP. |
| 623 | 222 | Sacrificial Proxy | While in the active party, when your HP reaches 0, an ally in the stock may be sacrificed to restore your full HP. |
| 624 | 223 | Price of Prosperity | While in the active party, slight HP recovery to all allies when an ally becomes incapacitated. |
| 625 | 224 | Righteous Cross | While in the active party, lowers all foes' stats to the minimum for 3 turns when an ally becomes incapacitated. (Once per battle) |
| 626 | 225 | Divine Dismantlement | While in the active party, all allies will gain the same buffs as any ally that becomes incapacitated. |
| 627 | 226 | Pine Tree's Rebirth | While in the active party, slight HP recovery to all allies when user becomes incapacitated. |
| 628 | 227 | Heart of Devotion | While in the active party, slight MP recovery to all allies when user becomes incapacitated. |
| 629 | 228 | Figment of Darkness | While in the active party, raises all allies' stats to the max for 3 turns when user becomes incapacitated. (Once per battle) |
| 630 | 229 | Trickery | While in the active party, increases the likelihood of all allies' innate skills triggering. |
| 631 | 230 | Shining Dragon Scales | While in the active party, allies with Omagatoki effects will have multi-hit attacks' damage increased. |
| 632 | 231 | Pandemonic Feast | While in the active party, allies with Omagatoki effects will have multi-hit attacks' Accuracy and max possible hits increased. |
| 633 | 232 | Servant of God | While in the active party, slight MP recovery when allies with Omagatoki effects take action. |
| 634 | 233 | Fickle Personality | While an Omagatoki effect is active, user's attacks with positive skill potential that strike a weakness will be Critical hits. |
| 635 | 234 | Fear of Death | While an Omagatoki effect is active, user's attacks with positive skill potential will deal increased damage and may instakill. |
| 636 | 235 | Magic Harp | While an Omagatoki effect is active, user's attacks with positive skill potential may inflict Sleep or instakill. |
| 637 | 236 | Virus Carrier | While an Omagatoki effect is active, if user inflicts an ailment on their action, it will not consume a Press Turn Icon. |
| 638 | 237 | Wisdom Unleashed | Slight MP recovery to all allies when user uses a Magatsuhi Skill. |
| 639 | 238 | Elephantine Ricochet | Increases damage dealt when Repelling an attack based on the number of weaknesses user has. |
| 640 | 239 | Hand You're Dealt | Increases user's Critical Rate based on the number of weaknesses user and allies in the active party have. |
| 641 | 240 | Vengeful Might | Increases user's Critical hit damage based on the number of weaknesses user and allies in the active party have. |
| 642 | 241 | Synergistic Replication | Increases damage based on the number of clones in the active party. |
| 643 | 242 | Herkeios | Raises user's Electric attacks' Accuracy and Critical Rate based on the number of able allies in the stock. |
| 644 | 243 | Avenger | Increases damage based on the number of incapacitated allies in the stock. |
| 645 | 244 | True Aim | Greatly raises attack Accuracy. |
| 646 | 245 | Phys Gestalt | Increases the damage of user's Physical attacks based on the Physical skill potentials of allies in the active party. |
| 647 | 246 | Fire Gestalt | Increases the damage of user's Fire attacks based on the Fire skill potentials of allies in the active party. |
| 648 | 247 | Ice Gestalt | Increases the damage of user's Ice attacks based on the Ice skill potentials of allies in the active party. |
| 649 | 248 | Elec Gestalt | Increases the damage of user's Electric attacks based on the Electric skill potentials of allies in the active party. |
| 650 | 249 | Force Gestalt | Increases the damage of user's Force attacks based on the Force skill potentials of allies in the active party. |
| 651 | 250 | Light Gestalt | Increases the damage of user's Light attacks based on the Light skill potentials of allies in the active party. |
| 652 | 251 | Dark Gestalt | Increases the damage of user's Dark attacks based on the Dark skill potentials of allies in the active party. |
| 653 | 252 | Yumi Nagashi | When user's action consumes more than 1 Press Turn Icon, adds 1 Press Turn Icon to the next turn. |
| 654 | 253 | Helmsman | Greatly raises Accuracy for the ally that acts after user, and lowers the chance of missing if they are afflicted with Mirage. |
| 655 | 254 | Faithful Companion | Increases damage for the ally that acts after user when striking a weakness. |
| 656 | 255 | Focused Assault | Raises Accuracy and Critical Rate when attacking the same single target as the ally that acted before user. |
| 657 | 256 | Ruler of Chaos | Foes' innate skills will not trigger when user attacks, and counterattacks triggered by innate skills will not trigger afterwards. |
| 658 | 257 | Scarlet Blade | Increases Critical Rate and damage of Critical hits based on the number of active effects on user. |
| 659 | 258 | Crippling Blow | Chance of instakill when striking a weakness or landing a Critical hit. |
| 660 | 259 | King's Ascendancy | Returns the target back to the stock after landing a Critical hit. |
| 661 | 260 | Beginner's Luck | Increases damage when attacking a target that has an ailment. |
| 662 | 261 | Unending Nightmare | When user attacks a target that is afflicted with Sleep, Sleep will not be removed. |
| 663 | 262 | Nation Builder | When casting a stat buff on an ally, ailments may be cured. |
| 664 | 263 | Nation Founder | When using a healing skill on an ally, the target may have a random stat raised by 1 rank for 3 turns. |
| 665 | 264 | Healing Hand | When restoring an ally's HP, ailments may be cured. |
| 666 | 265 | Pinpoint Vitals | Raises Accuracy and Critical Rate of user's Physical attacks. |
| 667 | 266 | Capricious Goddess | Greatly increases damage if user and allies have already taken a combined 8 actions during the turn. |
| 668 | 267 | Sankosho | Increases the damage of user's Physical attacks based on the number of hits dealt by allies during the turn. |
| 669 | 268 | Incendiary Stoning | Increases the damage of user's Fire attacks based on the number of hits dealt by allies during the turn. |
| 670 | 269 | Roaring Mist | Increases the damage of user's Ice attacks based on the number of hits dealt by allies during the turn. |
| 671 | 270 | Carpet Bolting | Increases the damage of user's Electric attacks based on the number of hits dealt by allies during the turn. |
| 672 | 271 | Catastrophic Gales | Increases the damage of user's Force attacks based on the number of hits dealt by allies during the turn. |
| 673 | 272 | Lighted Wheel | Increases the damage of user's Light attacks based on the number of hits dealt by allies during the turn. |
| 674 | 273 | Boon of Sloth | Increases the damage of user's Dark attacks based on the number of hits dealt by allies during the turn. |
| 675 | 274 | Ceaseless Crucifixion | Increases the damage of user's Almighty attacks based on the number of hits dealt by allies during the turn. |
| 676 | 275 | Grace Unto Service | When user receives a stat buff from an ally, slight MP recovery to that ally. |
| 677 | 276 | Blessings Abound | When user receives a stat debuff, slight HP recovery and cures ailments for all allies. (Once per turn) |
| 678 | 277 | Give Me Your Soul! | When user receives a stat debuff, slight MP recovery to all allies. (Once per turn) |
| 679 | 278 | Hammer of Judgment | When user receives a stat debuff, adds 1 Press Turn Icon at the start of user's next turn. |
| 680 | 279 | Universe Ring | When user Resists or Nulls an attack, chance to counter with a medium Physical attack with a chance of instakill. |
| 681 | 280 | Burning Aspiration | When user Resists or Nulls an attack, chance to counter with a medium Fire attack with a chance of instakill. |
| 682 | 281 | Wrath of Oyamatsumi | When user Resists or Nulls an attack, chance to counter with a medium Ice attack with a chance of instakill. |
| 683 | 282 | Guardian Beast | When user Resists or Nulls an attack, chance to counter with a medium Electric attack with a chance of instakill. |
| 684 | 283 | Tempest | When user Resists or Nulls an attack, chance to counter with a medium Force attack with a chance of instakill. |
| 685 | 284 | Righteous Sentence | When user Resists or Nulls an attack, chance to counter with a medium Light attack with a chance of instakill. |
| 686 | 285 | Death's Door | When user Resists or Nulls an attack, chance to counter with a medium Dark attack with a chance of instakill. |
| 687 | 286 | Firmament Restoration | When user Resists or Nulls an attack 2 times or more, adds 1 Press Turn Icon at the start of user's next turn. |
| 688 | 287 | Honey Trap | When user guards an attack, chance to counter with a severe Physical attack. |
| 689 | 288 | Vinyl Bomb | When user takes damage from an attack with a Pierce effect, deal equivalent Almighty damage to the attacker. |
| 690 | 289 | Adversary | When targeted by a skill that inflicts an ailment, counter with a severe Almighty attack. |
| 691 | 290 | Impenetrable Purity | When user guards or has Defense raised by 2 ranks, Pierce effects will be nullified. |
| 692 | 291 | Tablet of Destinies | Chance to nullify Physical attacks, but removes the ability to evade attacks that strike weaknesses. |
| 693 | 292 | Lightning Speed | Increases Critical Rate when Accuracy/Evasion is raised. |
| 694 | 293 | Speed Star | Attacks, including Magic, may become Critical hits against foes with lower Agility than user. |
| 695 | 294 | God's Aid | At the start of user's turn, slight HP recovery if either Depraved Arm or Depraved Wing are present. |
| 696 | 295 | Unwavering Faith | At the start of user's turn, removes stat debuffs from ally Abdiel. |
| 697 | 296 | Bit Conversion | At the start of user's turn, raises all stats by a number of ranks based on the number of active Thunder Bits for 3 turns. |
| 698 | 297 | Cleansing Jolt | At the start of user's turn, cures ally Nuwa's ailments. |
| 699 | 298 | Star Fragment | If user does not receive damage on a turn, adds 1 Press Turn Icon at the start of the next turn. |
| 700 | 299 | Mitama Soul | Randomizes weakness at the start of battle. |
| 701 | 300 | Qadištu Mandate | While in the active party, reduces damage taken for Qadištu demon allies. |
| 702 | 301 | Qadištu Artifice | While in the active party, attacks, including Magic, may become Critical hits for Qadištu demon allies. |
| 703 | 302 | Qadištu Deception | While in the active party, raises Accuracy/Evasion for Qadištu demon allies. |
| 704 | 303 | Qadištu Savagery | While in the active party, increases Critical Rate for Qadištu demon allies. |
| 705 | 304 | Mother Goddess's Love | Increases healing skill effects based on how low user's HP is. |
| 706 | 305 | Musmahhu | When user's HP reaches 0, drains HP from Tiamat and revives with full HP. |
| 707 | 306 | World Ingurgitation | At the start of user's turn, weaknesses struck on the previous turn will have their affinity resistances changed to Drain. |
| 708 | 307 | Oath of Plenteousness | When all stats are raised, greatly increases the amount of HP or MP restored by user's healing skills. |
| 709 | 308 | Qadištu Cohort | While in the active party, grants a Pierce effect against foes that have ailments for user and Qadištu demon allies. |
| 710 | 309 | Dawn of Demise | While in the active party, increases Critical Rate and grants a Pierce effect to the standard attack for all allies. |
| 711 | 310 | Magatsuhi Thriftiness | While in the active party, very slightly decreases the amount of Magatsuhi consumed when an ally uses a Magatsuhi Skill. |
| 712 | 311 | Might of Dawn | When user receives an attack with a Pierce effect, counter with a heavy Light attack with a Pierce effect. May inflict Mirage. |

## Enemy skills 801-950 (`skills_801`)

| ID | Entry | Name | Element | Type | MP | Target | Description | Scene |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 801 | 0 | Feline Fury | Physical | Extra attack | 0 | all foes | Severe level-based Physical attack with Pierce effect to all foes. Lowers Attack and Defense to the minimum for 3 turns. | `sk_082` |
| 802 | 1 | Immolating Breath | Fire | Extra attack | 0 | all foes | Severe level-based Fire attack with Pierce effect to all foes. Lowers Attack and Defense to the minimum for 3 turns. | `sk_150` |
| 803 | 2 | Frost Storm | Ice | Extra attack | 0 | all foes | Severe level-based Ice attack with Pierce effect to all foes. Lowers Attack and Defense to the minimum for 3 turns. | `sk_250` |
| 804 | 3 | Calamitous Thunder | Electric | Extra attack | 0 | all foes | Severe level-based Electric attack with Pierce effect to all foes. Lowers Attack and Defense to the minimum for 3 turns. | `sk_350` |
| 805 | 4 | Raging Whirlwind | Force | Extra attack | 0 | all foes | Severe level-based Force attack with Pierce effect to all foes. Lowers Attack and Defense to the minimum for 3 turns. | `sk_450` |
| 806 | 5 | Holy Wrath | Light | Extra attack | 0 | all foes | Severe level-based Light attack with Pierce effect to all foes. Lowers Attack and Defense to the minimum for 3 turns. | `sk_650` |
| 807 | 6 | Diabolical Deluge | Dark | Extra attack | 0 | all foes | Severe level-based Dark attack with Pierce effect to all foes. Lowers Attack and Defense to the minimum for 3 turns. | `sk_550` |
| 808 | 7 | Harvest Festival | Healing | Recovery | 0 | all allies | Greatly recovers all allies above MAX HP. | `sk_915` |
| 809 | 8 | Omagatoki: Exploit | Support | Support | 0 | all allies | Increases damage when striking a target's weakness for all allies for 1 turn. | `sk_935` |
| 810 | 9 | Oni Formation | Support | Support | 0 | all allies | Greatly increases the damage of the next Strength-based attack and raises Attack to the max for 3 turns for all allies. | `sk_936` |
| 811 | 10 | Four Heavenly Edicts | Support | Support | 0 | all allies | Greatly increases the damage of the next Magic-based attack and raises Attack to the max for 3 turns for all allies. | `sk_937` |
| 812 | 11 | Fairies' Game | Healing | Recovery | 0 | 1 ally | Recovers 1 ally above MAX HP. Raises all stats to the max and draws enemy hostility for 3 turns. | `sk_916` |
| 813 | 12 | Bouncy Body | Support | Support | 0 | all allies | Reflects a Physical attack once for all allies for 1 turn. | `sk_938` |
| 814 | 13 | Guardian Angels | Support | Support | 0 | all allies | Reflects a Magic attack once for all allies for 1 turn. | `sk_939` |
| 815 | 14 | Omagatoki: Bounty | Support | Support | 0 | all allies | Guarantees defeated enemies will drop items for 1 turn. | `sk_987` |
| 816 | 15 | Dana's Wisdom | Special | Support | 0 | all allies | Restores Press Turn Icons to the state they were in at the start of the turn. | `sk_988` |
| 817 | 16 | Waves of Order | Healing | Recovery | 0 | all allies | Moderate HP recovery to all allies. Removes ailments and debuffs and adds 1 Press Turn Icon to next turn. | `sk_917` |
| 818 | 17 | Rains of Order | Healing | Recovery | 0 | 1 ally | Large MP recovery to 1 ally. Adds 1 Press Turn Icon to next turn. | `sk_927` |
| 819 | 18 | Wellspring of Order | Healing | Recovery | 0 | self | Large recovery to self above MAX HP. Adds 1 Press Turn Icon to next turn. | `sk_905` |
| 820 | 19 | Tides of Chaos | Almighty | Extra attack | 0 | random foes | 3~6 heavy level-based Almighty attacks to random foes. Removes 1 Press Turn Icon from foe's next turn. | `sk_010` |
| 821 | 20 | Torrent of Chaos | Almighty | Extra attack | 0 | 1 foe | Severe level-based Almighty attack to 1 foe with a chance of instakill. Removes 1 Press Turn Icon from foe's next turn. | `sk_700` |
| 822 | 21 | Fountain of Chaos | Almighty | Extra attack | 0 | all foes | Severe level-based Almighty attack to all foes and removes buffs. Removes 1 Press Turn Icon from foe's next turn. | `sk_701` |
| 823 | 22 | Omagatoki: Momentum | Support | Support | 0 | all allies | Adds 1 Press Turn Icon for every defeated foe for all allies for 1 turn. | `AllyOOMAGATOKI` |
| 824 | 23 | Omagatoki: Conserve | Support | Support | 0 | all allies | Press Turn Icon consumption is reduced by half for all allies for 1 turn. | `AllyOOMAGATOKI` |
| 825 | 24 | Omagatoki: Strategize | Support | Support | 0 | all allies | Changing party members or passing a turn will not consume a Press Turn Icon for all allies for 1 turn. | `AllyOOMAGATOKI` |
| 826 | 25 | Qadištu Entropy | Almighty | Extra attack | 0 | all foes | 2 heavy level-based Almighty attacks to all foes. High chance of inflicting Charm. Large HP recovery to all allies. | `sk_750` |
| 830 | 29 | Gaea Rage | Physical | Physical attack | 250 | all foes | (Unique) Severe Physical attack to all foes. Ignores affinity resistance and Pierces through. | `sk_044` |
| 831 | 30 | Glacial Dragon Spiral | Ice | Magic attack | 15 | 1 foe | (Unique) Weak Ice attack to 1 foe. Ignores affinity resistance and Pierces through. | `sk_227` |
| 832 | 31 | Mirage Assailment | Force | Magic attack | 50 | all foes | (Unique) Heavy Force attack to all foes. Chance of inflicting Mirage. | `sk_422` |
| 833 | 32 | Entangling Tendrils | Ailment | Ailment attack | 25 | all foes | (Unique) Chance of inflicting Seal to all foes. Lowers Attack by 1 rank for 3 turns. | `sk_817` |
| 836 | 35 | Jack Agilao | Fire | Magic attack | 20 | 1 foe | (Unique) Medium Fire attack to 1 foe. Lowers Attack by 1 rank for 3 turns. | `sk_129` |
| 837 | 36 | Gale Charge | Force | Physical attack | 25 | random foes | (Unique) 1 medium Strength-based Force attack to a random foe. Always lands Critical hits. | `sk_408` |
| 838 | 37 | Haze Invocation | Special | Call | 66 | self | Summons heat haze born from Marici. | `CallReinforcement` |
| 839 | 38 | Maiden's Morsel | Almighty | Magic attack | 8 | 1 foe | (Unique) Medium Almighty HP/MP drain attack to 1 foe. Greater effect if target is afflicted with Charm. | `sk_706` |
| 840 | 39 | Might of Dawn | Light | Magic attack | 0 | 1 foe |  | `sk_601` |
| 841 | 40 | Gae Bolg | Force | Physical attack | 60 | 1 foe | (Unique) Medium Strength-based Force attack with Pierce effect to 1 foe. Always lands Critical hits. | `sk_423` |
| 842 | 41 | Shield of God | Support | Support | 0 | all allies | Greatly decreases damage to all allies until the next turn. | `sk_973` |
| 843 | 42 | Impaler's Glory | Support | Support | 0 | self | Greatly increases the damage of the next attack of self and adds Pierce effect. | `sk_960` |
| 844 | 43 | Hell Gaze | Dark | Magic attack | 55 | 1 foe | (Unique) Medium Dark attack with Pierce effect to 1 foe. High chance of instakill when striking weakness. | `sk_511` |
| 845 | 44 | Formless Arrows | Physical | Physical attack | 30 | 1 foe | (Unique) 5 weak Physical attacks to 1 foe. Greater effect if target is afflicted with Mirage. | `sk_076` |
| 848 | 47 | Freikugel | Almighty | Physical attack | 80 | 1 foe | Severe Strength-based Almighty attack to 1 foe. High chance of landing Critical hits. | `sk_704` |
| 849 | 48 | Recalcitrant Execution | Almighty | Physical attack | 150 | all foes | (Unique) Severe Strength-based Almighty attack to all foes. Greater effect if Critical. | `sk_725` |
| 850 | 49 | Diarama | Healing | Recovery | 15 | 1 ally | Moderate HP recovery to 1 ally. | `sk_901` |
| 851 | 50 | Dance of Mara | Ailment | Ailment attack | 35 | all foes | (Unique) Chance of inflicting Charm to all foes. Very high chance of instakill when target is afflicted with Charm. | `sk_809` |
| 852 | 51 | Mediarama | Healing | Recovery | 60 | all allies | Moderate HP recovery to all allies. | `sk_904` |
| 853 | 52 | Deicidal Poison | Ailment | Ailment attack | 50 | all foes | (Unique) High chance of inflicting Poison to all foes. Lowers Accuracy/Evasion by 2 ranks for 3 turns. | `sk_819` |
| 854 | 53 | Shadow Summoning | Special | Call | 66 | self | Summons a shadow of one of Samael's partners. | `CallReinforcement` |
| 855 | 54 | Sakuya Sakura | Healing | Recovery | 180 | all allies | (Unique) Slight HP and MP recovery to all allies and raises all stats by 1 rank for 3 turns. | `sk_928` |
| 856 | 55 | Sakuya Sakura | Healing | Recovery | 180 | all allies | (Unique) Slight HP and MP recovery to all allies and raises all stats by 1 rank for 3 turns. | `sk_928` |
| 857 | 56 | Blossoming Sakura | Healing | Recovery | 0 | all allies | Moderate HP and MP recovery to all allies and raises all stats to the max for 3 turns. | `sk_929` |
| 858 | 57 | Heliopolis Dawn | Fire | Magic attack | 140 | all foes | (Unique) Severe Fire attack with Pierce effect to all foes. Lowers Attack by 1 rank for 3 turns. | `sk_125` |
| 861 | 60 | Abyssal Beckoning | Almighty | Magic attack | 10 | 1 foe | Weak Almighty HP/MP drain attack to 1 foe. Chance of inflicting Sleep. | `sk_727` |
| 862 | 61 | Inception of Chaos | Almighty | Magic attack | 0 | all foes | Severe Almighty attack to all foes. Reverts user's affinity resistances to normal. | `sk_728` |
| 863 | 62 | Seething Mansemat | Physical | Physical attack | 100 | all foes | Weak Physical attack to all foes. Always lands Critical hits, and greater effect when Critical. | `sk_058` |
| 864 | 63 | Untainted Wind | Force | Magic attack | 240 | all foes | Heavy Force attack to all foes. Chance of inflicting Charm. Lowers all stats by 2 ranks for 3 turns. | `sk_424` |
| 865 | 64 | Boundless Sea | Ice | Magic attack | 150 | all foes | Severe Ice attack to all foes. Ignores affinity resistance and Pierces through. Removes stat buffs. | `sk_229` |
| 866 | 65 | Annihilation Ray | Physical | Physical attack | 0 | all foes | Severe Physical attack to all foes. | `sk_059` |
| 867 | 66 | Annihilation Ray | Physical | Special attack | 0 | self |  | `NoAction` |
| 868 | 67 | King of Tales | Support | Support | 20 | 1 ally | (Unique) Draws enemy hostility to 1 ally, but raises Attack to the max for 3 turns. | `sk_933` |
| 869 | 68 | What Comes After Four | Dark | Magic attack | 20 | 1 foe | (Unique) Weak Dark attack to 1 foe. Chance of instakill. | `sk_516` |
| 870 | 69 | Good Cheer | Healing | Recovery | 20 | all allies | (Unique) Removes status ailments and debuffs for all allies. | `sk_934` |
| 871 | 70 | Lost Hit | Physical | Physical attack | 65 | 1 foe | (Unique) Severe Physical attack to 1 foe. Chance of instakill. | `sk_724` |
| 872 | 71 | Jack Tempest | Ice | Physical attack | 70 | random foes | (Unique) 10 Weak Strength-based Ice attacks to random foes. Greater effect if Critical. | `sk_228` |
| 873 | 72 | Judgment Light | Light | Magic attack | 60 | random foes | (Unique) 2~5 medium Light attacks to random foes. Ignores affinity resistance and Pierces through. | `sk_608` |
| 874 | 73 | Recalcitrant Execution | Almighty | Physical attack | 150 | all foes | (Unique) Severe Strength-based Almighty attack to all foes. Greater effect if Critical. | `sk_725` |
| 875 | 74 | Root of Evil | Almighty | Magic attack | 200 | all foes | (Unique) Severe Almighty attack to all foes. Removes target's Charge and barrier effects. | `sk_726` |
| 879 | 78 | Mother Earth | Support | Support | 40 | all allies | (Unique) Nullifies 1 Physical attack for all allies for 1 turn and removes stat debuffs. | `sk_932` |
| 880 | 79 | Queen's Decree | Almighty | Magic attack | 60 | random foes | (Unique) 12 minimal Almighty attacks to random foes. | `sk_715` |
| 881 | 80 | Capitulate to Pleasure | Ailment | Ailment attack | 30 | all foes | (Unique) High chance of inflicting Charm to all foes. Removes stat buffs. | `sk_818` |
| 882 | 81 | Voracious Salvation | Physical | Physical attack | 35 | 1 foe | (Unique) Heavy Physical HP drain attack to 1 foe. Greater effect if the target has an ailment. | `sk_054` |
| 883 | 82 | Ice Shard | Ice | Magic attack | 0 | all foes | Weak Ice attack to all foes. | `sk_204` |
| 884 | 83 | Light Shard | Light | Magic attack | 0 | all foes | Weak Light attack to all foes. Chance of instakill when striking weakness. | `sk_603` |
| 885 | 84 | Sleep Gem | Ailment | Ailment attack | 0 | all foes | Chance of inflicting Sleep to all foes. | `sk_801` |
| 886 | 85 | Revival Bead | Healing | Recovery | 0 | self | Revive one ally with half HP. | `sk_918` |
| 887 | 86 | Sun's Radiance | Healing | Recovery | 12 | 1 ally | (Unique) Moderate HP recovery and cures ailments for 1 ally. | `sk_923` |
| 888 | 87 | Diamrita | Healing | Recovery | 30 | 1 ally | Moderate HP recovery and cures ailments for 1 ally. | `sk_906` |
| 889 | 88 | Qadištu Entropy | Almighty | Extra attack | 0 | all foes | 2 heavy level-based Almighty attacks to all foes. High chance of inflicting Charm. Large HP recovery to all allies. | `sk_750` |
| 891 | 90 | Honey Trap | Physical | Physical attack | 0 | 1 foe |  | `sk_counter` |
| 892 | 91 | Vinyl Bomb | Almighty | Magic attack | 0 | 1 foe |  | `sk_704` |
| 893 | 92 | Adversary | Almighty | Magic attack | 0 | 1 foe |  | `sk_723` |
| 894 | 93 | Golden Ring | Physical | Physical attack | 0 | 1 foe |  | `sk_counter` |
| 895 | 94 | Burning Aspiration | Fire | Magic attack | 0 | 1 foe |  | `sk_101` |
| 896 | 95 | Wrath of Oyamatsumi | Ice | Magic attack | 0 | 1 foe |  | `sk_201` |
| 897 | 96 | Guardian Beast | Electric | Magic attack | 0 | 1 foe |  | `sk_301` |
| 898 | 97 | Tempest | Force | Magic attack | 0 | 1 foe |  | `sk_401` |
| 899 | 98 | Righteous Sentence | Light | Magic attack | 0 | 1 foe |  | `sk_601` |
| 900 | 99 | Death's Door | Dark | Magic attack | 0 | 1 foe |  | `sk_501` |
| 901 | 100 | Primordial Parturition | Special | Call | 66 | self | Revive and summon 1 ally with half HP. | `CallReinforcement` |
| 902 | 101 | Bufu | Ice | Magic attack | 10 | 1 foe | Weak Ice attack to 1 foe. | `Npc609_sk_200` |
| 903 | 102 | Rakunda | Support | Support | 8 | 1 foe | Lowers Defense of 1 foe by 1 rank for 3 turns. | `Npc609_sk_949` |
| 904 | 103 | Gram Slice | Physical | Physical attack | 10 | 1 foe | Weak Physical attack to 1 foe. High chance of landing Critical hits. | `Npc609_sk_030` |
| 905 | 104 | Charge | Support | Support | 10 | self | Greatly increases the damage of the next Strength-based attack for self. | `Npc609_sk_956` |
| 906 | 105 | Bufula | Ice | Magic attack | 20 | 1 foe | Medium Ice attack to 1 foe. | `Npc609_sk_201` |
| 907 | 106 | Qadištu Entropy | Almighty | Special attack | 0 | self |  | `NoAction` |
| 908 | 107 | Carnage Fang | Physical | Physical attack | 20 | 1 foe | (Unique) Heavy Physical attack to 1 foe. Greater effect if Critical. | `Npc609_sk_064` |
| 909 | 108 | Sun's Radiance | Healing | Recovery | 12 | 1 ally | (Unique) Moderate HP recovery and cures ailments for 1 ally. | `Npc609_sk_923` |
| 910 | 109 | Witness Me | Support | Support | 5 | self | (Unique) Draws enemy hostility, but raises user's Accuracy/Evasion by 2 ranks for 3 turns. | `Npc609_sk_970` |
| 911 | 110 | Hama | Light | Magic attack | 15 | 1 foe | Weak Light attack to 1 foe. Chance of instakill when striking weakness. | `Npc609_sk_600` |
| 912 | 111 | Mahamaon | Light | Magic attack | 40 | all foes | Heavy Light attack to all foes. Chance of instakill when striking weakness. | `Npc611_sk_604` |
| 913 | 112 | Mirage Shot | Fire | Magic attack | 15 | 1 foe | (Unique) Medium Fire attack to 1 foe. Chance of inflicting Mirage. | `Npc611_sk_121` |
| 914 | 113 | Zanma | Force | Magic attack | 20 | 1 foe | Medium Force attack to 1 foe. | `Npc611_sk_401` |
| 915 | 114 | Trafuri | Special | Special attack | 6 | all allies | Guarantees escape from escapable battles. | `Npc611_sk_981` |
| 916 | 115 | Cautious Cheer | Support | Support | 50 | all allies | (Unique) Raises Defense/Accuracy/Evasion of all allies by 1 rank for 3 turns. | `Npc611_sk_964` |
| 917 | 116 | Toxic Cloud | Ailment | Ailment attack | 25 | all foes | Chance of inflicting Poison to all foes. | `Npc611_sk_803` |
| 918 | 117 | Paraselene Blur | Light | Physical attack | 45 | 1 foe | (Nahobino) 4 medium Strength-based Light attacks to 1 foe. (Only usable after evading an attack the previous turn) | `sk_099` |
| 919 | 118 | Megido Ark | Almighty | Magic attack | 60 | 1 foe | (Unique) Medium to severe Almighty attack to 1 foe. Damage increases based on the number of foes. | `sk_722` |
| 920 | 119 | Elusive Eclipse | Physical | Physical attack | 0 | 1 foe |  | `sk_counter` |
| 921 | 120 | Evergreen Dance | Support | Support | 25 | self | (Nahobino) Greatly fills the Magatsuhi Gauge. (Once per turn) | `sk_996` |
| 922 | 121 | Inflaming Divinity | Support | Support | 50 | 1 ally | (Nahobino) Raises all stats of 1 ally by 2 ranks for 3 turns. | `sk_997` |
| 923 | 122 | Heavenly Ikuyumi | Almighty | Magic attack | 65 | 1 foe | (Nahobino) Medium to severe Almighty attack to 1 foe. Damage increases based on the number of debuffs on the target. | `sk_998` |
| 924 | 123 | Moonlight Frost | Ice | Magic attack | 100 | all foes | (Nahobino) Severe Ice attack to all foes. Ignores affinity resistance and Pierces through. | `sk_097` |
| 925 | 124 | Lunar Hurricane | Force | Physical attack | 40 | 1 foe | (Nahobino) Multiple weak Strength-based Force attacks to 1 foe. Number of hits depends on user's and target's Agility. | `sk_098` |
| 926 | 125 | Luminescent Mirage | Support | Support | 100 | self | (Nahobino) Guarantees evasion from 1 attack for self for 1 turn. | `sk_930` |
| 927 | 126 | Lunation Flux | Healing | Recovery | 10 | self | (Nahobino) Slight MP recovery to self. Does not consume a Press Turn Icon. | `sk_907` |
| 928 | 127 | Omnipotent Succession | Support | Support | 0 | self | Causes the next attack of self to be performed 4 times consecutively. | `sk_999` |
| 929 | 128 | Riberama | Support | Special attack | 35 | all allies | Prevents enemies from fleeing in the field and increases chance of consecutive encounters until the next new moon. |  |
| 930 | 129 | Megido Ark | Almighty | Magic attack | 36 | 1 foe | (Unique) Medium to severe Almighty attack to 1 foe. Damage increases based on the number of foes. | `sk_722` |
| 931 | 130 | Magatsuhi Plunder | Special | Magic attack | 35 | 1 ally | Drain HP from 1 ally. User's affinity resistances, skills, and Magatsuhi Skills will change depending on the drained ally. | `sk_989` |
| 933 | 132 | Magatsuhi Harvest | Special | Special attack | 0 | all allies |  | `EnemyOOMAGATOKI` |
| 934 | 133 | Big Bang | Almighty | Extra attack | 0 | all foes | Severe level-based Almighty attack to all foes. | `sk_702` |
| 935 | 134 | Freikugel EX | Almighty | Extra attack | 0 | 1 foe | Severe level-based Almighty attack to 1 foe. | `sk_704` |
| 936 | 135 | Soul Drain | Almighty | Extra attack | 0 | 1 foe | Heavy level-based Almighty HP/MP drain attack to 1 foe. | `sk_708` |
| 937 | 136 | Twilight Wave | Physical | Physical attack | 0 | all foes | Heavy Physical attack to all foes. Chance of inflicting Sleep. | `sk_046` |
| 938 | 137 | Eternal Prayer | Healing | Recovery | 0 | all allies | Fully restores HP and cures ailments for all allies. | `sk_912` |
| 939 | 138 | Waters of Youth | Healing | Recovery | 0 | self | Fully restores HP and MP for self. | `sk_914` |
| 940 | 139 | Accursed Poison | Ailment | Ailment attack | 0 | all foes | High chance of inflicting an ailment to all foes and lowers all stats by 1 rank for 3 turns. | `sk_804` |
| 941 | 140 | Rasetsu Feast | Support | Support | 0 | all foes | Lowers all stats of all foes to the minimum for 3 turns. | `sk_950` |
| 942 | 141 | Fairy Banquet | Support | Support | 0 | all allies | Raises all stats of all allies to the max for 3 turns. | `sk_944` |
| 943 | 142 | Shield of God | Support | Support | 0 | all allies | Greatly decreases damage to all allies until the next turn. | `sk_931` |
| 944 | 143 | Impaler's Glory | Support | Support | 0 | self | Greatly increases the damage of the next attack of self and adds Pierce effect. | `sk_960` |
| 945 | 144 | Dekajaon | Support | Support | 0 | all foes | Removes all stat buff effects on all foes, and returns ailment resistances to their original states. | `sk_977` |
| 946 | 145 | Call Allies | Special | Call | 66 | self |  | `CallReinforcement` |
| 950 | 149 | Magatsuhi Harvest | Special | Special attack | 0 | all allies |  | `EnemyOOMAGATOKI` |

## Unused IDs

The name label says `NOT USED` for these 185 IDs. They do have a record, but no name or help text, so a new skill should not take one without writing those too.

2, 4, 6, 15, 17, 19, 21, 30, 32, 34, 36, 45, 47, 49, 51, 141, 241, 290, 323-324, 344, 346, 351, 375-377, 387, 391, 393, 396, 400, 433, 445-446, 448-449, 453-463, 466-467, 473, 476, 482-488, 507-509, 512-530, 713-800, 827-829, 834-835, 846-847, 859-860, 876-878, 890, 932, 947-949
