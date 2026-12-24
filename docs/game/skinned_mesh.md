# Bones as the figure was made

`smtvv.skinned_mesh`, the game's `BPL_SkinnedMesh`.

| Function | What it does |
| --- | --- |
| [`GetComposedRefPoseTransform`](#getcomposedrefposetransform) | Gives a bone's place in the whole figure, as the figure was made. |
| [`GetMaxDistanceFactor`](#getmaxdistancefactor) | Tells how large a figure is on the screen, by which it is drawn more simply. |
| [`GetRefPoseTransform`](#getrefposetransform) | Gives a bone's place against the one above it, as the figure was made. |

### GetComposedRefPoseTransform

Gives a bone's place in the whole figure, as the figure was made.

```lua
smtvv.skinned_mesh.GetComposedRefPoseTransform(target: SkinnedMeshComponent, BoneName: name) -> Transform
```

| Takes | Type | |
| --- | --- | --- |
| `target` | SkinnedMeshComponent | the figure's mesh |
| `BoneName` | name | the bone |

**Gives** [Transform](engine/values.md#transform)

**Called by** 3 functions of the game's Blueprints, in `CharaEyeComponent`, `CharaFloatingComponent`, `CharaSlopeAdapterComponent`.

*Read in its code. From the game's own Blueprints that use it.*

### GetMaxDistanceFactor

Tells how large a figure is on the screen, by which it is drawn more simply.

```lua
smtvv.skinned_mesh.GetMaxDistanceFactor(Component: SkinnedMeshComponent) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `Component` | SkinnedMeshComponent | the figure's mesh |

**Gives** number

**Called by** no Blueprint of the game.

*Read in its code.*

### GetRefPoseTransform

Gives a bone's place against the one above it, as the figure was made.

```lua
smtvv.skinned_mesh.GetRefPoseTransform(target: SkinnedMeshComponent, BoneName: name) -> Transform
```

| Takes | Type | |
| --- | --- | --- |
| `target` | SkinnedMeshComponent | the figure's mesh |
| `BoneName` | name | the bone |

**Gives** [Transform](engine/values.md#transform)

**Called by** 8 functions of the game's Blueprints, among them `CharaBodyComponent`, `CharaEyeComponent`, `CharaFloatingComponent`, `CharaHeadComponent`.

*Read in its code. From the game's own Blueprints that use it.*
