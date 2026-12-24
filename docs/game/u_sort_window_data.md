# The lines of the sort window

`smtvv.u_sort_window_data`, the game's `BPL_USortWindowData`.

| Function | What it does |
| --- | --- |
| [`getHelpIndexList`](#gethelpindexlist) | Lists the numbers of the help for the ways to sort a list. |
| [`getSortMessageList`](#getsortmessagelist) | Lists the ways to sort a list, in the player's language, such as "By MP Cost". |

### getHelpIndexList

Lists the numbers of the help for the ways to sort a list.

```lua
smtvv.u_sort_window_data.getHelpIndexList(Type: E_SORT_WINDOW_SORT_TYPE) -> list of integer
```

| Takes | Type | |
| --- | --- | --- |
| `Type` | [E_SORT_WINDOW_SORT_TYPE](enums.md#e_sort_window_sort_type) | which list, such as `"CAMP_SKILL"` |

**Gives** list of integer

In the game: `getHelpIndexList("CAMP_SKILL")` gave `{2, 4, 6, 7}` on the map and in a battle

**Called by** no Blueprint of the game.

*Seen in the running game.*

### getSortMessageList

Lists the ways to sort a list, in the player's language, such as "By MP Cost".

```lua
smtvv.u_sort_window_data.getSortMessageList(Type: E_SORT_WINDOW_SORT_TYPE) -> list of text
```

| Takes | Type | |
| --- | --- | --- |
| `Type` | [E_SORT_WINDOW_SORT_TYPE](enums.md#e_sort_window_sort_type) | which list, such as `"CAMP_SKILL"` |

**Gives** list of text

In the game: `getSortMessageList("CAMP_SKILL")` gave `{"By Affinity", "By MP Cost", "By Usable", "By Skill Wielder"}` on the map and in a battle

**Called by** no Blueprint of the game.

*Seen in the running game.*
