# Item IDs

Item IDs, with the names and texts the game shows. The `item` tables, the drops in `nkm_base` and [the functions for items](../game/item_data.md) use these numbers. `&lt;item_tgt>` in a text is whom it is for, which the game fills in. Scene is what plays when the item is used in a battle.

The `ItemName` message at index N is item N, and the label starts with what kind of item it is. The kinds sit in blocks of IDs, and each block is its own table in `ItemTable`.

## Items (use) (IDs 1-220)

| ID | Name | What it does | Scene | ItemName label |
| --- | --- | --- | --- | --- |
| 1 | Life Stone | Slight HP recovery to &lt;item_tgt>. | `sk_900` | `ITEM_USE_01` |
| 2 | Chakra Drop | Slight fixed MP recovery to &lt;item_tgt>. | `sk_907` | `ITEM_USE_02` |
| 3 | Chakra Pot | Large fixed MP recovery to &lt;item_tgt>. | `sk_908` | `ITEM_USE_03` |
| 4 | Bead | Full HP recovery to &lt;item_tgt>. | `sk_902` | `ITEM_USE_04` |
| 5 | Bead Chain | Full HP recovery to &lt;item_tgt>. | `sk_905` | `ITEM_USE_05` |
| 6 | Soma | Full HP and MP recovery to &lt;item_tgt>. | `sk_909` | `ITEM_USE_06` |
| 7 | Revival Bead | Revives &lt;item_tgt> with half HP. | `sk_918` | `ITEM_USE_07` |
| 8 | Balm of Life | Revives &lt;item_tgt> with full HP. | `sk_919` | `ITEM_USE_08` |
| 9 | Amrita Soda | Cures status ailments on &lt;item_tgt>. | `sk_910` | `ITEM_USE_09` |
| 10 | Amrita Shower | Cures status ailments on &lt;item_tgt>. | `sk_911` | `ITEM_USE_10` |
| 11 | Medicine | Slight fixed HP recovery to &lt;item_tgt>. | `sk_900` | `ITEM_USE_11` |
| 12 | Ox Bezoar | Moderate fixed HP recovery to &lt;item_tgt>. | `sk_901` | `ITEM_USE_12` |
| 13 | Ambrosia | Large fixed HP recovery to &lt;item_tgt>. | `sk_901` | `ITEM_USE_13` |
| 14 | Muscle Drink | Recovers beyond MAX HP to &lt;item_tgt> but has a chance to inflict Charm/Confusion/Mirage. | `sk_902` | `ITEM_USE_14` |
| 15 | Life Stone Chain | Slight HP recovery to &lt;item_tgt>. | `sk_903` | `ITEM_USE_15` |
| 16 | Soma Drop | Moderate HP and MP recovery to &lt;item_tgt>. | `sk_909` | `ITEM_USE_16` |
| 17 | Fire Shard | Weak Fire attack to &lt;item_tgt>. | `sk_104` | `ITEM_USE_17` |
| 18 | Ice Shard | Weak Ice attack to &lt;item_tgt>. | `sk_204` | `ITEM_USE_18` |
| 19 | Elec Shard | Weak Electric attack to &lt;item_tgt>. | `sk_304` | `ITEM_USE_19` |
| 20 | Force Shard | Weak Force attack to &lt;item_tgt>. | `sk_404` | `ITEM_USE_20` |
| 21 | Light Shard | Weak Light attack to &lt;item_tgt>. Chance of instakill when striking weakness. | `sk_603` | `ITEM_USE_21` |
| 22 | Dark Shard | Weak Dark attack to &lt;item_tgt>. Chance of instakill when striking weakness. | `sk_503` | `ITEM_USE_22` |
| 23 | Fire Gem | Heavy Fire attack to &lt;item_tgt>. | `sk_102` | `ITEM_USE_23` |
| 24 | Ice Gem | Heavy Ice attack to &lt;item_tgt>. | `sk_202` | `ITEM_USE_24` |
| 25 | Elec Gem | Heavy Electric attack to &lt;item_tgt>. | `sk_302` | `ITEM_USE_25` |
| 26 | Force Gem | Heavy Force attack to &lt;item_tgt>. | `sk_402` | `ITEM_USE_26` |
| 27 | Light Gem | Heavy Light attack to &lt;item_tgt>. Chance of instakill when striking weakness. | `sk_601` | `ITEM_USE_27` |
| 28 | Dark Gem | Heavy Dark attack to &lt;item_tgt>. Chance of instakill when striking weakness. | `sk_501` | `ITEM_USE_28` |
| 37 | Poison Gem | Chance of inflicting Poison to &lt;item_tgt>. | `sk_803` | `ITEM_USE_37` |
| 38 | Sleep Gem | Chance of inflicting Sleep to &lt;item_tgt>. | `sk_801` | `ITEM_USE_38` |
| 39 | Confusion Gem | Chance of inflicting Confusion to &lt;item_tgt>. | `sk_807` | `ITEM_USE_39` |
| 40 | Mirage Gem | Chance of inflicting Mirage to &lt;item_tgt>. | `sk_813` | `ITEM_USE_40` |
| 41 | Seal Gem | Chance of inflicting Seal to &lt;item_tgt>. | `sk_811` | `ITEM_USE_41` |
| 42 | Charm Gem | Chance of inflicting Charm to &lt;item_tgt>. | `sk_809` | `ITEM_USE_42` |
| 43 | Charge Gem | Greatly increases the damage of the next Strength-based attack for &lt;item_tgt>. | `sk_956` | `ITEM_USE_43` |
| 44 | Concentrate Gem | Greatly increases the damage of the next Magic-based attack for &lt;item_tgt>. | `sk_957` | `ITEM_USE_44` |
| 45 | Critical Gem | Guarantees the next Strength-based attack for &lt;item_tgt> will be 100% accurate and a Critical hit. | `sk_958` | `ITEM_USE_45` |
| 46 | Spirit Drain Gem | Weak Almighty MP drain attack to &lt;item_tgt>. | `sk_707` | `ITEM_USE_46` |
| 47 | Life Drain Gem | Weak Almighty HP/MP drain attack to &lt;item_tgt>. | `sk_708` | `ITEM_USE_47` |
| 50 | Purge Charm | Negates stat buff effects on &lt;item_tgt>. | `sk_945` | `ITEM_USE_50` |
| 51 | Dispel Charm | Negates stat debuff effects on &lt;item_tgt>. | `sk_951` | `ITEM_USE_51` |
| 52 | Attack Mirror | Reflects a Physical attack once for &lt;item_tgt> for 1 turn. | `sk_953` | `ITEM_USE_52` |
| 53 | Magic Mirror | Reflects a Magic attack once for &lt;item_tgt> for 1 turn. | `sk_954` | `ITEM_USE_53` |
| 55 | Spyglass | Displays info for &lt;item_tgt>. |  | `ITEM_USE_55` |
| 59 | Gold Card | A golden card with a brilliant shine. Can be offered during demon negotiation. |  | `ITEM_USE_59` |
| 60 | Whittled Goat | When the Nahobino's HP reaches 0, the item is sacrificed to revive him at full HP. |  | `ITEM_USE_60` |
| 61 | Smoke Ball | Guarantees escape from battle upon use. | `sk_981` | `ITEM_USE_61` |
| 62 | Phys Dampener | Nullifies a Physical attack against &lt;item_tgt> once for 1 turn. | `sk_941` | `ITEM_USE_62` |
| 63 | Fire Dampener | Nullifies a Fire attack against &lt;item_tgt> once for 1 turn. | `sk_947` | `ITEM_USE_63` |
| 64 | Ice Dampener | Nullifies an Ice attack against &lt;item_tgt> once for 1 turn. | `sk_952` | `ITEM_USE_64` |
| 65 | Elec Dampener | Nullifies an Electric attack against &lt;item_tgt> once for 1 turn. | `sk_961` | `ITEM_USE_65` |
| 66 | Force Dampener | Nullifies a Force attack against &lt;item_tgt> once for 1 turn. | `sk_962` | `ITEM_USE_66` |
| 67 | Light Dampener | Nullifies a Light attack against &lt;item_tgt> once for 1 turn. | `sk_971` | `ITEM_USE_67` |
| 68 | Dark Dampener | Nullifies a Dark attack against &lt;item_tgt> once for 1 turn. | `sk_955` | `ITEM_USE_68` |
| 70 | Return Pillar | Return to the last visited leyline fount. Item is not consumed upon use. |  | `ITEM_USE_70` |
| 72 | Attract Pipe | Prevents enemies from fleeing in the field and increases chance of consecutive encounters until the next new moon. |  | `ITEM_USE_72` |
| 73 | Miracle Ice | Slight HP recovery to &lt;item_tgt> during battle. Item is not consumed upon use. | `sk_901` | `ITEM_USE_73` |
| 74 | Chakra Elixir | Very slight MP recovery to &lt;item_tgt> during battle. Item is not consumed upon use. | `sk_907` | `ITEM_USE_74` |
| 75 | Curative Cattail | Cures ailments on &lt;item_tgt>. Item is not consumed upon use. | `sk_910` | `ITEM_USE_75` |
| 76 | Soul-Return | Revives &lt;item_tgt> during battle. Item is not consumed upon use. | `sk_918` | `ITEM_USE_76` |
| 77 | Blessed Fan | Minimal Light attack to &lt;item_tgt>. Chance of instakill when striking weakness. Item is not consumed upon use. | `sk_600` | `ITEM_USE_77` |
| 78 | Eye of Balor | Minimal Dark attack to &lt;item_tgt>. Chance of instakill when striking weakness. Item is not consumed upon use. | `sk_500` | `ITEM_USE_78` |
| 79 | Spyscope | Displays info for &lt;item_tgt>. Item is not consumed upon use. |  | `ITEM_USE_79` |
| 80 | Haraedo Bead | Very slight HP recovery to &lt;item_tgt> during battle. Item is not consumed upon use. | `sk_903` | `ITEM_USE_80` |
| 81 | Gleam Grenade | Weak Almighty attack to &lt;item_tgt>. Item is not consumed upon use. | `sk_700` | `ITEM_USE_81` |
| 82 | Gospel | Increases the Nahobino's level by 1. |  | `ITEM_USE_82` |
| 83 | Grimoire | Increases a demon's level by 1 if that demon's level is lower than the Nahobino's. |  | `ITEM_USE_83` |
| 84 | Health Balm | Increases the Nahobino's MAX HP. |  | `ITEM_USE_84` |
| 85 | Stamina Balm | Increases the Nahobino's MAX MP. |  | `ITEM_USE_85` |
| 86 | Strength Balm | Increases the Nahobino's Strength by 1. |  | `ITEM_USE_86` |
| 87 | Magic Balm | Increases the Nahobino's Magic by 1. |  | `ITEM_USE_87` |
| 88 | Vitality Balm | Increases the Nahobino's Vitality by 1. |  | `ITEM_USE_88` |
| 89 | Agility Balm | Increases the Nahobino's Agility by 1. |  | `ITEM_USE_89` |
| 90 | Luck Balm | Increases the Nahobino's Luck by 1. |  | `ITEM_USE_90` |
| 91 | Health Incense | Increases a demon's MAX HP. |  | `ITEM_USE_91` |
| 92 | Stamina Incense | Increases a demon's MAX MP. |  | `ITEM_USE_92` |
| 93 | Strength Incense | Increases a demon's Strength by 1. |  | `ITEM_USE_93` |
| 94 | Magic Incense | Increases a demon's Magic by 1. |  | `ITEM_USE_94` |
| 95 | Vitality Incense | Increases a demon's Vitality by 1. |  | `ITEM_USE_95` |
| 96 | Agility Incense | Increases a demon's Agility by 1. |  | `ITEM_USE_96` |
| 97 | Luck Incense | Increases a demon's Luck by 1. |  | `ITEM_USE_97` |
| 98 | Battle Sutra | Increases a demon's Physical potential by 1. (max: +9) |  | `ITEM_USE_98` |
| 99 | Fire Sutra | Increases a demon's Fire potential by 1. (max: +9) |  | `ITEM_USE_99` |
| 100 | Ice Sutra | Increases a demon's Ice potential by 1. (max: +9) |  | `ITEM_USE_100` |
| 101 | Elec Sutra | Increases a demon's Electric potential by 1. (max: +9) |  | `ITEM_USE_101` |
| 102 | Force Sutra | Increases a demon's Force potential by 1. (max: +9) |  | `ITEM_USE_102` |
| 103 | Light Sutra | Increases a demon's Light potential by 1. (max: +9) |  | `ITEM_USE_103` |
| 104 | Dark Sutra | Increases a demon's Dark potential by 1. (max: +9) |  | `ITEM_USE_104` |
| 105 | Destruction Sutra | Increases a demon's Almighty potential by 1. (max: +9) |  | `ITEM_USE_105` |
| 106 | Healing Sutra | Increases a demon's healing potential by 1. (max: +5) |  | `ITEM_USE_106` |
| 107 | Aiding Sutra | Increases a demon's support potential by 1. (max: +5) |  | `ITEM_USE_107` |
| 108 | Calamity Sutra | Increases a demon's ailment potential by 1. (max: +9) |  | `ITEM_USE_108` |
| 109 | Small Glory Crystal | Grants 10 Glory. |  | `ITEM_USE_109` |
| 110 | Large Glory Crystal | Grants 100 Glory. |  | `ITEM_USE_110` |
| 111 | Simple Demon Box | A mysterious box with intriguing decorations. Can be offered to demons in a demon haunt. |  | `ITEM_USE_111` |
| 112 | Lavish Demon Box | A mysterious box with glamorous decorations. Can be offered to demons in a demon haunt. |  | `ITEM_USE_112` |
| 113 | New Testament Tablet | Allows the Nahobino to reallocate his stat points. |  | `ITEM_USE_113` |

## Essences (IDs 311-615)

The Demon column is the demon ID the essence belongs to.

| ID | Name | Demon | What it does | ItemName label |
| --- | --- | --- | --- | --- |
| 311 | Khonsu's Essence | 7 | Phys/Fire/Light attack skills. Strong against Light. | `ITEM_UTSUSEMI_001` |
| 312 | Zeus's Essence | 8 | Attack/support/passive skills, many associated with Electric. Strong against Elec/Light/Dark. | `ITEM_UTSUSEMI_002` |
| 313 | Odin's Essence | 9 | Mostly Phys/Elec attack skills. Strong against Elec/Dark. | `ITEM_UTSUSEMI_003` |
| 314 | Mitra's Essence | 11 | Attack/recovery/support/passive skills. Strong against Light. | `ITEM_UTSUSEMI_004` |
| 315 | Atavaka's Essence | 12 | Mostly Light attack skills. Strong against Light/Dark. | `ITEM_UTSUSEMI_005` |
| 316 | Horus's Essence | 13 | Attack/recovery/support/passive skills. Strong against Light. | `ITEM_UTSUSEMI_006` |
| 317 | Thoth's Essence | 14 | Mostly passive skills; some attack/support as well. Strong against Fire. | `ITEM_UTSUSEMI_007` |
| 318 | Khonsu Ra's Essence | 15 | Almighty/Fire/Light attack skills. Strong against Light/Dark/Seal. | `ITEM_UTSUSEMI_008` |
| 319 | Vishnu's Essence | 16 | Mostly attacks skills; some recovery/passive as well. Strong against Light/Dark. | `ITEM_UTSUSEMI_009` |
| 320 | Baal's Essence | 17 | Attack/ailment/support/passive skills. Strong against Elec/Light. | `ITEM_UTSUSEMI_010` |
| 321 | Demeter's Essence | 19 | Attack/recovery/support/passive skills. Strong against Light/Dark. | `ITEM_UTSUSEMI_011` |
| 322 | Anahita's Essence | 20 | Attack/recovery/support/passive skills. Strong against Ice/Light. | `ITEM_UTSUSEMI_012` |
| 323 | Lakshmi's Essence | 21 | Attack/ailment/recovery/support/passive skills. Strong against Light/Charm. | `ITEM_UTSUSEMI_013` |
| 324 | Norn's Essence | 22 | Recovery/support skills. Strong against Dark. | `ITEM_UTSUSEMI_014` |
| 325 | Idun's Essence | 23 | Attack/ailment/recovery/passive skills. Strong against Light. | `ITEM_UTSUSEMI_015` |
| 326 | Sarasvati's Essence | 24 | Attack/ailment/support skills. Strong against Ice/Charm. | `ITEM_UTSUSEMI_016` |
| 327 | Ishtar's Essence | 25 | Attack/recovery/support/passive skills. Strong against Elec/Light. | `ITEM_UTSUSEMI_017` |
| 328 | Scathach's Essence | 26 | Mostly attacks skills; some recovery/ailment/passive as well. Strong against Force. | `ITEM_UTSUSEMI_018` |
| 329 | Parvati's Essence | 27 | Attack/recovery/support/passive skills. Strong against Confusion. | `ITEM_UTSUSEMI_019` |
| 330 | Ame-no-Uzume's Essence | 28 | Mostly Electric attack skills. Strong against Electric. | `ITEM_UTSUSEMI_020` |
| 331 | Fortuna's Essence | 29 | Attack/recovery/support/passive skills. Strong against Force. | `ITEM_UTSUSEMI_021` |
| 332 | Maria's Essence | 30 | Mostly recovery skills; some attack/support/passive as well. Strong against Force/Light/Sleep. | `ITEM_UTSUSEMI_022` |
| 333 | Artemis's Essence | 31 | Mostly Physical attack skills. Strong against Ice/Elec. | `ITEM_UTSUSEMI_023` |
| 334 | Hanuman's Essence | 34 | Mostly attack skills; some recovery/passive as well. Strong against Force. | `ITEM_UTSUSEMI_024` |
| 335 | Fionn's Essence | 35 | Mostly attack skills. Strong against Fire/Sleep/Seal. | `ITEM_UTSUSEMI_025` |
| 336 | Cu Chulainn's Essence | 36 | Mostly Phys/Force attack skills. Strong against Force. | `ITEM_UTSUSEMI_026` |
| 337 | Kurama Tengu's Essence | 37 | Phys/Force/Light attack skills. Strong against Force. | `ITEM_UTSUSEMI_027` |
| 338 | Amanozako's Essence | 38 | Elec/Force/Almighty attack skills. Strong against Elec/Force. | `ITEM_UTSUSEMI_028` |
| 339 | Koppa Tengu's Essence | 42 | Mostly Force attack and support skills. Slightly strong against Force/Sleep. | `ITEM_UTSUSEMI_029` |
| 340 | Apsaras's Essence | 43 | Mostly Ice attack skills; some recovery/support as well. Strong against Charm. | `ITEM_UTSUSEMI_030` |
| 341 | Agathion's Essence | 44 | Mostly Electric attack skills; some recovery/support as well. Strong against Electric. | `ITEM_UTSUSEMI_031` |
| 342 | Mandrake's Essence | 45 | Only Phys/Elec attack skills. Slightly strong against Electric. | `ITEM_UTSUSEMI_032` |
| 343 | Titania's Essence | 51 | Attack/ailment/recovery/support/passive skills. Strong against Light. | `ITEM_UTSUSEMI_033` |
| 344 | Oberon's Essence | 52 | Attack/recovery/support skills. Strong against Force. | `ITEM_UTSUSEMI_034` |
| 345 | Silky's Essence | 53 | Attack/recovery/support/passive skills. Strong against Ice/Sleep. | `ITEM_UTSUSEMI_035` |
| 346 | Setanta's Essence | 54 | Mostly Physical attack skills. Strong against Force. | `ITEM_UTSUSEMI_036` |
| 347 | Kelpie's Essence | 55 | Attack/ailment/recovery/support/passive skills. Strong against Mirage. | `ITEM_UTSUSEMI_037` |
| 348 | High Pixie's Essence | 56 | Attack/recovery/support skills. Slightly strong against Force/Confusion/Seal. | `ITEM_UTSUSEMI_038` |
| 349 | Jack-o'-Lantern's Essence | 57 | Mostly Fire attack skills. Strong against Fire. | `ITEM_UTSUSEMI_039` |
| 350 | Jack Frost's Essence | 58 | Mostly Ice attack skills. Strong against Ice. | `ITEM_UTSUSEMI_040` |
| 351 | Pixie's Essence | 59 | Mostly recovery skills; some attack/support as well. Slightly strong against Force. | `ITEM_UTSUSEMI_041` |
| 352 | Queen Medb's Essence | 64 | Mostly attack skills. Strong against Force. | `ITEM_UTSUSEMI_042` |
| 353 | Succubus's Essence | 65 | Attack/ailment/support/passive skills. Strong against Ice/Charm/Sleep. | `ITEM_UTSUSEMI_043` |
| 354 | Kaiwan's Essence | 66 | Attack/ailment/support/passive skills. Strong against Dark. | `ITEM_UTSUSEMI_044` |
| 355 | Lilim's Essence | 67 | Mostly Electric attack skills. Strong against Elec/Charm. | `ITEM_UTSUSEMI_045` |
| 356 | Incubus's Essence | 68 | Mostly Physical attack skills with ailment effects. Strong against Charm. | `ITEM_UTSUSEMI_046` |
| 357 | Mokoi's Essence | 69 | Mostly ailment skills. Slightly strong against Electric. | `ITEM_UTSUSEMI_047` |
| 358 | Sandman's Essence | 70 | Mostly Phys/Ice/Force attack skills. Strong against Sleep. | `ITEM_UTSUSEMI_048` |
| 359 | Lilith's Essence | 71 | Mostly Almighty attack skills. Slightly strong against Fire/Ice/Elec/Dark. | `ITEM_UTSUSEMI_049` |
| 360 | Black Frost's Essence | 72 | Mostly attack skills of 3 different affinities. Strong against Ice/Dark. | `ITEM_UTSUSEMI_050` |
| 361 | Nuwa's Essence | 75 | Mostly Force attack skills. Strong against Force/Charm. | `ITEM_UTSUSEMI_051` |
| 362 | Amon's Essence | 76 | Mostly attack skills; some support/passive as well. Strong against Fire. | `ITEM_UTSUSEMI_052` |
| 363 | Mara's Essence | 77 | Attack/ailment/support skills. Strong against Elec/Charm. | `ITEM_UTSUSEMI_053` |
| 364 | Mephisto's Essence | 78 | Attack/ailment/support skills. Strong against Phys/Dark. | `ITEM_UTSUSEMI_054` |
| 365 | Chi You's Essence | 79 | Mostly Physical attack skills. Strong against Force/Ice. | `ITEM_UTSUSEMI_055` |
| 366 | Surt's Essence | 80 | Phys/Fire attack skills. Strong against Fire. | `ITEM_UTSUSEMI_056` |
| 367 | Beelzebub's Essence | 81 | Ice/Elec/Dark attack skills. Strong against Elec/Dark. | `ITEM_UTSUSEMI_057` |
| 368 | Arioch's Essence | 82 | Mostly Phys/Ice attack skills. Strong against Ice. | `ITEM_UTSUSEMI_058` |
| 369 | Belial's Essence | 83 | Mostly Phys/Fire/Dark attack skills. Strong against Fire/Dark. | `ITEM_UTSUSEMI_059` |
| 370 | Abaddon's Essence | 84 | Mostly Phys attack/passive skills. Strong against Fire. | `ITEM_UTSUSEMI_060` |
| 371 | Moloch's Essence | 85 | Mostly Phys/Fire/Dark attack skills. Strong against Fire. | `ITEM_UTSUSEMI_061` |
| 372 | Belphegor's Essence | 86 | Attack/support skills. Strong against Ice/Dark. | `ITEM_UTSUSEMI_062` |
| 373 | King Frost's Essence | 87 | Attack/support skills. Strong against Ice. | `ITEM_UTSUSEMI_063` |
| 374 | Mithras's Essence | 88 | Mostly attack skills; some support/passive as well. Strong against Fire/Light. | `ITEM_UTSUSEMI_064` |
| 375 | Loki's Essence | 89 | Mostly Fire/Ice/Elec/Force attack skills. Strong against Ice. | `ITEM_UTSUSEMI_065` |
| 376 | Huang Long's Essence | 94 | Attack/recovery/support/passive skills. Strong against Light. | `ITEM_UTSUSEMI_066` |
| 377 | Quetzalcoatl's Essence | 95 | Attack/support skills. Strong against Fire. | `ITEM_UTSUSEMI_067` |
| 378 | Qinglong's Essence | 96 | Mostly attack skills; some support/passive as well. Strong against Force. | `ITEM_UTSUSEMI_068` |
| 379 | Xuanwu's Essence | 97 | Mostly attack skills; some support as well. Strong against Ice. | `ITEM_UTSUSEMI_069` |
| 380 | Ananta's Essence | 98 | Mostly Strength-based attack skills. Strong against Ice/Elec/Light. | `ITEM_UTSUSEMI_070` |
| 381 | Yamata-no-Orochi's Essence | 103 | Strength-based attack/passive skills. Strong against Fire/Ice. | `ITEM_UTSUSEMI_071` |
| 382 | Naga Raja's Essence | 104 | Mostly Phys/Ice/Elec attack skills. Strong against Electric. | `ITEM_UTSUSEMI_072` |
| 383 | Yurlungur's Essence | 105 | Attack/recovery/support/passive skills. Strong against Electric. | `ITEM_UTSUSEMI_073` |
| 384 | Naga's Essence | 106 | Mostly Physical attack skills. Strong against Elec/Seal. | `ITEM_UTSUSEMI_074` |
| 385 | Vasuki's Essence | 111 | Attack/ailment/passive skills. Strong against Ice. | `ITEM_UTSUSEMI_075` |
| 386 | Seth's Essence | 112 | Mostly Phys/Elec/Force attack skills. Strong against Electric. | `ITEM_UTSUSEMI_076` |
| 387 | Basilisk's Essence | 113 | Attack/ailment/support/passive skills. Slightly strong against Fire/Ice/Poison. | `ITEM_UTSUSEMI_077` |
| 388 | Aitvaras's Essence | 114 | Fire attack/support skills. Strong against Fire. | `ITEM_UTSUSEMI_078` |
| 389 | Hydra's Essence | 115 | Mostly Physical attack skills. Strong against Fire. | `ITEM_UTSUSEMI_079` |
| 390 | Fafnir's Essence | 116 | Mostly ailment skills; some attack/passive as well. Strong against Poison. | `ITEM_UTSUSEMI_080` |
| 391 | Barong's Essence | 119 | Attack/support/passive skills. Strong against Elec/Light. | `ITEM_UTSUSEMI_081` |
| 392 | Anubis's Essence | 120 | Attack/support skills. Strong against Light. | `ITEM_UTSUSEMI_082` |
| 393 | Makami's Essence | 121 | Attack/recovery/support/passive skills. Slightly strong against Light. | `ITEM_UTSUSEMI_083` |
| 394 | Baihu's Essence | 126 | Mostly Phys/Elec attack skills. Strong against Electric. | `ITEM_UTSUSEMI_084` |
| 395 | Chimera's Essence | 127 | Mostly Strength-based Phys attack skills. Strong against Electric. | `ITEM_UTSUSEMI_085` |
| 396 | Cironnup's Essence | 128 | Mostly attack skills; some support/passive as well. Slightly strong against Fire/Ice/Light. | `ITEM_UTSUSEMI_086` |
| 397 | Shiisaa's Essence | 129 | Mostly Phys/Elec attack skills. Slightly strong against Elec/Force. | `ITEM_UTSUSEMI_087` |
| 398 | Cerberus's Essence | 134 | Mostly Physical attack skills. Strong against Fire. | `ITEM_UTSUSEMI_088` |
| 399 | Orthrus's Essence | 135 | Mostly Phys/Fire attack skills. Strong against Fire. | `ITEM_UTSUSEMI_089` |
| 400 | Loup-garou's Essence | 136 | Mostly Physical attack skills. Strong against Electric. | `ITEM_UTSUSEMI_090` |
| 401 | Nekomata's Essence | 137 | Mostly Physical attack skills. Strong against Force. | `ITEM_UTSUSEMI_091` |
| 402 | Inugami's Essence | 138 | Attack/support/passive skills. Strong against Fire. | `ITEM_UTSUSEMI_092` |
| 403 | Orobas's Essence | 139 | Mostly Phys/Fire/Dark/Almighty attack skills. Strong against Confusion. | `ITEM_UTSUSEMI_093` |
| 404 | Cait Sith's Essence | 140 | Attack/recovery skills. Slightly strong against Electric. | `ITEM_UTSUSEMI_094` |
| 405 | Bugs's Essence | 144 | Attack/ailment/support/passive skills. Strong against Dark. | `ITEM_UTSUSEMI_095` |
| 406 | Nue's Essence | 145 | Mostly Phys/Elec attack skills. Strong against Electric. | `ITEM_UTSUSEMI_096` |
| 407 | Bicorn's Essence | 146 | Attack/support/passive skills. Strong against Dark. | `ITEM_UTSUSEMI_097` |
| 408 | Mothman's Essence | 147 | Attack/ailment/recovery/support skills. Strong against Electric. | `ITEM_UTSUSEMI_098` |
| 409 | Hayataro's Essence | 152 | Attack/recovery/support/passive skills. Strong against Electric. | `ITEM_UTSUSEMI_099` |
| 410 | Flaemis's Essence | 155 | Fire attack/ailment skills. Slightly strong against Fire. | `ITEM_UTSUSEMI_100` |
| 411 | Aquans's Essence | 156 | Ice attack/ailment skills. Slightly strong against Ice. | `ITEM_UTSUSEMI_101` |
| 412 | Aeros's Essence | 157 | Force attack/ailment skills. Slightly strong against Force. | `ITEM_UTSUSEMI_102` |
| 413 | Erthys's Essence | 158 | Electric attack/ailment skills. Slightly strong against Electric. | `ITEM_UTSUSEMI_103` |
| 418 | Black Ooze's Essence | 171 | Attack/ailment/passive skills. Slightly strong against Physical. | `ITEM_UTSUSEMI_108` |
| 419 | Legion's Essence | 172 | Attack/ailment/passive skills. Strong against Dark. | `ITEM_UTSUSEMI_109` |
| 420 | Slime's Essence | 173 | Attack/ailment skills. Slightly strong against Poison. | `ITEM_UTSUSEMI_110` |
| 421 | Shiva's Essence | 178 | Mostly Phys/Fire/Elec attack skills. Strong against Fire/Elec. | `ITEM_UTSUSEMI_111` |
| 422 | Mot's Essence | 179 | Mostly Fire/Force/Dark attack skills. Strong against Fire/Dark. | `ITEM_UTSUSEMI_112` |
| 423 | Zaou-Gongen's Essence | 180 | Attack/passive skills. Strong against Charm/Confusion/Mirage/Sleep. | `ITEM_UTSUSEMI_113` |
| 424 | Asura's Essence | 181 | Mostly Physical attack skills. Strong against Fire/Light. | `ITEM_UTSUSEMI_114` |
| 425 | Chernobog's Essence | 182 | Attack/passive skills. Strong against Dark. | `ITEM_UTSUSEMI_115` |
| 426 | Dionysus's Essence | 183 | Mostly attack skills. Strong against Fire/Charm. | `ITEM_UTSUSEMI_116` |
| 427 | Danu's Essence | 188 | Attack/support/passive skills. Strong against Light. | `ITEM_UTSUSEMI_117` |
| 428 | Inanna's Essence | 189 | Almighty attack/support skills. Strong against Fire/Ice/Elec/Force. | `ITEM_UTSUSEMI_118` |
| 429 | Kali's Essence | 190 | Mostly Physical attack skills. Strong against Fire/Dark. | `ITEM_UTSUSEMI_119` |
| 430 | Cybele's Essence | 191 | Attack/ailment/recovery/passive skills. Strong against Light. | `ITEM_UTSUSEMI_120` |
| 431 | Skadi's Essence | 192 | Mostly Force/Dark attack skills. Strong against Dark/Seal. | `ITEM_UTSUSEMI_121` |
| 432 | Isis's Essence | 193 | Attack/recovery/support skills. Strong against Electric. | `ITEM_UTSUSEMI_122` |
| 433 | Kikuri-Hime's Essence | 194 | Attack/recovery/support/passive skills. Strong against Force. | `ITEM_UTSUSEMI_123` |
| 434 | Hariti's Essence | 195 | Mostly attack skills; some ailment/recovery as well. Strong against Dark. | `ITEM_UTSUSEMI_124` |
| 435 | Nuwa's Essence | 197 | Mostly Ice/Elec/Force attack skills. Strong against Force/Charm. | `ITEM_UTSUSEMI_125` |
| 436 | Alilat's Essence | 198 | Mostly support skills; some attack/recovery as well. Strong against Poison/Sleep/Seal. | `ITEM_UTSUSEMI_126` |
| 437 | Thor's Essence | 200 | Mostly Phys/Elec attack skills. Strong against Electric. | `ITEM_UTSUSEMI_127` |
| 438 | Futsunushi's Essence | 201 | Mostly Phys attack/support/passive skills. Strong against Confusion/Mirage. | `ITEM_UTSUSEMI_128` |
| 439 | Attis's Essence | 202 | Mostly attack skills; some recovery/support/passive as well. Strong against Fire. | `ITEM_UTSUSEMI_129` |
| 440 | Bishamonten's Essence | 203 | Mostly attack/support skills. Strong against Fire/Light. | `ITEM_UTSUSEMI_130` |
| 441 | Jikokuten's Essence | 204 | Attack/support/ailment/passive skills. Strong against Ice. | `ITEM_UTSUSEMI_131` |
| 442 | Koumokuten's Essence | 205 | Mostly attack; support/passive as well. Strong against Force. | `ITEM_UTSUSEMI_132` |
| 443 | Zouchouten's Essence | 206 | Attack/support skills. Strong against Light. | `ITEM_UTSUSEMI_133` |
| 444 | Arahabaki's Essence | 211 | Attack/support/passive skills. Strong against Physical. | `ITEM_UTSUSEMI_134` |
| 445 | Oyamatsumi's Essence | 212 | Attack/recovery/support skills. Strong against Dark. | `ITEM_UTSUSEMI_135` |
| 446 | Kushinada-Hime's Essence | 213 | Attack/recovery/support/passive skills. Strong against Light. | `ITEM_UTSUSEMI_136` |
| 447 | Sukuna-Hikona's Essence | 214 | Mostly attack skills; some support/passive as well. Strong against Ice. | `ITEM_UTSUSEMI_137` |
| 448 | Okuninushi's Essence | 215 | Attack/recovery/support skills. Slightly strong against Light/Dark. | `ITEM_UTSUSEMI_138` |
| 449 | Take-Minakata's Essence | 216 | Mostly attack skills; some support/passive as well. Slightly strong against Electric. | `ITEM_UTSUSEMI_139` |
| 450 | Ganesha's Essence | 221 | Mostly Strength-based attack skills. Strong against Force. | `ITEM_UTSUSEMI_140` |
| 451 | Siegfried's Essence | 222 | Mostly Physical attack skills. Strong against Physical. | `ITEM_UTSUSEMI_141` |
| 452 | Valkyrie's Essence | 223 | Attack/passive skills. Strong against Light. | `ITEM_UTSUSEMI_142` |
| 453 | Yoshitsune's Essence | 224 | Attack/passive skills. Strong against Mirage. | `ITEM_UTSUSEMI_143` |
| 454 | Neko Shogun's Essence | 225 | Attack/recovery/support skills. Strong against Electric. | `ITEM_UTSUSEMI_144` |
| 455 | Mada's Essence | 231 | Mostly Phys/Fire attack skills; some recovery/support/passive as well. Strong against Fire/Dark. | `ITEM_UTSUSEMI_145` |
| 456 | Girimekhala's Essence | 232 | Attack/ailment/support/passive skills. Strong against Physical. | `ITEM_UTSUSEMI_146` |
| 457 | Pazuzu's Essence | 233 | Attack/ailment/support/passive skills. Strong against Dark. | `ITEM_UTSUSEMI_147` |
| 458 | Mishaguji's Essence | 234 | Mostly attack skills of 3 different affinities. Strong against Elec/Dark. | `ITEM_UTSUSEMI_148` |
| 459 | Baphomet's Essence | 235 | Mostly Dark attack/support/passive skills. Strong against Dark. | `ITEM_UTSUSEMI_149` |
| 460 | Lahmu's Essence | 236 | Mostly attack skills of 5 different affinities. Strong against Dark/Confusion. | `ITEM_UTSUSEMI_150` |
| 461 | Abdiel's Essence | 240 | Mostly Phys/Elec/Force/Light attack skills. Strong against Light. | `ITEM_UTSUSEMI_151` |
| 462 | Metatron's Essence | 241 | Attack/support/passive skills. Strong against Light. | `ITEM_UTSUSEMI_152` |
| 463 | Michael's Essence | 242 | Mostly Phys/Fire/Almighty attack skills. Strong against Fire/Light. | `ITEM_UTSUSEMI_153` |
| 464 | Gabriel's Essence | 243 | Mostly Ice attack/recovery/passive skills. Strong against Light/Ice. | `ITEM_UTSUSEMI_154` |
| 465 | Sraosha's Essence | 244 | Attack/recovery/support/passive skills. Strong against Light. | `ITEM_UTSUSEMI_155` |
| 466 | Raphael's Essence | 245 | Attack/ailment/recovery/passive skills. Strong against Force/Light. | `ITEM_UTSUSEMI_156` |
| 467 | Sandalphon's Essence | 246 | Mostly attack skills of 3 different affinities. Strong against Elec/Light. | `ITEM_UTSUSEMI_157` |
| 468 | Uriel's Essence | 247 | Mostly Phys/Fire/Elec/Light attack skills. Strong against Fire/Light. | `ITEM_UTSUSEMI_158` |
| 469 | Camael's Essence | 248 | Mostly Phys/Fire/Light attack skills. Strong against Light. | `ITEM_UTSUSEMI_159` |
| 470 | Melchizedek's Essence | 249 | Mostly attack skills; some support as well. Strong against Light/Dark. | `ITEM_UTSUSEMI_160` |
| 471 | Throne's Essence | 254 | Attack/recovery/support/passive skills. Strong against Fire/Light. | `ITEM_UTSUSEMI_161` |
| 472 | Dominion's Essence | 255 | Attack/recovery/support skills. Strong against Elec/Light. | `ITEM_UTSUSEMI_162` |
| 473 | Power's Essence | 256 | Mostly Strength-based attack skills; some support as well. Strong against Light. | `ITEM_UTSUSEMI_163` |
| 474 | Principality's Essence | 257 | Attack/recovery/support/passive skills. Strong against Light. | `ITEM_UTSUSEMI_164` |
| 475 | Archangel's Essence | 258 | Mostly attack skills of 3 different affinities. Strong against Light. | `ITEM_UTSUSEMI_165` |
| 476 | Angel's Essence | 259 | Mostly recovery skills; some Light attack as well. Strong against Light. | `ITEM_UTSUSEMI_166` |
| 477 | Abdiel's Essence | 264 | Mostly attack skills of 4 different affinities. Strong against Light. | `ITEM_UTSUSEMI_167` |
| 478 | Adramelech's Essence | 265 | Mostly Fire attack/passive skills. Strong against Dark. | `ITEM_UTSUSEMI_168` |
| 479 | Flauros's Essence | 266 | Mostly Strength-based attack skills. Strong against Fire. | `ITEM_UTSUSEMI_169` |
| 480 | Nebiros's Essence | 267 | Mostly Almighty attack/passive skills. Strong against Dark. | `ITEM_UTSUSEMI_170` |
| 481 | Berith's Essence | 268 | Mostly Physical attack skills. Strong against Fire/Dark. | `ITEM_UTSUSEMI_171` |
| 482 | Ose's Essence | 269 | Mostly Strength-based attack skills. Strong against Ice/Dark. | `ITEM_UTSUSEMI_172` |
| 483 | Eligor's Essence | 270 | Mostly attack skills; some support/passive as well. Strong against Fire. | `ITEM_UTSUSEMI_173` |
| 484 | Forneus's Essence | 271 | Attack/ailment/support/passive skills. Strong against Ice/Dark. | `ITEM_UTSUSEMI_174` |
| 485 | Andras's Essence | 272 | Mostly attack skills; some ailment/support as well. Strong against Ice. | `ITEM_UTSUSEMI_175` |
| 486 | Decarabia's Essence | 273 | Mostly Fire/Dark/Almighty attack skills. Strong against Dark. | `ITEM_UTSUSEMI_176` |
| 487 | Garuda's Essence | 278 | Attack/support/passive skills. Strong against Force. | `ITEM_UTSUSEMI_177` |
| 488 | Zhuque's Essence | 279 | Mostly Fire attack/support/passive skills. Strong against Fire. | `ITEM_UTSUSEMI_178` |
| 489 | Yatagarasu's Essence | 280 | Attack/recovery/support/passive skills. Strong against Light. | `ITEM_UTSUSEMI_179` |
| 490 | Jatayu's Essence | 281 | Mostly Force attack/support/passive skills. Strong against Force. | `ITEM_UTSUSEMI_180` |
| 491 | Feng Huang's Essence | 282 | Mostly attack skills; some recovery/passive as well. Strong against Fire. | `ITEM_UTSUSEMI_181` |
| 492 | Thunderbird's Essence | 283 | Mostly Electric attack skills. Strong against Electric. | `ITEM_UTSUSEMI_182` |
| 493 | Anzu's Essence | 287 | Mostly attack skills; some recovery/support as well. Strong against Elec/Mirage. | `ITEM_UTSUSEMI_183` |
| 494 | Zhen's Essence | 288 | All attack skills, mostly Physical type. Slightly strong against Dark/Poison/Mirage. | `ITEM_UTSUSEMI_184` |
| 495 | Muu Shuwuu's Essence | 289 | Attack/recovery/support/passive skills. Strong against Force. | `ITEM_UTSUSEMI_185` |
| 496 | Onmoraki's Essence | 290 | Fire/Dark attack/ailment skills. Slightly strong against Fire. | `ITEM_UTSUSEMI_186` |
| 497 | Cleopatra's Essence | 295 | Attack/ailment/recovery/support skills. Strong against Light. | `ITEM_UTSUSEMI_187` |
| 498 | Rangda's Essence | 296 | Mostly Phys/Force attack skills; some recovery as well. Strong against Physical. | `ITEM_UTSUSEMI_188` |
| 499 | Dakini's Essence | 297 | Mostly Strength-based attack skills. Strong against Seal. | `ITEM_UTSUSEMI_189` |
| 500 | Atropos's Essence | 298 | Mostly attack skills; some ailment/passive as well. Strong against Light. | `ITEM_UTSUSEMI_190` |
| 501 | Yakshini's Essence | 299 | Mostly attack skills; some passive as well. Strong against Force. | `ITEM_UTSUSEMI_191` |
| 502 | Lachesis's Essence | 300 | Ailment/support/passive skills. Slightly strong against Poison/Confusion/Charm/Sleep/Seal/Mirage. | `ITEM_UTSUSEMI_192` |
| 503 | Clotho's Essence | 301 | Ailment/recovery/support/passive skills. Strong against Fire/Sleep. | `ITEM_UTSUSEMI_193` |
| 504 | Manananggal's Essence | 302 | Mostly attack skills; some ailment/support as well. Strong against Dark. | `ITEM_UTSUSEMI_194` |
| 505 | Lamia's Essence | 303 | Mostly Phys/Elec/Dark/Almighty attack skills. Strong against Electric. | `ITEM_UTSUSEMI_195` |
| 506 | Mermaid's Essence | 304 | Ailment/support skills. Strong against Ice. | `ITEM_UTSUSEMI_196` |
| 507 | Leanan Sidhe's Essence | 305 | Attack/ailment/recovery/passive skills. Strong against Dark. | `ITEM_UTSUSEMI_197` |
| 508 | Ongyo-Ki's Essence | 310 | Attack/ailment/support/passive skills. Slightly strong against Phys/Ice/Force. | `ITEM_UTSUSEMI_198` |
| 509 | Shiki-Ouji's Essence | 311 | Mostly attack skills; some ailment/support as well. Slightly strong against Phys/Light/Dark. | `ITEM_UTSUSEMI_199` |
| 510 | Sui-Ki's Essence | 312 | Mostly Strength-based attack skills. Strong against Ice. | `ITEM_UTSUSEMI_200` |
| 511 | Fuu-Ki's Essence | 313 | Attack/support/passive skills. Strong against Force. | `ITEM_UTSUSEMI_201` |
| 512 | Kin-Ki's Essence | 314 | Mostly Physical attack skills. Strong against Electric. | `ITEM_UTSUSEMI_202` |
| 513 | Azumi's Essence | 315 | All attack skills, mostly Ice. Slightly strong against Ice. | `ITEM_UTSUSEMI_203` |
| 514 | Ippon-Datara's Essence | 316 | Physical attack/support skills. Slightly strong against Fire. | `ITEM_UTSUSEMI_204` |
| 515 | Daemon's Essence | 317 | Mostly attack skills; some support as well. Strong against Dark. | `ITEM_UTSUSEMI_205` |
| 516 | Oni's Essence | 318 | Mostly Physical attack skills; some support as well. Slightly strong against Physical. | `ITEM_UTSUSEMI_206` |
| 517 | Hecatoncheires's Essence | 322 | Physical attack/support/passive skills. Strong against Dark. | `ITEM_UTSUSEMI_207` |
| 518 | Loa's Essence | 323 | Mostly attack skills; some support/passive as well. Strong against Dark/Poison. | `ITEM_UTSUSEMI_208` |
| 519 | Rakshasa's Essence | 324 | Strength-based attack/support/passive skills. Slightly strong against Light/Dark. | `ITEM_UTSUSEMI_209` |
| 520 | Turdak's Essence | 325 | Physical attack/recovery skills. Slightly strong against Dark. | `ITEM_UTSUSEMI_210` |
| 521 | Macabre's Essence | 326 | Attack/ailment/passive/special skills. Strong against Dark/Poison. | `ITEM_UTSUSEMI_211` |
| 522 | Kaya-no-Hime's Essence | 330 | Ice attack/recovery/support skills. Slightly strong against Ice/Sleep/Charm. | `ITEM_UTSUSEMI_212` |
| 523 | Tsuchigumo's Essence | 331 | Phys/Elec attack/support skills. Slightly strong against Elec/Poison. | `ITEM_UTSUSEMI_213` |
| 524 | Narcissus's Essence | 332 | Attack/ailment/support/passive skills. Strong against Force/Charm. | `ITEM_UTSUSEMI_214` |
| 525 | Hua Po's Essence | 333 | Fire attack/recovery/support/passive skills. Strong against Fire. | `ITEM_UTSUSEMI_215` |
| 526 | Koropokkur's Essence | 334 | Mostly Ice attack/support skills. Strong against Ice. | `ITEM_UTSUSEMI_216` |
| 527 | Sudama's Essence | 335 | Force attack/ailment skills. Strong against Force. | `ITEM_UTSUSEMI_217` |
| 528 | Kodama's Essence | 336 | Force attack/ailment/recovery skills. Slightly strong against Force. | `ITEM_UTSUSEMI_218` |
| 529 | Pisaca's Essence | 341 | Mostly Physical attack skills. Strong against Dark. | `ITEM_UTSUSEMI_219` |
| 530 | Kumbhanda's Essence | 342 | Mostly attack skills; some support/passive as well. Strong against Force. | `ITEM_UTSUSEMI_220` |
| 531 | Poltergeist's Essence | 343 | Attack/support/passive skills. Strong against Elec/Confusion. | `ITEM_UTSUSEMI_221` |
| 532 | Obariyon's Essence | 344 | Attack/recovery/support skills. Slightly strong against Elec/Dark. | `ITEM_UTSUSEMI_222` |
| 533 | Preta's Essence | 345 | All attack skills of Phys/Ice/Almighty affinities. Slightly strong against Dark. | `ITEM_UTSUSEMI_223` |
| 534 | Trumpeter's Essence | 350 | Mostly attack skills of 5 different affinities. Strong against Light/Dark/Sleep/Seal. | `ITEM_UTSUSEMI_224` |
| 535 | Mother Harlot's Essence | 351 | Mostly attack skills. Strong against Phys/Elec/Charm. | `ITEM_UTSUSEMI_225` |
| 536 | Black Rider's Essence | 352 | Mostly attack skills of various affinities. Strong against Ice/Confusion. | `ITEM_UTSUSEMI_226` |
| 537 | Red Rider's Essence | 353 | Mostly attack skills of various affinities. Strong against Elec/Force. | `ITEM_UTSUSEMI_227` |
| 538 | White Rider's Essence | 354 | Mostly attack skills of various affinities. Strong against Fire. | `ITEM_UTSUSEMI_228` |
| 539 | Alice's Essence | 355 | Mostly Dark attack/ailment/passive skills. Strong against Dark. | `ITEM_UTSUSEMI_229` |
| 540 | Hell Biker's Essence | 356 | Attack/passive skills. Strong against Fire/Force. | `ITEM_UTSUSEMI_230` |
| 541 | Daisoujou's Essence | 357 | Attack/ailment/passive skills. Strong against Light/Dark. | `ITEM_UTSUSEMI_231` |
| 542 | Pale Rider's Essence | 358 | Mostly ailment skills. Strong against Ice/Poison/Mirage. | `ITEM_UTSUSEMI_232` |
| 543 | Matador's Essence | 359 | Mostly passive skills; some attack/support as well. Strong against Force. | `ITEM_UTSUSEMI_233` |
| 544 | Aogami Type-1 Essence | 1101 | Attack/support skills. Attack skills for Nahobino only. Strong against Electric. | `ITEM_UTSUSEMI_234` |
| 545 | Aogami Type-2 Essence | 1102 | Ailment/recovery skills. Recovery skills for Nahobino only. Strong against Electric. | `ITEM_UTSUSEMI_235` |
| 546 | Aogami Type-3 Essence | 1103 | Attack/passive skills. One attack skill for Nahobino only. Strong against Electric. | `ITEM_UTSUSEMI_236` |
| 547 | Aogami Type-4 Essence | 1104 | Attack/recovery skills. Attack skills for Nahobino only. Strong against Electric. | `ITEM_UTSUSEMI_237` |
| 548 | Aogami Type-5 Essence | 1105 | Attack/support/passive skills. Support skills for Nahobino only. Strong against Electric. | `ITEM_UTSUSEMI_238` |
| 549 | Aogami Type-6 Essence | 1106 | Attack/recovery/passive/special skills. Attack skills for Nahobino only. Strong against Electric. | `ITEM_UTSUSEMI_239` |
| 550 | Aogami Type-7 Essence | 1107 | Attack/support/passive skills. Attack skills for Nahobino only. Strong against Electric. | `ITEM_UTSUSEMI_240` |
| 551 | Aogami Type-8 Essence | 1108 | Attack/ailment/passive skills. Attack skills for Nahobino only. Strong against Electric. | `ITEM_UTSUSEMI_241` |
| 552 | Aogami Type-9 Essence | 1109 | Attack/support/passive skills. One attack skill for Nahobino only. Strong against Electric. | `ITEM_UTSUSEMI_242` |
| 553 | Aogami Type-10 Essence | 1110 | Recovery/passive skills. One recovery skill for Nahobino only. Strong against Electric. | `ITEM_UTSUSEMI_243` |
| 554 | Aogami Type-0 Essence | 1111 | Attack/passive skills. One attack skill for Nahobino only. Strong against Electric. | `ITEM_UTSUSEMI_244` |
| 555 | Demi-fiend's Essence | 536 | Mostly Nahobino-only skills. Strong against all affinities and all ailments. | `ITEM_UTSUSEMI_245` |
| 556 | Aogami Type-A Essence | 1112 | Support/passive skills. One skill for Nahobino only. Strong against Electric. | `ITEM_UTSUSEMI_246` |
| 557 | Aogami Type-B Essence | 1113 | Support/passive skills. One skill for Nahobino only. Strong against Electric. | `ITEM_UTSUSEMI_247` |
| 558 | Aogami Type-C Essence | 1114 | Physical attack/support skills. One passive skill for Nahobino only. Strong against Electric. | `ITEM_UTSUSEMI_248` |
| 559 | Aogami Type-D Essence | 1115 | Almighty attack/support skills. One passive skill for Nahobino only. Strong against Electric. | `ITEM_UTSUSEMI_249` |
| 560 | Satan's Essence | 1 | Mostly attack skills; some passive as well. Strong against Fire/Light/Dark. | `ITEM_UTSUSEMI_250` |
| 561 | Lucifer's Essence | 2 | Mostly attack skills; some recovery as well. Strong against Ice/Elec/Dark/Sleep/Confuse/Charm. | `ITEM_UTSUSEMI_251` |
| 562 | Dagda's Essence | 4 | Mostly attack skills. Slightly strong against Phys/Fire/Ice/Elec/Force. | `ITEM_UTSUSEMI_252` |
| 563 | Kresnik's Essence | 40 | Mostly attack skills; some passive as well. Strong against Light. | `ITEM_UTSUSEMI_253` |
| 564 | Anansi's Essence | 41 | Attack/ailment/support/passive skills. Strong against Ice. | `ITEM_UTSUSEMI_254` |
| 565 | Dis's Essence | 46 | Mostly support skills; some recovery as well. Strong against Seal. | `ITEM_UTSUSEMI_255` |
| 566 | Efreet's Essence | 47 | Mostly Fire attack/support/passive skills. Strong against Fire. | `ITEM_UTSUSEMI_256` |
| 567 | Nahobeeho's Essence | 60 | Mostly attack skills; some support/passive as well. Strong against Ice/Elec. | `ITEM_UTSUSEMI_257` |
| 568 | Vritra's Essence | 99 | Mostly attack skills; some support/passive as well. Strong against Elec. | `ITEM_UTSUSEMI_258` |
| 569 | Nyami Nyami's Essence | 100 | All attack skills, mostly Ice. Strong against Ice. | `ITEM_UTSUSEMI_259` |
| 570 | Nozuchi's Essence | 107 | Attack/support/passive skills. Slightly strong against Physical. | `ITEM_UTSUSEMI_260` |
| 571 | Vouivre's Essence | 108 | Mostly ailment skills; some attack/passive as well. Strong against Poison. | `ITEM_UTSUSEMI_261` |
| 572 | Zhu Tun She's Essence | 117 | Attack/ailment/support skills. Strong against Poison. | `ITEM_UTSUSEMI_262` |
| 573 | Samael's Essence | 118 | Attack/recovery/ailment/passive skills. Strong against Light/Dark/Poison/Mirage. | `ITEM_UTSUSEMI_263` |
| 574 | Xiezhai's Essence | 122 | All attack skills, mostly Physical. Strong against Ice/Light. | `ITEM_UTSUSEMI_264` |
| 575 | Senri's Essence | 130 | Attack/ailment/recovery/passive skills. Strong against Light/Charm. | `ITEM_UTSUSEMI_265` |
| 576 | Unicorn's Essence | 131 | Mostly recovery skills; some attack/support as well. Strong against Light. | `ITEM_UTSUSEMI_266` |
| 577 | Dormarth's Essence | 141 | Mostly Physical attack skills. Strong against Dark. | `ITEM_UTSUSEMI_267` |
| 578 | Glasya-Labolas's Essence | 142 | Attack/passive skills. Strong against Force/Dark/Mirage. | `ITEM_UTSUSEMI_268` |
| 579 | Fenrir's Essence | 148 | Mostly attack skills; some support/passive as well. Strong against Ice. | `ITEM_UTSUSEMI_269` |
| 580 | Peallaidh's Essence | 149 | Attack/ailment/support skills. Slightly strong against Ice/Dark. | `ITEM_UTSUSEMI_270` |
| 581 | Mad Gasser's Essence | 174 | Mostly support/passive skills. Strong against Dark/Poison/Sleep/Mirage. | `ITEM_UTSUSEMI_271` |
| 582 | Turbo Granny's Essence | 175 | Mostly attack skills; some support/special as well. Strong against Dark. | `ITEM_UTSUSEMI_272` |
| 583 | Nezha Taizi's Essence | 226 | Mostly attack skills; some support/passive as well. Slightly strong against Fire/Force. | `ITEM_UTSUSEMI_273` |
| 584 | Masakado's Essence | 227 | Mostly attack skills; some passive as well. Strong against Light/Dark. | `ITEM_UTSUSEMI_274` |
| 585 | Saturnus's Essence | 237 | Mostly attack skills; some passive as well. Strong against Fire/Light. | `ITEM_UTSUSEMI_275` |
| 586 | Tzitzimitl's 's Essence | 238 | Mostly attack skills. Strong against Light/Dark/Seal. | `ITEM_UTSUSEMI_276` |
| 587 | Mastema's Essence | 250 | Mostly attack skills; some passive as well. Strong against Ice/Force/Light. | `ITEM_UTSUSEMI_277` |
| 588 | Armaiti's Essence | 251 | Attack/recovery/support/passive skills. Strong against Light/Dark. | `ITEM_UTSUSEMI_278` |
| 589 | Cherub's Essence | 260 | Mostly attack skills; some passive as well. Strong against Force. | `ITEM_UTSUSEMI_279` |
| 590 | Halphas's Essence | 274 | Mostly ailment skills; some attack as well. Slightly strong against/Light/Dark. | `ITEM_UTSUSEMI_280` |
| 591 | Azazel's Essence | 275 | Mostly attack skills; some recovery/passive as well. Strong against Fire/Force. | `ITEM_UTSUSEMI_281` |
| 592 | Gurulu's Essence | 291 | Mostly attack skills; some ailment as well. Strong against Force. | `ITEM_UTSUSEMI_282` |
| 593 | Karasu Tengu's Essence | 319 | Mostly attack skills; some support/passive as well. Slightly strong against Force/Light. | `ITEM_UTSUSEMI_283` |
| 594 | Gremlin's Essence | 327 | Attack/ailment skills. Slightly strong against Ice/Elec. | `ITEM_UTSUSEMI_284` |
| 595 | Gogmagog's Essence | 337 | Mostly Physical attack skills; some support/passive as well. Strong against Phys/Ice. | `ITEM_UTSUSEMI_285` |
| 596 | Kudlak's Essence | 346 | Mostly attack skills; some ailment/passive as well. Strong against Dark. | `ITEM_UTSUSEMI_286` |
| 597 | Hare of Inaba's Essence | 381 | Mostly passive skills. Strong against Light/Dark. | `ITEM_UTSUSEMI_287` |
| 598 | Kinmamon's Essence | 385 | Attack/recovery/passive skills. Strong against Fire/Light/Dark. | `ITEM_UTSUSEMI_288` |
| 599 | Onyankopon's Essence | 386 | Mostly support skills; some recovery as well. Strong against Fire/Elec/Light. | `ITEM_UTSUSEMI_289` |
| 600 | Amabie's Essence | 387 | Mostly recovery skills; some support/passive as well. Strong against Ice. | `ITEM_UTSUSEMI_290` |
| 601 | Lilith's Essence | 391 | Mostly attack skills; some support/passive as well. Strong against Force. | `ITEM_UTSUSEMI_291` |
| 602 | Agrat's Essence | 392 | Mostly attack skills; some recovery/passive as well. Strong against Ice. | `ITEM_UTSUSEMI_292` |
| 603 | Naamah's Essence | 393 | Attack/ailment/support/passive skills. Strong against Dark/Confusion/Charm. | `ITEM_UTSUSEMI_293` |
| 604 | Eisheth's Essence | 394 | Mostly Physical attack skills; some passive as well. Strong against Fire/Dark. | `ITEM_UTSUSEMI_294` |
| 605 | Konohana Sakuya's Essence | 32 | Attack/recovery/support/passive skills. Strong against Fire/Force. | `ITEM_UTSUSEMI_295` |
| 606 | Tsukuyomi's Essence Base | 1116 | Attack/ailment/passive skills. 2 skills for Nahobino only. Strong against Ice/Light/Seal. | `ITEM_UTSUSEMI_296` |
| 607 | Tsukuyomi's Essence Median | 1117 | Attack/support/passive skills. 3 skills for Nahobino only. Strong against Ice/Light/Seal. | `ITEM_UTSUSEMI_297` |
| 608 | Tsukuyomi's Essence Ultimus | 1118 | Attack/support/passive skills. 2 skills for Nahobino only. Strong against Ice/Light/Seal. | `ITEM_UTSUSEMI_298` |
| 609 | Tao's Essence | 365 | Attack/recovery/support/passive skills. Strong against Light/Charm. | `ITEM_UTSUSEMI_299` |
| 610 | Yoko's Essence | 366 | Attack/recovery/support/passive skills. Strong against Dark/Seal. | `ITEM_UTSUSEMI_300` |
| 611 | Marici's Essence | 207 | NOT USED:ITEM_UTSUSEMI_301 | `ITEM_UTSUSEMI_301` |

## Relics (IDs 616-655 and 856-895)

| ID | Name | What it does | ItemName label |
| --- | --- | --- | --- |
| 616 | Fortune | A small fortune neatly folded up tight. Though it cannot be read, there's a chance something good may be written on it. | `ITEM_RELIC_001` |
| 617 | Soda | A can filled to the brim with a mysterious liquid. It smells dangerous at first, but quickly becomes rather enticing. | `ITEM_RELIC_002` |
| 618 | Melted Doll | A figurine that has melted due to the harsh environment. It's stuck to the bottom of the capsule and can't be pulled out. | `ITEM_RELIC_003` |
| 619 | Cloth Mask | A disposable cloth mask. Seeing as both sides are covered in sand, it would actually be quite dangerous to use now. | `ITEM_RELIC_004` |
| 620 | Cartridge Game Console | A popular video game console from back in the day. The cartridge slot is filled with sand, so it probably won't work. | `ITEM_RELIC_005` |
| 621 | Shabby Building Material | A piece of worn-out building material. It's chipped all over and, at the right angle, even resembles a human arm. | `ITEM_RELIC_006` |
| 622 | Hexagram Trading Card | A card with a hexagram drawn on the back. The front shows a young man with an odd machine attached to his left arm. | `ITEM_RELIC_007` |
| 623 | Can of Jelly | A can filled to the brim with jelly. The more you shake it, the more the jelly gets broken up, making it easier to drink. | `ITEM_RELIC_008` |
| 624 | Anime Paperweight | A paperweight with the picture of a once popular anime character. Clear off some rust, and it should be good as new. | `ITEM_RELIC_009` |
| 625 | Simple Undershirt | A shirt meant to be worn under one's clothes. Since it's full of holes, it might better serve as a dustcloth or two. | `ITEM_RELIC_010` |
| 626 | Segata III Game Console | A popular video game console from back in the day. Seeing as it's packed with sand, it doesn't seem like it'd work at all. | `ITEM_RELIC_011` |
| 627 | Mouse Mummy | A mummy of a mouse that must've lived somewhere in the city. It will likely break with little force, due to poor preservation. | `ITEM_RELIC_012` |
| 628 | Telephone Card | A magnetic card once used to make calls. A lovely picture graces the front, and it seems to have expired 18 years ago. | `ITEM_RELIC_013` |
| 629 | Can of Oden | A can filled with oden, a Japanese hotpot dish. A plastic toothpick on the lid allows for immediate consumption. | `ITEM_RELIC_014` |
| 630 | Electronic Music Box | A machine that plays beautiful music with the press of a button. There are others of various shapes, buttons, and music. | `ITEM_RELIC_015` |
| 631 | School Swimsuit | A swimsuit issued for PE class. Given its shape and material, it was likely used for some form of water exercise. | `ITEM_RELIC_016` |
| 632 | Tablet Game Console | A popular game console from way back. It includes a disc tray and two rectangular holes, possibly for cartridges. | `ITEM_RELIC_017` |
| 633 | Crow Mummy | A mummified crow that looks as if it could fly away any moment. Seems they come in a variety of beaks and heads. | `ITEM_RELIC_018` |
| 634 | Hologram Trading Card | A card with a hologram processed on its front side. Most likely a rare item. A hexagram is drawn on the back. | `ITEM_RELIC_019` |
| 635 | Time Capsule | A tin can filled with someone's memories. Perhaps it's best to leave this be. | `ITEM_RELIC_020` |
| 636 | Balloon Value Pack | A box filled with rubber balloons. There's an expiration date printed on the side of the box. | `ITEM_RELIC_021` |
| 637 | Antique Shirt | A shirt from long ago that was never worn. It's fairly clean and, despite being 18 years old, has yet to go out of style. | `ITEM_RELIC_022` |
| 638 | Game Console with Handle | A popular game console from way back. Though left to the elements, it's so sturdy that it can still be powered on. | `ITEM_RELIC_023` |
| 639 | Mysterious Mummy | A mummy of an indistinguishable organism. It'd be best not to think about what it will be used for after you sell it. | `ITEM_RELIC_024` |
| 640 | Black Tape Set | A thin box with two rolls of black tape. There doesn't seem to be a place to grab the tape. | `ITEM_RELIC_025` |
| 641 | Ripped Manga | A manga that is ripped up here and there. It is about a one-armed young man traveling through the netherworld. | `ITEM_RELIC_026` |
| 642 | High-Capacity Bottle | A PET bottle capable of holding a great amount. The liquid inside has an eerie glow to it. | `ITEM_RELIC_027` |
| 643 | Vinyl Umbrella | A tool used to defend against rain. It cannot protect you from the hardships of life, however. | `ITEM_RELIC_028` |
| 644 | Powder Box | A box with a strange powder spilling out from the cracks. There are several types, but they all smell good. | `ITEM_RELIC_029` |
| 645 | Bottle Container | A box meant for cans and bottles. It was designed to be stackable. | `ITEM_RELIC_030` |
| 646 | Radio-yaki | A box loaded with some kind of spherical food. A few of the balls have cooked stingray inside. | `ITEM_RELIC_031` |
| 647 | Rubber Duck | A duck doll that floats in water. It is prized by collectors all over. | `ITEM_RELIC_032` |
| 648 | Old Newspaper | An 18-year-old newspaper. Useful for wrapping fragile items and wiping windows. | `ITEM_RELIC_033` |
| 649 | Old Magazine | An 18-year-old occult magazine full of articles on the supernatural. | `ITEM_RELIC_034` |
| 650 | Novel | A travel-sized book about a demon's struggle to enter paradise. | `ITEM_RELIC_035` |
| 651 | Sealed Magazine | A magazine wrapped in plastic. It's probably worth more if left as is. | `ITEM_RELIC_036` |
| 652 | Cardboard Cap Bottle | A bottle sealed with cardboard. Opening it releases a sweet and sour scent. | `ITEM_RELIC_037` |
| 653 | Marble Bottle | A bottle plugged up with a marble. How one goes about opening it is unknown. | `ITEM_RELIC_038` |
| 654 | Maid Costume | An apron dress with cute frills. The skirt is short, making it easy to move around. | `ITEM_RELIC_039` |
| 655 | Golden Triangle | A yellow rock-like object cut into a triangle. It is coated with honey. | `ITEM_RELIC_040` |
| 856 | Soup Can | A can filled with a viscous liquid. The contents often stick to the bottom, so some skill is required to fully consume. | `ITEM_RELIC_041` |
| 857 | Dry Cell Battery | A battery for use in the operation of electronics. Caution is required while handling as fluid may leak occasionally from inside. | `ITEM_RELIC_042` |
| 858 | Disposable Camera | A simple camera with film built in. Popular in certain groups for its ease of use even in harsh conditions. | `ITEM_RELIC_043` |
| 859 | Mini Cartridge | One of many cartridges intended to be played on a game console. Some even come with a small onboard battery. | `ITEM_RELIC_044` |
| 860 | Traveler's Check | A paper check made for travel overseas. Apparently this could be used as payment in place of cash. | `ITEM_RELIC_045` |
| 861 | Crowned Bottle | A bottle with a cap shaped like a crown. The crown appears more valuable than the dubious liquid inside. | `ITEM_RELIC_046` |
| 862 | Chipped Decoration | A partially chipped decoration. Whether the chip was part of the creator's original vision or not is unknown. | `ITEM_RELIC_047` |
| 863 | Floral Painting | A painting of yellow flowers in a vase. Supposedly gathering all seven original works in one place is a significant accomplishment. | `ITEM_RELIC_048` |
| 864 | Dazzling Dress | A dress to be worn for customer service. With a wide variety of designs, everyone can find a style that suits them best. | `ITEM_RELIC_049` |
| 865 | Western Game Console | A game console that was popular in the past. It reads disks, but for some reason, the controller has two slots for reading cartridges. | `ITEM_RELIC_050` |
| 866 | Monstrous Mummy | An enigmatic mummy with the characteristics of various living things. Its body is composed of seemingly disparate parts, most frequently those of a turtle or a fish. | `ITEM_RELIC_051` |

## Key items (IDs 656-855)

| ID | Name | What it does | ItemName label |
| --- | --- | --- | --- |
| 656 | Golden Apple | Fruit of the gods under the care of the goddess Idun. It holds a strong life force within. | `ITEM_IMPORTANT_001` |
| 657 | Akiha-Gongen Talisman | A talisman that grants protection from fire with the name Akiha-Gongen written across it. | `ITEM_IMPORTANT_002` |
| 658 | Key of Austerity | A key that represents one of the pillars of the Empyrean. It symbolizes the austerity a king must cast upon himself. | `ITEM_IMPORTANT_003` |
| 659 | Key of Benevolence | A key that represents one of the pillars of the Empyrean. It symbolizes the deep benevolence a king must have for others. | `ITEM_IMPORTANT_004` |
| 660 | Key of Harmony | A key that represents one of the pillars of the Empyrean. It symbolizes the harmony a king must create. | `ITEM_IMPORTANT_005` |
| 661 | Angel Feather | A large black feather which can be used to summon Archangel Mastema. It looks as if it was plucked from the wings of a crow. | `ITEM_IMPORTANT_006` |
| 706 | Grimalkin Periapt | Enables the Magatsuhi Skill Feline Flurry when the 3 proud cat demons are brought together. | `ITEM_IMPORTANT_051` |
| 707 | Children of Echidna Periapt | Enables the Magatsuhi Skill Immolating Breath when the 4 children of Echidna are brought together. | `ITEM_IMPORTANT_052` |
| 708 | Mischievous Mascot Periapt | Enables the Magatsuhi Skill Frost Storm when the 3 carefree frost spirits are brought together. | `ITEM_IMPORTANT_053` |
| 709 | Asgardian Kin Periapt | Enables the Magatsuhi Skill Calamitous Thunder when the father and son of Asgard are brought together. | `ITEM_IMPORTANT_054` |
| 710 | Shadow Warrior Periapt | Enables the Magatsuhi Skill Raging Whirlwind when the master and student of the Land of Shadows are brought together. | `ITEM_IMPORTANT_055` |
| 711 | Exalted Seraphim Periapt | Enables the Magatsuhi Skill Holy Wrath when the four seraphim are brought together. | `ITEM_IMPORTANT_056` |
| 712 | Macabre Family Periapt | Enables the Magatsuhi Skill Diabolical Deluge when the deadly little girl, the Red Count, and the Black Baron are brought together. | `ITEM_IMPORTANT_057` |
| 713 | Siblings of Olympus Periapt | Enables the Magatsuhi Skill Harvest Festival when the ruler of Olympus and his sister are brought together. | `ITEM_IMPORTANT_058` |
| 714 | Cardinal Deity Periapt | Enables the Magatsuhi Skill Omagatoki: Exploit when the Four Auspicious Beasts are brought together. | `ITEM_IMPORTANT_059` |
| 715 | Elemental Oni Periapt | Enables the Magatsuhi Skill Oni Formation when the four great oni of legend are brought together. | `ITEM_IMPORTANT_060` |
| 716 | Heavenly Kings' Periapt | Enables the Magatsuhi Skill Four Heavenly Edicts when the Four Heavenly Kings are brought together. | `ITEM_IMPORTANT_061` |
| 717 | Pixie Periapt | Enables the Magatsuhi Skill Fairies' Game when two pixies are brought together. | `ITEM_IMPORTANT_062` |
| 718 | Amorphous Periapt | Enables the Magatsuhi Skill Bouncy Body when two viscous demons are brought together. | `ITEM_IMPORTANT_063` |
| 719 | Servants of Heaven Periapt | Enables the Magatsuhi Skill Guardian Angels when two holy servants are brought together. | `ITEM_IMPORTANT_064` |
| 720 | Twinned Throne Periapt | Enables the Magatsuhi Skill Omagatoki: Bounty when the twin archangels of heaven are brought together. | `ITEM_IMPORTANT_065` |
| 721 | Seeds of Dana Periapt | Enables the Magatsuhi Skill Dana's Wisdom when the mother goddess of Dana and her son are brought together. | `ITEM_IMPORTANT_066` |
| 722 | Virtuous Order Periapt | Enables the Magatsuhi Skill Waves of Order when two demons of the LIGHT - LAW alignment are brought together. | `ITEM_IMPORTANT_067` |
| 723 | Treacherous Order Periapt | Enables the Magatsuhi Skill Rains of Order when two demons of the DARK - LAW alignment are brought together. | `ITEM_IMPORTANT_068` |
| 724 | Unwrit Order Periapt | Enables the Magatsuhi Skill Wellspring of Order when two demons of the NEUTRAL - LAW alignment are brought together. | `ITEM_IMPORTANT_069` |
| 725 | Virtuous Chaos Periapt | Enables the Magatsuhi Skill Tides of Chaos when two demons of the LIGHT - CHAOS alignment are brought together. | `ITEM_IMPORTANT_070` |
| 726 | Treacherous Chaos Periapt | Enables the Magatsuhi Skill Torrent of Chaos when two demons of the DARK - CHAOS alignment are brought together. | `ITEM_IMPORTANT_071` |
| 727 | Unwrit Chaos Periapt | Enables the Magatsuhi Skill Fountain of Chaos when two demons of the NEUTRAL - CHAOS alignment are brought together. | `ITEM_IMPORTANT_072` |
| 728 | Virtuous Neutral Periapt | Enables the Magatsuhi Skill Omagatoki: Momentum when two demons of the LIGHT - NEUTRAL alignment are brought together. | `ITEM_IMPORTANT_073` |
| 729 | Treacherous Neutral Periapt | Enables the Magatsuhi Skill Omagatoki: Conserve when two demons of the DARK - NEUTRAL alignment are brought together. | `ITEM_IMPORTANT_074` |
| 730 | Unwrit Neutral Periapt | Enables the Magatsuhi Skill Omagatoki: Strategize when two demons of the NEUTRAL - NEUTRAL alignment are brought together. | `ITEM_IMPORTANT_075` |
| 731 | Qadištu Periapt | Enables the Magatsuhi Skill Qadištu Entropy when the 4 female demons of the Qadištu are brought together. | `ITEM_IMPORTANT_076` |
| 732 | Mountain Gods Periapt | Enables the Magatsuhi Skill Blossoming Sakura when the deities of the mountains are brought together. | `ITEM_IMPORTANT_077` |
| 745 | Designer Heels | High heels sought by a woman in Tokyo. They sport a unique design with red soles. | `ITEM_IMPORTANT_090` |
| 746 | Instant Camera | Borrowed from a magazine editor to photograph the Supersonic Lady. Comes with a camera flash. | `ITEM_IMPORTANT_091` |
| 747 | Amabie's Bromide Photo | A photographic portrait depicting Amabie. Uncomfortably slimy to touch. | `ITEM_IMPORTANT_092` |
| 748 | Sangaku Beads | Beads intended to be worn as a perpetual reminder of the teachings of Buddhism. | `ITEM_IMPORTANT_093` |
| 749 | Relay Sash | A sash received from Orobas for the relay race. | `ITEM_IMPORTANT_094` |
| 750 | Sample Container | A container borrowed from Mad Gasser to transport the poisonous flower buds. | `ITEM_IMPORTANT_095` |
| 751 | Attis's Business Card | A slip of paper decorated with letters spelled out in gold on black. It is pleasingly fragrant. | `ITEM_IMPORTANT_096` |
| 752 | Heavenly Keystone | A divine stone that can house the very body of a god. Supposedly the power of Amaterasu of the Amatsukami resides within. | `ITEM_IMPORTANT_097` |
| 753 | Purified Sake | Yashiori-no-sake, or sake that was purified eight times. Extremely potent, though there isn't much of it. | `ITEM_IMPORTANT_098` |
| 754 | Kiou Sword | A sword dedicated to a certain shrine. The power imbued within stems from the faith of the people. | `ITEM_IMPORTANT_099` |
| 755 | Oak Staff | A magic staff carved from a sacred tree. It contains Dagda's power. | `ITEM_IMPORTANT_100` |
| 756 | Jatayu Egg | A large egg roughly the size of a human head. It is quite heavy. | `ITEM_IMPORTANT_101` |
| 757 | Mandrake Root | A root of a Mandrake. A rare medicinal ingredient with various efficacies. | `ITEM_IMPORTANT_102` |
| 758 | Giant Bird's Feather | A feather from a Thunderbird. It feels like soft metal, and emits electricity. | `ITEM_IMPORTANT_103` |
| 759 | Shikigami Talisman | One of the talismans that makes up the body of a Shiki-Ouji. It was supposedly written by a renowned onmyoji long ago. | `ITEM_IMPORTANT_104` |
| 760 | Mothman Capture Pot | A mysterious pot that can capture demons. It's said to have been made by a blind human 30 years ago. | `ITEM_IMPORTANT_105` |
| 761 | Kumbhanda's Bottle | A large bottle that drains life from humans. Kumbhanda wants you to deliver it to Succubus. | `ITEM_IMPORTANT_106` |
| 762 | Incubus's Letter | A love letter written by a hopelessly romantic demon. It is illegible due to either bad handwriting or the demonic script. | `ITEM_IMPORTANT_107` |
| 763 | Frozen King Salmon | A slice of king salmon that is still barely edible, thanks to a King Frost that was keeping it frozen. | `ITEM_IMPORTANT_108` |
| 764 | Kunitsu Keystone | A godly stone that could very well be used as a divine housing shrine. The Kunitsu Oyamatsumi's power is held within. | `ITEM_IMPORTANT_109` |
| 765 | Gibbon Guitar | A high-end model of the Paul-Les series known as the Black Widow. Its black sheen gives it a touch of class. | `ITEM_IMPORTANT_110` |
| 766 | Large Model Kit | A large model kit. The name of a flower has been printed on the packaging along with the words "Test Model 3." | `ITEM_IMPORTANT_111` |
| 767 | TV-Game Combination | A monitor shaped like a magatama with a game console built inside. | `ITEM_IMPORTANT_112` |
| 768 | Horn of Plenty | The horn of a sacred demon. Bursting with power, it is said to symbolize abundance. | `ITEM_IMPORTANT_113` |
| 769 | Diamond | An iridescent jewel that is thought to have lined the storefronts of jewelry stores before the great destruction. | `ITEM_IMPORTANT_114` |
| 770 | Garnet | A beaming red jewel that is thought to have lined the storefronts of jewelry stores before the great destruction. | `ITEM_IMPORTANT_115` |
| 771 | Aquamarine | A light blue, shimmering jewel that is thought to have lined the storefronts of jewelry stores before the great destruction. | `ITEM_IMPORTANT_116` |
| 772 | Dragon Scale | An extremely hard scale. Said to be from a powerful dragon. | `ITEM_IMPORTANT_117` |
| 773 | Girimekhala's Head | The head of Girimekhala. This will supposedly be made into a watering can. | `ITEM_IMPORTANT_118` |
| 774 | Lord's Sword | A legendary sword said to have been held by a great emperor. | `ITEM_IMPORTANT_119` |
| 775 | Winged Sun Crest | A symbol of the sun god's power. It is also one of the sun god's eyes, having been removed at some point in time. | `ITEM_IMPORTANT_120` |
| 776 | Angel Ring | A ring that is said to hold the power of a seraph-class archangel. It seems to have lost its power at this time. | `ITEM_IMPORTANT_121` |
| 777 | Seed of Life | A mysterious seed given only to those who have been acknowledged by Sophia. | `ITEM_IMPORTANT_122` |
| 778 | Inugami's Head | A head of the Beast Inugami. A powerful grudge restlessly stirs within. | `ITEM_IMPORTANT_123` |
| 779 | Bicorn Horn | A horn of the Wilder Bicorn. It is supposedly used to make a form of hexing medicine. | `ITEM_IMPORTANT_124` |
| 780 | Horus's Head | The head of a former sun god. The eyes appear to have been gouged out by someone. | `ITEM_IMPORTANT_125` |
| 781 | Dark Contract | A contract written in an unknown script. It holds the power of the Tyrant Mephisto. | `ITEM_IMPORTANT_126` |
| 782 | Magnetite Powder | Makeup that is applied around one's eyes. It holds the power of the Femme Cleopatra. | `ITEM_IMPORTANT_127` |
| 783 | Menorah of Knowledge | A Menorah given by Sophia. It represents the hidden sefirah. | `ITEM_IMPORTANT_128` |
| 784 | Menorah of Foundation | A Menorah obtained from Matador. It represents the ninth sefirah. | `ITEM_IMPORTANT_129` |
| 785 | Menorah of Eternity | A Menorah obtained from Daisoujou. It represents the seventh sefirah. | `ITEM_IMPORTANT_130` |
| 786 | Menorah of Dignity | A Menorah obtained from Hell Biker. It represents the eighth sefirah. | `ITEM_IMPORTANT_131` |
| 787 | Menorah of Compassion | A Menorah obtained from White Rider. It represents the fourth sefirah. | `ITEM_IMPORTANT_132` |
| 788 | Menorah of Insight | A Menorah obtained from Red Rider. It represents the third sefirah. | `ITEM_IMPORTANT_133` |
| 789 | Menorah of Wisdom | A Menorah obtained from Black Rider. It represents the second sefirah. | `ITEM_IMPORTANT_134` |
| 790 | Menorah of Majesty | A Menorah obtained from Pale Rider. It represents the first sefirah. | `ITEM_IMPORTANT_135` |
| 791 | Menorah of Beauty | A Menorah obtained from Mother Harlot. It represents the sixth sefirah. | `ITEM_IMPORTANT_136` |
| 792 | Menorah of Glory | A Menorah obtained from Trumpeter. It represents the fifth sefirah. | `ITEM_IMPORTANT_137` |
| 793 | Menorah of Monarchy | A Menorah obtained from Demi-fiend. It represents the tenth sefirah. | `ITEM_IMPORTANT_138` |
| 794 | Student Handbook | A pocket book for students of Jouin High School. The name "&lt;pc_full_retain>" is inside. | `ITEM_IMPORTANT_139` |
| 795 | Sake and Dango Medley | Food that the traveling Preta handed to you. A medley of inedible things have been mixed in. | `ITEM_IMPORTANT_140` |
| 796 | Fiendish Sash | Proof of having overcome a terribly arduous trial. | `ITEM_IMPORTANT_141` |
| 797 | Emerald | A vibrant green jewel that is thought to have lined the storefronts of jewelry stores before the great destruction. | `ITEM_IMPORTANT_142` |
| 798 | Amethyst | A scintillating purple jewel that is thought to have lined the storefronts of jewelry stores before the great destruction. | `ITEM_IMPORTANT_143` |
| 799 | Young Star | A child star dropped by Tzitzimitl. It pulsates faintly. | `ITEM_IMPORTANT_144` |
| 800 | Poisonous Flower Bud | A transparent flower bud that gleams with a purplish hue. Its poison is apparently even stronger than that of the flower itself. | `ITEM_IMPORTANT_145` |
| 801 | Four-Leaf Clover | A rare variant of a clover, sprouting with four leaves. They are said to be found wherever fairies reside. | `ITEM_IMPORTANT_146` |
| 802 | Attaché Case | A case for holding documents, engraved with an enigmatic design. It seems no ordinary key will open it. | `ITEM_IMPORTANT_147` |
| 803 | Conqueror's Emblem | Proof of having bravely triumphed over three harrowing ordeals. | `ITEM_IMPORTANT_148` |
| 806 | Haunt Talisman | Allows you to use the Haunt Magatsuhi Skill Twilight Wave. | `ITEM_IMPORTANT_151` |
| 807 | Raptor Talisman | Allows you to use the Raptor Magatsuhi Skill Accursed Poison. | `ITEM_IMPORTANT_152` |
| 808 | Herald Talisman | Allows you to use the Herald Magatsuhi Skill Shield of God. | `ITEM_IMPORTANT_153` |
| 809 | Megami Talisman | Allows you to use the Megami Magatsuhi Skill Eternal Prayer. | `ITEM_IMPORTANT_154` |
| 810 | Avian Talisman | Allows you to use the Avian Magatsuhi Skill Accursed Poison. | `ITEM_IMPORTANT_155` |
| 811 | Divine Talisman | Allows you to use the Divine Magatsuhi Skill Sea of Stars. | `ITEM_IMPORTANT_156` |
| 812 | Yoma Talisman | Allows you to use the Yoma Magatsuhi Skill Omagatoki: Potential. | `ITEM_IMPORTANT_157` |
| 813 | Vile Talisman | Allows you to use the Vile Magatsuhi Skill Impaler's Glory. | `ITEM_IMPORTANT_158` |
| 814 | Deity Talisman | Allows you to use the Diety Magatsuhi Skill Omagatoki: Charge. | `ITEM_IMPORTANT_159` |
| 815 | Wargod Talisman | Allows you to use the Wargod Magatsuhi Skill Freikugel EX. | `ITEM_IMPORTANT_160` |
| 816 | Avatar Talisman | Allows you to use the Avatar Magatsuhi Skill Omagatoki: Hit. | `ITEM_IMPORTANT_161` |
| 817 | Holy Talisman | Allows you to use the Holy Magatsuhi Skill Omagatoki: Hit. | `ITEM_IMPORTANT_162` |
| 818 | Genma Talisman | Allows you to use the Genma Magatsuhi Skill Omagatoki: Luck. | `ITEM_IMPORTANT_163` |
| 819 | Element Talisman | Allows you to use the Element Magatsuhi Skill Omagatoki: Luck. | `ITEM_IMPORTANT_164` |
| 820 | Fairy Talisman | Allows you to use the Fairy Magatsuhi Skill Fairy Banquet. | `ITEM_IMPORTANT_165` |
| 821 | Beast Talisman | Allows you to use the Beast Magatsuhi Skill Omagatoki: Adversity. | `ITEM_IMPORTANT_166` |
| 822 | Jirae Talisman | Allows you to use the Jirae Magatsuhi Skill Omagatoki: Sincerity. | `ITEM_IMPORTANT_167` |
| 823 | Fiend Talisman | Allows you to use the Fiend Magatsuhi Skill Freikugel EX. | `ITEM_IMPORTANT_168` |
| 824 | Jaki Talisman | Allows you to use the Jaki Magatsuhi Skill Rasetsu Feast. | `ITEM_IMPORTANT_169` |
| 825 | Wilder Talisman | Allows you to use the Wilder Magatsuhi Skill Twilight Wave. | `ITEM_IMPORTANT_170` |
| 826 | Fury Talisman | Allows you to use the Fury Magatsuhi Skill Expand: Impaler's Animus. | `ITEM_IMPORTANT_171` |
| 827 | Lady Talisman | Allows you to use the Lady Magatsuhi Skill Waters of Youth. | `ITEM_IMPORTANT_172` |
| 828 | Dragon Talisman | Allows you to use the Dragon Magatsuhi Skill Omagatoki: Dance. | `ITEM_IMPORTANT_173` |
| 829 | Kishin Talisman | Allows you to use the Kishin Magatsuhi Skill Omagatoki: Pierce. | `ITEM_IMPORTANT_174` |
| 830 | Kunitsu Talisman | Allows you to use the Kunitsu Magatsuhi Skill Dekajaon. | `ITEM_IMPORTANT_175` |
| 831 | Femme Talisman | Allows you to use the Femme Magatsuhi Skill Omagatoki: Free. | `ITEM_IMPORTANT_176` |
| 832 | Brute Talisman | Allows you to use the Brute Magatsuhi Skill Expand: Critical Aura. | `ITEM_IMPORTANT_177` |
| 833 | Fallen Talisman | Allows you to use the Fallen Magatsuhi Skill Omagatoki: Doubler. | `ITEM_IMPORTANT_178` |
| 834 | Night Talisman | Allows you to use the Night Magatsuhi Skill Soul Drain. | `ITEM_IMPORTANT_179` |
| 835 | Snake Talisman | Allows you to use the Snake Magatsuhi Skill Omagatoki: Dance. | `ITEM_IMPORTANT_180` |
| 836 | Tyrant Talisman | Allows you to use the Tyrant Magatsuhi Skill Omagatoki: Savage. | `ITEM_IMPORTANT_181` |
| 837 | Drake Talisman | Allows you to use the Drake Magatsuhi Skill Big Bang. | `ITEM_IMPORTANT_182` |
| 838 | Foul Talisman | Allows you to use the Foul Magatsuhi Skill Omagatoki: Potential. | `ITEM_IMPORTANT_183` |
| 839 | Tsukuyomi Talisman | Allows you to use the Nahobino Magatsuhi Skill Omnipotent Succession. | `ITEM_IMPORTANT_184` |
| 840 | UMA Talisman | Allows you to use the UMA Magatsuhi Skill Omagatoki: Adversity. | `ITEM_IMPORTANT_185` |
| 841 | Enigma Talisman | Allows you to use the Enigma Magatsuhi Skill Waters of Youth. | `ITEM_IMPORTANT_186` |
| 842 | Qadištu Talisman | Allows you to use the Qadištu Magatsuhi Skill Soul Drain. | `ITEM_IMPORTANT_187` |
| 843 | Primal Talisman | Allows you to use the Primal Magatsuhi Skill Impaler's Glory. | `ITEM_IMPORTANT_188` |
| 844 | Devil Talisman | Allows you to use the Devil Magatsuhi Skill Omagatoki: Savage. | `ITEM_IMPORTANT_189` |
| 845 | Panagia Talisman | Allows you to use the Panagia Magatsuhi Skill Eternal Prayer. | `ITEM_IMPORTANT_190` |
| 846 | Chaos Talisman | Allows you to use the Chaos Magatsuhi Skill Big Bang. | `ITEM_IMPORTANT_191` |

## Unused IDs

The skill item block (221-310) is all `NOT USED` in this build. 318 IDs have a `NOT USED` name: 0, 29-36, 48-49, 54, 56-58, 69, 71, 114-310, 414-417, 612-615, 662-705, 733-744, 804-805, 847-855, 867-895. The 8 spare essence slots among them point at demon 0. A new item needs a name here and a record in the matching `ItemTable` table.
