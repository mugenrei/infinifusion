# A face

`/Script/Project.CharaFaceComponent`, a kind of `ActorComponent`.

Moves a character's eyelids, lips and expression. Every character has one.

| Function | What it does |
| --- | --- |
| [`ChangeExpression`](#changeexpression) | Changes the expression. |
| [`ChangeLid`](#changelid) | Moves the eyelids. |
| [`ChangeLip`](#changelip) | Moves the lips. |
| [`ClearExpression`](#clearexpression) | Takes the expression away. |
| [`ClearLid`](#clearlid) | Lets the eyelids go back. |
| [`ClearLip`](#clearlip) | Lets the lips go back. |
| [`GetCurrentExpressionID`](#getcurrentexpressionid) | Gives the expression. |
| [`GetCurrentLidID`](#getcurrentlidid) | Tells how the eyelids are. |
| [`GetCurrentLipID`](#getcurrentlipid) | Tells how the lips are. |
| [`GetExpressionEx`](#getexpressionex) | Gives such a picture. |
| [`GetLidExpressionAttenuate`](#getlidexpressionattenuate) | Gives how much the eyelids take over from the expression, 0 to 1. |
| [`GetLipExpressionAttenuate`](#getlipexpressionattenuate) | Gives how much the lips take over from the expression, 0 to 1. |
| [`PlayBlink`](#playblink) | Lets the character blink. |
| [`PlayLipSync`](#playlipsync) | Moves the lips to a voice. |
| [`StopBlink`](#stopblink) | Ends the blinking. |
| [`StopLipSync`](#stoplipsync) | Ends that. |
| [`Update`](#update) | Moves everything on. |
| [`UseExpressionEx`](#useexpressionex) | Tells whether an expression has pictures of its own on this face, such as a blush. |

### ChangeExpression

Changes the expression.

```lua
ChangeExpression(ExpressionID: name, BlendTimeOverride: number)
```

| Takes | Type | |
| --- | --- | --- |
| `ExpressionID` | name | the expression |
| `BlendTimeOverride` | number | seconds of the change; below 0 for the usual |

**Called by** 4 functions of the game's Blueprints, in `CharaBase`, `CharaBaseLight`, `BP_EventBase`.

*From the game's own Blueprints that use it.*

### ChangeLid

Moves the eyelids.

```lua
ChangeLid(LidID: E_CHARA_LID_ID, Duration: number, BlendInTime: number, BlendOutTime: number)
```

| Takes | Type | |
| --- | --- | --- |
| `LidID` | [E_CHARA_LID_ID](../enums.md#e_chara_lid_id) | such as closed |
| `Duration` | number | seconds; below 0 for as long as it takes |
| `BlendInTime` | number | seconds to come in |
| `BlendOutTime` | number | seconds to go out |

**Called by** no Blueprint of the game.

*Read in its code.*

### ChangeLip

Moves the lips.

```lua
ChangeLip(LipID: E_CHARA_LIP_ID, Duration: number, BlendInTime: number, BlendOutTime: number)
```

| Takes | Type | |
| --- | --- | --- |
| `LipID` | [E_CHARA_LIP_ID](../enums.md#e_chara_lip_id) | such as the shape for an A |
| `Duration` | number | seconds; below 0 for as long as it takes |
| `BlendInTime` | number | seconds to come in |
| `BlendOutTime` | number | seconds to go out |

**Called by** no Blueprint of the game.

*Read in its code.*

### ClearExpression

Takes the expression away.

```lua
ClearExpression()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### ClearLid

Lets the eyelids go back.

```lua
ClearLid()
```

**Called by** 1 function of the game's Blueprints, in `CharaBaseLight`.

*From the game's own Blueprints that use it.*

### ClearLip

Lets the lips go back.

```lua
ClearLip()
```

**Called by** 4 functions of the game's Blueprints, in `CharaBase`, `CharaBaseLight`, `BP_EventVoice`.

*Read in its code. From the game's own Blueprints that use it.*

### GetCurrentExpressionID

Gives the expression.

```lua
GetCurrentExpressionID() -> name
```

**Gives** name

**Called by** 2 functions of the game's Blueprints, in `CharaBase`, `CharaBaseLight`.

*Read in its code. From the game's own Blueprints that use it.*

### GetCurrentLidID

Tells how the eyelids are.

```lua
GetCurrentLidID() -> E_CHARA_LID_ID
```

**Gives** [E_CHARA_LID_ID](../enums.md#e_chara_lid_id)

**Called by** no Blueprint of the game.

*Read in its code.*

### GetCurrentLipID

Tells how the lips are.

```lua
GetCurrentLipID() -> E_CHARA_LIP_ID
```

**Gives** [E_CHARA_LIP_ID](../enums.md#e_chara_lip_id)

**Called by** no Blueprint of the game.

*Read in its code.*

### GetExpressionEx

Gives such a picture.

```lua
GetExpressionEx(ExpressionID: name, Type: integer) -> Texture, OpacityL: number, OpacityR: number
```

| Takes | Type | |
| --- | --- | --- |
| `ExpressionID` | name | the expression |
| `Type` | integer | which of the three, from 0 |

**Gives** the picture, and how strong it is on the left and the right

**Called by** 2 functions of the game's Blueprints, in `Npc611`, `Npc611_Simple`.

*Read in its code. From the game's own Blueprints that use it.*

### GetLidExpressionAttenuate

Gives how much the eyelids take over from the expression, 0 to 1.

```lua
GetLidExpressionAttenuate() -> number
```

**Gives** number

**Called by** 2 functions of the game's Blueprints, in `CharaBase`, `CharaBaseLight`.

*Read in its code. From the game's own Blueprints that use it.*

### GetLipExpressionAttenuate

Gives how much the lips take over from the expression, 0 to 1.

```lua
GetLipExpressionAttenuate() -> number
```

**Gives** number

**Called by** 2 functions of the game's Blueprints, in `CharaBase`, `CharaBaseLight`.

*Read in its code. From the game's own Blueprints that use it.*

### PlayBlink

Lets the character blink.

```lua
PlayBlink(Blink: CharaBlink, Loop: boolean, BlendInTime: number, BlendOutTime: number)
```

| Takes | Type | |
| --- | --- | --- |
| `Blink` | CharaBlink | the way it blinks |
| `Loop` | boolean | true to repeat it |
| `BlendInTime` | number | seconds to come in |
| `BlendOutTime` | number | seconds to go out |

**Called by** 4 functions of the game's Blueprints, in `CharaBase`, `CharaBaseLight`.

*Read in its code. From the game's own Blueprints that use it.*

### PlayLipSync

Moves the lips to a voice.

```lua
PlayLipSync(LipSync: CharaLipSync, Loop: boolean, BlendInTime: number, BlendOutTime: number)
```

| Takes | Type | |
| --- | --- | --- |
| `LipSync` | CharaLipSync | the movements that belong to the voice |
| `Loop` | boolean | true to repeat it |
| `BlendInTime` | number | seconds to come in |
| `BlendOutTime` | number | seconds to go out |

**Called by** 41 functions of the game's Blueprints, among them `CharaBase`, `CharaBaseLight`, `Dev035`, `Dev035_Simple`.

*Read in its code. From the game's own Blueprints that use it.*

### StopBlink

Ends the blinking.

```lua
StopBlink(Reset: boolean, Duration: number, BlendInTime: number, BlendOutTime: number)
```

| Takes | Type | |
| --- | --- | --- |
| `Reset` | boolean | true to open the eyes |
| `Duration` | number | seconds; below 0 for as long as it takes |
| `BlendInTime` | number | seconds to come in |
| `BlendOutTime` | number | seconds to go out |

**Called by** 4 functions of the game's Blueprints, in `CharaBase`, `CharaBaseLight`.

*Read in its code. From the game's own Blueprints that use it.*

### StopLipSync

Ends that.

```lua
StopLipSync()
```

**Called by** 3 functions of the game's Blueprints, in `CharaBase`, `CharaBaseLight`, `BP_EventVoice`.

*From the game's own Blueprints that use it.*

### Update

Moves everything on.

```lua
Update(DeltaTime: number, AnimInstance: AnimInstance, PoseWeightTable: CustomPoseWeightTable)
```

| Takes | Type | |
| --- | --- | --- |
| `DeltaTime` | number | seconds since the last picture |
| `AnimInstance` | AnimInstance | the figure's animation |
| `PoseWeightTable` | CustomPoseWeightTable | which shape of the model belongs to what |

**Called by** 2 functions of the game's Blueprints, in `CharaBase`, `CharaBaseLight`.

*Read in its code. From the game's own Blueprints that use it.*

### UseExpressionEx

Tells whether an expression has pictures of its own on this face, such as a blush.

```lua
UseExpressionEx(ExpressionID: name) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `ExpressionID` | name | the expression |

**Gives** boolean

**Called by** 2 functions of the game's Blueprints, in `Npc611`, `Npc611_Simple`.

*Read in its code. From the game's own Blueprints that use it.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `Index` | integer | which list of eyelids and lips it uses | `CharaBase`, `CharaBaseLight` |
| `ExpressionTable` | CharaExpressionTable | the expressions | `Pla038` |
| `LidTableList` | list of [CharaLidTable](../structs.md#charalidtable) | the animations for closed eyelids |  |
| `LipTableList` | list of [CharaLipTable](../structs.md#charaliptable) | the animations for each shape of the lips |  |
| `SlotName` | name | the slot of the animation Blueprint that plays the expression |  |
