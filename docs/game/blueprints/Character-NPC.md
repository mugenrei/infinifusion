# Blueprints: Character / NPC

People of the story who come along or fight.

How to call or watch them is under [the game's classes](../classes.md).

### GuestHumanBase_C

A person who fights beside the party. They can hold a phone. It also has the functions of [`CustomPawn`](../classes/CustomPawn.md).

`/Game/Blueprints/Character/NPC/Common/GuestHumanBase.GuestHumanBase_C`, a kind of `DevilBase_C`.

```lua
AttachPhone()
DettachPhone()
```

### Npc604_AnimBP_C

Moves the figure 604; the second in the Demon Haunt.

`/Game/Blueprints/Character/NPC/Npc604/Npc604_AnimBP.Npc604_AnimBP_C`, a kind of `AnimInstance`.

```lua
CustomEvent_1(Index: integer, LidExpressionAttenuate: number, LipExpressionAttenuate: number)
CustomEvent(Index: integer, Enable: boolean)
```

### Npc604_AnimBP_Garden_C

Moves the figure 604; the second in the Demon Haunt.

`/Game/Blueprints/Character/NPC/Npc604/Npc604_AnimBP_Garden.Npc604_AnimBP_Garden_C`, a kind of `AnimInstance`.

```lua
CustomEvent_1(Index: integer, LidExpressionAttenuate: number, LipExpressionAttenuate: number)
CustomEvent(Index: integer, Enable: boolean)
```

### Npc609_Simple_C

It also has the functions of [`CustomPawn`](../classes/CustomPawn.md).

`/Game/Blueprints/Character/NPC/Npc609/Npc609_Simple.Npc609_Simple_C`, a kind of `GuestHumanBase_C`.

```lua
DeleteMotionTable()
LoadMotionTable()
```

### Npc611_Simple_C

It also has the functions of [`CustomPawn`](../classes/CustomPawn.md).

`/Game/Blueprints/Character/NPC/Npc611/Npc611_Simple.Npc611_Simple_C`, a kind of `GuestHumanBase_C`.

```lua
DeleteMotionTable()
LoadMotionTable()
```

### Npc618_Simple_C

It also has the functions of [`CustomPawn`](../classes/CustomPawn.md).

`/Game/Blueprints/Character/NPC/Npc618/Npc618_Simple.Npc618_Simple_C`, a kind of `DevilBase_C`.

```lua
DeleteMotionTable()
LoadMotionTable()
```

### Npc631_C

It also has the functions of [`CustomPawn`](../classes/CustomPawn.md).

`/Game/Blueprints/Character/NPC/Npc631/Npc631.Npc631_C`, a kind of `CharaBaseLight_C`.

```lua
SetLight()
Load()
ChangeAnim(AnimID: integer)
DecideAnim(AnimID: integer) -> Data: Npc631AnimData
AttachParticle(Particle: ParticleSystem, Socket: name)
LoadBlockingParticle_AndAttach(Particle: ParticleSystem, Socket: name)
```
