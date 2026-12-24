# The picture as a texture, once

`/Script/Project.CaptureByFrameGrabberAction`, a kind of `BlueprintAsyncActionBase`.

Takes one picture of the screen.

| Function | What it does |
| --- | --- |
| [`CaptureByFrameGrabber`](#capturebyframegrabber) | Takes it. |

### CaptureByFrameGrabber

Takes it.

```lua
CaptureByFrameGrabber(ReuseCaptureTexture: Texture2D) -> CaptureByFrameGrabberAction
```

| Takes | Type | |
| --- | --- | --- |
| `ReuseCaptureTexture` | Texture2D | a texture to use again, or nothing |

**Gives** CaptureByFrameGrabberAction

**Called by** no Blueprint of the game.

*Read in its code.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `Completed` | function | called with the picture |  |
| `CaptureTexture` | Texture2D | the picture |  |
