# Is this a demo?

`smtvv.trial_checker`, the game's `BPL_TrialChecker`.

| Function | What it does |
| --- | --- |
| [`IsTrialVersion`](#istrialversion) | Tells whether the game is a demo. |

### IsTrialVersion

Tells whether the game is a demo.

```lua
smtvv.trial_checker.IsTrialVersion() -> boolean
```

**Gives** boolean

In the game: `IsTrialVersion()` gave `false` on the map and in a battle

**Called by** 5 functions of the game's Blueprints, among them `MM_M030_TrialStop`, `BP_TitleCtrl`, `WB_TitleMainMenu_2`, `LV_m030_EventHit`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*
