# Miracle IDs

The Miracles are the records of `god_parameters` in the `god_parameter_data` table, and a Miracle's ID is its position there. The game asks for them by this number, and so can a Lua mod: `smtvv.god_parameter.IsLearningGodParameterSkill(145)`. [All functions for Miracles](../game/god_parameter.md).

- Category is the end of the `type` value: `KAKUSEI` is `E_GODPARAMETER_TYPE_KAKUSEI`, the Awakening page.
- Order is `sort_id`, the place inside the category. Glory is `required_point`, Level `required_level`; I have not found what the game checks against that one.
- Needs is the Miracle to learn first (`premise_god_skill`), Flag the [event flag](flags.md) that must be set (`premise_event_flag`).

The names are the `GodParameterName` entries `GP_NAME_NNN`, the descriptions the `GodParameterHelpMessage` entries `GP_HM_NNN`. A new Miracle starts at 146, and 254 is the last one the game can hold: [a new Miracle](../cases/new-miracle.md).

| ID | Name | Category | Order | Glory | Level | Needs | Flag | Description |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | Knowledge of Tools | HADOU | 1 | 150 | 1 |  |  | Allows your demons to use items during battle. |
| 2 | Unyielding Will | HADOU | 2 | 35 | 1 |  |  | When a guarding ally is attacked, the Magatsuhi Gauge increases a little. |
| 3 | Invigorating Defense | HADOU | 3 | 90 | 20 |  |  | An ally's MP will recover when guarding. |
| 11 | Vengeance | HADOU | 12 | 40 | 1 |  |  | The Magatsuhi Gauge greatly increases anytime an ally is incapacitated. |
| 13 | Forestall | HADOU | 13 | 5 | 1 |  |  | Slashing an enemy in the field will greatly increase the Magatsuhi Gauge at the start of a battle. |
| 14 | Constant Vigilance | HADOU | 14 | 100 | 20 |  |  | The Magatsuhi Gauge increases a little at the start of a battle. |
| 15 | Embolden | HADOU | 15 | 150 | 30 |  |  | Raises the amount added to Magatsuhi Gauge each turn. |
| 16 | Enhanced Summon | HADOU | 16 | 80 | 50 |  |  | Allies summoned in battle will have a random stat raised by 1 rank for 3 turns. (Togglable) |
| 17 | Dread | HADOU | 17 | 150 | 70 |  |  | All enemies will have a random stat lowered by 1 rank for 3 turns at the start of a battle. (Togglable) |
| 18 | Kindred Favor | HADOU | 19 | 35 | 10 |  |  | Talking with a demon while having that same demon in your party will prompt them to occasionally heal you in battle. |
| 19 | Articulate Discourse | HADOU | 20 | 65 | 40 |  |  | Talking with a demon uses 1/2 of a Press Turn Icon. |
| 20 | Pacification | HADOU | 21 | 90 | 40 |  |  | If a demon's mood sours mid-negotiation, they may forgive you. |
| 21 | Inspiring Covenant I | HADOU | 22 | 50 | 50 |  |  | Recruiting demons in battle will cause them to immediately level up. (Togglable) |
| 22 | Divine Persuasion | HADOU | 25 | 10 | 1 |  | 666 | Demons will sometimes join you unconditionally. (Togglable) |
| 23 | Divine Eminence | HADOU | 26 | 10 | 1 |  | 666 | Demons above the Nahobino's level can be recruited through negotiation. |
| 24 | Deathly Aura I | HADOU | 27 | 30 | 10 |  |  | Cornered demons may beg for their lives. |
| 25 | Deathly Aura II | HADOU | 28 | 50 | 20 | Deathly Aura I (24) |  | Demand Macca from cornered demons. |
| 26 | Deathly Aura III | HADOU | 29 | 70 | 30 | Deathly Aura II (25) |  | Demand Essence from cornered demons. |
| 27 | Hand of God | HUKUIN | 38 | 5 | 10 |  |  | Rare chance to acquire one extra relic. |
| 28 | Warrior's Conception | HUKUIN | 41 | 50 | 1 |  |  | Newly-fused demons will gain a stat bonus based on the stats of the demons fused. (Togglable) |
| 29 | Unforgotten Memories | HUKUIN | 42 | 65 | 10 |  |  | Newly-fused demons will gain EXP based on the stats of the demons fused. (Togglable) |
| 30 | Inheritance Violation | HUKUIN | 46 | 10 | 1 |  |  | A demon's starting skills can be overwritten during skill inheritance. |
| 31 | Rank Violation | HUKUIN | 47 | 10 | 1 |  |  | Level limitation for demon fusion is lifted. |
| 32 | Art of Essences I | HUKUIN | 48 | 30 | 1 |  |  | Allows an additional skill to be selected from Essences. |
| 33 | Art of Essences II | HUKUIN | 49 | 80 | 10 | Art of Essences I (32) |  | Allows up to two additional skills to be selected from Essences. |
| 34 | Art of Essences III | HUKUIN | 50 | 150 | 30 | Art of Essences II (33) |  | Unlocks all Essence skills. |
| 35 | Healer's Hospitality I | HUKUIN | 51 | 40 | 30 |  |  | The healing cost at leyline founts is reduced by 25%. |
| 36 | Healer's Hospitality II | HUKUIN | 52 | 100 | 60 | Healer's Hospitality I (35) |  | The healing cost at leyline founts is reduced by 50%. |
| 37 | Merchant's Hospitality I | HUKUIN | 53 | 60 | 20 |  |  | Item prices at the Cadaver's Hollow are reduced by 25%. |
| 38 | Merchant's Hospitality II | HUKUIN | 54 | 150 | 50 | Merchant's Hospitality I (37) |  | Item prices at the Cadaver's Hollow are reduced by 50%. |
| 39 | Summoner's Hospitality I | HUKUIN | 55 | 80 | 10 |  |  | The cost of summoning demons from the Demon Compendium is reduced by 10%. |
| 40 | Summoner's Hospitality II | HUKUIN | 56 | 150 | 40 | Summoner's Hospitality I (39) |  | The cost of summoning demons from the Demon Compendium is reduced by 30%. |
| 41 | Summoner's Hospitality III | HUKUIN | 57 | 300 | 70 | Summoner's Hospitality II (40) |  | The cost of summoning demons from the Demon Compendium is reduced by 50%. |
| 42 | Skill Manifestation | KAKUSEI | 59 | 50 | 1 |  |  | A demon ally may awaken to a new skill when leveling up. |
| 43 | Demonic Discipline | KAKUSEI | 60 | 150 | 20 |  |  | Increases the amount of EXP earned by allies in your stock after a battle. |
| 44 | Prayer of Strength | KAKUSEI | 61 | 250 | 70 |  |  | Additional +1 increase to an ally's Strength when leveling up. Only applies up to a certain level. (Togglable) |
| 45 | Prayer of Vitality | KAKUSEI | 62 | 150 | 50 |  |  | Additional +1 increase to an ally's Vitality when leveling up. Only applies up to a certain level. (Togglable) |
| 46 | Prayer of Magic | KAKUSEI | 63 | 250 | 70 |  |  | Additional +1 increase to an ally's Magic when leveling up. Only applies up to a certain level. (Togglable) |
| 47 | Prayer of Agility | KAKUSEI | 64 | 100 | 50 |  |  | Additional +1 increase to an ally's Agility when leveling up. Only applies up to a certain level. (Togglable) |
| 48 | Prayer of Luck | KAKUSEI | 65 | 100 | 50 |  |  | Additional +1 increase to an ally's Luck when leveling up. Only applies up to a certain level. (Togglable) |
| 49 | Empowering Cheer I | KAKUSEI | 66 | 5 | 1 |  |  | Half of MAX HP and MP are recovered when leveling up. |
| 50 | Empowering Cheer II | KAKUSEI | 67 | 50 | 30 | Empowering Cheer I (49) |  | HP and MP are fully recovered when leveling up. |
| 51 | Demon Proficiency I | KAKUSEI | 68 | 50 | 10 |  |  | Increases demon ally's skill slots by 1. |
| 52 | Demon Proficiency II | KAKUSEI | 69 | 100 | 20 | Demon Proficiency I (51) |  | Increases demon ally's skill slots by 1. |
| 53 | Demon Proficiency III | KAKUSEI | 70 | 150 | 40 | Demon Proficiency II (52) |  | Increases demon ally's skill slots by 1. |
| 54 | Demon Proficiency IV | KAKUSEI | 71 | 300 | 60 | Demon Proficiency III (53) |  | Increases demon ally's skill slots by 1. |
| 55 | Divine Garrison I | KAKUSEI | 76 | 10 | 1 |  |  | Increases demon stock by 1. |
| 56 | Divine Garrison II | KAKUSEI | 77 | 20 | 10 | Divine Garrison I (55) |  | Increases demon stock by 1. |
| 57 | Divine Garrison III | KAKUSEI | 78 | 50 | 20 | Divine Garrison II (56) |  | Increases demon stock by 2. |
| 58 | Divine Garrison IV | KAKUSEI | 79 | 65 | 30 | Divine Garrison III (57) |  | Increases demon stock by 2. |
| 59 | Divine Garrison V | KAKUSEI | 80 | 80 | 40 | Divine Garrison IV (58) |  | Increases demon stock by 2. |
| 60 | Divine Garrison VI | KAKUSEI | 81 | 90 | 60 | Divine Garrison V (59) |  | Increases demon stock by 2. |
| 61 | Divine Proficiency I | KAKUSEI | 72 | 30 | 10 |  |  | Increases the Nahobino's skill slots by 1. |
| 62 | Divine Proficiency II | KAKUSEI | 73 | 60 | 20 | Divine Proficiency I (61) |  | Increases the Nahobino's skill slots by 1. |
| 63 | Divine Proficiency III | KAKUSEI | 74 | 100 | 40 | Divine Proficiency II (62) |  | Increases the Nahobino's skill slots by 1. |
| 64 | Divine Proficiency IV | KAKUSEI | 75 | 150 | 60 | Divine Proficiency III (63) |  | Increases the Nahobino's skill slots by 1. |
| 65 | Almighty Mastery I | BANSYOU | 86 | 150 | 20 |  |  | Increases the Nahobino's Almighty skill potential by 1. |
| 66 | Almighty Mastery II | BANSYOU | 87 | 200 | 30 | Almighty Mastery I (65) |  | Increases the Nahobino's Almighty skill potential by 2. |
| 67 | Almighty Mastery III | BANSYOU | 88 | 300 | 40 | Almighty Mastery II (66) |  | Increases the Nahobino's Almighty skill potential by 2. |
| 68 | Almighty Mastery IV | BANSYOU | 89 | 400 | 50 | Almighty Mastery III (67) |  | Increases the Nahobino's Almighty skill potential by 2. |
| 69 | Almighty Mastery V | BANSYOU | 90 | 600 | 70 | Almighty Mastery IV (68) |  | Increases the Nahobino's Almighty skill potential by 2. |
| 70 | Physical Mastery I | BANSYOU | 91 | 150 | 20 |  |  | Increases the Nahobino's Physical skill potential by 1. |
| 71 | Physical Mastery II | BANSYOU | 92 | 200 | 30 | Physical Mastery I (70) |  | Increases the Nahobino's Physical skill potential by 2. |
| 72 | Physical Mastery III | BANSYOU | 93 | 300 | 40 | Physical Mastery II (71) |  | Increases the Nahobino's Physical skill potential by 2. |
| 73 | Physical Mastery IV | BANSYOU | 94 | 400 | 50 | Physical Mastery III (72) |  | Increases the Nahobino's Physical skill potential by 2. |
| 74 | Physical Mastery V | BANSYOU | 95 | 600 | 70 | Physical Mastery IV (73) |  | Increases the Nahobino's Physical skill potential by 2. |
| 75 | Fire Mastery I | BANSYOU | 96 | 35 | 1 |  |  | Increases the Nahobino's Fire skill potential by 1. |
| 76 | Fire Mastery II | BANSYOU | 97 | 60 | 10 | Fire Mastery I (75) |  | Increases the Nahobino's Fire skill potential by 2. |
| 77 | Fire Mastery III | BANSYOU | 98 | 80 | 20 | Fire Mastery II (76) |  | Increases the Nahobino's Fire skill potential by 2. |
| 78 | Fire Mastery IV | BANSYOU | 99 | 100 | 40 | Fire Mastery III (77) |  | Increases the Nahobino's Fire skill potential by 2. |
| 79 | Fire Mastery V | BANSYOU | 100 | 130 | 60 | Fire Mastery IV (78) |  | Increases the Nahobino's Fire skill potential by 2. |
| 80 | Ice Mastery I | BANSYOU | 101 | 35 | 1 |  |  | Increases the Nahobino's Ice skill potential by 1. |
| 81 | Ice Mastery II | BANSYOU | 102 | 60 | 10 | Ice Mastery I (80) |  | Increases the Nahobino's Ice skill potential by 2. |
| 82 | Ice Mastery III | BANSYOU | 103 | 80 | 20 | Ice Mastery II (81) |  | Increases the Nahobino's Ice skill potential by 2. |
| 83 | Ice Mastery IV | BANSYOU | 104 | 100 | 40 | Ice Mastery III (82) |  | Increases the Nahobino's Ice skill potential by 2. |
| 84 | Ice Mastery V | BANSYOU | 105 | 130 | 60 | Ice Mastery IV (83) |  | Increases the Nahobino's Ice skill potential by 2. |
| 85 | Electric Mastery I | BANSYOU | 106 | 35 | 1 |  |  | Increases the Nahobino's Electric skill potential by 1. |
| 86 | Electric Mastery II | BANSYOU | 107 | 60 | 10 | Electric Mastery I (85) |  | Increases the Nahobino's Electric skill potential by 2. |
| 87 | Electric Mastery III | BANSYOU | 108 | 80 | 20 | Electric Mastery II (86) |  | Increases the Nahobino's Electric skill potential by 2. |
| 88 | Electric Mastery IV | BANSYOU | 109 | 100 | 40 | Electric Mastery III (87) |  | Increases the Nahobino's Electric skill potential by 2. |
| 89 | Electric Mastery V | BANSYOU | 110 | 130 | 60 | Electric Mastery IV (88) |  | Increases the Nahobino's Electric skill potential by 2. |
| 90 | Force Mastery I | BANSYOU | 111 | 35 | 1 |  |  | Increases the Nahobino's Force skill potential by 1. |
| 91 | Force Mastery II | BANSYOU | 112 | 60 | 10 | Force Mastery I (90) |  | Increases the Nahobino's Force skill potential by 2. |
| 92 | Force Mastery III | BANSYOU | 113 | 80 | 20 | Force Mastery II (91) |  | Increases the Nahobino's Force skill potential by 2. |
| 93 | Force Mastery IV | BANSYOU | 114 | 100 | 40 | Force Mastery III (92) |  | Increases the Nahobino's Force skill potential by 2. |
| 94 | Force Mastery V | BANSYOU | 115 | 130 | 60 | Force Mastery IV (93) |  | Increases the Nahobino's Force skill potential by 2. |
| 95 | Light Mastery I | BANSYOU | 116 | 35 | 10 |  |  | Increases the Nahobino's Light skill potential by 1. |
| 96 | Light Mastery II | BANSYOU | 117 | 60 | 20 | Light Mastery I (95) |  | Increases the Nahobino's Light skill potential by 2. |
| 97 | Light Mastery III | BANSYOU | 118 | 80 | 30 | Light Mastery II (96) |  | Increases the Nahobino's Light skill potential by 2. |
| 98 | Light Mastery IV | BANSYOU | 119 | 100 | 40 | Light Mastery III (97) |  | Increases the Nahobino's Light skill potential by 2. |
| 99 | Light Mastery V | BANSYOU | 120 | 130 | 60 | Light Mastery IV (98) |  | Increases the Nahobino's Light skill potential by 2. |
| 100 | Dark Mastery I | BANSYOU | 121 | 35 | 10 |  |  | Increases the Nahobino's Dark skill potential by 1. |
| 101 | Dark Mastery II | BANSYOU | 122 | 60 | 20 | Dark Mastery I (100) |  | Increases the Nahobino's Dark skill potential by 2. |
| 102 | Dark Mastery III | BANSYOU | 123 | 80 | 30 | Dark Mastery II (101) |  | Increases the Nahobino's Dark skill potential by 2. |
| 103 | Dark Mastery IV | BANSYOU | 124 | 100 | 40 | Dark Mastery III (102) |  | Increases the Nahobino's Dark skill potential by 2. |
| 104 | Dark Mastery V | BANSYOU | 125 | 130 | 60 | Dark Mastery IV (103) |  | Increases the Nahobino's Dark skill potential by 2. |
| 105 | Recover Mastery I | BANSYOU | 126 | 60 | 1 |  |  | Increases the Nahobino's Healing skill potential by 1. |
| 106 | Recover Mastery II | BANSYOU | 127 | 120 | 20 | Recover Mastery I (105) |  | Increases the Nahobino's Healing skill potential by 2. |
| 107 | Recover Mastery III | BANSYOU | 128 | 200 | 50 | Recover Mastery II (106) |  | Increases the Nahobino's Healing skill potential by 2. |
| 108 | Support Mastery I | BANSYOU | 129 | 60 | 1 |  |  | Increases the Nahobino's Support skill potential by 1. |
| 109 | Support Mastery II | BANSYOU | 130 | 120 | 20 | Support Mastery I (108) |  | Increases the Nahobino's Support skill potential by 2. |
| 110 | Support Mastery III | BANSYOU | 131 | 200 | 50 | Support Mastery II (109) |  | Increases the Nahobino's Support skill potential by 2. |
| 111 | Ailment Mastery I | BANSYOU | 132 | 30 | 10 |  |  | Increases the Nahobino's Ailment skill potential by 1. |
| 112 | Ailment Mastery II | BANSYOU | 133 | 45 | 20 | Ailment Mastery I (111) |  | Increases the Nahobino's Ailment skill potential by 2. |
| 113 | Ailment Mastery III | BANSYOU | 134 | 60 | 30 | Ailment Mastery II (112) |  | Increases the Nahobino's Ailment skill potential by 2. |
| 114 | Ailment Mastery IV | BANSYOU | 135 | 80 | 40 | Ailment Mastery III (113) |  | Increases the Nahobino's Ailment skill potential by 2. |
| 115 | Ailment Mastery V | BANSYOU | 136 | 100 | 60 | Ailment Mastery IV (114) |  | Increases the Nahobino's Ailment skill potential by 2. |
| 116 | Art of Intervention | HADOU | 24 | 100 | 30 |  |  | Use a demon ally's action to speak with a demon. |
| 117 | Divine Amalgamation | HUKUIN | 45 | 20 | 10 |  |  | Allows the Nahobino to acquire affinity resistances from Essences during Essence Fusion. |
| 118 | Divine Garrison VII | KAKUSEI | 82 | 100 | 60 | Divine Garrison VI (60) |  | Increases demon stock by 2. |
| 119 | Divine Garrison VIII | KAKUSEI | 83 | 165 | 60 | Divine Garrison VII (118) |  | Increases demon stock by 3. |
| 120 | Divine Garrison IX | KAKUSEI | 84 | 200 | 60 | Divine Garrison VIII (119) |  | Increases demon stock by 3. |
| 121 | Magatsuhi Wellspring | HADOU | 4 | 150 | 10 |  |  | All allies will slightly recover HP and MP if the Magatsuhi Gauge is full at the start of a turn. (Togglable) |
| 122 | Vengeful Opportunist | HADOU | 5 | 30 | 10 |  |  | The Magatsuhi Gauge will slightly increase when guarding. |
| 123 | Fell Swoop | HADOU | 6 | 30 | 10 |  |  | The Magatsuhi Gauge will very slightly increase when inflicting WEAK or CRITICAL. |
| 124 | Counter Incentive: Resist | HADOU | 7 | 30 | 10 |  |  | The Magatsuhi Gauge will slightly increase when an ally's affinity resistance reduces damage from an enemy attack. |
| 125 | Counter Incentive: Null | HADOU | 8 | 50 | 10 |  |  | The Magatsuhi Gauge will increase when an ally Nulls, Drains, or Repels an enemy attack. |
| 126 | Race Transcendence | HADOU | 9 | 100 | 30 |  |  | Allows the Nahobino to use race-specific Magatsuhi Skills learned by other party members. |
| 127 | Magatsuhi Dispersion | HADOU | 10 | 80 | 30 |  |  | The enemy Omagatoki effect will end when an ally guards, evades, Nulls, Repels, or Drains an enemy attack. |
| 129 | Skillful Conservation | HADOU | 11 | 150 | 70 |  |  | Very slightly decreases the amount of Magatsuhi consumed when using Magatsuhi Skills. |
| 130 | Inspiring Covenant II | HADOU | 23 | 100 | 1 | Inspiring Covenant I (21) |  | Demons that level up via Inspiring Covenant I will gain a level-based stat bonus. |
| 131 | Deathly Aura IV | HADOU | 30 | 200 | 1 | Deathly Aura III (26) |  | Demand incense from cornered demons. |
| 132 | Frugal Soul I | HADOU | 31 | 40 | 1 |  |  | Reduces the amount of Macca demons demand in negotiation. |
| 133 | Frugal Soul II | HADOU | 32 | 100 | 1 | Frugal Soul I (132) |  | Greatly reduces the amount of Macca demons demand in negotiation. |
| 134 | Timeless Alliance | HADOU | 33 | 120 | 1 |  |  | If demon is registered in Demon Compendium, reduces Macca demanded in negotiation and forgives 1 negotiation failure. |
| 135 | Panoptes | HADOU | 34 | 40 | 1 |  |  | Greatly increases chance of gaining initiative when an enemy makes contact from behind in the field. |
| 136 | Portent of Peril | HADOU | 18 | 30 | 1 |  |  | If auto-battle is active when an ally reaches low HP or is incapacitated, auto-battle will stop. (Togglable) |
| 137 | Recalled Divinity | HUKUIN | 43 | 10 | 1 |  | 738 | If a newly-born demon is lower in level than the average of the demons fused, the level will be raised to that average. (Togglable) |
| 138 | Estoma Field I | HADOU | 36 | 30 | 1 |  |  | Enables the use of a barrier that will prevent enemy encounters. |
| 139 | Estoma Field II | HADOU | 37 | 90 | 1 | Estoma Field I (138) |  | Reduces the amount of the Magatsuhi Gauge consumed by Estoma Field. |
| 141 | Mutative Element | HUKUIN | 44 | 100 | 1 |  |  | Greatly increases the chance of fusion accidents. (Togglable) |
| 142 | Gathering Mastery | HUKUIN | 40 | 80 | 1 |  |  | Rare chance to acquire extra Macca or an extra item from indicated environmental gathering points. |
| 143 | Old World's Blessing | HUKUIN | 39 | 90 | 1 |  |  | Slightly replenishes party's HP and MP, and Magatsuhi Gauge when acquiring relics. |
| 144 | Majestic Aura | HADOU | 35 | 100 | 1 |  |  | Makes escape easier when spotted by enemies in the field. (Togglable) |
| 145 | Moral Transcendence | KAKUSEI | 85 | 999 | 1 |  | 740 | Extends the level cap for the Nahobino and his allies to 150. |
