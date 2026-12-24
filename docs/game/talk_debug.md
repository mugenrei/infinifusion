# The makers' switches for talks

`smtvv.talk_debug`, the game's `BPL_TalkDebug`.

The makers' menu set these to test talks with demons. In the retail game nothing sets them.

| Function | What it does |
| --- | --- |
| [`eTalkDebugFlag_FromString`](#etalkdebugflag_fromstring) | Always `"None"` in the retail game. |
| [`TalkDebugFlagGet`](#talkdebugflagget) | Always gives false in the retail game. |
| [`TalkDebugFlagSet`](#talkdebugflagset) | Always gives false in the retail game. |
| [`TalkDebugFlagToggle`](#talkdebugflagtoggle) | Always gives false in the retail game. |
| [`TalkDebugMoonTemperStatusGet`](#talkdebugmoontemperstatusget) | Always `"INVALID"` in the retail game. |
| [`TalkDebugMoonTemperStatusSet`](#talkdebugmoontemperstatusset) | Always gives 0 in the retail game. |
| [`TalkDebugSafetyUniqueSkillDevilIdGet`](#talkdebugsafetyuniqueskilldevilidget) | Always 0 in the retail game. |
| [`TalkDebugSafetyUniqueSkillDevilIdSet`](#talkdebugsafetyuniqueskilldevilidset) | A help for the makers; it does nothing in the retail game. |
| [`TalkDebugWantHPMPRankGet`](#talkdebugwanthpmprankget) | Always 0 in the retail game. |
| [`TalkDebugWantHPMPRankSet`](#talkdebugwanthpmprankset) | A help for the makers; it does nothing in the retail game. |
| [`TalkDebugWantReacGet`](#talkdebugwantreacget) | Always `"WANT_REAC_INVALID"` in the retail game. |
| [`TalkDebugWantReacSet`](#talkdebugwantreacset) | A help for the makers; it does nothing in the retail game. |
| [`TalkDebugWantReduceUniqueSkillDevilIdGet`](#talkdebugwantreduceuniqueskilldevilidget) | Always 0 in the retail game. |
| [`TalkDebugWantReduceUniqueSkillDevilIdSet`](#talkdebugwantreduceuniqueskilldevilidset) | A help for the makers; it does nothing in the retail game. |

### eTalkDebugFlag_FromString

Always `"None"` in the retail game.

```lua
smtvv.talk_debug.eTalkDebugFlag_FromString(enumString: string) -> eTalkDebugFlag
```

| Takes | Type | |
| --- | --- | --- |
| `enumString` | string | not used |

**Gives** [eTalkDebugFlag](enums.md#etalkdebugflag)

In the game: `eTalkDebugFlag_FromString("test")` gave `"None"` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_TalkDebug_Flag`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### TalkDebugFlagGet

Always gives false in the retail game.

```lua
smtvv.talk_debug.TalkDebugFlagGet(debugFlag: eTalkDebugFlag) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `debugFlag` | [eTalkDebugFlag](enums.md#etalkdebugflag) |  |

**Gives** boolean

In the game: `TalkDebugFlagGet("GodParamAll")` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code.*

### TalkDebugFlagSet

Always gives false in the retail game.

```lua
smtvv.talk_debug.TalkDebugFlagSet(debugFlag: eTalkDebugFlag, Value: boolean) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `debugFlag` | [eTalkDebugFlag](enums.md#etalkdebugflag) |  |
| `Value` | boolean |  |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_TalkDebug_Flag`.

*Read in its code.*

### TalkDebugFlagToggle

Always gives false in the retail game.

```lua
smtvv.talk_debug.TalkDebugFlagToggle(debugFlag: eTalkDebugFlag) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `debugFlag` | [eTalkDebugFlag](enums.md#etalkdebugflag) |  |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### TalkDebugMoonTemperStatusGet

Always `"INVALID"` in the retail game.

```lua
smtvv.talk_debug.TalkDebugMoonTemperStatusGet() -> E_TALK_MOON_TEMPER_STATUS
```

**Gives** [E_TALK_MOON_TEMPER_STATUS](enums.md#e_talk_moon_temper_status)

In the game: `TalkDebugMoonTemperStatusGet()` gave `"INVALID"` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_TalkCtrl`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### TalkDebugMoonTemperStatusSet

Always gives 0 in the retail game.

```lua
smtvv.talk_debug.TalkDebugMoonTemperStatusSet(status: E_TALK_MOON_TEMPER_STATUS) -> E_TALK_MOON_TEMPER_STATUS
```

| Takes | Type | |
| --- | --- | --- |
| `status` | [E_TALK_MOON_TEMPER_STATUS](enums.md#e_talk_moon_temper_status) |  |

**Gives** [E_TALK_MOON_TEMPER_STATUS](enums.md#e_talk_moon_temper_status)

**Called by** 1 function of the game's Blueprints, in `BP_TalkDebug_MoonTemperStatus`.

*Read in its code.*

### TalkDebugSafetyUniqueSkillDevilIdGet

Always 0 in the retail game.

```lua
smtvv.talk_debug.TalkDebugSafetyUniqueSkillDevilIdGet() -> integer
```

**Gives** integer

In the game: `TalkDebugSafetyUniqueSkillDevilIdGet()` gave `0` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_TalkCtrl`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### TalkDebugSafetyUniqueSkillDevilIdSet

A help for the makers; it does nothing in the retail game.

```lua
smtvv.talk_debug.TalkDebugSafetyUniqueSkillDevilIdSet(DevilID: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |

**Called by** 1 function of the game's Blueprints, in `BP_TalkDebug_UniqueSkillDevilSafety`.

*Read in its code.*

### TalkDebugWantHPMPRankGet

Always 0 in the retail game.

```lua
smtvv.talk_debug.TalkDebugWantHPMPRankGet() -> integer
```

**Gives** integer

In the game: `TalkDebugWantHPMPRankGet()` gave `0` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### TalkDebugWantHPMPRankSet

A help for the makers; it does nothing in the retail game.

```lua
smtvv.talk_debug.TalkDebugWantHPMPRankSet(rank: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `rank` | integer |  |

**Called by** 1 function of the game's Blueprints, in `BP_TalkDebug_WantHPMPMSGRank`.

*Read in its code.*

### TalkDebugWantReacGet

Always `"WANT_REAC_INVALID"` in the retail game.

```lua
smtvv.talk_debug.TalkDebugWantReacGet() -> E_TALK_WANT_REAC
```

**Gives** [E_TALK_WANT_REAC](enums.md#e_talk_want_reac)

In the game: `TalkDebugWantReacGet()` gave `"WANT_REAC_INVALID"` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### TalkDebugWantReacSet

A help for the makers; it does nothing in the retail game.

```lua
smtvv.talk_debug.TalkDebugWantReacSet(wantReac: E_TALK_WANT_REAC)
```

| Takes | Type | |
| --- | --- | --- |
| `wantReac` | [E_TALK_WANT_REAC](enums.md#e_talk_want_reac) |  |

**Called by** 1 function of the game's Blueprints, in `BP_TalkDebug_WantReaction`.

*Read in its code.*

### TalkDebugWantReduceUniqueSkillDevilIdGet

Always 0 in the retail game.

```lua
smtvv.talk_debug.TalkDebugWantReduceUniqueSkillDevilIdGet() -> integer
```

**Gives** integer

In the game: `TalkDebugWantReduceUniqueSkillDevilIdGet()` gave `0` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### TalkDebugWantReduceUniqueSkillDevilIdSet

A help for the makers; it does nothing in the retail game.

```lua
smtvv.talk_debug.TalkDebugWantReduceUniqueSkillDevilIdSet(DevilID: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |

**Called by** 1 function of the game's Blueprints, in `BP_TalkDebug_UniqueSkillDevilWantReduce`.

*Read in its code.*
