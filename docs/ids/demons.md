# Demon IDs

These are the demon IDs for `nkm_base`, the `DevilAssetTable` row names and every table keyed by demon. I generated the list from the game data, so each ID, name, race and level is what the retail files say.

Search with Ctrl+F for a name or an ID. The demon ID is the record number in `NKMBaseTable` and the number at the front of the `DevilAssetTable` row name. Some demons share one name (Abdiel is 240 and 264), so the name is not a key. The name comes from `name_id` in the record, which points at a `CharacterName` entry, and mods rename that label. See [CharacterName](../assets/localization/CharacterName.md).

## Free demon slots

265 IDs are free for new demons. Their `DevilAssetTable` row is a reserve row, their base record is the level 1 Jack Frost placeholder, and nothing in the data refers to them. This is the same list `$id` picks from ([New entries](../concepts/new-entries.md)).

541-549, 599-600, 631-640, 642, 644-649, 651-680, 694-699, 702-704, 787-789, 791-800, 894-895, 900-909, 914-920, 949-957, 981-1000, 1003-1100, 1149, 1163-1200

The biggest runs are 1003-1100 (98 IDs), 949-957 plus 981-1000, and 1163-1200 (38 IDs).

186 more IDs are reserve rows that are not clean. They have leftover face, portrait or base data, or an encounter points at them, so I would not use them: 3, 5-6, 10, 18, 33, 39, 48-50, 61-63, 73-74, 90-93, 101-102, 109-110, 123-125, 132-133, 143, 150-151, 153-154, 170, 176-177, 184-187, 196, 199, 208-210, 217-220, 228-230, 239, 252-253, 261-263, 276-277, 284-286, 292-294, 306-309, 320-321, 328-329, 338-340, 347-349, 360-363, 368-370, 380, 382-384, 388-390, 395-399, 429, 478-480, 487-515, 790, 958-980, 1119-1148.

ID 0 is the dummy row. The game has 1201 slots (0-1200). Growing past 1200 means growing every table that has one row per demon.

## Special slots

- 410 is the protagonist's fusion form. The asset row is `410_主人公（合体フォーム）` (主人公 means protagonist). Its name is the Jack Frost placeholder. I found no other row that names the player. The race Nahobino rows (520-528, 530, 540) are boss forms of Jokah, Abdiel and Tsukuyomi.
- 13 non-reserve IDs borrow the Jack Frost placeholder name (test, unused or boss-analyze slots). They say so in the Note column.

## IDs 1-99

| ID | Name | Race | Lv | CharacterName label | DevilAssetTable row | Note |
| --- | --- | --- | --- | --- | --- | --- |
| 1 | Satan | Primal | 99 | `CHR_NAME_001_SATAN` | `001_サタン` |  |
| 2 | Lucifer | Devil | 99 | `CHR_NAME_002_LUCIFER` | `002_ルシファー（金子バージョン）` |  |
| 4 | Dagda | Deity | 80 | `CHR_NAME_004_DAGDA` | `004_ダグザ` |  |
| 7 | Khonsu | Deity | 62 | `CHR_NAME_007_KHONS` | `007_コンス` |  |
| 8 | Zeus | Deity | 86 | `CHR_NAME_008_ZEUS` | `008_ゼウス` |  |
| 9 | Odin | Deity | 77 | `CHR_NAME_009_ODIN` | `009_オーディン` |  |
| 11 | Mitra | Deity | 65 | `CHR_NAME_011_MITRA` | `011_ミトラ` |  |
| 12 | Atavaka | Deity | 54 | `CHR_NAME_012_ATAVAKA` | `012_アタバク` |  |
| 13 | Horus | Deity | 42 | `CHR_NAME_013_HORUS` | `013_ホルス` |  |
| 14 | Thoth | Deity | 33 | `CHR_NAME_014_THOTH` | `014_トート` |  |
| 15 | Khonsu Ra | Deity | 78 | `CHR_NAME_015_KHONSRA` | `015_コンス・ラー` |  |
| 16 | Vishnu | Deity | 87 | `CHR_NAME_016_VISNE` | `016_ヴィシュヌ` |  |
| 17 | Baal | Deity | 93 | `CHR_NAME_017_BAAL` | `017_バアル` |  |
| 19 | Demeter | Megami | 76 | `CHR_NAME_019_DEMETER` | `019_デメテル` |  |
| 20 | Anahita | Megami | 29 | `CHR_NAME_020_ANAHITA` | `020_アナーヒター` |  |
| 21 | Lakshmi | Megami | 70 | `CHR_NAME_021_LAXMI` | `021_ラクシュミ` |  |
| 22 | Norn | Megami | 67 | `CHR_NAME_022_NORN` | `022_ノルン` |  |
| 23 | Idun | Megami | 42 | `CHR_NAME_023_ITHUNN` | `023_イズン` |  |
| 24 | Sarasvati | Megami | 47 | `CHR_NAME_024_SARASVATI` | `024_サラスヴァティ` |  |
| 25 | Ishtar | Lady | 62 | `CHR_NAME_025_ISHTAR` | `025_イシュタル` |  |
| 26 | Scathach | Megami | 55 | `CHR_NAME_026_SCATHACHA` | `026_スカアハ` |  |
| 27 | Parvati | Megami | 35 | `CHR_NAME_027_PARVATHI` | `027_パールヴァティ` |  |
| 28 | Ame-no-Uzume | Megami | 22 | `CHR_NAME_028_AMENOUZUME` | `028_アメノウズメ` |  |
| 29 | Fortuna | Megami | 15 | `CHR_NAME_029_FORTUNA` | `029_フォルトゥナ` |  |
| 30 | Maria | Megami | 83 | `CHR_NAME_030_MARIA` | `030_マリア` |  |
| 31 | Artemis | Megami | 37 | `CHR_NAME_031_ARTEMIS` | `031_アルテミス` |  |
| 32 | Konohana Sakuya | Kunitsu | 50 | `CHR_NAME_032_KONOHANASAKUYA` | `032_コノハナサクヤ` |  |
| 34 | Hanuman | Genma | 46 | `CHR_NAME_034_HANUMAN` | `034_ハヌマーン` |  |
| 35 | Fionn mac Cumhaill | Genma | 71 | `CHR_NAME_035_FIONNMACCUMHAILL` | `035_フィン・マックール` |  |
| 36 | Cu Chulainn | Genma | 52 | `CHR_NAME_036_CUCHULAINN` | `036_クー・フーリン` |  |
| 37 | Kurama Tengu | Genma | 39 | `CHR_NAME_037_KURAMATENGU` | `037_クラマテング` |  |
| 38 | Amanozako | Genma | 76 | `CHR_NAME_038_AMANOZAKO` | `038_アマノザコ` |  |
| 40 | Kresnik | Genma | 60 | `CHR_NAME_040_KRESNIK` | `040_クルースニク` |  |
| 41 | Anansi | Genma | 49 | `CHR_NAME_041_ANANSI` | `041_アナンシ` |  |
| 42 | Koppa Tengu | Yoma | 24 | `CHR_NAME_042_KOPPATENGU` | `042_コッパテング` |  |
| 43 | Apsaras | Yoma | 16 | `CHR_NAME_043_APSARAS` | `043_アプサラス` |  |
| 44 | Agathion | Yoma | 10 | `CHR_NAME_044_AGATHION` | `044_アガシオン` |  |
| 45 | Mandrake | Yoma | 6 | `CHR_NAME_045_MANDRAKE` | `045_マンドレイク` |  |
| 46 | Dís | Yoma | 31 | `CHR_NAME_046_DIS` | `046_ディース` |  |
| 47 | Efreet | Yoma | 52 | `CHR_NAME_047_IFRIT` | `047_イフリート` |  |
| 51 | Titania | Fairy | 57 | `CHR_NAME_051_TITANIA` | `051_ティターニア` |  |
| 52 | Oberon | Fairy | 47 | `CHR_NAME_052_OBERON` | `052_オベロン` |  |
| 53 | Silky | Fairy | 41 | `CHR_NAME_053_SILKY` | `053_シルキー` |  |
| 54 | Setanta | Fairy | 35 | `CHR_NAME_054_SETANTA` | `054_セタンタ` |  |
| 55 | Kelpie | Fairy | 30 | `CHR_NAME_055_KELPIE` | `055_ケルピー` |  |
| 56 | High Pixie | Fairy | 18 | `CHR_NAME_056_HIGHPIXIE` | `056_ハイピクシー` |  |
| 57 | Jack-o'-Lantern | Fairy | 20 | `CHR_NAME_057_JACKOLANTERN` | `057_ジャックランタン` |  |
| 58 | Jack Frost | Fairy | 25 | `CHR_NAME_058_JACKFROST` | `058_ジャックフロスト` |  |
| 59 | Pixie | Fairy | 2 | `CHR_NAME_059_PIXIE` | `059_ピクシー` |  |
| 60 | Nahobeeho | Fairy | 65 | `CHR_NAME_060_NAHOBIHO` | `060_ナホビホ` |  |
| 64 | Queen Medb | Night | 56 | `CHR_NAME_064_QUEENMAB` | `064_クイーンメイブ` |  |
| 65 | Succubus | Night | 38 | `CHR_NAME_065_SUCCUBUS` | `065_サキュバス` |  |
| 66 | Kaiwan | Night | 45 | `CHR_NAME_066_KAIWAN` | `066_キウン` |  |
| 67 | Lilim | Night | 32 | `CHR_NAME_067_LILIM` | `067_リリム` |  |
| 68 | Incubus | Night | 22 | `CHR_NAME_068_INCUBUS` | `068_インキュバス` |  |
| 69 | Mokoi | Night | 16 | `CHR_NAME_069_MOKOI` | `069_モコイ` |  |
| 70 | Sandman | Night | 8 | `CHR_NAME_070_SANDMAN` | `070_ザントマン` |  |
| 71 | Lilith | Night | 68 | `CHR_NAME_071_LILITH` | `071_リリス` |  |
| 72 | Black Frost | Night | 44 | `CHR_NAME_072_JAAKUFROST` | `072_ジャアクフロスト` |  |
| 75 | Nuwa | Lady | 80 | `CHR_NAME_075_JOKA` | `075_ジョカ（第一形態）` |  |
| 76 | Amon | Tyrant | 87 | `CHR_NAME_076_AMON` | `076_アモン` |  |
| 77 | Mara | Tyrant | 67 | `CHR_NAME_077_MARA` | `077_マーラ` |  |
| 78 | Mephisto | Tyrant | 79 | `CHR_NAME_078_MEPHISTO` | `078_メフィスト` |  |
| 79 | Chi You | Tyrant | 77 | `CHR_NAME_079_CHIHYU` | `079_シュウ` |  |
| 80 | Surt | Tyrant | 62 | `CHR_NAME_080_SURT` | `080_スルト` |  |
| 81 | Beelzebub | Tyrant | 95 | `CHR_NAME_081_BEELZEBUB` | `081_ベルゼブブ` |  |
| 82 | Arioch | Tyrant | 75 | `CHR_NAME_082_ARIOCH` | `082_アリオク` |  |
| 83 | Belial | Tyrant | 92 | `CHR_NAME_083_BELIAL` | `083_ベリアル` |  |
| 84 | Abaddon | Tyrant | 72 | `CHR_NAME_084_ABADDON` | `084_アバドン` |  |
| 85 | Moloch | Tyrant | 51 | `CHR_NAME_085_MOLOCH` | `085_モロク` |  |
| 86 | Belphegor | Tyrant | 44 | `CHR_NAME_086_BELPHEGOR` | `086_ベルフェゴール` |  |
| 87 | King Frost | Tyrant | 33 | `CHR_NAME_087_KINGFROST` | `087_キングフロスト` |  |
| 88 | Mithras | Tyrant | 82 | `CHR_NAME_088_MITHRAS` | `088_ミトラス` |  |
| 89 | Loki | Tyrant | 56 | `CHR_NAME_089_LOKI` | `089_ロキ` |  |
| 94 | Huang Long | Dragon | 78 | `CHR_NAME_094_KOURYU` | `094_コウリュウ` |  |
| 95 | Quetzalcoatl | Dragon | 34 | `CHR_NAME_095_QUETZALCOATL` | `095_ケツアルカトル` |  |
| 96 | Qing Long | Dragon | 45 | `CHR_NAME_096_SEIRYU` | `096_セイリュウ` |  |
| 97 | Xuanwu | Dragon | 23 | `CHR_NAME_097_GENBU` | `097_ゲンブ` |  |
| 98 | Ananta | Dragon | 59 | `CHR_NAME_098_ANANTA` | `098_アナンタ` |  |
| 99 | Vritra | Dragon | 52 | `CHR_NAME_099_VRTRA` | `099_ヴリトラ` |  |
## IDs 100-199

| ID | Name | Race | Lv | CharacterName label | DevilAssetTable row | Note |
| --- | --- | --- | --- | --- | --- | --- |
| 100 | Nyami Nyami | Dragon | 13 | `CHR_NAME_100_NYAMINYAMI` | `100_ニャミニャミ` |  |
| 103 | Yamata-no-Orochi | Snake | 72 | `CHR_NAME_103_YAMATANOOROCHI` | `103_ヤマタノオロチ` |  |
| 104 | Naga Raja | Snake | 40 | `CHR_NAME_104_NAGARAJA` | `104_ナーガラジャ` |  |
| 105 | Yurlungur | Snake | 50 | `CHR_NAME_105_YURUNG` | `105_ユルング` |  |
| 106 | Naga | Snake | 27 | `CHR_NAME_106_NAGA` | `106_ナーガ` |  |
| 107 | Nozuchi | Snake | 15 | `CHR_NAME_107_NOZUCHI` | `107_ノズチ` |  |
| 108 | Vouivre | Snake | 20 | `CHR_NAME_108_VOUIVRE` | `108_ヴィーヴル` |  |
| 111 | Vasuki | Drake | 74 | `CHR_NAME_111_VASUKI` | `111_ヴァスキ` |  |
| 112 | Seth | Drake | 67 | `CHR_NAME_112_SETH` | `112_セト` |  |
| 113 | Basilisk | Drake | 31 | `CHR_NAME_113_BASILISK` | `113_バジリスク` |  |
| 114 | Aitvaras | Drake | 17 | `CHR_NAME_114_AITVARAS` | `114_アイトワラス` |  |
| 115 | Hydra | Drake | 53 | `CHR_NAME_115_HYDRA` | `115_ヒュドラ` |  |
| 116 | Fafnir | Drake | 60 | `CHR_NAME_116_FAFNIR` | `116_ファフニール` |  |
| 117 | Zhu Tun She | Drake | 9 | `CHR_NAME_117_CHOTONDA` | `117_チョトンダ` |  |
| 118 | Samael | Drake | 88 | `CHR_NAME_118_SAMAEL` | `118_サマエル` |  |
| 119 | Barong | Avatar | 60 | `CHR_NAME_119_BARONG` | `119_バロン` |  |
| 120 | Anubis | Avatar | 41 | `CHR_NAME_120_ANUBIS` | `120_アヌビス` |  |
| 121 | Makami | Avatar | 21 | `CHR_NAME_121_MAKAMI` | `121_マカミ` |  |
| 122 | Xiezhai | Avatar | 29 | `CHR_NAME_122_KAICHI` | `122_カイチ` |  |
| 126 | Baihu | Holy | 49 | `CHR_NAME_126_BYAKKO` | `126_ビャッコ` |  |
| 127 | Chimera | Holy | 55 | `CHR_NAME_127_CHIMERA` | `127_キマイラ` |  |
| 128 | Cironnup | Holy | 27 | `CHR_NAME_128_CIRONNUP` | `128_チロンヌプ` |  |
| 129 | Shiisaa | Holy | 19 | `CHR_NAME_129_SHISA` | `129_シーサー` |  |
| 130 | Senri | Holy | 43 | `CHR_NAME_130_SENRI` | `130_センリ` |  |
| 131 | Unicorn | Holy | 11 | `CHR_NAME_131_UNICORN` | `131_ユニコーン` |  |
| 134 | Cerberus | Beast | 64 | `CHR_NAME_134_KERBEROS` | `134_ケルベロス` |  |
| 135 | Orthrus | Beast | 42 | `CHR_NAME_135_ORTHRUS` | `135_オルトロス` |  |
| 136 | Loup-garou | Beast | 54 | `CHR_NAME_136_LOUPGAROU` | `136_ルー・ガルー` |  |
| 137 | Nekomata | Beast | 34 | `CHR_NAME_137_NEKOMATA` | `137_ネコマタ` |  |
| 138 | Inugami | Beast | 24 | `CHR_NAME_138_INUGAMI` | `138_イヌガミ` |  |
| 139 | Orobas | Beast | 49 | `CHR_NAME_139_OROBAS` | `139_オロバス` |  |
| 140 | Cait Sith | Beast | 7 | `CHR_NAME_140_CAITSITH` | `140_ケットシー` |  |
| 141 | Dormarth | Wilder | 40 | `CHR_NAME_141_DORMARTH` | `141_ドアマース` |  |
| 142 | Glasya-Labolas | Beast | 59 | `CHR_NAME_142_GLASYALABOLAS` | `142_グラシャラボラス` |  |
| 144 | Bugs | Wilder | 24 | `CHR_NAME_144_BAGS` | `144_バグス` |  |
| 145 | Nue | Wilder | 49 | `CHR_NAME_145_NUE` | `145_ヌエ` |  |
| 146 | Bicorn | Wilder | 14 | `CHR_NAME_146_BICORN` | `146_バイコーン` |  |
| 147 | Mothman | Wilder | 29 | `CHR_NAME_147_MOTHMAN` | `147_モスマン` |  |
| 148 | Fenrir | Wilder | 65 | `CHR_NAME_148_FENRIR` | `148_フェンリル` |  |
| 149 | Peallaidh | Wilder | 8 | `CHR_NAME_149_PEALLAIDH` | `149_ピアレイ` |  |
| 152 | Hayataro | Holy | 40 | `CHR_NAME_152_HAYATARO` | `152_ハヤタロウ` |  |
| 155 | Flaemis | Element | 18 | `CHR_NAME_155_FLAMIES` | `155_フレイミーズ` |  |
| 156 | Aquans | Element | 15 | `CHR_NAME_156_AQUANS` | `156_アクアンズ` |  |
| 157 | Aeros | Element | 12 | `CHR_NAME_157_AEROS` | `157_エアロス` |  |
| 158 | Erthys | Element | 9 | `CHR_NAME_158_ERTHYS` | `158_アーシーズ` |  |
| 159 | Saki Mitama | Mitama | 45 | `CHR_NAME_163_SAKIMITAMA` | `159_サキミタマ（新ダアト）` |  |
| 160 | Kushi Mitama | Mitama | 45 | `CHR_NAME_164_KUSIMITAMA` | `160_クシミタマ（新ダアト）` |  |
| 161 | Nigi Mitama | Mitama | 45 | `CHR_NAME_165_NIGIMITAMA` | `161_ニギミタマ（新ダアト）` |  |
| 162 | Ara Mitama | Mitama | 45 | `CHR_NAME_166_ARAMITAMA` | `162_アラミタマ（新ダアト）` |  |
| 163 | Saki Mitama | Mitama | 10 | `CHR_NAME_163_SAKIMITAMA` | `163_サキミタマ（ダアト１）` |  |
| 164 | Kushi Mitama | Mitama | 10 | `CHR_NAME_164_KUSIMITAMA` | `164_クシミタマ（ダアト１）` |  |
| 165 | Nigi Mitama | Mitama | 10 | `CHR_NAME_165_NIGIMITAMA` | `165_ニギミタマ（ダアト１）` |  |
| 166 | Ara Mitama | Mitama | 10 | `CHR_NAME_166_ARAMITAMA` | `166_アラミタマ（ダアト１）` |  |
| 167 | Saki Mitama | Mitama | 30 | `CHR_NAME_163_SAKIMITAMA` | `167_サキミタマ（ダアト２）` |  |
| 168 | Saki Mitama | Mitama | 45 | `CHR_NAME_163_SAKIMITAMA` | `168_サキミタマ（ダアト３）` |  |
| 169 | Saki Mitama | Mitama | 60 | `CHR_NAME_163_SAKIMITAMA` | `169_サキミタマ（ダアト４）` |  |
| 171 | Black Ooze | Foul | 33 | `CHR_NAME_171_BLACKOOZE` | `171_ブラックウーズ` |  |
| 172 | Legion | Foul | 19 | `CHR_NAME_172_LEGION` | `172_レギオン` |  |
| 173 | Slime | Foul | 1 | `CHR_NAME_173_SLIME` | `173_スライム` |  |
| 174 | Mad Gasser | Foul | 48 | `CHR_NAME_174_MADGASSER` | `174_マッドガッサー` |  |
| 175 | Turbo Granny | Foul | 26 | `CHR_NAME_175_TURBOBACHAN` | `175_ターボばあちゃん` |  |
| 178 | Shiva | Fury | 96 | `CHR_NAME_178_SHIVA` | `178_シヴァ` |  |
| 179 | Mot | Fury | 63 | `CHR_NAME_179_MOT` | `179_モト` |  |
| 180 | Zaou-Gongen | Fury | 72 | `CHR_NAME_180_ZAOUGONGEN` | `180_ザオウゴンゲン` |  |
| 181 | Asura | Fury | 84 | `CHR_NAME_181_ASURAOH` | `181_アスラおう` |  |
| 182 | Chernobog | Fury | 52 | `CHR_NAME_182_TCHERNOBOG` | `182_チェルノボグ` |  |
| 183 | Dionysus | Fury | 44 | `CHR_NAME_183_DIONYSUS` | `183_ディオニュソス` |  |
| 188 | Danu | Lady | 93 | `CHR_NAME_188_DANU` | `188_ダヌー` |  |
| 189 | Inanna | Lady | 87 | `CHR_NAME_189_INANNA` | `189_イナンナ` |  |
| 190 | Kali | Femme | 74 | `CHR_NAME_190_KALI` | `190_カーリー` |  |
| 191 | Cybele | Lady | 56 | `CHR_NAME_191_CYBELE` | `191_キュベレ` |  |
| 192 | Skadi | Lady | 67 | `CHR_NAME_192_SKADI` | `192_スカディ` |  |
| 193 | Isis | Lady | 46 | `CHR_NAME_193_ISIS` | `193_イシス` |  |
| 194 | Kikuri-Hime | Lady | 24 | `CHR_NAME_194_KIKURIHIME` | `194_キクリヒメ` |  |
| 195 | Hariti | Lady | 35 | `CHR_NAME_195_HARITI` | `195_ハリティー` |  |
| 197 | Nuwa | Lady | 89 | `CHR_NAME_075_JOKA` | `197_ジョカ（第ニ形態）` |  |
| 198 | Alilat | Lady | 81 | `CHR_NAME_198_ALILAT` | `198_アリラト` |  |
## IDs 200-299

| ID | Name | Race | Lv | CharacterName label | DevilAssetTable row | Note |
| --- | --- | --- | --- | --- | --- | --- |
| 200 | Thor | Kishin | 66 | `CHR_NAME_200_THOR` | `200_トール` |  |
| 201 | Futsunushi | Wargod | 69 | `CHR_NAME_201_HUTSUNUSI` | `201_フツヌシ` |  |
| 202 | Attis | Kishin | 27 | `CHR_NAME_202_ATTIS` | `202_アティス` |  |
| 203 | Bishamonten | Kishin | 58 | `CHR_NAME_203_BISHAMONTEN` | `203_ビシャモンテン` |  |
| 204 | Jikokuten | Kishin | 51 | `CHR_NAME_204_JIKOKUTEN` | `204_ジコクテン` |  |
| 205 | Koumokuten | Kishin | 44 | `CHR_NAME_205_KOUMOKUTEN` | `205_コウモクテン` |  |
| 206 | Zouchouten | Kishin | 36 | `CHR_NAME_206_ZOCHOTEN` | `206_ゾウチョウテン` |  |
| 207 | Marici | Kishin | 78 | `CHR_NAME_207` | `207_マリシテン` |  |
| 211 | Arahabaki | Kunitsu | 62 | `CHR_NAME_211_ARAHABAKI` | `211_アラハバキ` |  |
| 212 | Oyamatsumi | Kunitsu | 40 | `CHR_NAME_212_OYAMATSUMI` | `212_オオヤマツミ` |  |
| 213 | Kushinada-Hime | Kunitsu | 49 | `CHR_NAME_213_KUSHINADAHIME` | `213_クシナダヒメ` |  |
| 214 | Sukuna-Hikona | Kunitsu | 37 | `CHR_NAME_214_SUKUNAHIKONA` | `214_スクナヒコナ` |  |
| 215 | Okuninushi | Kunitsu | 55 | `CHR_NAME_215_OKUNINUSHI` | `215_オオクニヌシ` |  |
| 216 | Take-Minakata | Kunitsu | 19 | `CHR_NAME_216_TAKEMINAKATA` | `216_タケミナカタ` |  |
| 221 | Ganesha | Wargod | 57 | `CHR_NAME_221_GANESA` | `221_ガネーシャ` |  |
| 222 | Siegfried | Wargod | 63 | `CHR_NAME_222_SIEGFRIED` | `222_ジークフリート` |  |
| 223 | Valkyrie | Yoma | 40 | `CHR_NAME_223_VALKYRJA` | `223_ヴァルキリー` |  |
| 224 | Yoshitsune | Wargod | 45 | `CHR_NAME_224_YOSHITSUNE` | `224_ヨシツネ` |  |
| 225 | Neko Shogun | Wargod | 5 | `CHR_NAME_225_NEKOSHOGUN` | `225_ネコショウグン` |  |
| 226 | Nezha Taizi | Wargod | 28 | `CHR_NAME_226_NATATAISHI` | `226_ナタタイシ` |  |
| 227 | Masakado | Wargod | 94 | `CHR_NAME_227_MASAKADO` | `227_マサカド` |  |
| 231 | Mada | Vile | 76 | `CHR_NAME_231_MADA` | `231_マダ` |  |
| 232 | Girimekhala | Vile | 66 | `CHR_NAME_232_GIRIMEKRA` | `232_ギリメカラ` |  |
| 233 | Pazuzu | Vile | 52 | `CHR_NAME_233_PAZUZU` | `233_パズス` |  |
| 234 | Mishaguji | Vile | 42 | `CHR_NAME_234_MISHAGUJISAMA` | `234_ミシャグジさま` |  |
| 235 | Baphomet | Vile | 33 | `CHR_NAME_235_BAPHOMET` | `235_バフォメット` |  |
| 236 | Lahmu | Vile | 48 | `CHR_NAME_236_LAHMU_III` | `236_ラフム（第三形態）` |  |
| 237 | Saturnus | Vile | 88 | `CHR_NAME_237_SATURNUS` | `237_サトゥルヌス` |  |
| 238 | Tzitzimitl | Vile | 75 | `CHR_NAME_238_TZITZIMITL` | `238_ツィツィミトル` |  |
| 240 | Abdiel | Herald | 80 | `CHR_NAME_240_ABDIEL` | `240_アブディエル` |  |
| 241 | Metatron | Herald | 95 | `CHR_NAME_241_METATRON` | `241_メタトロン` |  |
| 242 | Michael | Herald | 90 | `CHR_NAME_242_MIKAEL` | `242_ミカエル` |  |
| 243 | Gabriel | Herald | 86 | `CHR_NAME_243_GABRIEL` | `243_ガブリエル` |  |
| 244 | Sraosha | Herald | 77 | `CHR_NAME_244_SRAOSHA` | `244_スラオシャ` |  |
| 245 | Raphael | Herald | 84 | `CHR_NAME_245_RAPHAEL` | `245_ラファエル` |  |
| 246 | Sandalphon | Herald | 88 | `CHR_NAME_246_SANDALPHON` | `246_サンダルフォン` |  |
| 247 | Uriel | Herald | 82 | `CHR_NAME_247_URIEL` | `247_ウリエル` |  |
| 248 | Camael | Herald | 69 | `CHR_NAME_248_KAMAEL` | `248_カマエル` |  |
| 249 | Melchizedek | Herald | 60 | `CHR_NAME_249_MELCHIZEDEK` | `249_メルキセデク` |  |
| 250 | Mastema | Herald | 83 | `CHR_NAME_250_MANSEMAT` | `250_マンセマット` |  |
| 251 | Armaiti | Herald | 53 | `CHR_NAME_251_ARMAITI` | `251_アールマティ` |  |
| 254 | Throne | Divine | 64 | `CHR_NAME_254_THRONE` | `254_ソロネ` |  |
| 255 | Dominion | Divine | 50 | `CHR_NAME_255_DOMINION` | `255_ドミニオン` |  |
| 256 | Power | Divine | 39 | `CHR_NAME_256_POWER` | `256_パワー` |  |
| 257 | Principality | Divine | 28 | `CHR_NAME_257_PRINCIPALITY` | `257_プリンシパリティ` |  |
| 258 | Archangel | Divine | 18 | `CHR_NAME_258_ARCANGEL` | `258_アークエンジェル` |  |
| 259 | Angel | Divine | 10 | `CHR_NAME_259_ANGEL` | `259_エンジェル` |  |
| 260 | Cherub | Divine | 71 | `CHR_NAME_260_CHERUB` | `260_ケルプ` |  |
| 264 | Abdiel | Fallen | 89 | `CHR_NAME_240_ABDIEL` | `264_アブディエル（堕天）` |  |
| 265 | Adramelech | Fallen | 71 | `CHR_NAME_265_ADRAMELEK` | `265_アドラメレク` |  |
| 266 | Flauros | Fallen | 50 | `CHR_NAME_266_FLAUROS` | `266_フラロウス` |  |
| 267 | Nebiros | Fallen | 67 | `CHR_NAME_267_NEBIROS` | `267_ネビロス` |  |
| 268 | Berith | Fallen | 24 | `CHR_NAME_268_BERITH` | `268_ベリス` |  |
| 269 | Ose | Fallen | 44 | `CHR_NAME_269_OSE` | `269_オセ` |  |
| 270 | Eligor | Fallen | 37 | `CHR_NAME_270_ELIGOR` | `270_エリゴール` |  |
| 271 | Forneus | Fallen | 31 | `CHR_NAME_271_FORNEUS` | `271_フォルネウス` |  |
| 272 | Andras | Fallen | 18 | `CHR_NAME_272_ANDRAS` | `272_アンドラス` |  |
| 273 | Decarabia | Fallen | 55 | `CHR_NAME_273_DECARABIA` | `273_デカラビア` |  |
| 274 | Halphas | Fallen | 11 | `CHR_NAME_274_HALPHAS` | `274_ハルパス` |  |
| 275 | Azazel | Fallen | 61 | `CHR_NAME_275_AZAZEL` | `275_アザゼル` |  |
| 278 | Garuda | Avian | 64 | `CHR_NAME_278_GARUDA` | `278_ガルーダ` |  |
| 279 | Zhuque | Avian | 43 | `CHR_NAME_279_SUZAKU` | `279_スザク` |  |
| 280 | Yatagarasu | Avian | 54 | `CHR_NAME_280_YATAGARASU` | `280_ヤタガラス` |  |
| 281 | Jatayu | Avian | 32 | `CHR_NAME_281_JATAYU` | `281_ジャターユ` |  |
| 282 | Feng Huang | Avian | 22 | `CHR_NAME_282_HOUOU` | `282_ホウオウ` |  |
| 283 | Thunderbird | Avian | 38 | `CHR_NAME_283_THUNDERBIRD` | `283_サンダーバード` |  |
| 287 | Anzu | Raptor | 48 | `CHR_NAME_287_ANZU` | `287_アンズー` |  |
| 288 | Zhen | Raptor | 14 | `CHR_NAME_288_CHIN` | `288_チン` |  |
| 289 | Muu Shuwuu | Raptor | 38 | `CHR_NAME_289_MOSHOBOU` | `289_モー・ショボー` |  |
| 290 | Onmoraki | Raptor | 4 | `CHR_NAME_290_ONMORAKI` | `290_オンモラキ` |  |
| 291 | Gurulu | Raptor | 68 | `CHR_NAME_291_GURR` | `291_グルル` |  |
| 295 | Cleopatra | Femme | 61 | `CHR_NAME_295_CLEOPATRA` | `295_クレオパトラ` |  |
| 296 | Rangda | Femme | 70 | `CHR_NAME_296_RANGDA` | `296_ランダ` |  |
| 297 | Dakini | Femme | 46 | `CHR_NAME_297_DAKINI` | `297_ダーキニー` |  |
| 298 | Atropos | Femme | 64 | `CHR_NAME_298_ATROPOS` | `298_アトロポス` |  |
| 299 | Yakshini | Femme | 30 | `CHR_NAME_299_YAKSINI` | `299_ヤクシニー` |  |
## IDs 300-399

| ID | Name | Race | Lv | CharacterName label | DevilAssetTable row | Note |
| --- | --- | --- | --- | --- | --- | --- |
| 300 | Lachesis | Femme | 58 | `CHR_NAME_300_LACHESIS` | `300_ラケシス` |  |
| 301 | Clotho | Femme | 52 | `CHR_NAME_301_CLOTHO` | `301_クロト` |  |
| 302 | Manananggal | Femme | 25 | `CHR_NAME_302_MANANANGGAL` | `302_マナナンガル` |  |
| 303 | Lamia | Femme | 36 | `CHR_NAME_303_LAMIA` | `303_ラミア` |  |
| 304 | Mermaid | Femme | 12 | `CHR_NAME_304_MERMAID` | `304_マーメイド` |  |
| 305 | Leanan Sidhe | Femme | 17 | `CHR_NAME_305_LHIANNANSHEE` | `305_リャナンシー` |  |
| 310 | Ongyo-Ki | Brute | 75 | `CHR_NAME_310_ONGYOKI` | `310_オンギョウキ` |  |
| 311 | Shiki-Ouji | Brute | 29 | `CHR_NAME_311_SHIKIOJI` | `311_シキオウジ` |  |
| 312 | Sui-Ki | Brute | 56 | `CHR_NAME_312_SUIKI` | `312_スイキ` |  |
| 313 | Fuu-Ki | Brute | 63 | `CHR_NAME_313_FUUKI` | `313_フウキ` |  |
| 314 | Kin-Ki | Brute | 49 | `CHR_NAME_314_KINKI` | `314_キンキ` |  |
| 315 | Azumi | Brute | 11 | `CHR_NAME_315_AZUMI` | `315_アズミ` |  |
| 316 | Ippon-Datara | Brute | 17 | `CHR_NAME_316_IPPONDATARA` | `316_イッポンダタラ` |  |
| 317 | Daemon | Brute | 7 | `CHR_NAME_317_DAIMON` | `317_ダイモーン` |  |
| 318 | Oni | Brute | 23 | `CHR_NAME_318_ONI` | `318_オニ` |  |
| 319 | Karasu Tengu | Brute | 35 | `CHR_NAME_319_KARASUTENGU` | `319_カラステング` |  |
| 322 | Hecatoncheires | Jaki | 55 | `CHR_NAME_322_HEKATONCHEIR` | `322_ヘカトンケイル` |  |
| 323 | Loa | Jaki | 30 | `CHR_NAME_323_LOA` | `323_ロア` |  |
| 324 | Rakshasa | Jaki | 20 | `CHR_NAME_324_RAKSHASA` | `324_ラクシャーサ` |  |
| 325 | Turdak | Jaki | 11 | `CHR_NAME_325_TURDAK` | `325_トゥルダク` |  |
| 326 | Macabre | Jaki | 43 | `CHR_NAME_326_MACABRE` | `326_マカーブル` |  |
| 327 | Gremlin | Jaki | 5 | `CHR_NAME_327_GREMLIN` | `327_グレムリン` |  |
| 330 | Kaya-no-Hime | Jirae | 21 | `CHR_NAME_330_KAYANOHIME` | `330_カヤノヒメ` |  |
| 331 | Tsuchigumo | Jirae | 13 | `CHR_NAME_331_TSUCHIGUMO` | `331_ツチグモ` |  |
| 332 | Narcissus | Jirae | 38 | `CHR_NAME_332_NARCISSUS` | `332_ナルキッソス` |  |
| 333 | Hua Po | Jirae | 31 | `CHR_NAME_333_KAHAKU` | `333_カハク` |  |
| 334 | Koropokkur | Jirae | 26 | `CHR_NAME_334_KORPOKKUR` | `334_コロポックル` |  |
| 335 | Sudama | Jirae | 17 | `CHR_NAME_335_SUDAMA` | `335_スダマ` |  |
| 336 | Kodama | Jirae | 6 | `CHR_NAME_336_KODAMA` | `336_コダマ` |  |
| 337 | Gogmagog | Jirae | 61 | `CHR_NAME_337_GOGMAGOG` | `337_ゴグマゴグ` |  |
| 341 | Pisaca | Haunt | 31 | `CHR_NAME_341_PISHACHA` | `341_ピシャーチャ` |  |
| 342 | Kumbhanda | Haunt | 41 | `CHR_NAME_342_KUMBHANDA` | `342_クバンダ` |  |
| 343 | Poltergeist | Haunt | 25 | `CHR_NAME_343_POLTERGEIST` | `343_ポルターガイスト` |  |
| 344 | Obariyon | Haunt | 12 | `CHR_NAME_344_OBARIYON` | `344_オバリヨン` |  |
| 345 | Preta | Haunt | 3 | `CHR_NAME_345_GAKI` | `345_ガキ` |  |
| 346 | Kudlak | Haunt | 60 | `CHR_NAME_346_KUDLAK` | `346_クドラク` |  |
| 350 | Trumpeter | Fiend | 73 | `CHR_NAME_350_TRUMPETER` | `350_トランペッター` |  |
| 351 | Mother Harlot | Fiend | 64 | `CHR_NAME_351_MOTHERHARLET` | `351_マザーハーロット` |  |
| 352 | Black Rider | Fiend | 52 | `CHR_NAME_352_BLACKRIDER` | `352_ブラックライダー` |  |
| 353 | Red Rider | Fiend | 47 | `CHR_NAME_353_REDRIDER` | `353_レッドライダー` |  |
| 354 | White Rider | Fiend | 43 | `CHR_NAME_354_WHITERIDER` | `354_ホワイトライダー` |  |
| 355 | Alice | Fiend | 40 | `CHR_NAME_355_ALICE` | `355_アリス` |  |
| 356 | Hell Biker | Fiend | 36 | `CHR_NAME_356_HELLSANGEL` | `356_ヘルズエンジェル` |  |
| 357 | Daisoujou | Fiend | 30 | `CHR_NAME_357_DAISOUJOU` | `357_だいそうじょう` |  |
| 358 | Pale Rider | Fiend | 57 | `CHR_NAME_358_PALERIDER` | `358_ペイルライダー` |  |
| 359 | Matador | Fiend | 24 | `CHR_NAME_359_MATADOR` | `359_マタドール` |  |
| 364 | Tao | Panagia | 78 | `CHR_NAME_365` | `364_磯野上タオ（ロウの女神_第一形態）没予定` |  |
| 365 | Tao | Panagia | 60 | `CHR_NAME_365` | `365_タオ（ロウの女神_第二形態）` |  |
| 366 | Yoko | Panagia | 82 | `CHR_NAME_366_YOKO` | `366_ヨーコ（カオスの女神_第二形態）` |  |
| 367 | Jack Frost | Deity | 1 | `CHR_NAME_058_JACKFROST` | `367_尋峯ヨーコ（カオスの女神_第二形態）※未使用？` | name is the Jack Frost placeholder |
| 371 | Kushi Mitama | Mitama | 30 | `CHR_NAME_164_KUSIMITAMA` | `371_クシミタマ（ダアト２）` |  |
| 372 | Kushi Mitama | Mitama | 45 | `CHR_NAME_164_KUSIMITAMA` | `372_クシミタマ（ダアト３）` |  |
| 373 | Kushi Mitama | Mitama | 60 | `CHR_NAME_164_KUSIMITAMA` | `373_クシミタマ（ダアト４）` |  |
| 374 | Nigi Mitama | Mitama | 30 | `CHR_NAME_165_NIGIMITAMA` | `374_ニギミタマ（ダアト２）` |  |
| 375 | Nigi Mitama | Mitama | 45 | `CHR_NAME_165_NIGIMITAMA` | `375_ニギミタマ（ダアト３）` |  |
| 376 | Nigi Mitama | Mitama | 60 | `CHR_NAME_165_NIGIMITAMA` | `376_ニギミタマ（ダアト４）` |  |
| 377 | Ara Mitama | Mitama | 30 | `CHR_NAME_166_ARAMITAMA` | `377_アラミタマ（ダアト２）` |  |
| 378 | Ara Mitama | Mitama | 45 | `CHR_NAME_166_ARAMITAMA` | `378_アラミタマ（ダアト３）` |  |
| 379 | Ara Mitama | Mitama | 60 | `CHR_NAME_166_ARAMITAMA` | `379_アラミタマ（ダアト４）` |  |
| 381 | Hare of Inaba | UMA | 31 | `CHR_NAME_381_INABASIROUSAGI` | `381_イナバシロウサギ` |  |
| 385 | Kinmamon | Enigma | 68 | `CHR_NAME_385_KINMAMON` | `385_キンマモン` |  |
| 386 | Onyankopon | Enigma | 50 | `CHR_NAME_386_ONYANKOPON` | `386_オニャンコポン` |  |
| 387 | Amabie | Enigma | 39 | `CHR_NAME_387_AMABIE` | `387_アマビエ` |  |
| 391 | Lilith | Qadištu | 72 | `CHR_NAME_071_LILITH` | `391_神聖娼婦1（リリス）` |  |
| 392 | Agrat | Qadištu | 68 | `CHR_NAME_392_AGRAT` | `392_神聖娼婦2（アグラト）` |  |
| 393 | Naamah | Qadištu | 63 | `CHR_NAME_393_NAAMAH` | `393_神聖娼婦3（ナアマ）` |  |
| 394 | Eisheth | Qadištu | 66 | `CHR_NAME_394_EISHETH` | `394_神聖娼婦4（エイシェト）` |  |
## IDs 400-499

| ID | Name | Race | Lv | CharacterName label | DevilAssetTable row | Note |
| --- | --- | --- | --- | --- | --- | --- |
| 400 | Hayataro | Holy | 16 | `CHR_NAME_152_HAYATARO` | `400_ハヤタロウ（６末用仲魔）` |  |
| 401 | Cleopatra | Femme | 16 | `CHR_NAME_295_CLEOPATRA` | `401_クレオパトラ（６末用仲魔）` |  |
| 402 | Cu Chulainn | Genma | 16 | `CHR_NAME_036_CUCHULAINN` | `402_クー・フーリン（６末用仲魔）` |  |
| 403 | Jack Frost | Deity | 1 | `CHR_NAME_058_JACKFROST` | `403_ラフム触手（ボスアナライズ用）` | name is the Jack Frost placeholder |
| 404 | Preta | Haunt | 15 | `CHR_NAME_345_GAKI` | `404_ガキ（６末用雑魚敵）` |  |
| 405 | Turdak | Jaki | 16 | `CHR_NAME_325_TURDAK` | `405_トゥルダク（６末用雑魚敵）` |  |
| 406 | Daemon | Brute | 16 | `CHR_NAME_317_DAIMON` | `406_ダイモーン（６末用雑魚敵）` |  |
| 407 | Beelzebub | Tyrant | 20 | `CHR_NAME_081_BEELZEBUB` | `407_ベルゼブブ（６末用ボス）` |  |
| 408 | Daemon | Brute | 1 | `CHR_NAME_317_DAIMON` | `408_ダイモーン（７末用）` |  |
| 409 | Shohei Yakumo | Meta | 1 | `CHR_NAME_465` | `409_八雲ショウヘイ（確認用）` |  |
| 410 | Jack Frost | Deity | 1 | `CHR_NAME_058_JACKFROST` | `410_主人公（合体フォーム）` | protagonist fusion form (asset row says 主人公); name is the Jack Frost placeholder |
| 411 | Anahita | Megami | 41 | `CHR_NAME_020_ANAHITA` | `411_アナーヒター（７末用）` |  |
| 412 | Aitvaras | Drake | 11 | `CHR_NAME_114_AITVARAS` | `412_アイトワラス（a1.5用仲魔）` |  |
| 413 | Fortuna | Megami | 11 | `CHR_NAME_029_FORTUNA` | `413_フォルトゥナ（a1.5用仲魔）` |  |
| 414 | High Pixie | Fairy | 10 | `CHR_NAME_056_HIGHPIXIE` | `414_ハイピクシー（a1.5用仲魔）` |  |
| 415 | Kaya-no-Hime | Jirae | 11 | `CHR_NAME_330_KAYANOHIME` | `415_カヤノヒメ（a1.5用仲魔）` |  |
| 416 | Adramelech | Fallen | 20 | `CHR_NAME_265_ADRAMELEK` | `416_アドラメレク（a2用）` |  |
| 417 | Decarabia | Fallen | 18 | `CHR_NAME_273_DECARABIA` | `417_デカラビア（a2用）` |  |
| 418 | Legion | Foul | 18 | `CHR_NAME_172_LEGION` | `418_レギオン（a2用）` |  |
| 419 | King Frost | Tyrant | 20 | `CHR_NAME_087_KINGFROST` | `419_キングフロスト（巨大戦検証用）` |  |
| 420 | Amon | Tyrant | 20 | `CHR_NAME_076_AMON` | `420_アモン（巨大戦検証用）` |  |
| 421 | Sukuna-Hikona | Kunitsu | 36 | `CHR_NAME_214_SUKUNAHIKONA` | `421_スクナヒコナ（７末用）` |  |
| 422 | Idun | Megami | 30 | `CHR_NAME_023_ITHUNN` | `422_イズン（７末用）` |  |
| 423 | Kaya-no-Hime | Jirae | 12 | `CHR_NAME_330_KAYANOHIME` | `423_カヤノヒメ（α2国防ミッション用）` |  |
| 424 | Lahmu's Tentacle | Vile | 1 | `CHR_NAME_403` | `424_ラフム触手` |  |
| 425 | Jack Frost | Deity | 1 | `CHR_NAME_058_JACKFROST` | `425_ラフム仮面` | name is the Jack Frost placeholder |
| 426 | Jack Frost | Deity | 9 | `CHR_NAME_058_JACKFROST` | `426_ロウ子（テスト用）` | name is the Jack Frost placeholder |
| 427 | Idun | Megami | 30 | `CHR_NAME_023_ITHUNN` | `427_イズン２（７末用）` |  |
| 428 | Idun | Megami | 30 | `CHR_NAME_023_ITHUNN` | `428_イズン３（７末用）` |  |
| 430 | Daemon | Brute | 3 | `CHR_NAME_317_DAIMON` | `430_ダイモーン（イベント雑魚）` |  |
| 431 | Preta | Haunt | 1 | `CHR_NAME_345_GAKI` | `431_ガキ（イベント雑魚）` |  |
| 432 | Hydra | Drake | 15 | `CHR_NAME_115_HYDRA` | `432_ヒュドラ（イベントボス：トウキョウタワー）` |  |
| 433 | Eligor | Fallen | 20 | `CHR_NAME_270_ELIGOR` | `433_エリゴール（必須クエスト）` |  |
| 434 | Andras | Fallen | 19 | `CHR_NAME_272_ANDRAS` | `434_アンドラス（必須クエスト）` |  |
| 435 | Nuwa | Lady | 22 | `CHR_NAME_075_JOKA` | `435_ジョカ（イベントボス：議事堂）` |  |
| 436 | Daemon | Brute | 19 | `CHR_NAME_317_DAIMON` | `436_ダイモーン（イベント雑魚：万魔会談）` |  |
| 437 | Naga Raja | Snake | 24 | `CHR_NAME_104_NAGARAJA` | `437_ナーガラジャ（イベント雑魚：万魔会談）` |  |
| 438 | Naga | Snake | 21 | `CHR_NAME_106_NAGA` | `438_ナーガ（イベント雑魚：万魔会談）` |  |
| 439 | Anzu | Raptor | 20 | `CHR_NAME_287_ANZU` | `439_アンズー（イベント雑魚：浄増寺）` |  |
| 440 | Lamia | Femme | 19 | `CHR_NAME_303_LAMIA` | `440_ラミア（イベント雑魚：浄増寺）` |  |
| 441 | Lahmu | Vile | 23 | `CHR_NAME_236_LAHMU_III` | `441_ラフム第一形態（イベントボス：浄増寺）` |  |
| 442 | Aitvaras | Drake | 17 | `CHR_NAME_114_AITVARAS` | `442_アイトワラス（イベント雑魚：学校）` |  |
| 443 | Andras | Fallen | 18 | `CHR_NAME_272_ANDRAS` | `443_アンドラス（イベント雑魚：学校）` |  |
| 444 | Rakshasa | Jaki | 20 | `CHR_NAME_324_RAKSHASA` | `444_ラクシャーサ（イベント雑魚：学校）` |  |
| 445 | Incubus | Night | 20 | `CHR_NAME_068_INCUBUS` | `445_インキュバス（イベント雑魚：学校）` |  |
| 446 | Oni | Brute | 21 | `CHR_NAME_318_ONI` | `446_オニ（イベント雑魚：学校）` |  |
| 447 | Manananggal | Femme | 22 | `CHR_NAME_302_MANANANGGAL` | `447_マナナンガル（イベント雑魚：学校）` |  |
| 448 | Shiki-Ouji | Brute | 22 | `CHR_NAME_311_SHIKIOJI` | `448_シキオウジ（イベント雑魚：学校）` |  |
| 449 | Tsuchigumo | Jirae | 18 | `CHR_NAME_331_TSUCHIGUMO` | `449_ツチグモ（イベント雑魚：学校）` |  |
| 450 | Loup-garou | Beast | 28 | `CHR_NAME_136_LOUPGAROU` | `450_ルー・ガルー（必須クエスト：新港南橋）` |  |
| 451 | Fionn mac Cumhaill | Genma | 32 | `CHR_NAME_035_FIONNMACCUMHAILL` | `451_フィン・マックール（イベントボス：シナガワ付近）` |  |
| 452 | Lahmu | Vile | 38 | `CHR_NAME_236_LAHMU_III` | `452_ラフム第二形態（イベントボス：シナガワ付近）` |  |
| 453 | Lahmu | Vile | 38 | `CHR_NAME_236_LAHMU_III` | `453_ラフム第三形態（イベントボス：シナガワ付近）` |  |
| 454 | Surt | Tyrant | 49 | `CHR_NAME_080_SURT` | `454_スルト（イベントボス：炎の壁付近）` |  |
| 455 | Ishtar | Lady | 52 | `CHR_NAME_025_ISHTAR` | `455_イシュタル（イベントボス：装身具未破壊）` |  |
| 456 | Ishtar | Lady | 52 | `CHR_NAME_025_ISHTAR` | `456_イシュタル（イベントボス：装身具破壊１）` |  |
| 457 | Ishtar | Lady | 52 | `CHR_NAME_025_ISHTAR` | `457_イシュタル（イベントボス：装身具破壊２）` |  |
| 458 | Ishtar | Lady | 52 | `CHR_NAME_025_ISHTAR` | `458_イシュタル（イベントボス：装身具破壊３）` |  |
| 459 | Ishtar | Lady | 52 | `CHR_NAME_025_ISHTAR` | `459_イシュタル（イベントボス：装身具破壊４）` |  |
| 460 | Ishtar | Lady | 52 | `CHR_NAME_025_ISHTAR` | `460_イシュタル（イベントボス：装身具破壊５）` |  |
| 461 | Ishtar | Lady | 52 | `CHR_NAME_025_ISHTAR` | `461_イシュタル（イベントボス：装身具破壊６）` |  |
| 462 | Ishtar | Lady | 52 | `CHR_NAME_025_ISHTAR` | `462_イシュタル（イベントボス：装身具破壊７）` |  |
| 463 | Arioch | Tyrant | 55 | `CHR_NAME_082_ARIOCH` | `463_アリオク（イベントボス：ＣＨＡＯＳダンジョン）` |  |
| 464 | Decarabia | Fallen | 54 | `CHR_NAME_273_DECARABIA` | `464_デカラビア（イベント雑魚：アリオクお供）` |  |
| 465 | Shohei Yakumo | Meta | 46 | `CHR_NAME_465` | `465_八雲ショウヘイ（イベントボス：アキハバラ付近）` |  |
| 466 | Chernobog | Fury | 53 | `CHR_NAME_182_TCHERNOBOG` | `466_チェルノボグ（イベントボス：ＣＨＡＯＳダンジョン）` |  |
| 467 | Abdiel | Herald | 58 | `CHR_NAME_240_ABDIEL` | `467_アブディエル（イベントボス：万魔会談）` |  |
| 468 | Vasuki | Drake | 72 | `CHR_NAME_111_VASUKI` | `468_ヴァスキ（イベントボス：第四ダアト）` |  |
| 469 | Zeus | Deity | 72 | `CHR_NAME_008_ZEUS` | `469_ゼウス（イベントボス：第四ダアト）` |  |
| 470 | Odin | Deity | 72 | `CHR_NAME_009_ODIN` | `470_オーディン（イベントボス：第四ダアト）` |  |
| 471 | Melchizedek | Herald | 79 | `CHR_NAME_249_MELCHIZEDEK` | `471_メルキセデク（イベントボス：アティルト神性界）` |  |
| 472 | Sraosha | Herald | 80 | `CHR_NAME_244_SRAOSHA` | `472_スラオシャ（イベントボス：アティルト神性界）` |  |
| 473 | Alilat | Lady | 81 | `CHR_NAME_198_ALILAT` | `473_アリラト（イベントボス：アティルト神性界）` |  |
| 474 | Flauros | Fallen | 78 | `CHR_NAME_266_FLAUROS` | `474_フラロウス（アリラトのお供１）` |  |
| 475 | Ose | Fallen | 78 | `CHR_NAME_269_OSE` | `475_オセ（アリラトのお供２）` |  |
| 476 | Melchizedek | Herald | 79 | `CHR_NAME_249_MELCHIZEDEK` | `476_メルキセデク（同名イベントボスの増援用）` |  |
| 477 | Metatron | Herald | 79 | `CHR_NAME_241_METATRON` | `477_メタトロン（イベントボス：LAWダンジョン）` |  |
| 481 | Zeus | Deity | 72 | `CHR_NAME_008_ZEUS` | `481_ゼウス（ボス：第四ダアト新ルート）` |  |
| 482 | Odin | Deity | 72 | `CHR_NAME_009_ODIN` | `482_オーディン（ボス：第四ダアト新ルート）` |  |
| 483 | Beelzebub | Tyrant | 72 | `CHR_NAME_081_BEELZEBUB` | `483_ベルゼブブ（ボス：第四ダアト新ルート）` |  |
| 484 | Power | Divine | 42 | `CHR_NAME_256_POWER` | `484_パワー（新ダアトメインクエ用雑兵）` |  |
| 485 | Dominion | Divine | 52 | `CHR_NAME_255_DOMINION` | `485_ドミニオン（新ダンジョンメインクエ中ボス用）` |  |
| 486 | Cherub | Divine | 54 | `CHR_NAME_260_CHERUB` | `486_ケルプ（新ダンジョンメインクエ中ボス用）` |  |
## IDs 500-599

| ID | Name | Race | Lv | CharacterName label | DevilAssetTable row | Note |
| --- | --- | --- | --- | --- | --- | --- |
| 516 | Khonsu | Deity | 64 | `CHR_NAME_007_KHONS` | `516_コンス（イベントボス）` |  |
| 517 | Anubis | Avatar | 74 | `CHR_NAME_120_ANUBIS` | `517_アヌビス（コンス・ラーお供）` |  |
| 518 | Thoth | Deity | 74 | `CHR_NAME_014_THOTH` | `518_トート（コンス・ラーお供）` |  |
| 519 | Khonsu Ra | Deity | 78 | `CHR_NAME_015_KHONSRA` | `519_コンス・ラー（イベントボス）` |  |
| 520 | Nuwa | Nahobino | 83 | `CHR_NAME_075_JOKA` | `520_ジョカ（ナホビノ：本体）` |  |
| 521 | Thunder Bit | Nahobino | 83 | `CHR_NAME_492` | `521_ジョカ（ナホビノ：ファンネル１）` |  |
| 522 | Thunder Bit | Nahobino | 83 | `CHR_NAME_492` | `522_ジョカ（ナホビノ：ファンネル２）` |  |
| 523 | Thunder Bit | Nahobino | 83 | `CHR_NAME_492` | `523_ジョカ（ナホビノ：ファンネル３）` |  |
| 524 | Thunder Bit | Nahobino | 83 | `CHR_NAME_492` | `524_ジョカ（ナホビノ：ファンネル４）` |  |
| 525 | Abdiel | Nahobino | 83 | `CHR_NAME_240_ABDIEL` | `525_アブディエル（ナホビノ：本体）` |  |
| 526 | Depraved Arm | Nahobino | 83 | `CHR_NAME_491` | `526_アブディエル（ナホビノ：手）` |  |
| 527 | Depraved Wing | Nahobino | 83 | `CHR_NAME_490` | `527_アブディエル（ナホビノ：翼）` |  |
| 528 | Tsukuyomi | Nahobino | 83 | `CHR_NAME_493` | `528_ツクヨミ（イベントボス：本物）` |  |
| 529 | Lucifer | Matter | 99 | `CHR_NAME_002_LUCIFER` | `529_ルシファー（イベントボス：白１）` |  |
| 530 | Tsukuyomi | Nahobino | 83 | `CHR_NAME_493` | `530_ツクヨミ（イベントボス：偽物）` |  |
| 531 | Brimstone Star | Matter | 99 | `CHR_NAME_400` | `531_ルシファー（落星：火炎）` |  |
| 532 | Cocytus Star | Matter | 99 | `CHR_NAME_401` | `532_ルシファー（落星：氷結）` |  |
| 533 | Morning Star | Matter | 99 | `CHR_NAME_402` | `533_ルシファー（明けの明星）` |  |
| 534 | Lucifer | Matter | 99 | `CHR_NAME_002_LUCIFER` | `534_ルシファー（イベントボス：黒）` |  |
| 535 | Lucifer | Matter | 99 | `CHR_NAME_002_LUCIFER` | `535_ルシファー（イベントボス：白２）` |  |
| 536 | Demi-fiend | Chaos | 99 | `CHR_NAME_495` | `536_人修羅（写せ身用データ）` |  |
| 537 | Lucifer | Matter | 85 | `CHR_NAME_002_LUCIFER` | `537_弱ルシファー` |  |
| 538 | Brimstone Star | Matter | 85 | `CHR_NAME_400` | `538_弱ルシファー（落星：火炎）` |  |
| 539 | Cocytus Star | Matter | 85 | `CHR_NAME_401` | `539_弱ルシファー（落星：氷結）` |  |
| 540 | Tsukuyomi | Nahobino | 83 | `CHR_NAME_493` | `540_ツクヨミ（実像）` |  |
| 550 | Nuwa | Lady | 49 | `CHR_NAME_075_JOKA` | `550_ジョカ（新ダアトボス）` |  |
| 551 | Nyami Nyami | Dragon | 1 | `CHR_NAME_100_NYAMINYAMI` | `551_ニャミニャミ（イベントボス）` |  |
| 552 | Glasya-Labolas | Beast | 8 | `CHR_NAME_142_GLASYALABOLAS` | `552_グラシャラボラス（ダアト１ボス）` |  |
| 553 | Naamah | Qadištu | 18 | `CHR_NAME_393_NAAMAH` | `553_ナアマ（ダアト１ボス）` |  |
| 554 | Naamah | Qadištu | 22 | `CHR_NAME_393_NAAMAH` | `554_ナアマ（品川駅ボス）` |  |
| 555 | Glasya-Labolas | Beast | 21 | `CHR_NAME_142_GLASYALABOLAS` | `555_グラシャラボラス（品川駅ボス）` |  |
| 556 | Lahmu | Vile | 24 | `CHR_NAME_236_LAHMU_III` | `556_ラフム第二形態（イベントボス：学園）` |  |
| 557 | Lahmu | Vile | 24 | `CHR_NAME_236_LAHMU_III` | `557_ラフム第三形態（イベントボス：学園）` |  |
| 558 | Lahmu's Tentacle | Vile | 24 | `CHR_NAME_403` | `558_ラフムの触手（ボスお供：学園）` |  |
| 559 | Eisheth | Qadištu | 28 | `CHR_NAME_394_EISHETH` | `559_エイシェト（ダアト２新ボス）` |  |
| 560 | Eisheth | Qadištu | 28 | `CHR_NAME_394_EISHETH` | `560_エイシェト（ダアト２徘徊強敵シンボル）` |  |
| 561 | Yuzuru Atsuta | Human | 38 | `CHR_NAME_466_YUDURU` | `561_ユヅル（ダアト２新ボス）` |  |
| 562 | Hayataro | Holy | 38 | `CHR_NAME_152_HAYATARO` | `562_ハヤタロウ（ダアト２新ボス）` |  |
| 563 | Hayataro | Holy | 38 | `CHR_NAME_152_HAYATARO` | `563_ハヤタロウ（ダアト２新ボス）蘇生召喚用` |  |
| 564 | Abdiel | Herald | 58 | `CHR_NAME_240_ABDIEL` | `564_アブディエル（新ダンジョンボス）` |  |
| 565 | Tiamat | Drake | 83 | `CHR_NAME_496` | `565_ティアマト（新ルートラスボス１？）` |  |
| 566 | Khonsu | Deity | 46 | `CHR_NAME_007_KHONS` | `566_コンス（新ダアト進行中ボス）` |  |
| 567 | Shohei Yakumo | Meta | 49 | `CHR_NAME_465` | `567_八雲ショウヘイ（新ダアトボス）` |  |
| 568 | Agrat | Qadištu | 50 | `CHR_NAME_392_AGRAT` | `568_アグラト（新ダアトボス）` |  |
| 569 | Lilith | Qadištu | 52 | `CHR_NAME_391_LILITH` | `569_リリス（新ダアトボス）` |  |
| 570 | Agrat | Qadištu | 50 | `CHR_NAME_392_AGRAT` | `570_アグラト（リリスの初期お供）` |  |
| 571 | Agrat | Qadištu | 50 | `CHR_NAME_392_AGRAT` | `571_アグラト（リリスのお供　復活用）` |  |
| 572 | Eisheth | Qadištu | 50 | `CHR_NAME_394_EISHETH` | `572_エイシェト（リリスの初期お供）` |  |
| 573 | Eisheth | Qadištu | 50 | `CHR_NAME_394_EISHETH` | `573_エイシェト（リリスのお供　復活用）` |  |
| 574 | Naamah | Qadištu | 50 | `CHR_NAME_393_NAAMAH` | `574_ナアマ（リリスの初期お供）` |  |
| 575 | Naamah | Qadištu | 50 | `CHR_NAME_393_NAAMAH` | `575_ナアマ（リリスのお供　復活用）` |  |
| 576 | Agrat | Qadištu | 50 | `CHR_NAME_392_AGRAT` | `576_アグラト（新ダアト徘徊）` |  |
| 577 | Abdiel | Fallen | 80 | `CHR_NAME_240_ABDIEL` | `577_堕天アブディエル（新ルート至高天ボス）` |  |
| 578 | Ichiro Dazai | Human | 80 | `CHR_NAME_467_ICHIRO` | `578_イチロウ（新ルート至高天ボス）` |  |
| 579 | Isis | Lady | 45 | `CHR_NAME_193_ISIS` | `579_イシス（新ルートボス）` |  |
| 580 | Lamia | Femme | 44 | `CHR_NAME_303_LAMIA` | `580_ラミア（イシスのお供）` |  |
| 581 | Matador | Fiend | 21 | `CHR_NAME_359_MATADOR` | `581_マタドール（大マガツカ）` |  |
| 582 | Jack Frost | Deity | 1 | `CHR_NAME_058_JACKFROST` | `582_シュウ（大マガツカ）` | name is the Jack Frost placeholder |
| 583 | Jack Frost | Deity | 1 | `CHR_NAME_058_JACKFROST` | `583_アモン（大マガツカ）` | name is the Jack Frost placeholder |
| 584 | Moloch | Tyrant | 16 | `CHR_NAME_085_MOLOCH` | `584_モロク（大マガツカ）` |  |
| 585 | Trumpeter | Fiend | 77 | `CHR_NAME_350_TRUMPETER` | `585_トランペッター（大マガツカ）` |  |
| 586 | Mother Harlot | Fiend | 74 | `CHR_NAME_351_MOTHERHARLET` | `586_マザーハーロット（大マガツカ）` |  |
| 587 | Surt | Tyrant | 80 | `CHR_NAME_080_SURT` | `587_スルト（大マガツカ）` |  |
| 588 | Daisoujou | Fiend | 56 | `CHR_NAME_357_DAISOUJOU` | `588_だいそうじょう（大マガツカ）` |  |
| 589 | Belphegor | Tyrant | 45 | `CHR_NAME_086_BELPHEGOR` | `589_ベルフェゴール（大マガツカ）` |  |
| 590 | Jack Frost | Deity | 1 | `CHR_NAME_058_JACKFROST` | `590_メフィスト（大マガツカ）` | name is the Jack Frost placeholder |
| 591 | Beelzebub | Tyrant | 80 | `CHR_NAME_081_BEELZEBUB` | `591_ベルゼブブ(大マガツカ)` |  |
| 592 | Sukuna-Hikona | Kunitsu | 18 | `CHR_NAME_214_SUKUNAHIKONA` | `592_スクナヒコナ（大マガツカ）` |  |
| 593 | Dragon Head | Drake | 83 | `CHR_NAME_456` | `593_龍頭（ティアマトの部位）` |  |
| 594 | Goat Head | Drake | 83 | `CHR_NAME_457` | `594_山羊頭（ティアマトの部位）` |  |
| 595 | Camel Head | Drake | 83 | `CHR_NAME_458` | `595_駱駝頭（ティアマトの部位）` |  |
| 596 | Mastema | Herald | 84 | `CHR_NAME_250_MANSEMAT` | `596_マンセマット（ヨーコルートラスボス）` |  |
| 597 | Tehom | Void | 84 | `CHR_NAME_404` | `597_テホム・ティアマト（タオルートラスボス）` |  |
| 598 | Mastema | Herald | 83 | `CHR_NAME_250_MANSEMAT` | `598_マンセマット（動作テスト用）` |  |
## IDs 600-699

| ID | Name | Race | Lv | CharacterName label | DevilAssetTable row | Note |
| --- | --- | --- | --- | --- | --- | --- |
| 601 | Jack Frost | Fairy | 25 | `CHR_NAME_058_JACKFROST` | `601_ジャックフロスト（小マガツカ）` |  |
| 602 | Makami | Avatar | 28 | `CHR_NAME_121_MAKAMI` | `602_マカミ（小マガツカ）` |  |
| 603 | Feng Huang | Avian | 28 | `CHR_NAME_282_HOUOU` | `603_ホウオウ（小マガツカ）` |  |
| 604 | Naga Raja | Snake | 40 | `CHR_NAME_104_NAGARAJA` | `604_ナーガラジャ（小マガツカ）` |  |
| 605 | Mishaguji | Vile | 41 | `CHR_NAME_234_MISHAGUJISAMA` | `605_ミシャグジさま（小マガツカ）` |  |
| 606 | Anzu | Raptor | 41 | `CHR_NAME_287_ANZU` | `606_アンズー（小マガツカ）` |  |
| 607 | Kaiwan | Night | 42 | `CHR_NAME_066_KAIWAN` | `607_キウン（小マガツカ）` |  |
| 608 | Hanuman | Genma | 44 | `CHR_NAME_034_HANUMAN` | `608_ハヌマーン（小マガツカ）` |  |
| 609 | Oberon | Fairy | 44 | `CHR_NAME_052_OBERON` | `609_オベロン（小マガツカ）` |  |
| 610 | Mermaid | Femme | 10 | `CHR_NAME_304_MERMAID` | `610_マーメイド（小マガツカ）` |  |
| 611 | Isis | Lady | 44 | `CHR_NAME_193_ISIS` | `611_イシス（小マガツカ）` |  |
| 612 | Cu Chulainn | Genma | 46 | `CHR_NAME_036_CUCHULAINN` | `612_クー・フーリン（小マガツカ）` |  |
| 613 | Dakini | Femme | 46 | `CHR_NAME_297_DAKINI` | `613_ダーキニー（小マガツカ）` |  |
| 614 | Silky | Fairy | 47 | `CHR_NAME_053_SILKY` | `614_シルキ―（小マガツカ）` |  |
| 615 | Sarasvati | Megami | 47 | `CHR_NAME_024_SARASVATI` | `615_サラスヴァティ（小マガツカ）` |  |
| 616 | Kushinada-Hime | Kunitsu | 47 | `CHR_NAME_213_KUSHINADAHIME` | `616_クシナダヒメ（小マガツカ）` |  |
| 617 | Yurlungur | Snake | 50 | `CHR_NAME_105_YURUNG` | `617_ユルング（小マガツカ）` |  |
| 618 | Scathach | Megami | 61 | `CHR_NAME_026_SCATHACHA` | `618_スカアハ（小マガツカ）` |  |
| 619 | Cybele | Lady | 61 | `CHR_NAME_191_CYBELE` | `619_キュベレ（小マガツカ）` |  |
| 620 | Yamata-no-Orochi | Snake | 67 | `CHR_NAME_103_YAMATANOOROCHI` | `620_ヤマタノオロチ（小マガツカ）` |  |
| 621 | Slime | Foul | 99 | `CHR_NAME_173_SLIME` | `621_スライム（小マガツカ）` |  |
| 622 | Pixie | Fairy | 99 | `CHR_NAME_059_PIXIE` | `622_ピクシー（小マガツカ）` |  |
| 623 | Yatagarasu | Avian | 59 | `CHR_NAME_280_YATAGARASU` | `623_ヤタガラス（小マガツカ）` |  |
| 624 | Throne | Divine | 59 | `CHR_NAME_254_THRONE` | `624_ソロネ（小マガツカ）` |  |
| 625 | Mitra | Deity | 59 | `CHR_NAME_011_MITRA` | `625_ミトラ（小マガツカ）` |  |
| 626 | Rangda | Femme | 63 | `CHR_NAME_296_RANGDA` | `626_ランダ（小マガツカ）` |  |
| 627 | Skadi | Lady | 65 | `CHR_NAME_192_SKADI` | `627_スカディ（小マガツカ）` |  |
| 628 | Atavaka | Deity | 65 | `CHR_NAME_012_ATAVAKA` | `628_アタバク（小マガツカ）` |  |
| 629 | Barong | Avatar | 65 | `CHR_NAME_119_BARONG` | `629_バロン（小マガツカ）` |  |
| 630 | Siegfried | Wargod | 65 | `CHR_NAME_222_SIEGFRIED` | `630_ジークフリート（小マガツカ）` |  |
| 641 | Kaya-no-Hime | Jirae | 16 | `CHR_NAME_330_KAYANOHIME` | `641_カヤノヒメ（大マガツカお供）` |  |
| 643 | Jack Frost | Deity | 1 | `CHR_NAME_058_JACKFROST` | `643_ナホビノアブディエル（ボスアナライズ用）` | name is the Jack Frost placeholder |
| 650 | Jack Frost | Deity | 1 | `CHR_NAME_058_JACKFROST` | `650_ナホビノジョカ（ボスアナライズ用）` | name is the Jack Frost placeholder |
| 681 | Satan | Primal | 99 | `CHR_NAME_001_SATAN` | `681_サタン（サブクエ）` |  |
| 682 | Arahabaki | Kunitsu | 95 | `CHR_NAME_211_ARAHABAKI` | `682_アラハバキ（サタンのお供）` |  |
| 683 | Titania | Fairy | 95 | `CHR_NAME_051_TITANIA` | `683_ティターニア（サタンのお供）` |  |
| 684 | Sarasvati | Megami | 95 | `CHR_NAME_024_SARASVATI` | `684_サラスヴァティ（サタンのお供）` |  |
| 685 | Yatagarasu | Avian | 95 | `CHR_NAME_280_YATAGARASU` | `685_ヤタガラス（サタンのお供）` |  |
| 686 | Ganesha | Wargod | 95 | `CHR_NAME_221_GANESA` | `686_ガネーシャ（サタンのお供）` |  |
| 687 | Kumbhanda | Haunt | 95 | `CHR_NAME_342_KUMBHANDA` | `687_クバンダ（サタンのお供）` |  |
| 688 | Fafnir | Drake | 95 | `CHR_NAME_116_FAFNIR` | `688_ファフニール（サタンのお供）` |  |
| 689 | Mada | Vile | 95 | `CHR_NAME_231_MADA` | `689_マダ（サタンのお供）` |  |
| 690 | Sraosha | Herald | 95 | `CHR_NAME_244_SRAOSHA` | `690_スラオシャ（サタンのお供）` |  |
| 691 | Hariti | Lady | 95 | `CHR_NAME_195_HARITI` | `691_ハリティー（サタンのお供）` |  |
| 692 | Kaiwan | Night | 95 | `CHR_NAME_066_KAIWAN` | `692_キウン（サタンのお供）` |  |
| 693 | Macabre | Jaki | 95 | `CHR_NAME_326_MACABRE` | `693_マカーブル（サタンのお供）` |  |
## IDs 700-799

| ID | Name | Race | Lv | CharacterName label | DevilAssetTable row | Note |
| --- | --- | --- | --- | --- | --- | --- |
| 700 | Jack Frost | Deity | 40 | `CHR_NAME_058_JACKFROST` | `700_ロウ子（女神テスト用）` | name is the Jack Frost placeholder |
| 701 | Jack Frost | Deity | 40 | `CHR_NAME_058_JACKFROST` | `701_カオ子（女神テスト用）` | name is the Jack Frost placeholder |
| 705 | Mandrake | Yoma | 7 | `CHR_NAME_045_MANDRAKE` | `705_マンドレイク（小マガツカ）` |  |
| 706 | Onmoraki | Raptor | 99 | `CHR_NAME_290_ONMORAKI` | `706_オンモラキ（小マガツカ）` |  |
| 707 | Agathion | Yoma | 14 | `CHR_NAME_044_AGATHION` | `707_アガシオン（小マガツカ）` |  |
| 708 | Cait Sith | Beast | 14 | `CHR_NAME_140_CAITSITH` | `708_ケットシー（小マガツカ）` |  |
| 709 | Aitvaras | Drake | 17 | `CHR_NAME_114_AITVARAS` | `709_アイトワラス（小マガツカ）` |  |
| 710 | Leanan Sidhe | Femme | 18 | `CHR_NAME_305_LHIANNANSHEE` | `710_リャナンシー（小マガツカ）` |  |
| 711 | Preta | Haunt | 7 | `CHR_NAME_345_GAKI` | `711_ガキ（小マガツカチュートリアル）` |  |
| 712 | Daemon | Brute | 11 | `CHR_NAME_317_DAIMON` | `712_ダイモーン（小マガツカ）` |  |
| 713 | Preta | Haunt | 99 | `CHR_NAME_345_GAKI` | `713_ガキ（小マガツカ）` |  |
| 714 | Angel | Divine | 12 | `CHR_NAME_259_ANGEL` | `714_エンジェル（小マガツカ）` |  |
| 715 | Tsuchigumo | Jirae | 16 | `CHR_NAME_331_TSUCHIGUMO` | `715_ツチグモ（小マガツカ）` |  |
| 716 | Zhen | Raptor | 15 | `CHR_NAME_288_CHIN` | `716_チン（小マガツカ）` |  |
| 717 | Mokoi | Night | 17 | `CHR_NAME_069_MOKOI` | `717_モコイ（小マガツカ）` |  |
| 718 | Sudama | Jirae | 13 | `CHR_NAME_335_SUDAMA` | `718_スダマ（小マガツカ）` |  |
| 719 | Obariyon | Haunt | 16 | `CHR_NAME_344_OBARIYON` | `719_オバリヨン（小マガツカ）` |  |
| 720 | Ippon-Datara | Brute | 17 | `CHR_NAME_316_IPPONDATARA` | `720_イッポンダタラ（小マガツカ）` |  |
| 721 | Succubus | Night | 40 | `CHR_NAME_065_SUCCUBUS` | `721_サキュバス（新ダアト　小マガツカ）` |  |
| 722 | Muu Shuwuu | Raptor | 40 | `CHR_NAME_289_MOSHOBOU` | `722_モー・ショボー（新ダアト　小マガツカ）` |  |
| 723 | Kumbhanda | Haunt | 40 | `CHR_NAME_342_KUMBHANDA` | `723_クバンダ（新ダアト　小マガツカ）` |  |
| 724 | Senri | Holy | 42 | `CHR_NAME_130_SENRI` | `724_センリ（新ダアト　小マガツカ）` |  |
| 725 | Dormarth | Wilder | 42 | `CHR_NAME_141_DORMARTH` | `725_ドアマース（新ダアト　小マガツカ）` |  |
| 726 | Orthrus | Beast | 43 | `CHR_NAME_135_ORTHRUS` | `726_オルトロス（新ダアト　小マガツカ）` |  |
| 727 | Lamia | Femme | 43 | `CHR_NAME_303_LAMIA` | `727_ラミア（新ダアト　小マガツカ）` |  |
| 728 | Anzu | Raptor | 45 | `CHR_NAME_287_ANZU` | `728_アンズー（新ダアト　小マガツカ）` |  |
| 729 | Mad Gasser | Foul | 47 | `CHR_NAME_174_MADGASSER` | `729_マッドガッサー（新ダアト　小マガツカ）` |  |
| 730 | Efreet | Yoma | 48 | `CHR_NAME_047_IFRIT` | `730_イフリート（新ダアト　小マガツカ）` |  |
| 731 | Orobas | Beast | 48 | `CHR_NAME_139_OROBAS` | `731_オロバス（新ダアト　小マガツカ）` |  |
| 732 | Flauros | Fallen | 48 | `CHR_NAME_266_FLAUROS` | `732_フラロウス（新ダアト　小マガツカ）` |  |
| 733 | Vritra | Dragon | 51 | `CHR_NAME_099_VRTRA` | `733_ヴリトラ（新ダアト　小マガツカ）` |  |
| 734 | Thoth | Deity | 37 | `CHR_NAME_014_THOTH` | `734_トート（小マガツカ）` |  |
| 735 | Manananggal | Femme | 31 | `CHR_NAME_302_MANANANGGAL` | `735_マナナンガル（小マガツカ）` |  |
| 736 | Loa | Jaki | 31 | `CHR_NAME_323_LOA` | `736_ロア（小マガツカ）` |  |
| 737 | Pisaca | Haunt | 32 | `CHR_NAME_341_PISHACHA` | `737_ピシャーチャ（小マガツカ）` |  |
| 738 | Basilisk | Drake | 32 | `CHR_NAME_113_BASILISK` | `738_バジリスク（小マガツカ）` |  |
| 739 | Quetzalcoatl | Dragon | 34 | `CHR_NAME_095_QUETZALCOATL` | `739_ケツアルカトル（小マガツカ）` |  |
| 740 | Black Ooze | Foul | 34 | `CHR_NAME_171_BLACKOOZE` | `740_ブラックウーズ（小マガツカ）` |  |
| 741 | Yakshini | Femme | 33 | `CHR_NAME_299_YAKSINI` | `741_ヤクシニー（小マガツカ）` |  |
| 742 | Setanta | Fairy | 36 | `CHR_NAME_054_SETANTA` | `742_セタンタ（小マガツカ）` |  |
| 743 | Silky | Fairy | 33 | `CHR_NAME_053_SILKY` | `743_シルキー（小マガツカ）` |  |
| 744 | Kelpie | Fairy | 33 | `CHR_NAME_055_KELPIE` | `744_ケルピー（小マガツカ）` |  |
| 745 | Eligor | Fallen | 38 | `CHR_NAME_270_ELIGOR` | `745_エリゴール（小マガツカ）` |  |
| 746 | Baphomet | Vile | 35 | `CHR_NAME_235_BAPHOMET` | `746_バフォメット（小マガツカ）` |  |
| 747 | Forneus | Fallen | 35 | `CHR_NAME_271_FORNEUS` | `747_フォルネウス（小マガツカ）` |  |
| 748 | Lilim | Night | 35 | `CHR_NAME_067_LILIM` | `748_リリム（小マガツカ）` |  |
| 749 | Hariti | Lady | 38 | `CHR_NAME_195_HARITI` | `749_ハリティー（小マガツカ）` |  |
| 750 | Shiisaa | Holy | 19 | `CHR_NAME_129_SHISA` | `750_シーサー（小マガツカ）` |  |
| 751 | Dormarth | Wilder | 12 | `CHR_NAME_141_DORMARTH` | `751_ドアマース（サブクエ）` |  |
| 752 | Nozuchi | Snake | 18 | `CHR_NAME_107_NOZUCHI` | `752_ノズチ（サブクエ）` |  |
| 753 | Kodama | Jirae | 16 | `CHR_NAME_336_KODAMA` | `753_コダマ（サブクエ　ノズチお供）` |  |
| 754 | Turbo Granny | Foul | 22 | `CHR_NAME_175_TURBOBACHAN` | `754_ターボばあちゃん（サブクエ）` |  |
| 755 | Pisaca | Haunt | 35 | `CHR_NAME_341_PISHACHA` | `755_ピシャーチャ（サブクエ）` |  |
| 756 | Zhen | Raptor | 40 | `CHR_NAME_288_CHIN` | `756_チン（サブクエ）` |  |
| 757 | Masakado | Wargod | 94 | `CHR_NAME_227_MASAKADO` | `757_マサカド（クエストボス　弱）` |  |
| 758 | Masakado | Wargod | 99 | `CHR_NAME_227_MASAKADO` | `758_マサカド（クエストボス　強）` |  |
| 759 | Lucifer | Devil | 99 | `CHR_NAME_002_LUCIFER` | `759_旧ルシファー（クエストボス）` |  |
| 760 | Samael | Drake | 88 | `CHR_NAME_118_SAMAEL` | `760_サマエル（クエストボス）` |  |
| 761 | Lilith's Shadow | Qadištu | 85 | `CHR_NAME_486` | `761_リリスの影（サマエルお供）` |  |
| 762 | Agrat's Shadow | Qadištu | 85 | `CHR_NAME_487` | `762_アグラトの影（サマエルお供）` |  |
| 763 | Agrat's Shadow | Qadištu | 85 | `CHR_NAME_487` | `763_アグラトの影（サマエルお供　復活用）` |  |
| 764 | Eisheth's Shadow | Qadištu | 85 | `CHR_NAME_488` | `764_エイシェトの影（サマエルお供）` |  |
| 765 | Eisheth's Shadow | Qadištu | 85 | `CHR_NAME_488` | `765_エイシェトの影（サマエルお供　復活用）` |  |
| 766 | Naamah's Shadow | Qadištu | 85 | `CHR_NAME_489` | `766_ナアマの影（サマエルお供）` |  |
| 767 | Naamah's Shadow | Qadištu | 85 | `CHR_NAME_489` | `767_ナアマの影（サマエルお供　復活用）` |  |
| 768 | Yakshini | Femme | 23 | `CHR_NAME_299_YAKSINI` | `768_ヤクシニー（サブクエ）` |  |
| 769 | Vouivre | Snake | 40 | `CHR_NAME_108_VOUIVRE` | `769_ヴィーヴル（サブクエ）` |  |
| 770 | Onyankopon | Enigma | 50 | `CHR_NAME_386_ONYANKOPON` | `770_オニャンコポン（サブクエ）` |  |
| 771 | Anansi | Genma | 49 | `CHR_NAME_041_ANANSI` | `771_アナンシ（サブクエ）` |  |
| 772 | Kudlak | Haunt | 60 | `CHR_NAME_346_KUDLAK` | `772_クドラク（サブクエ）` |  |
| 773 | Black Ooze | Foul | 58 | `CHR_NAME_171_BLACKOOZE` | `773_ブラックウーズ（サブクエ）` |  |
| 774 | Kresnik | Genma | 60 | `CHR_NAME_040_KRESNIK` | `774_クルースニク（サブクエ）` |  |
| 775 | Yamata-no-Orochi | Snake | 55 | `CHR_NAME_103_YAMATANOOROCHI` | `775_ヤマタノオロチ（サブクエ）` |  |
| 776 | Atavaka | Deity | 50 | `CHR_NAME_012_ATAVAKA` | `776_アタバク（サブクエ）` |  |
| 777 | Rakshasa | Jaki | 49 | `CHR_NAME_324_RAKSHASA` | `777_ラクシャーサ（サブクエ）` |  |
| 778 | Thor | Kishin | 61 | `CHR_NAME_200_THOR` | `778_トール（サブクエ）` |  |
| 779 | Norn | Megami | 75 | `CHR_NAME_022_NORN` | `779_ノルン（サブクエ）` |  |
| 780 | Dís | Yoma | 74 | `CHR_NAME_046_DIS` | `780_ディース（サブクエ）` |  |
| 781 | Andras | Fallen | 39 | `CHR_NAME_272_ANDRAS` | `781_アンドラス（サブクエ）` |  |
| 782 | Saturnus | Vile | 73 | `CHR_NAME_237_SATURNUS` | `782_サトゥルヌス（サブクエ）` |  |
| 783 | Marici | Kishin | 78 | `CHR_NAME_207` | `783_マリシテン（追加サブクエ）` |  |
| 784 | Conquering Mirage | Kishin | 75 | `CHR_NAME_483` | `784_陽炎：戦勝（追加サブクエ　マリシテンのお供）` |  |
| 785 | Stitching Mirage | Kishin | 75 | `CHR_NAME_484` | `785_陽炎：糸針（追加サブクエ　マリシテンのお供）` |  |
| 786 | Warding Mirage | Kishin | 75 | `CHR_NAME_485` | `786_陽炎：除災（追加サブクエ　マリシテンのお供）` |  |
## IDs 800-899

| ID | Name | Race | Lv | CharacterName label | DevilAssetTable row | Note |
| --- | --- | --- | --- | --- | --- | --- |
| 801 | Pazuzu | Vile | 16 | `CHR_NAME_233_PAZUZU` | `801_パズス（サブクエ）` |  |
| 802 | Jatayu | Avian | 25 | `CHR_NAME_281_JATAYU` | `802_ジャターユ（サブクエ）` |  |
| 803 | Anahita | Megami | 18 | `CHR_NAME_020_ANAHITA` | `803_アナーヒター（サブクエ）` |  |
| 804 | Belphegor | Tyrant | 38 | `CHR_NAME_086_BELPHEGOR` | `804_ベルフェゴール（サブクエ）` |  |
| 805 | Zouchouten | Kishin | 36 | `CHR_NAME_206_ZOCHOTEN` | `805_ゾウチョウテン（サブクエ）` |  |
| 806 | Mandrake | Yoma | 32 | `CHR_NAME_045_MANDRAKE` | `806_マンドレイク（サブクエ）` |  |
| 807 | Narcissus | Jirae | 36 | `CHR_NAME_332_NARCISSUS` | `807_ナルキッソス（サブクエ）` |  |
| 808 | Thunderbird | Avian | 35 | `CHR_NAME_283_THUNDERBIRD` | `808_サンダーバード（サブクエ）` |  |
| 809 | Kumbhanda | Haunt | 34 | `CHR_NAME_342_KUMBHANDA` | `809_クバンダ（サブクエ）` |  |
| 810 | Loki | Tyrant | 36 | `CHR_NAME_089_LOKI` | `810_ロキ（サブクエ）` |  |
| 811 | Cironnup | Holy | 27 | `CHR_NAME_128_CIRONNUP` | `811_チロンヌプ（サブクエ）` |  |
| 812 | Chimera | Holy | 50 | `CHR_NAME_127_CHIMERA` | `812_キマイラ（サブクエ）` |  |
| 813 | Hecatoncheires | Jaki | 47 | `CHR_NAME_322_HEKATONCHEIR` | `813_ヘカトンケイル（サブクエ）` |  |
| 814 | Camael | Herald | 54 | `CHR_NAME_248_KAMAEL` | `814_カマエル（サブクエ）` |  |
| 815 | Power | Divine | 48 | `CHR_NAME_256_POWER` | `815_パワー（サブクエ）` |  |
| 816 | Moloch | Tyrant | 51 | `CHR_NAME_085_MOLOCH` | `816_モロク（サブクエ）` |  |
| 817 | Orobas | Beast | 49 | `CHR_NAME_139_OROBAS` | `817_オロバス（サブクエ）` |  |
| 818 | Flauros | Fallen | 50 | `CHR_NAME_266_FLAUROS` | `818_フラロウス（サブクエ）` |  |
| 819 | Koumokuten | Kishin | 44 | `CHR_NAME_205_KOUMOKUTEN` | `819_コウモクテン（サブクエ）` |  |
| 820 | Shiki-Ouji | Brute | 19 | `CHR_NAME_311_SHIKIOJI` | `820_シキオウジ（サブクエ）` |  |
| 821 | King Frost | Tyrant | 28 | `CHR_NAME_087_KINGFROST` | `821_キングフロスト（サブクエ）` |  |
| 822 | Okuninushi | Kunitsu | 50 | `CHR_NAME_215_OKUNINUSHI` | `822_オオクニヌシ（サブクエ）` |  |
| 823 | Sukuna-Hikona | Kunitsu | 47 | `CHR_NAME_214_SUKUNAHIKONA` | `823_スクナヒコナ（サブクエ）` |  |
| 824 | Take-Minakata | Kunitsu | 39 | `CHR_NAME_216_TAKEMINAKATA` | `824_タケミナカタ（サブクエ）` |  |
| 825 | Oyamatsumi | Kunitsu | 43 | `CHR_NAME_212_OYAMATSUMI` | `825_オオヤマツミ（サブクエ）　国津神パーティ` |  |
| 826 | Oyamatsumi | Kunitsu | 48 | `CHR_NAME_212_OYAMATSUMI` | `826_オオヤマツミ（サブクエ）　ダアト1徘徊` |  |
| 827 | Girimekhala | Vile | 46 | `CHR_NAME_232_GIRIMEKRA` | `827_ギリメカラ（サブクエ）` |  |
| 828 | Arahabaki | Kunitsu | 62 | `CHR_NAME_211_ARAHABAKI` | `828_アラハバキ（サブクエ）` |  |
| 829 | Asura | Fury | 71 | `CHR_NAME_181_ASURAOH` | `829_アスラおう（サブクエ）` |  |
| 830 | Mithras | Tyrant | 71 | `CHR_NAME_088_MITHRAS` | `830_ミトラス（サブクエ）` |  |
| 831 | Amon | Tyrant | 73 | `CHR_NAME_076_AMON` | `831_アモン（サブクエ）` |  |
| 832 | Abaddon | Tyrant | 61 | `CHR_NAME_084_ABADDON` | `832_アバドン（サブクエ）` |  |
| 833 | Fionn mac Cumhaill | Genma | 66 | `CHR_NAME_035_FIONNMACCUMHAILL` | `833_フィン・マックール（サブクエ）` |  |
| 834 | Uriel | Herald | 74 | `CHR_NAME_247_URIEL` | `834_ウリエル（サブクエ）` |  |
| 835 | Raphael | Herald | 74 | `CHR_NAME_245_RAPHAEL` | `835_ラファエル（サブクエ）` |  |
| 836 | Gabriel | Herald | 74 | `CHR_NAME_243_GABRIEL` | `836_ガブリエル（サブクエ）` |  |
| 837 | Baal | Deity | 69 | `CHR_NAME_017_BAAL` | `837_バアル（サブクエ）` |  |
| 838 | Zeus | Deity | 82 | `CHR_NAME_008_ZEUS` | `838_ゼウス（サブクエ）` |  |
| 839 | Huang Long | Dragon | 70 | `CHR_NAME_094_KOURYU` | `839_コウリュウ（サブクエ）` |  |
| 840 | Belial | Tyrant | 80 | `CHR_NAME_083_BELIAL` | `840_ベリアル（サブクエ）` |  |
| 841 | Michael | Herald | 80 | `CHR_NAME_242_MIKAEL` | `841_ミカエル（サブクエ）` |  |
| 842 | Maria | Megami | 81 | `CHR_NAME_030_MARIA` | `842_マリア（サブクエ）` |  |
| 843 | Danu | Lady | 81 | `CHR_NAME_188_DANU` | `843_ダヌー（サブクエ）` |  |
| 844 | Inanna | Lady | 81 | `CHR_NAME_189_INANNA` | `844_イナンナ（サブクエ）` |  |
| 845 | Shiva | Fury | 96 | `CHR_NAME_178_SHIVA` | `845_シヴァ（サブクエ）` |  |
| 846 | Qing Long | Dragon | 65 | `CHR_NAME_096_SEIRYU` | `846_セイリュウ（サブクエ）` |  |
| 847 | Zhuque | Avian | 65 | `CHR_NAME_279_SUZAKU` | `847_スザク（サブクエ）` |  |
| 848 | Baihu | Holy | 65 | `CHR_NAME_126_BYAKKO` | `848_ビャッコ（サブクエ）` |  |
| 849 | Xuanwu | Dragon | 65 | `CHR_NAME_097_GENBU` | `849_ゲンブ（サブクエ）` |  |
| 850 | Sui-Ki | Brute | 57 | `CHR_NAME_312_SUIKI` | `850_スイキ（サブクエ）` |  |
| 851 | Kin-Ki | Brute | 57 | `CHR_NAME_314_KINKI` | `851_キンキ（サブクエ）` |  |
| 852 | Fuu-Ki | Brute | 58 | `CHR_NAME_313_FUUKI` | `852_フウキ（サブクエ）` |  |
| 853 | Ongyo-Ki | Brute | 60 | `CHR_NAME_310_ONGYOKI` | `853_オンギョウキ（サブクエ）` |  |
| 854 | Qing Long | Dragon | 45 | `CHR_NAME_096_SEIRYU` | `854_セイリュウ（サブクエ）ダアト１徘徊` |  |
| 855 | Zhuque | Avian | 43 | `CHR_NAME_279_SUZAKU` | `855_スザク（サブクエ）ダアト１徘徊` |  |
| 856 | Baihu | Holy | 49 | `CHR_NAME_126_BYAKKO` | `856_ビャッコ（サブクエ）ダアト１徘徊` |  |
| 857 | Xuanwu | Dragon | 23 | `CHR_NAME_097_GENBU` | `857_ゲンブ（サブクエ）ダアト１徘徊` |  |
| 858 | Jikokuten | Kishin | 51 | `CHR_NAME_204_JIKOKUTEN` | `858_ジコクテン（サブクエ）` |  |
| 859 | Bishamonten | Kishin | 58 | `CHR_NAME_203_BISHAMONTEN` | `859_ビシャモンテン（サブクエ）` |  |
| 860 | Zouchouten | Kishin | 65 | `CHR_NAME_206_ZOCHOTEN` | `860_ゾウチョウテン（サブクエ）ビルドアップ` |  |
| 861 | Koumokuten | Kishin | 65 | `CHR_NAME_205_KOUMOKUTEN` | `861_コウモクテン（サブクエ）ビルドアップ` |  |
| 862 | Jikokuten | Kishin | 65 | `CHR_NAME_204_JIKOKUTEN` | `862_ジコクテン（サブクエ）ビルドアップ` |  |
| 863 | Bishamonten | Kishin | 65 | `CHR_NAME_203_BISHAMONTEN` | `863_ビシャモンテン（サブクエ）ビルドアップ` |  |
| 864 | Horus | Deity | 46 | `CHR_NAME_013_HORUS` | `864_ホルス　ダアト３徘徊` |  |
| 865 | Garuda | Avian | 80 | `CHR_NAME_278_GARUDA` | `865_ガルーダ　ダアト４徘徊` |  |
| 866 | Leanan Sidhe | Femme | 17 | `CHR_NAME_305_LHIANNANSHEE` | `866_リャナンシー（サブクエ）` |  |
| 867 | Ippon-Datara | Brute | 13 | `CHR_NAME_316_IPPONDATARA` | `867_イッポンダタラ（サブクエ）` |  |
| 868 | Apsaras | Yoma | 16 | `CHR_NAME_043_APSARAS` | `868_アプサラス（サブクエ）` |  |
| 869 | Agathion | Yoma | 12 | `CHR_NAME_044_AGATHION` | `869_アガシオン（サブクエ）` |  |
| 870 | Seth | Drake | 62 | `CHR_NAME_112_SETH` | `870_セト（サブクエ　コンスの前座＋徘徊）` |  |
| 871 | Ganesha | Wargod | 92 | `CHR_NAME_221_GANESA` | `871_ガネーシャ(シヴァお供)` |  |
| 872 | Kali | Femme | 92 | `CHR_NAME_190_KALI` | `872_カーリー(シヴァお供)` |  |
| 873 | Dakini | Femme | 92 | `CHR_NAME_297_DAKINI` | `873_ダーキニー(シヴァお供)` |  |
| 874 | Ananta | Dragon | 92 | `CHR_NAME_098_ANANTA` | `874_アナンタ(シヴァお供)` |  |
| 875 | Parvati | Megami | 92 | `CHR_NAME_027_PARVATHI` | `875_パールヴァティ(シヴァお供)` |  |
| 876 | Amanozako | Genma | 51 | `CHR_NAME_038_AMANOZAKO` | `876_アマノザコ（サブクエ）` |  |
| 877 | Zaou-Gongen | Fury | 75 | `CHR_NAME_180_ZAOUGONGEN` | `877_ザオウゴンゲン（サブクエ）` |  |
| 878 | Kurama Tengu | Genma | 69 | `CHR_NAME_037_KURAMATENGU` | `878_クラマテング（サブクエ）` |  |
| 879 | Principality | Divine | 28 | `CHR_NAME_257_PRINCIPALITY` | `879_プリンシパリティ（サブクエ）` |  |
| 880 | Lilim | Night | 32 | `CHR_NAME_067_LILIM` | `880_リリム（サブクエ）` |  |
| 881 | Dionysus | Fury | 44 | `CHR_NAME_183_DIONYSUS` | `881_ディオニュソス（サブクエ）` |  |
| 882 | Black Frost | Night | 44 | `CHR_NAME_072_JAAKUFROST` | `882_ジャアクフロスト（サブクエ）` |  |
| 883 | Futsunushi | Wargod | 69 | `CHR_NAME_201_HUTSUNUSI` | `883_フツヌシ（サブクエ）` |  |
| 884 | Adramelech | Fallen | 71 | `CHR_NAME_265_ADRAMELEK` | `884_アドラメレク（サブクエ）` |  |
| 885 | Mandrake | Yoma | 78 | `CHR_NAME_045_MANDRAKE` | `885_マンドレイク（ダヌーお供）` |  |
| 886 | Jack-o'-Lantern | Fairy | 78 | `CHR_NAME_057_JACKOLANTERN` | `886_ジャックランタン（ダヌーお供）` |  |
| 887 | Jack Frost | Fairy | 78 | `CHR_NAME_058_JACKFROST` | `887_ジャックフロスト（ダヌーお供）` |  |
| 888 | Oni | Brute | 17 | `CHR_NAME_318_ONI` | `888_オニ（サブクエ）` |  |
| 889 | Preta | Haunt | 3 | `CHR_NAME_345_GAKI` | `889_ガキ（サブクエ）` |  |
| 890 | Gogmagog | Jirae | 45 | `CHR_NAME_337_GOGMAGOG` | `890_ゴグマゴグ（新ダアト徘徊）` |  |
| 891 | Gurulu | Raptor | 50 | `CHR_NAME_291_GURR` | `891_グルル（新ダアト徘徊）` |  |
| 892 | Mara | Tyrant | 47 | `CHR_NAME_077_MARA` | `892_マーラ（新ダアト徘徊）` |  |
| 893 | Mara | Tyrant | 47 | `CHR_NAME_077_MARA` | `893_マーラ（徘徊ボスの追加連続戦闘用分体）` |  |
| 896 | King Frost | Tyrant | 1 | `CHR_NAME_087_KINGFROST` | `896_キングフロスト（テスト用）` |  |
| 897 | Shiva | Fury | 1 | `CHR_NAME_178_SHIVA` | `897_シヴァ（テスト用）` |  |
| 898 | Attis | Kishin | 1 | `CHR_NAME_202_ATTIS` | `898_アティス（テスト用）` |  |
| 899 | Mandrake | Yoma | 1 | `CHR_NAME_045_MANDRAKE` | `899_マンドレイク（テスト用）` |  |
## IDs 900-999

| ID | Name | Race | Lv | CharacterName label | DevilAssetTable row | Note |
| --- | --- | --- | --- | --- | --- | --- |
| 910 | Preta | Haunt | 1 | `CHR_NAME_345_GAKI` | `910_ガキ1ｍ` |  |
| 911 | Preta | Haunt | 1 | `CHR_NAME_345_GAKI` | `911_ガキ3ｍ` |  |
| 912 | Preta | Haunt | 1 | `CHR_NAME_345_GAKI` | `912_ガキ6ｍ` |  |
| 913 | Preta | Haunt | 1 | `CHR_NAME_345_GAKI` | `913_ガキ13ｍ` |  |
| 921 | Matador | Fiend | 24 | `CHR_NAME_359_MATADOR` | `921_マタドール（ＤＬＣボス）` |  |
| 922 | Daisoujou | Fiend | 30 | `CHR_NAME_357_DAISOUJOU` | `922_だいそうじょう（ＤＬＣボス）` |  |
| 923 | Hell Biker | Fiend | 36 | `CHR_NAME_356_HELLSANGEL` | `923_ヘルズエンジェル（ＤＬＣボス）` |  |
| 924 | White Rider | Fiend | 43 | `CHR_NAME_354_WHITERIDER` | `924_ホワイトライダー（ＤＬＣボス）` |  |
| 925 | Red Rider | Fiend | 47 | `CHR_NAME_353_REDRIDER` | `925_レッドライダー（ＤＬＣボス）` |  |
| 926 | Black Rider | Fiend | 52 | `CHR_NAME_352_BLACKRIDER` | `926_ブラックライダー（ＤＬＣボス）` |  |
| 927 | Pale Rider | Fiend | 57 | `CHR_NAME_358_PALERIDER` | `927_ペイルライダー（ＤＬＣボス）` |  |
| 928 | Mother Harlot | Fiend | 64 | `CHR_NAME_351_MOTHERHARLET` | `928_マザーハーロット（ＤＬＣボス）` |  |
| 929 | Trumpeter | Fiend | 73 | `CHR_NAME_350_TRUMPETER` | `929_トランペッター（ＤＬＣボス）` |  |
| 930 | Artemis | Megami | 37 | `CHR_NAME_031_ARTEMIS` | `930_アルテミス（ＤＬＣボス）` |  |
| 931 | Cleopatra | Femme | 61 | `CHR_NAME_295_CLEOPATRA` | `931_クレオパトラ（ＤＬＣボス）` |  |
| 932 | Mephisto | Tyrant | 79 | `CHR_NAME_078_MEPHISTO` | `932_メフィスト（ＤＬＣボス）` |  |
| 933 | Quetzalcoatl | Dragon | 34 | `CHR_NAME_095_QUETZALCOATL` | `933_ケツアルカトル（ＤＬＣボス）` |  |
| 934 | Demi-fiend | Chaos | 99 | `CHR_NAME_495` | `934_人修羅（ＤＬＣボス）` |  |
| 935 | Dominion | Divine | 40 | `CHR_NAME_255_DOMINION` | `935_ドミニオン（DLCボスのお供）` |  |
| 936 | Power | Divine | 45 | `CHR_NAME_256_POWER` | `936_パワー（DLCボスのお供）` |  |
| 937 | Legion | Foul | 50 | `CHR_NAME_172_LEGION` | `937_レギオン（DLCボスのお供）` |  |
| 938 | Loa | Jaki | 54 | `CHR_NAME_323_LOA` | `938_ロア（DLCボスのお供）` |  |
| 939 | Legion | Foul | 50 | `CHR_NAME_172_LEGION` | `939_レギオン（DLCボスのお供２）` |  |
| 940 | Cerberus | Beast | 90 | `CHR_NAME_134_KERBEROS` | `940_ケルベロス（DLC人修羅のお供）` |  |
| 941 | Jack Frost | Fairy | 90 | `CHR_NAME_058_JACKFROST` | `941_ジャックフロスト（DLC人修羅のお供）` |  |
| 942 | Pixie | Fairy | 90 | `CHR_NAME_059_PIXIE` | `942_ピクシー（DLC人修羅のお供）` |  |
| 943 | Thor | Kishin | 90 | `CHR_NAME_200_THOR` | `943_トール（DLC人修羅のお供）` |  |
| 944 | Girimekhala | Vile | 90 | `CHR_NAME_232_GIRIMEKRA` | `944_ギリメカラ（DLC人修羅のお供）` |  |
| 945 | Parvati | Megami | 90 | `CHR_NAME_027_PARVATHI` | `945_パールヴァティ（DLC人修羅のお供）` |  |
| 946 | Cu Chulainn | Genma | 90 | `CHR_NAME_036_CUCHULAINN` | `946_クー・フーリン（DLC人修羅のお供）` |  |
| 947 | Dagda | Deity | 80 | `CHR_NAME_004_DAGDA` | `947_ダグザ（DLCボス）` |  |
| 948 | Konohana Sakuya | Kunitsu | 50 | `CHR_NAME_032_KONOHANASAKUYA` | `948_コノハナサクヤ（DLCボス）` |  |
## IDs 1000-1099

| ID | Name | Race | Lv | CharacterName label | DevilAssetTable row | Note |
| --- | --- | --- | --- | --- | --- | --- |
| 1001 | Jack Frost | Deity | 1 | `CHR_NAME_058_JACKFROST` | `1001_キチ男（確認用）` | name is the Jack Frost placeholder |
| 1002 | Slime | Foul | 1 | `CHR_NAME_173_SLIME` | `1002_スライム（全弱点）` |  |
## IDs 1100-1199

| ID | Name | Race | Lv | CharacterName label | DevilAssetTable row | Note |
| --- | --- | --- | --- | --- | --- | --- |
| 1101 | Aogami Type-1 | Proto-fiend | 8 | `CHR_NAME_1102` | `1101_アオガミ壱式（写せ身用）` |  |
| 1102 | Aogami Type-2 | Proto-fiend | 17 | `CHR_NAME_1103` | `1102_アオガミ弐式（写せ身用）` |  |
| 1103 | Aogami Type-3 | Proto-fiend | 25 | `CHR_NAME_1104` | `1103_アオガミ参式（写せ身用）` |  |
| 1104 | Aogami Type-4 | Proto-fiend | 31 | `CHR_NAME_1105` | `1104_アオガミ肆式（写せ身用）` |  |
| 1105 | Aogami Type-5 | Proto-fiend | 36 | `CHR_NAME_1106` | `1105_アオガミ伍式（写せ身用）` |  |
| 1106 | Aogami Type-6 | Proto-fiend | 41 | `CHR_NAME_1107` | `1106_アオガミ陸式（写せ身用）` |  |
| 1107 | Aogami Type-7 | Proto-fiend | 44 | `CHR_NAME_1108` | `1107_アオガミ漆式（写せ身用）` |  |
| 1108 | Aogami Type-8 | Proto-fiend | 48 | `CHR_NAME_1109` | `1108_アオガミ捌式（写せ身用）` |  |
| 1109 | Aogami Type-9 | Proto-fiend | 54 | `CHR_NAME_1110` | `1109_アオガミ玖式（写せ身用）` |  |
| 1110 | Aogami Type-10 | Proto-fiend | 61 | `CHR_NAME_1111` | `1110_アオガミ拾式（写せ身用）` |  |
| 1111 | Aogami Type-0 | Proto-fiend | 67 | `CHR_NAME_1101` | `1111_アオガミ零式（写せ身用）` |  |
| 1112 | Aogami Type-A | Proto-fiend | 12 | `CHR_NAME_1112` | `1112_アオガミ甲型（写せ身用）` |  |
| 1113 | Aogami Type-B | Proto-fiend | 28 | `CHR_NAME_1113` | `1113_アオガミ乙型（写せ身用）` |  |
| 1114 | Aogami Type-C | Proto-fiend | 51 | `CHR_NAME_1114` | `1114_アオガミ丙型（写せ身用）` |  |
| 1115 | Aogami Type-D | Proto-fiend | 72 | `CHR_NAME_1115` | `1115_アオガミ丁型（写せ身用）` |  |
| 1116 | Tsukuyomi Base | Proto-fiend | 52 | `CHR_NAME_1116` | `1116_ツクヨミ・始（写せ身用）` |  |
| 1117 | Tsukuyomi Median | Proto-fiend | 69 | `CHR_NAME_1117` | `1117_ツクヨミ・衷（写せ身用）` |  |
| 1118 | Tsukuyomi Ultimus | Proto-fiend | 80 | `CHR_NAME_1118` | `1118_ツクヨミ・終（写せ身用）` |  |
| 1150 | Yuzuru Atsuta | Human | 8 | `CHR_NAME_466_YUDURU` | `1150_敦田ユヅル（ダアト１）` |  |
| 1151 | Ichiro Dazai | Human | 44 | `CHR_NAME_467_ICHIRO` | `1151_太宰イチロウ（新ダアト）` |  |
| 1152 | Tao Isonokami | Human | 20 | `CHR_NAME_1152` | `1152_磯野上タオ（学園襲撃）` |  |
| 1153 | Yuzuru Atsuta | Human | 44 | `CHR_NAME_466_YUDURU` | `1153_敦田ユヅル（新ダアト）` |  |
| 1154 | Tao Isonokami | Human | 37 | `CHR_NAME_1152` | `1154_磯野上タオ（人間　新ダアト）` |  |
| 1155 | Tao | Panagia | 54 | `CHR_NAME_365` | `1155_タオ（至聖女　新ルートのゲスト）（没予定）` |  |
| 1156 | Tao | Panagia | 55 | `CHR_NAME_365` | `1156_タオ（至聖女　没予定）` |  |
| 1157 | Yoko Hiromine | Human | 7 | `CHR_NAME_1157` | `1157_尋峯ヨーコ（人間　ダアト１）` |  |
| 1158 | Yoko Hiromine | Human | 20 | `CHR_NAME_1157` | `1158_尋峯ヨーコ（人間　学園襲撃）` |  |
| 1159 | Yoko Hiromine | Human | 37 | `CHR_NAME_1157` | `1159_尋峯ヨーコ（人間　新ダアト）` |  |
| 1160 | Yoko | Panagia | 54 | `CHR_NAME_366_YOKO` | `1160_ヨーコ（至聖女　新ルートのゲスト）（没予定）` |  |
| 1161 | Demi-fiend | Chaos | 99 | `CHR_NAME_495` | `1161_人修羅（ゲスト）` |  |
| 1162 | Yuzuru Atsuta | Human | 47 | `CHR_NAME_466_YUDURU` | `1162_敦田ユヅル（新ダアト２回目）` |  |
