---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Events and endings
---@class smtvv.event_functions
---@field AddClearRound GameFunction
---@field AddEventTrack_PlaySE GameFunction
---@field AllBinding GameFunction
---@field ChangeAtomOnly2DSound GameFunction
---@field CheckActorBegunPlay GameFunction
---@field CheckAllSequenceActorLoaded GameFunction
---@field CheckAogamiUtsusemiTalkIcon GameFunction
---@field CheckClass GameFunction
---@field CheckEventActive_E0170 GameFunction
---@field CheckEventEmitterRate GameFunction
---@field CheckEventScope_E0170 GameFunction
---@field CheckNoTap_E0170 GameFunction
---@field CheckPostProcessSettings GameFunction
---@field CountAlreadyClearBossRush_ChallengeMode GameFunction
---@field CountAlreadyClearBossRush_OriginalMode GameFunction
---@field EndPlay GameFunction
---@field EntryBibleShiseijoTao GameFunction
---@field EntryNkmForce GameFunction
---@field EntryNkmForceParty GameFunction
---@field EventCameraPlayShake GameFunction
---@field EventCameraStopShake GameFunction
---@field EventScreenshot GameFunction
---@field GetActorsFromLevel GameFunction
---@field GetActorsThisLevel GameFunction
---@field GetAlignmentBias GameFunction
---@field GetAlignmentBias_New GameFunction
---@field GetAlignmentBias_Old GameFunction
---@field GetAnimConv GameFunction
---@field GetAnimSequence GameFunction
---@field GetAutoRead GameFunction
---@field GetBindingID GameFunction
---@field GetClearRound GameFunction
---@field GetCurve GameFunction
---@field GetCurveLoop GameFunction
---@field GetDebugAlignmentFlagPoint GameFunction
---@field GetECSActorsThisLevel GameFunction
---@field GetEventBase GameFunction
---@field GetEventCtrl GameFunction
---@field GetEventLevelName GameFunction
---@field GetEventMaxFrameTime GameFunction
---@field GetEventText GameFunction
---@field GetEventVoice GameFunction
---@field GetGameStartMode GameFunction
---@field GetInitCursorPosition GameFunction
---@field GetInitCursorPositionEx GameFunction
---@field GetInitCursorPositionIndex GameFunction
---@field GetLevelVisible GameFunction
---@field GetLinear GameFunction
---@field GetLinearLoop GameFunction
---@field GetMaxFPS GameFunction
---@field GetNowAlignment GameFunction
---@field GetNowAlignment_NewRouteForce GameFunction
---@field GetPlayTime GameFunction
---@field GetPostProcessSetting GameFunction
---@field GetShippingBuild GameFunction
---@field GetSoundData GameFunction
---@field GetSoundDuration GameFunction
---@field GetStrLenEvtDebug GameFunction
---@field GetVoiceAssetNames GameFunction
---@field GetVoiceAutoTime GameFunction
---@field IsActionCancelTrigger GameFunction
---@field IsAlreadyClearBossRush GameFunction
---@field IsAlreadyClearBossRushAll_ChallengeMode GameFunction
---@field IsAlreadyClearBossRushAll_OriginalMode GameFunction
---@field IsAlreadyHaveAogamiUtsusemi GameFunction
---@field IsClearAlignment GameFunction
---@field IsCompareClearAlignment GameFunction
---@field IsCreationMode GameFunction
---@field IsJpEdition GameFunction
---@field IsOriginalMovieResolution GameFunction
---@field IsPlayerHaveSkill GameFunction
---@field LevelTick GameFunction
---@field LevelUpWhenCreateEntryNkm GameFunction
---@field OpenSequenceWindow GameFunction
---@field PickUpKeyTime GameFunction
---@field PlayFromAtomComponent GameFunction
---@field RestoreAllSequenceActor GameFunction
---@field SearchAnimSequence GameFunction
---@field SetAllActorHidden GameFunction
---@field SetAllViewportRealtime GameFunction
---@field SetAutoRead GameFunction
---@field SetClearAlignment GameFunction
---@field SetEffectLOD GameFunction
---@field SetEventMaxFrameTime GameFunction
---@field SetGameStartMode GameFunction
---@field SetLightingChannels GameFunction
---@field SetNameEntry GameFunction
---@field SetPlayerDevilBaseParam GameFunction
---@field SetPlayTime GameFunction
---@field ShiseijyoTaoNoLeaveFlagProc GameFunction
---@field StartPlay GameFunction
---@field TargetBinding GameFunction
---@field UseEventTemplate GameFunction
smtvv.event_functions = {}

---Counts one more time the game was finished, up to 99.
function smtvv.event_functions.AddClearRound() end

---A help for the makers; it does nothing in the retail game.
---@param Sequence string the scene's sequence
function smtvv.event_functions.AddEventTrack_PlaySE(Sequence) end

---Puts an object into every running sequence in the place a name stands for.
---@param Name string the name, such as "Dev254"
---@param Actor string the object
function smtvv.event_functions.AllBinding(Name, Actor) end

---Lets a sound come from everywhere, or from where its object is.
---@param AtomComponent string the sound's component
---@param bOnly2DSound boolean true for everywhere
function smtvv.event_functions.ChangeAtomOnly2DSound(AtomComponent, bOnly2DSound) end

---Tells whether an object has started to take part in the game.
---@param Actor string
---@return boolean
function smtvv.event_functions.CheckActorBegunPlay(Actor) end

---Tells whether all objects a scene moves are loaded.
---@param EventBase string the object that runs the scene
---@return boolean
function smtvv.event_functions.CheckAllSequenceActorLoaded(EventBase) end

---Shows or hides the sign over the one who gives Aogami Essences.
function smtvv.event_functions.CheckAogamiUtsusemiTalkIcon() end

---Tells whether an object is of a class or one made from it.
---@param Actor string
---@param ActorClass string the class
---@return boolean
function smtvv.event_functions.CheckClass(Actor, ActorClass) end

---Tells whether a point is in the middle of the screen, 0.3 to 0.7 both ways. Made for the scene E0170.
---@param Pos table the point, 0 to 1 both ways
---@return boolean
function smtvv.event_functions.CheckEventActive_E0170(Pos) end

---Gives a playing speed back as it is.
---@param rate number the speed
---@return number
function smtvv.event_functions.CheckEventEmitterRate(rate) end

---Tells whether a point is inside a rectangle. Made for the scene E0170.
---@param Pos table the point
---@param Min table the rectangle's lower corner
---@param Max table the rectangle's upper corner
---@return boolean
function smtvv.event_functions.CheckEventScope_E0170(Pos, Min, Max) end

---Tells whether a point has moved. Made for the scene E0170.
---@param nowX number
---@param nowY number
---@param defX number
---@param defY number
---@return boolean
function smtvv.event_functions.CheckNoTap_E0170(nowX, nowY, defX, defY) end

---Copies the look of a picture and does nothing with it.
---@param Setting table the look
function smtvv.event_functions.CheckPostProcessSettings(Setting) end

---Counts the set flags of a list; the game gives the flags for a win in Challenge Mode.
---@param clearFlags string[] the names of the flags for them
---@return integer
function smtvv.event_functions.CountAlreadyClearBossRush_ChallengeMode(clearFlags) end

---Counts the battles of a list that were won in the standard mode of the virtual trainer, in this game or a Godborn one.
---@param encountIDs integer[] the battles' numbers
---@return integer
function smtvv.event_functions.CountAlreadyClearBossRush_OriginalMode(encountIDs) end

---Ends a scene's sequence.
---@param Sequence string the scene's sequence
function smtvv.event_functions.EndPlay(Sequence) end

---Writes Tao into the Compendium as they are.
---@return boolean
function smtvv.event_functions.EntryBibleShiseijoTao() end

---Puts a demon into the party and into the battle, whether there is room or not. Guests of the story come this way.
---@param DevilID integer the kind of demon, by its number
function smtvv.event_functions.EntryNkmForce(DevilID) end

---Puts several demons into the battle at once and takes the others out.
---@param devilIDs integer[] their kinds
function smtvv.event_functions.EntryNkmForceParty(devilIDs) end

---Lets the camera shake in a scene.
---@param Controller string the player's controller
---@param ShakeClass string how it shakes
---@param Scale number how strongly, 1 for as it was made
---@param PlaySpace ECameraShakePlaySpace which way the shaking goes by
---@param UserPlaySpaceRot table
---@return string
function smtvv.event_functions.EventCameraPlayShake(Controller, ShakeClass, Scale, PlaySpace, UserPlaySpaceRot) end

---Ends a shaking of the camera.
---@param Controller string the player's controller
---@param inst string what `EventCameraPlayShake` gave
---@param bImmediately boolean true ends it at once, false lets it fade
function smtvv.event_functions.EventCameraStopShake(Controller, inst, bImmediately) end

---A help for the makers: writes a picture of the scene to a file.
---@param Directory string the folder
---@param fileIndex integer the file's number
function smtvv.event_functions.EventScreenshot(Directory, fileIndex) end

---Lists the objects of a level that was loaded.
---@param levelstr string the level
---@return string[]
function smtvv.event_functions.GetActorsFromLevel(levelstr) end

---Lists the objects of the level an object belongs to.
---@param Actor string any object of that level
---@return string[]
function smtvv.event_functions.GetActorsThisLevel(Actor) end

---Tells which alignment the player's answers tend to, by the rules of the running route.
---@return E_ALIGNMENT
function smtvv.event_functions.GetAlignmentBias() end

---Tells which alignment the player's answers tend to, by the rules of the Canon of Vengeance.
---@return E_ALIGNMENT
function smtvv.event_functions.GetAlignmentBias_New() end

---Tells which alignment the player's answers tend to, by the rules of the Canon of Creation.
---@return E_ALIGNMENT
function smtvv.event_functions.GetAlignmentBias_Old() end

---Finds the motion with a name that goes from one pose to another in a scene's sequence.
---@param Sequence string the scene's sequence
---@param Tag string whose motion
---@param animName string the motion's name
---@return string
function smtvv.event_functions.GetAnimConv(Sequence, Tag, animName) end

---Finds a motion in a scene's sequence.
---@param Sequence string the scene's sequence
---@param Tag string whose motion
---@return string
function smtvv.event_functions.GetAnimSequence(Sequence, Tag) end

---Tells whether messages go on by themselves (Auto-Advance).
---@return boolean
function smtvv.event_functions.GetAutoRead() end

---Finds the place in a scene's sequence that a name stands for.
---@param Sequence string the scene's sequence
---@param Name string the name, such as "Camera_EM2481"
---@return table
function smtvv.event_functions.GetBindingID(Sequence, Name) end

---Tells how often the game was finished before this one.
---@return integer
function smtvv.event_functions.GetClearRound() end

---Counts from 0 to 1 in a number of seconds, softly. Every caller shares one count.
---@param DeltaTime number the seconds since the last time
---@param Init boolean true starts it again
---@param EndSeconds number how long it takes
---@return number
function smtvv.event_functions.GetCurve(DeltaTime, Init, EndSeconds) end

---Counts from 0 to 1 and back again and again, softly. Every caller shares one count.
---@param DeltaTime number the seconds since the last time
---@param Init boolean true starts it again
---@param LoopSeconds number how long there and back takes
---@return number
function smtvv.event_functions.GetCurveLoop(DeltaTime, Init, LoopSeconds) end

---Counts the answers that speak for law or for chaos.
---@param isLaw boolean true for law, false for chaos
---@return integer
function smtvv.event_functions.GetDebugAlignmentFlagPoint(isLaw) end

---Finds the object that runs the scene in the level an object belongs to.
---@param Actor string any object of that level
---@return string
function smtvv.event_functions.GetECSActorsThisLevel(Actor) end

---Finds the object that runs the scene in a level that was loaded.
---@param levelstr string the level
---@return string
function smtvv.event_functions.GetEventBase(levelstr) end

---Finds the object that controls the scene in a level that was loaded.
---@param levelstr string the level
---@return string
function smtvv.event_functions.GetEventCtrl(levelstr) end

---A help for the makers: always an empty text in the retail game.
---@return string
function smtvv.event_functions.GetEventLevelName() end

---Tells how much time a frame of the scene may stand for at most.
---@param Actor string
---@return number
function smtvv.event_functions.GetEventMaxFrameTime(Actor) end

---Gives a text of a message file in the player's language.
---@param Asset string the message file, a `ScriptMessageAsset`
---@param ID integer the message's number in it
---@return string
---@return integer line
function smtvv.event_functions.GetEventText(Asset, ID) end

---Gives the name of the voice that belongs to a message.
---@param Asset string the message file, a `ScriptMessageAsset`
---@param ID integer the message's number in it
---@return string
function smtvv.event_functions.GetEventVoice(Asset, ID) end

---Tells how this game was started: new, Newborn (`RENEWAL`), Reborn (`REINCARNATION`) or Godborn (`CREATION`).
---@return E_GAME_START_MODE
function smtvv.event_functions.GetGameStartMode() end

---Works out which answer of a question the cursor starts on, by what was asked before.
---@param history string[] the answers already given
---@param select1 string
---@param select2 string
---@param select3 string
---@return boolean[]
---@return integer Position
---@return boolean Finish
function smtvv.event_functions.GetInitCursorPosition(history, select1, select2, select3) end

---Works out which answer of a question the cursor starts on, by what was asked before.
---@param history string[] the answers already given
---@param select string[] the answers to choose from
---@return boolean[]
---@return integer Position
---@return boolean Finish
function smtvv.event_functions.GetInitCursorPositionEx(history, select) end

---Works out which answer of a question the cursor starts on, by what was asked before.
---@param history integer[] the answers already given
---@param selIndex1 integer
---@param selIndex2 integer
---@param selIndex3 integer
---@return boolean[]
---@return integer Position
---@return boolean Finish
function smtvv.event_functions.GetInitCursorPositionIndex(history, selIndex1, selIndex2, selIndex3) end

---A help for the makers: always an empty list in the retail game.
---@param IsVisible boolean not used
---@return string[]
function smtvv.event_functions.GetLevelVisible(IsVisible) end

---Counts from 0 to 1 in a number of seconds, evenly. Every caller shares one count.
---@param DeltaTime number the seconds since the last time
---@param Init boolean true starts it again
---@param EndSeconds number how long it takes
---@return number
function smtvv.event_functions.GetLinear(DeltaTime, Init, EndSeconds) end

---Counts from 0 to 1 and back again and again, evenly. Every caller shares one count.
---@param DeltaTime number the seconds since the last time
---@param Init boolean true starts it again
---@param LoopSeconds number how long there and back takes
---@return number
function smtvv.event_functions.GetLinearLoop(DeltaTime, Init, LoopSeconds) end

---Tells how many pictures a second the game aims for.
---@return number
function smtvv.event_functions.GetMaxFPS() end

---Tells the alignment the player ended up with, by the story's flags: neutral, law or chaos.
---@return E_ALIGNMENT
function smtvv.event_functions.GetNowAlignment() end

---Tells the alignment the Canon of Vengeance goes by: where the answers of the player tend, or else the last choice.
---@return E_ALIGNMENT
function smtvv.event_functions.GetNowAlignment_NewRouteForce() end

---Tells how far a scene's sequence is.
---@param Sequence string the scene's sequence
---@return number
function smtvv.event_functions.GetPlayTime(Sequence) end

---Mixes the look of the picture with that of a scene's camera.
---@param Setting table the look
---@param Camera string the scene's camera
---@return table
function smtvv.event_functions.GetPostProcessSetting(Setting, Camera) end

---Always true in the retail game.
---@return boolean
function smtvv.event_functions.GetShippingBuild() end

---Finds a sound in a scene's sequence.
---@param Sequence string the scene's sequence
---@param CueName string the sound's name
---@return string
function smtvv.event_functions.GetSoundData(Sequence, CueName) end

---Always 0 in the retail game.
---@param Cue string the sound
---@return number
function smtvv.event_functions.GetSoundDuration(Cue) end

---A help for the makers: always 0 in the retail game.
---@param checkStr string not used
---@return integer
function smtvv.event_functions.GetStrLenEvtDebug(checkStr) end

---A help for the makers: always an empty list in the retail game.
---@param Filter string not used
---@return string[]
function smtvv.event_functions.GetVoiceAssetNames(Filter) end

---Tells how long a message without a voice stays with Auto-Advance: about a second for 12 letters.
---@param StrLen integer how many letters it has
---@return number
function smtvv.event_functions.GetVoiceAutoTime(StrLen) end

---Tells whether the player pressed the Cancel button in this frame.
---@return boolean
function smtvv.event_functions.IsActionCancelTrigger() end

---Tells whether a battle of the virtual trainer was won in the standard mode. A Godborn game counts its own wins.
---@param encountID integer the battle's number
---@return boolean
function smtvv.event_functions.IsAlreadyClearBossRush(encountID) end

---Tells whether all flags of a list are set; the game gives the flags for a win in Challenge Mode.
---@param clearFlags string[] the names of the flags for them
---@return boolean
function smtvv.event_functions.IsAlreadyClearBossRushAll_ChallengeMode(clearFlags) end

---Tells whether all battles of a list were won in the standard mode of the virtual trainer, in this game or a Godborn one.
---@param encountIDs integer[] the battles' numbers
---@return boolean
function smtvv.event_functions.IsAlreadyClearBossRushAll_OriginalMode(encountIDs) end

---Tells whether the player has at least some of the Aogami Essences.
---@param Amount integer how many
---@return boolean
function smtvv.event_functions.IsAlreadyHaveAogamiUtsusemi(Amount) end

---Tells whether an ending was reached, in this game or one it goes on from.
---@param Alignment E_ALIGNMENT
---@return boolean
function smtvv.event_functions.IsClearAlignment(Alignment) end

---Tells whether a set of endings holds one.
---@param clearAlignment integer the endings as a number, one bit for each
---@param Alignment E_ALIGNMENT
---@return boolean
function smtvv.event_functions.IsCompareClearAlignment(clearAlignment, Alignment) end

---Tells whether this is a Godborn game, in which enemies are much stronger.
---@return boolean
function smtvv.event_functions.IsCreationMode() end

---Tells whether the game's texts are Japanese.
---@return boolean
function smtvv.event_functions.IsJpEdition() end

---Tells whether the picture is at most 2,000 lines high, so that movies are not made larger. On the Switch always.
---@return boolean
function smtvv.event_functions.IsOriginalMovieResolution() end

---Tells whether the player has a skill.
---@param ID integer the skill's number, as in [the list](https://mugenrei.com/infinifusion/#/ids/skills)
---@return boolean
function smtvv.event_functions.IsPlayerHaveSkill(ID) end

---Runs one step of the level an object belongs to at once.
---@param Actor string
function smtvv.event_functions.LevelTick(Actor) end

---In a Godborn game: raises a demon that just joined to the highest level, 99, or 150 with the Miracle Moral Transcendence. Tao and Yoko keep theirs.
---@param NkmIndex integer the demon's place in the party's data, 0 to 29
function smtvv.event_functions.LevelUpWhenCreateEntryNkm(NkmIndex) end

---A help for the makers; it does nothing in the retail game.
---@param Sequence string the scene's sequence
function smtvv.event_functions.OpenSequenceWindow(Sequence) end

---Collects the times of the marks in a scene's sequence.
---@param Sequence string the scene's sequence
function smtvv.event_functions.PickUpKeyTime(Sequence) end

---Plays a sound from a time on.
---@param AtomComponent string the sound's component
---@param startTime number the seconds
function smtvv.event_functions.PlayFromAtomComponent(AtomComponent, startTime) end

---Gives back all objects a scene moved.
---@param EventBase string the object that runs the scene
function smtvv.event_functions.RestoreAllSequenceActor(EventBase) end

---Finds a loaded motion by its name.
---@param InName string the motion's name
---@return string
function smtvv.event_functions.SearchAnimSequence(InName) end

---Hides or shows every object of a level that was loaded.
---@param levelstr string the level
---@param hidden boolean true hides them
function smtvv.event_functions.SetAllActorHidden(levelstr, hidden) end

---A help for the makers; it does nothing in the retail game.
---@param realtime boolean
function smtvv.event_functions.SetAllViewportRealtime(realtime) end

---Turns Auto-Advance on or off.
---@param AutoRead boolean true for on
function smtvv.event_functions.SetAutoRead(AutoRead) end

---Notes that an ending was reached.
---@param Alignment E_ALIGNMENT
function smtvv.event_functions.SetClearAlignment(Alignment) end

---Sets how detailed a particle effect is drawn.
---@param obj string the effect
---@param LODSetting integer 0 for the most detail
function smtvv.event_functions.SetEffectLOD(obj, LODSetting) end

---Sets how much time a frame of the scene may stand for at most.
---@param Actor string
---@param FrameTime number the seconds
function smtvv.event_functions.SetEventMaxFrameTime(Actor, FrameTime) end

---Sets how this game was started, with the flag that belongs to it.
---@param startMode E_GAME_START_MODE
function smtvv.event_functions.SetGameStartMode(startMode) end

---Chooses which lights reach an object.
---@param inComponent string
---@param bChannel0 boolean true for the lights of channel 0
---@param bChannel1 boolean true for the lights of channel 1
---@param bChannel2 boolean true for the lights of channel 2
function smtvv.event_functions.SetLightingChannels(inComponent, bChannel0, bChannel1, bChannel2) end

---Sets the name the player gave the main character.
---@param first string the first part
---@param second string the second part
---@param bSwitch boolean true when the first part is the family name
function smtvv.event_functions.SetNameEntry(first, second, bSwitch) end

---Sets how a demon the player walks as moves.
---@param Comp string
---@param velMin number its slowest speed
---@param velMax number its highest speed
---@param fallen number how it falls
---@param rotSpeed number how fast it turns while walking
---@param rotSpeedOnSpot number how fast it turns while standing
---@param Acceleration number how fast it gets faster
---@param Deceleration number how fast it gets slower
---@param stepupHeight number how high a step it climbs
function smtvv.event_functions.SetPlayerDevilBaseParam(Comp, velMin, velMax, fallen, rotSpeed, rotSpeedOnSpot, Acceleration, Deceleration, stepupHeight) end

---Goes to a time in a scene's sequence.
---@param Sequence string the scene's sequence
---@param Time number the seconds
function smtvv.event_functions.SetPlayTime(Sequence, Time) end

---Notes that Tao stays with the player, when the demon is Tao.
---@param DevilID integer the kind of demon, by its number
---@return boolean
function smtvv.event_functions.ShiseijyoTaoNoLeaveFlagProc(DevilID) end

---Starts a scene's sequence.
---@param Sequence string the scene's sequence
function smtvv.event_functions.StartPlay(Sequence) end

---Puts an object into a scene's sequence in the place a name stands for.
---@param Sequence string the scene's sequence
---@param Name string the name, such as "Dev038"
---@param Actor string the object
function smtvv.event_functions.TargetBinding(Sequence, Name, Actor) end

---A help for the makers; it does nothing in the retail game.
---@param Actor string
function smtvv.event_functions.UseEventTemplate(Actor) end
