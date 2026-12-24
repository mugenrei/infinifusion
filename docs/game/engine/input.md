# Keys and buttons

Unreal's side of the keyboard, the mouse and the pad. What a button *does* in the game is in the game's own [`smtvv.pad`](../pad.md), [`smtvv.input`](../input.md) and [`smtvv.key_config`](../key_config.md).

A key is a name, given as text: `"F5"`, `"SpaceBar"`, `"One"`, `"LeftMouseButton"`, `"Gamepad_FaceButton_Bottom"`, `"Gamepad_DPad_Up"`, `"Gamepad_LeftTrigger"`.

```lua
-- Heals the party when F5 is pressed.
infinifusion.tick.on(function()
    local player = unreal.gameplay_statics.GetPlayerController(0)
    if player and unreal.object.call(player, "WasInputKeyJustPressed", "F5") then
        smtvv.party_data.PartyAllCure()
        infinifusion.log("healed")
    end
end)
```

## PlayerController

What is pressed now. [All its 135 functions](all/Engine.md#playercontroller). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/GameFramework/APlayerController?application_version=4.27). It has the functions of [`Controller`](actors.md#controller), [`Actor`](actors.md#actor) too.

| Function | What it does | Used |
| --- | --- | ---: |
| `WasInputKeyJustPressed(Key: Key) -> boolean`<br>`WasInputKeyJustReleased(Key: Key) -> boolean` | Whether a key went down, or up, in this frame. | 3 |
| `IsInputKeyDown(Key: Key) -> boolean` | Whether it is held. |  |
| `GetInputKeyTimeDown(Key: Key) -> number` | How long it has been held, in seconds. |  |
| `GetInputAnalogKeyState(Key: Key) -> number` | How far a trigger is pulled, 0 to 1. |  |
| `GetInputAnalogStickState(WhichStick: EControllerAnalogStick) -> StickX: number, StickY: number` | Where a stick is, `"CAS_LeftStick"` or `"CAS_RightStick"`: right and up are 1. | 1 |
| `AddYawInput(Val: number)`<br>`AddPitchInput(Val: number)` | Turns the view, as the right stick does. | 1 |

Values: [`EControllerAnalogStick`](values.md#econtrolleranalogstick), [`Key`](values.md#key).

## KismetInputLibrary

About a key, `unreal.input`. [All its 49 functions](all/Engine.md#kismetinputlibrary). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Kismet/UKismetInputLibrary?application_version=4.27).

| Function | What it does | Used |
| --- | --- | ---: |
| `Key_GetDisplayName(Key: Key) -> text` | Its name for the player: `Space Bar`. | 3 |
| `Key_IsKeyboardKey(Key: Key) -> boolean`<br>`Key_IsMouseButton(Key: Key) -> boolean`<br>`Key_IsGamepadKey(Key: Key) -> boolean` | Where it is. | 2 |
| `Key_IsAnalog(Key: Key) -> boolean` | Whether it is a stick or trigger, which can be pushed a little. | 1 |
| `EqualEqual_KeyKey(A: Key, B: Key) -> boolean` | Whether two are the same: `a == b`. | 3 |

### What a menu gets
These take the event a menu's own function got, so they are of use only in a hook on it.

| Function | What it does | Used |
| --- | --- | ---: |
| `GetKey(Input: KeyEvent) -> Key` | The key of the event. | 1 |
| `PointerEvent_IsMouseButtonDown(Input: PointerEvent, MouseButton: Key) -> boolean` | Whether a mouse button was held. | 1 |
| `PointerEvent_GetWheelDelta(Input: PointerEvent) -> number` | How far the wheel turned; above 0 away from you. | 2 |

Values: [`Key`](values.md#key), [`KeyEvent`](values.md#keyevent), [`PointerEvent`](values.md#pointerevent).
