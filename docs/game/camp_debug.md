# The makers' healing

`smtvv.camp_debug`, the game's `BPL_CampDebug`.

The makers' menu heals with these. For a mod [`party_data`](party_data.md) is the better way.

| Function | What it does |
| --- | --- |
| [`CampDebug_AddNkmHp`](#campdebug_addnkmhp) | Adds to a demon's HP. |
| [`CampDebug_AddNkmMp`](#campdebug_addnkmmp) | Adds to a demon's MP. |
| [`CampDebug_AddPlayerHp`](#campdebug_addplayerhp) | Adds to the player's HP. |
| [`CampDebug_AddPlayerMp`](#campdebug_addplayermp) | Adds to the player's MP. |
| [`CampDebug_AllCure`](#campdebug_allcure) | Heals the player and all demons. |

### CampDebug_AddNkmHp

Adds to a demon's HP.

```lua
smtvv.camp_debug.CampDebug_AddNkmHp(NkmIndex: integer, Add: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |
| `Add` | integer | how many; negative takes away |

**Called by** no Blueprint of the game.

*Read in its code.*

### CampDebug_AddNkmMp

Adds to a demon's MP.

```lua
smtvv.camp_debug.CampDebug_AddNkmMp(NkmIndex: integer, Add: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |
| `Add` | integer | how many; negative takes away |

**Called by** no Blueprint of the game.

*Read in its code.*

### CampDebug_AddPlayerHp

Adds to the player's HP.

```lua
smtvv.camp_debug.CampDebug_AddPlayerHp(Add: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `Add` | integer | how many; negative takes away |

**Called by** no Blueprint of the game.

*Read in its code.*

### CampDebug_AddPlayerMp

Adds to the player's MP.

```lua
smtvv.camp_debug.CampDebug_AddPlayerMp(Add: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `Add` | integer | how many; negative takes away |

**Called by** no Blueprint of the game.

*Read in its code.*

### CampDebug_AllCure

Heals the player and all demons.

```lua
smtvv.camp_debug.CampDebug_AllCure()
```

**Called by** 1 function of the game's Blueprints, in `BP_CampDebug_AllCure`.

*Read in its code. From the game's own Blueprints that use it.*
