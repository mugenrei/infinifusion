# Events and endings

`smtvv.event_functions`, the game's `EventFunctionLibrary`.

What the story's scenes use: how the game was started, the alignment, endings, forced party members, the scenes' sequences and sounds.

| Function | What it does |
| --- | --- |
| [`AddClearRound`](#addclearround) | Counts one more time the game was finished, up to 99. |
| [`AddEventTrack_PlaySE`](#addeventtrack_playse) | A help for the makers; it does nothing in the retail game. |
| [`AllBinding`](#allbinding) | Puts an object into every running sequence in the place a name stands for. |
| [`ChangeAtomOnly2DSound`](#changeatomonly2dsound) | Lets a sound come from everywhere, or from where its object is. |
| [`CheckActorBegunPlay`](#checkactorbegunplay) | Tells whether an object has started to take part in the game. |
| [`CheckAllSequenceActorLoaded`](#checkallsequenceactorloaded) | Tells whether all objects a scene moves are loaded. |
| [`CheckAogamiUtsusemiTalkIcon`](#checkaogamiutsusemitalkicon) | Shows or hides the sign over the one who gives Aogami Essences. |
| [`CheckClass`](#checkclass) | Tells whether an object is of a class or one made from it. |
| [`CheckEventActive_E0170`](#checkeventactive_e0170) | Tells whether a point is in the middle of the screen, 0.3 to 0.7 both ways. Made for the scene E0170. |
| [`CheckEventEmitterRate`](#checkeventemitterrate) | Gives a playing speed back as it is. |
| [`CheckEventScope_E0170`](#checkeventscope_e0170) | Tells whether a point is inside a rectangle. Made for the scene E0170. |
| [`CheckNoTap_E0170`](#checknotap_e0170) | Tells whether a point has moved. Made for the scene E0170. |
| [`CheckPostProcessSettings`](#checkpostprocesssettings) | Copies the look of a picture and does nothing with it. |
| [`CountAlreadyClearBossRush_ChallengeMode`](#countalreadyclearbossrush_challengemode) | Counts the set flags of a list; the game gives the flags for a win in Challenge Mode. |
| [`CountAlreadyClearBossRush_OriginalMode`](#countalreadyclearbossrush_originalmode) | Counts the battles of a list that were won in the standard mode of the virtual trainer, in this game or a Godborn one. |
| [`EndPlay`](#endplay) | Ends a scene's sequence. |
| [`EntryBibleShiseijoTao`](#entrybibleshiseijotao) | Writes Tao into the Compendium as they are. |
| [`EntryNkmForce`](#entrynkmforce) | Puts a demon into the party and into the battle, whether there is room or not. Guests of the story come this way. |
| [`EntryNkmForceParty`](#entrynkmforceparty) | Puts several demons into the battle at once and takes the others out. |
| [`EventCameraPlayShake`](#eventcameraplayshake) | Lets the camera shake in a scene. |
| [`EventCameraStopShake`](#eventcamerastopshake) | Ends a shaking of the camera. |
| [`EventScreenshot`](#eventscreenshot) | A help for the makers: writes a picture of the scene to a file. |
| [`GetActorsFromLevel`](#getactorsfromlevel) | Lists the objects of a level that was loaded. |
| [`GetActorsThisLevel`](#getactorsthislevel) | Lists the objects of the level an object belongs to. |
| [`GetAlignmentBias`](#getalignmentbias) | Tells which alignment the player's answers tend to, by the rules of the running route. |
| [`GetAlignmentBias_New`](#getalignmentbias_new) | Tells which alignment the player's answers tend to, by the rules of the Canon of Vengeance. |
| [`GetAlignmentBias_Old`](#getalignmentbias_old) | Tells which alignment the player's answers tend to, by the rules of the Canon of Creation. |
| [`GetAnimConv`](#getanimconv) | Finds the motion with a name that goes from one pose to another in a scene's sequence. |
| [`GetAnimSequence`](#getanimsequence) | Finds a motion in a scene's sequence. |
| [`GetAutoRead`](#getautoread) | Tells whether messages go on by themselves (Auto-Advance). |
| [`GetBindingID`](#getbindingid) | Finds the place in a scene's sequence that a name stands for. |
| [`GetClearRound`](#getclearround) | Tells how often the game was finished before this one. |
| [`GetCurve`](#getcurve) | Counts from 0 to 1 in a number of seconds, softly. Every caller shares one count. |
| [`GetCurveLoop`](#getcurveloop) | Counts from 0 to 1 and back again and again, softly. Every caller shares one count. |
| [`GetDebugAlignmentFlagPoint`](#getdebugalignmentflagpoint) | Counts the answers that speak for law or for chaos. |
| [`GetECSActorsThisLevel`](#getecsactorsthislevel) | Finds the object that runs the scene in the level an object belongs to. |
| [`GetEventBase`](#geteventbase) | Finds the object that runs the scene in a level that was loaded. |
| [`GetEventCtrl`](#geteventctrl) | Finds the object that controls the scene in a level that was loaded. |
| [`GetEventLevelName`](#geteventlevelname) | A help for the makers: always an empty text in the retail game. |
| [`GetEventMaxFrameTime`](#geteventmaxframetime) | Tells how much time a frame of the scene may stand for at most. |
| [`GetEventText`](#geteventtext) | Gives a text of a message file in the player's language. |
| [`GetEventVoice`](#geteventvoice) | Gives the name of the voice that belongs to a message. |
| [`GetGameStartMode`](#getgamestartmode) | Tells how this game was started: new, Newborn (`RENEWAL`), Reborn (`REINCARNATION`) or Godborn (`CREATION`). |
| [`GetInitCursorPosition`](#getinitcursorposition) | Works out which answer of a question the cursor starts on, by what was asked before. |
| [`GetInitCursorPositionEx`](#getinitcursorpositionex) | Works out which answer of a question the cursor starts on, by what was asked before. |
| [`GetInitCursorPositionIndex`](#getinitcursorpositionindex) | Works out which answer of a question the cursor starts on, by what was asked before. |
| [`GetLevelVisible`](#getlevelvisible) | A help for the makers: always an empty list in the retail game. |
| [`GetLinear`](#getlinear) | Counts from 0 to 1 in a number of seconds, evenly. Every caller shares one count. |
| [`GetLinearLoop`](#getlinearloop) | Counts from 0 to 1 and back again and again, evenly. Every caller shares one count. |
| [`GetMaxFPS`](#getmaxfps) | Tells how many pictures a second the game aims for. |
| [`GetNowAlignment`](#getnowalignment) | Tells the alignment the player ended up with, by the story's flags: neutral, law or chaos. |
| [`GetNowAlignment_NewRouteForce`](#getnowalignment_newrouteforce) | Tells the alignment the Canon of Vengeance goes by: where the answers of the player tend, or else the last choice. |
| [`GetPlayTime`](#getplaytime) | Tells how far a scene's sequence is. |
| [`GetPostProcessSetting`](#getpostprocesssetting) | Mixes the look of the picture with that of a scene's camera. |
| [`GetShippingBuild`](#getshippingbuild) | Always true in the retail game. |
| [`GetSoundData`](#getsounddata) | Finds a sound in a scene's sequence. |
| [`GetSoundDuration`](#getsoundduration) | Always 0 in the retail game. |
| [`GetStrLenEvtDebug`](#getstrlenevtdebug) | A help for the makers: always 0 in the retail game. |
| [`GetVoiceAssetNames`](#getvoiceassetnames) | A help for the makers: always an empty list in the retail game. |
| [`GetVoiceAutoTime`](#getvoiceautotime) | Tells how long a message without a voice stays with Auto-Advance: about a second for 12 letters. |
| [`IsActionCancelTrigger`](#isactioncanceltrigger) | Tells whether the player pressed the Cancel button in this frame. |
| [`IsAlreadyClearBossRush`](#isalreadyclearbossrush) | Tells whether a battle of the virtual trainer was won in the standard mode. A Godborn game counts its own wins. |
| [`IsAlreadyClearBossRushAll_ChallengeMode`](#isalreadyclearbossrushall_challengemode) | Tells whether all flags of a list are set; the game gives the flags for a win in Challenge Mode. |
| [`IsAlreadyClearBossRushAll_OriginalMode`](#isalreadyclearbossrushall_originalmode) | Tells whether all battles of a list were won in the standard mode of the virtual trainer, in this game or a Godborn one. |
| [`IsAlreadyHaveAogamiUtsusemi`](#isalreadyhaveaogamiutsusemi) | Tells whether the player has at least some of the Aogami Essences. |
| [`IsClearAlignment`](#isclearalignment) | Tells whether an ending was reached, in this game or one it goes on from. |
| [`IsCompareClearAlignment`](#iscompareclearalignment) | Tells whether a set of endings holds one. |
| [`IsCreationMode`](#iscreationmode) | Tells whether this is a Godborn game, in which enemies are much stronger. |
| [`IsJpEdition`](#isjpedition) | Tells whether the game's texts are Japanese. |
| [`IsOriginalMovieResolution`](#isoriginalmovieresolution) | Tells whether the picture is at most 2,000 lines high, so that movies are not made larger. On the Switch always. |
| [`IsPlayerHaveSkill`](#isplayerhaveskill) | Tells whether the player has a skill. |
| [`LevelTick`](#leveltick) | Runs one step of the level an object belongs to at once. |
| [`LevelUpWhenCreateEntryNkm`](#levelupwhencreateentrynkm) | In a Godborn game: raises a demon that just joined to the highest level, 99, or 150 with the Miracle Moral Transcendence. Tao and Yoko keep theirs. |
| [`OpenSequenceWindow`](#opensequencewindow) | A help for the makers; it does nothing in the retail game. |
| [`PickUpKeyTime`](#pickupkeytime) | Collects the times of the marks in a scene's sequence. |
| [`PlayFromAtomComponent`](#playfromatomcomponent) | Plays a sound from a time on. |
| [`RestoreAllSequenceActor`](#restoreallsequenceactor) | Gives back all objects a scene moved. |
| [`SearchAnimSequence`](#searchanimsequence) | Finds a loaded motion by its name. |
| [`SetAllActorHidden`](#setallactorhidden) | Hides or shows every object of a level that was loaded. |
| [`SetAllViewportRealtime`](#setallviewportrealtime) | A help for the makers; it does nothing in the retail game. |
| [`SetAutoRead`](#setautoread) | Turns Auto-Advance on or off. |
| [`SetClearAlignment`](#setclearalignment) | Notes that an ending was reached. |
| [`SetEffectLOD`](#seteffectlod) | Sets how detailed a particle effect is drawn. |
| [`SetEventMaxFrameTime`](#seteventmaxframetime) | Sets how much time a frame of the scene may stand for at most. |
| [`SetGameStartMode`](#setgamestartmode) | Sets how this game was started, with the flag that belongs to it. |
| [`SetLightingChannels`](#setlightingchannels) | Chooses which lights reach an object. |
| [`SetNameEntry`](#setnameentry) | Sets the name the player gave the main character. |
| [`SetPlayerDevilBaseParam`](#setplayerdevilbaseparam) | Sets how a demon the player walks as moves. |
| [`SetPlayTime`](#setplaytime) | Goes to a time in a scene's sequence. |
| [`ShiseijyoTaoNoLeaveFlagProc`](#shiseijyotaonoleaveflagproc) | Notes that Tao stays with the player, when the demon is Tao. |
| [`StartPlay`](#startplay) | Starts a scene's sequence. |
| [`TargetBinding`](#targetbinding) | Puts an object into a scene's sequence in the place a name stands for. |
| [`UseEventTemplate`](#useeventtemplate) | A help for the makers; it does nothing in the retail game. |

### AddClearRound

Counts one more time the game was finished, up to 99.

```lua
smtvv.event_functions.AddClearRound()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### AddEventTrack_PlaySE

A help for the makers; it does nothing in the retail game.

```lua
smtvv.event_functions.AddEventTrack_PlaySE(Sequence: LevelSequenceActor)
```

| Takes | Type | |
| --- | --- | --- |
| `Sequence` | LevelSequenceActor | the scene's sequence |

**Called by** 1 function of the game's Blueprints, in `BP_EventBase`.

*Read in its code.*

### AllBinding

Puts an object into every running sequence in the place a name stands for.

```lua
smtvv.event_functions.AllBinding(Name: string, Actor: Actor)
```

| Takes | Type | |
| --- | --- | --- |
| `Name` | string | the name, such as "Dev254" |
| `Actor` | Actor | the object |

**Called by** 6 functions of the game's Blueprints, among them `BP_EventBase`, `LV_E0190`, `LV_E0365`, `LV_E0580`.

*From the game's own Blueprints that use it.*

### ChangeAtomOnly2DSound

Lets a sound come from everywhere, or from where its object is.

```lua
smtvv.event_functions.ChangeAtomOnly2DSound(AtomComponent: AtomComponent, bOnly2DSound: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `AtomComponent` | AtomComponent | the sound's component |
| `bOnly2DSound` | boolean | true for everywhere |

**Called by** 3 functions of the game's Blueprints, in `BP_MovieCtrl`, `LV_E3352`, `LV_E3415`.

*Read in its code. From the game's own Blueprints that use it.*

### CheckActorBegunPlay

Tells whether an object has started to take part in the game.

```lua
smtvv.event_functions.CheckActorBegunPlay(Actor: Actor) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Actor` | Actor |  |

**Gives** boolean

**Called by** 6 functions of the game's Blueprints, among them `BattleEventSystem`, `BP_EventScriptBase`, `BP_SaveLoadCtrl_2`, `BP_UniteTaskUniteEffect`.

*Read in its code. From the game's own Blueprints that use it.*

### CheckAllSequenceActorLoaded

Tells whether all objects a scene moves are loaded.

```lua
smtvv.event_functions.CheckAllSequenceActorLoaded(EventBase: Actor) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `EventBase` | Actor | the object that runs the scene |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `LV_EventUnite2`.

*From the game's own Blueprints that use it.*

### CheckAogamiUtsusemiTalkIcon

Shows or hides the sign over the one who gives Aogami Essences.

```lua
smtvv.event_functions.CheckAogamiUtsusemiTalkIcon()
```

**Called by** 1 function of the game's Blueprints, in `MM_M085_EM2070`.

*Read in its code. From the game's own Blueprints that use it.*

### CheckClass

Tells whether an object is of a class or one made from it.

```lua
smtvv.event_functions.CheckClass(Actor: Actor, ActorClass: class of Actor) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Actor` | Actor |  |
| `ActorClass` | class of Actor | the class |

**Gives** boolean

**Called by** 189 functions of the game's Blueprints, among them `LV_E0008`, `LV_E0009`, `LV_E0031M`, `LV_E0060`.

*From the game's own Blueprints that use it.*

### CheckEventActive_E0170

Tells whether a point is in the middle of the screen, 0.3 to 0.7 both ways. Made for the scene E0170.

```lua
smtvv.event_functions.CheckEventActive_E0170(Pos: Vector2D) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Pos` | [Vector2D](engine/values.md#vector2d) | the point, 0 to 1 both ways |

**Gives** boolean

In the game: `CheckEventActive_E0170({X = 1, Y = 2})` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### CheckEventEmitterRate

Gives a playing speed back as it is.

```lua
smtvv.event_functions.CheckEventEmitterRate(rate: number) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `rate` | number | the speed |

**Gives** number

In the game: `CheckEventEmitterRate(0.5)` gave `0.5` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_EventBase`.

*From the game's own Blueprints that use it. Seen in the running game.*

### CheckEventScope_E0170

Tells whether a point is inside a rectangle. Made for the scene E0170.

```lua
smtvv.event_functions.CheckEventScope_E0170(Pos: Vector2D, Min: Vector2D, Max: Vector2D) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Pos` | [Vector2D](engine/values.md#vector2d) | the point |
| `Min` | [Vector2D](engine/values.md#vector2d) | the rectangle's lower corner |
| `Max` | [Vector2D](engine/values.md#vector2d) | the rectangle's upper corner |

**Gives** boolean

In the game: `CheckEventScope_E0170({X = 1, Y = 2}, {X = 1, Y = 2}, {X = 1, Y = 2})` gave `true` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### CheckNoTap_E0170

Tells whether a point has moved. Made for the scene E0170.

```lua
smtvv.event_functions.CheckNoTap_E0170(nowX: number, nowY: number, defX: number, defY: number) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `nowX` | number |  |
| `nowY` | number |  |
| `defX` | number |  |
| `defY` | number |  |

**Gives** boolean

In the game: `CheckNoTap_E0170(0.5, 0.5, 0.5, 0.5)` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### CheckPostProcessSettings

Copies the look of a picture and does nothing with it.

```lua
smtvv.event_functions.CheckPostProcessSettings(Setting: PostProcessSettings)
```

| Takes | Type | |
| --- | --- | --- |
| `Setting` | [PostProcessSettings](engine/values.md#postprocesssettings) | the look |

**Called by** no Blueprint of the game.

*Read in its code.*

### CountAlreadyClearBossRush_ChallengeMode

Counts the set flags of a list; the game gives the flags for a win in Challenge Mode.

```lua
smtvv.event_functions.CountAlreadyClearBossRush_ChallengeMode(clearFlags: list of name) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `clearFlags` | list of name | the names of the flags for them |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BPL_EventScript`.

*Read in its code. From the game's own Blueprints that use it.*

### CountAlreadyClearBossRush_OriginalMode

Counts the battles of a list that were won in the standard mode of the virtual trainer, in this game or a Godborn one.

```lua
smtvv.event_functions.CountAlreadyClearBossRush_OriginalMode(encountIDs: list of integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `encountIDs` | list of integer | the battles' numbers |

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BPL_EventScript`.

*Read in its code. From the game's own Blueprints that use it.*

### EndPlay

Ends a scene's sequence.

```lua
smtvv.event_functions.EndPlay(Sequence: LevelSequenceActor)
```

| Takes | Type | |
| --- | --- | --- |
| `Sequence` | LevelSequenceActor | the scene's sequence |

**Called by** 1 function of the game's Blueprints, in `BP_EventBase`.

*From the game's own Blueprints that use it.*

### EntryBibleShiseijoTao

Writes Tao into the Compendium as they are.

```lua
smtvv.event_functions.EntryBibleShiseijoTao() -> boolean
```

**Gives** whether they are in the party

**Called by** 4 functions of the game's Blueprints, in `MM_M016_E0890_Direct`, `MM_M094_E1001`, `MM_M094_E3371_Direct`, `MM_M094_E3401_Direct`.

*Read in its code. From the game's own Blueprints that use it.*

### EntryNkmForce

Puts a demon into the party and into the battle, whether there is room or not. Guests of the story come this way.

```lua
smtvv.event_functions.EntryNkmForce(DevilID: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |

**Called by** 6 functions of the game's Blueprints, among them `MM_M080_E2670_Direct`, `MM_M092_E2190_hit`, `MM_M094_E3401_Direct`, `MM_M0101_E0436_Direct`.

*Read in its code. From the game's own Blueprints that use it.*

### EntryNkmForceParty

Puts several demons into the battle at once and takes the others out.

```lua
smtvv.event_functions.EntryNkmForceParty(devilIDs: list of integer)
```

| Takes | Type | |
| --- | --- | --- |
| `devilIDs` | list of integer | their kinds |

**Called by** 3 functions of the game's Blueprints, in `MM_M087_E2490`, `MM_M061_E2609_Direct`, `LV_E2010`.

*From the game's own Blueprints that use it.*

### EventCameraPlayShake

Lets the camera shake in a scene.

```lua
smtvv.event_functions.EventCameraPlayShake(Controller: CustomPlayerController, ShakeClass: class of MatineeCameraShake, Scale: number, PlaySpace: ECameraShakePlaySpace, UserPlaySpaceRot: Rotator) -> MatineeCameraShake
```

| Takes | Type | |
| --- | --- | --- |
| `Controller` | CustomPlayerController | the player's controller |
| `ShakeClass` | class of MatineeCameraShake | how it shakes |
| `Scale` | number | how strongly, 1 for as it was made |
| `PlaySpace` | [ECameraShakePlaySpace](engine/values.md#ecamerashakeplayspace) | which way the shaking goes by |
| `UserPlaySpaceRot` | [Rotator](engine/values.md#rotator) |  |

**Gives** MatineeCameraShake

**Called by** 3 functions of the game's Blueprints, in `BP_EventBase`, `BP_EventAreaActor`, `BP_EventScript`.

*From the game's own Blueprints that use it.*

### EventCameraStopShake

Ends a shaking of the camera.

```lua
smtvv.event_functions.EventCameraStopShake(Controller: CustomPlayerController, inst: MatineeCameraShake, bImmediately: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `Controller` | CustomPlayerController | the player's controller |
| `inst` | MatineeCameraShake | what `EventCameraPlayShake` gave |
| `bImmediately` | boolean | true ends it at once, false lets it fade |

**Called by** 3 functions of the game's Blueprints, in `BP_EventBase`, `BP_EventAreaActor`, `BP_EventScript`.

*Read in its code. From the game's own Blueprints that use it.*

### EventScreenshot

A help for the makers: writes a picture of the scene to a file.

```lua
smtvv.event_functions.EventScreenshot(Directory: string, fileIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `Directory` | string | the folder |
| `fileIndex` | integer | the file's number |

**Called by** 6 functions of the game's Blueprints, among them `LV_E0008`, `LV_E0009`, `LV_E0251`, `LV_E2720`.

*From the game's own Blueprints that use it.*

### GetActorsFromLevel

Lists the objects of a level that was loaded.

```lua
smtvv.event_functions.GetActorsFromLevel(levelstr: LevelStreaming) -> list of Actor
```

| Takes | Type | |
| --- | --- | --- |
| `levelstr` | LevelStreaming | the level |

**Gives** list of Actor

**Called by** 4 functions of the game's Blueprints, in `MapCommonCtrl`, `BPC_OptionFieldBrightnessCtrl`, `BP_DG_ToMove`, `BP_DG_ToStop`.

*From the game's own Blueprints that use it.*

### GetActorsThisLevel

Lists the objects of the level an object belongs to.

```lua
smtvv.event_functions.GetActorsThisLevel(Actor: Actor) -> list of Actor
```

| Takes | Type | |
| --- | --- | --- |
| `Actor` | Actor | any object of that level |

**Gives** list of Actor

**Called by** 198 functions of the game's Blueprints, among them `BP_EventBase`, `BP_EventScriptArea`, `BPL_DG_Util`, `LV_E0008`.

*From the game's own Blueprints that use it.*

### GetAlignmentBias

Tells which alignment the player's answers tend to, by the rules of the running route.

```lua
smtvv.event_functions.GetAlignmentBias() -> E_ALIGNMENT
```

**Gives** [E_ALIGNMENT](enums.md#e_alignment)

In the game: `GetAlignmentBias()` gave `"E_ALIGNMENT_NEUTRAL"` on the map and in a battle

**Called by** 4 functions of the game's Blueprints, in `BP_DebugEventAlignmentOutput`, `MM_M016_E0890_Direct`, `MM_M016_EM1480`, `MM_M016_EM1490`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetAlignmentBias_New

Tells which alignment the player's answers tend to, by the rules of the Canon of Vengeance.

```lua
smtvv.event_functions.GetAlignmentBias_New() -> E_ALIGNMENT
```

**Gives** [E_ALIGNMENT](enums.md#e_alignment)

In the game: `GetAlignmentBias_New()` gave `"E_ALIGNMENT_NEUTRAL"` on the map and in a battle

**Called by** 5 functions of the game's Blueprints, among them `BP_JakyoEvent`, `MM_M016_EM1480`, `MM_M016_EM1490`, `MM_M016_EM1500`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetAlignmentBias_Old

Tells which alignment the player's answers tend to, by the rules of the Canon of Creation.

```lua
smtvv.event_functions.GetAlignmentBias_Old() -> E_ALIGNMENT
```

**Gives** [E_ALIGNMENT](enums.md#e_alignment)

In the game: `GetAlignmentBias_Old()` gave `"E_ALIGNMENT_NEUTRAL"` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetAnimConv

Finds the motion with a name that goes from one pose to another in a scene's sequence.

```lua
smtvv.event_functions.GetAnimConv(Sequence: LevelSequenceActor, Tag: string, animName: string) -> AnimSequenceBase
```

| Takes | Type | |
| --- | --- | --- |
| `Sequence` | LevelSequenceActor | the scene's sequence |
| `Tag` | string | whose motion |
| `animName` | string | the motion's name |

**Gives** AnimSequenceBase

**Called by** 3 functions of the game's Blueprints, in `BP_EventBase`.

*From the game's own Blueprints that use it.*

### GetAnimSequence

Finds a motion in a scene's sequence.

```lua
smtvv.event_functions.GetAnimSequence(Sequence: LevelSequenceActor, Tag: string) -> AnimSequenceBase
```

| Takes | Type | |
| --- | --- | --- |
| `Sequence` | LevelSequenceActor | the scene's sequence |
| `Tag` | string | whose motion |

**Gives** AnimSequenceBase

**Called by** no Blueprint of the game.

*Read in its code.*

### GetAutoRead

Tells whether messages go on by themselves (Auto-Advance).

```lua
smtvv.event_functions.GetAutoRead() -> boolean
```

**Gives** boolean

In the game: `GetAutoRead()` gave `false` on the map and in a battle

**Called by** 12 functions of the game's Blueprints, among them `BP_TalkCtrl`, `BP_EventScript`, `MM_M030_AddVirtualTrainer`, `MM_M030_EM2180`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetBindingID

Finds the place in a scene's sequence that a name stands for.

```lua
smtvv.event_functions.GetBindingID(Sequence: LevelSequenceActor, Name: string) -> MovieSceneObjectBindingID
```

| Takes | Type | |
| --- | --- | --- |
| `Sequence` | LevelSequenceActor | the scene's sequence |
| `Name` | string | the name, such as "Camera_EM2481" |

**Gives** [MovieSceneObjectBindingID](engine/values.md#moviesceneobjectbindingid)

**Called by** 229 functions of the game's Blueprints, among them `MM_M035_E3220`, `MM_M036_E0670`, `MM_M038_E2910`, `MM_M038_E2912`.

*From the game's own Blueprints that use it.*

### GetClearRound

Tells how often the game was finished before this one.

```lua
smtvv.event_functions.GetClearRound() -> integer
```

**Gives** integer

In the game: `GetClearRound()` gave `2` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetCurve

Counts from 0 to 1 in a number of seconds, softly. Every caller shares one count.

```lua
smtvv.event_functions.GetCurve(DeltaTime: number, Init: boolean, EndSeconds: number) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `DeltaTime` | number | the seconds since the last time |
| `Init` | boolean | true starts it again |
| `EndSeconds` | number | how long it takes |

**Gives** number

In the game: `GetCurve(0.5, false, 0.5)` gave `0.707107` on the map and in a battle

**Called by** 4 functions of the game's Blueprints, in `BP_EventBase`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetCurveLoop

Counts from 0 to 1 and back again and again, softly. Every caller shares one count.

```lua
smtvv.event_functions.GetCurveLoop(DeltaTime: number, Init: boolean, LoopSeconds: number) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `DeltaTime` | number | the seconds since the last time |
| `Init` | boolean | true starts it again |
| `LoopSeconds` | number | how long there and back takes |

**Gives** number

In the game: `GetCurveLoop(0.5, false, 0.5)` gave `1` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetDebugAlignmentFlagPoint

Counts the answers that speak for law or for chaos.

```lua
smtvv.event_functions.GetDebugAlignmentFlagPoint(isLaw: boolean) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `isLaw` | boolean | true for law, false for chaos |

**Gives** integer

In the game: `GetDebugAlignmentFlagPoint(false)` gave `0` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `BP_DebugEventDrawAlignmentInfo`, `LV_E3330`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetECSActorsThisLevel

Finds the object that runs the scene in the level an object belongs to.

```lua
smtvv.event_functions.GetECSActorsThisLevel(Actor: Actor) -> Actor
```

| Takes | Type | |
| --- | --- | --- |
| `Actor` | Actor | any object of that level |

**Gives** Actor

**Called by** 1 function of the game's Blueprints, in `BP_EventBase`.

*From the game's own Blueprints that use it.*

### GetEventBase

Finds the object that runs the scene in a level that was loaded.

```lua
smtvv.event_functions.GetEventBase(levelstr: LevelStreaming) -> Actor
```

| Takes | Type | |
| --- | --- | --- |
| `levelstr` | LevelStreaming | the level |

**Gives** Actor

**Called by** 4 functions of the game's Blueprints, in `BattleEventSystem`, `MapCommonCtrl`, `BP_UniteTaskUniteEffect`, `LV_EventUnite`.

*From the game's own Blueprints that use it.*

### GetEventCtrl

Finds the object that controls the scene in a level that was loaded.

```lua
smtvv.event_functions.GetEventCtrl(levelstr: LevelStreaming) -> Actor
```

| Takes | Type | |
| --- | --- | --- |
| `levelstr` | LevelStreaming | the level |

**Gives** Actor

**Called by** no Blueprint of the game.

*Read in its code.*

### GetEventLevelName

A help for the makers: always an empty text in the retail game.

```lua
smtvv.event_functions.GetEventLevelName() -> string
```

**Gives** string

In the game: `GetEventLevelName()` gave `""` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetEventMaxFrameTime

Tells how much time a frame of the scene may stand for at most.

```lua
smtvv.event_functions.GetEventMaxFrameTime(Actor: Actor) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `Actor` | Actor |  |

**Gives** number

**Called by** 1 function of the game's Blueprints, in `LV_E0215`.

*From the game's own Blueprints that use it.*

### GetEventText

Gives a text of a message file in the player's language.

```lua
smtvv.event_functions.GetEventText(Asset: ScriptMessageAsset, ID: integer) -> text, line: integer
```

| Takes | Type | |
| --- | --- | --- |
| `Asset` | ScriptMessageAsset | the message file, a `ScriptMessageAsset` |
| `ID` | integer | the message's number in it |

**Gives** the text, and how many lines it has

**Called by** 1 function of the game's Blueprints, in `BP_EventBase`.

*Read in its code. From the game's own Blueprints that use it.*

### GetEventVoice

Gives the name of the voice that belongs to a message.

```lua
smtvv.event_functions.GetEventVoice(Asset: ScriptMessageAsset, ID: integer) -> string
```

| Takes | Type | |
| --- | --- | --- |
| `Asset` | ScriptMessageAsset | the message file, a `ScriptMessageAsset` |
| `ID` | integer | the message's number in it |

**Gives** string

**Called by** no Blueprint of the game.

*Read in its code.*

### GetGameStartMode

Tells how this game was started: new, Newborn (`RENEWAL`), Reborn (`REINCARNATION`) or Godborn (`CREATION`).

```lua
smtvv.event_functions.GetGameStartMode() -> E_GAME_START_MODE
```

**Gives** [E_GAME_START_MODE](enums.md#e_game_start_mode)

In the game: `GetGameStartMode()` gave `"E_GAME_START_MODE_CREATION"` on the map and in a battle

**Called by** 3 functions of the game's Blueprints, in `EB0010_01`, `BP_GardenManager`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetInitCursorPosition

Works out which answer of a question the cursor starts on, by what was asked before.

```lua
smtvv.event_functions.GetInitCursorPosition(history: list of name, select1: name, select2: name, select3: name) -> list of boolean, Position: integer, Finish: boolean
```

| Takes | Type | |
| --- | --- | --- |
| `history` | list of name | the answers already given |
| `select1` | name |  |
| `select2` | name |  |
| `select3` | name |  |

**Gives** list of boolean, `Position` (integer), `Finish` (boolean)

**Called by** no Blueprint of the game.

*Read in its code.*

### GetInitCursorPositionEx

Works out which answer of a question the cursor starts on, by what was asked before.

```lua
smtvv.event_functions.GetInitCursorPositionEx(history: list of name, select: list of name) -> list of boolean, Position: integer, Finish: boolean
```

| Takes | Type | |
| --- | --- | --- |
| `history` | list of name | the answers already given |
| `select` | list of name | the answers to choose from |

**Gives** for each answer whether it is new, the cursor's place, and whether all were given

**Called by** 8 functions of the game's Blueprints, among them `MM_M085_E0730`, `MM_M085_E2660`, `MM_M085_E2955`, `MM_M060_EM2480`.

*From the game's own Blueprints that use it.*

### GetInitCursorPositionIndex

Works out which answer of a question the cursor starts on, by what was asked before.

```lua
smtvv.event_functions.GetInitCursorPositionIndex(history: list of integer, selIndex1: integer, selIndex2: integer, selIndex3: integer) -> list of boolean, Position: integer, Finish: boolean
```

| Takes | Type | |
| --- | --- | --- |
| `history` | list of integer | the answers already given |
| `selIndex1` | integer |  |
| `selIndex2` | integer |  |
| `selIndex3` | integer |  |

**Gives** for each answer whether it is new, the cursor's place, and whether all were given

In the game: `GetInitCursorPositionIndex({1, 2}, 1, 1, 1)` gave `{true, true, true}, -1, true` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_EventScript`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetLevelVisible

A help for the makers: always an empty list in the retail game.

```lua
smtvv.event_functions.GetLevelVisible(IsVisible: boolean) -> list of string
```

| Takes | Type | |
| --- | --- | --- |
| `IsVisible` | boolean | not used |

**Gives** list of string

In the game: `GetLevelVisible(false)` gave `{}` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetLinear

Counts from 0 to 1 in a number of seconds, evenly. Every caller shares one count.

```lua
smtvv.event_functions.GetLinear(DeltaTime: number, Init: boolean, EndSeconds: number) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `DeltaTime` | number | the seconds since the last time |
| `Init` | boolean | true starts it again |
| `EndSeconds` | number | how long it takes |

**Gives** number

In the game: `GetLinear(0.5, false, 0.5)` gave `0.5` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetLinearLoop

Counts from 0 to 1 and back again and again, evenly. Every caller shares one count.

```lua
smtvv.event_functions.GetLinearLoop(DeltaTime: number, Init: boolean, LoopSeconds: number) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `DeltaTime` | number | the seconds since the last time |
| `Init` | boolean | true starts it again |
| `LoopSeconds` | number | how long there and back takes |

**Gives** number

In the game: `GetLinearLoop(0.5, false, 0.5)` gave `1` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetMaxFPS

Tells how many pictures a second the game aims for.

```lua
smtvv.event_functions.GetMaxFPS() -> number
```

**Gives** number

In the game: `GetMaxFPS()` gave `60` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_EventBase`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetNowAlignment

Tells the alignment the player ended up with, by the story's flags: neutral, law or chaos.

```lua
smtvv.event_functions.GetNowAlignment() -> E_ALIGNMENT
```

**Gives** [E_ALIGNMENT](enums.md#e_alignment)

In the game: `GetNowAlignment()` gave `"E_ALIGNMENT_NEUTRAL"` on the map and in a battle

**Called by** 12 functions of the game's Blueprints, among them `BP_DebugEventAlignmentOutput`, `BP_JakyoEvent`, `MM_M016_EM1480`, `MM_M016_EM1490`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetNowAlignment_NewRouteForce

Tells the alignment the Canon of Vengeance goes by: where the answers of the player tend, or else the last choice.

```lua
smtvv.event_functions.GetNowAlignment_NewRouteForce() -> E_ALIGNMENT
```

**Gives** [E_ALIGNMENT](enums.md#e_alignment)

In the game: `GetNowAlignment_NewRouteForce()` gave `"E_ALIGNMENT_CHAOS"` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetPlayTime

Tells how far a scene's sequence is.

```lua
smtvv.event_functions.GetPlayTime(Sequence: LevelSequenceActor) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `Sequence` | LevelSequenceActor | the scene's sequence |

**Gives** the seconds

**Called by** 11 functions of the game's Blueprints, in `BP_EventBase`, `LV_EventUnite2`.

*From the game's own Blueprints that use it.*

### GetPostProcessSetting

Mixes the look of the picture with that of a scene's camera.

```lua
smtvv.event_functions.GetPostProcessSetting(Setting: PostProcessSettings, Camera: CineCameraComponent) -> PostProcessSettings
```

| Takes | Type | |
| --- | --- | --- |
| `Setting` | [PostProcessSettings](engine/values.md#postprocesssettings) | the look |
| `Camera` | CineCameraComponent | the scene's camera |

**Gives** [PostProcessSettings](engine/values.md#postprocesssettings)

**Called by** 3 functions of the game's Blueprints, in `BP_EventBase`.

*From the game's own Blueprints that use it.*

### GetShippingBuild

Always true in the retail game.

```lua
smtvv.event_functions.GetShippingBuild() -> boolean
```

**Gives** boolean

In the game: `GetShippingBuild()` gave `true` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetSoundData

Finds a sound in a scene's sequence.

```lua
smtvv.event_functions.GetSoundData(Sequence: LevelSequenceActor, CueName: string) -> SoundAtomCue
```

| Takes | Type | |
| --- | --- | --- |
| `Sequence` | LevelSequenceActor | the scene's sequence |
| `CueName` | string | the sound's name |

**Gives** SoundAtomCue

**Called by** 4 functions of the game's Blueprints, in `BP_EventBase`.

*From the game's own Blueprints that use it.*

### GetSoundDuration

Always 0 in the retail game.

```lua
smtvv.event_functions.GetSoundDuration(Cue: SoundAtomCue) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `Cue` | SoundAtomCue | the sound |

**Gives** number

**Called by** no Blueprint of the game.

*Read in its code.*

### GetStrLenEvtDebug

A help for the makers: always 0 in the retail game.

```lua
smtvv.event_functions.GetStrLenEvtDebug(checkStr: string) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `checkStr` | string | not used |

**Gives** integer

In the game: `GetStrLenEvtDebug("test")` gave `0` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BP_EventBase`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetVoiceAssetNames

A help for the makers: always an empty list in the retail game.

```lua
smtvv.event_functions.GetVoiceAssetNames(Filter: string) -> list of string
```

| Takes | Type | |
| --- | --- | --- |
| `Filter` | string | not used |

**Gives** list of string

In the game: `GetVoiceAssetNames("test")` gave `{}` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetVoiceAutoTime

Tells how long a message without a voice stays with Auto-Advance: about a second for 12 letters.

```lua
smtvv.event_functions.GetVoiceAutoTime(StrLen: integer) -> number
```

| Takes | Type | |
| --- | --- | --- |
| `StrLen` | integer | how many letters it has |

**Gives** the seconds

In the game: `GetVoiceAutoTime(1)` gave `1` on the map and in a battle

**Called by** 10 functions of the game's Blueprints, among them `BP_EventBase`, `BP_EventScript`, `BP_LvUpEvent`, `BP_DifficulitySelectCtrl_2`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### IsActionCancelTrigger

Tells whether the player pressed the Cancel button in this frame.

```lua
smtvv.event_functions.IsActionCancelTrigger() -> boolean
```

**Gives** boolean

In the game: `IsActionCancelTrigger()` gave `false` on the map and in a battle

**Called by** 69 functions of the game's Blueprints, among them `MM_M062_E0380`, `MM_M062_E0386`, `MM_M062_E0390`, `MM_M062_EM003x_EM0121`.

*From the game's own Blueprints that use it. Seen in the running game.*

### IsAlreadyClearBossRush

Tells whether a battle of the virtual trainer was won in the standard mode. A Godborn game counts its own wins.

```lua
smtvv.event_functions.IsAlreadyClearBossRush(encountID: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `encountID` | integer | the battle's number |

**Gives** boolean

In the game: `IsAlreadyClearBossRush(1)` gave `false` on the map and in a battle

**Called by** 3 functions of the game's Blueprints, in `MM_M030_AddVirtualTrainer`, `MM_M030_EM2180`, `MM_M030_EM2260`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### IsAlreadyClearBossRushAll_ChallengeMode

Tells whether all flags of a list are set; the game gives the flags for a win in Challenge Mode.

```lua
smtvv.event_functions.IsAlreadyClearBossRushAll_ChallengeMode(clearFlags: list of name) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `clearFlags` | list of name | the names of the flags for them |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BPL_EventScript`.

*Read in its code. From the game's own Blueprints that use it.*

### IsAlreadyClearBossRushAll_OriginalMode

Tells whether all battles of a list were won in the standard mode of the virtual trainer, in this game or a Godborn one.

```lua
smtvv.event_functions.IsAlreadyClearBossRushAll_OriginalMode(encountIDs: list of integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `encountIDs` | list of integer | the battles' numbers |

**Gives** boolean

In the game: `IsAlreadyClearBossRushAll_OriginalMode({1, 2})` gave `false` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BPL_EventScript`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### IsAlreadyHaveAogamiUtsusemi

Tells whether the player has at least some of the Aogami Essences.

```lua
smtvv.event_functions.IsAlreadyHaveAogamiUtsusemi(Amount: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Amount` | integer | how many |

**Gives** boolean

In the game: `IsAlreadyHaveAogamiUtsusemi(1)` gave `true` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### IsClearAlignment

Tells whether an ending was reached, in this game or one it goes on from.

```lua
smtvv.event_functions.IsClearAlignment(Alignment: E_ALIGNMENT) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Alignment` | [E_ALIGNMENT](enums.md#e_alignment) |  |

**Gives** boolean

In the game: `IsClearAlignment("E_ALIGNMENT_NEUTRAL")` gave `false` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `BP_DebugEventAlignmentOutput`, `BP_EventSave_M096_Direct`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### IsCompareClearAlignment

Tells whether a set of endings holds one.

```lua
smtvv.event_functions.IsCompareClearAlignment(clearAlignment: integer, Alignment: E_ALIGNMENT) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `clearAlignment` | integer | the endings as a number, one bit for each |
| `Alignment` | [E_ALIGNMENT](enums.md#e_alignment) |  |

**Gives** boolean

In the game: `IsCompareClearAlignment(1, "E_ALIGNMENT_NEUTRAL")` gave `true` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `BP_BenefitSelectCtrl`, `WB_SaveSlotItem_2`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### IsCreationMode

Tells whether this is a Godborn game, in which enemies are much stronger.

```lua
smtvv.event_functions.IsCreationMode() -> boolean
```

**Gives** boolean

```lua
if smtvv.event_functions.IsCreationMode() then infinifusion.log("Godborn") end
```

In the game: `IsCreationMode()` gave `true` on the map and in a battle

**Called by** 152 functions of the game's Blueprints, among them `BtlAI_e006`, `BtlAI_e007`, `BtlAI_e008`, `BtlAI_e011`.

*From the game's own Blueprints that use it. Seen in the running game.*

### IsJpEdition

Tells whether the game's texts are Japanese.

```lua
smtvv.event_functions.IsJpEdition() -> boolean
```

**Gives** boolean

In the game: `IsJpEdition()` gave `false` on the map and in a battle

**Called by** 2 functions of the game's Blueprints, in `BP_EventBase`, `WB_CommonHelpWindow`.

*From the game's own Blueprints that use it. Seen in the running game.*

### IsOriginalMovieResolution

Tells whether the picture is at most 2,000 lines high, so that movies are not made larger. On the Switch always.

```lua
smtvv.event_functions.IsOriginalMovieResolution() -> boolean
```

**Gives** boolean

In the game: `IsOriginalMovieResolution()` gave `false` on the map and in a battle

**Called by** 31 functions of the game's Blueprints, among them `EB_GameOver`, `BP_CampTopCamera`, `BP_CharaChanger_Camp2`, `BP_CharaChanger_Heal2`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### IsPlayerHaveSkill

Tells whether the player has a skill.

```lua
smtvv.event_functions.IsPlayerHaveSkill(ID: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the skill's number, as in [the list](../ids/skills.md) |

**Gives** boolean

In the game: `IsPlayerHaveSkill(1)` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### LevelTick

Runs one step of the level an object belongs to at once.

```lua
smtvv.event_functions.LevelTick(Actor: Actor)
```

| Takes | Type | |
| --- | --- | --- |
| `Actor` | Actor |  |

**Called by** 4 functions of the game's Blueprints, in `BP_EventBase`, `LV_E0860`, `LV_E0950`, `LV_E0970`.

*From the game's own Blueprints that use it.*

### LevelUpWhenCreateEntryNkm

In a Godborn game: raises a demon that just joined to the highest level, 99, or 150 with the Miracle Moral Transcendence. Tao and Yoko keep theirs.

```lua
smtvv.event_functions.LevelUpWhenCreateEntryNkm(NkmIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |

**Called by** 32 functions of the game's Blueprints, among them `MM_M016_E0885`, `MM_M016_E0885_Direct`, `MM_M060_E0763`, `MM_M060_E0764`.

*Read in its code. From the game's own Blueprints that use it.*

### OpenSequenceWindow

A help for the makers; it does nothing in the retail game.

```lua
smtvv.event_functions.OpenSequenceWindow(Sequence: LevelSequenceActor)
```

| Takes | Type | |
| --- | --- | --- |
| `Sequence` | LevelSequenceActor | the scene's sequence |

**Called by** 1 function of the game's Blueprints, in `BP_EventBase`.

*Read in its code.*

### PickUpKeyTime

Collects the times of the marks in a scene's sequence.

```lua
smtvv.event_functions.PickUpKeyTime(Sequence: LevelSequenceActor)
```

| Takes | Type | |
| --- | --- | --- |
| `Sequence` | LevelSequenceActor | the scene's sequence |

**Called by** no Blueprint of the game.

*Read in its code.*

### PlayFromAtomComponent

Plays a sound from a time on.

```lua
smtvv.event_functions.PlayFromAtomComponent(AtomComponent: AtomComponent, startTime: number)
```

| Takes | Type | |
| --- | --- | --- |
| `AtomComponent` | AtomComponent | the sound's component |
| `startTime` | number | the seconds |

**Called by** 1 function of the game's Blueprints, in `BP_EventBase`.

*From the game's own Blueprints that use it.*

### RestoreAllSequenceActor

Gives back all objects a scene moved.

```lua
smtvv.event_functions.RestoreAllSequenceActor(EventBase: Actor)
```

| Takes | Type | |
| --- | --- | --- |
| `EventBase` | Actor | the object that runs the scene |

**Called by** 1 function of the game's Blueprints, in `BP_EventBase`.

*From the game's own Blueprints that use it.*

### SearchAnimSequence

Finds a loaded motion by its name.

```lua
smtvv.event_functions.SearchAnimSequence(InName: string) -> AnimSequence
```

| Takes | Type | |
| --- | --- | --- |
| `InName` | string | the motion's name |

**Gives** AnimSequence

**Called by** no Blueprint of the game.

*Read in its code.*

### SetAllActorHidden

Hides or shows every object of a level that was loaded.

```lua
smtvv.event_functions.SetAllActorHidden(levelstr: LevelStreaming, hidden: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `levelstr` | LevelStreaming | the level |
| `hidden` | boolean | true hides them |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetAllViewportRealtime

A help for the makers; it does nothing in the retail game.

```lua
smtvv.event_functions.SetAllViewportRealtime(realtime: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `realtime` | boolean |  |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetAutoRead

Turns Auto-Advance on or off.

```lua
smtvv.event_functions.SetAutoRead(AutoRead: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `AutoRead` | boolean | true for on |

**Called by** 12 functions of the game's Blueprints, among them `BP_TalkCtrl`, `BP_EventScript`, `MM_M030_AddVirtualTrainer`, `MM_M030_EM2180`.

*Read in its code. From the game's own Blueprints that use it.*

### SetClearAlignment

Notes that an ending was reached.

```lua
smtvv.event_functions.SetClearAlignment(Alignment: E_ALIGNMENT)
```

| Takes | Type | |
| --- | --- | --- |
| `Alignment` | [E_ALIGNMENT](enums.md#e_alignment) |  |

**Called by** 6 functions of the game's Blueprints, among them `LV_E0955`, `LV_E0957`, `LV_E0975`, `LV_E1025`.

*Read in its code. From the game's own Blueprints that use it.*

### SetEffectLOD

Sets how detailed a particle effect is drawn.

```lua
smtvv.event_functions.SetEffectLOD(obj: ParticleSystemComponent, LODSetting: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `obj` | ParticleSystemComponent | the effect |
| `LODSetting` | integer | 0 for the most detail |

**Called by** 8 functions of the game's Blueprints, among them `MM_M063_EM2390_Start`, `MM_M063_EM2391`, `MM_M063_EM2392`, `MM_M063_EM2393`.

*From the game's own Blueprints that use it.*

### SetEventMaxFrameTime

Sets how much time a frame of the scene may stand for at most.

```lua
smtvv.event_functions.SetEventMaxFrameTime(Actor: Actor, FrameTime: number)
```

| Takes | Type | |
| --- | --- | --- |
| `Actor` | Actor |  |
| `FrameTime` | number | the seconds |

**Called by** 1 function of the game's Blueprints, in `LV_E0215`.

*From the game's own Blueprints that use it.*

### SetGameStartMode

Sets how this game was started, with the flag that belongs to it.

```lua
smtvv.event_functions.SetGameStartMode(startMode: E_GAME_START_MODE)
```

| Takes | Type | |
| --- | --- | --- |
| `startMode` | [E_GAME_START_MODE](enums.md#e_game_start_mode) |  |

> [!WARNING]
> The enemies of a Godborn game follow it at once.

**Called by** no Blueprint of the game.

*Read in its code.*

### SetLightingChannels

Chooses which lights reach an object.

```lua
smtvv.event_functions.SetLightingChannels(inComponent: PrimitiveComponent, bChannel0: boolean, bChannel1: boolean, bChannel2: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `inComponent` | PrimitiveComponent |  |
| `bChannel0` | boolean | true for the lights of channel 0 |
| `bChannel1` | boolean | true for the lights of channel 1 |
| `bChannel2` | boolean | true for the lights of channel 2 |

**Called by** 2 functions of the game's Blueprints, in `MobBase`, `EventMobBase`.

*Read in its code. From the game's own Blueprints that use it.*

### SetNameEntry

Sets the name the player gave the main character.

```lua
smtvv.event_functions.SetNameEntry(first: string, second: string, bSwitch: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `first` | string | the first part |
| `second` | string | the second part |
| `bSwitch` | boolean | true when the first part is the family name |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetPlayerDevilBaseParam

Sets how a demon the player walks as moves.

```lua
smtvv.event_functions.SetPlayerDevilBaseParam(Comp: PlayerMovementComponent, velMin: number, velMax: number, fallen: number, rotSpeed: number, rotSpeedOnSpot: number, Acceleration: number, Deceleration: number, stepupHeight: number)
```

| Takes | Type | |
| --- | --- | --- |
| `Comp` | PlayerMovementComponent |  |
| `velMin` | number | its slowest speed |
| `velMax` | number | its highest speed |
| `fallen` | number | how it falls |
| `rotSpeed` | number | how fast it turns while walking |
| `rotSpeedOnSpot` | number | how fast it turns while standing |
| `Acceleration` | number | how fast it gets faster |
| `Deceleration` | number | how fast it gets slower |
| `stepupHeight` | number | how high a step it climbs |

**Called by** 6 functions of the game's Blueprints, among them `Pla038`, `Pla059`, `Pla060`, `Pla128`.

*From the game's own Blueprints that use it.*

### SetPlayTime

Goes to a time in a scene's sequence.

```lua
smtvv.event_functions.SetPlayTime(Sequence: LevelSequenceActor, Time: number)
```

| Takes | Type | |
| --- | --- | --- |
| `Sequence` | LevelSequenceActor | the scene's sequence |
| `Time` | number | the seconds |

**Called by** 1 function of the game's Blueprints, in `BP_EventBase`.

*From the game's own Blueprints that use it.*

### ShiseijyoTaoNoLeaveFlagProc

Notes that Tao stays with the player, when the demon is Tao.

```lua
smtvv.event_functions.ShiseijyoTaoNoLeaveFlagProc(DevilID: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the kind of demon, by its number |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### StartPlay

Starts a scene's sequence.

```lua
smtvv.event_functions.StartPlay(Sequence: LevelSequenceActor)
```

| Takes | Type | |
| --- | --- | --- |
| `Sequence` | LevelSequenceActor | the scene's sequence |

**Called by** 1 function of the game's Blueprints, in `BP_EventBase`.

*From the game's own Blueprints that use it.*

### TargetBinding

Puts an object into a scene's sequence in the place a name stands for.

```lua
smtvv.event_functions.TargetBinding(Sequence: LevelSequenceActor, Name: string, Actor: Actor)
```

| Takes | Type | |
| --- | --- | --- |
| `Sequence` | LevelSequenceActor | the scene's sequence |
| `Name` | string | the name, such as "Dev038" |
| `Actor` | Actor | the object |

**Called by** 22 functions of the game's Blueprints, among them `MM_M038_E2915`, `MM_M060_E3010`, `MM_M062_E2271_Direct`, `MM_M062_E2295_Direct`.

*From the game's own Blueprints that use it.*

### UseEventTemplate

A help for the makers; it does nothing in the retail game.

```lua
smtvv.event_functions.UseEventTemplate(Actor: Actor)
```

| Takes | Type | |
| --- | --- | --- |
| `Actor` | Actor |  |

**Called by** 190 functions of the game's Blueprints, among them `LV_E0008`, `LV_E0009`, `LV_E0031M`, `LV_E0060`.

*Read in its code.*
