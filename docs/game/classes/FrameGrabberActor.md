# The picture as a texture

`/Script/Project.FrameGrabberActor`, a kind of `Actor`.

Copies what is on the screen into a material.

| Function | What it does |
| --- | --- |
| [`isCaptureFinish`](#iscapturefinish) | Tells whether a picture is there. |
| [`SetMaterialInstanceDynamic`](#setmaterialinstancedynamic) | Sets the material that gets it. |
| [`StartFrameGrab`](#startframegrab) | Starts to copy. |
| [`StopFrameGrab`](#stopframegrab) | Ends that. |

### isCaptureFinish

Tells whether a picture is there.

```lua
isCaptureFinish() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### SetMaterialInstanceDynamic

Sets the material that gets it.

```lua
SetMaterialInstanceDynamic(MI: MaterialInstanceDynamic)
```

| Takes | Type | |
| --- | --- | --- |
| `MI` | MaterialInstanceDynamic | the material |

**Called by** no Blueprint of the game.

*Read in its code.*

### StartFrameGrab

Starts to copy.

```lua
StartFrameGrab() -> boolean
```

**Gives** whether it works

**Called by** no Blueprint of the game.

*Read in its code.*

### StopFrameGrab

Ends that.

```lua
StopFrameGrab()
```

**Called by** no Blueprint of the game.

*Read in its code.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `MaterialInstanceDynamic` | MaterialInstanceDynamic | a material that shows the picture |  |
| `CaptureFrameData` | list of integer | its pixels |  |
| `CaptureFrameTexture` | Texture2D | the picture |  |
