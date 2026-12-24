# Has an object begun?

`smtvv.actor`, the game's `BPL_Actor`.

| Function | What it does |
| --- | --- |
| [`HasActorBegunPlay`](#hasactorbegunplay) | Tells whether an object of the world has begun its work. |

### HasActorBegunPlay

Tells whether an object of the world has begun its work.

```lua
smtvv.actor.HasActorBegunPlay(target: Actor) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `target` | Actor | the object |

**Gives** boolean

**Called by** 3 functions of the game's Blueprints, in `CharaBase`, `CharaBaseLight`, `BP_UIManager`.

*Read in its code. From the game's own Blueprints that use it.*
