# New entries with `$id`

Some things in the game are numbered, and a new one needs a number that nobody else has:

- a talk type, which is a new row in `DevilMsgTable`
- a special fusion, which has a `sort_id`
- a demon ID

If my mod takes talk type 17 and yours takes 17 too, one of us loses, and neither of us can know what the other picked. So don't
pick. Write `{ "$id": "a name" }` where the number goes, and Infinifusion finds a free one.

```json
{ "unreal.data_table": [
    { "asset": "/Game/Blueprints/Event/Common/DevilMsgTable",
      "row": { "$id": "talk" },
      "set": { "MsgAsset": "/Game/Blueprints/Gamedata/BinTable/Devil/DevilMsg_Mira.DevilMsg_Mira" } } ],
  "smtvv.tbcr": [
    { "asset": "nkm_base", "table": "base", "entry": 1042,
      "set": { "talk_type": { "$id": "talk" }, "replacement_talk_type": 10 } } ] }
```

The first change **makes** the entry, so there the number is picked. The second one **uses** it. Every place in your mod that
says `"talk"` gets the same number. Another mod's `"talk"` is another entry.

## The number stays

The first time, the number is written to `infinifusion-ids.json`, next to `infinifusion.ini`. From then on your mod gets the same one,
whatever other mods come and go. The log shows it:

```text
[API] yourname.mira: $id: $id "talk" is talk_type 17 (recorded)
```

- Players should keep that file. If it is lost, a mod can get other numbers.
- Don't change your mod's `id` or these names after a release. The numbers belong to them.

## Where it works

| New | It is made in | It is used in | Free in the game |
| --- | --- | --- | --- |
| Talk type | `row` of `DevilMsgTable` | `talk_type`, `replacement_talk_type` | 4, 17, 18, 20, 21, 23-31, 96 |
| Special fusion | `sort_id` of a new `special_fusion` record | | 62 and up |
| Demon ID | `entry` of `nkm_base` `base` | `enemy`, `devil_ui_graphics`, `ingredients`, `result_id` | [265 slots](../ids/demons.md#free-demon-slots) |

It does **not** work in a label, or inside the `set` of a table or a text. A demon with a model of its own has its ID in labels and in row
names, so it [picks a slot by hand](../cases/new-demon.md#pick-a-slot). Miracles have
[no `$id`](../cases/new-miracle.md#good-to-know) either.

A [flag](../EVENT-SERVICES.md#smtvvevent_flag) needs none of this: you give it a name, and Infinifusion finds the number.

If you want one certain number, but another will do, ask for it: `{ "$id": "demon", "prefer": 1042 }`.

The exact rules: [the reference](../REFERENCE.md#new-entries-id).
