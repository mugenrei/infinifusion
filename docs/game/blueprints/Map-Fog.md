# Blueprints: Map / Fog

Areas that change the fog as the player walks in.

How to call or watch them is under [the game's classes](../classes.md).

### BP_FogCtrlHolder_C

Remembers the map's own fog.

`/Game/Blueprints/Map/Fog/BP_FogCtrlHolder.BP_FogCtrlHolder_C`, a kind of `Actor`.

```lua
ResetToDefault()
Initialize()
```

### BP_HeightFogCtrlBox_C

Such an area, as a box or a ball.

`/Game/Blueprints/Map/Fog/BP_HeightFogCtrlBox.BP_HeightFogCtrlBox_C`, a kind of `Actor`.

```lua
DeactivateFogCtrl()
ActivateFogCtrl()
StartFadeOut()
StartFadeIn()
UnsetFromCurrent()
SetToCurrent()
StopFade()
GetOrSpawnCtrlHolder() -> OutCtrlHolder: BP_FogCtrlHolder_C
FindHighestPriorityHittingCtrlBox() -> Result: BP_HeightFogCtrlBox_C
```

### BP_HeightFogCtrlBox_ForBattle_C

The same for a battle.

`/Game/Blueprints/Map/Fog/BP_HeightFogCtrlBox_ForBattle.BP_HeightFogCtrlBox_ForBattle_C`, a kind of `Actor`.

```lua
GetOrSpawnCtrlHolder() -> OutCtrlHolder: BP_FogCtrlHolder_C
```

### BP_HeightFogCtrlSphere_C

Such an area, as a box or a ball.

`/Game/Blueprints/Map/Fog/BP_HeightFogCtrlSphere.BP_HeightFogCtrlSphere_C`, a kind of `Actor`.

```lua
GetOrSpawnCtrlHolder() -> OutCtrlHolder: BP_FogCtrlHolder_C
```
