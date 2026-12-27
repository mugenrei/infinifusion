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

## Many entries at once

`entry` is also a list of entries, or `"all"` of the table. `where` picks among them: only
those that hold these values are changed. Every boss brings three turn icons and can be charmed:

```json
{ "smtvv.tbcr": [
    { "asset": "nkm_base", "table": "enemy", "entry": "all", "where": { "is_boss": 1 },
      "set": { "turn_icons": 3, "affinities.charm": 100 } } ] }
```

In Lua and C++ `set` can be a function. It gets each of these entries and changes it by what it
holds. Every boss has half as much HP again, and one more skill if it has room:

```lua
smtvv.tbcr { asset = "nkm_base", table = "enemy", entry = "all", where = { is_boss = 1 },
             set = function(enemy)
                 enemy.hp = enemy.hp * 1.5
                 if #enemy.skills < 8 then enemy.skills[#enemy.skills + 1] = 41 end  -- Maziodyne
             end }
```

```cpp
mod.define("smtvv.tbcr",
    sdk::object({{"asset", "nkm_base"}, {"table", "enemy"}, {"entry", "all"},
                 {"where", sdk::object({{"is_boss", 1}})}}),
    [](sdk::Context& enemy) {
        enemy.set("hp", enemy["hp"].as<int>() * 3 / 2);
        auto skills = enemy["skills"].items();
        if (skills.size() < 8) {
            skills.push_back(41); // Maziodyne
            enemy.set("skills", sdk::list(skills));
        }
    });
```

- **One entry can be the exception.** Inside a mod, a list or `"all"` goes in first and the
  entries you name singly after it, wherever they are written. Between mods the higher priority
  wins, as everywhere; a function sees what the mods below its own left.
- `where` compares with what the game loaded, not with what a mod made of it. A field of several
  values, such as `skills`, must match as a whole. The others are passed over; if no entry
  matches, the log says so.
- `expect` with many entries leaves out those that differ, and the log says how many.
- **What the function has.** `enemy.entry` is the entry's number and every
  [named field](#named-tables) is there under its name; `affinities.fire` is
  `enemy.affinities.fire`, `item_drops.1.chance` is `enemy.item_drops[1].chance`. A list ends
  where its empty places begin. For whole numbers a fraction is cut off.
- An error in it leaves that entry as it was and is in the log; the other entries go on.
- It runs when the game loads the table, for most of them before the title
  ([when](#publication-and-results)): no save is loaded then, and no battle is on.
- New entries of other mods are entries too. A rule of a mod with less priority gives them only
  what their own mod did not write.

## Records and writes

- `entry` changes an existing record, or [many](#many-entries-at-once). It keeps every byte it does
  not write. `expect` checks named fields of the record as loaded: if one differs, nothing this mod
  has for that record goes in, and the log names it.
- `id` appends a new record, your name for it, unique in the mod. With `from` it starts as a copy
  of another record: `"from": 79` in the same table, or `{"table": "skills", "entry": 51}` in another
  one with records of the same size. Without `from` an append must
  cover every byte of the record, by named fields, raw writes or both.
- `from` takes `{"where": {"demon_id": 58}}` too: the first record of the table that holds these
  values as the game loads it. If none does, the definition is refused.
- With `entry`, `from` makes the existing record a copy of the other one, and then `set` applies.
  It is one of the mod's changes to that record: what weaker mods did to it goes, and your own
  definitions that name the record come after it.
- Where a record's number is its place, as with skills, `set` its `id` and it gets that place;
  the places before it are filled with empty records.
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

When the game reads a table decides when a change shows:

- Nearly all of them once, before the title: demons, skills, items, Miracles,
  battle numbers, encounters, negotiation, quests, shops, chests, the Demon Haunt
  and the rest of what the [game's own object](game/classes/ProjectGameInstanceBase.md)
  reads. It keeps its own copy, so a file you save while the game runs shows at
  the next start. The log says so when it applies:
  `the game loaded these before, so what is new for them shows when it loads them again`.
- `unite` each time the World of Shadows opens. The same publisher runs just before,
  so a changed recipe is there the next time the player goes in.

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

Array fields take up to their number of values; slots
left out at the end are written as empty, which is 0 unless the field's page says another number, and an empty list
clears them all. Text fields take one string of
printable ASCII and are padded with zero bytes; one byte stays zero because the
game reads them up to the first zero.

Fields that hold IDs: `skills`, `auto_skills`, `learned_*.skill` and
`unique_skill` are SkillData IDs (1-400 table 0, 401-800 and passive ones of mods, 3072 and up, table 1, 801 and up
table 6). `name_id` is a CharacterName entry. NKM `id`, `description_demon_id`, the
fusion `ingredients` and `result_id` are NKMBaseTable record numbers, and so are the `enemies` of a battle
and every field that ends in `demon_id`. Fields that end in `event_flag` or `event_flags` are [flags](ids/flags.md). All of them take
[`$id`](REFERENCE.md) for an entry of your own.

| `asset` | Tables with names | |
| --- | --- | --- |
| `nkm_base` | `base`, `enemy`, `enemy_levels`, `godborn` | [Demons, enemies and their levels](assets/demons/NKMBaseTable.md) |
| `devil_ui_graphics` | `devils` | [A demon's portrait and place in lists](assets/demons/DevilUIGraphicsTable.md) |
| `skill_data` | `skills`, `skills_801`, `passives`, `extra_effects`, `potential_bonuses` | [Skills](assets/skills/SkillData.md) |
| `unite` | `special_fusion` | [Special fusions](assets/fusion/UniteTable.md) |
| `god_parameter_data` | `god_parameters` | [Miracles](assets/miracles/GodParameterDataTable.md) |
| `battle_calc` | `magatsuhi_gauge` | [What fills the Magatsuhi gauge](assets/battle/BattleCalcTable.md) |
| `talk_base` | `balance`, `macca`, `when_given`, `when_refused`, `when_missing`, `when_stopped` | [Negotiation](assets/battle/TalkBaseData.md) |
| `mission` | `missions` | [Quests](assets/quests/MissionTable.md) |
| `skill_info_data` | `messages`, `innate_messages` | [The line a skill shows](assets/skills/SkillInfoData.md) |
| `encount_data` | `packs`, `battles` | [Demons on the map and their battles](assets/battle/EncountData.md) |
| `event_encount_data` | `battles` | [Battles of the story](assets/battle/EventEncountData.md) |
| `boss_flag` | `bosses` | [Special rules of bosses](assets/battle/BossFlag.md) |
| `battle_event` | `scenes` | [Scenes in a battle](assets/battle/BattleEventTable.md) |
| `item` | `usable`, `skill_items`, `essences`, `key_items` | [Items](assets/items/ItemTable.md) |
| `shop` | `items`, `miman_rewards` | [The shop](assets/items/ShopTable.md) |
| `navi_devil_data` | `navigators`, `hidden_places` | [Demon navigators](assets/map/NaviDevilData.md) |
| `d_base` | `abscesses` | [Abscesses](assets/map/D_BaseTable.md) |
| `camera_settings` | `map_presets`, `player_presets`, `maps` | [The camera on the map](assets/map/CameraSettingsTable.md) |
| `event_flag` | `script` | [Event flags](#event_flag-eventflagtable) |

### `event_flag` (EventFlagTable)

Table `script` (5, 36 bytes): the names of the flags NPCs and scripts set, with their
numbers. The asset has eight such tables and the game reads them as one list, once at its
start. To add a flag use [`smtvv.event_flag`](EVENT-SERVICES.md#smtvvevent_flag), which picks
the number and checks all eight tables.

| Field | Offset | Type | Meaning |
| --- | ---: | --- | --- |
| `name` | 0 | text, up to 31 characters | The flag's name; the game finds it in any case |
| `id` | 32 | u32 | Its number, 1 to 8191; a save has room for no more |

### Tables without names

The base game has 115 TBCR assets under `/Game/Blueprints/Gamedata/BinTable/`.
Apart from the tables above, all are written by bytes. For those of fusion,
battle and level-ups [the rules](game/README.md#how-the-game-works-things-out) give the place of each number. The larger ones (table: records x
bytes):

| Asset | Tables |
| --- | --- |
| `Battle/Skill/SkillData` | 4: 6 x 8, 5: 46 x 12, 7: 30 x 32 |
| `Battle/Talk/Table/TalkBaseData` | 1, 2, 4, 5 and 10-14, 1 to 287 records of 1-44 bytes |
| `Battle/Talk/Table/TalkCamera` | 0: 331 x 48 |
| `Battle/Talk/ToneTable/Tone*` (17 assets) | 0: 64 x 288 |
| `Battle/Talk/MythTable/myth_001` ... `myth_050` | 0: 9-33 x 24 |
| `Common/PlayerGrow` | 14 tables; 0: 100 x 28, 1: 100 x 28, 2: 151 x 28, 5: 3 x 160 |
| `Devil/NKMBaseTable` | 2: 50 x 1 |
| `Event/EventFlagTable` | 8 tables of 36-byte records (64-3071 each) |
| `Event/PurposeData` | 0: 125 x 60 |
| `Garden/GardenMessageTable` | 0: 1201 x 56, 1: 112 x 296, 2: 45 x 32 |
| `Garden/GardenPlayerTalkTable`, `GardenItemTable`, `GardenSystemTable` | small tables (4-44 bytes) |
| `Item/ItemTable` | 4: 100 x 16, the relics ([leave them alone](assets/items/ItemTable.md#relics-have-no-names)) |
| `Map/MapEventData` | 0: 701 x 148 |
| `Map/TakaraData` | 0: 1024 x 28 |
| `Map/RyuketsuData`, `MinimapArea`, `MapIconHelpTable`, `MapSelectTable`, `RelicData`, `UniqueSymbolData` | 1-3 tables of 24-112 bytes |
| `Mission/MissionTable` | 0: 224 x 372 |
| `Result/GrowEventTable` | 0: 66 x 100, 1: 10 x 2 |
| `StaffRoll/StaffRollTable` | 0: 1708 x 324 |
| `Unite/UniteTable` | 0-3 and 5-11 (4- to 16-byte records) |

The rest (`ButtonHelp`, `PartnerTable`, `SortWindowTable`,
`TutorialWindowTable`, `AogamiDebrisData`, `CoasterData`,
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

## Limits

- What the game has read already is not rebuilt, except the
  [fusion tables](#publication-and-results).
- Withdrawal removes the definition from future loads; it does not shrink an
  array the game already built.
- Appending a record does not mean every game system accepts more records or
  new IDs. Two exceptions are handled: the record count of `GodParameterDataTable`
  becomes the game's Miracle count ([New Miracles](assets/miracles/GodParameterDataTable.md#new-miracles)), and that of `skills_801`, with 800 more, the
  highest skill number ([a skill of your own](assets/skills/SkillData.md#a-skill-of-your-own)); both also for a table from a pak. `$id`
  assigns numbers only inside the [ID spaces](REFERENCE.md#new-entries-id).
- If the loaded bytes were changed by something else since the last
  publication, recomposition is rejected rather than appending again.
