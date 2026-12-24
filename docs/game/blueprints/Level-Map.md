# Blueprints: Level / Map

Pieces of the maps with something of their own to do: mostly areas that begin a scene when a flag is set (`EventHit`). `_P` is the same map in the Canon of Vengeance.

How to call or watch them is under [the game's classes](../classes.md).

### LV_DaathParticleCommon_C

The dust in the air of Da'at.

`/Game/Level/Map/Common/LV_DaathParticleCommon.LV_DaathParticleCommon_C`, a kind of `LevelScriptActor`.

```lua
MapStartBefore_イベント_0()
VisibleContRole(Visible: boolean)
Dest(DestroyedActor: Actor)
```

### LV_m016_01_EventHit_C

On map 16, Empyrean.

`/Game/Level/Map/M016/Area01/LV_m016_01_EventHit.LV_m016_01_EventHit_C`, a kind of `LevelScriptActor`.

```lua
EndEvent_イベント_1()
EndEvent_イベント_0()
```

### LV_m016_01_EventHit_P_C

On map 16, Empyrean.

`/Game/Level/Map/M016/Area01/LV_m016_01_EventHit_P.LV_m016_01_EventHit_P_C`, a kind of `LevelScriptActor`.

```lua
EndEvent_()
ConnectEndMapEvent()
```

### LV_m030_EventHit_C

On map 30, Tokyo Diet Building.

`/Game/Level/Map/M030/Common/LV_m030_EventHit.LV_m030_EventHit_C`, a kind of `LevelScriptActor`.

```lua
EventSaveCheck()
StartMap_SimpleEvent_EventSave()
RegressionPillarNG()
E0525 Check()
StartMap_SimpleEvent_イベント_0()
PixieEndEvent()
PixieCheck()
```

### LV_m030_EventHit_P_C

On map 30, Tokyo Diet Building.

`/Game/Level/Map/M030/Common/LV_m030_EventHit_P.LV_m030_EventHit_P_C`, a kind of `LevelScriptActor`.

```lua
EventSaveCheck()
StartMap_SimpleEvent_EventSave()
RegressionPillarNG()
PixieEndEvent()
PixieCheck()
```

### LV_m035_WarpPoint_C

On map 35, Temple of Eternity.

`/Game/Level/Map/M035/Common/LV_m035_WarpPoint.LV_m035_WarpPoint_C`, a kind of `LevelScriptActor`.

```lua
Move()
```

### LV_m036_1F_EventHit_C

On map 36, Demon King's Castle.

`/Game/Level/Map/M036/1F/LV_m036_1F_EventHit.LV_m036_1F_EventHit_C`, a kind of `LevelScriptActor`.

```lua
E540_Act_Event()
E0631Check()
```

### LV_m036_4F_EventHit_C

On map 36, Demon King's Castle.

`/Game/Level/Map/M036/4F/LV_m036_4F_EventHit.LV_m036_4F_EventHit_C`, a kind of `LevelScriptActor`.

```lua
E670_Activate()
E670_Check()
```

### LV_m036_WarpPoint_C

On map 36, Demon King's Castle.

`/Game/Level/Map/M036/Common/LV_m036_WarpPoint.LV_m036_WarpPoint_C`, a kind of `LevelScriptActor`.

```lua
Move()
```

### LV_m038_4F_EventHit_C

On map 38, Shakan.

`/Game/Level/Map/M038/4F/LV_m038_4F_EventHit.LV_m038_4F_EventHit_C`, a kind of `LevelScriptActor`.

```lua
EndBattle_()
EndBattleConnect()
```

### LV_m060_EventHit_C

On map 60, Da'at: Taito.

`/Game/Level/Map/M060/EventHit/LV_m060_EventHit.LV_m060_EventHit_C`, a kind of `LevelScriptActor`.

```lua
EndEvent_イベント_0()
EndBattle_イベント_0()
ConnectEvent()
```

### LV_m060_EventHit_P_C

On map 60, Da'at: Taito.

`/Game/Level/Map/M060/EventHit/LV_m060_EventHit_P.LV_m060_EventHit_P_C`, a kind of `LevelScriptActor`.

```lua
EndBattle_()
EndBattleConnect()
EndEvent_()
EndEventConnect()
```

### LV_m061_WarpPoint_C

On map 61, Da'at: Minato.

`/Game/Level/Map/M061/Common/LV_m061_WarpPoint.LV_m061_WarpPoint_C`, a kind of `LevelScriptActor`.

```lua
Gate Open Check()
```

### LV_m061_EventHit_C

On map 61, Da'at: Minato.

`/Game/Level/Map/M061/EventHit/LV_m061_EventHit.LV_m061_EventHit_C`, a kind of `LevelScriptActor`.

```lua
BGMCheck()
EndBattle_イベント_0()
Event Check Battle()
EndEvent_イベント_0()
Event Check()
```

### LV_m061_EventHit_E2600After_P_C

On map 61, Da'at: Minato.

`/Game/Level/Map/M061/EventHit/LV_m061_EventHit_E2600After_P.LV_m061_EventHit_E2600After_P_C`, a kind of `LevelScriptActor`.

```lua
EndBattleEvent()
EndBattleEventConnect()
StartMap_SimpleEvent_イベント_0()
Entry_E2609()
```

### LV_m061_EventHit_P_C

On map 61, Da'at: Minato.

`/Game/Level/Map/M061/EventHit/LV_m061_EventHit_P.LV_m061_EventHit_P_C`, a kind of `LevelScriptActor`.

```lua
EN0070Start()
EntryMapEvent()
BGMCheck()
EndBattle_イベント_0()
Event Check Battle()
EndEvent_イベント_0()
Event Check()
```

### LV_m061_NaviDevil_C

On map 61, Da'at: Minato.

`/Game/Level/Map/M061/FindItem/LV_m061_NaviDevil.LV_m061_NaviDevil_C`, a kind of `LevelScriptActor`.

```lua
CallNaviGimmickTutorial_ForInner_イベント_0()
CallNaviGimmickTutorial_ForOuter_イベント_0()
```

### LV_m062_BG_Area05_Fairy_C

On map 62, Da'at: Shinagawa.

`/Game/Level/Map/M062/BG/LV_m062_BG_Area05_Fairy.LV_m062_BG_Area05_Fairy_C`, a kind of `LevelScriptActor`.

```lua
TopCameraOnFinishTop()
TopCameraOnStartTop()
Init()
```

### LV_m062_ENV_C

On map 62, Da'at: Shinagawa.

`/Game/Level/Map/M062/Common/LV_m062_ENV.LV_m062_ENV_C`, a kind of `LevelScriptActor`.

```lua
FromTopCamera()
TopCameraOnFinishTop()
TopCameraOnStartTop()
Init()
CustomEvent()
ToTopCamera()
```

### LV_m062_EncountHit_C

On map 62, Da'at: Shinagawa.

`/Game/Level/Map/M062/EncountHit/LV_m062_EncountHit.LV_m062_EncountHit_C`, a kind of `LevelScriptActor`.

```lua
CHK_Mandrake()
EndBattle_イベント_0()
```

### LV_m062_EventHit_C

On map 62, Da'at: Shinagawa.

`/Game/Level/Map/M062/EventHit/LV_m062_EventHit.LV_m062_EventHit_C`, a kind of `LevelScriptActor`.

```lua
EndEvent_イベント_1()
EndEvent_イベント_0()
EndBattle_イベント_1()
EndBattle_イベント_0()
Connect to Event()
```

### LV_m062_EventHit_P_C

On map 62, Da'at: Shinagawa.

`/Game/Level/Map/M062/EventHit/LV_m062_EventHit_P.LV_m062_EventHit_P_C`, a kind of `LevelScriptActor`.

```lua
EndEventCheck()
EndEvent()
EndBattle()
EndBattleEventChack()
BGMBoxCheck()
```

### LV_m062_EventHit_P_E2290_C

On map 62, Da'at: Shinagawa.

`/Game/Level/Map/M062/EventHit/LV_m062_EventHit_P_E2290.LV_m062_EventHit_P_E2290_C`, a kind of `LevelScriptActor`.

```lua
OnEvtDis_ShowObjects_WhenReturnMap()
OnEvtDis_HideObjects_WhenExitMap()
OnEndMapInit()
```

### LV_m062_EventHit_P_E2300_C

On map 62, Da'at: Shinagawa.

`/Game/Level/Map/M062/EventHit/LV_m062_EventHit_P_E2300.LV_m062_EventHit_P_E2300_C`, a kind of `LevelScriptActor`.

```lua
EndEvent()
```

### LV_m063_Crowd_C

On map 63, Da'at: Chiyoda.

`/Game/Level/Map/M063/Common/LV_m063_Crowd.LV_m063_Crowd_C`, a kind of `LevelScriptActor`.

```lua
TopCameraOnFinishTop()
TopCameraOnStartTop()
```

### LV_m063_surtr_ENV_C

On map 63, Da'at: Chiyoda.

`/Game/Level/Map/M063/Common/LV_m063_surtr_ENV.LV_m063_surtr_ENV_C`, a kind of `LevelScriptActor`.

```lua
TopCameraOnFinishTop()
TopCameraOnStartTop()
Init()
```

### LV_m063_EventHit_C

On map 63, Da'at: Chiyoda.

`/Game/Level/Map/M063/EventHit/LV_m063_EventHit.LV_m063_EventHit_C`, a kind of `LevelScriptActor`.

```lua
EndEvent()
AfterMapEvent()
E0680_Start()
EntryMapEvent()
AfterBattle_E0625()
AfterBattle_EM0063()
EM0063_Active()
EM0079_Active()
AfterBattle_EM0079()
E0625_Active()
```

### LV_m064_BG_Totyo_After_C

On map 64, Da'at: Shinjuku.

`/Game/Level/Map/M064/BG/LV_m064_BG_Totyo_After.LV_m064_BG_Totyo_After_C`, a kind of `LevelScriptActor`.

```lua
TopCameraOnFinishTop()
TopCameraOnStartTop()
```

### LV_m064_E2700-2703_C

On map 64, Da'at: Shinjuku.

`/Game/Level/Map/M064/Common/LV_m064_E2700-2703.LV_m064_E2700-2703_C`, a kind of `LevelScriptActor`.

```lua
LoopPos(Reverse: boolean)
LoopRot()
```

### LV_m064_EventHit_C

On map 64, Da'at: Shinjuku.

`/Game/Level/Map/M064/EventHit/LV_m064_EventHit.LV_m064_EventHit_C`, a kind of `LevelScriptActor`.

```lua
EndEventConnect()
CustomEvent()
E2950_Entry()
E2795_Entry()
StartMap_SimpleEvent_()
EndEvent()
```

### LV_m064_EventHit_E2648_C

On map 64, Da'at: Shinjuku.

`/Game/Level/Map/M064/EventHit/LV_m064_EventHit_E2648.LV_m064_EventHit_E2648_C`, a kind of `LevelScriptActor`.

```lua
OnEndMapInit()
OnEvtDis_ShowObjects_WhenReturnMap()
OnEvtDis_HideObjects_WhenExitMap()
```

### LV_m080_01_EventHit_C

On map 80, The dormitory.

`/Game/Level/Map/M080/Area01/LV_m080_01_EventHit.LV_m080_01_EventHit_C`, a kind of `LevelScriptActor`.

```lua
StartMap_SimpleEvent_0()
SimpleEvent_Check()
SimpleEvent_Act()
```

### LV_m080_01_EventHit_P_C

On map 80, The dormitory.

`/Game/Level/Map/M080/Area01/LV_m080_01_EventHit_P.LV_m080_01_EventHit_P_C`, a kind of `LevelScriptActor`.

```lua
Event()
E2670_Entry()
```

### LV_m082_01_BG_kyousitu_02F_C

On map 82, Jouin High School.

`/Game/Level/Map/M082/Area01/LV_m082_01_BG_kyousitu_02F.LV_m082_01_BG_kyousitu_02F_C`, a kind of `LevelScriptActor`.

```lua
Check_Door()
```

### LV_m082_01_EventHit_E0171_C

On map 82, Jouin High School.

`/Game/Level/Map/M082/Area01/LV_m082_01_EventHit_E0171.LV_m082_01_EventHit_E0171_C`, a kind of `LevelScriptActor`.

```lua
E0172_E0171Finish_イベント_0()
E0171_E0171Finish_イベント_0()
E0171_FinishOrder()
E0173_E0171Finish()
StartMap_SimpleEvent_イベント_0()
```

### LV_m082_01_EventHit_E0171_P_C

On map 82, Jouin High School.

`/Game/Level/Map/M082/Area01/LV_m082_01_EventHit_E0171_P.LV_m082_01_EventHit_E0171_P_C`, a kind of `LevelScriptActor`.

```lua
E0172_E0171Finish_イベント_0()
E0171_E0171Finish_イベント_0()
E0171_FinishOrder()
E0173_E0171Finish()
StartMap_SimpleEvent_イベント_0()
```

### LV_m082_01_rouka_01F_C

On map 82, Jouin High School.

`/Game/Level/Map/M082/Area01/LV_m082_01_rouka_01F.LV_m082_01_rouka_01F_C`, a kind of `LevelScriptActor`.

```lua
CheckDoor()
```

### LV_m082_02_EventHit_P_C

On map 82, Jouin High School.

`/Game/Level/Map/M082/Area02/LV_m082_02_EventHit_P.LV_m082_02_EventHit_P_C`, a kind of `LevelScriptActor`.

```lua
StartMap_SimpleEvent_E3030()
E3030_CHK()
```

### LV_m083_01_EventHit_C

On map 83, Shinagawa Station.

`/Game/Level/Map/M083/Area01/LV_m083_01_EventHit.LV_m083_01_EventHit_C`, a kind of `LevelScriptActor`.

```lua
EndEvent_イベント_0()
E0191_Check()
```

### LV_m083_01_EventHit_P_C

On map 83, Shinagawa Station.

`/Game/Level/Map/M083/Area01/LV_m083_01_EventHit_P.LV_m083_01_EventHit_P_C`, a kind of `LevelScriptActor`.

```lua
EndEvent()
EndEvent_Check()
```

### LV_m085_01_EventHit_C

On map 85, Medical Research Lab, with its terminal.

`/Game/Level/Map/M085/Area01/LV_m085_01_EventHit.LV_m085_01_EventHit_C`, a kind of `LevelScriptActor`.

```lua
EndEvent_イベント_0()
E0351_Check()
E0730Ready_Act()
E0730_ReadyCHK()
E540_Act_Event()
E540_Check()
```

### LV_m085_01_EventHit_P_C

On map 85, Medical Research Lab, with its terminal.

`/Game/Level/Map/M085/Area01/LV_m085_01_EventHit_P.LV_m085_01_EventHit_P_C`, a kind of `LevelScriptActor`.

```lua
E2630_Event()
Entry_SimpleEvent()
E0351_Check()
EndEvent_イベント_0()
```

### LV_m085_02_EventHit_C

On map 85, Medical Research Lab, with its terminal.

`/Game/Level/Map/M085/Area02/LV_m085_02_EventHit.LV_m085_02_EventHit_C`, a kind of `LevelScriptActor`.

```lua
CallE0360_617_Event()
CallE0360_611_イベント_0()
CallE0360_609_イベント_0()
CallE0360_605_イベント_0()
E0570_Act()
E570_Check()
MainEventCheck()
```

### LV_m085_02_EventHit_P_C

On map 85, Medical Research Lab, with its terminal.

`/Game/Level/Map/M085/Area02/LV_m085_02_EventHit_P.LV_m085_02_EventHit_P_C`, a kind of `LevelScriptActor`.

```lua
CallE0360_607_イベント_0()
CallE0360_617_Event()
CallE0360_611_イベント_0()
CallE0360_609_イベント_0()
CallE0360_605_イベント_0()
E0360End_Check()
```

### LV_m085_WatpPoint_C

On map 85, Medical Research Lab, with its terminal.

`/Game/Level/Map/M085/Common/LV_m085_WatpPoint.LV_m085_WatpPoint_C`, a kind of `LevelScriptActor`.

```lua
MapMoveCtrl()
```

### LV_m087_01_EventHit_P_C

On map 87, Jozoji.

`/Game/Level/Map/M087/Area01/LV_m087_01_EventHit_P.LV_m087_01_EventHit_P_C`, a kind of `LevelScriptActor`.

```lua
EndEvent()
Entry_SimpleEvent()
E2430Start()
```

### LV_m088_01_EventHit_C

On map 88, The room of the demons' summit (Shiva's space).

`/Game/Level/Map/M088/Area01/LV_m088_01_EventHit.LV_m088_01_EventHit_C`, a kind of `LevelScriptActor`.

```lua
StartMap_SimpleEvent_イベント_0()
```

### LV_m091_01_EventHit_C

On map 91, The dormitory in the evening.

`/Game/Level/Map/M091/Area01/LV_m091_01_EventHit.LV_m091_01_EventHit_C`, a kind of `LevelScriptActor`.

```lua
EndEvent_イベント_0()
```

### LV_m092_EventHit_P_C

On map 92, Jouin High School, attacked, inside.

`/Game/Level/Map/M092/Common/LV_m092_EventHit_P.LV_m092_EventHit_P_C`, a kind of `LevelScriptActor`.

```lua
EndEvent()
```

### LV_m094_01_EventHit_C

On map 94, Empyrean Throne Room.

`/Game/Level/Map/M094/Area01/LV_m094_01_EventHit.LV_m094_01_EventHit_C`, a kind of `LevelScriptActor`.

```lua
CheckE1001()
EventStandby()
EndEvent_イベント_0()
```

### LV_m094_01_EventHit_P_C

On map 94, Empyrean Throne Room.

`/Game/Level/Map/M094/Area01/LV_m094_01_EventHit_P.LV_m094_01_EventHit_P_C`, a kind of `LevelScriptActor`.

```lua
EndEvent_()
EndEventConnect()
Event Standby()
```

### LV_m096_01_EventHit_C

On map 96, Ending "Law".

`/Game/Level/Map/M096/Area01/LV_m096_01_EventHit.LV_m096_01_EventHit_C`, a kind of `LevelScriptActor`.

```lua
EndEvent_イベント_0()
```

### LV_m099_01_BG_kyousitu_02F_C

On map 99, Jouin High School, classroom 3A, for scenes.

`/Game/Level/Map/M099/Area01/LV_m099_01_BG_kyousitu_02F.LV_m099_01_BG_kyousitu_02F_C`, a kind of `LevelScriptActor`.

```lua
Check_Door()
```

### LV_m101_EventHit_C

On map 101, Jouin High School, attacked, outside.

`/Game/Level/Map/M101/Common/LV_m101_EventHit.LV_m101_EventHit_C`, a kind of `LevelScriptActor`.

```lua
EndEvent_イベント_0()
```

### LV_m101_EventHit_P_C

On map 101, Jouin High School, attacked, outside.

`/Game/Level/Map/M101/Common/LV_m101_EventHit_P.LV_m101_EventHit_P_C`, a kind of `LevelScriptActor`.

```lua
EndEvent_E0436()
```

### LV_m115_01_EventHit_P_C

On map 115, The protagonist's room.

`/Game/Level/Map/M115/Area01/LV_m115_01_EventHit_P.LV_m115_01_EventHit_P_C`, a kind of `LevelScriptActor`.

```lua
Event_E2049()
E2049_Entry()
EndEvent()
EndEventConnect()
E2140_Entry()
E2150_Entry()
Event_E2603()
E2603_Entry()
Event_E2405()
E2405_Entry()
Event_E2400()
E2400_Entry()
Event_E2150()
Event_E2140()
```

### LV_m203_01_EventHit_P_C

On map 203, Serpent's Grave.

`/Game/Level/Map/M203/Area01/LV_m203_01_EventHit_P.LV_m203_01_EventHit_P_C`, a kind of `LevelScriptActor`.

```lua
StartMap_SimpleEvent_E3416()
StartMap_SimpleEvent_E3353()
EndEvent_()
EndEvent_Connect()
```

### LV_m207_01_BG_kyousitu_02F_C

On map 207, The classroom of the epilogue.

`/Game/Level/Map/M207/area01/LV_m207_01_BG_kyousitu_02F.LV_m207_01_BG_kyousitu_02F_C`, a kind of `LevelScriptActor`.

```lua
Check_Door()
```
