# ShopTable

What Gustave sells and from when, and what he gives for Miman. It is a [binary table](../../concepts/tbcr-records.md), so the service is `smtvv.tbcr`.

`"asset": "shop"` (the full path is `/Game/Blueprints/Gamedata/BinTable/Facility/Table/ShopTable`)

| `table` | What a record is |
| --- | --- |
| `items` | One thing for sale. The game has 116, `entry` 0 to 115 |
| `miman_rewards` | A reward for Miman: `entry` 1 to 39 |

Soma for sale from the start, for 777 Macca, and a Balm of Life once your own flag is set:

```json
{ "smtvv.event_flag": [ { "name": "my_mod_open" } ],
  "smtvv.tbcr": [
    { "asset": "shop", "table": "items", "id": "my-soma", "from": 0,
      "set": { "item_id": 6, "shop_list_id": 118 } },
    { "asset": "shop", "table": "items", "id": "my-balm", "from": 0,
      "set": { "item_id": 8, "shop_list_id": 119, "start_event_flags": [ { "$id": "my_mod_open" } ] } },
    { "asset": "item", "table": "usable", "entry": 5, "set": { "buying_price": 777, "shop_list_id": 118 } } ] }
```

`id` is your own name for the new record and `from` the one it starts as a copy of. The price is not here: it is the item's
[`buying_price`](ItemTable.md#table-usable). Your flag is set by [a scene](../../EVENT-SERVICES.md) or a script.

The game reads this table once, when it starts, so a change counts from the next start.

## Table `items`

| Field | Type | What it does | In the game |
| --- | --- | --- | --- |
| `item_id` | u16 | The item's number | 7 to 608 |
| `shop_list_id` | i8 | Its place in the list. The item has the same number in [its own record](ItemTable.md) | 0 to 117 |
| `start_event_flags` | i32 x 2 | An event flag that opens it; it is sold from the start when both are 0 | 0 to 8189 |
| `end_event_flag` | i32 | The event flag from which it is sold no more | 0 in all |

## Table `miman_rewards`

| Field | Type | What it does | In the game |
| --- | --- | --- | --- |
| `miman_count` | i32 | How many Miman | 5 to 200 |
| `text_id` | i32 | The text for it | 0 to 17 |
| `items.1.item_id` to `.16.item_id` | u16 | The item's number | 0 to 829 |
| `items.1.count` to `.16.count` | u16 | How many | 0 to 8 |
