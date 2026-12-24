# DevilUIGraphicsTable

A demon's portrait and its place in lists. A new demon needs a record here, or it has no portrait. It is a
[binary table](../../concepts/tbcr-records.md), so the service is `smtvv.tbcr`.

`"asset": "devil_ui_graphics"`, `"table": "devils"` (the full path is
`/Game/Blueprints/Gamedata/BinTable/UIGraphcis/DevilUIGraphicsTable`, and yes, the folder is spelled `UIGraphcis`)

It has 1201 records, and `entry` is the [demon ID](../../ids/demons.md).

Give Pixie another portrait. `dev059_alt` is a texture in your own pak:

```json
{ "smtvv.tbcr": [
    { "asset": "devil_ui_graphics", "table": "devils", "entry": 59,
      "set": { "portrait": "dev059_alt" } } ] }
```

The record of a new demon:

```json
{ "smtvv.tbcr": [
    { "asset": "devil_ui_graphics", "table": "devils", "entry": 1042,
      "set": { "face_id": 499, "portrait": "dev1042" } } ] }
```

## Fields

| Field | What it does | In the game |
| --- | --- | --- |
| `portrait` | Name of the portrait texture, without its folder. Up to 31 plain letters and numbers | `dev059` for Pixie. `0` in an empty slot |
| `face_id` | Whose face it shows in menus: a demon's ID. A script asks with [`GetDevilUIFaceId`](../../game/devil_ui_graphics_data.md#getdeviluifaceid) | 0 to 499. Most demons use their own ID, and an empty slot has 0 |
| `sort_id` | The demon's place in lists | Its demon ID, always |
| `name_sort_id` | Its place when a list is sorted by name | 1 to 1201, each once |

- Offsets, for raw writes: `face_id` 0 (i32), `portrait` 4 (32 bytes), `sort_id` 36 and `name_sort_id` 40 (i32). A record has 44 bytes.
- The textures are in `/Game/Design/UI/CharaIcon/Textures/`. A new one goes into your pak, in the same folder.
- Variants of a demon use the main demon's portrait and face: all the Ishtar variants (455 to 461) have face 25.
- My new demons use face 499, the last number of the game. It belongs to an empty slot.
- `name_sort_id` may do nothing in your language: some languages have a sort table of their own, and the game takes the number from
  there.
- I haven't checked which screen uses which of the two sort numbers.

[Adding a new demon](../../cases/new-demon.md) has the rest of what a new demon needs.
