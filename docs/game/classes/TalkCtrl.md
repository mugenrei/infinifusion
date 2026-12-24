# Talking with demons

`/Script/Project.TalkCtrl`, a kind of `Actor`.

The talk itself, from the first word to the demon's answer. The rules behind its draws are in [Negotiation](../rules/negotiation.md).

The game has one of these only while a battle runs: `BP_TalkCtrl_C`. The functions that begin with `Lot` draw something by chance and keep the result in the object. Those that begin with `Calc` work out an amount and keep it.

```lua
-- Demons above your level join too, as with the Miracle Divine Eminence.
unreal.class("/Script/Project.TalkCtrl").CheckLevelEnough.on("post", function(call)
    call.ReturnValue = true
end)
```

| Function | What it does |
| --- | --- |
| [`AddFundCount`](#addfundcount) | Counts a demand. |
| [`AddMoneyPaidTotal`](#addmoneypaidtotal) | Adds to all the Macca you ever gave to demons. At 100,000 an achievement follows. |
| [`AddScoutSuccessCount`](#addscoutsuccesscount) | Counts a demon won over. The 30th gives an achievement. |
| [`CalcFundAngry`](#calcfundangry) | Draws whether it gets angry at another demand. Each demand makes it likelier. |
| [`CalcFundMoney`](#calcfundmoney) | Works out how much Macca a demon that begs for its life hands over. [The rule](../rules/negotiation.md#when-a-demon-speaks-first). |
| [`CalcMercyMoney`](#calcmercymoney) | Works out what the enemies want for letting you go. [The rule](../rules/negotiation.md#when-a-demon-speaks-first). |
| [`CalcQuestionJudgeParam`](#calcquestionjudgeparam) | Works out which stat of the protagonist the question looks at. |
| [`CalcUniqueSkillDevilTransform`](#calcuniqueskilldeviltransform) | Gives where a demon stands that steps forward in a talk. |
| [`CalcWantHP`](#calcwanthp) | Draws how many of the protagonist's HP it asks for. [The rule](../rules/negotiation.md#how-much-hp-mp-and-life-stones). |
| [`CalcWantItem`](#calcwantitem) | Draws an item and how many it asks for. The higher its level, the better the item. |
| [`CalcWantMaseki`](#calcwantmaseki) | Draws how many Life Stones it asks for. [The rule](../rules/negotiation.md#how-much-hp-mp-and-life-stones). |
| [`CalcWantMoney`](#calcwantmoney) | Works out how much Macca it asks for (`m_WantMoney`). [The rule](../rules/negotiation.md#how-much-macca). |
| [`CalcWantMP`](#calcwantmp) | Draws how many of the protagonist's MP it asks for. |
| [`CheckFriendTalk`](#checkfriendtalk) | Tells whether you speak with a kind of demon you already have. |
| [`CheckHaveWant`](#checkhavewant) | Tells whether you have what it asks for. |
| [`CheckHeroUplifting`](#checkherouplifting) | Tells whether the Magatsuhi of the protagonist is awakened. |
| [`CheckLevelEnough`](#checklevelenough) | Tells whether the protagonist's level is high enough for this demon. Always true with Divine Eminence. |
| [`CheckNotEscapeBattle`](#checknotescapebattle) | Tells whether this is a battle nobody can leave. |
| [`CheckNotHaveDevil`](#checknothavedevil) | Tells whether you do not have this demon yet. |
| [`CheckStockEnough`](#checkstockenough) | Tells whether there is a free place for another demon. |
| [`CheckTutorial`](#checktutorial) | Tells whether this is the first talk of the story, which goes by rules of its own. |
| [`CheckWantItem`](#checkwantitem) | Tells whether it asks for an item or Life Stones. |
| [`ChooseReactionByJudgeParam`](#choosereactionbyjudgeparam) | Lets a stat of the protagonist decide how the demon takes the answer. |
| [`DestroyTalkToneTable`](#destroytalktonetable) | Lets go of the questions of the voice. |
| [`EntryDevil`](#entrydevil) | Takes another demon's number, name and voice in the middle of a talk. |
| [`FriendTalkHealProc`](#friendtalkhealproc) | Heals the protagonist. |
| [`GetFundAngryRate`](#getfundangryrate) | Gives that chance in percent. |
| [`GetMoonTemperData`](#getmoontemperdata) | Gives which moon this kind of demon likes, with the voice and the movement of its refusal. [The rule](../rules/negotiation.md#its-mood-and-the-moon). |
| [`GetQuizChoices`](#getquizchoices) | Gives the three demons to choose from. |
| [`GetSafetyProcType`](#getsafetyproctype) | Tells what saved the talk. |
| [`GetSafetyProcUniqueDevil`](#getsafetyprocuniquedevil) | Gives the number of the demon whose skill saved the talk, 0 if none did. |
| [`GetTalkNGType`](#gettalkngtype) | Tells what makes a talk impossible from the start. |
| [`GetTalkResult`](#gettalkresult) | Gives how the talk ended and what became of the demon. |
| [`GetTalkScoutTable`](#gettalkscouttable) | Gives a question with its answers. |
| [`GetTalkScoutTableMax`](#gettalkscouttablemax) | Tells how many questions the demon's voice has. |
| [`GetTalkSelectLineNum`](#gettalkselectlinenum) | Tells how many lines a text has. |
| [`GetTalkSelectLineText`](#gettalkselectlinetext) | Gives a text as its lines. |
| [`GetTalkWantMoneyTable`](#gettalkwantmoneytable) | Gives how much Macca a demon of a level asks for, before the rates. |
| [`GetWantReduceUniqueDevil`](#getwantreduceuniquedevil) | Gives the number of the demon that did. |
| [`HaveGodParam`](#havegodparam) | Tells whether a Miracle that matters in talks is active. |
| [`IsApologyWaitFlag`](#isapologywaitflag) | Tells whether this kind of demon may say sorry for the last talk. |
| [`IsEasyMode`](#iseasymode) | Tells whether the demon is below level 12. Such demons are easier to win. |
| [`IsLevelWaitFlag`](#islevelwaitflag) | Tells whether this kind of demon waits for your level. |
| [`IsMoneyPaidTotalAchieved`](#ismoneypaidtotalachieved) | Tells whether you gave 100,000 Macca or more. |
| [`IsQuestionNoChoice`](#isquestionnochoice) | Tells whether the question has no answers to choose from. |
| [`IsScoutSuccessAchieved`](#isscoutsuccessachieved) | Tells whether you won over 30 demons or more. |
| [`IsStockWaitFlag`](#isstockwaitflag) | Tells whether this kind of demon waits for a free place. |
| [`LotApologyWaitFlag`](#lotapologywaitflag) | Draws whether it does: 80 %. |
| [`LotBegLifeIncenseItem`](#lotbeglifeincenseitem) | Draws the incense it hands over when you ask for that: the Miracle for it is needed. |
| [`LotFriendTalkGift`](#lotfriendtalkgift) | Draws what a demon of a kind you have gives you: an item 10 %, Macca 25 %, both 5 %. |
| [`LotFriendTalkHeal`](#lotfriendtalkheal) | Draws whether it heals the protagonist instead. It needs the Miracle that allows it; the more HP and MP are missing, the likelier it is. |
| [`LotHeroBadStatus`](#lotherobadstatus) | Draws whether an ailment keeps the protagonist from speaking: 50 % when confused, 50 % when charmed. |
| [`LotMercyRepeat`](#lotmercyrepeat) | Draws whether the demon that offered to let you go asks once more: 30 % after the first and 30 % after the second payment. Never without Macca. |
| [`LotNkmUnconditionalProc`](#lotnkmunconditionalproc) | Draws whether the demon joins without a talk, by the Miracle Divine Persuasion. |
| [`LotQuestionA`](#lotquestiona) | Draws the first question of the talk. |
| [`LotQuestionB`](#lotquestionb) | Draws the second question of the talk. |
| [`LotQuestionGiftItem`](#lotquestiongiftitem) | Draws an item the demon gives for a good answer. |
| [`LotQuestionGiftMoney`](#lotquestiongiftmoney) | Gives how much Macca it gives for a good answer: 10 % of what a demon of its level asks for. |
| [`LotQuestionReaction`](#lotquestionreaction) | Draws how the demon takes your answer. For wrong answers the chances are 30 % as high when the demon is below level 12. |
| [`LotQuiz`](#lotquiz) | Draws whether the demon asks "Who am I?" with a picture, and which demon it shows. [The rule](../rules/negotiation.md#the-guessing-game). |
| [`LotSafetyProc`](#lotsafetyproc) | Draws whether a talk that went wrong is saved. [The rule](../rules/negotiation.md#what-saves-a-talk). |
| [`LotWantKind`](#lotwantkind) | Draws what the demon asks for next. [The rule](../rules/negotiation.md#what-a-demon-asks-for). |
| [`LotWantReaction`](#lotwantreaction) | Draws what the demon does with your answer. [The rule](../rules/negotiation.md#what-it-does-with-your-answer). |
| [`LotWantReduceUniqueSkill`](#lotwantreduceuniqueskill) | Draws whether one of your demons steps forward with its skill and makes the wish smaller: 50 % for each that can. [The rule](../rules/negotiation.md#how-much-hp-mp-and-life-stones). |
| [`MakeUpMythProcessTable`](#makeupmythprocesstable) | Takes over the steps of a special conversation. |
| [`MakeUpTalkToneTable`](#makeuptalktonetable) | Takes over the questions of a voice. |
| [`MakeUpTalkToneTable_Object`](#makeuptalktonetable_object) | The same as `MakeUpTalkToneTable`, for an object. |
| [`MythFindMatch`](#mythfindmatch) | Looks for a [special conversation](../words.md) this kind of demon has with one of your party that did not happen yet. |
| [`MythGetProcessCount`](#mythgetprocesscount) | Tells how many steps the special conversation has. |
| [`MythGetProcessData`](#mythgetprocessdata) | Gives one step of the special conversation: who speaks, the voice, the movement and the camera. |
| [`MythSetHappenedFlag`](#mythsethappenedflag) | Notes that a special conversation happened. It never comes again. |
| [`MythSetInfo`](#mythsetinfo) | Begins a special conversation. |
| [`PlayDevilVoice`](#playdevilvoice) | Plays a sound of the demon's voice. |
| [`ResetWaitFlag`](#resetwaitflag) | Forgets the three notes of this kind of demon. |
| [`ReturnToAPart`](#returntoapart) | Puts the talk back to where it began to ask questions. |
| [`SafetyRepeatWant`](#safetyrepeatwant) | Does nothing in the retail game. |
| [`SetApologyWaitFlag`](#setapologywaitflag) | Notes that a talk with this kind of demon failed, so that the next one may say sorry. |
| [`SetCharaNameByID`](#setcharanamebyid) | Puts the speaker's name into the window for a message. |
| [`SetCharaNameByIdAndDevil`](#setcharanamebyidanddevil) | Puts a demon's name into the window for a message. |
| [`SetCharaNameByLabel`](#setcharanamebylabel) | Puts the speaker's name into the window for a message. |
| [`SetLevelWaitFlag`](#setlevelwaitflag) | Notes that the demon agreed but waits until your level is high enough. The next talk with its kind goes on from there. |
| [`SetMercyRepeatCount`](#setmercyrepeatcount) | Notes how often it asked, for `CalcMercyMoney`. |
| [`SetQuizSuccess`](#setquizsuccess) | Notes whether the guess was right. |
| [`SetSafetyHappened`](#setsafetyhappened) | Counts one use of a rescue. Each has its limit in a talk. |
| [`SetStockWaitFlag`](#setstockwaitflag) | Notes that the demon agreed but there was no place for it. The next talk with its kind goes on from there. |
| [`SetTalkResultEndType`](#settalkresultendtype) | Notes how the talk ends, for the battle. |
| [`SetTalkResultTargetStatus`](#settalkresulttargetstatus) | Notes what becomes of the demon, for the battle. |
| [`SetWantAction`](#setwantaction) | Notes your answer to its wish, for `LotWantReaction`. |
| [`SubWant`](#subwant) | Takes what the demon asked for from you. |
| [`UpdateStartInfo`](#updatestartinfo) | Begins with a demon: takes its number, level and mood from the battle and empties what the last talk left. |

### AddFundCount

Counts a demand.

```lua
AddFundCount()
```

**Called by** 1 function of the game's Blueprints, in `BP_TalkCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### AddMoneyPaidTotal

Adds to all the Macca you ever gave to demons. At 100,000 an achievement follows.

```lua
AddMoneyPaidTotal(money: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `money` | integer | the amount |

**Called by** 1 function of the game's Blueprints, in `BP_TalkCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### AddScoutSuccessCount

Counts a demon won over. The 30th gives an achievement.

```lua
AddScoutSuccessCount()
```

**Called by** 1 function of the game's Blueprints, in `BP_TalkCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CalcFundAngry

Draws whether it gets angry at another demand. Each demand makes it likelier.

```lua
CalcFundAngry() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_TalkCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CalcFundMoney

Works out how much Macca a demon that begs for its life hands over. [The rule](../rules/negotiation.md#when-a-demon-speaks-first).

```lua
CalcFundMoney()
```

**Called by** 1 function of the game's Blueprints, in `BP_TalkCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CalcMercyMoney

Works out what the enemies want for letting you go. [The rule](../rules/negotiation.md#when-a-demon-speaks-first).

```lua
CalcMercyMoney(mercyRepeatCount: integer) -> outMoney: integer, outIsAll: boolean
```

| Takes | Type | |
| --- | --- | --- |
| `mercyRepeatCount` | integer | how often they asked before |

**Gives** the Macca, and whether that is all you have

**Called by** 1 function of the game's Blueprints, in `BP_TalkCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CalcQuestionJudgeParam

Works out which stat of the protagonist the question looks at.

```lua
CalcQuestionJudgeParam()
```

**Called by** 1 function of the game's Blueprints, in `BP_TalkCtrl`.

**See** [`ChooseReactionByJudgeParam`](#choosereactionbyjudgeparam)

*From the game's own Blueprints that use it.*

### CalcUniqueSkillDevilTransform

Gives where a demon stands that steps forward in a talk.

```lua
CalcUniqueSkillDevilTransform(DataTable: DataTable, DevilID: integer) -> OutLocation: Vector, OutRotation: Vector
```

| Takes | Type | |
| --- | --- | --- |
| `DataTable` | DataTable | the places, one row for each demon |
| `DevilID` | integer | the demon |

**Gives** `OutLocation` ([Vector](../engine/values.md#vector)), `OutRotation` ([Vector](../engine/values.md#vector))

**Called by** 1 function of the game's Blueprints, in `BP_TalkCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CalcWantHP

Draws how many of the protagonist's HP it asks for. [The rule](../rules/negotiation.md#how-much-hp-mp-and-life-stones).

```lua
CalcWantHP()
```

**Called by** 1 function of the game's Blueprints, in `BP_TalkCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CalcWantItem

Draws an item and how many it asks for. The higher its level, the better the item.

```lua
CalcWantItem()
```

**Called by** 1 function of the game's Blueprints, in `BP_TalkCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CalcWantMaseki

Draws how many Life Stones it asks for. [The rule](../rules/negotiation.md#how-much-hp-mp-and-life-stones).

```lua
CalcWantMaseki()
```

**Called by** 1 function of the game's Blueprints, in `BP_TalkCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CalcWantMoney

Works out how much Macca it asks for (`m_WantMoney`). [The rule](../rules/negotiation.md#how-much-macca).

```lua
CalcWantMoney()
```

**Called by** 1 function of the game's Blueprints, in `BP_TalkCtrl`.

*From the game's own Blueprints that use it. Seen in the running game.*

### CalcWantMP

Draws how many of the protagonist's MP it asks for.

```lua
CalcWantMP()
```

**Called by** 1 function of the game's Blueprints, in `BP_TalkCtrl`.

**See** [`CalcWantHP`](#calcwanthp)

*Read in its code. From the game's own Blueprints that use it.*

### CheckFriendTalk

Tells whether you speak with a kind of demon you already have.

```lua
CheckFriendTalk() -> E_TALK_FRIEND_TALK
```

**Gives** `"FRIEND"` it is in your party, `"DEAD"` it is there but fell, `"NONE"`

**Called by** 1 function of the game's Blueprints, in `BP_TalkCtrl`.

**See** [`LotFriendTalkGift`](#lotfriendtalkgift), [`LotFriendTalkHeal`](#lotfriendtalkheal)

*Read in its code. From the game's own Blueprints that use it.*

### CheckHaveWant

Tells whether you have what it asks for.

```lua
CheckHaveWant() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_TalkCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CheckHeroUplifting

Tells whether the Magatsuhi of the protagonist is awakened.

```lua
CheckHeroUplifting() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_TalkCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CheckLevelEnough

Tells whether the protagonist's level is high enough for this demon. Always true with Divine Eminence.

```lua
CheckLevelEnough() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_TalkCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CheckNotEscapeBattle

Tells whether this is a battle nobody can leave.

```lua
CheckNotEscapeBattle() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### CheckNotHaveDevil

Tells whether you do not have this demon yet.

```lua
CheckNotHaveDevil() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_TalkCtrl`.

*From the game's own Blueprints that use it.*

### CheckStockEnough

Tells whether there is a free place for another demon.

```lua
CheckStockEnough() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_TalkCtrl`.

*From the game's own Blueprints that use it.*

### CheckTutorial

Tells whether this is the first talk of the story, which goes by rules of its own.

```lua
CheckTutorial() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_TalkCtrl`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### CheckWantItem

Tells whether it asks for an item or Life Stones.

```lua
CheckWantItem() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### ChooseReactionByJudgeParam

Lets a stat of the protagonist decide how the demon takes the answer.

```lua
ChooseReactionByJudgeParam(judgeParam: E_TALK_JUDGE_PARAM)
```

| Takes | Type | |
| --- | --- | --- |
| `judgeParam` | [E_TALK_JUDGE_PARAM](../enums.md#e_talk_judge_param) | the stat |

**Called by** 1 function of the game's Blueprints, in `BP_TalkCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### DestroyTalkToneTable

Lets go of the questions of the voice.

```lua
DestroyTalkToneTable()
```

**Called by** 1 function of the game's Blueprints, in `BP_TalkCtrl`.

*From the game's own Blueprints that use it.*

### EntryDevil

Takes another demon's number, name and voice in the middle of a talk.

```lua
EntryDevil(DevilID: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `DevilID` | integer | the demon |

**Called by** no Blueprint of the game.

*Read in its code.*

### FriendTalkHealProc

Heals the protagonist.

```lua
FriendTalkHealProc()
```

**Called by** 1 function of the game's Blueprints, in `BP_TalkCtrl`.

**See** [`LotFriendTalkHeal`](#lotfriendtalkheal)

*From the game's own Blueprints that use it.*

### GetFundAngryRate

Gives that chance in percent.

```lua
GetFundAngryRate() -> integer
```

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### GetMoonTemperData

Gives which moon this kind of demon likes, with the voice and the movement of its refusal. [The rule](../rules/negotiation.md#its-mood-and-the-moon).

```lua
GetMoonTemperData() -> TalkMoonTemperTable
```

**Gives** [TalkMoonTemperTable](../structs.md#talkmoontempertable)

**Called by** 1 function of the game's Blueprints, in `BP_TalkCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetQuizChoices

Gives the three demons to choose from.

```lua
GetQuizChoices() -> list of integer
```

**Gives** list of integer

**Called by** 1 function of the game's Blueprints, in `BP_TalkCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetSafetyProcType

Tells what saved the talk.

```lua
GetSafetyProcType() -> E_TALK_SAFETY_TYPE
```

**Gives** `"E_GOD"` Pacification, `"E_MAGATSUHI"` Omagatoki: Sincerity, `"E_BIBLE_DEVIL"` Timeless Alliance, `"E_UNIQUE_SKILL"` the skill of one of your demons

**Called by** 1 function of the game's Blueprints, in `BP_TalkCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetSafetyProcUniqueDevil

Gives the number of the demon whose skill saved the talk, 0 if none did.

```lua
GetSafetyProcUniqueDevil() -> integer
```

**Gives** integer

**Called by** 3 functions of the game's Blueprints, in `BP_TalkCtrl`, `BP_TalkDebug_FreeCameraActor_Unique`, `BP_TalkDebug_UniqueSkillDevilTransform`.

*Read in its code. From the game's own Blueprints that use it.*

### GetTalkNGType

Tells what makes a talk impossible from the start.

```lua
GetTalkNGType(MagatsukaDiscovery: boolean) -> E_TALK_NG_TYPE
```

| Takes | Type | |
| --- | --- | --- |
| `MagatsukaDiscovery` | boolean | true in a battle at an Abscess |

**Gives** `"E_COMMON"` the kind cannot speak, `"E_BAD_STATUS"` an ailment, `"E_MAGATSUKA"` an Abscess, `"E_MAGATSUHI_DEVIL"` a Magatsuhi demon, `"E_NONE"` it can talk

**Called by** 2 functions of the game's Blueprints, in `BP_TalkCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetTalkResult

Gives how the talk ended and what became of the demon.

```lua
GetTalkResult() -> TalkResultInfo
```

**Gives** [TalkResultInfo](../structs.md#talkresultinfo)

**Called by** 4 functions of the game's Blueprints, in `BattleCharAction`, `BattleMain`, `BP_TalkCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetTalkScoutTable

Gives a question with its answers.

```lua
GetTalkScoutTable(talkId: integer) -> boolean, Table: TalkScoutTable
```

| Takes | Type | |
| --- | --- | --- |
| `talkId` | integer | the question, from 1 to `GetTalkScoutTableMax` |

**Gives** false if there is none

**Called by** 2 functions of the game's Blueprints, in `BP_TalkCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetTalkScoutTableMax

Tells how many questions the demon's voice has.

```lua
GetTalkScoutTableMax() -> integer
```

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### GetTalkSelectLineNum

Tells how many lines a text has.

```lua
GetTalkSelectLineNum(Text: text) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `Text` | text |  |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### GetTalkSelectLineText

Gives a text as its lines.

```lua
GetTalkSelectLineText(Text: text) -> list of text
```

| Takes | Type | |
| --- | --- | --- |
| `Text` | text |  |

**Gives** list of text

**Called by** no Blueprint of the game.

*Read in its code.*

### GetTalkWantMoneyTable

Gives how much Macca a demon of a level asks for, before the rates.

```lua
GetTalkWantMoneyTable(Level: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `Level` | integer | from 1 to 150 |

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### GetWantReduceUniqueDevil

Gives the number of the demon that did.

```lua
GetWantReduceUniqueDevil() -> integer
```

**Gives** integer

**Called by** 3 functions of the game's Blueprints, in `BP_TalkCtrl`, `BP_TalkDebug_FreeCameraActor_Unique`, `BP_TalkDebug_UniqueSkillDevilTransform`.

*Read in its code. From the game's own Blueprints that use it.*

### HaveGodParam

Tells whether a Miracle that matters in talks is active.

```lua
HaveGodParam(godParam: ETalkGodParam) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `godParam` | [ETalkGodParam](../enums.md#etalkgodparam) | `"SAFETY"` Pacification, `"NKM_UNCONDITIONAL"` Divine Persuasion, `"LEVEL_OK"` Divine Eminence, `"BIBLE_DEVIL"` Timeless Alliance, `"BEGLIFE"` and the ones after it the Deathly Aura, `"WANT_MONEY_DEC_1"` and `"WANT_MONEY_DEC_2"` Frugal Soul |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_TalkCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### IsApologyWaitFlag

Tells whether this kind of demon may say sorry for the last talk.

```lua
IsApologyWaitFlag() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_TalkCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### IsEasyMode

Tells whether the demon is below level 12. Such demons are easier to win.

```lua
IsEasyMode() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

**See** [`LotWantReaction`](#lotwantreaction)

*Read in its code. Seen in the running game.*

### IsLevelWaitFlag

Tells whether this kind of demon waits for your level.

```lua
IsLevelWaitFlag() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_TalkCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### IsMoneyPaidTotalAchieved

Tells whether you gave 100,000 Macca or more.

```lua
IsMoneyPaidTotalAchieved() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### IsQuestionNoChoice

Tells whether the question has no answers to choose from.

```lua
IsQuestionNoChoice() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_TalkCtrl`.

*From the game's own Blueprints that use it.*

### IsScoutSuccessAchieved

Tells whether you won over 30 demons or more.

```lua
IsScoutSuccessAchieved() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### IsStockWaitFlag

Tells whether this kind of demon waits for a free place.

```lua
IsStockWaitFlag() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_TalkCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### LotApologyWaitFlag

Draws whether it does: 80 %.

```lua
LotApologyWaitFlag() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_TalkCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### LotBegLifeIncenseItem

Draws the incense it hands over when you ask for that: the Miracle for it is needed.

```lua
LotBegLifeIncenseItem() -> outItemID: integer, outItemNum: integer
```

**Gives** the item and how many

**Called by** 1 function of the game's Blueprints, in `BP_TalkCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### LotFriendTalkGift

Draws what a demon of a kind you have gives you: an item 10 %, Macca 25 %, both 5 %.

```lua
LotFriendTalkGift() -> outItemID: integer, outMoney: integer
```

**Gives** an item, 0 for none, and an amount of Macca, 0 for none

**Called by** 1 function of the game's Blueprints, in `BP_TalkCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### LotFriendTalkHeal

Draws whether it heals the protagonist instead. It needs the Miracle that allows it; the more HP and MP are missing, the likelier it is.

```lua
LotFriendTalkHeal() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_TalkCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### LotHeroBadStatus

Draws whether an ailment keeps the protagonist from speaking: 50 % when confused, 50 % when charmed.

```lua
LotHeroBadStatus() -> E_TALK_HERO_BST_TYPE
```

**Gives** [E_TALK_HERO_BST_TYPE](../enums.md#e_talk_hero_bst_type)

**Called by** 1 function of the game's Blueprints, in `BP_TalkCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### LotMercyRepeat

Draws whether the demon that offered to let you go asks once more: 30 % after the first and 30 % after the second payment. Never without Macca.

```lua
LotMercyRepeat(mercyRepeatCount: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `mercyRepeatCount` | integer | how often it asked before |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_TalkCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### LotNkmUnconditionalProc

Draws whether the demon joins without a talk, by the Miracle Divine Persuasion.

```lua
LotNkmUnconditionalProc() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_TalkCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### LotQuestionA

Draws the first question of the talk.

```lua
LotQuestionA()
```

**Called by** 1 function of the game's Blueprints, in `BP_TalkCtrl`.

*From the game's own Blueprints that use it.*

### LotQuestionB

Draws the second question of the talk.

```lua
LotQuestionB()
```

**Called by** 1 function of the game's Blueprints, in `BP_TalkCtrl`.

*From the game's own Blueprints that use it.*

### LotQuestionGiftItem

Draws an item the demon gives for a good answer.

```lua
LotQuestionGiftItem() -> outItemID: integer, outItemNum: integer
```

**Gives** `outItemID` (integer), `outItemNum` (integer)

**Called by** 1 function of the game's Blueprints, in `BP_TalkCtrl`.

*From the game's own Blueprints that use it.*

### LotQuestionGiftMoney

Gives how much Macca it gives for a good answer: 10 % of what a demon of its level asks for.

```lua
LotQuestionGiftMoney() -> integer
```

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_TalkCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### LotQuestionReaction

Draws how the demon takes your answer. For wrong answers the chances are 30 % as high when the demon is below level 12.

```lua
LotQuestionReaction(choiceIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `choiceIndex` | integer | the answer, from 1 |

**Called by** 1 function of the game's Blueprints, in `BP_TalkCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### LotQuiz

Draws whether the demon asks "Who am I?" with a picture, and which demon it shows. [The rule](../rules/negotiation.md#the-guessing-game).

```lua
LotQuiz()
```

**Called by** 1 function of the game's Blueprints, in `BP_TalkCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### LotSafetyProc

Draws whether a talk that went wrong is saved. [The rule](../rules/negotiation.md#what-saves-a-talk).

```lua
LotSafetyProc() -> boolean
```

**Gives** true if it is; `GetSafetyProcType` says by what

**Called by** 1 function of the game's Blueprints, in `BP_TalkCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### LotWantKind

Draws what the demon asks for next. [The rule](../rules/negotiation.md#what-a-demon-asks-for).

```lua
LotWantKind() -> E_TALK_WANT_KIND
```

**Gives** `"WANT_ITEM"`, `"WANT_MONEY"`, `"WANT_HP"`, `"WANT_MP"`, `"WANT_MASEKI"` Life Stones, or `"WANT_MONEY_DEAL"` twice the Macca and it is content

**Called by** 1 function of the game's Blueprints, in `BP_TalkCtrl`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### LotWantReaction

Draws what the demon does with your answer. [The rule](../rules/negotiation.md#what-it-does-with-your-answer).

```lua
LotWantReaction() -> E_TALK_WANT_REAC
```

**Gives** `"WANT_REAC_SUC"` content, `"WANT_REAC_NEXT"` asks again, `"WANT_REAC_END_USE_PRESS"` ends the talk, `"WANT_REAC_LEAVE"` leaves, `"WANT_REAC_ENEMY_TURN"` attacks

**Called by** 1 function of the game's Blueprints, in `BP_TalkCtrl`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### LotWantReduceUniqueSkill

Draws whether one of your demons steps forward with its skill and makes the wish smaller: 50 % for each that can. [The rule](../rules/negotiation.md#how-much-hp-mp-and-life-stones).

```lua
LotWantReduceUniqueSkill() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_TalkCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### MakeUpMythProcessTable

Takes over the steps of a special conversation.

```lua
MakeUpMythProcessTable(pObject: Object)
```

| Takes | Type | |
| --- | --- | --- |
| `pObject` | Object | its table |

**Called by** 1 function of the game's Blueprints, in `BP_TalkCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### MakeUpTalkToneTable

Takes over the questions of a voice.

```lua
MakeUpTalkToneTable(pAsset: MMIAsset)
```

| Takes | Type | |
| --- | --- | --- |
| `pAsset` | MMIAsset | the table |

**Called by** no Blueprint of the game.

*Read in its code.*

### MakeUpTalkToneTable_Object

The same as `MakeUpTalkToneTable`, for an object.

```lua
MakeUpTalkToneTable_Object(pObject: Object)
```

| Takes | Type | |
| --- | --- | --- |
| `pObject` | Object | the table |

**Called by** 2 functions of the game's Blueprints, in `BP_TalkCtrl`.

*From the game's own Blueprints that use it.*

### MythFindMatch

Looks for a [special conversation](../words.md) this kind of demon has with one of your party that did not happen yet.

```lua
MythFindMatch() -> integer
```

**Gives** its number, 0 for none

**Called by** 1 function of the game's Blueprints, in `BP_TalkCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### MythGetProcessCount

Tells how many steps the special conversation has.

```lua
MythGetProcessCount() -> integer
```

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code.*

### MythGetProcessData

Gives one step of the special conversation: who speaks, the voice, the movement and the camera.

```lua
MythGetProcessData(MessageID: integer) -> TalkMythProcess
```

| Takes | Type | |
| --- | --- | --- |
| `MessageID` | integer | the step, from 0 |

**Gives** [TalkMythProcess](../structs.md#talkmythprocess)

**Called by** 2 functions of the game's Blueprints, in `BP_TalkCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### MythSetHappenedFlag

Notes that a special conversation happened. It never comes again.

```lua
MythSetHappenedFlag(mythId: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `mythId` | integer | the conversation |

**Called by** 1 function of the game's Blueprints, in `BP_TalkCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### MythSetInfo

Begins a special conversation.

```lua
MythSetInfo(mythId: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `mythId` | integer | from `MythFindMatch` |

**Called by** 1 function of the game's Blueprints, in `BP_TalkCtrl`.

*From the game's own Blueprints that use it.*

### PlayDevilVoice

Plays a sound of the demon's voice.

```lua
PlayDevilVoice(Talker: Actor, DevilTalkVoice: EDevilTalkVoice, Socket: name, bDontAttachToTalker: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `Talker` | Actor | the demon |
| `DevilTalkVoice` | [EDevilTalkVoice](../enums.md#edeviltalkvoice) | which sound |
| `Socket` | name | the part of the body it comes from |
| `bDontAttachToTalker` | boolean | true: the sound stays where it began |

**Called by** 3 functions of the game's Blueprints, in `BP_TalkCtrl`.

*From the game's own Blueprints that use it.*

### ResetWaitFlag

Forgets the three notes of this kind of demon.

```lua
ResetWaitFlag()
```

**Called by** 1 function of the game's Blueprints, in `BP_TalkCtrl`.

**See** [`SetLevelWaitFlag`](#setlevelwaitflag), [`SetStockWaitFlag`](#setstockwaitflag), [`SetApologyWaitFlag`](#setapologywaitflag)

*Read in its code. From the game's own Blueprints that use it.*

### ReturnToAPart

Puts the talk back to where it began to ask questions.

```lua
ReturnToAPart()
```

**Called by** 1 function of the game's Blueprints, in `BP_TalkCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SafetyRepeatWant

Does nothing in the retail game.

```lua
SafetyRepeatWant()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### SetApologyWaitFlag

Notes that a talk with this kind of demon failed, so that the next one may say sorry.

```lua
SetApologyWaitFlag(flag: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `flag` | boolean | true while it does |

**Called by** 1 function of the game's Blueprints, in `BP_TalkCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetCharaNameByID

Puts the speaker's name into the window for a message.

```lua
SetCharaNameByID(ScriptMessageAsset: ScriptMessageAsset, MessageID: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `ScriptMessageAsset` | ScriptMessageAsset | the messages |
| `MessageID` | integer | the message's number |

**Called by** 1 function of the game's Blueprints, in `BP_TalkCtrl`.

*From the game's own Blueprints that use it.*

### SetCharaNameByIdAndDevil

Puts a demon's name into the window for a message.

```lua
SetCharaNameByIdAndDevil(ScriptMessageAsset: ScriptMessageAsset, MessageID: integer, DevilID: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `ScriptMessageAsset` | ScriptMessageAsset | the messages |
| `MessageID` | integer | the message's number |
| `DevilID` | integer | the demon |

**Called by** 1 function of the game's Blueprints, in `BP_TalkCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetCharaNameByLabel

Puts the speaker's name into the window for a message.

```lua
SetCharaNameByLabel(ScriptMessageAsset: ScriptMessageAsset, MessageLabel: name)
```

| Takes | Type | |
| --- | --- | --- |
| `ScriptMessageAsset` | ScriptMessageAsset | the messages |
| `MessageLabel` | name | the message's name |

**Called by** 1 function of the game's Blueprints, in `BP_TalkCtrl`.

*From the game's own Blueprints that use it.*

### SetLevelWaitFlag

Notes that the demon agreed but waits until your level is high enough. The next talk with its kind goes on from there.

```lua
SetLevelWaitFlag(flag: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `flag` | boolean | true while it waits |

**Called by** 1 function of the game's Blueprints, in `BP_TalkCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetMercyRepeatCount

Notes how often it asked, for `CalcMercyMoney`.

```lua
SetMercyRepeatCount(mercyRepeatCount: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `mercyRepeatCount` | integer | the number |

**Called by** 1 function of the game's Blueprints, in `BP_TalkCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetQuizSuccess

Notes whether the guess was right.

```lua
SetQuizSuccess(IsSuccess: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `IsSuccess` | boolean | true if it was |

**Called by** 1 function of the game's Blueprints, in `BP_TalkCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetSafetyHappened

Counts one use of a rescue. Each has its limit in a talk.

```lua
SetSafetyHappened(safetyType: E_TALK_SAFETY_TYPE)
```

| Takes | Type | |
| --- | --- | --- |
| `safetyType` | [E_TALK_SAFETY_TYPE](../enums.md#e_talk_safety_type) | which one |

**Called by** 1 function of the game's Blueprints, in `BP_TalkCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetStockWaitFlag

Notes that the demon agreed but there was no place for it. The next talk with its kind goes on from there.

```lua
SetStockWaitFlag(flag: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `flag` | boolean | true while it waits |

**Called by** 1 function of the game's Blueprints, in `BP_TalkCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetTalkResultEndType

Notes how the talk ends, for the battle.

```lua
SetTalkResultEndType(endType: E_TALK_END_TYPE)
```

| Takes | Type | |
| --- | --- | --- |
| `endType` | [E_TALK_END_TYPE](../enums.md#e_talk_end_type) | `"E_TALK_END_USE_PRESS"` it costs icons, `"E_TALK_END_NO_PRESS"` it costs none, `"E_TALK_END_ENEMY_TURN"` the enemies' turn begins, `"E_TALK_END_ENEMY_LEAVE"` the enemies let you go, `"E_TALK_END_FRIEND_ESCAPE"` a demon like yours leaves |

**Called by** 2 functions of the game's Blueprints, in `BP_TalkCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetTalkResultTargetStatus

Notes what becomes of the demon, for the battle.

```lua
SetTalkResultTargetStatus(targetStatus: E_TALK_RESULT_TARGET_STATUS)
```

| Takes | Type | |
| --- | --- | --- |
| `targetStatus` | [E_TALK_RESULT_TARGET_STATUS](../enums.md#e_talk_result_target_status) | `"TARGET_STATUS_SCOUT"` it joins, `"TARGET_STATUS_LEAVE"` it leaves, `"TARGET_STATUS_NONE"` it stays |

**Called by** 2 functions of the game's Blueprints, in `BP_TalkCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### SetWantAction

Notes your answer to its wish, for `LotWantReaction`.

```lua
SetWantAction(ac: E_TALK_WANT_AC)
```

| Takes | Type | |
| --- | --- | --- |
| `ac` | [E_TALK_WANT_AC](../enums.md#e_talk_want_ac) | `"WANT_AC_YES"` "Very well", `"WANT_AC_OTHER"` "Ask for something else", `"WANT_AC_NOT_HAVE"` "I don't have that", `"WANT_AC_SHORTCUT"` "That should be enough", `"WANT_AC_CARD"` a Gold Card |

**Called by** 1 function of the game's Blueprints, in `BP_TalkCtrl`.

*From the game's own Blueprints that use it. Seen in the running game.*

### SubWant

Takes what the demon asked for from you.

```lua
SubWant()
```

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### UpdateStartInfo

Begins with a demon: takes its number, level and mood from the battle and empties what the last talk left.

```lua
UpdateStartInfo(pBattleMain: Object)
```

| Takes | Type | |
| --- | --- | --- |
| `pBattleMain` | Object | the battle |

**Called by** 1 function of the game's Blueprints, in `BP_TalkCtrl`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `m_TalkStartInfo` | [TalkStartInfo](../structs.md#talkstartinfo) | how the talk began: with which demon and who spoke first | `BP_TalkCtrl` |
| `m_DevilID` | integer | the demon's number, level, race and alignment | `BP_TalkCtrl`, `BP_TalkDebug_FreeCameraActor_Unique` |
| `m_DevilLevel` | integer | the demon's number, level, race and alignment |  |
| `m_DevilGroup` | integer | the demon's number, level, race and alignment |  |
| `m_DevilAttr1` | integer | the demon's number, level, race and alignment |  |
| `m_DevilCharacterNameIndex` | integer | the number of its name |  |
| `m_MoonTemperData` | [E_TALK_MOON_TEMPER_DATA](../enums.md#e_talk_moon_temper_data) | the phase of the moon, as the talk counts it | `BP_TalkCtrl` |
| `m_MoonTemperStatus` | [E_TALK_MOON_TEMPER_STATUS](../enums.md#e_talk_moon_temper_status) | [what the moon does to it](../rules/negotiation.md#its-mood-and-the-moon) | `BP_TalkCtrl` |
| `m_QuestionPart` | [E_TALK_QUESTION_PART](../enums.md#e_talk_question_part) | which of its questions it is at | `BP_TalkCtrl` |
| `m_QuestionId` | integer | the question | `BP_TalkCtrl` |
| `m_JudgeParam` | [E_TALK_JUDGE_PARAM](../enums.md#e_talk_judge_param) | the stat of yours that decides how it takes the answer; `JUDGE_NONE` if none does | `BP_TalkCtrl` |
| `m_ReactionDebugIndex` | integer | a reaction the makers' test menu asked for; -1 none | `BP_TalkCtrl` |
| `m_ReactionInfo` | [TalkReactionTable](../structs.md#talkreactiontable) | its reaction to your answer | `BP_TalkCtrl` |
| `m_WantKind` | [E_TALK_WANT_KIND](../enums.md#e_talk_want_kind) | what it wants now, and what it wanted before: an item, a gem, Macca, HP or MP | `BP_TalkCtrl` |
| `m_WantKindPrev` | [E_TALK_WANT_KIND](../enums.md#e_talk_want_kind) | what it wants now, and what it wanted before: an item, a gem, Macca, HP or MP |  |
| `m_WantRepeatCount` | integer | how many wishes it had |  |
| `m_WantYesCount` | integer | how many you granted | `BP_TalkCtrl` |
| `m_WantOtherCount` | integer | how often you answered something else |  |
| `m_WantNotHaveCount` | integer | how often you did not have it |  |
| `m_WantAc` | [E_TALK_WANT_AC](../enums.md#e_talk_want_ac) | your answer | `BP_TalkCtrl` |
| `m_WantReac` | [E_TALK_WANT_REAC](../enums.md#e_talk_want_reac) | what it does with it | `BP_TalkCtrl` |
| `m_MoneyPaid` | boolean | whether you gave Macca |  |
| `m_WantItemId` | integer | the item it wants, how many, and how good it is | `BP_TalkCtrl` |
| `m_WantItemNum` | integer | the item it wants, how many, and how good it is | `BP_TalkCtrl` |
| `m_WantItemRank` | integer | the item it wants, how many, and how good it is |  |
| `m_WantMoney` | integer | the Macca it wants | `BP_TalkCtrl` |
| `m_WantHP` | integer | the HP and MP it wants, and how much of yours that is | `BP_TalkCtrl` |
| `m_WantMP` | integer | the HP and MP it wants, and how much of yours that is | `BP_TalkCtrl` |
| `m_WantHPMPRank` | integer | the HP and MP it wants, and how much of yours that is | `BP_TalkCtrl` |
| `m_WantReduceItemId` | integer | the smaller wish it makes when you refuse | `BP_TalkCtrl` |
| `m_WantReduceItemNum` | integer | the smaller wish it makes when you refuse | `BP_TalkCtrl` |
| `m_WantReduceMoney` | integer | the smaller wish it makes when you refuse | `BP_TalkCtrl` |
| `m_WantReduceHP` | integer | the smaller wish it makes when you refuse | `BP_TalkCtrl` |
| `m_WantReduceMP` | integer | the smaller wish it makes when you refuse | `BP_TalkCtrl` |
| `m_WantReduceHPMPRank` | integer | the smaller wish it makes when you refuse | `BP_TalkCtrl` |
| `m_bWantReduce` | boolean | whether it makes one |  |
| `m_WantReduceUniqueDevilList_1` | list of integer | demons that ask in a way of their own, in two lists |  |
| `m_WantReduceUniqueDevilList_2` | list of integer | demons that ask in a way of their own, in two lists |  |
| `m_WantReduceUniqueDevilId` | integer | the one of them who does |  |
| `m_TalkResult` | [TalkResultInfo](../structs.md#talkresultinfo) | how the talk ended |  |
| `m_FundCount` | integer | how often you demanded Macca from a demon that begs for its life | `BP_TalkCtrl` |
| `m_FundMoney` | integer | how much it gives now | `BP_TalkCtrl` |
| `m_FundTotalMoney` | integer | how much it gave in all | `BP_TalkCtrl` |
| `m_UtsusemiItemId` | integer | the Essence it gives |  |
| `m_UtsusemiHide` | boolean | whether that is not shown | `BP_TalkCtrl` |
| `m_MercyRepeatCount` | integer | how often a demon that lets you go asked for Macca | `BP_TalkCtrl` |
| `m_NkmUnconditionalMode` | boolean | whether it joins without a talk | `BP_TalkCtrl` |
| `m_MythId` | integer | the special conversation; 0 none | `BP_TalkCtrl` |
| `m_MythFriendId` | integer | the two demons in it | `BP_TalkCtrl` |
| `m_MythEnemyId` | integer | the two demons in it | `BP_TalkCtrl` |
| `m_MythNextMessageIndex` | integer | its next step | `BP_TalkCtrl` |
| `m_MythItemId` | integer | the item it gives |  |
| `m_bQuizMode` | boolean | whether the demon asks a quiz | `BP_TalkCtrl`, `BP_TalkDebug_FreeCameraActor_Quiz` |
| `m_QuizDevilId` | integer | the demon who asks | `BP_TalkCtrl`, `BP_TalkDebug_FreeCameraActor_Quiz` |
| `m_QuizChoices` | list of integer | the answers | `BP_TalkCtrl` |
| `m_IsQuizSuccess` | boolean | whether yours was right | `BP_TalkCtrl` |
| `m_pTalkToneTable` | TalkToneTable | the words for its way of talking |  |
| `m_pBattleMain` | Object | the battle |  |
| `m_MythProcessTable` | [TalkMythProcessTable](../structs.md#talkmythprocesstable) | the steps of the special conversation |  |
