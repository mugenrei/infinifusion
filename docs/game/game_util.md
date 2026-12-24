# Small helpers

`smtvv.game_util`, the game's `BPL_GameUtil`.

Numbers, bits, asset references and lines for the makers' log.

| Function | What it does |
| --- | --- |
| [`AI_PRINT`](#ai_print) | Writes a line about what an enemy decides, for the makers. The retail game shows it nowhere. |
| [`ApplyMaterialParameter`](#applymaterialparameter) | Sets the numbers and colours of materials from a prepared set. |
| [`ApplyMaterialParameterCollection`](#applymaterialparametercollection) | Sets the numbers and colours many materials share from a prepared set. |
| [`ASSERT`](#assert) | Wrote a line for the makers when something was not as it should be; does nothing in the retail game. |
| [`BIT_ADD`](#bit_add) | Sets a bit of a number. |
| [`BIT_ADD_INT`](#bit_add_int) | Sets all bits in a number that are set in another. |
| [`BIT_AND`](#bit_and) | Tells whether a bit of a number is set. |
| [`BIT_AND_INT`](#bit_and_int) | Tells whether two numbers share a set bit. |
| [`BIT_DEL`](#bit_del) | Clears a bit of a number. |
| [`BIT_DEL_INT`](#bit_del_int) | Clears all bits in a number that are set in another. |
| [`BIT_SHIFT_L`](#bit_shift_l) | Gives the number whose only set bit is the given one: 1 gives 2, 3 gives 8. |
| [`CheckPersistentLevel`](#checkpersistentlevel) | Tells whether an object belongs to the level that always stays loaded. |
| [`CopySoftClassRef`](#copysoftclassref) | Copies a class reference. |
| [`CopySoftObjRef`](#copysoftobjref) | Copies an asset reference. |
| [`GetChunkProgress`](#getchunkprogress) | Tells how much of a part of the game is installed, in percent. |
| [`GetNickName`](#getnickname) | Tells the player's name on the platform, such as Steam's. |
| [`IS_EDITOR_BUILD`](#is_editor_build) | Always false: this is not the makers' editor. |
| [`IS_PREVIEW_WORLD`](#is_preview_world) | Always false in the retail game. |
| [`IS_SHIPPING_BUILD`](#is_shipping_build) | Always true: this is the retail game. |
| [`IS_TEST_BUILD`](#is_test_build) | Always false: this is not a test version. |
| [`IsChunkInstallComplete`](#ischunkinstallcomplete) | Tells whether the whole game is installed. |
| [`IsChunkInstalled`](#ischunkinstalled) | Tells whether a part of the game is installed; a console can start a game before all of it is. |
| [`IsExistAssetUserData`](#isexistassetuserdata) | Tells whether an object's asset carries a kind of mark. |
| [`IsMapObjectAsset`](#ismapobjectasset) | Tells whether an object's asset carries the mark of a thing of the map, which the battle hides. |
| [`IsValidSoftClassRef`](#isvalidsoftclassref) | Tells whether a class reference names something. |
| [`IsValidSoftObjRef`](#isvalidsoftobjref) | Tells whether an asset reference names something. |
| [`LIMIT_ADD`](#limit_add) | Adds two whole numbers and keeps the sum between 1 and a highest value. |
| [`LIMIT_VALUE`](#limit_value) | Keeps a whole number between 1 and a highest value. |
| [`LIMIT_VALUE2`](#limit_value2) | Keeps a whole number between two values. |
| [`LIMIT_VALUE2_F`](#limit_value2_f) | Keeps a number between two values. |
| [`LIMIT_VALUE_F`](#limit_value_f) | Keeps a number between 1 and a highest value. |
| [`LOG_PRINT`](#log_print) | Writes a line for the makers. The retail game shows it nowhere. |
| [`RetrieveNotifyNames`](#retrievenotifynames) | Lists the names of the marks in a motion, such as where a skill hits. |
| [`RetrieveNotifyTiming`](#retrievenotifytiming) | Lists the times of the marks in a motion. |
| [`SetAnimNotifyQueueSeed`](#setanimnotifyqueueseed) | Sets the number an animation draws with whether a mark is played. |
| [`SetSoftClassRef`](#setsoftclassref) | Makes a class reference from a path. |

### AI_PRINT

Writes a line about what an enemy decides, for the makers. The retail game shows it nowhere.

```lua
smtvv.game_util.AI_PRINT(print: string)
```

| Takes | Type | |
| --- | --- | --- |
| `print` | string | the line |

**Called by** 738 functions of the game's Blueprints, among them `BattleAICommand`, `BtlAI_DemiFiendNkmBase`, `BtlAI_SatanNkmAttrBase`, `BtlAI_SatanNkmBstBase`.

**Watching** The enemies' Blueprints name with it the rule they follow, such as "HP50%以下" (HP at most half). It is the easiest way to see how an enemy thinks.

*From the game's own Blueprints that use it.*

### ApplyMaterialParameter

Sets the numbers and colours of materials from a prepared set.

```lua
smtvv.game_util.ApplyMaterialParameter(MIDs: list of MaterialInstanceDynamic, Param: MaterialParameterApplier)
```

| Takes | Type | |
| --- | --- | --- |
| `MIDs` | list of MaterialInstanceDynamic | the material instances |
| `Param` | MaterialParameterApplier | the prepared set |

**Called by** 3 functions of the game's Blueprints, in `CharaBase`, `DevilPerformanceComponent`.

*From the game's own Blueprints that use it.*

### ApplyMaterialParameterCollection

Sets the numbers and colours many materials share from a prepared set.

```lua
smtvv.game_util.ApplyMaterialParameterCollection(MPC: MaterialParameterCollection, Param: MaterialParameterApplier)
```

| Takes | Type | |
| --- | --- | --- |
| `MPC` | MaterialParameterCollection | the material parameter collection |
| `Param` | MaterialParameterApplier | the prepared set |

**Called by** 2 functions of the game's Blueprints, in `BattleEventBase`, `BattleCamera`.

*From the game's own Blueprints that use it.*

### ASSERT

Wrote a line for the makers when something was not as it should be; does nothing in the retail game.

```lua
smtvv.game_util.ASSERT(Value: boolean, print: string)
```

| Takes | Type | |
| --- | --- | --- |
| `Value` | boolean | false for not as it should be |
| `print` | string | the line |

**Called by** 30 functions of the game's Blueprints, among them `BattleSkillActionBase`, `BattleAICommand`, `BattleActionTask`, `BattleActionTaskFactory`.

*Read in its code. From the game's own Blueprints that use it.*

### BIT_ADD

Sets a bit of a number.

```lua
smtvv.game_util.BIT_ADD(State: integer, Value: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `State` | integer | the number |
| `Value` | integer | the bit's place, 0 to 31 |

**Gives** the new number

**Called by** 14 functions of the game's Blueprints, among them `BattleActionTaskFactory`, `BattleMain`, `BattleTargetSelect`, `CharaBase`.

*Read in its code. From the game's own Blueprints that use it.*

### BIT_ADD_INT

Sets all bits in a number that are set in another.

```lua
smtvv.game_util.BIT_ADD_INT(State: integer, Value: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `State` | integer | the number |
| `Value` | integer | the bits to set |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### BIT_AND

Tells whether a bit of a number is set.

```lua
smtvv.game_util.BIT_AND(State: integer, Value: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `State` | integer | the number |
| `Value` | integer | the bit's place, 0 to 31 |

**Gives** boolean

In the game: `BIT_AND(1, 1)` gave `false` on the map and in a battle

**Called by** 27 functions of the game's Blueprints, among them `BattleSkillActionBase`, `BattleAICommand`, `BattleCommand`, `BattleMain`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### BIT_AND_INT

Tells whether two numbers share a set bit.

```lua
smtvv.game_util.BIT_AND_INT(State: integer, Value: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `State` | integer | the first number |
| `Value` | integer | the second number |

**Gives** boolean

In the game: `BIT_AND_INT(1, 1)` gave `true` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `DevilTentacleBase`, `BP_BattleCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### BIT_DEL

Clears a bit of a number.

```lua
smtvv.game_util.BIT_DEL(State: integer, Value: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `State` | integer | the number |
| `Value` | integer | the bit's place, 0 to 31 |

**Gives** the new number

**Called by** 11 functions of the game's Blueprints, among them `BattleMain`, `CharaBase`, `BP_CoasterGimmick`, `BP_FindItem`.

*Read in its code. From the game's own Blueprints that use it.*

### BIT_DEL_INT

Clears all bits in a number that are set in another.

```lua
smtvv.game_util.BIT_DEL_INT(State: integer, Value: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `State` | integer | the number |
| `Value` | integer | the bits to clear |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### BIT_SHIFT_L

Gives the number whose only set bit is the given one: 1 gives 2, 3 gives 8.

```lua
smtvv.game_util.BIT_SHIFT_L(Value: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `Value` | integer | the bit's place, 0 to 31 |

**Gives** integer

In the game: `BIT_SHIFT_L(1)` gave `2` on the map and in a battle

**Called by** 3 functions of the game's Blueprints, in `BattleSkillActionBase`, `DevilTentacleBase`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### CheckPersistentLevel

Tells whether an object belongs to the level that always stays loaded.

```lua
smtvv.game_util.CheckPersistentLevel(ActorOnCheckLevel: Actor) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `ActorOnCheckLevel` | Actor | the object |

**Gives** boolean

**Called by** 89 functions of the game's Blueprints, among them `LV_m015_Develop`, `LV_m016_01_Develop`, `LV_m016_02_BG_battle00_Develop`, `LV_m016_02_BG_battle00_rensen_Develop`.

*From the game's own Blueprints that use it.*

### CopySoftClassRef

Copies a class reference.

```lua
smtvv.game_util.CopySoftClassRef(Source: class of Object, target: class of Object) -> boolean, target: class of Object
```

| Takes | Type | |
| --- | --- | --- |
| `Source` | class of Object | the reference |
| `target` | class of Object | whom it is meant for, a unit of the battle |

**Gives** whether it names something, and the copy

**Called by** 1 function of the game's Blueprints, in `BPL_DevilAssetTable`.

*Read in its code. From the game's own Blueprints that use it.*

### CopySoftObjRef

Copies an asset reference.

```lua
smtvv.game_util.CopySoftObjRef(Source: Object, target: Object) -> boolean, target: Object
```

| Takes | Type | |
| --- | --- | --- |
| `Source` | Object | the reference |
| `target` | Object | whom it is meant for, a unit of the battle |

**Gives** whether it names something, and the copy

**Called by** 2 functions of the game's Blueprints, in `BPL_DevilDMAssetTable`.

*Read in its code. From the game's own Blueprints that use it.*

### GetChunkProgress

Tells how much of a part of the game is installed, in percent.

```lua
smtvv.game_util.GetChunkProgress(ChunkId: integer) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `ChunkId` | integer | the part's number |

**Gives** number

In the game: `GetChunkProgress(1)` gave `100` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetNickName

Tells the player's name on the platform, such as Steam's.

```lua
smtvv.game_util.GetNickName() -> string
```

**Gives** string

**Called by** 1 function of the game's Blueprints, in `WB_LevelBootTop`.

*From the game's own Blueprints that use it. Seen in the running game.*

### IS_EDITOR_BUILD

Always false: this is not the makers' editor.

```lua
smtvv.game_util.IS_EDITOR_BUILD() -> boolean
```

**Gives** boolean

In the game: `IS_EDITOR_BUILD()` gave `false` on the map and in a battle

**Called by** 40 functions of the game's Blueprints, among them `BPL_DebugMenu`, `BPL_MapDebug`, `BPL_CameraDither`, `BP_Console_CameraDitherDebugView`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### IS_PREVIEW_WORLD

Always false in the retail game.

```lua
smtvv.game_util.IS_PREVIEW_WORLD() -> boolean
```

**Gives** boolean

In the game: `IS_PREVIEW_WORLD()` gave `false` on the map and in a battle

**Called by** 11 functions of the game's Blueprints, among them `AnimNotify_CharacterVoice`, `AnimNotify_DevilSkillVoice`, `AnimNotify_DevilVoice`, `AnimNotify_PlayerSkillVoice`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### IS_SHIPPING_BUILD

Always true: this is the retail game.

```lua
smtvv.game_util.IS_SHIPPING_BUILD() -> boolean
```

**Gives** boolean

In the game: `IS_SHIPPING_BUILD()` gave `true` on the map and in a battle

**Called by** 27 functions of the game's Blueprints, among them `BattleActionTask`, `BattleCamActorFactory`, `BattleCharAction`, `BattleMain`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### IS_TEST_BUILD

Always false: this is not a test version.

```lua
smtvv.game_util.IS_TEST_BUILD() -> boolean
```

**Gives** boolean

In the game: `IS_TEST_BUILD()` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### IsChunkInstallComplete

Tells whether the whole game is installed.

```lua
smtvv.game_util.IsChunkInstallComplete() -> boolean
```

**Gives** boolean

In the game: `IsChunkInstallComplete()` gave `true` on the map and in a battle

**Called by** 3 functions of the game's Blueprints, in `BP_Console_PayLoadCheck`, `EM_M061_PlayGoStop`, `MEC_MAP_MOVE_AACTION_CheckPlayGo`.

*From the game's own Blueprints that use it. Seen in the running game.*

### IsChunkInstalled

Tells whether a part of the game is installed; a console can start a game before all of it is.

```lua
smtvv.game_util.IsChunkInstalled(ChunkId: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `ChunkId` | integer | the part's number |

**Gives** boolean

In the game: `IsChunkInstalled(1)` gave `true` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_Console_PayLoadInstalled`.

*From the game's own Blueprints that use it. Seen in the running game.*

### IsExistAssetUserData

Tells whether an object's asset carries a kind of mark.

```lua
smtvv.game_util.IsExistAssetUserData(TargetObject: Object, AssetUserDataClass: class of AssetUserData) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `TargetObject` | Object | the object |
| `AssetUserDataClass` | class of AssetUserData | the kind of mark |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### IsMapObjectAsset

Tells whether an object's asset carries the mark of a thing of the map, which the battle hides.

```lua
smtvv.game_util.IsMapObjectAsset(TargetObject: Object) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `TargetObject` | Object | the object |

**Gives** boolean

**Called by** 3 functions of the game's Blueprints, in `BattleFieldChecker`, `BattleFieldCheckerBase`, `BattleField_test01`.

*From the game's own Blueprints that use it.*

### IsValidSoftClassRef

Tells whether a class reference names something.

```lua
smtvv.game_util.IsValidSoftClassRef(SoftClassReference: class of Object) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `SoftClassReference` | class of Object | the reference |

**Gives** boolean

**Called by** 4 functions of the game's Blueprints, in `BattleEffectManager`, `BPL_DevilAssetTable`, `DevilAssetTableInstance`, `BP_NaviDevilCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### IsValidSoftObjRef

Tells whether an asset reference names something.

```lua
smtvv.game_util.IsValidSoftObjRef(SoftObjReference: Object) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `SoftObjReference` | Object | the reference |

**Gives** boolean

**Called by** 15 functions of the game's Blueprints, among them `sk_DamageResultOnly`, `BattleCamera`, `DevilPerformanceComponent`, `Dev627_ChildBase`.

*Read in its code. From the game's own Blueprints that use it.*

### LIMIT_ADD

Adds two whole numbers and keeps the sum between 1 and a highest value.

```lua
smtvv.game_util.LIMIT_ADD(_src: integer, _v: integer, _max: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `_src` | integer | the first number |
| `_v` | integer | what is added |
| `_max` | integer | the highest value |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### LIMIT_VALUE

Keeps a whole number between 1 and a highest value.

```lua
smtvv.game_util.LIMIT_VALUE(Value: integer, Max: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `Value` | integer |  |
| `Max` | integer | the highest value |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### LIMIT_VALUE2

Keeps a whole number between two values.

```lua
smtvv.game_util.LIMIT_VALUE2(Value: integer, Min: integer, Max: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `Value` | integer |  |
| `Min` | integer | the lowest value |
| `Max` | integer | the highest value |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `WB_DebugBattleEditParty`.

*Read in its code. From the game's own Blueprints that use it.*

### LIMIT_VALUE2_F

Keeps a number between two values.

```lua
smtvv.game_util.LIMIT_VALUE2_F(Value: number, Min: number, Max: number) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `Value` | number |  |
| `Min` | number | the lowest value |
| `Max` | number | the highest value |

**Gives** number

**Called by** no Blueprint of the game.

*Read in its code.*

### LIMIT_VALUE_F

Keeps a number between 1 and a highest value.

```lua
smtvv.game_util.LIMIT_VALUE_F(Value: number, Max: number) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `Value` | number |  |
| `Max` | number | the highest value |

**Gives** number

**Called by** no Blueprint of the game.

*Read in its code.*

### LOG_PRINT

Writes a line for the makers. The retail game shows it nowhere.

```lua
smtvv.game_util.LOG_PRINT(print: string)
```

| Takes | Type | |
| --- | --- | --- |
| `print` | string | the line |

**Called by** 240 functions of the game's Blueprints, among them `BP_RailSightChecker`, `BattleField`, `BattleFieldChecker`, `BattleFieldCheckerBase`.

**Watching** 240 functions of the game's Blueprints tell with it what they do, mostly in Japanese; a watcher sees all of it.

*From the game's own Blueprints that use it.*

### RetrieveNotifyNames

Lists the names of the marks in a motion, such as where a skill hits.

```lua
smtvv.game_util.RetrieveNotifyNames(Anim: AnimSequenceBase) -> list of string
```

| Takes | Type | |
| --- | --- | --- |
| `Anim` | AnimSequenceBase | the motion |

**Gives** list of string

**Called by** 4 functions of the game's Blueprints, in `BattleSkillActionBase`, `CharaBase`, `DevilPerformanceComponent`.

*From the game's own Blueprints that use it.*

### RetrieveNotifyTiming

Lists the times of the marks in a motion.

```lua
smtvv.game_util.RetrieveNotifyTiming(Anim: AnimSequenceBase) -> list of number
```

| Takes | Type | |
| --- | --- | --- |
| `Anim` | AnimSequenceBase | the motion |

**Gives** the seconds

**Called by** 1 function of the game's Blueprints, in `BattleSkillActionBase`.

*From the game's own Blueprints that use it.*

### SetAnimNotifyQueueSeed

Sets the number an animation draws with whether a mark is played.

```lua
smtvv.game_util.SetAnimNotifyQueueSeed(AnimInstance: AnimInstance, Seed: name)
```

| Takes | Type | |
| --- | --- | --- |
| `AnimInstance` | AnimInstance |  |
| `Seed` | name | a name the number is made from |

**Called by** 1 function of the game's Blueprints, in `CharaBase`.

*From the game's own Blueprints that use it.*

### SetSoftClassRef

Makes a class reference from a path.

```lua
smtvv.game_util.SetSoftClassRef(Source: string, target: class of Object) -> boolean, target: class of Object
```

| Takes | Type | |
| --- | --- | --- |
| `Source` | string | the class's path |
| `target` | class of Object | whom it is meant for, a unit of the battle |

**Gives** whether it names something, and the reference

**Called by** no Blueprint of the game.

*Read in its code.*
