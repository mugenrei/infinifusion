# A figure in the world

`/Script/Project.CustomPawn`, a kind of `Pawn`.

What the player's figures and the demons of the map have in common.

| Function | What it does |
| --- | --- |
| [`CallMapEventOnReadyDelegate`](#callmapeventonreadydelegate) | Tells the one who waits that it is ready. |
| [`CheckMagatsuhiDevil`](#checkmagatsuhidevil) | The Blueprint answers whether it is a demon with Magatsuhi. |
| [`CheckPlayAnimNotifyDevilVoice`](#checkplayanimnotifydevilvoice) | The Blueprint answers whether it may make a sound now. |
| [`ForceEnableMovementInput`](#forceenablemovementinput) | Lets the player steer for a moment although an animation plays. |
| [`GetCharaParam`](#getcharaparam) | The Blueprint gives the part with its settings. |
| [`GetGravityZ`](#getgravityz) | Gives how strongly it falls. |
| [`IsForceEnabledMovementInput`](#isforceenabledmovementinput) | Tells whether walking is allowed that way. |
| [`IsForceEnabledRotateInput`](#isforceenabledrotateinput) | Tells whether turning is allowed that way. |
| [`IsMovingOnGround`](#ismovingonground) | Tells whether it stands or walks on the ground. |
| [`IsRootMotionPlaying`](#isrootmotionplaying) | Tells whether an animation moves the figure. |
| [`OnPrepareMapEvent`](#onpreparemapevent) | The Blueprint makes it ready. |
| [`PrepareMapEvent`](#preparemapevent) | Makes the figure ready for a scene and tells you when it is. |
| [`ResetForceEnableMovementInput`](#resetforceenablemovementinput) | Ends that. |
| [`SpawnTrailEmitter`](#spawntrailemitter) | Draws a trail behind a blade. |

### CallMapEventOnReadyDelegate

Tells the one who waits that it is ready.

```lua
CallMapEventOnReadyDelegate()
```

**Called by** 1 function of the game's Blueprints, in `PlayerBase`.

*Read in its code. From the game's own Blueprints that use it.*

### CheckMagatsuhiDevil

The Blueprint answers whether it is a demon with Magatsuhi.

```lua
CheckMagatsuhiDevil() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### CheckPlayAnimNotifyDevilVoice

The Blueprint answers whether it may make a sound now.

```lua
CheckPlayAnimNotifyDevilVoice(DevilVoiceType: EDevilVoiceType) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `DevilVoiceType` | [EDevilVoiceType](../enums.md#edevilvoicetype) | which sound |

**Gives** boolean

**Called by** 4 functions of the game's Blueprints, in `AnimNotify_DevilSkillVoice`, `AnimNotify_DevilVoice`, `DevilBase`, `DevilBaseLight`.

*Only from its name and types: a guess.*

### ForceEnableMovementInput

Lets the player steer for a moment although an animation plays.

```lua
ForceEnableMovementInput(Time: number, bMovement: boolean, bRotate: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `Time` | number | seconds |
| `bMovement` | boolean | true for walking |
| `bRotate` | boolean | true for turning |

**Called by** 1 function of the game's Blueprints, in `PlayerBase`.

*Read in its code. From the game's own Blueprints that use it.*

### GetCharaParam

The Blueprint gives the part with its settings.

```lua
GetCharaParam() -> CharaParamComponent
```

**Gives** CharaParamComponent

**Called by** no Blueprint of the game.

*Only from its name and types: a guess. Seen in the running game.*

### GetGravityZ

Gives how strongly it falls.

```lua
GetGravityZ() -> number
```

**Gives** number

**Called by** 2 functions of the game's Blueprints, in `CharaBase`, `CharaBaseLight`.

*Only from its name and types: a guess. Seen in the running game.*

### IsForceEnabledMovementInput

Tells whether walking is allowed that way.

```lua
IsForceEnabledMovementInput() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### IsForceEnabledRotateInput

Tells whether turning is allowed that way.

```lua
IsForceEnabledRotateInput() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### IsMovingOnGround

Tells whether it stands or walks on the ground.

```lua
IsMovingOnGround() -> boolean
```

**Gives** boolean

**Called by** 36 functions of the game's Blueprints, among them `CharaBase`, `CharaBaseLight`, `MM_M035_E0824`, `MM_M036_E0659_hit`.

*Only from its name and types: a guess. Seen in the running game.*

### IsRootMotionPlaying

Tells whether an animation moves the figure.

```lua
IsRootMotionPlaying() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `PlayerBase`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### OnPrepareMapEvent

The Blueprint makes it ready.

```lua
OnPrepareMapEvent()
```

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### PrepareMapEvent

Makes the figure ready for a scene and tells you when it is.

```lua
PrepareMapEvent(OnReady: function)
```

| Takes | Type | |
| --- | --- | --- |
| `OnReady` | function | runs then |

**Called by** 1 function of the game's Blueprints, in `MEH_NextEventStart_Walk`.

*Read in its code. From the game's own Blueprints that use it.*

### ResetForceEnableMovementInput

Ends that.

```lua
ResetForceEnableMovementInput()
```

**Called by** 3 functions of the game's Blueprints, in `Pla603`, `Pla630`, `BP_DG_RotateSwitch`.

*Read in its code. From the game's own Blueprints that use it.*

### SpawnTrailEmitter

Draws a trail behind a blade.

```lua
SpawnTrailEmitter(EmitterTemplate: ParticleSystem, FirstSocketName: name, SecondSocketName: name, WidthMode: ETrailWidthMode, Width: number) -> ParticleSystemComponent
```

| Takes | Type | |
| --- | --- | --- |
| `EmitterTemplate` | ParticleSystem | the effect |
| `FirstSocketName` | name | where one edge is on the figure |
| `SecondSocketName` | name | where the other edge is |
| `WidthMode` | [ETrailWidthMode](../engine/values.md#etrailwidthmode) | what the width is measured from |
| `Width` | number | how wide |

**Gives** ParticleSystemComponent

**Called by** 3 functions of the game's Blueprints, in `Pla603`, `Pla630`, `Pla901`.

*Read in its code. From the game's own Blueprints that use it.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `Mesh` | SkeletalMeshComponent | the body | `BattleActionTask`, `BattleCamActorFactory`, `BattleCharAction`, `BattleEventBase` and 168 more |
| `CapsuleComponent` | CapsuleComponent | the capsule it collides with | `BattleActionTask`, `BattleCamActorFactory`, `BattleCharAction`, `BattleMain` and 18 more |
| `bAbsoluteViewRotation` | boolean | whether it looks where the camera looks |  |
| `OnTransformUpdated` | function | called after it moved | `CharaBase`, `CharaBaseLight` |
| `bIgnoreMovementInputByNotifyState` | boolean | whether an animation keeps the player from steering it |  |
| `CharacterId` | integer | the number of the figure: 601 the human, 602 the human with their bag, 603 the Nahobino | `BattleSkillActionBase` |
| `bEnableRootMotion` | boolean | whether animations can move it | `Pla630`, `Pla901` |
| `bIgnoreRootMotionRotationXY` | boolean | whether they cannot tilt it |  |
| `bIgnoreRootMotionTransient` | boolean | whether they cannot move it just now |  |
| `VoiceCueSheet` | SoundAtomCueSheet | its voice |  |
| `SymbolComponent` | MapSymbolComponentCPP | how it behaves as a demon on the map | `AnimNotifyState_MapSymbolEndInhale`, `AnimNotifyState_MapSymbolStartInhale`, `BP_ChainEncountRangeDebug`, `BP_EncountArea_GiveUp` and 24 more |
| `IsNahobino` | boolean | whether it is the Nahobino |  |
