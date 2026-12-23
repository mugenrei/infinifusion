# smtvv.tbcr

Much of SMTVV's game data (demons, skills, fusion recipes, Miracles, UI graphics)
is stored in `MMIAsset` objects whose payload is a TBCR binary: one or more tables
of fixed-size records. `smtvv.tbcr` changes fields of existing records and
appends new records. A definition is registered at once and written into the
asset's bytes each time the game loads it, before the game parses them. The same
service runs on Windows and Switch. Its fields are listed in the
[reference](REFERENCE.md#smtvvtbcr).

## The example in each form

A new Special Fusion recipe, by field names:

```json
{ "smtvv.tbcr": [
    { "asset": "unite", "table": "special_fusion", "id": "my-recipe",
      "set": { "sort_id": 60, "ingredients": [59, 45], "result_id": 1003 } } ] }
```

```lua
smtvv.tbcr { asset = "unite", table = "special_fusion", id = "my-recipe",
             set = { sort_id = 60, ingredients = { 59, 45 }, result_id = 1003 } }
```

```cpp
mod.define("smtvv.tbcr",
    sdk::object({{"asset", "unite"}, {"table", "special_fusion"}, {"id", "my-recipe"},
                 {"set", sdk::object({{"sort_id", 60}, {"ingredients", sdk::list({59, 45})},
                                      {"result_id", 1003}})}}));
```

The same record as raw bytes, as any table without names is written:

```json
{ "smtvv.tbcr": [
    { "asset": "/Game/Blueprints/Gamedata/BinTable/Unite/UniteTable", "table": 4, "id": "my-recipe",
      "record_size": 12, "raw": [ { "offset": 0, "type": "bytes", "value": [60,0,59,0,45,0,0,0,0,0,235,3] } ] } ] }
```

A change to an existing record names it by `entry`, its position; `expect` makes
it apply only while the record holds the game's values:

```json
{ "smtvv.tbcr": [
    { "asset": "nkm_base", "table": "base", "entry": 59,
      "expect": { "level": 2 }, "set": { "level": 5 } } ] }
```

## Records and writes

- `entry` changes an existing record. It keeps every byte it does not write.
  `expect` checks named fields of the record as loaded: if one differs, the
  whole record is left as the game has it and the log names it.
- `id` appends a new record, your name for it, unique in the mod. An append must
  cover every byte of the record, by named fields, raw writes or both.
- `set` writes named fields ([Named tables](#named-tables)). A field holds one
  number, a list for array fields, a string for text fields, `true` or `false`
  for a bool, or an enum value's name or number.
- `raw` writes bytes at an offset within the record:
  `{"offset": 0, "type": "u16", "value": 60}`. Types: `bytes` (a list of bytes),
  `u8`, `i8`, `u16`, `i16`, `u32`, `i32`, `f32`. A value must fit its type. Raw
  writes need `record_size`.
- Writes must stay inside the record and must not overlap. Any table, and any
  byte a named table leaves unnamed, is reachable with raw writes.
- `{"$id": "<label>"}` works in `entry` and in field values
  ([`$id`](REFERENCE.md#new-entries-id)). A record or field it creates is checked
  again when the asset loads: a demon record must still be the unused
  placeholder, a recipe's `sort_id` must not be in the loaded table. A failed
  check refuses that record alone.

## Ownership

- An appended record is identified by its mod, its `id`, the asset and the
  table. Two mods appending identical records get two records; contents are
  never merged.
- A new version replaces an append; withdrawal removes it.
- A change to an existing record owns exactly the bytes it writes. Different
  fields from different mods combine; overlapping writes are decided by priority.

## Publication and results

When the game loads an `MMIAsset` with definitions:

- The bytes as loaded are the baseline, including records added by packaged
  mods. `entry` positions refer to this baseline. Appends follow it in mod and
  `id` order.
- When records are appended, the payload is rebuilt with new section sizes and
  offsets; other tables and unknown bytes are preserved. A payload whose layout
  cannot be rebuilt safely is rejected.
- A larger payload gets a new buffer from Unreal's allocator. It is checked and
  published, and the old buffer is freed once.
- For Special Fusion, the game can rebuild its recipe list from an asset that is
  already loaded. The same publisher runs just before that rebuild, so recipe
  changes take effect on the next fresh build of that list.

`tbcr_state(asset, &state)` (native) reports the latest publication for an exact
asset path:

| `IF_TbcrState` field | Meaning |
| --- | --- |
| `state` | `IF_TBCR_APPLIED`, `IF_TBCR_REJECTED` or `IF_TBCR_OUTCOME_UNKNOWN` |
| `error`, `message` | Reason or summary |
| `application` | Increases with each publication |
| `update_records`, `append_records` | Counts written |
| `before_bytes`, `after_bytes` | Payload size before and after |

It returns `IF_NOT_FOUND` if the asset has not been published since start.

## Named tables

A named field is a byte range in a record together with its type. Each layout
below was read from the game's own record reader in the retail Windows build
(the `MakeUp...Table` functions that turn a TBCR record into the game's
reflected struct) and checked against every base-game record. Names are the
reflected struct fields in plain English. Bytes that no named field covers are
either unused by the reader or have no established meaning; they stay raw.

Array fields take between their minimum and maximum number of values; slots
left out at the end are written as 0 (empty). Text fields take one string of
printable ASCII and are padded with zero bytes; one byte stays zero because the
game reads them up to the first zero.

Fields that hold IDs: `skills`, `auto_skills`, `learned_*.skill` and
`unique_skill` are SkillData IDs (1-400 table 0, 401-800 table 1, 801-950 table
6). `name_id` is a CharacterName entry. NKM `id`, `description_demon_id`, the
fusion `ingredients` and `result_id` are NKMBaseTable record numbers.

### `nkm_base` (NKMBaseTable)

Table `base` (0, 464 bytes, one record per demon ID; `id` equals the record
number in every base record):

| Field | Offset | Type | Meaning |
| --- | ---: | --- | --- |
| `id` | 0 | i32 | Demon ID |
| `name_id` | 4 | i32 | CharacterName entry |
| `race` | 8 | u8 | Race number |
| `alignment_light_dark` | 15 | u8 | 1 neutral, 2 light, 3 dark |
| `alignment_law_chaos` | 16 | u8 | 1 neutral, 4 law, 5 chaos |
| `level` | 20 | i32 | Base level (1-99) |
| `is_recruitable` | 24 | u8 | 1 if the demon can join |
| `description_demon_id` | 44 | i32 | Demon whose description is shown |
| `hp`, `mp` | 48, 52 | i32 | Base HP and MP |
| `hp_growth`, `mp_growth` | 56, 60 | i32 | HP and MP growth |
| `stats.strength` ... `stats.luck` | 64-80 | i32 | Strength, vitality, magic, agility, luck |
| `stats.<stat>_growth` | 84-100 | i32 | Growth of the same five stats |
| `gift_event`, `gift_type` | 104, 105 | u8 | Gift settings (game values, meaning not mapped) |
| `talk_type`, `replacement_talk_type` | 108, 109 | u8 | Conversation personality |
| `skills` | 132 | i32 x 1-8 | Innate skills |
| `auto_skills` | 164 | i32 x 1-4 | Innate automatic skills (empty in every base record) |
| `learned_skills.1.level` ... `.8.level` | 180 + 8n | i32 | Level at which skill n is learned |
| `learned_skills.1.skill` ... `.8.skill` | 184 + 8n | i32 | Skill learned at that level |
| `learned_auto_skills.1.level` ... `.4.skill` | 244-275 | i32 | The same for automatic skills |
| `unique_skill` | 276 | i32 | Unique skill |
| `affinities.<element>` | 280 + 4k | i32 | Affinity value; 100 is normal, base data also uses 0, 50, 125 and 1000. Elements in order: `physical`, `fire`, `ice`, `electric`, `force`, `light`, `dark`, `almighty`, `poison`, `vertigo`, `confusion`, `charm`, `sleep`, `mute`, `stray`, `burn`, `freeze`, `shock`, `laceration`, `stone`, `mirage`, `mud`, `darkness` |
| `skill_potential.<kind>` | 392 + 4k | i32 | Skill potential (-10..10): `physical`, `fire`, `ice`, `electric`, `force`, `light`, `dark`, `almighty`, `ailment`, `support`, `recovery` |
| `location_label.old_route_1`, `_2`, `.new_route_1`, `_2` | 448-460 | i32 | Where-found labels for the two routes |

Unnamed: 9-14 (six attack-style flags), 17-19 (guest, join level, padding), 25-43
(normal attack details), 106-107, 110-131 (voice and flag bytes, event limit,
slot counts), 372-391 (affinity slots 23-27, reserved, 100 everywhere), 436
(twelfth potential slot, always equal to `recovery`), 440-447 (delete flags).

Table `enemy` (1, 368 bytes, the same demon as an enemy):

| Field | Offset | Type | Meaning |
| --- | ---: | --- | --- |
| `id`, `level`, `hp`, `mp` | 0, 4, 8, 12 | i32 | As in `base` |
| `stats.strength` ... `stats.luck` | 16-32 | i32 | Five stats |
| `exp`, `macca` | 72, 76 | i32 | Rewards |
| `item_drops.1.item_id`, `.chance` ... `.3` | 104 + 12n, 108 + 12n | i32 | Dropped item and chance in percent |
| `skills`, `auto_skills`, `unique_skill` | 140, 172, 188 | i32 | As in `base` (8, 4 and 1 slots) |
| `affinities.<element>` | 192 + 4k | i32 | As in `base` |
| `skill_potential.<kind>` | 304 + 4k | i32 | As in `base` |

Unnamed: 36-55 (flags and normal attack), 56-71 and 80-103 (attack values, AI,
model and analysis IDs, rates), the third word of each item drop, 284-303
(reserved affinities), 348-367 (twelfth potential slot, symbol scale, quiz
choices). Tables 2-4 have no names.

```json
{ "smtvv.tbcr": [
    { "asset": "nkm_base", "table": "base", "entry": 1000,
      "set": { "level": 40, "skills": [303, 229, 80], "learned_skills.1.level": 42,
               "learned_skills.1.skill": 143, "affinities.fire": 50 } } ] }
```

### `skill_data` (SkillData)

Tables `skills` (0, skill IDs 1-400, record = ID - 1) and `skills_801` (6, IDs
801-950, record = ID - 801) share one 196-byte layout. Table 1 (IDs 401-800)
uses another layout and has no names yet.

| Field | Offset | Type | Meaning |
| --- | ---: | --- | --- |
| `action` | 0 | text, 32 bytes | Skill action name, for example `sk_715` |
| `id` | 32 | i32 | Skill ID |
| `mp_cost` | 40 | u8 | MP cost (the game reads one byte) |
| `skill_type` | 42 | u8 | Skill type (3 = recovery in base data) |
| `icon`, `target` | 60, 66 | u8 | Icon and target kind (game values) |
| `min_hits`, `max_hits` | 68, 69 | u8 | Hit count range |
| `critical_rate` | 70 | u8 | Critical rate |
| `power` | 72 | i32 | Base power |
| `accuracy` | 84 | u8 | Accuracy |
| `ailments.<ailment>` | 85-100 | u8 | 1 if the skill inflicts it: `death`, `poison`, `stun`, `confusion`, `charm`, `sleep`, `mute`, `stray`, `stone`, `mirage`, `burn`, `freeze`, `shock`, `laceration`, `mud`, `darkness` |
| `ailment_chance` | 104 | u8 | Chance of the ailments above |
| `recovery_value` | 136 | i32 | Recovery amount |
| `recovery_rate` | 140 | u8 | Recovery rate |
| `hp_drain_rate`, `mp_drain_rate` | 141, 142 | u8 | Share of damage drained |

Unnamed: 36-39, 41, 43-59 (limits, elements, sort orders, unique type), 61-65,
67, 71, 76-83, 101-103, 105-135 (buff values and turns), 143-195.

```json
{ "smtvv.tbcr": [
    { "asset": "skill_data", "table": "skills", "entry": 0, "set": { "power": 150, "mp_cost": 4 } } ] }
```

### `devil_ui_graphics` (DevilUIGraphicsTable)

Table `devils` (0, 44 bytes, one record per demon ID):

| Field | Offset | Type | Meaning |
| --- | ---: | --- | --- |
| `face_id` | 0 | i32 | Face graphic number |
| `portrait` | 4 | text, 32 bytes | Portrait asset name, for example `dev1000` |
| `sort_id` | 36 | i32 | List order (equals the record number in base data) |
| `name_sort_id` | 40 | i32 | Name order; a localized sort table row with the same `sort_id` replaces it |

```json
{ "smtvv.tbcr": [
    { "asset": "devil_ui_graphics", "table": "devils", "entry": 1000,
      "set": { "face_id": 499, "portrait": "dev1000" } } ] }
```

### `god_parameter_data` (GodParameterDataTable)

Table `god_parameters` (0, 20 bytes, one record per Miracle; `id` equals the
record number in every base record). The game turns each record into its
reflected struct `FGodParameterData`, copying every byte of the record into one
field; the names are those fields'.

| Field | Offset | Type | Meaning |
| --- | ---: | --- | --- |
| `id` | 0 | u16 | The Miracle's id: its record position (`m_Id`) |
| `sort_id` | 2 | u16 | Menu order within its category; 0 hides the Miracle (`m_SortId`) |
| `premise_god_skill` | 4 | u16 | The Miracle that must be learned first, 0 for none (`m_PremiseGodSkill`) |
| `type` | 6 | enum `E_GODPARAMETER_TYPE` (u8) | Menu category: `E_GODPARAMETER_TYPE_HADOU`, `_HUKUIN`, `_KAKUSEI` (Awakening), `_BANSYOU`; `_NONE` only on the dummy record 0 (`m_Type`) |
| `required_level` | 7 | u8 | `m_RequiredLevel`; base values 0, 1 and 10-70. What the game checks against it is not traced yet |
| `premise_event_flag` | 8 | i32 | Event flag that must be set for the Miracle to show, 0 for none; 801 is a Godborn run (`m_PrimiseEventFlag`) |
| `required_point` | 12 | u16 | Glory cost (`m_RequiredPoint`) |
| `enable_skill_off` | 14 | bool | `true` if the player can switch it off (`m_EnableSkillOFF`) |
| `skill_id` | 15 | u8 | `m_SkillId`; 0 in every base record |
| `user_data` | 16 | i32 | Effect value, read only by the game's own Miracles (`m_UserData`) |

The record is covered whole. `type` takes the value's name, with or without
`E_GODPARAMETER_TYPE::`, or its number; `enable_skill_off` takes `true` or
`false`. See [New Miracles](#new-miracles).

### `unite` (UniteTable)

Table `special_fusion` (4, 12 bytes): `sort_id` (u16, 0), `ingredients` (1-4
u16, 2; demon IDs), `result_id` (u16, 10; demon ID). This covers the whole
record; see the example at the top. Other UniteTable tables have no names.

### Tables without names

The base game has 115 TBCR assets under `/Game/Blueprints/Gamedata/BinTable/`.
Apart from the tables above, all are raw-only. The larger ones (table: records x
bytes):

| Asset | Tables |
| --- | --- |
| `Battle/Skill/SkillData` | 1: 400 x 108, 2: 6 x 152, 3: 37 x 8, 4: 6 x 8, 5: 46 x 12, 7: 30 x 32 |
| `Battle/Skill/SkillInfoData` | 0: 189 x 28, 1: 35 x 28 |
| `Battle/Talk/Table/TalkBaseData` | 15 tables, 1 to 287 records of 1-44 bytes |
| `Battle/Talk/Table/TalkCamera` | 0: 331 x 48 |
| `Battle/Talk/ToneTable/Tone*` (17 assets) | 0: 64 x 288 |
| `Battle/Talk/MythTable/myth_001` ... `myth_050` | 0: 9-33 x 24 |
| `Battle/Boss/BossFlag` | 0: 134 x 36 |
| `Battle/Event/BattleEventTable` | 0: 36 x 80 |
| `Common/PlayerGrow` | 14 tables; 0: 100 x 28, 1: 100 x 28, 2: 151 x 28, 5: 3 x 160 |
| `Devil/NKMBaseTable` | 2: 50 x 1, 3: 159 x 40, 4: 1 x 12 |
| `Event/EventFlagTable` | 8 tables of 36-byte records (64-3071 each) |
| `Event/PurposeData` | 0: 125 x 60 |
| `Facility/Table/ShopTable` | 0: 116 x 16, 1: 40 x 72 |
| `Garden/GardenMessageTable` | 0: 1201 x 56, 1: 112 x 296, 2: 45 x 32 |
| `Garden/GardenPlayerTalkTable`, `GardenItemTable`, `GardenSystemTable` | small tables (4-44 bytes) |
| `Item/ItemTable` | 0: 220 x 100, 1: 90 x 68, 2: 305 x 24, 3: 200 x 16, 4: 100 x 16 |
| `Map/EncountData` | 0: 2082 x 100, 1: 3001 x 28 |
| `Map/EventEncountData` | 0: 253 x 96 |
| `Map/MapEventData` | 0: 701 x 148 |
| `Map/NaviDevilData` | 0: 2087 x 84, 1: 26 x 12 |
| `Map/TakaraData` | 0: 1024 x 28 |
| `Map/RyuketsuData`, `MinimapArea`, `MapIconHelpTable`, `MapSelectTable`, `D_BaseTable`, `RelicData`, `UniqueSymbolData` | 1-3 tables of 24-112 bytes |
| `Mission/MissionTable` | 0: 224 x 372 |
| `Result/GrowEventTable` | 0: 66 x 100, 1: 10 x 2 |
| `StaffRoll/StaffRollTable` | 0: 1708 x 324 |
| `Unite/UniteTable` | 0-3 and 5-11 (4- to 16-byte records) |

The rest (`BattleCalcTable`, `ButtonHelp`, `PartnerTable`, `SortWindowTable`,
`TutorialWindowTable`, `CameraSettingsTable`, `AogamiDebrisData`, `CoasterData`,
`MimanData`, `MinimapAreaOverride`, `PieceData`, `ShinseiData`, `option`,
`BenefitTable`) are small. Adding names for a table means reading its
`MakeUp...Table` function and checking every record, as above.

Data tables, script messages and Blueprint properties need no such list. The
engine describes them itself: every DataTable row struct, message entry and
object property is a reflected Unreal property with a name, a type and an
offset that the framework reads from the running game. JSON for those formats
uses the engine's own names, so a new table or Blueprint works without a
framework change. TBCR records are raw bytes that only the game's C++ code
knows how to read, so their names have to be written down here.

## New Miracles

Miracles are the records of `god_parameter_data` table `god_parameters`; the game
has 146 (ids 0-145). A Miracle's id is its record position, so a new Miracle is
an appended record whose `id` field is the position it gets: the next after the
loaded table and the records of mods before it:

```json
{ "smtvv.tbcr": [
    { "asset": "god_parameter_data", "table": "god_parameters", "id": "miracle-146",
      "set": { "id": 146, "sort_id": 137, "premise_god_skill": 0, "type": "E_GODPARAMETER_TYPE_KAKUSEI",
               "required_level": 1, "premise_event_flag": 0, "required_point": 100,
               "enable_skill_off": false, "skill_id": 0, "user_data": 0 } } ] }
```

The menu groups Miracles by `type` and sorts each category by `sort_id`; the
player's sort menu can reverse it.

The Miracle count is a capacity constant: when the game loads the table,
Infinifusion sets the count compiled into the game's code to the table's record
count, so the menu, learning, the Miracle counters and the save cover the new ids.
The game keeps at most 255 Miracles (ids 0-254): some of its loops count with one
byte, and its learned storage has 256 entries on both platforms. A larger table
is logged and the count stays as it was.

The game finds a Miracle's name and help by message position, not by label. Add
one entry per new Miracle to
`/Game/Blueprints/Gamedata/BinTable/GodParameter/Message/GodParameterName` and
`.../GodParameterHelpMessage` with `smtvv.script_message`. New labels are added
in label order, so name them to sort by id, for example `GP_NAME_146` and
`GP_HM_146` (the game's own are `GP_NAME_000` to `GP_NAME_145`).

Appended records follow mod order. If two mods add Miracles, the second mod's
ids start after the first mod's. A new Miracle does nothing by itself; pair it
with code that asks whether it is learned, such as a `smtvv.unit_cap` callback.
A whole one, with its name, help and effect, is in the guide
[A new Miracle](http://mugenrei.com/infinifusion/#/cases/new-miracle).

## Limits

- Other than the Special Fusion rebuild above, assets and caches already loaded
  are not rebuilt on reload. Restart to see changes to data the game reads
  only at startup.
- Withdrawal removes the definition from future loads; it does not shrink an
  array the game already built.
- Appending a record does not mean every game system accepts more records or
  new IDs. One exception is handled: the record count of `GodParameterDataTable`
  becomes the game's Miracle count ([New Miracles](#new-miracles)). `$id`
  assigns numbers only inside the [ID spaces](REFERENCE.md#new-entries-id).
- If the loaded bytes were changed by something else since the last
  publication, recomposition is rejected rather than appending again.
