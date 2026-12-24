# Keys in the message window

`smtvv.msg_ctrl`, the game's `BPL_MsgCtrl`, a Blueprint the game loads when it needs it.

What the player does while a message is shown. Each `Update` has to run every frame. A Blueprint.

| Function | What it does |
| --- | --- |
| [`MsgCtrl_GetAutoWaitTIme`](#msgctrl_getautowaittime) | Tells how long a message stays when it goes on by itself, by its length. |
| [`MsgCtrl_IsPressedDecideKey`](#msgctrl_ispresseddecidekey) | Tells whether the player wants the next message, and whether they hold the key to go fast. |
| [`MsgCtrl_IsSelectBottomCursor`](#msgctrl_isselectbottomcursor) | Tells whether the cursor of a choice is on the last line. |
| [`MsgCtrl_IsSelectTopCursor`](#msgctrl_isselecttopcursor) | Tells whether the cursor of a choice is on the first line. |
| [`MsgCtrl_UpdateMW_AutoState`](#msgctrl_updatemw_autostate) | Turns going on by itself on or off as the player presses. |
| [`MsgCtrl_UpdateMW_DispOff`](#msgctrl_updatemw_dispoff) | Hides or shows the message window as the player presses. |
| [`MsgCtrl_UpdateMW_FastEffect`](#msgctrl_updatemw_fasteffect) | Shows whether the player holds the key to go fast. |
| [`MsgCtrl_UpdateMW_MoveCursor`](#msgctrl_updatemw_movecursor) | Moves the cursor of a choice as the player presses. |

### MsgCtrl_GetAutoWaitTIme

Tells how long a message stays when it goes on by itself, by its length.

```lua
smtvv.msg_ctrl.MsgCtrl_GetAutoWaitTIme() -> number
```

**Gives** number

**Called by** 4 functions of the game's Blueprints, in `BP_CampItemCtrl`, `BP_CampSkillCtrl`, `BP_CampCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### MsgCtrl_IsPressedDecideKey

Tells whether the player wants the next message, and whether they hold the key to go fast.

```lua
smtvv.msg_ctrl.MsgCtrl_IsPressedDecideKey() -> PressedAdvanceKey: boolean, IsFastKey: boolean
```

**Gives** `PressedAdvanceKey` (boolean), `IsFastKey` (boolean)

In the game: `MsgCtrl_IsPressedDecideKey()` gave `false, false` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_ShopCtrl2`.

*From the game's own Blueprints that use it. Seen in the running game.*

### MsgCtrl_IsSelectBottomCursor

Tells whether the cursor of a choice is on the last line.

```lua
smtvv.msg_ctrl.MsgCtrl_IsSelectBottomCursor() -> IsBottom: boolean
```

**Gives** `IsBottom` (boolean)

In the game: `MsgCtrl_IsSelectBottomCursor()` gave `true` on the map and in a battle

**Called by** 4 functions of the game's Blueprints, in `BP_LvUpEvent`, `BP_KamuiWindowCtrl`, `BPL_MsgCtrl`, `BP_HealCharaPanelCtrl`.

*From the game's own Blueprints that use it. Seen in the running game.*

### MsgCtrl_IsSelectTopCursor

Tells whether the cursor of a choice is on the first line.

```lua
smtvv.msg_ctrl.MsgCtrl_IsSelectTopCursor() -> IsTop: boolean
```

**Gives** `IsTop` (boolean)

In the game: `MsgCtrl_IsSelectTopCursor()` gave `true` on the map and in a battle

**Called by** 4 functions of the game's Blueprints, in `BP_LvUpEvent`, `BP_KamuiWindowCtrl`, `BPL_MsgCtrl`, `BP_HealCharaPanelCtrl`.

*From the game's own Blueprints that use it. Seen in the running game.*

### MsgCtrl_UpdateMW_AutoState

Turns going on by itself on or off as the player presses.

```lua
smtvv.msg_ctrl.MsgCtrl_UpdateMW_AutoState() -> IsAutoMW: boolean
```

**Gives** whether it is on

**Called by** 15 functions of the game's Blueprints, among them `BP_CampItemCtrl`, `BP_CampSkillCtrl`, `BP_ShopCtrl2`, `BP_KamuiWindowCtrl`.

*From the game's own Blueprints that use it.*

### MsgCtrl_UpdateMW_DispOff

Hides or shows the message window as the player presses.

```lua
smtvv.msg_ctrl.MsgCtrl_UpdateMW_DispOff() -> IsVisibleMW: boolean
```

**Gives** whether it is shown

**Called by** 15 functions of the game's Blueprints, among them `BP_CampItemCtrl`, `BP_CampSkillCtrl`, `BP_ShopCtrl2`, `BP_KamuiWindowCtrl`.

*From the game's own Blueprints that use it.*

### MsgCtrl_UpdateMW_FastEffect

Shows whether the player holds the key to go fast.

```lua
smtvv.msg_ctrl.MsgCtrl_UpdateMW_FastEffect() -> IsDispEffect: boolean
```

**Gives** whether they do

**Called by** 4 functions of the game's Blueprints, in `BP_CampItemCtrl`, `BP_CampSkillCtrl`, `BP_ShopCtrl2`, `BP_CampCharaPanelCtrl`.

*From the game's own Blueprints that use it.*

### MsgCtrl_UpdateMW_MoveCursor

Moves the cursor of a choice as the player presses.

```lua
smtvv.msg_ctrl.MsgCtrl_UpdateMW_MoveCursor() -> IsMoveCursor: boolean
```

**Gives** whether it moved

**Called by** 4 functions of the game's Blueprints, in `BP_TalkCtrl`, `BP_EventScript`, `BP_EventNaviDevil`, `BP_MsgCtrl`.

*From the game's own Blueprints that use it.*
