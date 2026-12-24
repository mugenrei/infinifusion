# A ball in the world

`/Script/Project.SphereVolumeComponent`, a kind of `PrimitiveComponent`.

A place with an inner and an outer edge.

| Function | What it does |
| --- | --- |
| [`GetPenetrationRate`](#getpenetrationrate) | Tells how deep a place is inside: 1 at the inner edge and within, 0 at the outer edge. |

### GetPenetrationRate

Tells how deep a place is inside: 1 at the inner edge and within, 0 at the outer edge.

```lua
GetPenetrationRate(Location: Vector) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `Location` | [Vector](../engine/values.md#vector) | the place |

**Gives** number

**Called by** no Blueprint of the game.

*Read in its code.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `SphereInnerRadius` | number | up to where it works fully, in centimetres |  |
| `SphereOuterRadius` | number | up to where it works at all |  |
