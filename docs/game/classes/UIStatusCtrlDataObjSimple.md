# The page of a demon, for one demon

`/Script/Project.UIStatusCtrlDataObjSimple`, a kind of `UIStatusCtrlDataObjBase`.

It has what these have too: [`UIStatusCtrlDataObjBase`](UIStatusCtrlDataObjBase.md).

What the page shows when it is opened for one demon only.

| Function | What it does |
| --- | --- |
| [`PrepareStatusData`](#preparestatusdata) | Reads what to show. |

### PrepareStatusData

Reads what to show.

```lua
PrepareStatusData(Type: E_UI_STATUS_SIMPLE_SOURCE, DataIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `Type` | [E_UI_STATUS_SIMPLE_SOURCE](../enums.md#e_ui_status_simple_source) | a protagonist, a demon of yours, a kind of demon, an enemy, one of the Compendium, or nothing |
| `DataIndex` | integer | its number |

**Called by** no Blueprint of the game.

*Read in its code.*
