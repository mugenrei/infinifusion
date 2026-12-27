# SkillInfoData

The line a skill shows in battle, such as the one after a raise of attack. It is a [binary table](../../concepts/tbcr-records.md), so the service is `smtvv.tbcr`.

`"asset": "skill_info_data"` (the full path is `/Game/Blueprints/Gamedata/BinTable/Battle/Skill/SkillInfoData`)

| `table` | What it is |
| --- | --- |
| `messages` | The lines of skills, 189 of them |
| `innate_messages` | The lines of Innate Skills, 35 of them |

A record belongs to one skill; its `id` says which. `entry` is the record's place in the table, not the skill's number: look it up [below](#which-entry). A
skill without a record shows no line.

The line of the first record stays for 5 seconds:

```json
{ "smtvv.tbcr": [
    { "asset": "skill_info_data", "table": "messages", "entry": 0, "expect": { "id": 118 }, "set": { "seconds": 5 } } ] }
```

`expect` makes sure that it is the skill you mean. For a skill that has no line, [a new record](../../TBCR-SERVICES.md) starts `"from"` one that has.

The game reads this table once, when it starts, so a change counts from the next start.

## Fields

Both tables have the same.

| Field | Type | What it does | In the game |
| --- | --- | --- | --- |
| `id` | i32 | The skill's number; -1 when it has no message | 60 to 950 |
| `message_id` | i32 | The message's number; -1 none | 0 to 444 |
| `seconds` | f32 | How many seconds it stays | 1.5 to 5 |
| `moment` | u8 | When it comes, by its number in [E_SKILL_INFO_MESS_TIMING](../../game/enums.md#e_skill_info_mess_timing) | 0 to 2 |
| `shows_user` | u8 | 1 if the user's name stands in it | 0 to 1 |
| `shows_target` | u8 | 1 if the target's name stands in it | 0 to 1 |
| `other_message_condition` | u8 | 1 if a Miracle that strengthens support shows another message: its number in [E_SKILLINFO_CONDITION](../../game/enums.md#e_skillinfo_condition) | 0 to 1 |
| `other_message_id` | i32 | That other message's number | 0 to 326 |
| `sound` | u8 | The sound that comes with it: 2 a raise, 3 a fall, 5 a revival; 0 none | 0 to 8 |

The table also has `second_message_id`. All of the game's records have the same there, so I can't say what a change does.

`message_id` is a number in the text `/Game/Blueprints/Gamedata/BinTable/Battle/Skill/SkillInfoMess`; to change the words themselves, change [that text](../../concepts/script-messages.md).

## Which entry

### In `messages`

| Skill | Entry |
| --- | ---: |
| Tarukaja (118) | 0 |
| Matarukaja (119) | 1 |
| Hot Dark Matter (334) | 2 |
| Rakukaja (124) | 3 |
| Marakukaja (125) | 4 |
| Harvest Dance (253) | 5 |
| Harvest Dance (314) | 6 |
| Cold Dark Matter (333) | 7 |
| Sukukaja (122) | 8 |
| Masukukaja (123) | 9 |
| Red Capote (278) | 10 |
| Red Capote (295) | 11 |
| Cautious Cheer (230) | 12 |
| Luster Candy (126) | 13 |
| Golden Apple (276) | 14 |
| Light of Order (326) | 15 |
| Fairy Banquet (120) | 16 |
| Taunt (248) | 17 |
| Fierce Roar (260) | 18 |
| Witness Me (267) | 19 |
| Tarunda (128) | 20 |
| Matarunda (129) | 21 |
| Fang Breaker (171) | 22 |
| Sanguine Drain (271) | 23 |
| Heavenly Counter (117) | 24 |
| Rakunda (134) | 25 |
| Marakunda (135) | 26 |
| Pierce Armor (173) | 27 |
| King Bufula (218) | 28 |
| Jack Bufula (220) | 29 |
| Toxic Spray (250) | 30 |
| Pandemonic Crush (389) | 31 |
| Somersault (305) | 32 |
| Tandava (261) | 33 |
| Sukunda (132) | 34 |
| Masukunda (133) | 35 |
| Blinding Strike (174) | 36 |
| Silt of Ruin (291) | 37 |
| Sacrifice of Clay (273) | 38 |
| Panta Spane (379) | 39 |
| Frolic (229) | 40 |
| Stagnant Air (308) | 41 |
| Debilitate (136) | 42 |
| Accursed Poison (113) | 43 |
| Holy Crucifixion (343) | 44 |
| Rasetsu Feast (114) | 45 |
| Dekaja (127) | 46 |
| Dekajaon (145) | 47 |
| Hellish Brand (221) | 48 |
| Hell Exhaust (302) | 49 |
| Dekunda (137) | 50 |
| Matriarch's Love (279) | 51 |
| Matriarch's Love (277) | 52 |
| Charge (142) | 53 |
| Donum Gladi (246) | 54 |
| Charge (288) | 55 |
| Concentrate (143) | 56 |
| Donum Magici (247) | 57 |
| Critical Aura (144) | 58 |
| Impaler's Animus (148) | 59 |
| Bowl of Hygieia (149) | 60 |
| Expand: Critical Aura (121) | 61 |
| Expand: Piercing Aura (130) | 62 |
| Impaler's Glory (138) | 63 |
| Kannabi Veil (306) | 64 |
| Shield of God (131) | 65 |
| Electrify (285) | 66 |
| Electrify (356) | 67 |
| Phys Block (363) | 68 |
| Fire Block (364) | 69 |
| Ice Block (365) | 70 |
| Elec Block (366) | 71 |
| Force Block (367) | 72 |
| Light Block (368) | 73 |
| Dark Block (369) | 74 |
| Tetrakarn (139) | 75 |
| Makarakarn (140) | 76 |
| Do nothing (151) | 77 |
| Called an ally (152) | 78 |
| Call Angel (316) | 79 |
| Call Soldiers (317) | 80 |
| Call Souls (318) | 81 |
| Call Evil (319) | 82 |
| no name (344) | 83 |
| no name (346) | 84 |
| Wait and see (153) | 85 |
| Magatsuhi Harvest (380) | 86 |
| Dreadful Gleam (313) | 87 |
| Recarm (115) | 88 |
| Samarecarm (116) | 89 |
| Eternal Prayer (110) | 90 |
| no name (241) | 91 |
| Contempt of God (342) | 92 |
| Chaotic Will (374) | 93 |
| Chaotic Will (395) | 94 |
| no name (387) | 95 |
| no name (396) | 96 |
| no name (393) | 97 |
| Endure (443) | 98 |
| Enduring Soul (444) | 99 |
| no name (445) | 100 |
| no name (323) | 101 |
| no name (324) | 102 |
| Lightning Pulse (88) | 103 |
| Rising Storm Dragon (286) | 104 |
| Rising Storm Dragon (359) | 105 |
| Rising Storm Dragon (360) | 106 |
| Rising Storm Dragon (361) | 107 |
| Omagatoki: Critical (60) | 108 |
| Omagatoki: Pierce (146) | 109 |
| Omagatoki: Hit (147) | 110 |
| Omagatoki: Adversity (177) | 111 |
| Omagatoki: Free (187) | 112 |
| Omagatoki: Doubler (193) | 113 |
| Omagatoki: Dance (201) | 114 |
| Omagatoki: Sincerity (215) | 115 |
| Omagatoki: Savage (249) | 116 |
| Omagatoki: Luck (274) | 117 |
| Omagatoki: Potential (309) | 118 |
| Omagatoki: Charge (345) | 119 |
| Magatsuhi Harvest (933) | 120 |
| Magatsuhi Plunder (931) | 121 |
| Accursed Poison (940) | 122 |
| Rasetsu Feast (941) | 123 |
| Fairy Banquet (942) | 124 |
| Shield of God (943) | 125 |
| Impaler's Glory (944) | 126 |
| Dekajaon (945) | 127 |
| Entangling Tendrils (833) | 128 |
| Jack Agilao (836) | 129 |
| Heliopolis Dawn (858) | 130 |
| King of Tales (868) | 131 |
| Good Cheer (870) | 132 |
| Root of Evil (875) | 133 |
| Primordial Chaos (327) | 134 |
| Evergreen Dance (921) | 135 |
| Inflaming Divinity (922) | 136 |
| Rakunda (903) | 137 |
| Charge (905) | 138 |
| Witness Me (910) | 139 |
| Cautious Cheer (916) | 140 |
| Feline Fury (801) | 141 |
| Immolating Breath (802) | 142 |
| Frost Storm (803) | 143 |
| Calamitous Thunder (804) | 144 |
| Raging Whirlwind (805) | 145 |
| Holy Wrath (806) | 146 |
| Diabolical Deluge (807) | 147 |
| Oni Formation (810) | 148 |
| Four Heavenly Edicts (811) | 149 |
| Fairies' Game (812) | 150 |
| Bouncy Body (813) | 151 |
| Guardian Angels (814) | 152 |
| Dana's Wisdom (816) | 153 |
| Waves of Order (817) | 154 |
| Rains of Order (818) | 155 |
| Wellspring of Order (819) | 156 |
| Tides of Chaos (820) | 157 |
| Torrent of Chaos (821) | 158 |
| Fountain of Chaos (822) | 159 |
| Omagatoki: Bounty (815) | 160 |
| Omagatoki: Exploit (809) | 161 |
| Omagatoki: Momentum (823) | 162 |
| Omagatoki: Conserve (824) | 163 |
| Omagatoki: Strategize (825) | 164 |
| Magatsuhi Harvest (950) | 165 |
| no name (878) | 166 |
| Mother Earth (879) | 167 |
| Capitulate to Pleasure (881) | 168 |
| Revival Bead (886) | 169 |
| Impaler's Revenge (510) | 170 |
| Primordial Parturition (901) | 171 |
| Qadištu Entropy (907) | 172 |
| Luminescent Mirage (926) | 173 |
| Omnipotent Succession (928) | 174 |
| Annihilation Ray (867) | 175 |
| Boundless Sea (865) | 176 |
| Inception of Chaos (862) | 177 |
| Untainted Wind (864) | 178 |
| no name (859) | 179 |
| Sakuya Sakura (855) | 180 |
| Sakuya Sakura (856) | 181 |
| Blossoming Sakura (857) | 182 |
| Deicidal Poison (853) | 183 |
| Shadow Summoning (854) | 184 |
| Call Allies (946) | 185 |
| Shield of God (842) | 186 |
| Impaler's Glory (843) | 187 |
| Haze Invocation (838) | 188 |

### In `innate_messages`

| Skill | Entry |
| --- | ---: |
| Mother of Ploys (535) | 0 |
| Monstrous Offering (536) | 1 |
| Skyward Withdrawal (537) | 2 |
| Four Horsemen (538) | 3 |
| Curious Dance (539) | 4 |
| Runes of Wisdom (540) | 5 |
| Eye of Ra (541) | 6 |
| Brewing Storm (542) | 7 |
| Eye of Horus (543) | 8 |
| Rallying Aid (545) | 9 |
| Fairy King's Melody (546) | 10 |
| Trumpets of Judgment (547) | 11 |
| Heavenly Reversal (548) | 12 |
| Wanton Rebel (549) | 13 |
| Power Menace (550) | 14 |
| Myopic Pressure (551) | 15 |
| Four Heavenly Kings (567) | 16 |
| Summer Dream (622) | 17 |
| Sacrificial Proxy (623) | 18 |
| Righteous Cross (625) | 19 |
| Divine Dismantlement (626) | 20 |
| Figment of Darkness (629) | 21 |
| Yumi Nagashi (653) | 22 |
| King's Ascendancy (660) | 23 |
| Nation Founder (664) | 24 |
| Hammer of Judgment (679) | 25 |
| Firmament Restoration (687) | 26 |
| Star Fragment (699) | 27 |
| Crime and Punishment (606) | 28 |
| Unwavering Faith (696) | 29 |
| Bit Conversion (697) | 30 |
| Affable Hospitality (617) | 31 |
| Spirited Synergy (616) | 32 |
| Musmahhu (706) | 33 |
| World Ingurgitation (707) | 34 |
