# Console variables

Unreal has hundreds of settings with names like `r.BloomQuality`. In other games you put them in `Engine.ini`. Here a mod can
set them, together with everything else it does, and they go back when the mod is removed.

```json
{ "unreal.console_variable": [
    { "name": "r.BloomQuality", "value": 0 },
    { "name": "r.DefaultFeature.AntiAliasing", "value": 2, "persistent": true } ] }
```

- `value` is a number, or `true` and `false`.
- The game sets some of these itself, from its own options, a moment after it starts. Anti-aliasing and motion blur are two of
  them. For those, add `"persistent": true`, and yours is set again when that happens.

## Not every variable can be set

If one is refused, the log says why:

- There is no variable with that name in this game.
- It can't be changed while the game runs. `r.GBuffer` is one.
- It takes whole numbers only, and you gave `1.5`.

What a variable does is up to the engine. The ones I set in the game, `r.BloomQuality` and
`r.TemporalAACurrentFrameWeight`, held their value and went back afterwards. How they change the picture is for you to see.

Unreal's own list of them is in the documentation of version 4.27, the engine this game uses.

All the rules: [unreal.console_variable](../REFERENCE.md#unrealconsole_variable).
