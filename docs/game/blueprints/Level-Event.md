# Blueprints: Level / Event

The levels that hold a map's scripts. They only place them.

How to call or watch them is under [the game's classes](../classes.md).

### LV_EventMissionTokyo_C

The quests' scripts on the large map of Tokyo.

`/Game/Level/Event/LV_EventMissionTokyo.LV_EventMissionTokyo_C`, a kind of `LevelScriptActor`.

```lua
EM2410_Return()
Next()
```

### LV_EventMission_M107_C

On map 107, Hall of Chaos.

`/Game/Level/Event/LV_EventMission_M107.LV_EventMission_M107_C`, a kind of `LevelScriptActor`.

```lua
EndBattle_イベント_0()
```

### LV_EventMission_M201_C

On map 201, Behind a battle in the real Tokyo.

`/Game/Level/Event/LV_EventMission_M201.LV_EventMission_M201_C`, a kind of `LevelScriptActor`.

```lua
EM2040_Entry()
EM2410_Entry()
StartEM2410Event()
StartMap_Next()
```

### LV_EventMission_M205_C

On map 205, Behind the battle with Satan.

`/Game/Level/Event/LV_EventMission_M205.LV_EventMission_M205_C`, a kind of `LevelScriptActor`.

```lua
StartMap_SimpleEvent_イベント_0()
```

### LV_EventScript_M080_C

On map 80, The dormitory.

`/Game/Level/Event/LV_EventScript_M080.LV_EventScript_M080_C`, a kind of `LevelScriptActor`.

```lua
CustomEvent()
SimpleEvent_Act()
```

### LV_EventMission_M060_C

On map 60, Da'at: Taito.

`/Game/Level/Event/M060/LV_EventMission_M060.LV_EventMission_M060_C`, a kind of `LevelScriptActor`.

```lua
CustomEvent_1()
CustomEvent()
EndBattle_イベント_0()
```

### LV_EventMission_M061_C

On map 61, Da'at: Minato.

`/Game/Level/Event/M061/LV_EventMission_M061.LV_EventMission_M061_C`, a kind of `LevelScriptActor`.

```lua
EndBattle_EM1210()
```

### LV_EventMission_M061_EM1790_C

On map 61, Da'at: Minato.

`/Game/Level/Event/M061/LV_EventMission_M061_EM1790.LV_EventMission_M061_EM1790_C`, a kind of `LevelScriptActor`.

```lua
EndBattle_EM1790()
```

### LV_EventScript_M061_C

On map 61, Da'at: Minato.

`/Game/Level/Event/M061/LV_EventScript_M061.LV_EventScript_M061_C`, a kind of `LevelScriptActor`.

```lua
OnEvtDis_ShowObjects_WhenReturnMap()
OnEvtDis_HideObjects_WhenExitMap()
OnEndMapInit()
```

### LV_MainMission_M061_C

On map 61, Da'at: Minato.

`/Game/Level/Event/M061/LV_MainMission_M061.LV_MainMission_M061_C`, a kind of `LevelScriptActor`.

```lua
EndBattle_イベント_0()
BGMCheck()
BlockCheck()
EndMagatsuka_ForSimpleEvent_イベント_0()
EndEvent()
```

### LV_MainMission_M061_P_C

On map 61, Da'at: Minato.

`/Game/Level/Event/M061/LV_MainMission_M061_P.LV_MainMission_M061_P_C`, a kind of `LevelScriptActor`.

```lua
EndBattle_イベント_0()
BGMCheck()
BlockCheck()
EndMagatsuka_ForSimpleEvent_イベント_0()
EndEvent()
```

### LV_EventMission_M062_C

On map 62, Da'at: Shinagawa.

`/Game/Level/Event/M062/LV_EventMission_M062.LV_EventMission_M062_C`, a kind of `LevelScriptActor`.

```lua
カスタムイベント_0()
CHK_EM1110()
```

### LV_EventScript_M062_C

On map 62, Da'at: Shinagawa.

`/Game/Level/Event/M062/LV_EventScript_M062.LV_EventScript_M062_C`, a kind of `LevelScriptActor`.

```lua
EndBattle_イベント_0()
```

### LV_MainMission_M062_C

On map 62, Da'at: Shinagawa.

`/Game/Level/Event/M062/LV_MainMission_M062.LV_MainMission_M062_C`, a kind of `LevelScriptActor`.

```lua
BGMBoxCheck()
EndEvent_イベント_0()
EndEvent_イベント_1()
```

### LV_EventMission_M063_Before_EM1280_C

On map 63, Da'at: Chiyoda.

`/Game/Level/Event/M063/LV_EventMission_M063_Before_EM1280.LV_EventMission_M063_Before_EM1280_C`, a kind of `LevelScriptActor`.

```lua
EndEvent_イベント_0()
```

### LV_EventMission_M064_C

On map 64, Da'at: Shinjuku.

`/Game/Level/Event/M064/LV_EventMission_M064.LV_EventMission_M064_C`, a kind of `LevelScriptActor`.

```lua
ReturnEvent_EM2420()
EndBattle_EM2460()
```
