# The battle itself

`/Script/Project.BattleMainWorkBase`, a kind of `Actor`.

The actor `BattleMain` runs a battle. It exists only while one lasts, and holds what belongs to the whole fight: the step it is in, the Press Turn icons, the encounter and marks for what happened. Its parts are other objects, such as the fighters (`BattlePartySystem`), the rules (`BattleCalc`) and the enemies' decisions (`BattleAICommand`).

```lua
local battle = unreal.class("/Game/Blueprints/Battle/FrameWork/Actors/BattleMain.BattleMain_C")

battle.BP_StepFuncSetTurnChange.on("post", function(call)
    local enemies = unreal.object.call(call.self, "BI_CheckBattleFlag", "E_BTL_STAT_ENEMYTURN")
    local icons = unreal.object.call(call.self, "GetPressIcon")
    infinifusion.log(enemies and "the enemies' turn" or "your turn", icons.m_PressPointHalf, "icons")
end)

battle.BP_StepFuncSetResult.on("post", function()
    infinifusion.log("the battle is won")
end)
```

Every step of a battle has two events a mod can watch this way: `BP_StepFuncSet…` runs once as the step begins, `BP_StepFuncSeq…` every frame while it lasts. Watch them on `BattleMain_C`, as here; on `BattleMainWorkBase` they are never called.

**The steps.** A battle goes from one [`E_BTL_STEP`](../enums.md#e_btl_step) to the next. Around each turn they are `TURN_CHANGE`, `TURN_START_EVENT`, `PRESS_PRE`, then for each action `ACTION_PRE`, `ACTION`, `ACTION_EVENT`, `ACTION_AFTER`, `CHECK_END`, `CHECK_TURN`, and at last `TURN_END`. After the last enemy come `RENZOKU` (another battle follows) or `END_EVENT` and `RESULT`.

**The rules** behind the icons, who goes first and the rest are in [The rules of battle](../rules/battle.md).

## The makers' test marks

The makers left marks that change a battle for their tests, and most still work in the game you buy. They are handy to test a mod. A mark holds until the battle ends:

```lua
battle.BP_StepFuncSetTurnChange.on("pre", function(call)
    unreal.object.call(call.self, "AddBattleDebugFlag2", "E_NODAMAGE_ONLY_HERO")
end)
```

| `AddBattleDebugFlag` | Seen in the game |
| --- | --- |
| `E_BTL_STAT_DAM0_ENEMY`, `E_BTL_STAT_DAM0_PLAYER` | Enemies take no damage; your side takes none |
| `E_BTL_STAT_DAMAGE99999` | Every hit, of both sides, takes all HP |
| `E_BTL_STAT_DEBUG_CRITICAL_P`, `E_BTL_STAT_DEBUG_CRITICAL_E` | Every hit of your side is critical if it can be; every hit of the enemies |
| `E_BTL_STAT_DEBUG_AVOID_E`, `E_BTL_STAT_DEBUG_AVOID_P` | The enemies avoid everything; your side does |
| `E_BTL_STAT_DEBUG_SKIP_RESULT` | A won battle ends without its results: no experience, no Macca, no items |
| `E_BTL_STAT_NO_DEATH` | Nothing: fighters fall as usual |

| `AddBattleDebugFlag2` | Seen in the game |
| --- | --- |
| `BTL_STAT_DEBUG_2_PLAYERFIRST`, `BTL_STAT_DEBUG_2_ENEMYFIRST` | Your side always goes first; the enemies do |
| `E_NODAMAGE_ONLY_HERO` | The protagonist takes no damage |
| `BTL_STAT_DEBUG_2_NODAMAGE`, `BTL_STAT_DEBUG_2_ALLMISS` | Nobody takes damage; every attack misses |
| `BTL_STAT_DEBUG_2_ALLBLOCK`, `BTL_STAT_DEBUG_2_ALLHANSYA`, `BTL_STAT_DEBUG_2_ALLABS` | Every attack is blocked, repelled or drained |
| `E_BTL_STAT_DEBUG_2_NOPRESS` | No action costs an icon, so a side's turn does not end |
| `E_FORCE_RENZOKU_ENCOUNT` | [Another battle](../rules/battle.md#another-battle-at-once) follows without the draw, if demons nearby can join (read in the code) |
| `E_NO_UPLIFTING_GAUGE` | The Magatsuhi gauge stays as it is |

The rest of [`E_BTL_STATE_DEBUG`](../enums.md#e_btl_state_debug) and [`E_BTL_STATE_DEBUG_2`](../enums.md#e_btl_state_debug_2) was not tried. Some belong to the makers' menu, which the game you buy does not have.

| Function | What it does |
| --- | --- |
| [`AddBattleDebugFlag`](#addbattledebugflag) | Sets a test mark of the makers. [Which of them work](BattleMainWorkBase.md#the-makers-test-marks) is below. |
| [`AddBattleDebugFlag2`](#addbattledebugflag2) | Sets a test mark of the makers from the second set. [Which of them work](BattleMainWorkBase.md#the-makers-test-marks) is below. |
| [`AddBattleFlag`](#addbattleflag) | Sets a mark of the battle. |
| [`AddBattleFlag2`](#addbattleflag2) | Sets a mark of the second set. |
| [`AddEscapeCnt`](#addescapecnt) | Counts a try to flee. |
| [`AddPressIconTypeGodParam`](#addpressicontypegodparam) | Tells which icon a Miracle adds. In this game always none. |
| [`BattleSeqStart`](#battleseqstart) | Starts the battle that a description names. It does nothing if one runs already. |
| [`BattleUpdate`](#battleupdate) | Takes the battle one step further. The game calls it every frame. |
| [`BI_GetStep`](#bi_getstep) | Tells the step the battle is in. |
| [`BossRush_Reset`](#bossrush_reset) | Forgets what the last boss of the Boss Rush left: effects, and who has lived on by a skill. |
| [`BP_ActionPreActCheckBattleEnd`](#bp_actionpreactcheckbattleend) | Before an action: checks whether the battle is over. |
| [`BP_ActionPreActEndByBadStatusTask`](#bp_actionpreactendbybadstatustask) | Before an action: ends the turn of a fighter whose ailment keeps them from acting. |
| [`BP_ActionPreBadStatusCureTask`](#bp_actionprebadstatuscuretask) | Before an action: lets ailments pass. |
| [`BP_ActionPreCamChangeTask`](#bp_actionprecamchangetask) | Before an action: turns the camera to the fighter. |
| [`BP_ActionPreTaskWait`](#bp_actionpretaskwait) | Before an action: waits until what came before is done. |
| [`BP_BattleSeqStart`](#bp_battleseqstart) | Runs as the battle starts, before its first step. |
| [`BP_DebugBattleOnlySetting`](#bp_debugbattleonlysetting) | Sets up a battle the makers started without the rest of the game. |
| [`BP_SeqStepFuncEnemyTurnStartReturn`](#bp_seqstepfuncenemyturnstartreturn) | Runs every frame of this step: enemies with the mark for it leave the battle at the start of a turn. |
| [`BP_SetStepFuncEnemyTurnStartReturn`](#bp_setstepfuncenemyturnstartreturn) | Runs once as this step begins: enemies with the mark for it leave the battle at the start of a turn. |
| [`BP_StepFuncSeqAction`](#bp_stepfuncseqaction) | Runs every frame of this step: the action itself. |
| [`BP_StepFuncSeqActionAfter`](#bp_stepfuncseqactionafter) | Runs every frame of this step: what follows an action, such as the damage of ailments. |
| [`BP_StepFuncSeqActionEvent`](#bp_stepfuncseqactionevent) | Runs every frame of this step: the scene a boss may have after an action. |
| [`BP_StepFuncSeqActionPre`](#bp_stepfuncseqactionpre) | Runs every frame of this step: what comes before an action: ailments, the camera. |
| [`BP_StepFuncSeqCheckEnd`](#bp_stepfuncseqcheckend) | Runs every frame of this step: the check whether a side has fallen. |
| [`BP_StepFuncSeqCheckTurn`](#bp_stepfuncseqcheckturn) | Runs every frame of this step: the check whether icons are left. |
| [`BP_StepFuncSeqEndEvent`](#bp_stepfuncseqendevent) | Runs every frame of this step: the scene a boss may have after the battle. |
| [`BP_StepFuncSeqEnemyTurnEndReturn`](#bp_stepfuncseqenemyturnendreturn) | Runs every frame of this step: enemies with the mark for it leave the battle at the end of a turn. |
| [`BP_StepFuncSeqEnemyUplifting`](#bp_stepfuncseqenemyuplifting) | Runs every frame of this step: an enemy gathers Magatsuhi. |
| [`BP_StepFuncSeqEscape`](#bp_stepfuncseqescape) | Runs every frame of this step: a flight. |
| [`BP_StepFuncSeqGameOver`](#bp_stepfuncseqgameover) | Runs every frame of this step: a defeat. |
| [`BP_StepFuncSeqInochigoi`](#bp_stepfuncseqinochigoi) | Runs every frame of this step: an enemy that begs for its life. |
| [`BP_StepFuncSeqMercyTalk`](#bp_stepfuncseqmercytalk) | Runs every frame of this step: an enemy that offers to let you go. |
| [`BP_StepFuncSeqPre`](#bp_stepfuncseqpre) | Runs every frame of this step: the step before the opening. |
| [`BP_StepFuncSeqPressPre`](#bp_stepfuncseqpresspre) | Runs every frame of this step: the choice of an action: the player's menu, or an enemy's decision. |
| [`BP_StepFuncSeqReady`](#bp_stepfuncseqready) | Runs every frame of this step: the step that readies the battle. |
| [`BP_StepFuncSeqRenzokuEncount`](#bp_stepfuncseqrenzokuencount) | Runs every frame of this step: the next battle that follows at once. |
| [`BP_StepFuncSeqResult`](#bp_stepfuncseqresult) | Runs every frame of this step: the results: experience, Macca, items. |
| [`BP_StepFuncSeqStartEvent`](#bp_stepfuncseqstartevent) | Runs every frame of this step: the battle's opening scene. |
| [`BP_StepFuncSeqTalkEndFriend`](#bp_stepfuncseqtalkendfriend) | Runs every frame of this step: a talk ended the battle because a demon joined. |
| [`BP_StepFuncSeqTurnChange`](#bp_stepfuncseqturnchange) | Runs every frame of this step: the change to the other side's turn; `BI_CheckBattleFlag("E_BTL_STAT_ENEMYTURN")` tells whose it is. |
| [`BP_StepFuncSeqTurnEnd`](#bp_stepfuncseqturnend) | Runs every frame of this step: the end of a side's turn. |
| [`BP_StepFuncSeqTurnEndEvent`](#bp_stepfuncseqturnendevent) | Runs every frame of this step: the scene a boss may have as a turn ends. |
| [`BP_StepFuncSeqTurnStartEvent`](#bp_stepfuncseqturnstartevent) | Runs every frame of this step: the scene a boss may have as a turn begins. |
| [`BP_StepFuncSeqUpliftingTurn`](#bp_stepfuncsequpliftingturn) | Runs every frame of this step: the Magatsuhi effect over the protagonist. |
| [`BP_StepFuncSetAction`](#bp_stepfuncsetaction) | Runs once as this step begins: the action itself. |
| [`BP_StepFuncSetActionAfter`](#bp_stepfuncsetactionafter) | Runs once as this step begins: what follows an action, such as the damage of ailments. |
| [`BP_StepFuncSetActionEvent`](#bp_stepfuncsetactionevent) | Runs once as this step begins: the scene a boss may have after an action. |
| [`BP_StepFuncSetActionPre`](#bp_stepfuncsetactionpre) | Runs once as this step begins: what comes before an action: ailments, the camera. |
| [`BP_StepFuncSetCheckEnd`](#bp_stepfuncsetcheckend) | Runs once as this step begins: the check whether a side has fallen. |
| [`BP_StepFuncSetCheckTurn`](#bp_stepfuncsetcheckturn) | Runs once as this step begins: the check whether icons are left. |
| [`BP_StepFuncSetEndEvent`](#bp_stepfuncsetendevent) | Runs once as this step begins: the scene a boss may have after the battle. |
| [`BP_StepFuncSetEnemyTurnEndReturn`](#bp_stepfuncsetenemyturnendreturn) | Runs once as this step begins: enemies with the mark for it leave the battle at the end of a turn. |
| [`BP_StepFuncSetEnemyUplifting`](#bp_stepfuncsetenemyuplifting) | Runs once as this step begins: an enemy gathers Magatsuhi. |
| [`BP_StepFuncSetEscape`](#bp_stepfuncsetescape) | Runs once as this step begins: a flight. |
| [`BP_StepFuncSetGameOver`](#bp_stepfuncsetgameover) | Runs once as this step begins: a defeat. |
| [`BP_StepFuncSetInochigoi`](#bp_stepfuncsetinochigoi) | Runs once as this step begins: an enemy that begs for its life. |
| [`BP_StepFuncSetMercyTalk`](#bp_stepfuncsetmercytalk) | Runs once as this step begins: an enemy that offers to let you go. |
| [`BP_StepFuncSetPre`](#bp_stepfuncsetpre) | Runs once as this step begins: the step before the opening. |
| [`BP_StepFuncSetPressPre`](#bp_stepfuncsetpresspre) | Runs once as this step begins: the choice of an action: the player's menu, or an enemy's decision. |
| [`BP_StepFuncSetReady`](#bp_stepfuncsetready) | Runs once as this step begins: the step that readies the battle. |
| [`BP_StepFuncSetRenzokuEncount`](#bp_stepfuncsetrenzokuencount) | Runs once as this step begins: the next battle that follows at once. |
| [`BP_StepFuncSetResult`](#bp_stepfuncsetresult) | Runs once as this step begins: the results: experience, Macca, items. |
| [`BP_StepFuncSetStartEvent`](#bp_stepfuncsetstartevent) | Runs once as this step begins: the battle's opening scene. |
| [`BP_StepFuncSetTalkEndFriend`](#bp_stepfuncsettalkendfriend) | Runs once as this step begins: a talk ended the battle because a demon joined. |
| [`BP_StepFuncSetTurnChange`](#bp_stepfuncsetturnchange) | Runs once as this step begins: the change to the other side's turn; `BI_CheckBattleFlag("E_BTL_STAT_ENEMYTURN")` tells whose it is. |
| [`BP_StepFuncSetTurnEnd`](#bp_stepfuncsetturnend) | Runs once as this step begins: the end of a side's turn. |
| [`BP_StepFuncSetTurnEndEvent`](#bp_stepfuncsetturnendevent) | Runs once as this step begins: the scene a boss may have as a turn ends. |
| [`BP_StepFuncSetTurnStartEvent`](#bp_stepfuncsetturnstartevent) | Runs once as this step begins: the scene a boss may have as a turn begins. |
| [`BP_StepFuncSetUpliftingTurn`](#bp_stepfuncsetupliftingturn) | Runs once as this step begins: the Magatsuhi effect over the protagonist. |
| [`BP_TickCheckDebugMenu`](#bp_tickcheckdebugmenu) | Reads the makers' menu every frame. The retail game has no such menu. |
| [`BP_TickMainCalcAfter`](#bp_tickmaincalcafter) | Runs every frame of a battle, after the step. |
| [`CheckAddBossRushEventEncountID`](#checkaddbossrusheventencountid) | Tells whether the encounter is one of the bosses 42 to 53 or 89, which were added to the Boss Rush. |
| [`CheckBattleDebugFlag`](#checkbattledebugflag) | Tells whether a test mark of the makers is set. See `AddBattleDebugFlag`. |
| [`CheckBattleDebugFlag2`](#checkbattledebugflag2) | Tells whether a test mark of the second set is there. See `AddBattleDebugFlag2`. |
| [`CheckBattleEndEnemyHPRate`](#checkbattleendenemyhprate) | Tells whether an enemy has fallen to the share of HP at which this battle ends. |
| [`CheckBattleEndLeaderDead`](#checkbattleendleaderdead) | Tells whether the battle ends when the leader of the enemies falls. |
| [`CheckBattleFlag`](#checkbattleflag) | Tells whether a mark of the battle is set, such as `E_BTL_STAT_ENEMYTURN` or `E_BTL_STAT_BOSS`. |
| [`CheckBattleFlag2`](#checkbattleflag2) | Tells whether a mark of the second set is there. |
| [`CheckEnemyAttackType`](#checkenemyattacktype) | Draws who goes first, and marks it: `E_BTL_STAT_ENEMYFIRST` if the enemies do. |
| [`CheckInochigoi`](#checkinochigoi) | Draws whether the last enemy [begs for its life](../rules/negotiation.md#when-a-demon-speaks-first). It draws once in a battle. |
| [`CheckKuiUserList`](#checkkuiuserlist) | Tells whether a fighter has lived on in this way in this battle. |
| [`CheckMercyTalk`](#checkmercytalk) | Draws whether an enemy [offers to let you go](../rules/negotiation.md#when-a-demon-speaks-first), and which. |
| [`CheckRenzokuEncount`](#checkrenzokuencount) | Draws whether [another battle](../rules/battle.md#another-battle-at-once) follows at once. |
| [`CheckRenzokuEncountMagatsuhiDevil`](#checkrenzokuencountmagatsuhidevil) | Tells whether the battle that follows is with Magatsuhi demons. |
| [`CheckThisBattleEntryNkm`](#checkthisbattleentrynkm) | Tells whether a fighter is of the kind you talked into joining in this battle. |
| [`CheckTimeAttackBattle`](#checktimeattackbattle) | Tells whether an encounter is one the game times. |
| [`CheckTutorial`](#checktutorial) | Tells whether a tutorial of the battle has to be shown now. |
| [`CheckUniqueSkillEfficacy_forInfo`](#checkuniqueskillefficacy_forinfo) | Tells whether an effect of an Innate Skill was noted. |
| [`CleanupTutorialData`](#cleanuptutorialdata) | Takes the flag of the part that was just shown away, so that the next one comes. |
| [`CleanupTutorialDataAll`](#cleanuptutorialdataall) | Takes the flags of all parts away, so that no tutorial is shown. |
| [`ClearActionPreParam`](#clearactionpreparam) | Forgets what was noted for the action, before the next one. |
| [`ClearAddEnemyKilledPressIcon`](#clearaddenemykilledpressicon) | Forgets the icons for enemies that fell. |
| [`ClearAllUniqueSkillEfficacy_forInfo`](#clearalluniqueskillefficacy_forinfo) | Forgets all noted effects of a fighter's Innate Skill. |
| [`ClearBackupPressIconAdded`](#clearbackuppressiconadded) | Forgets the icons that were added to the kept ones. |
| [`ClearSavedTsukuyomiHP`](#clearsavedtsukuyomihp) | Forgets the kept HP. |
| [`ClearUniqueSkillEfficacy_forInfo`](#clearuniqueskillefficacy_forinfo) | Forgets one noted effect of a fighter's Innate Skill. |
| [`ClearUpliftingPartyIndex`](#clearupliftingpartyindex) | Forgets which fighter begins a Magatsuhi skill. |
| [`DelBattleDebugFlag`](#delbattledebugflag) | Takes a test mark away. |
| [`DelBattleDebugFlag2`](#delbattledebugflag2) | Takes a test mark of the second set away. |
| [`DelBattleFlag`](#delbattleflag) | Takes a mark of the battle away. |
| [`DelBattleFlag2`](#delbattleflag2) | Takes a mark of the second set away. |
| [`DeleteKuiUserList`](#deletekuiuserlist) | Forgets those who lived on, for one side. |
| [`DelPressIcon`](#delpressicon) | Takes half of the icons away. Of an odd number the larger half stays. |
| [`EncountIsEvent`](#encountisevent) | Tells the number of the story's battle, or -1 for any other. |
| [`EncountIsNotEscape`](#encountisnotescape) | Tells whether the encounter forbids to flee. |
| [`EncountIsRoomBoss`](#encountisroomboss) | Tells whether the battle is against a boss that needs a large field. |
| [`GetBtlEnd`](#getbtlend) | Tells how the battle ended, or that it has not. |
| [`GetCurrentBGMID`](#getcurrentbgmid) | Tells the number of the battle's music, 0 for the usual one. |
| [`GetEscapeCnt`](#getescapecnt) | Tells how often the party tried to flee in this battle. |
| [`GetGardenPointData`](#getgardenpointdata) | Tells what the Demon Haunts need to know of the battle: its number, the highest level, Abscess or Magatsuhi demon. |
| [`GetInitialPressIcon`](#getinitialpressicon) | Tells how many icons the side had when its turn began. |
| [`GetKantuu`](#getkantuu) | Tells how strongly the action that runs pierces resistances. |
| [`GetOverwriteSkillInfoID`](#getoverwriteskillinfoid) | Tells another skill whose name is to be shown. In this game always none, -1. |
| [`GetPressIcon`](#getpressicon) | Tells how many Press Turn icons are left: `m_PressPointHalf` all of them, `m_PressPoint` the solid ones. |
| [`GetPressType`](#getpresstype) | Tells what the last action cost: a normal action, a weakness, a miss and so on. |
| [`GetRenzokuEncountResultBonus`](#getrenzokuencountresultbonus) | Tells how many times as likely items drop in this battle: 1, then 1.5, 2, 2.5 and 3 for battles in a row. Experience and Macca have [their own numbers](../rules/battle.md#macca-and-items). |
| [`GetUpliftingPartyIndex`](#getupliftingpartyindex) | Tells which fighter begins a Magatsuhi skill, or -1. |
| [`IncRealTurn`](#increalturn) | Counts a turn. |
| [`InitializeUniqueSkillEfficacy_forInfo`](#initializeuniqueskillefficacy_forinfo) | Forgets everybody's noted effects. |
| [`IsBossRushChallengeMode`](#isbossrushchallengemode) | Tells whether this is a battle of the Boss Rush's Challenge Mode. |
| [`IsMagatsuhiTalkFailedBlock`](#ismagatsuhitalkfailedblock) | Tells whether talking is barred since a talk under a Magatsuhi skill failed. |
| [`IsPressIcon`](#ispressicon) | Tells whether an icon is left. |
| [`MakeUpEncountData`](#makeupencountdata) | Reads the encounter's data for the battle that starts. |
| [`MakeupTutorialData`](#makeuptutorialdata) | Gets a tutorial ready to be shown, by its flags, such as `sflag0101_BattleTutorial`. `sflag0107_BattleTutorialSkip` keeps the first one away. |
| [`OnWindowActivationChanged`](#onwindowactivationchanged) | Does nothing in this game. |
| [`ResetMoonAge`](#resetmoonage) | Forgets the counted phases of the moon. |
| [`SaveTsukuyomiHP`](#savetsukuyomihp) | Keeps the HP of the fighter who acts, if its skill changes it into another with the same HP. |
| [`SetAchievements_Damage`](#setachievements_damage) | Adds the achievement for one hit of 9,999 or more. |
| [`SetAchievements_Kill`](#setachievements_kill) | Counts a fallen enemy, and adds the achievements for some of them. |
| [`SetAchievements_MissBlockRefAbsCount`](#setachievements_missblockrefabscount) | Counts an attack the player's side avoided, blocked, repelled or drained, and adds the achievement at 50. |
| [`SetAchievements_UseMagatsuhiSkillCount`](#setachievements_usemagatsuhiskillcount) | Counts a Magatsuhi skill of the player's side, and adds the achievement at 20. |
| [`SetAchievements_WeakCount`](#setachievements_weakcount) | Counts a weakness hit by the player's side, and adds the achievement at 100. |
| [`SetAchievements_WinRenzoku`](#setachievements_winrenzoku) | Adds the achievement for four battles that followed at once. |
| [`SetAddEnemyKilledPressIcon`](#setaddenemykilledpressicon) | Gives icons for enemies that fell, for the skills that do so. |
| [`SetCurrentBGMID`](#setcurrentbgmid) | Notes the number of the battle's music. It does not start it. |
| [`SetDebugSkillSelectIcon`](#setdebugskillselecticon) | A help for the makers: shows or hides the skills of a kind in their list. |
| [`SetKantuu`](#setkantuu) | Notes how strongly the action that runs pierces resistances. |
| [`SetKuiUserList`](#setkuiuserlist) | Notes that a fighter has just lived on with 1 HP or more by a skill, which works once in a battle. |
| [`SetNextStep`](#setnextstep) | Sends the battle to another step. |
| [`SetPressIcon`](#setpressicon) | Sets the icons that are left. |
| [`SetPressType`](#setpresstype) | Notes what the last action cost. |
| [`SetRenzouEncountReader`](#setrenzouencountreader) | Puts the demons of the battle that follows into its description. |
| [`SetTutorialDoneFlag`](#settutorialdoneflag) | Notes that a tutorial was shown, by its flag, such as `sflag0091_BstSludgeTutorial`. |
| [`SetUniqueSkillEfficacy_forInfo`](#setuniqueskillefficacy_forinfo) | Notes that an Innate Skill took effect, so the game shows it. |
| [`SetUpliftingPartyIndex`](#setupliftingpartyindex) | Notes which fighter begins a Magatsuhi skill. |
| [`ShuffleSummonData`](#shufflesummondata) | Puts the demons an enemy calls into a random order, if the skill asks for it. |
| [`UpdateMagatsuhiTalkFailedBlock`](#updatemagatsuhitalkfailedblock) | Makes the time shorter for which talking is barred. |
| [`UpdateMoonAgeCount`](#updatemoonagecount) | Always false in this game. In a battle the moon stands still. |

### AddBattleDebugFlag

Sets a test mark of the makers. [Which of them work](BattleMainWorkBase.md#the-makers-test-marks) is below.

```lua
AddBattleDebugFlag(Value: E_BTL_STATE_DEBUG)
```

| Takes | Type | |
| --- | --- | --- |
| `Value` | [E_BTL_STATE_DEBUG](../enums.md#e_btl_state_debug) | the mark |

**Called by** 29 functions of the game's Blueprints, in `BattleMain`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### AddBattleDebugFlag2

Sets a test mark of the makers from the second set. [Which of them work](BattleMainWorkBase.md#the-makers-test-marks) is below.

```lua
AddBattleDebugFlag2(Value: E_BTL_STATE_DEBUG_2)
```

| Takes | Type | |
| --- | --- | --- |
| `Value` | [E_BTL_STATE_DEBUG_2](../enums.md#e_btl_state_debug_2) | the mark |

**Called by** 25 functions of the game's Blueprints, in `BattleMain`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### AddBattleFlag

Sets a mark of the battle.

```lua
AddBattleFlag(Value: E_BTL_STAT)
```

| Takes | Type | |
| --- | --- | --- |
| `Value` | [E_BTL_STAT](../enums.md#e_btl_stat) | the mark |

**Called by** 3 functions of the game's Blueprints, in `BattleMain`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### AddBattleFlag2

Sets a mark of the second set.

```lua
AddBattleFlag2(Value: E_BTL_STAT_2)
```

| Takes | Type | |
| --- | --- | --- |
| `Value` | [E_BTL_STAT_2](../enums.md#e_btl_stat_2) | the mark |

**Called by** no Blueprint of the game.

*Read in its code.*

### AddEscapeCnt

Counts a try to flee.

```lua
AddEscapeCnt()
```

**Called by** 1 function of the game's Blueprints, in `BattleCharAction`.

*From the game's own Blueprints that use it.*

### AddPressIconTypeGodParam

Tells which icon a Miracle adds. In this game always none.

```lua
AddPressIconTypeGodParam() -> E_BTL_PRESS_TYPE
```

**Gives** [E_BTL_PRESS_TYPE](../enums.md#e_btl_press_type)

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### BattleSeqStart

Starts the battle that a description names. It does nothing if one runs already.

```lua
BattleSeqStart(Desc: BtlDescData)
```

| Takes | Type | |
| --- | --- | --- |
| `Desc` | [BtlDescData](../structs.md#btldescdata) | the battle: its encounter, place and music |

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*Read in its code. From the game's own Blueprints that use it.*

### BattleUpdate

Takes the battle one step further. The game calls it every frame.

```lua
BattleUpdate(DeltaTime: number)
```

| Takes | Type | |
| --- | --- | --- |
| `DeltaTime` | number | the seconds since the last time |

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*Read in its code. From the game's own Blueprints that use it.*

### BI_GetStep

Tells the step the battle is in.

```lua
BI_GetStep() -> E_BTL_STEP
```

**Gives** [E_BTL_STEP](../enums.md#e_btl_step)

**Called by** no Blueprint of the game.

*Seen in the running game.*

### BossRush_Reset

Forgets what the last boss of the Boss Rush left: effects, and who has lived on by a skill.

```lua
BossRush_Reset()
```

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*Read in its code. From the game's own Blueprints that use it.*

### BP_ActionPreActCheckBattleEnd

Before an action: checks whether the battle is over.

```lua
BP_ActionPreActCheckBattleEnd()
```

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### BP_ActionPreActEndByBadStatusTask

Before an action: ends the turn of a fighter whose ailment keeps them from acting.

```lua
BP_ActionPreActEndByBadStatusTask()
```

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### BP_ActionPreBadStatusCureTask

Before an action: lets ailments pass.

```lua
BP_ActionPreBadStatusCureTask()
```

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### BP_ActionPreCamChangeTask

Before an action: turns the camera to the fighter.

```lua
BP_ActionPreCamChangeTask()
```

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### BP_ActionPreTaskWait

Before an action: waits until what came before is done.

```lua
BP_ActionPreTaskWait()
```

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### BP_BattleSeqStart

Runs as the battle starts, before its first step.

```lua
BP_BattleSeqStart()
```

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### BP_DebugBattleOnlySetting

Sets up a battle the makers started without the rest of the game.

```lua
BP_DebugBattleOnlySetting()
```

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### BP_SeqStepFuncEnemyTurnStartReturn

Runs every frame of this step: enemies with the mark for it leave the battle at the start of a turn.

```lua
BP_SeqStepFuncEnemyTurnStartReturn()
```

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### BP_SetStepFuncEnemyTurnStartReturn

Runs once as this step begins: enemies with the mark for it leave the battle at the start of a turn.

```lua
BP_SetStepFuncEnemyTurnStartReturn()
```

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### BP_StepFuncSeqAction

Runs every frame of this step: the action itself.

```lua
BP_StepFuncSeqAction()
```

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### BP_StepFuncSeqActionAfter

Runs every frame of this step: what follows an action, such as the damage of ailments.

```lua
BP_StepFuncSeqActionAfter()
```

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### BP_StepFuncSeqActionEvent

Runs every frame of this step: the scene a boss may have after an action.

```lua
BP_StepFuncSeqActionEvent()
```

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### BP_StepFuncSeqActionPre

Runs every frame of this step: what comes before an action: ailments, the camera.

```lua
BP_StepFuncSeqActionPre()
```

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### BP_StepFuncSeqCheckEnd

Runs every frame of this step: the check whether a side has fallen.

```lua
BP_StepFuncSeqCheckEnd()
```

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### BP_StepFuncSeqCheckTurn

Runs every frame of this step: the check whether icons are left.

```lua
BP_StepFuncSeqCheckTurn()
```

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### BP_StepFuncSeqEndEvent

Runs every frame of this step: the scene a boss may have after the battle.

```lua
BP_StepFuncSeqEndEvent()
```

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### BP_StepFuncSeqEnemyTurnEndReturn

Runs every frame of this step: enemies with the mark for it leave the battle at the end of a turn.

```lua
BP_StepFuncSeqEnemyTurnEndReturn()
```

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### BP_StepFuncSeqEnemyUplifting

Runs every frame of this step: an enemy gathers Magatsuhi.

```lua
BP_StepFuncSeqEnemyUplifting()
```

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### BP_StepFuncSeqEscape

Runs every frame of this step: a flight.

```lua
BP_StepFuncSeqEscape()
```

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### BP_StepFuncSeqGameOver

Runs every frame of this step: a defeat.

```lua
BP_StepFuncSeqGameOver()
```

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### BP_StepFuncSeqInochigoi

Runs every frame of this step: an enemy that begs for its life.

```lua
BP_StepFuncSeqInochigoi()
```

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### BP_StepFuncSeqMercyTalk

Runs every frame of this step: an enemy that offers to let you go.

```lua
BP_StepFuncSeqMercyTalk()
```

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### BP_StepFuncSeqPre

Runs every frame of this step: the step before the opening.

```lua
BP_StepFuncSeqPre()
```

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### BP_StepFuncSeqPressPre

Runs every frame of this step: the choice of an action: the player's menu, or an enemy's decision.

```lua
BP_StepFuncSeqPressPre()
```

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### BP_StepFuncSeqReady

Runs every frame of this step: the step that readies the battle.

```lua
BP_StepFuncSeqReady()
```

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### BP_StepFuncSeqRenzokuEncount

Runs every frame of this step: the next battle that follows at once.

```lua
BP_StepFuncSeqRenzokuEncount()
```

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### BP_StepFuncSeqResult

Runs every frame of this step: the results: experience, Macca, items.

```lua
BP_StepFuncSeqResult()
```

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### BP_StepFuncSeqStartEvent

Runs every frame of this step: the battle's opening scene.

```lua
BP_StepFuncSeqStartEvent()
```

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### BP_StepFuncSeqTalkEndFriend

Runs every frame of this step: a talk ended the battle because a demon joined.

```lua
BP_StepFuncSeqTalkEndFriend()
```

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### BP_StepFuncSeqTurnChange

Runs every frame of this step: the change to the other side's turn; `BI_CheckBattleFlag("E_BTL_STAT_ENEMYTURN")` tells whose it is.

```lua
BP_StepFuncSeqTurnChange()
```

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### BP_StepFuncSeqTurnEnd

Runs every frame of this step: the end of a side's turn.

```lua
BP_StepFuncSeqTurnEnd()
```

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### BP_StepFuncSeqTurnEndEvent

Runs every frame of this step: the scene a boss may have as a turn ends.

```lua
BP_StepFuncSeqTurnEndEvent()
```

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### BP_StepFuncSeqTurnStartEvent

Runs every frame of this step: the scene a boss may have as a turn begins.

```lua
BP_StepFuncSeqTurnStartEvent()
```

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### BP_StepFuncSeqUpliftingTurn

Runs every frame of this step: the Magatsuhi effect over the protagonist.

```lua
BP_StepFuncSeqUpliftingTurn()
```

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### BP_StepFuncSetAction

Runs once as this step begins: the action itself.

```lua
BP_StepFuncSetAction()
```

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### BP_StepFuncSetActionAfter

Runs once as this step begins: what follows an action, such as the damage of ailments.

```lua
BP_StepFuncSetActionAfter()
```

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### BP_StepFuncSetActionEvent

Runs once as this step begins: the scene a boss may have after an action.

```lua
BP_StepFuncSetActionEvent()
```

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### BP_StepFuncSetActionPre

Runs once as this step begins: what comes before an action: ailments, the camera.

```lua
BP_StepFuncSetActionPre()
```

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### BP_StepFuncSetCheckEnd

Runs once as this step begins: the check whether a side has fallen.

```lua
BP_StepFuncSetCheckEnd()
```

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### BP_StepFuncSetCheckTurn

Runs once as this step begins: the check whether icons are left.

```lua
BP_StepFuncSetCheckTurn()
```

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### BP_StepFuncSetEndEvent

Runs once as this step begins: the scene a boss may have after the battle.

```lua
BP_StepFuncSetEndEvent()
```

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### BP_StepFuncSetEnemyTurnEndReturn

Runs once as this step begins: enemies with the mark for it leave the battle at the end of a turn.

```lua
BP_StepFuncSetEnemyTurnEndReturn()
```

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### BP_StepFuncSetEnemyUplifting

Runs once as this step begins: an enemy gathers Magatsuhi.

```lua
BP_StepFuncSetEnemyUplifting()
```

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### BP_StepFuncSetEscape

Runs once as this step begins: a flight.

```lua
BP_StepFuncSetEscape()
```

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### BP_StepFuncSetGameOver

Runs once as this step begins: a defeat.

```lua
BP_StepFuncSetGameOver()
```

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### BP_StepFuncSetInochigoi

Runs once as this step begins: an enemy that begs for its life.

```lua
BP_StepFuncSetInochigoi()
```

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### BP_StepFuncSetMercyTalk

Runs once as this step begins: an enemy that offers to let you go.

```lua
BP_StepFuncSetMercyTalk()
```

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### BP_StepFuncSetPre

Runs once as this step begins: the step before the opening.

```lua
BP_StepFuncSetPre()
```

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### BP_StepFuncSetPressPre

Runs once as this step begins: the choice of an action: the player's menu, or an enemy's decision.

```lua
BP_StepFuncSetPressPre()
```

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### BP_StepFuncSetReady

Runs once as this step begins: the step that readies the battle.

```lua
BP_StepFuncSetReady()
```

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### BP_StepFuncSetRenzokuEncount

Runs once as this step begins: the next battle that follows at once.

```lua
BP_StepFuncSetRenzokuEncount()
```

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### BP_StepFuncSetResult

Runs once as this step begins: the results: experience, Macca, items.

```lua
BP_StepFuncSetResult()
```

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### BP_StepFuncSetStartEvent

Runs once as this step begins: the battle's opening scene.

```lua
BP_StepFuncSetStartEvent()
```

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### BP_StepFuncSetTalkEndFriend

Runs once as this step begins: a talk ended the battle because a demon joined.

```lua
BP_StepFuncSetTalkEndFriend()
```

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### BP_StepFuncSetTurnChange

Runs once as this step begins: the change to the other side's turn; `BI_CheckBattleFlag("E_BTL_STAT_ENEMYTURN")` tells whose it is.

```lua
BP_StepFuncSetTurnChange()
```

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### BP_StepFuncSetTurnEnd

Runs once as this step begins: the end of a side's turn.

```lua
BP_StepFuncSetTurnEnd()
```

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### BP_StepFuncSetTurnEndEvent

Runs once as this step begins: the scene a boss may have as a turn ends.

```lua
BP_StepFuncSetTurnEndEvent()
```

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### BP_StepFuncSetTurnStartEvent

Runs once as this step begins: the scene a boss may have as a turn begins.

```lua
BP_StepFuncSetTurnStartEvent()
```

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### BP_StepFuncSetUpliftingTurn

Runs once as this step begins: the Magatsuhi effect over the protagonist.

```lua
BP_StepFuncSetUpliftingTurn()
```

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### BP_TickCheckDebugMenu

Reads the makers' menu every frame. The retail game has no such menu.

```lua
BP_TickCheckDebugMenu()
```

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### BP_TickMainCalcAfter

Runs every frame of a battle, after the step.

```lua
BP_TickMainCalcAfter(DeltaTime: number)
```

| Takes | Type | |
| --- | --- | --- |
| `DeltaTime` | number | the seconds since the last time |

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### CheckAddBossRushEventEncountID

Tells whether the encounter is one of the bosses 42 to 53 or 89, which were added to the Boss Rush.

```lua
CheckAddBossRushEventEncountID() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### CheckBattleDebugFlag

Tells whether a test mark of the makers is set. See `AddBattleDebugFlag`.

```lua
CheckBattleDebugFlag(Value: E_BTL_STATE_DEBUG) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Value` | [E_BTL_STATE_DEBUG](../enums.md#e_btl_state_debug) | the mark |

**Gives** boolean

**Called by** 7 functions of the game's Blueprints, in `BattleMain`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### CheckBattleDebugFlag2

Tells whether a test mark of the second set is there. See `AddBattleDebugFlag2`.

```lua
CheckBattleDebugFlag2(Value: E_BTL_STATE_DEBUG_2) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Value` | [E_BTL_STATE_DEBUG_2](../enums.md#e_btl_state_debug_2) | the mark |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### CheckBattleEndEnemyHPRate

Tells whether an enemy has fallen to the share of HP at which this battle ends.

```lua
CheckBattleEndEnemyHPRate() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### CheckBattleEndLeaderDead

Tells whether the battle ends when the leader of the enemies falls.

```lua
CheckBattleEndLeaderDead() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### CheckBattleFlag

Tells whether a mark of the battle is set, such as `E_BTL_STAT_ENEMYTURN` or `E_BTL_STAT_BOSS`.

```lua
CheckBattleFlag(Value: E_BTL_STAT) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Value` | [E_BTL_STAT](../enums.md#e_btl_stat) | the mark |

**Gives** boolean

**Called by** 15 functions of the game's Blueprints, in `BattleMain`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### CheckBattleFlag2

Tells whether a mark of the second set is there.

```lua
CheckBattleFlag2(Value: E_BTL_STAT_2) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `Value` | [E_BTL_STAT_2](../enums.md#e_btl_stat_2) | the mark |

**Gives** boolean

**Called by** 2 functions of the game's Blueprints, in `BattleMain`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### CheckEnemyAttackType

Draws who goes first, and marks it: `E_BTL_STAT_ENEMYFIRST` if the enemies do.

```lua
CheckEnemyAttackType()
```

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### CheckInochigoi

Draws whether the last enemy [begs for its life](../rules/negotiation.md#when-a-demon-speaks-first). It draws once in a battle.

```lua
CheckInochigoi() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### CheckKuiUserList

Tells whether a fighter has lived on in this way in this battle.

```lua
CheckKuiUserList(partyIndex: integer, Level: E_KUISHIBARI_LEVEL) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `Level` | [E_KUISHIBARI_LEVEL](../enums.md#e_kuishibari_level) | how |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### CheckMercyTalk

Draws whether an enemy [offers to let you go](../rules/negotiation.md#when-a-demon-speaks-first), and which.

```lua
CheckMercyTalk() -> OutIsMercyTalk: boolean, OutStartInfo: TalkStartInfo
```

**Gives** whether it does, and the demon to talk to

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### CheckRenzokuEncount

Draws whether [another battle](../rules/battle.md#another-battle-at-once) follows at once.

```lua
CheckRenzokuEncount(DataTable: DataTable) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `DataTable` | DataTable | the table with the share under Riberama and the loss for each battle |

**Gives** its encounter, or -1

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*Read in its code. From the game's own Blueprints that use it.*

### CheckRenzokuEncountMagatsuhiDevil

Tells whether the battle that follows is with Magatsuhi demons.

```lua
CheckRenzokuEncountMagatsuhiDevil(encountID: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `encountID` | integer | its encounter |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### CheckThisBattleEntryNkm

Tells whether a fighter is of the kind you talked into joining in this battle.

```lua
CheckThisBattleEntryNkm(partyIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### CheckTimeAttackBattle

Tells whether an encounter is one the game times.

```lua
CheckTimeAttackBattle(DescData: BtlDescData) -> boolean, DescData: BtlDescData
```

| Takes | Type | |
| --- | --- | --- |
| `DescData` | [BtlDescData](../structs.md#btldescdata) | the battle's description |

**Gives** boolean, `DescData` ([BtlDescData](../structs.md#btldescdata))

**Called by** 2 functions of the game's Blueprints, in `BattleMain`.

*From the game's own Blueprints that use it.*

### CheckTutorial

Tells whether a tutorial of the battle has to be shown now.

```lua
CheckTutorial(tutorial: E_BTL_TUTORIAL) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `tutorial` | [E_BTL_TUTORIAL](../enums.md#e_btl_tutorial) | which |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### CheckUniqueSkillEfficacy_forInfo

Tells whether an effect of an Innate Skill was noted.

```lua
CheckUniqueSkillEfficacy_forInfo(partyIndex: integer, uniqueSkillType: E_AUTO_SKILL_EXTRA_EFFECT) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `uniqueSkillType` | [E_AUTO_SKILL_EXTRA_EFFECT](../enums.md#e_auto_skill_extra_effect) | the effect |

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### CleanupTutorialData

Takes the flag of the part that was just shown away, so that the next one comes.

```lua
CleanupTutorialData()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### CleanupTutorialDataAll

Takes the flags of all parts away, so that no tutorial is shown.

```lua
CleanupTutorialDataAll()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### ClearActionPreParam

Forgets what was noted for the action, before the next one.

```lua
ClearActionPreParam(is_counter: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `is_counter` | boolean | true for a counter: some notes stay |

**Called by** no Blueprint of the game.

*Read in its code.*

### ClearAddEnemyKilledPressIcon

Forgets the icons for enemies that fell.

```lua
ClearAddEnemyKilledPressIcon()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### ClearAllUniqueSkillEfficacy_forInfo

Forgets all noted effects of a fighter's Innate Skill.

```lua
ClearAllUniqueSkillEfficacy_forInfo(partyIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |

**Called by** no Blueprint of the game.

*Read in its code.*

### ClearBackupPressIconAdded

Forgets the icons that were added to the kept ones.

```lua
ClearBackupPressIconAdded()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### ClearSavedTsukuyomiHP

Forgets the kept HP.

```lua
ClearSavedTsukuyomiHP()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### ClearUniqueSkillEfficacy_forInfo

Forgets one noted effect of a fighter's Innate Skill.

```lua
ClearUniqueSkillEfficacy_forInfo(partyIndex: integer, uniqueSkillType: E_AUTO_SKILL_EXTRA_EFFECT)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `uniqueSkillType` | [E_AUTO_SKILL_EXTRA_EFFECT](../enums.md#e_auto_skill_extra_effect) | the effect |

**Called by** no Blueprint of the game.

*Read in its code.*

### ClearUpliftingPartyIndex

Forgets which fighter begins a Magatsuhi skill.

```lua
ClearUpliftingPartyIndex()
```

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*Read in its code. From the game's own Blueprints that use it.*

### DelBattleDebugFlag

Takes a test mark away.

```lua
DelBattleDebugFlag(Value: E_BTL_STATE_DEBUG)
```

| Takes | Type | |
| --- | --- | --- |
| `Value` | [E_BTL_STATE_DEBUG](../enums.md#e_btl_state_debug) | the mark |

**Called by** 29 functions of the game's Blueprints, in `BattleMain`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### DelBattleDebugFlag2

Takes a test mark of the second set away.

```lua
DelBattleDebugFlag2(Value: E_BTL_STATE_DEBUG_2)
```

| Takes | Type | |
| --- | --- | --- |
| `Value` | [E_BTL_STATE_DEBUG_2](../enums.md#e_btl_state_debug_2) | the mark |

**Called by** 25 functions of the game's Blueprints, in `BattleMain`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### DelBattleFlag

Takes a mark of the battle away.

```lua
DelBattleFlag(Value: E_BTL_STAT)
```

| Takes | Type | |
| --- | --- | --- |
| `Value` | [E_BTL_STAT](../enums.md#e_btl_stat) | the mark |

**Called by** 2 functions of the game's Blueprints, in `BattleMain`.

*From the game's own Blueprints that use it. Seen in the running game.*

### DelBattleFlag2

Takes a mark of the second set away.

```lua
DelBattleFlag2(Value: E_BTL_STAT_2)
```

| Takes | Type | |
| --- | --- | --- |
| `Value` | [E_BTL_STAT_2](../enums.md#e_btl_stat_2) | the mark |

**Called by** 4 functions of the game's Blueprints, in `BattleMain`.

*From the game's own Blueprints that use it. Seen in the running game.*

### DeleteKuiUserList

Forgets those who lived on, for one side.

```lua
DeleteKuiUserList(isPlayer: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `isPlayer` | boolean | true for the player's side |

**Called by** no Blueprint of the game.

*Read in its code.*

### DelPressIcon

Takes half of the icons away. Of an odd number the larger half stays.

```lua
DelPressIcon() -> PressIcon: PressIcon
```

**Gives** `PressIcon` ([PressIcon](../structs.md#pressicon))

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### EncountIsEvent

Tells the number of the story's battle, or -1 for any other.

```lua
EncountIsEvent() -> integer
```

**Gives** integer

**Called by** 2 functions of the game's Blueprints, in `BattleMain`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### EncountIsNotEscape

Tells whether the encounter forbids to flee.

```lua
EncountIsNotEscape() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### EncountIsRoomBoss

Tells whether the battle is against a boss that needs a large field.

```lua
EncountIsRoomBoss() -> boolean
```

**Gives** boolean

**Called by** 2 functions of the game's Blueprints, in `BattleMain`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetBtlEnd

Tells how the battle ended, or that it has not.

```lua
GetBtlEnd() -> E_BTL_END
```

**Gives** [E_BTL_END](../enums.md#e_btl_end)

**Called by** no Blueprint of the game.

*Read in its code.*

### GetCurrentBGMID

Tells the number of the battle's music, 0 for the usual one.

```lua
GetCurrentBGMID() -> integer
```

**Gives** integer

**Called by** 4 functions of the game's Blueprints, in `BattleMain`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetEscapeCnt

Tells how often the party tried to flee in this battle.

```lua
GetEscapeCnt() -> integer
```

**Gives** integer

**Called by** no Blueprint of the game.

*Seen in the running game.*

### GetGardenPointData

Tells what the Demon Haunts need to know of the battle: its number, the highest level, Abscess or Magatsuhi demon.

```lua
GetGardenPointData() -> BtlGardenPointData
```

**Gives** [BtlGardenPointData](../structs.md#btlgardenpointdata)

**Called by** 1 function of the game's Blueprints, in `BattleResult`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetInitialPressIcon

Tells how many icons the side had when its turn began.

```lua
GetInitialPressIcon() -> PressIcon
```

**Gives** [PressIcon](../structs.md#pressicon)

**Called by** no Blueprint of the game.

*Seen in the running game.*

### GetKantuu

Tells how strongly the action that runs pierces resistances.

```lua
GetKantuu() -> integer
```

**Gives** integer

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetOverwriteSkillInfoID

Tells another skill whose name is to be shown. In this game always none, -1.

```lua
GetOverwriteSkillInfoID(SkillId: integer) -> integer
```

| Takes | Type | |
| --- | --- | --- |
| `SkillId` | integer | the skill's number |

**Gives** integer

**Called by** no Blueprint of the game.

*Seen in the running game.*

### GetPressIcon

Tells how many Press Turn icons are left: `m_PressPointHalf` all of them, `m_PressPoint` the solid ones.

```lua
GetPressIcon() -> PressIcon
```

**Gives** [PressIcon](../structs.md#pressicon)

**Called by** 2 functions of the game's Blueprints, in `BattleMain`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetPressType

Tells what the last action cost: a normal action, a weakness, a miss and so on.

```lua
GetPressType() -> E_BTL_PRESS_TYPE
```

**Gives** [E_BTL_PRESS_TYPE](../enums.md#e_btl_press_type)

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### GetRenzokuEncountResultBonus

Tells how many times as likely items drop in this battle: 1, then 1.5, 2, 2.5 and 3 for battles in a row. Experience and Macca have [their own numbers](../rules/battle.md#macca-and-items).

```lua
GetRenzokuEncountResultBonus() -> number
```

**Gives** number

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetUpliftingPartyIndex

Tells which fighter begins a Magatsuhi skill, or -1.

```lua
GetUpliftingPartyIndex() -> integer
```

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### IncRealTurn

Counts a turn.

```lua
IncRealTurn()
```

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*From the game's own Blueprints that use it.*

### InitializeUniqueSkillEfficacy_forInfo

Forgets everybody's noted effects.

```lua
InitializeUniqueSkillEfficacy_forInfo()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### IsBossRushChallengeMode

Tells whether this is a battle of the Boss Rush's Challenge Mode.

```lua
IsBossRushChallengeMode() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### IsMagatsuhiTalkFailedBlock

Tells whether talking is barred since a talk under a Magatsuhi skill failed.

```lua
IsMagatsuhiTalkFailedBlock() -> boolean
```

**Gives** boolean

**Called by** no Blueprint of the game.

*Read in its code.*

### IsPressIcon

Tells whether an icon is left.

```lua
IsPressIcon() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### MakeUpEncountData

Reads the encounter's data for the battle that starts.

```lua
MakeUpEncountData()
```

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*Read in its code. From the game's own Blueprints that use it.*

### MakeupTutorialData

Gets a tutorial ready to be shown, by its flags, such as `sflag0101_BattleTutorial`. `sflag0107_BattleTutorialSkip` keeps the first one away.

```lua
MakeupTutorialData(Type: E_BTL_TUTORIAL_TYPE)
```

| Takes | Type | |
| --- | --- | --- |
| `Type` | [E_BTL_TUTORIAL_TYPE](../enums.md#e_btl_tutorial_type) | which |

**Called by** no Blueprint of the game.

*Read in its code.*

### OnWindowActivationChanged

Does nothing in this game.

```lua
OnWindowActivationChanged(bActive: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `bActive` | boolean |  |

**Called by** no Blueprint of the game.

*Read in its code.*

### ResetMoonAge

Forgets the counted phases of the moon.

```lua
ResetMoonAge()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### SaveTsukuyomiHP

Keeps the HP of the fighter who acts, if its skill changes it into another with the same HP.

```lua
SaveTsukuyomiHP()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### SetAchievements_Damage

Adds the achievement for one hit of 9,999 or more.

```lua
SetAchievements_Damage(srcPartyIndex: integer, Damage: integer, outAchievements: list of EAchievementFlag) -> outAchievements: list of EAchievementFlag
```

| Takes | Type | |
| --- | --- | --- |
| `srcPartyIndex` | integer | who attacked |
| `Damage` | integer | the damage |
| `outAchievements` | list of [EAchievementFlag](../enums.md#eachievementflag) | the list it adds to |

**Gives** `outAchievements` (list of [EAchievementFlag](../enums.md#eachievementflag))

**Called by** no Blueprint of the game.

*Read in its code.*

### SetAchievements_Kill

Counts a fallen enemy, and adds the achievements for some of them.

```lua
SetAchievements_Kill(srcPartyIndex: integer, dstPartyIndex: integer, IsDead: boolean, outAchievements: list of EAchievementFlag) -> outAchievements: list of EAchievementFlag
```

| Takes | Type | |
| --- | --- | --- |
| `srcPartyIndex` | integer | who attacked |
| `dstPartyIndex` | integer | who was attacked |
| `IsDead` | boolean | whether they fell |
| `outAchievements` | list of [EAchievementFlag](../enums.md#eachievementflag) | the list it adds to |

**Gives** `outAchievements` (list of [EAchievementFlag](../enums.md#eachievementflag))

**Called by** no Blueprint of the game.

*Read in its code.*

### SetAchievements_MissBlockRefAbsCount

Counts an attack the player's side avoided, blocked, repelled or drained, and adds the achievement at 50.

```lua
SetAchievements_MissBlockRefAbsCount(dstPartyIndex: integer, resType: E_BTL_REFLECT_RES_TYPE, outAchievements: list of EAchievementFlag) -> outAchievements: list of EAchievementFlag
```

| Takes | Type | |
| --- | --- | --- |
| `dstPartyIndex` | integer | who was attacked |
| `resType` | [E_BTL_REFLECT_RES_TYPE](../enums.md#e_btl_reflect_res_type) | what became of the attack |
| `outAchievements` | list of [EAchievementFlag](../enums.md#eachievementflag) | the list it adds to |

**Gives** `outAchievements` (list of [EAchievementFlag](../enums.md#eachievementflag))

**Called by** no Blueprint of the game.

*Read in its code.*

### SetAchievements_UseMagatsuhiSkillCount

Counts a Magatsuhi skill of the player's side, and adds the achievement at 20.

```lua
SetAchievements_UseMagatsuhiSkillCount(srcPartyIndex: integer, useSkillData: SkillBaseData, outAchievements: list of EAchievementFlag) -> outAchievements: list of EAchievementFlag
```

| Takes | Type | |
| --- | --- | --- |
| `srcPartyIndex` | integer | who used it |
| `useSkillData` | [SkillBaseData](../structs.md#skillbasedata) | the skill |
| `outAchievements` | list of [EAchievementFlag](../enums.md#eachievementflag) | the list it adds to |

**Gives** `outAchievements` (list of [EAchievementFlag](../enums.md#eachievementflag))

**Called by** no Blueprint of the game.

*Read in its code.*

### SetAchievements_WeakCount

Counts a weakness hit by the player's side, and adds the achievement at 100.

```lua
SetAchievements_WeakCount(srcPartyIndex: integer, isWeak: boolean, outAchievements: list of EAchievementFlag) -> outAchievements: list of EAchievementFlag
```

| Takes | Type | |
| --- | --- | --- |
| `srcPartyIndex` | integer | who attacked |
| `isWeak` | boolean | whether it was a weakness |
| `outAchievements` | list of [EAchievementFlag](../enums.md#eachievementflag) | the list it adds to |

**Gives** `outAchievements` (list of [EAchievementFlag](../enums.md#eachievementflag))

**Called by** no Blueprint of the game.

*Read in its code.*

### SetAchievements_WinRenzoku

Adds the achievement for four battles that followed at once.

```lua
SetAchievements_WinRenzoku(outAchievements: list of EAchievementFlag) -> outAchievements: list of EAchievementFlag
```

| Takes | Type | |
| --- | --- | --- |
| `outAchievements` | list of [EAchievementFlag](../enums.md#eachievementflag) | the list it adds to |

**Gives** `outAchievements` (list of [EAchievementFlag](../enums.md#eachievementflag))

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*Read in its code. From the game's own Blueprints that use it.*

### SetAddEnemyKilledPressIcon

Gives icons for enemies that fell, for the skills that do so.

```lua
SetAddEnemyKilledPressIcon(EnemyKilledNum: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `EnemyKilledNum` | integer | how many |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetCurrentBGMID

Notes the number of the battle's music. It does not start it.

```lua
SetCurrentBGMID(ID: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `ID` | integer | the music's number |

**Called by** 2 functions of the game's Blueprints, in `BattleMain`.

*Read in its code. From the game's own Blueprints that use it.*

### SetDebugSkillSelectIcon

A help for the makers: shows or hides the skills of a kind in their list.

```lua
SetDebugSkillSelectIcon(icon: E_SKILL_ICON, sw: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `icon` | [E_SKILL_ICON](../enums.md#e_skill_icon) | the kind |
| `sw` | boolean | true to show them |

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*Read in its code. From the game's own Blueprints that use it.*

### SetKantuu

Notes how strongly the action that runs pierces resistances.

```lua
SetKantuu(Value: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `Value` | integer | how strongly |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetKuiUserList

Notes that a fighter has just lived on with 1 HP or more by a skill, which works once in a battle.

```lua
SetKuiUserList(partyIndex: integer, Level: E_KUISHIBARI_LEVEL)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `Level` | [E_KUISHIBARI_LEVEL](../enums.md#e_kuishibari_level) | how it lived on |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetNextStep

Sends the battle to another step.

```lua
SetNextStep(nextStep: E_BTL_STEP)
```

| Takes | Type | |
| --- | --- | --- |
| `nextStep` | [E_BTL_STEP](../enums.md#e_btl_step) | the step |

> [!WARNING]
> The step it leaves is not finished first. `E_BTL_STEP_ESCAPE` ends a battle as a flight does.

**Called by** 24 functions of the game's Blueprints, in `BattleCharAction`, `BattleMain`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### SetPressIcon

Sets the icons that are left.

```lua
SetPressIcon(press_icon: PressIcon)
```

| Takes | Type | |
| --- | --- | --- |
| `press_icon` | [PressIcon](../structs.md#pressicon) | the icons, as `GetPressIcon` gives them |

```lua
unreal.object.call(battle, "SetPressIcon", { m_PressPoint = 8, m_PressPointHalf = 8, m_ExtendInPressPoint = 0 })
```

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### SetPressType

Notes what the last action cost.

```lua
SetPressType(pressType: E_BTL_PRESS_TYPE)
```

| Takes | Type | |
| --- | --- | --- |
| `pressType` | [E_BTL_PRESS_TYPE](../enums.md#e_btl_press_type) | the kind of cost |

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### SetRenzouEncountReader

Puts the demons of the battle that follows into its description.

```lua
SetRenzouEncountReader(DescData: BtlDescData) -> DescData: BtlDescData
```

| Takes | Type | |
| --- | --- | --- |
| `DescData` | [BtlDescData](../structs.md#btldescdata) | the description to fill |

**Gives** `DescData` ([BtlDescData](../structs.md#btldescdata))

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*Read in its code. From the game's own Blueprints that use it.*

### SetTutorialDoneFlag

Notes that a tutorial was shown, by its flag, such as `sflag0091_BstSludgeTutorial`.

```lua
SetTutorialDoneFlag(Type: E_BTL_TUTORIAL_TYPE)
```

| Takes | Type | |
| --- | --- | --- |
| `Type` | [E_BTL_TUTORIAL_TYPE](../enums.md#e_btl_tutorial_type) | which |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetUniqueSkillEfficacy_forInfo

Notes that an Innate Skill took effect, so the game shows it.

```lua
SetUniqueSkillEfficacy_forInfo(partyIndex: integer, uniqueSkillType: E_AUTO_SKILL_EXTRA_EFFECT)
```

| Takes | Type | |
| --- | --- | --- |
| `partyIndex` | integer | the fighter's place in the battle |
| `uniqueSkillType` | [E_AUTO_SKILL_EXTRA_EFFECT](../enums.md#e_auto_skill_extra_effect) | the effect |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetUpliftingPartyIndex

Notes which fighter begins a Magatsuhi skill.

```lua
SetUpliftingPartyIndex(party_index: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `party_index` | integer | the fighter |

**Called by** no Blueprint of the game.

*Read in its code.*

### ShuffleSummonData

Puts the demons an enemy calls into a random order, if the skill asks for it.

```lua
ShuffleSummonData() -> list of BtlSummonData, summonData: list of BtlSummonData
```

**Gives** list of [BtlSummonData](../structs.md#btlsummondata), `summonData` (list of [BtlSummonData](../structs.md#btlsummondata))

**Called by** no Blueprint of the game.

*Read in its code.*

### UpdateMagatsuhiTalkFailedBlock

Makes the time shorter for which talking is barred.

```lua
UpdateMagatsuhiTalkFailedBlock()
```

**Called by** no Blueprint of the game.

*Read in its code.*

### UpdateMoonAgeCount

Always false in this game. In a battle the moon stands still.

```lua
UpdateMoonAgeCount() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BattleMain`.

*Read in its code. From the game's own Blueprints that use it.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `m_RandStream` | [RandomStream](../engine/values.md#randomstream) | the battle's own chain of random numbers |  |
| `m_Step` | [E_BTL_STEP](../enums.md#e_btl_step) | the step the battle is in, was in and goes to; `INVALID` for none | `BattleMain` |
| `m_PrevStep` | [E_BTL_STEP](../enums.md#e_btl_step) | the step the battle is in, was in and goes to; `INVALID` for none |  |
| `m_NextStep` | [E_BTL_STEP](../enums.md#e_btl_step) | the step the battle is in, was in and goes to; `INVALID` for none |  |
| `m_LocalStep` | integer | where it is inside the step | `BattleMain` |
| `m_ActionStack` | list of [BtlActionStack](../structs.md#btlactionstack) | what was ordered and is still to be done | `BattleMain` |
| `m_ActionStackCnt` | integer | how many of those are done | `BattleMain` |
| `m_EndType` | [E_BTL_END](../enums.md#e_btl_end) | how the battle ends; `NONE` while it runs | `BattleMain` |
| `m_BtlFlag` | integer | marks for what happened, one bit each. Ask with `CheckBattleFlag` |  |
| `m_BtlFlag2` | integer | marks for what happened, one bit each. Ask with `CheckBattleFlag` |  |
| `m_DbgState` | integer | the switches of the makers' test menu, one bit each |  |
| `m_DbgState2` | integer | the switches of the makers' test menu, one bit each |  |
| `m_EnemyKillList` | list of [BtlKillData](../structs.md#btlkilldata) | which demons fell, and how many of each | `BattleMain` |
| `m_WinCondition` | map of [E_EVTBTL_WIN_COND](../enums.md#e_evtbtl_win_cond) to [EvtBtlWinCond](../structs.md#evtbtlwincond) | the special ways to win; only the normal one is there in every battle | `BattleMain` |
| `m_AIFlag` | integer | by its name: a number the enemies' scripts keep in the battle; 0 in every battle looked at |  |
| `m_AIValue` | list of integer | by its name: 8 more of them; all 0 |  |
| `m_SaveTargetIndex` | integer | the target that was chosen last, for the cursor; -1 none | `BattleMain` |
| `m_SeqState` | [E_BTL_SEQ](../enums.md#e_btl_seq) | whether the steps run |  |
| `m_StepCnt` | integer | frames in this step |  |
| `m_OriginTransform` | [Transform](../engine/values.md#transform) | where the battle stands in the world | `BattleMain` |
| `m_EncountData` | [BtlEncData](../structs.md#btlencdata) | the encounter | `BattleEventSystem`, `BattleMain` |
| `m_EncCnt` | integer | how many battles have already followed at once | `BattleMain` |
| `m_EscCnt` | integer | by its name: how often you tried to flee |  |
| `m_DescData` | [BtlDescData](../structs.md#btldescdata) | how the map asked for the battle | `BattleMain`, `DebugBattleLevel` |
| `m_DescDataBackup` | [BtlDescData](../structs.md#btldescdata) | the same as it was at the start |  |
| `m_pBattleField` | BattleFieldWorkBase | the actor with the field | `BattleMain` |
| `m_pMapCameraActor` | Actor | the camera the map had | `BattleMain` |
| `m_RealTurn` | integer | the turns so far |  |
| `m_PressIcon` | [PressIcon](../structs.md#pressicon) | the icons of the side whose turn it is | `BattleMain` |
| `m_InitialPressIcon` | [PressIcon](../structs.md#pressicon) | the icons it began the turn with |  |
| `m_PressType` | [E_BTL_PRESS_TYPE](../enums.md#e_btl_press_type) | what the last action did to the icons |  |
| `m_AddEnemyKilledPressIcon` | [PressIcon](../structs.md#pressicon) | icons for a fallen enemy, from a skill |  |
| `m_BackupPressIcon` | [PressIcon](../structs.md#pressicon) | the icons that are kept while something else happens, those added to them, and what happened to them |  |
| `m_BackupPressIconAdded` | [PressIcon](../structs.md#pressicon) | the icons that are kept while something else happens, those added to them, and what happened to them |  |
| `m_BackupPressType` | [E_BTL_PRESS_TYPE](../enums.md#e_btl_press_type) | the icons that are kept while something else happens, those added to them, and what happened to them |  |
| `m_ActionPrevPressIcon` | [PressIcon](../structs.md#pressicon) | the icons before the last action |  |
| `m_MoonAge` | [BtlMoonAge](../structs.md#btlmoonage) | the moon in the battle. It stands still, so nothing changes here |  |
| `m_Kantuu` | integer | how strongly the running action pierces resistances |  |
| `m_UpliftingGauge` | [UpliftingGauge](../structs.md#upliftinggauge) | the Magatsuhi gauges. A script cannot read what is in it; ask with [its functions](../battle_util_lib.md) |  |
| `m_UpliftingPartyIndex` | integer | the fighter who begins a Magatsuhi skill, or -1 |  |
| `m_PressIconAddNum` | list of integer | icons each side gets on top in its next turn; `BI_SetPressIconAddNum` sets it |  |
| `m_IsPressIconDel` | list of boolean | whether each side's next turn starts with half; `BI_SetPressIconDel` sets it |  |
| `m_PressIconIncDec` | list of integer | by its name: how the icons of each side changed |  |
| `m_KuiUserList` | list of [BtlKuishibariData](../structs.md#btlkuishibaridata) | who has lived on by a skill in this battle, and by which |  |
| `m_GardenPointData` | [BtlGardenPointData](../structs.md#btlgardenpointdata) | what the Demon Haunt needs to know of the battle |  |
| `m_IsContinueUpdate` | boolean | whether the step goes on in the same frame | `BattleMain` |
| `m_ChainEncountEnemyInfo` | [ChainEncountEnemyInfo](../structs.md#chainencountenemyinfo) | the battle that follows at once |  |
| `m_DebugSkillList` | list of integer | lists of the makers' test menu |  |
| `m_DebugRenzokuEncountlList` | list of integer | lists of the makers' test menu | `BattleMain` |
| `m_DebugSkillSelectIconList` | list of boolean | lists of the makers' test menu |  |
