# Data for the status screen

`smtvv.camp`, the game's `BPL_Camp`, a Blueprint the game loads when it needs it.

Turns the party's data into what the menu shows. A Blueprint.

| Function | What it does |
| --- | --- |
| [`GetAddSkill`](#getaddskill) | Lists the skills somebody learns after a level. |
| [`GetNowLevelNextExp`](#getnowlevelnextexp) | Tells how much experience the next level needs in all. |
| [`IsCampOpen`](#iscampopen) | Tells whether the main menu is open. |
| [`MakeAddSkill_Nkm`](#makeaddskill_nkm) | Lists the skills a demon learns after a level. |
| [`MakeAddSkill_Player`](#makeaddskill_player) | Lists the skills the player learns after a level. |
| [`MakeAddSkillData`](#makeaddskilldata) | Lists the skills somebody learns later, for the status screen. |
| [`MakeBadStatusArray`](#makebadstatusarray) | Turns ailments into a list of them. |
| [`MakeEndureWeadData`](#makeendureweaddata) | Lists a demon's resistances for the status screen. Empty in the retail game. |
| [`MakeStatusSkillData`](#makestatusskilldata) | Makes the list of skills for the status screen. |

### GetAddSkill

Lists the skills somebody learns after a level.

```lua
smtvv.camp.GetAddSkill(Level: integer, DevilId: integer) -> AddSkill: list of AddGetSkill
```

| Takes | Type | |
| --- | --- | --- |
| `Level` | integer | the level |
| `DevilId` | integer | the kind of demon, by its number, or below 1 for the player |

**Gives** `AddSkill` (list of [AddGetSkill](structs.md#addgetskill))

In the game: `GetAddSkill(50, 31)` gave `{{m_Level = 0, m_Skill = 0}}` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BPL_Camp`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetNowLevelNextExp

Tells how much experience the next level needs in all.

```lua
smtvv.camp.GetNowLevelNextExp(Level: integer, nkmIndex: integer) -> Exp: integer
```

| Takes | Type | |
| --- | --- | --- |
| `Level` | integer | the level |
| `nkmIndex` | integer | the demon's place in the party's data, or below 0 for the player |

**Gives** `Exp` (integer)

In the game: `GetNowLevelNextExp(50, 17)` gave `1061460` on the map and in a battle

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### IsCampOpen

Tells whether the main menu is open.

```lua
smtvv.camp.IsCampOpen() -> IsOpen: boolean
```

**Gives** `IsOpen` (boolean)

```lua
if smtvv.camp.IsCampOpen() then end
```

In the game: `IsCampOpen()` gave `false` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `BPL_CampDebugMenu`, `BP_CampDebug_Item`.

*From the game's own Blueprints that use it. Seen in the running game.*

### MakeAddSkill_Nkm

Lists the skills a demon learns after a level.

```lua
smtvv.camp.MakeAddSkill_Nkm(devilId: integer, level: integer) -> AddSkillData: list of AddGetSkill
```

| Takes | Type | |
| --- | --- | --- |
| `devilId` | integer | the kind of demon, by its number |
| `level` | integer | the level |

**Gives** `AddSkillData` (list of [AddGetSkill](structs.md#addgetskill))

In the game: `MakeAddSkill_Nkm(31, 50)` gave `{{m_Level = 0, m_Skill = 0}}` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BPL_Camp`.

*From the game's own Blueprints that use it. Seen in the running game.*

### MakeAddSkill_Player

Lists the skills the player learns after a level.

```lua
smtvv.camp.MakeAddSkill_Player(level: integer) -> AddSkillArray: list of AddGetSkill
```

| Takes | Type | |
| --- | --- | --- |
| `level` | integer | the level |

**Gives** `AddSkillArray` (list of [AddGetSkill](structs.md#addgetskill))

In the game: `MakeAddSkill_Player(50)` gave `{}` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BPL_Camp`.

*From the game's own Blueprints that use it. Seen in the running game.*

### MakeAddSkillData

Lists the skills somebody learns later, for the status screen.

```lua
smtvv.camp.MakeAddSkillData(Level: integer, Id: integer) -> AddSkill: list of StatusAddSkillData
```

| Takes | Type | |
| --- | --- | --- |
| `Level` | integer | the level |
| `Id` | integer | the kind of demon, by its number, or below 1 for the player |

**Gives** `AddSkill` (list of [StatusAddSkillData](structs.md#statusaddskilldata))

In the game: `MakeAddSkillData(50, 1)` gave `{}` on the map and in a battle

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### MakeBadStatusArray

Turns ailments into a list of them.

```lua
smtvv.camp.MakeBadStatusArray(BadStatus: integer) -> BadStatusArray: list of E_BAD_STATUS
```

| Takes | Type | |
| --- | --- | --- |
| `BadStatus` | integer | the ailments, one bit for each |

**Gives** `BadStatusArray` (list of [E_BAD_STATUS](enums.md#e_bad_status))

In the game: `MakeBadStatusArray(1)` gave `{"E_BAD_STATUS_NONE"}` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BattleSkillActionBase`.

*From the game's own Blueprints that use it. Seen in the running game.*

### MakeEndureWeadData

Lists a demon's resistances for the status screen. Empty in the retail game.

```lua
smtvv.camp.MakeEndureWeadData(DevilId: integer) -> Return Value M En Weak: list of EndureWeakData
```

| Takes | Type | |
| --- | --- | --- |
| `DevilId` | integer | the kind of demon, by its number |

**Gives** `Return Value M En Weak` (list of [EndureWeakData](structs.md#endureweakdata))

In the game: `MakeEndureWeadData(31)` gave `{}` on the map and in a battle

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### MakeStatusSkillData

Makes the list of skills for the status screen.

```lua
smtvv.camp.MakeStatusSkillData(Array: list of integer, SkillPropaty: list of integer) -> Array: list of integer, SkillPropaty: list of integer, SkillData: list of StatusSkillData
```

| Takes | Type | |
| --- | --- | --- |
| `Array` | list of integer | the skills' numbers |
| `SkillPropaty` | list of integer | how often each was raised |

**Gives** `Array` (list of integer), `SkillPropaty` (list of integer), `SkillData` (list of [StatusSkillData](structs.md#statusskilldata))

In the game: `MakeStatusSkillData({1, 2}, {1, 2})` gave `{1, 2}, {1, 2}, {{m_BulidSkillCount = 2, m_IsAuto = false, m_LearnType = "E_LEARN_SKILL_DEFAULT", …` on the map and in a battle

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*
