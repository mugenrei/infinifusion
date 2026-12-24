# The page of a demon, from the menu

`/Script/Project.UIStatusCtrlDataObjCampParty`, a kind of `UIStatusCtrlDataObjBase`.

It has what these have too: [`UIStatusCtrlDataObjBase`](UIStatusCtrlDataObjBase.md).

What the page shows when it is opened from the party. It builds on [`UIStatusCtrlDataObjBase`](UIStatusCtrlDataObjBase.md).

| Function | What it does |
| --- | --- |
| [`SetCurrentAnalyze`](#setcurrentanalyze) | Turns to an enemy the player has analysed. |
| [`SetCurrentFromNkmIndex`](#setcurrentfromnkmindex) | Turns to a demon. |
| [`SetCurrentUtsusemi`](#setcurrentutsusemi) | Turns to an essence. |

### SetCurrentAnalyze

Turns to an enemy the player has analysed.

```lua
SetCurrentAnalyze(InAnalyzeCursorOffset: integer, InIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InAnalyzeCursorOffset` | integer | the first line shown |
| `InIndex` | integer | the line below it |

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetCurrentFromNkmIndex

Turns to a demon.

```lua
SetCurrentFromNkmIndex(NkmIndex: integer, isInParty: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's number in the party |
| `isInParty` | boolean | true for one that fights now |

**Called by** 8 functions of the game's Blueprints, in `BP_CampCharaPanelCtrl`, `BP_HealCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### SetCurrentUtsusemi

Turns to an essence.

```lua
SetCurrentUtsusemi(InUtsusemiCursorOffset: integer, InIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InUtsusemiCursorOffset` | integer | the first line shown |
| `InIndex` | integer | the line below it |

**Called by** 1 function of the game's Blueprints, in `BP_CampCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*
