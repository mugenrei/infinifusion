# Dust and splashes under the feet

`/Script/Project.CharaStampEffectTable`, a kind of `Object`.

Which effect and sound a step makes.

| Function | What it does |
| --- | --- |
| [`FindNonPure`](#findnonpure) | Gives them for a kind of ground. |

### FindNonPure

Gives them for a kind of ground.

```lua
FindNonPure(InSurfaceType: EPhysicalSurface) -> CharaStampEffect
```

| Takes | Type | |
| --- | --- | --- |
| `InSurfaceType` | [EPhysicalSurface](../engine/values.md#ephysicalsurface) | the ground |

**Gives** [CharaStampEffect](../structs.md#charastampeffect)

**Called by** 2 functions of the game's Blueprints, in `PlayerBase`, `Pla603`.

*Read in its code. From the game's own Blueprints that use it.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `Map` | map of [EPhysicalSurface](../engine/values.md#ephysicalsurface) to [CharaStampEffect](../structs.md#charastampeffect) | for each kind of ground the sounds, dust and prints of steps | `CharaFootStamp` |
