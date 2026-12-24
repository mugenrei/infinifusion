# Event flags

`smtvv.event_flag`, the game's `BPL_EventFlag`.

The game remembers what happened in 5,797 named flags, each on or off: a quest is open, a boss is dead, a scene was seen. The story, the maps and the quests ask them all the time (`CheckEventFlag` is asked in 929 functions of the game's Blueprints). They are part of the save. [Every flag](../ids/flags.md) lists the names.

| Function | What it does |
| --- | --- |
| [`CheckEventFlag`](#checkeventflag) | Tells whether a flag is set. |
| [`CheckEventFlagValue`](#checkeventflagvalue) | Tells whether a flag is set, by its number. |
| [`ClearAllEventFlag`](#clearalleventflag) | Clears every flag. The game's debug starts use it before they set their own. |
| [`NameToValue`](#nametovalue) | Gives a flag's number. |
| [`SetEventFlag`](#seteventflag) | Sets or clears a flag. |
| [`SetEventFlagValue`](#seteventflagvalue) | Sets or clears a flag, by its number. |
| [`ValueToName`](#valuetoname) | Gives a flag's name. |

### CheckEventFlag

Tells whether a flag is set.

```lua
smtvv.event_flag.CheckEventFlag(Name: name) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Name` | name | the flag's name, as in [the list](../ids/flags.md) |

**Gives** true or false; false also for a name the game does not know

```lua
if smtvv.event_flag.CheckEventFlag("eflag0196_NewRoute") then infinifusion.log("Canon of Vengeance") end
```

In the game: `CheckEventFlag("test")` gave `false` on the map and in a battle

**Called by** 929 functions of the game's Blueprints, among them `PlayerPlaceInField`, `BPL_BattleBGM`, `BattleCommand`, `BattleUIManager`.

**Watching** The game's C++ checks flags without it, so `on` does not see every check.

**See** [`SetEventFlag`](#seteventflag)

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### CheckEventFlagValue

Tells whether a flag is set, by its number.

```lua
smtvv.event_flag.CheckEventFlagValue(flag: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `flag` | integer | the flag's number; 0 and below are never set |

**Gives** boolean

In the game: `CheckEventFlagValue(801)` gave `true` on the map and in a battle

**Called by** 52 functions of the game's Blueprints, among them `BattleEventSystem`, `BP_DebugEventFlagOutput`, `BP_DebugEventFlagValueCheck`, `WB_ManualWarp_Event`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### ClearAllEventFlag

Clears every flag. The game's debug starts use it before they set their own.

```lua
smtvv.event_flag.ClearAllEventFlag()
```

> [!WARNING]
> The whole story and every quest are as in a new game, and saving makes it last.

**Called by** 87 functions of the game's Blueprints, among them `BP_DebugGameSetUp_Chaos_Start`, `BP_DebugGameSetUp_Daath1_Start`, `BP_DebugGameSetUp_Daath2_Start`, `BP_DebugGameSetUp_Daath3_Start`.

*From the game's own Blueprints that use it.*

### NameToValue

Gives a flag's number.

```lua
smtvv.event_flag.NameToValue(flagName: name) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `flagName` | name | the flag's name |

**Gives** the number, or -1 when the game does not know the name

In the game: `NameToValue("EV0001")` gave `-1` on the map and in a battle

**Called by** 5 functions of the game's Blueprints, among them `MM_M063_EM0070`, `MM_M063_EM0071`, `BP_HeightFogCtrlBox_OnEvent`, `BP_BGMArea_OnEvent`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### SetEventFlag

Sets or clears a flag.

```lua
smtvv.event_flag.SetEventFlag(Name: name, sw: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `Name` | name | the flag's name, as in [the list](../ids/flags.md) |
| `sw` | boolean | true sets it, false clears it |

> [!WARNING]
> It is saved with the game. A story flag set too early can close off part of the story, so try it on a copy of a save.

```lua
smtvv.event_flag.SetEventFlag("pflag0002_NewCamp", true)
```

**Called by** 750 functions of the game's Blueprints, among them `EB0010_01`, `PlayerDevilBase`, `BPL_Common`, `BPL_DlcCheck`.

*Read in its code. From the game's own Blueprints that use it.*

### SetEventFlagValue

Sets or clears a flag, by its number.

```lua
smtvv.event_flag.SetEventFlagValue(flag: integer, sw: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `flag` | integer | the flag's number |
| `sw` | boolean | true sets it, false clears it |

**Called by** 29 functions of the game's Blueprints, among them `BP_DebugEventFlagValueOff`, `BP_DebugEventFlagValueOn`, `BP_MapDebug_OpenNaviNPC`, `BP_MissionDebug_Func`.

*Read in its code. From the game's own Blueprints that use it.*

### ValueToName

Gives a flag's name.

```lua
smtvv.event_flag.ValueToName(flagValue: integer) -> name
```

| Takes | Type | |
| --- | --- | --- |
| `flagValue` | integer | the flag's number |

**Gives** the name, or `None` when no flag has that number

In the game: `ValueToName(1)` gave `"MAP_FLAG_E0185"` on the map and in a battle

**Called by** 3 functions of the game's Blueprints, in `BP_DebugEventFlagOutput`, `BPL_Garden`, `BP_MapDebug_GardenPlayerTalk_EditFlags`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*
