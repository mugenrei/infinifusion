# BossFlag

The special rules of bosses and their parts: who falls with whom, who cannot be aimed at, who returns. It is a [binary table](../../concepts/tbcr-records.md), so the service is `smtvv.tbcr`.

`"asset": "boss_flag"`, `"table": "bosses"` (the full path is `/Game/Blueprints/Gamedata/BinTable/Battle/Boss/BossFlag`)

A record belongs to one demon. `demon_id` (i32) says which, and `rules` (i32, up to 8) are its rules. `entry` is the record's place in the table, not the demon's
number: look it up [below](#which-entry). A demon without a record has no special rules.

Entry 0 keeps its first rule only:

```json
{ "smtvv.tbcr": [
    { "asset": "boss_flag", "table": "bosses", "entry": 0, "expect": { "demon_id": 441 }, "set": { "rules": [10] } } ] }
```

`expect` makes sure that it is the demon you mean. `rules` takes the whole list. To give a demon rules that has none, add a record:

```json
{ "smtvv.tbcr": [
    { "asset": "boss_flag", "table": "bosses", "id": "my-boss", "from": 0, "set": { "demon_id": 59, "rules": [1] } } ] }
```

I checked that the game's table has these numbers and that the game reads them. I did not try a new record in a battle.

## Rules

The names are the makers' own, from [E_BTL_BOSS_FLAG](../../game/enums.md#e_btl_boss_flag). I have not tried them one by one, so take the name as a hint and look at who has it.

| Rule | Its name | Bosses with it |
| ---: | --- | ---: |
| 1 | `E_BOSS` | 21 |
| 2 | `E_NOT_ORDER` | 13 |
| 3 | `E_DEAD_WITH_BOSS` | 61 |
| 4 | `E_TARGET_SELECT_WHEN_ALONE` | 2 |
| 5 | `E_TARGET_SELECT_BLOCK_BOSS` | 2 |
| 6 | `E_TAKE_AWAY_ALL_CHAGE` | 2 |
| 7 | `E_TAKEN_CHAGE` | 2 |
| 8 | `E_TARGET_SELECT_ELECTRIFICATION` | 4 |
| 9 | `E_BLOCK_ELECTRIFICATION` | 1 |
| 10 | `E_IMMORTALITY` | 73 |
| 11 | `E_DOWN` | 0 |
| 12 | `E_BOSS_DOWN_UNTIL_NOT_ORDER` | 0 |
| 13 | `E_BOSS_DOWN_UNTIL_NOT_SELECT` | 0 |
| 14 | `E_ABSOLUTE_BLOCK` | 1 |
| 15 | `E_CHANGE_TAISEI` | 3 |
| 16 | `E_BOSS_FIRE_WEAK` | 2 |
| 17 | `E_BOSS_ICE_WEAK` | 2 |
| 18 | `E_HP_HALF` | 8 |
| 19 | `E_BOSS_ALL_WEAK` | 1 |
| 20 | `E_DEAD_WITH_MODECHANGE` | 2 |
| 21 | `E_SHARE_OPEN_AISHOU` | 5 |
| 22 | `E_SHARE_HP_RATE` | 1 |
| 23 | `E_TURNEND_RETURN` | 1 |
| 24 | `E_DEAD_HP0` | 66 |
| 25 | `E_NO_NEAR_DEATH_MOTION` | 4 |
| 26 | `E_NOT_SELECT` | 2 |
| 27 | `E_NOT_ADD_PRESS` | 2 |
| 28 | `E_TURNSTART_RETURN` | 1 |
| 29 | `E_DEAD_WHITE_OUT` | 66 |
| 30 | `E_PROVKE_NOT_SELECT` | 2 |

## Which entry

| Entry | Demon | Rules |
| ---: | --- | --- |
| 0 | Lahmu (441) | 10, 24, 29 |
| 1 | Lahmu's Tentacle (424) | 2, 3, 7, 5, 25 |
| 2 | Lahmu (452) | 1, 4, 6, 10, 24, 29 |
| 3 | Lahmu (453) | 10, 24, 29 |
| 4 | Nuwa (520) | 1, 9, 10, 24, 29 |
| 5 | Thunder Bit (521) | 2, 3, 8, 10 |
| 6 | Thunder Bit (522) | 2, 3, 8, 10 |
| 7 | Thunder Bit (523) | 2, 3, 8, 10 |
| 8 | Thunder Bit (524) | 2, 3, 8, 10 |
| 9 | Abdiel (467) | 10, 24, 29 |
| 10 | Abdiel (525) | 1, 24, 10, 29 |
| 11 | Depraved Arm (526) | 3, 2, 26, 27 |
| 12 | Depraved Wing (527) | 3, 2, 26, 27 |
| 13 | Tsukuyomi (528) | 1, 21, 10, 24, 29 |
| 14 | Tsukuyomi (530) | 3, 14, 21, 28 |
| 15 | Lucifer (529) | 1, 10, 15, 25 |
| 16 | Brimstone Star (531) | 2, 16, 20 |
| 17 | Cocytus Star (532) | 2, 17, 20 |
| 18 | Lucifer (534) | 1, 10, 25 |
| 19 | Morning Star (533) | 2, 19, 3 |
| 20 | Lucifer (535) | 1, 18, 15, 10, 24, 29 |
| 21 | Nuwa (435) | 10 |
| 22 | Tsukuyomi (540) | 22, 21, 23, 3 |
| 23 | Fionn mac Cumhaill (451) | 10, 24, 29 |
| 24 | Fionn mac Cumhaill (833) | 10, 24, 29 |
| 25 | Shohei Yakumo (465) | 10, 24, 29 |
| 26 | Anahita (803) | 10, 24, 29 |
| 27 | Lucifer (537) | 1, 15, 10, 24, 29 |
| 28 | Brimstone Star (538) | 2, 16, 3 |
| 29 | Cocytus Star (539) | 2, 17, 3 |
| 30 | Melchizedek (471) | 21 |
| 31 | Melchizedek (476) | 21 |
| 32 | Ishtar (455) | 10, 24, 29 |
| 33 | Ishtar (456) | 10, 24, 29 |
| 34 | Ishtar (457) | 10, 24, 29 |
| 35 | Ishtar (458) | 10, 24, 29 |
| 36 | Ishtar (459) | 10, 24, 29 |
| 37 | Ishtar (460) | 10, 24, 29 |
| 38 | Ishtar (461) | 10, 24, 29 |
| 39 | Ishtar (462) | 10, 24, 29 |
| 40 | Amanozako (876) | 10, 24, 29 |
| 41 | Hydra (432) | 10, 24, 29 |
| 42 | Vasuki (468) | 10, 24, 29 |
| 43 | Zeus (469) | 10, 24, 29 |
| 44 | Odin (470) | 10, 24, 29 |
| 45 | Zeus (838) | 10, 24, 29 |
| 46 | Arioch (463) | 10, 24, 29 |
| 47 | Decarabia (464) | 3 |
| 48 | Metatron (477) | 10, 24, 29 |
| 49 | Shiva (845) | 10, 24, 29 |
| 50 | Ganesha (871) | 3 |
| 51 | Kali (872) | 3 |
| 52 | Dakini (873) | 3 |
| 53 | Ananta (874) | 3 |
| 54 | Parvati (875) | 3 |
| 55 | Khonsu (516) | 10, 24, 29 |
| 56 | Khonsu Ra (519) | 10, 24, 29 |
| 57 | Anubis (517) | 3 |
| 58 | Thoth (518) | 3 |
| 59 | Artemis (930) | 10, 24, 29 |
| 60 | Cleopatra (931) | 10, 24, 29 |
| 61 | Mephisto (932) | 10, 24, 29 |
| 62 | Demi-fiend (934) | 10, 24, 29 |
| 63 | Cu Chulainn (946) | 3 |
| 64 | Girimekhala (944) | 3 |
| 65 | Pixie (942) | 3 |
| 66 | Cerberus (940) | 3 |
| 67 | Thor (943) | 3 |
| 68 | Jack Frost (941) | 3 |
| 69 | Parvati (945) | 3 |
| 70 | Surt (454) | 10, 24, 29 |
| 71 | Glasya-Labolas (552) | 10, 24, 29 |
| 72 | Naamah (553) | 10, 24, 29 |
| 73 | Naamah (554) | 1, 10, 24, 29 |
| 74 | Glasya-Labolas (555) | 1, 10, 24, 29 |
| 75 | Lahmu's Tentacle (558) | 2, 3, 7, 5, 25 |
| 76 | Lahmu (556) | 1, 4, 6, 10, 24, 29 |
| 77 | Lahmu (557) | 10, 24, 29 |
| 78 | Eisheth (559) | 10, 24, 29 |
| 79 | Yuzuru Atsuta (561) | 1, 10, 24, 29 |
| 80 | Hayataro (562) | 3, 30 |
| 81 | Hayataro (563) | 3, 18, 30 |
| 82 | Abdiel (564) | 10, 24, 29 |
| 83 | Khonsu (566) | 10, 24, 29 |
| 84 | Shohei Yakumo (567) | 10, 24, 29 |
| 85 | Nuwa (550) | 10, 24, 29 |
| 86 | Agrat (568) | 10, 24, 29 |
| 87 | Lilith (569) | 1, 10, 24, 29 |
| 88 | Agrat (570) | 3 |
| 89 | Agrat (571) | 3, 18 |
| 90 | Eisheth (572) | 3 |
| 91 | Eisheth (573) | 3, 18 |
| 92 | Naamah (574) | 3 |
| 93 | Naamah (575) | 3, 18 |
| 94 | Zeus (481) | 1, 10, 24, 29 |
| 95 | Odin (482) | 1, 10, 24, 29 |
| 96 | Beelzebub (483) | 10, 24, 29 |
| 97 | Abdiel (577) | 1, 10, 24, 29 |
| 98 | Ichiro Dazai (578) | 1, 10, 24, 29 |
| 99 | Tiamat (565) | 1, 10, 24, 29 |
| 100 | Dragon Head (593) | 3 |
| 101 | Goat Head (594) | 3 |
| 102 | Camel Head (595) | 3 |
| 103 | Mastema (596) | 10, 24, 29 |
| 104 | Tehom (597) | 10, 24, 29 |
| 105 | Satan (681) | 1, 10, 24, 29 |
| 106 | Arahabaki (682) | 3 |
| 107 | Titania (683) | 3 |
| 108 | Sarasvati (684) | 3 |
| 109 | Yatagarasu (685) | 3 |
| 110 | Ganesha (686) | 3 |
| 111 | Kumbhanda (687) | 3 |
| 112 | Fafnir (688) | 3 |
| 113 | Mada (689) | 3 |
| 114 | Sraosha (690) | 3 |
| 115 | Hariti (691) | 3 |
| 116 | Kaiwan (692) | 3 |
| 117 | Macabre (693) | 3 |
| 118 | Samael (760) | 1, 10, 24, 29 |
| 119 | Lilith's Shadow (761) | 3 |
| 120 | Agrat's Shadow (762) | 3 |
| 121 | Agrat's Shadow (763) | 3, 18 |
| 122 | Eisheth's Shadow (764) | 3 |
| 123 | Eisheth's Shadow (765) | 3, 18 |
| 124 | Naamah's Shadow (766) | 3 |
| 125 | Naamah's Shadow (767) | 3, 18 |
| 126 | Konohana Sakuya (948) | 10, 24, 29 |
| 127 | Dagda (947) | 10, 24, 29 |
| 128 | Masakado (757) | 10, 24, 29 |
| 129 | Masakado (758) | 10, 24, 29 |
| 130 | Marici (783) | 1, 10, 24, 29 |
| 131 | Conquering Mirage (784) | 3 |
| 132 | Stitching Mirage (785) | 3 |
| 133 | Warding Mirage (786) | 3 |
