# New entries with `$id`

Some things in SMT V are numbered, and a new one needs a number nobody else uses:

- talk types (a new `DevilMsgTable` row)
- special fusion order (a recipe's `sort_id`)
- demon IDs (a reserve slot in `nkm_base`)

If my Zanni mod takes talk type 17 and your mod also takes 17, one of us loses.
Neither of us can know what the other picked. So don't pick: write
`{"$id": "<label>"}` where the number goes, and Infinifusion picks a free one.

```json
"row": { "$id": "talk" }
```

```json
{ "property": "talk_type", "value": { "$id": "talk" } }
```

The label is yours. `"talk"` in my mod and `"talk"` in yours are different
entries. Inside one mod, every place that says `"talk"` gets the same number. The
place that defines the entry (the `DevilMsgTable` row name above) creates it, and
the other places refer to it.

## Stable numbers

The first time a mod loads, its numbers are written to `infinifusion-ids.json`
next to `infinifusion.ini`. From then on the mod gets the same numbers on every
start, even after other mods come and go. Keep that file if you reinstall. The
log shows each number:

```text
$id "talk" is talk_type 17 (recorded)
```

If you need one specific number, say because your pak assets are named after a
demon ID, ask for it with `prefer`:

```json
{ "$id": "demon", "prefer": 1003 }
```

You get it if it's free, otherwise the next free one.

## Where it works

`$id` works in data table row names, message labels, and TBCR `entry.index` and
write values. It doesn't work inside `fields`.

| Numbered thing | Created by | Free in the base game |
| --- | --- | --- |
| `talk_type` | a `DevilMsgTable` row name | 4, 17, 18, 20, 21, 23-31, 96 |
| special fusion order | `sort_id` of a new `unite` `special_fusion` record | 62 and up |
| `demon_id` | `nkm_base` `base` `entry.index` | 265 unused placeholders, like 1003-1100 |

When the game loads the table, each new entry is checked once more (the row has no
message asset yet, the demon slot is still an empty placeholder...). If a check
fails, just that entry is refused, and the log says why.

You can still write plain numbers. If two mods add the same number, the log names
both and suggests `$id`.
