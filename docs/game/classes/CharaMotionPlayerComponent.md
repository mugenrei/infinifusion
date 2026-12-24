# A character's movements

`/Script/Project.CharaMotionPlayerComponent`, a kind of `ActorComponent`.

Plays the animations of a character, one after the other. Every character has one. The movements it knows have numbers, `E_CHARA_MOTION_ID`; the animation behind a number is in the character's own table.

| Function | What it does |
| --- | --- |
| [`ForceProgressCurrentAnim`](#forceprogresscurrentanim) | Goes on to the next one at once. |
| [`GetAnimationDefault`](#getanimationdefault) | Gives the animation that plays. |
| [`GetAnimationLoop`](#getanimationloop) | Gives the animation that repeats after it. |
| [`GetBeforeMotionID`](#getbeforemotionid) | Gives the one before it. |
| [`GetCurrentMotionID`](#getcurrentmotionid) | Gives the movement that plays. |
| [`GetPlayRate`](#getplayrate) | Gives how fast everything plays. |
| [`InitMotionQueue`](#initmotionqueue) | Forgets what waits. |
| [`InsertEvent`](#insertevent) | Runs something of yours when the last movement that waits is over. |
| [`IsPlaying`](#isplaying) | Tells whether anything plays or waits. |
| [`Load`](#load) | Loads the animations of the character's table. |
| [`Play`](#play) | Plays a movement after those that wait. |
| [`PlayExternalReference`](#playexternalreference) | Plays an animation that is not in the character's table. |
| [`PlayExternalReferenceWithDuration`](#playexternalreferencewithduration) | The same for a given time. |
| [`PlayWithDuration`](#playwithduration) | Plays a movement for a given time. |
| [`SetPlayRate`](#setplayrate) | Sets how fast everything plays. |
| [`Stop`](#stop) | Stops at once and forgets what waits. |
| [`Update`](#update) | Moves everything on. |

### ForceProgressCurrentAnim

Goes on to the next one at once.

```lua
ForceProgressCurrentAnim()
```

**Called by** 2 functions of the game's Blueprints, in `CharaBase`, `BP_Garden_PlayerTalk`.

*Read in its code. From the game's own Blueprints that use it.*

### GetAnimationDefault

Gives the animation that plays.

```lua
GetAnimationDefault() -> AnimSequenceBase
```

**Gives** AnimSequenceBase

**Called by** 5 functions of the game's Blueprints, in `CharaBase`, `MapSymbolBaseCompornent`, `BP_GardenTutorial`.

*Read in its code. From the game's own Blueprints that use it.*

### GetAnimationLoop

Gives the animation that repeats after it.

```lua
GetAnimationLoop() -> AnimSequenceBase
```

**Gives** AnimSequenceBase

**Called by** 3 functions of the game's Blueprints, in `CharaBase`, `MapSymbolBaseCompornent`, `BP_Garden_PlayerTalk`.

*Read in its code. From the game's own Blueprints that use it.*

### GetBeforeMotionID

Gives the one before it.

```lua
GetBeforeMotionID() -> E_CHARA_MOTION_ID
```

**Gives** [E_CHARA_MOTION_ID](../enums.md#e_chara_motion_id)

**Called by** no Blueprint of the game.

*Read in its code.*

### GetCurrentMotionID

Gives the movement that plays.

```lua
GetCurrentMotionID() -> E_CHARA_MOTION_ID
```

**Gives** [E_CHARA_MOTION_ID](../enums.md#e_chara_motion_id)

**Called by** 6 functions of the game's Blueprints, in `BattleSkillActionBase`, `AnimNotify_DevilSkillVoice`, `CharaBase`, `BPC_CharaFollower_Mermaid`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetPlayRate

Gives how fast everything plays.

```lua
GetPlayRate() -> number
```

**Gives** number

**Called by** 2 functions of the game's Blueprints, in `BP_EventBase`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### InitMotionQueue

Forgets what waits.

```lua
InitMotionQueue()
```

**Called by** 1 function of the game's Blueprints, in `CharaBase`.

*Read in its code. From the game's own Blueprints that use it.*

### InsertEvent

Runs something of yours when the last movement that waits is over.

```lua
InsertEvent(OnEvent: function)
```

| Takes | Type | |
| --- | --- | --- |
| `OnEvent` | function | what runs |

**Called by** 8 functions of the game's Blueprints, among them `CharaBase`, `Dev152`, `Dev152_Simple`, `Dev214`.

*Read in its code. From the game's own Blueprints that use it.*

### IsPlaying

Tells whether anything plays or waits.

```lua
IsPlaying() -> boolean
```

**Gives** boolean

**Called by** 2 functions of the game's Blueprints, in `CharaBase`, `CharaBaseLight`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### Load

Loads the animations of the character's table.

```lua
Load()
```

**Called by** 2 functions of the game's Blueprints, in `CharaBase`, `CharaBaseLight`.

*Read in its code. From the game's own Blueprints that use it.*

### Play

Plays a movement after those that wait.

```lua
Play(MotionID: E_CHARA_MOTION_ID, PlayRate: number, BlendTimeOverride: number, StartOffsetTime: number)
```

| Takes | Type | |
| --- | --- | --- |
| `MotionID` | [E_CHARA_MOTION_ID](../enums.md#e_chara_motion_id) | the movement |
| `PlayRate` | number | how fast; 1 is normal |
| `BlendTimeOverride` | number | seconds of the change; below 0 for the usual |
| `StartOffsetTime` | number | seconds to skip at its start |

**Called by** 7 functions of the game's Blueprints, in `CharaBase`, `CharaBaseLight`, `Dev152`, `Dev152_Simple`.

*From the game's own Blueprints that use it.*

### PlayExternalReference

Plays an animation that is not in the character's table.

```lua
PlayExternalReference(Motion: CharaMotion, PlayRate: number, StartOffsetTime: number)
```

| Takes | Type | |
| --- | --- | --- |
| `Motion` | [CharaMotion](../structs.md#charamotion) | the animation |
| `PlayRate` | number | how fast; 1 is normal |
| `StartOffsetTime` | number | seconds to skip at its start |

**Called by** 5 functions of the game's Blueprints, in `CharaBase`, `CharaBaseLight`.

*Read in its code. From the game's own Blueprints that use it.*

### PlayExternalReferenceWithDuration

The same for a given time.

```lua
PlayExternalReferenceWithDuration(Motion: CharaMotion, PlayRate: number, StartOffsetTime: number, Duration: number, PlayRateRough: number, BlendTimeOverride: number)
```

| Takes | Type | |
| --- | --- | --- |
| `Motion` | [CharaMotion](../structs.md#charamotion) | the animation |
| `PlayRate` | number | how fast; 1 is normal |
| `StartOffsetTime` | number | seconds to skip at its start |
| `Duration` | number | seconds; below 0 for as long as it takes |
| `PlayRateRough` | number | how fast; the time stays as given |
| `BlendTimeOverride` | number | seconds of the change; below 0 for the usual |

**Called by** no Blueprint of the game.

*Read in its code.*

### PlayWithDuration

Plays a movement for a given time.

```lua
PlayWithDuration(MotionID: E_CHARA_MOTION_ID, Duration: number, PlayRateRough: number, BlendTimeOverride: number, StartOffsetTime: number)
```

| Takes | Type | |
| --- | --- | --- |
| `MotionID` | [E_CHARA_MOTION_ID](../enums.md#e_chara_motion_id) | the movement |
| `Duration` | number | seconds; below 0 for as long as it takes |
| `PlayRateRough` | number | how fast; the time stays as given |
| `BlendTimeOverride` | number | seconds of the change; below 0 for the usual |
| `StartOffsetTime` | number | seconds to skip at its start |

**Called by** 7 functions of the game's Blueprints, in `CharaBase`, `CharaBaseLight`, `Dev152`, `Dev152_Simple`.

*Read in its code. From the game's own Blueprints that use it.*

### SetPlayRate

Sets how fast everything plays.

```lua
SetPlayRate(PlayRate: number)
```

| Takes | Type | |
| --- | --- | --- |
| `PlayRate` | number | how fast; 1 is normal |

**Called by** 4 functions of the game's Blueprints, in `CharaBase`, `BP_EventBase`, `MapSymbolBaseCompornent`.

*Read in its code. From the game's own Blueprints that use it.*

### Stop

Stops at once and forgets what waits.

```lua
Stop()
```

**Called by** 4 functions of the game's Blueprints, in `CharaBase`, `CharaBaseLight`.

*Read in its code. From the game's own Blueprints that use it.*

### Update

Moves everything on.

```lua
Update(DeltaTime: number, AnimInstance: AnimInstance) -> OutputPlayingMotions: list of E_CHARA_MOTION_ID
```

| Takes | Type | |
| --- | --- | --- |
| `DeltaTime` | number | seconds since the last picture |
| `AnimInstance` | AnimInstance | the figure's animation |

**Gives** the movements that play now

**Called by** 3 functions of the game's Blueprints, in `CharaBase`, `CharaBaseLight`, `BP_EventBase`.

*Read in its code. From the game's own Blueprints that use it.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `MotionTable` | CharaMotionTable | the character's movements, a `CharaMotionTable` | `BattleSkillActionBase`, `BP_CharaChanger_Camp2`, `BP_CMV_Ctrl`, `BPC_CharaFollower_Flying` and 21 more |
| `MotionBlendTable` | CharaMotionOverrideBlendTimeTable | how fast one movement goes over into another | `CharaBase`, `Dev451`, `Dev626`, `Dev626_ChildBase` and 1 more |
| `MotionBlendTable_Append` | CharaMotionOverrideBlendTimeTable | more of these, which count first | `atk_392`, `CharaBase` |
| `MotionTableAssetID` | CharaMotionTable | the table to load, if it is not there yet |  |
| `SlotName` | name | the slot of the animation Blueprint that plays the movement |  |
| `OnCharaMotionPlayerLoadCompleted` | function | called when the table is loaded |  |
| `Montage` | AnimMontage | what plays now |  |
