# The engine

`/Script/Project.ProjectGameEngine`, a kind of `GameEngine`.

The game's own version of Unreal's engine object.

| Function | What it does |
| --- | --- |
| [`FontFlush`](#fontflush) | Lets the drawn letters go, to free memory. |

### FontFlush

Lets the drawn letters go, to free memory.

```lua
FontFlush()
```

**Called by** 1 function of the game's Blueprints, in `MapCommonCtrl`.

*From the game's own Blueprints that use it.*
