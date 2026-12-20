# JSON mod format

A JSON mod is a folder with one `mod.json` manifest and one or more patch files.
It needs no code. This page is the reference for the file format in
Infinifusion 1.2.

Mods are read at start-up and again when their files change (see the package
README). If two mods change the same value, the one with the higher `priority`
wins and the log says so.

## Folder layout

Put each mod in its own folder directly inside the JSON mods folder:

```text
~mods/Infinifusion/          (Windows default: Project/Content/Paks/~mods/Infinifusion)
  my-camera-mod/             (Switch: sd:/infinifusion/mods)
    mod.json
    camera.json
```

Only folders that directly contain a `mod.json` are loaded. Patch files must
stay inside their mod folder.

## Manifest: mod.json

Example:

```json
{
  "schema_version": 1,
  "id": "example.wide-field-camera",
  "name": "Example - Wide Field Camera",
  "enabled": true,
  "priority": 100,
  "patches": ["camera-length.json"]
}
```

| Field | Required | Meaning |
| --- | --- | --- |
| `schema_version` | yes | Must be the integer `1`. |
| `id` | yes | Unique mod ID. Case does not matter. Two enabled mods with the same ID are an error. |
| `name` | no | Display name for logs. Defaults to the ID. |
| `enabled` | no | `true` or `false`. Defaults to `true`. A disabled mod is skipped. |
| `priority` | no | Whole number (32-bit). Defaults to `0`. Higher priority wins conflicts. |
| `patches` | yes | List of patch file paths, relative to the mod folder. |

Other fields, such as `version`, are allowed and ignored.

## Patch files

Every patch file starts with `schema_version: 1` and an `asset_type`:

| `asset_type` | Changes | Main fields |
| --- | --- | --- |
| `data_table` | Rows of a game data table | `table`, `rows` |
| `script_message` | Game text (names, help, dialogue) | `asset`, `definitions` |
| `blueprint_properties` | Properties of a Blueprint, its defaults or one of its components | `object`, `edits` |
| `object` | Same as `blueprint_properties` | `object`, `edits` |
| `tbcr` | Records of the game's binary tables (demons, skills, fusion, demon graphics) | `asset`, `edits` |
| `unit_cap` | The HP and MP caps of party members | `contributions` |

Asset paths are full Unreal object paths such as
`/Game/Blueprints/Character/Base/PlayerCameraInitParamTbl.PlayerCameraInitParamTbl`.
Tools such as FModel show them. Always name the original asset, never a localized
copy under `/Game/L10N/<language>/`: the game loads the copy for its language by
itself (see [Languages](#languages)). A patch target or a reference value under
`/Game/L10N/` leaves the mod out. Field names must be the real names the game
uses, including the long generated suffixes on Blueprint struct fields, for
example `Camera_FOV_12_706467AF40ACBCF117A47CBACC9E162F`.

## Data tables

Example:

```json
{
  "schema_version": 1,
  "asset_type": "data_table",
  "table": "/Game/Blueprints/Character/Base/PlayerCameraInitParamTbl.PlayerCameraInitParamTbl",
  "row_struct": "/Game/Blueprints/Character/Base/PlayerCameraInitParam.PlayerCameraInitParam",
  "rows": [
    {
      "row": "NewRow",
      "fields": { "Camera_FOV_12_706467AF40ACBCF117A47CBACC9E162F": 100 }
    }
  ]
}
```

| Field | Required | Meaning |
| --- | --- | --- |
| `table` | yes | Full path of the data table. |
| `row_struct` | no | Full path of the row struct. If set, the patch is rejected when the table uses a different struct. |
| `rows` | yes | List of row changes. |
| `restore_policy` | no | Only `"required"` is accepted (the default). |

Each row change:

| Field | Required | Meaning |
| --- | --- | --- |
| `row` | yes | Row name, or `{"$id": "<label>"}` (see [New entries](#new-entries-id)). |
| `from` | no | An existing row to copy first. |
| `fields` | no | New values, keyed by top-level field name. |
| `op` | no | Only `"remove"`: delete the row. It succeeds if the row is already gone. Takes no `fields` or `from`. Leave `op` out to set the row. |

A row without `op` is set: the row is updated if the table has it and added if
it does not. When the game loads the table the log lists the rows that were
added (`added rows: ...`), so a misspelt row name shows up there. With `from`,
the row starts as a copy of that row as the game loaded it (not as another mod
changed it), then `fields` apply.

Remove a row like this:

```json
{ "row": "OldRow", "op": "remove" }
```

A row that was created with `$id` cannot be removed.

Field keys are top-level field names only. A key may not contain `.`, `[` or
`]`. To change part of a struct, give the whole struct value:

```json
"fields": { "CAM_Talk_2_7F63F6B94ADF92264876418CFE5FB4C8": { "X": 250, "Y": 0, "Z": 0 } }
```

## Script messages (game text)

Example:

```json
{
  "schema_version": 1,
  "asset_type": "script_message",
  "asset": "/Game/Blueprints/Gamedata/BinTable/Common/CharacterName.CharacterName",
  "definitions": [
    {
      "label": "CHR_NAME_225_NEKOSHOGUN",
      "fields": { "MessageTextPages": [ { "$type": "text", "value": "Mugen" } ] }
    }
  ]
}
```

`definitions` works like `rows` in a data table, with `label` in place of
`row`. The same `from`, `fields`, `op` and `restore_policy` rules
apply, and the log lists added labels. `MessageTextPages` is replaced as a whole
array; text may be longer than the original.

Adding a new label puts it into the message asset. That alone does not make
the game show it; something in the game still has to look the label up.
`MessageTextPages` takes one `text` value per page.

## Languages

The game picks the language on its own. Running in English, it loads
`/Game/L10N/en/<path>` wherever the game asks for `/Game/<path>`. So a mod
names the original asset, and a mod that ships `.pak` files puts the original
and its localized copies in the pak, for example
`Blueprints/Gamedata/BinTable/Devil/DevilMsg_Zanni` plus
`L10N/en/Blueprints/Gamedata/BinTable/Devil/DevilMsg_Zanni`. At start-up
Infinifusion makes the game look in the `L10N/<language>` folders for every
asset a JSON mod names. A package the game had already loaded before that keeps
the copy it loaded.

Text a mod writes itself can differ by language. A `text` value takes one string
for every language, or a map from the game's language code to a string:

```json
{ "label": "NotUsed_CHR_NAME_1000",
  "fields": { "MessageTextPages": [
    { "$type": "text", "value": { "ja": "モリガン", "default": "Morrigan" } } ] } }
```

When the asset loads, Infinifusion asks the game for its current language
(`en`, `ja`, `ko`, `zh-Hans`, ...) and writes that language's string. A longer
code falls back to a shorter one: `zh-Hans-CN`, then `zh-Hans`, then `zh`.
Without a match it writes `default`; without `default` it leaves the game's
text as it is and logs it once. Languages work in `data_table` and
`script_message` fields, not in `blueprint_properties` edits.

## Blueprint properties

This changes one property of a Blueprint's component template. `object` is the
Blueprint class and `selector` names the component:

```json
{
  "schema_version": 1,
  "asset_type": "blueprint_properties",
  "object": "/Game/Blueprints/Character/Devil/Dev225/Dev225.Dev225_C",
  "selector": "component:CharaParam",
  "class": "/Script/Project.CharaParamComponent",
  "restore_policy": "required",
  "edits": [
    { "property": "m_NkmScale", "value": 1.75 },
    { "property": "m_AttackHitStampType",
      "value": "E_SKILL_HIT_STAMP_TYPE::E_SKILL_HIT_STAMP_TYPE_SLASH" }
  ]
}
```

| Field | Required | Meaning |
| --- | --- | --- |
| `object` | yes | Full path of the object, or of a Blueprint class when `selector` is `defaults` or `component:<name>`. |
| `selector` | no | `object` (default) selects the object itself. `defaults` selects the class default object. `component:<name>` selects that component's template in a Blueprint class. |
| `class` | no | Full class path. The edit is rejected if the selected object has a different class. Recommended. |
| `restore_policy` | no | `required` (default): when the mod is removed, put the old value back. `none`: leave the current value in place. |
| `drift_policy` | no | What to do if the game itself changes the value later. `preserve_external_change` (default): leave the game's change alone and report it. `persistent_overlay`: keep checking and writing the mod's value back. This costs more runtime. |
| `edits` | yes | List of `{ "property": ..., "value": ... }`. |

`property` is a path. Use `.` to go into a struct and `[n]` to pick an existing
array element, for example `SomeStruct.Member` or `SomeArray[2]`. Editing a nested path takes
ownership of the whole top-level property.

Changing a class default or component template affects objects the game
creates afterwards. Objects that already exist keep their values.

## TBCR records (binary game tables)

Some SMTVV data is not in data tables but in binary tables: demons, skills,
fusion recipes and demon graphics. A record is found by its table and its
position (the first record is 0). Infinifusion knows the fields of the tables
below by name. This changes the power and MP cost of skill ID 1:

```json
{
  "schema_version": 1,
  "asset_type": "tbcr",
  "asset": "skill_data",
  "edits": [{
    "id": "skill-1",
    "table": "skills",
    "entry": { "index": 0 },
    "writes": [
      { "property": "power", "value": 150 },
      { "property": "mp_cost", "value": 4 }
    ]
  }]
}
```

An edit without `entry` adds a new record at the end. It must write every field
of the record. This adds a special fusion recipe:

```json
{ "id": "my-recipe", "table": "special_fusion", "writes": [
    { "property": "sort_id", "value": {"$id": "recipe"} },
    { "property": "ingredients", "value": [59, 45] },
    { "property": "result_id", "value": 1003 } ] }
```

Any table and any byte can also be written raw, by byte offset. The same skill
change as above:

```json
{ "id": "skill-1", "table": 0, "record_size": 196, "entry": { "index": 0 },
  "writes": [ { "offset": 72, "type": "i32", "value": 150 },
              { "offset": 40, "type": "u8", "value": 4 } ] }
```

| Field | Required | Meaning |
| --- | --- | --- |
| `asset` | yes | Full path of the asset, or an alias: `nkm_base`, `skill_data`, `devil_ui_graphics`, `unite`. |
| `restore_policy` | no | Only `"required"` is accepted (the default). |
| `edits` | yes | List of record edits. |

Each edit:

| Field | Required | Meaning |
| --- | --- | --- |
| `id` | yes | A name for this edit, unique within the mod. |
| `table` | yes | Table alias (see below) or table number starting at 0. |
| `record_size` | for raw writes | Record size in bytes. |
| `entry` | no | `{ "index": n }`: change the record at that position in the original table. `n` may be `{"$id": "<label>"}`. Without `entry` the edit adds a record. |
| `writes` | yes | Non-empty list of writes. |

Edits take no `op`. A write is either named or raw:

- Named: `{ "property": "<field>", "value": ... }`. Array fields such as
  `skills` take a list; slots left out at the end are 0. Text fields such as
  `portrait` take a string of plain ASCII. Field names may contain dots, for
  example `stats.strength`.
- Raw: `{ "offset": <byte offset>, "type": "<type>", "value": ... }`, with
  `type` one of `u8`, `i8`, `u16`, `i16`, `u32`, `i32`, `f32` or `bytes`.
  Needs `record_size`.

Two writes in one edit may not overlap. The values must fit the field.

Known tables and fields:

| `asset` | `table` | Fields |
| --- | --- | --- |
| `nkm_base` | `base` (one record per demon ID, 464 bytes) | `id`, `name_id`, `race`, `alignment_light_dark`, `alignment_law_chaos`, `level`, `is_recruitable`, `description_demon_id`, `hp`, `mp`, `hp_growth`, `mp_growth`, `stats.strength` / `vitality` / `magic` / `agility` / `luck` and `stats.<name>_growth`, `gift_event`, `gift_type`, `talk_type`, `replacement_talk_type`, `skills` (8), `auto_skills` (4), `learned_skills.1.level` / `.skill` to `.8`, `learned_auto_skills.1.level` / `.skill` to `.4`, `unique_skill`, `affinities.<name>`, `skill_potential.<name>`, `location_label.old_route_1` / `old_route_2` / `new_route_1` / `new_route_2` |
| `nkm_base` | `enemy` (368 bytes) | `id`, `level`, `hp`, `mp`, `stats.*`, `exp`, `macca`, `item_drops.1.item_id` / `.chance` to `.3`, `skills`, `auto_skills`, `unique_skill`, `affinities.<name>`, `skill_potential.<name>` |
| `skill_data` | `skills` (skill IDs 1-400) and `skills_801` (IDs 801-950); 196 bytes | `action`, `id`, `mp_cost`, `skill_type`, `icon`, `target`, `min_hits`, `max_hits`, `critical_rate`, `power`, `accuracy`, `ailments.<name>`, `ailment_chance`, `recovery_value`, `recovery_rate`, `hp_drain_rate`, `mp_drain_rate` |
| `devil_ui_graphics` | `devils` (44 bytes) | `face_id`, `portrait`, `sort_id`, `name_sort_id` |
| `unite` | `special_fusion` (12 bytes) | `sort_id`, `ingredients` (4), `result_id` |

`<name>` in `affinities` and `skill_potential` is the element or ailment:
`physical`, `fire`, `ice`, `electric`, `force`, `light`, `dark`, `almighty`
and, for `affinities`, the ailments `poison`, `vertigo`, `confusion`, `charm`,
`sleep`, `mute`, `stray`, `burn`, `freeze`, `shock`, `laceration`, `stone`,
`mirage`, `mud`, `darkness`. `skill_potential` also has `ailment`, `support`
and `recovery` and no ailment names. `ailments.<name>` in skills is `death`,
`poison`, `stun`, `confusion`, `charm`, `sleep`, `mute`, `stray`, `stone`,
`mirage`, `burn`, `freeze`, `shock`, `laceration`, `mud`, `darkness`.

Skill fields hold skill IDs in `skills`, `auto_skills`, `learned_*.skill` and
`unique_skill`. `name_id` is a `CharacterName` label number. Demon IDs are the
record numbers of `nkm_base` `base`.

## Unit caps (HP and MP)

The game caps the maximum HP and MP of the protagonist and demons at 999 (enemies
use 9999). A `unit_cap` patch adds fixed contributions to that cap:

```json
{
  "schema_version": 1,
  "asset_type": "unit_cap",
  "contributions": [
    { "name": "limit-break", "stat": "hp", "amount": 9000 },
    { "name": "mana-boost", "stat": "mp", "percent": 20 }
  ]
}
```

| Field | Required | Meaning |
| --- | --- | --- |
| `name` | yes | Your name for the contribution. Two mods that use the same `stat` and `name` change the same contribution: the higher priority wins. Different names add up. |
| `stat` | yes | `hp` or `mp`. |
| `amount` | one of the two | Whole number added to the cap (negative lowers it). |
| `percent` | one of the two | Whole percent the cap grows by, after every `amount` (negative shrinks it). |

The cap of a unit is `(999 + the amounts) * (100 + the percents) / 100`, rounded
down, with the part in brackets and the result each kept between 1 and 32767, the
most a save can hold. The status screen shows only the last four digits of a value
above 9999; the party and item lists show it whole. This
is the game's own order and rounding for passive skills (a percent above 100 that
changes nothing adds 1). Passive skills still add their percentage to the unit's
HP first, so the cap is what they are measured against. The cap applies when the
game recalculates a unit (level up, equipment, skills); a unit
shown before a change keeps its values until then. Enemies are not changed.

A cap that depends on the game (a learned Miracle, a Godborn run, the unit's own
passive skills) is logic, so it is a `smtvv.unit_cap` callback in Lua or native
code, not JSON. Any other field is refused with that hint.

A contribution is accepted or refused as a whole, and the log says why. This
needs the game hook that Infinifusion installs at start-up; if it cannot be
installed on a game build, the log says so and a mod with a `unit_cap` patch is
left out rather than loaded without its caps.

## New Miracles

Miracles are the records of
`/Game/Blueprints/Gamedata/BinTable/GodParameter/Table/GodParameterDataTable.GodParameterDataTable`
(table `0`, 20-byte records; the game has 146, ids 0-145). A Miracle's id is its
record position. Append records with raw `tbcr` writes covering all 20 bytes:

| Offset | Type | Field |
| --- | --- | --- |
| 0 | `u16` | id (the record's position) |
| 2 | `u16` | menu order within its category (0 hides the Miracle) |
| 4 | `u16` | prerequisite Miracle id, 0 for none |
| 6 | `u8` | menu category: 1 HADOU, 2 HUKUIN, 3 KAKUSEI (Awakening), 4 BANSYOU |
| 7 | `u8` | not identified yet (the game copies it; Moral Transcendence has 1) |
| 8 | `u32` | event flag that must be set for it to show, 0 for none (801 = Godborn run) |
| 12 | `u16` | Glory cost |
| 14 | `u8` | not 0 if it can be toggled |
| 15 | `u8` | not identified yet (use 0) |
| 16 | `u32` | effect value, read only by the game's own Miracles |

The menu groups Miracles by category and sorts each category by order; the
player's sort menu can reverse it.

The Miracle count is a capacity constant: when the game loads the table,
Infinifusion sets the count compiled into the game's code to the table's record
count, so the menu, learning, the Miracle counters and the save cover the new ids.
The game keeps at most 255 Miracles (ids 0-254): some of its loops count with one
byte, and its learned storage has 256 entries on both platforms. A larger table is
logged and the count stays as it was.

The game finds a Miracle's name and help by message position, not by label. Add
one entry per new Miracle to
`/Game/Blueprints/Gamedata/BinTable/GodParameter/Message/GodParameterName.GodParameterName`
and `.../GodParameterHelpMessage.GodParameterHelpMessage`. New labels are added
in label order, so name them so they sort by id, for example `GP_NAME_146` and
`GP_HM_146` (the game's own are `GP_NAME_000` to `GP_NAME_145`).

Appended records follow mod order (owner, then edit `id`). If two mods add
Miracles, the second mod's ids start after the first mod's. A new Miracle does
nothing by itself; pair it with a script that asks whether it is learned, such as
a `smtvv.unit_cap` callback in Lua.

## New entries: `$id`

Some game data is numbered: talk types, special-fusion order, demon IDs. Two
mods that each pick "the next free number" collide. Instead, write
`{"$id": "<label>"}` where the number goes. The label is a name you choose; it
belongs to your mod, so two mods may both use `"talk"`. Where the entry is
defined (a `DevilMsgTable` row name, say), the label creates a new entry and the
framework picks its number; everywhere else in the same mod it stands for that
number. This gives a demon its own conversation row and points the demon's
`talk_type` at it:

```json
{ "schema_version": 1, "asset_type": "data_table",
  "table": "/Game/Blueprints/Event/Common/DevilMsgTable.DevilMsgTable",
  "rows": [ { "row": {"$id": "talk"},
              "fields": { "MsgAsset_2_BE129CF040410E30C604E1A9FAB1549C":
                          { "$type": "soft_object", "value": "/Game/Blueprints/Gamedata/BinTable/Devil/DevilMsg_Mine.DevilMsg_Mine" } } } ] }
```

```json
{ "schema_version": 1, "asset_type": "tbcr", "asset": "nkm_base",
  "edits": [ { "id": "my-demon", "table": "base", "entry": {"index": 1003},
               "writes": [ { "property": "talk_type", "value": {"$id": "talk"} },
                           { "property": "replacement_talk_type", "value": 10 } ] } ] }
```

- A label must be used at least once where its entry is defined, or the mod is
  left out ("is only referred to; nothing in this mod creates it"). Using it
  where it is defined more than once (two edits of the same record) is fine.
- Add `"prefer": <number>` next to `$id` where the entry is defined to ask for
  a specific number if it is free (for example a demon ID that your pak assets
  use): `{"$id": "demon", "prefer": 1003}`. If it is not free, the next free
  number is used.
- The number is the lowest one the base game leaves free and no other mod holds,
  within the field's real range. It is recorded in `infinifusion-ids.json` next
  to `infinifusion.ini` and kept for that mod and label, even if the mod is
  removed. Keep that file. The same mods get the same numbers on another
  installation.
- `$id` works in data table `row` names, script message `label` names and TBCR
`entry.index` and write values. It does not work in `fields`.

When the game loads the asset, the entry is checked again: the row must still
  have no message asset, the demon record must still be the unused placeholder,
  a recipe's order must not be used by the loaded table. If not, that entry is
  refused and the log says why.
- If a space has no free number left, the mod is left out with a message.

| Space | Created at | Referred to by | Free in the base game |
| --- | --- | --- | --- |
| `talk_type` | `DevilMsgTable` row name | NKM `talk_type`, `replacement_talk_type`; `GardenDevilSpeechTypeMsgTable` row | 4, 17, 18, 20, 21, 23-31, 96 |
| `special_fusion_order` | `unite` `special_fusion` `sort_id` of an appended record | - | 62-65535 |
| `demon_id` | `nkm_base` `base` `entry.index` | NKM `id`, `description_demon_id`, `enemy` index; `devil_ui_graphics` index; fusion `ingredients`, `result_id` | 265 unused placeholders, e.g. 1003-1100 |

A new talk type gives the demon its own fusion and level-up lines only. The
Demon Haunt has no lines for it, and the game then uses the demon's
`replacement_talk_type`, as every base demon with its own talk type does. Set
`replacement_talk_type` to a shared tone (for example 6, Ijin, or 10, Lady), or
the Demon Haunt shows "No message to display". A demon that simply uses a shared
tone sets `talk_type` to it and needs no row. The game reads names from the
common `CharacterName` asset; give the name per language there.

Explicit numbers still work. If two mods add the same new entry with a number,
the log names both and suggests `$id`.

## Values

Plain JSON values cover most fields:

| JSON | Used for |
| --- | --- |
| `true` / `false` | Boolean fields |
| Whole number, such as `20` or `-3` | Integer fields. The size is checked against the real field. |
| Number with `.` or `e`, such as `1.75` | Float fields |
| String | String fields. In `object` edits a plain string is read as an enum value, for example `"E_SKILL_HIT_STAMP_TYPE::E_SKILL_HIT_STAMP_TYPE_SLASH"`. |
| Object, such as `{"X": 1, "Y": 2}` | Struct fields |
| Array | Array fields |

When the field type needs to be explicit, wrap the value in a `$type` object:

| `$type` | Form |
| --- | --- |
| `name` | `{"$type": "name", "value": "SomeName"}` |
| `string` | `{"$type": "string", "value": "text"}` |
| `enum` | `{"$type": "enum", "value": "EMyEnum::Value"}` |
| `text` | `{"$type": "text", "value": "Shown text"}` (game text with no translation key), or `"value": {"ja": "...", "default": "..."}` with one string per language (see [Languages](#languages)) |
| `localized_text` | `{"$type": "localized_text", "namespace": "...", "key": "...", "source": "..."}`: text the game already has, found by its key |
| `object`, `class` | `{"$type": "object", "value": "/Game/Path.Object"}`; `null` means none |
| `soft_object`, `soft_class` | `{"$type": "soft_object", "value": "/Game/Path.Object"}`; `null` means none |
| `struct` | `{"$type": "struct", "value": {"X": 1}}` |
| `array`, `set` | `{"$type": "set", "value": [1, 2, 3]}` |
| `map` | `{"$type": "map", "value": [["key1", 10], ["key2", 20]]}` (list of key/value pairs) |

Set text fields with `text` or `localized_text`. Do not try to edit the
internal strings of a text value.

## What happens when it goes wrong

A mod is used whole or not at all. If any of its files has a JSON syntax error,
a missing required field, an invalid value, an unknown field name or a path
outside its mod folder, that mod is left out and every other mod loads. The log
names the mod, the file and the reason in one line. On a reload, a mod whose new
files fail keeps its previous version, and the log says so.

When the game loads an asset, a new entry whose `$id` check fails is refused
alone; everything else is applied. The log names the asset and the entry.
