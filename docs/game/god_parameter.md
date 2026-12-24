# Miracles

`smtvv.god_parameter`, the game's `BPL_GodParameter`.

The Miracles and the Glory they cost. The game calls them god parameters and numbers them 1 to 145 ([the list](../ids/miracles.md)); `"E_GODPARAMETER_HADOU_00"` and so on name the same ones.

| Function | What it does |
| --- | --- |
| [`AddGodParameterPoint`](#addgodparameterpoint) | Adds Glory; a negative number takes it away. |
| [`ClearGodParameterSkillLearning`](#cleargodparameterskilllearning) | Unlearns a Miracle, with its marks, and works the Nahobino's stats out again. |
| [`ClearGodParameterSkillLearningAll`](#cleargodparameterskilllearningall) | Unlearns every Miracle. |
| [`GetGodParameterData`](#getgodparameterdata) | Gives everything about a Miracle: its level, cost, what must be learned first, the flag that opens it. |
| [`GetGodParameterDataFromEnum`](#getgodparameterdatafromenum) | Gives everything about a Miracle, by its name. |
| [`GetGodParameterHelp`](#getgodparameterhelp) | Gives a Miracle's explanation in the player's language. |
| [`GetGodParameterHelpFromEnum`](#getgodparameterhelpfromenum) | Gives a Miracle's explanation in the player's language, by its name in the game's data. |
| [`GetGodParameterLearningNumFromType`](#getgodparameterlearningnumfromtype) | Counts the learned Miracles of a kind. |
| [`GetGodParameterName`](#getgodparametername) | Gives a Miracle's name in the player's language. |
| [`GetGodParameterNameFromEnum`](#getgodparameternamefromenum) | Gives a Miracle's name in the player's language, by its name in the game's data. |
| [`GetGodParameterPoint`](#getgodparameterpoint) | Tells how much Glory the party has. |
| [`GetGodParameterPointMaxNum`](#getgodparameterpointmaxnum) | Tells the most Glory the party can have: 99,999. |
| [`GetGodParameterSKillNum`](#getgodparameterskillnum) | Tells how many Miracles the game's data has, with the unused number 0: 146. |
| [`GetGodParameterSkillState`](#getgodparameterskillstate) | Tells what a Miracle waits for: hidden, another Miracle first, more Glory, ready to learn, or learned. |
| [`GetUserDataFromGodParameterData`](#getuserdatafromgodparameterdata) | Gives the number a Miracle works with, such as how much it adds. |
| [`GodParameterSkillLearning`](#godparameterskilllearning) | Learns a Miracle. |
| [`GodParameterSkillLearningAll`](#godparameterskilllearningall) | Learns every Miracle that can be learned, one after the other. The game's debug starts use it. |
| [`IsActiveGodParameterSkill`](#isactivegodparameterskill) | Tells whether a learned Miracle is switched on. Some can be switched off in the menu. |
| [`IsAddedSelectableGodParameterSkill`](#isaddedselectablegodparameterskill) | Tells whether a Miracle is on offer: nothing opens it, or what opens it has happened. |
| [`IsExistNewGodParameterSkill`](#isexistnewgodparameterskill) | Tells whether a Miracle is marked as new. The menu asks it for its "new" sign. |
| [`IsLearnableGodParameterSkill`](#islearnablegodparameterskill) | Tells whether a Miracle can be learned right now. |
| [`IsLearningGodParameterSkill`](#islearninggodparameterskill) | Tells whether the party has learned a Miracle. |
| [`IsLearningGodParameterSkillFromEnum`](#islearninggodparameterskillfromenum) | Tells whether the party has learned a Miracle, by its name. |
| [`IsSetGodParameterSkillNewIcon`](#issetgodparameterskillnewicon) | Tells whether the player has seen a Miracle, so it has no "new" sign. |
| [`ResetGodParameterSkill`](#resetgodparameterskill) | Unlearns a Miracle and works the Nahobino's stats out again. |
| [`ResetGodParameterSkillNewIcon`](#resetgodparameterskillnewicon) | Gives a Miracle its "new" sign back. |
| [`SetGodParameterPoint`](#setgodparameterpoint) | Sets the Glory, from 0 to 99,999. |
| [`SetGodParameterSkillActiveState`](#setgodparameterskillactivestate) | Switches a learned Miracle on or off. |
| [`SetGodParameterSkillNewIcon`](#setgodparameterskillnewicon) | Takes the "new" sign from a Miracle: it notes that the player saw it. |

### AddGodParameterPoint

Adds Glory; a negative number takes it away.

```lua
smtvv.god_parameter.AddGodParameterPoint(Value: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `Value` | integer |  |

```lua
smtvv.god_parameter.AddGodParameterPoint(500)
```

**Called by** 9 functions of the game's Blueprints, among them `BattleActionTask`, `BP_GodParameterDebug_Learning`, `BP_EventMiman`, `MM_M062_EM2430`.

*Read in its code. From the game's own Blueprints that use it.*

### ClearGodParameterSkillLearning

Unlearns a Miracle, with its marks, and works the Nahobino's stats out again.

```lua
smtvv.god_parameter.ClearGodParameterSkillLearning(argSkillID: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `argSkillID` | integer | the Miracle's number, up to 145 |

> [!WARNING]
> The Glory does not come back.

**Called by** 1 function of the game's Blueprints, in `BP_GodParameterDebug_Learning`.

*Read in its code. From the game's own Blueprints that use it.*

### ClearGodParameterSkillLearningAll

Unlearns every Miracle.

```lua
smtvv.god_parameter.ClearGodParameterSkillLearningAll(isRenewalNewGame: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `isRenewalNewGame` | boolean | true keeps the demons' skill slots (51 to 54) and the level cap of 150 (145), as a new game with the old one's power does |

**Called by** 76 functions of the game's Blueprints, among them `BP_DebugGameSetUp_SQ001`, `BP_DebugGameSetUp_SQ002`, `BP_DebugGameSetUp_SQ003`, `BP_DebugGameSetUp_SQ004`.

*Read in its code. From the game's own Blueprints that use it.*

### GetGodParameterData

Gives everything about a Miracle: its level, cost, what must be learned first, the flag that opens it.

```lua
smtvv.god_parameter.GetGodParameterData(ID: integer) -> GodParameterData
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the Miracle's number |

**Gives** [GodParameterData](structs.md#godparameterdata)

In the game: `GetGodParameterData(1)` gave `{m_EnableSkillOFF = false, m_Id = 1, m_PremiseGodSkill = 0, m_PrimiseEventFlag = 0, m_RequiredLevel = 1, …` on the map and in a battle

**Called by** 5 functions of the game's Blueprints, in `BP_GodParameterDebug_Learning`, `BP_KamuiWindowCtrl`, `WB_KamuiWindow`, `WB_KamuiWindowPanel`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetGodParameterDataFromEnum

Gives everything about a Miracle, by its name.

```lua
smtvv.god_parameter.GetGodParameterDataFromEnum(ID: E_GODPARAMETER_ID) -> GodParameterData
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | [E_GODPARAMETER_ID](enums.md#e_godparameter_id) | the Miracle, as `"E_GODPARAMETER_HADOU_00"` |

**Gives** [GodParameterData](structs.md#godparameterdata)

In the game: `GetGodParameterDataFromEnum("E_GODPARAMETER_DUMMY")` gave `{m_EnableSkillOFF = false, m_Id = 0, m_PremiseGodSkill = 0, m_PrimiseEventFlag = 0, m_RequiredLevel = 0, …` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `BattleCharAction`, `BattleMain`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetGodParameterHelp

Gives a Miracle's explanation in the player's language.

```lua
smtvv.god_parameter.GetGodParameterHelp(ID: integer) -> text
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the Miracle's number |

**Gives** text

In the game: `GetGodParameterHelp(1)` gave `"Allows your demons to use items during battle."` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetGodParameterHelpFromEnum

Gives a Miracle's explanation in the player's language, by its name in the game's data.

```lua
smtvv.god_parameter.GetGodParameterHelpFromEnum(ID: E_GODPARAMETER_ID) -> text
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | [E_GODPARAMETER_ID](enums.md#e_godparameter_id) | the Miracle, as `"E_GODPARAMETER_HADOU_00"` |

**Gives** text

In the game: `GetGodParameterHelpFromEnum("E_GODPARAMETER_DUMMY")` gave `"NOT USED:GP_HM_000"` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetGodParameterLearningNumFromType

Counts the learned Miracles of a kind.

```lua
smtvv.god_parameter.GetGodParameterLearningNumFromType(Type: E_GODPARAMETER_TYPE) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `Type` | [E_GODPARAMETER_TYPE](enums.md#e_godparameter_type) | the kind: Supremacy (`HADOU`), Doctrine (`HUKUIN`), Awakening (`KAKUSEI`) or Cosmos (`BANSYOU`) |

**Gives** integer

In the game: `GetGodParameterLearningNumFromType("E_GODPARAMETER_TYPE_HADOU")` gave `19` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetGodParameterName

Gives a Miracle's name in the player's language.

```lua
smtvv.god_parameter.GetGodParameterName(ID: integer) -> text
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the Miracle's number |

**Gives** text

In the game: `GetGodParameterName(1)` gave `"Knowledge of Tools"` on the map and in a battle

**Called by** 7 functions of the game's Blueprints, among them `WB_CharaStatus`, `BPL_GodParameterDebug`, `BP_GodParameterDebug_Learning`, `WB_ManualWarp_Magatsuka`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetGodParameterNameFromEnum

Gives a Miracle's name in the player's language, by its name in the game's data.

```lua
smtvv.god_parameter.GetGodParameterNameFromEnum(ID: E_GODPARAMETER_ID) -> text
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | [E_GODPARAMETER_ID](enums.md#e_godparameter_id) | the Miracle, as `"E_GODPARAMETER_HADOU_00"` |

**Gives** text

In the game: `GetGodParameterNameFromEnum("E_GODPARAMETER_DUMMY")` gave `"NOT USED:GP_NAME_000"` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetGodParameterPoint

Tells how much Glory the party has.

```lua
smtvv.god_parameter.GetGodParameterPoint() -> integer
```

**Gives** integer

In the game: `GetGodParameterPoint()` gave `99499` on the map and in a battle

**Called by** 13 functions of the game's Blueprints, among them `BPL_GodParameterDebug`, `BP_EventMiman`, `MM_M062_EM2430`, `BP_Gimic_Chest_Piece`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetGodParameterPointMaxNum

Tells the most Glory the party can have: 99,999.

```lua
smtvv.god_parameter.GetGodParameterPointMaxNum() -> integer
```

**Gives** integer

In the game: `GetGodParameterPointMaxNum()` gave `99999` on the map and in a battle

**Called by** 6 functions of the game's Blueprints, in `BPL_GodParameterDebug`, `BP_GodParameterDebug_Learning`, `WB_MiitsuWIndow`, `WB_KamuiWindowPanelNum`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetGodParameterSKillNum

Tells how many Miracles the game's data has, with the unused number 0: 146.

```lua
smtvv.god_parameter.GetGodParameterSKillNum() -> integer
```

**Gives** integer

In the game: `GetGodParameterSKillNum()` gave `146` on the map and in a battle

**Called by** 3 functions of the game's Blueprints, in `BPL_GodParameterDebug`, `WB_KamuiWindow`, `WB_KamuiWindowPanel`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetGodParameterSkillState

Tells what a Miracle waits for: hidden, another Miracle first, more Glory, ready to learn, or learned.

```lua
smtvv.god_parameter.GetGodParameterSkillState(argSkillID: integer) -> E_GODPARAMETER_STATE
```

| Takes | Type | |
| --- | --- | --- |
| `argSkillID` | integer | the Miracle's number |

**Gives** [E_GODPARAMETER_STATE](enums.md#e_godparameter_state)

In the game: `GetGodParameterSkillState(1)` gave `"E_GODPARAMETER_STATE_ALREADY_LEARNING"` on the map and in a battle

**Called by** 4 functions of the game's Blueprints, in `BP_KamuiWindowCtrl`, `WB_KamuiWindow`, `WB_KamuiWindowPanel`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetUserDataFromGodParameterData

Gives the number a Miracle works with, such as how much it adds.

```lua
smtvv.god_parameter.GetUserDataFromGodParameterData(ID: E_GODPARAMETER_ID) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | [E_GODPARAMETER_ID](enums.md#e_godparameter_id) |  |

**Gives** the number, or -1 when the Miracle is not learned

In the game: `GetUserDataFromGodParameterData("E_GODPARAMETER_DUMMY")` gave `-1` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GodParameterSkillLearning

Learns a Miracle.

```lua
smtvv.god_parameter.GodParameterSkillLearning(argSkillID: integer, forced: boolean) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `argSkillID` | integer | the Miracle's number |
| `forced` | boolean | true learns it whatever it asks for, false only when it can be learned |

**Gives** whether it was learned

```lua
smtvv.god_parameter.GodParameterSkillLearning(145, true)
```

**Called by** 5 functions of the game's Blueprints, among them `BPL_Common`, `BP_GodParameterDebug_Learning`, `BP_MapDebug_OpenEstoma`, `BP_MapDebug_OpenLightEstoma`.

*From the game's own Blueprints that use it.*

### GodParameterSkillLearningAll

Learns every Miracle that can be learned, one after the other. The game's debug starts use it.

```lua
smtvv.god_parameter.GodParameterSkillLearningAll()
```

**Called by** 4 functions of the game's Blueprints, in `BP_BattleTestSetting4`, `BP_DebugGameSetUp_FreePlay`, `BP_GodParameterDebug_Learning`, `BP_DebugMotionTestResultSpawner`.

*Read in its code. From the game's own Blueprints that use it.*

### IsActiveGodParameterSkill

Tells whether a learned Miracle is switched on. Some can be switched off in the menu.

```lua
smtvv.god_parameter.IsActiveGodParameterSkill(argSkillID: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `argSkillID` | integer | the Miracle's number |

**Gives** boolean

In the game: `IsActiveGodParameterSkill(1)` gave `true` on the map and in a battle

**Called by** 5 functions of the game's Blueprints, among them `BattleActionTaskFactory`, `BattleCharAction`, `BP_GodParameterDebug_Learning`, `BP_EncountAreaBase`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### IsAddedSelectableGodParameterSkill

Tells whether a Miracle is on offer: nothing opens it, or what opens it has happened.

```lua
smtvv.god_parameter.IsAddedSelectableGodParameterSkill(argSkillID: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `argSkillID` | integer | the Miracle's number |

**Gives** boolean

In the game: `IsAddedSelectableGodParameterSkill(1)` gave `true` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### IsExistNewGodParameterSkill

Tells whether a Miracle is marked as new. The menu asks it for its "new" sign.

```lua
smtvv.god_parameter.IsExistNewGodParameterSkill() -> boolean
```

**Gives** boolean

In the game: `IsExistNewGodParameterSkill()` gave `false` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_UniteTaskTopMenu`.

*From the game's own Blueprints that use it. Seen in the running game.*

### IsLearnableGodParameterSkill

Tells whether a Miracle can be learned right now.

```lua
smtvv.god_parameter.IsLearnableGodParameterSkill(argSkillID: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `argSkillID` | integer | the Miracle's number |

**Gives** boolean

In the game: `IsLearnableGodParameterSkill(1)` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### IsLearningGodParameterSkill

Tells whether the party has learned a Miracle.

```lua
smtvv.god_parameter.IsLearningGodParameterSkill(argSkillID: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `argSkillID` | integer | the Miracle's number |

**Gives** boolean

In the game: `IsLearningGodParameterSkill(1)` gave `true` on the map and in a battle

**Called by** 11 functions of the game's Blueprints, among them `MM_M085_EM2160`, `BPL_Estoma`, `MEC_MapRelic`, `BP_EventNaviDevil`.

**See** [`IsActiveGodParameterSkill`](#isactivegodparameterskill)

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### IsLearningGodParameterSkillFromEnum

Tells whether the party has learned a Miracle, by its name.

```lua
smtvv.god_parameter.IsLearningGodParameterSkillFromEnum(argSkillID: E_GODPARAMETER_ID) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `argSkillID` | [E_GODPARAMETER_ID](enums.md#e_godparameter_id) | the Miracle, as `"E_GODPARAMETER_HADOU_00"` |

**Gives** boolean

In the game: `IsLearningGodParameterSkillFromEnum("E_GODPARAMETER_DUMMY")` gave `false` on the map and in a battle

**Called by** 7 functions of the game's Blueprints, in `BattleCharAction`, `BattleMain`, `WB_BtlCommandMenu`.

*From the game's own Blueprints that use it. Seen in the running game.*

### IsSetGodParameterSkillNewIcon

Tells whether the player has seen a Miracle, so it has no "new" sign.

```lua
smtvv.god_parameter.IsSetGodParameterSkillNewIcon(argSkillID: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `argSkillID` | integer | the Miracle's number |

**Gives** boolean

In the game: `IsSetGodParameterSkillNewIcon(1)` gave `true` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `WB_KamuiWindowPanel`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### ResetGodParameterSkill

Unlearns a Miracle and works the Nahobino's stats out again.

```lua
smtvv.god_parameter.ResetGodParameterSkill(argSkillID: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `argSkillID` | integer | the Miracle's number |

> [!WARNING]
> The Glory does not come back.

**Called by** no Blueprint of the game.

*Read in its code.*

### ResetGodParameterSkillNewIcon

Gives a Miracle its "new" sign back.

```lua
smtvv.god_parameter.ResetGodParameterSkillNewIcon(argSkillID: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `argSkillID` | integer | the Miracle's number |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetGodParameterPoint

Sets the Glory, from 0 to 99,999.

```lua
smtvv.god_parameter.SetGodParameterPoint(Value: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `Value` | integer |  |

**Called by** 1 function of the game's Blueprints, in `BP_GodParameterDebug_Learning`.

*Read in its code. From the game's own Blueprints that use it.*

### SetGodParameterSkillActiveState

Switches a learned Miracle on or off.

```lua
smtvv.god_parameter.SetGodParameterSkillActiveState(argSkillID: integer, IsActive: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `argSkillID` | integer | the Miracle's number |
| `IsActive` | boolean |  |

> [!WARNING]
> Off works only for the Miracles the menu can switch off (`m_EnableSkillOFF` in `GetGodParameterData`).

**Called by** 1 function of the game's Blueprints, in `BP_GodParameterDebug_Learning`.

*Read in its code. From the game's own Blueprints that use it.*

### SetGodParameterSkillNewIcon

Takes the "new" sign from a Miracle: it notes that the player saw it.

```lua
smtvv.god_parameter.SetGodParameterSkillNewIcon(argSkillID: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `argSkillID` | integer | the Miracle's number |

**Called by** 9 functions of the game's Blueprints, in `WB_KamuiWindow`.

*Read in its code. From the game's own Blueprints that use it.*
