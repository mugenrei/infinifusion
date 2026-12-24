# Blueprints: Map / Heal

How to call or watch them is under [the game's classes](../classes.md).

### BP_MapAutoHeal_C

Heals whoever stands in it.

`/Game/Blueprints/Map/Heal/BP_MapAutoHeal.BP_MapAutoHeal_C`, a kind of `Actor`.

```lua
End()
PlayOpenDialogSE()
CheckVictim() -> Dead: boolean, DecreaseHP: boolean
```

### BP_MapTaoHeal_C

Tao, who heals the party.

`/Game/Blueprints/Map/Heal/BP_MapTaoHeal.BP_MapTaoHeal_C`, a kind of `Actor`.

```lua
ProcHeal()
GetPlayerHPMax() -> HPMax: integer
GetNkmHPMax(nkmIndex: integer) -> HPMax: integer
```
