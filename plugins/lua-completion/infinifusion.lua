---@meta
-- Infinifusion's own names for an editor's completion; docs/api/REFERENCE.md explains them. The folder smtvv has the game's functions.

---What a service returns for a definition a script made.
---@class Definition
local Definition = {}
---Gives the definition a new description. If it is refused, the old one stays.
---@param description table
function Definition:replace(description) end
---What became of it, as of the last frame: "Applied", "WaitingForTarget", "Drifted", ...; then its changes.
---@return string state
---@return {path: string, state: string, error?: string, message?: string}[] changes
function Definition:state() end
---Withdraws it. What it changed is restored.
function Definition:remove() end

---What `on` returns.
---@class Watch
local Watch = {}
---The function does not run any more, and what of it still waits is over.
function Watch:remove() end

---A definition service: call it with a description, or watch what it did to the assets the game loads.
---@class AssetService
---@field on fun(fn: fun(event: {asset: string, error?: string})): Watch

---A function of the game can be watched too. `call` has its inputs by name, `self` and, after it, `ReturnValue`.
---@class GameFunction: function
---@field on fun(when: "pre"|"post", fn: fun(call: table)): Watch

---A function that another mod offers can be watched as well. `arguments` and, after it, `results` are the lists of what
---goes in and out: read and changed.
---@class ModFunction: function
---@field on fun(when: "pre"|"post", fn: fun(call: {arguments: any[], results: any[]})): Watch

---What another file of this mod returns; the file runs the first time it is asked for.
---@param name string `"battle.hits"` is `battle/hits.lua` in the mod's folder
---@return any
function require(name) end

---@class infinifusion
infinifusion = {}
---Writes the values on one line of the log, tables as JSON.
---@param ... any
function infinifusion.log(...) end
---Whether this build has a service on this platform, by its name.
---@param name string such as "smtvv.stat_item_limit"
---@return boolean
function infinifusion.supports(name) end
---The number Infinifusion gave to a `$id` of this mod, or to its skill, quest or flag of that name.
---@param name string
---@return integer
function infinifusion.id(name) end
---No object, where `nil` cannot be: in a description and in a list.
infinifusion.null = nil
infinifusion.tick = {}
---Runs once per frame, while the game is ready. `seconds` is how long the frame is.
---@param fn fun(frame: {seconds: number})
---@return Watch
function infinifusion.tick.on(fn) end
---Runs once, so many seconds later. `seconds` is how long it really was.
---@param seconds number
---@param fn fun(call: {seconds: number})
---@return Watch
function infinifusion.after(seconds, fn) end
---Runs again and again, each time so many seconds have passed, until it is removed.
---@param seconds number
---@param fn fun(call: {seconds: number})
---@return Watch
function infinifusion.every(seconds, fn) end
---Offers other mods a function. It gets what they give and they get what it returns; an error in it is theirs.
---@param name string without dots and spaces
---@param fn fun(...: any): any ... numbers, texts, booleans, lists and tables go across, as copies
---@return Watch
function infinifusion.offer(name, fn) end
---The functions that another mod offers. mod.json names that mod in its `needs`.
---@param id string such as "author.crests"
---@return table<string, ModFunction>
function infinifusion.mod(id) end
---Goes on with the rest of this callback so many seconds later; the game goes on at once. What the callback was given is over then.
---@param seconds number
function infinifusion.wait(seconds) end
---Something the player can choose, in the file infinifusion-mods.ini. Its default says what it is: `true` or
---`false`, a number (`90` takes whole numbers, `90.0` any) or a text.
---@class Setting
---@field setting string its name, one line without `=`
---@field name? string what the player reads
---@field description? string what it does, for the player
---@field default boolean|number|string the mod's own value
---@field min? number
---@field max? number
---@field step? number
---@field choices? (number|string)[] the only values there are, instead of min, max and step

---@class infinifusion.setting
---@overload fun(description: Setting): Definition
infinifusion.setting = {}
---What the player chose for a setting of this mod, or its default. Also outside a callback; the script starts
---again then when the player changes it, unless it has `infinifusion.setting.on`.
---@param name string
---@return any
function infinifusion.setting.get(name) end
---Runs when the player changed settings of this mod while the game runs. `changed` has their new values by name.
---@param fn fun(change: {changed: table<string, boolean|number|string>})
---@return Watch
function infinifusion.setting.on(fn) end
infinifusion.save = {}
---What this mod keeps under a name in the player's save, or nil.
---@param name string
---@return any
function infinifusion.save.get(name) end
---Keeps a value under a name in the player's save, from when they save; nil removes it.
---@param name string
---@param value any a number, text, boolean, list or table
function infinifusion.save.set(name, value) end
infinifusion.save.loaded = {}
---Runs when the player has loaded a save or begun a game.
---@param fn fun(game: {start: "load"|"new"|"reborn"|"newborn"|"godborn"})
---@return Watch
function infinifusion.save.loaded.on(fn) end

---@class unreal
unreal = {}
---A class by its path, for its static functions and to watch any of them.
---@param path string such as "/Script/Project.SaveLoadBase" or "/Game/Path/Asset.Asset_C"
---@return table<string, GameFunction>
function unreal.class(path) end

---Changes properties of an object, a class's defaults or a component of a Blueprint class.
---@overload fun(description: {object: string, set: table, defaults?: boolean, component?: string, class?: string, persistent?: boolean, restore?: boolean}): Definition
unreal.object = {}
---Reads a property of a live object.
---@param path string
---@param property string such as "Font.Size" or "EscapeKeys[0]"
---@return any
function unreal.object.get(path, property) end
---Calls a function of a live object.
---@param path string
---@param name string
---@param ... any
---@return any ...
function unreal.object.call(path, name, ...) end
---The paths of the loaded objects of a class, or with a text in their path. Slow: keep what it finds.
---@param what {class?: string, path?: string, defaults?: boolean}
---@return string[]
function unreal.object.find(what) end

---Changes, adds or removes a row of a data table.
---@type AssetService
---@overload fun(description: {asset: string, row: string|table, set?: table, expect?: table, from?: string|{where: table<string, any>}, remove?: boolean, before?: string, after?: string, row_struct?: string}): Definition
unreal.data_table = {}

---Changes the materials an actor shows.
---@overload fun(description: {object: string, set: table<string, number|table>, persistent?: boolean, restore?: boolean}): Definition
unreal.material = {}
---What the materials an actor shows hold now, one after the other.
---@param object string the path of the actor
---@return {mesh: string, slot: integer, material: string, set: table<string, number|table>}[]
---@overload fun(object: string, parameter: string): number|table
function unreal.material.get(object, parameter) end

---Puts a text, a picture or a bar of your own into one of the game's windows. Its members are the engine's functions for widgets.
---@class unreal.widget
---@overload fun(description: {class: string, parent: string|{class: string}, inside?: string, set?: table<string, any>, slot?: table<string, any>}): Definition

---Changes a console variable.
---@overload fun(description: {name: string, value: number|boolean, persistent?: boolean}): Definition
unreal.console_variable = {}
---Reads a console variable; 0 when there is none of that name.
---@param name string
---@return number
function unreal.console_variable.get(name) end

---@class smtvv
smtvv = {}

---Changes the game's texts.
---@type AssetService
---@overload fun(description: {asset: string, label: string|table, set?: table, expect?: table, from?: string, remove?: boolean}): Definition
smtvv.script_message = {}

---Changes the game's binary tables.
---@type AssetService
---@overload fun(description: {asset: string, table: string|integer, entry?: integer|table|"all", where?: table<string, any>, id?: string, from?: integer|table, set?: table|fun(record: table), raw?: table, record_size?: integer, expect?: table}): Definition
smtvv.tbcr = {}

---@alias EventText string|table<string, string>
---@class EventCommand
---@field command string such as "MESSAGE"; docs/game/rules/event-scripts.md has them all
---@field label? string a name for a `to` to lead to
---@field text? EventText|EventText[] MESSAGE, SEL_MESSAGE: one string, one for each language, or a list of pages
---@field speaker? integer MESSAGE, SEL_MESSAGE: the character's number
---@field voice? string MESSAGE: the path of the sound heard with it
---@field actor? string MESSAGE: who moves their lips; the MOTION commands: who plays it
---@field message? integer|string MESSAGE, SEL_MESSAGE: a line that is there, in place of `text`
---@field choices? {text?: EventText, message?: integer, to?: string}[] SELECT: two or three
---@field to? string where a check, a choice or GOTO_LABEL leads: a label, or a row of the table
---@field flag? string FLAG_CHECK, FLAG_SET
---@field mark? integer TMP_FLAG_CHECK, TMP_FLAG_SET
---@field value? boolean FLAG_SET, TMP_FLAG_SET: false takes it away
---@field item? integer ITEM_CHECK, ITEM_ADD2, ITEM_ADD, ITEM_ERASE
---@field count? integer how many of the item, 1 without it
---@field level? integer LV_CHECK
---@field mission? string|integer MISSION_ENTRY, MISSION_REPORT: a quest of this mod by its name, one of the game by its number
---@field music? string PLAY_BGM: such as "BGM_E40", or the path of a sound
---@field motion? string MOTION, ONESHOT_MOTION, STACK_MOTION: the path of an animation
---@field seconds? number how long music or an animation takes to come in, STOP_BGM: to go
---@field loop? boolean STACK_MOTION: again and again
---@field Value_1? integer
---@field Value_2? integer
---@field Value_3? integer
---@field Text_1? string
---@field Text_2? string
---@field Motion? string
---@field Sound? string

---Puts commands of your own into what an NPC or a scene says and does. Its members are the game's functions for scripts.
---@class smtvv.event_script
---@overload fun(description: {asset: string, messages?: string, before?: string, after?: string, commands: EventCommand[]}): Definition

---@class QuestItem
---@field item integer
---@field count? integer 1 without it

---Gives you a quest of your own, in the log like the game's. Its members are the game's functions for quests.
---@class smtvv.mission_data
---@overload fun(description: {name: string, title: EventText, client?: EventText|integer, description?: EventText, help?: EventText, items?: QuestItem[], rewards?: QuestItem[], macca?: integer, exp?: integer, level?: integer, map?: integer}): Definition

---Gives you a flag that the save keeps. Its members are the game's functions for flags.
---@class smtvv.event_flag
---@overload fun(description: {name: string}): Definition

---Gives you a skill of your own, active or passive, made from one the game has. Its members are the game's functions for skills.
---@class smtvv.skill_data
---@overload fun(description: {name: string, from: integer, title: EventText, help?: EventText, set?: table<string, any>, prefer?: integer}): Definition

---Gives you a demon of your own, made from one the game has. Its members are the game's functions for demons.
---@class smtvv.devil_data
---@overload fun(description: {name: string, from: integer, title?: EventText, profile?: EventText, set?: table<string, any>, enemy?: table<string, any>, fusion?: (integer|table)[], figure?: string, portrait?: string, tables?: table<string, table>, prefer?: integer}): Definition

---Raises or lowers the most HP or MP a unit can have.
---@overload fun(description: {stat: "hp"|"mp", name?: string, amount?: integer, percent?: integer}): Definition
smtvv.unit_cap = {}
---Runs each time the game works out a unit's stats.
---@param fn fun(cap: {unit: string|integer, hp_amount: integer, mp_amount: integer, hp_percent: integer, mp_percent: integer, passive_hp_percent: integer, passive_mp_percent: integer})
---@return Watch
function smtvv.unit_cap.on(fn) end

smtvv.stat_item_limit = {}
---Runs each time the game adds, previews or uses an item that raises HP or MP.
---@param fn fun(limit: {unit: string|integer, hp_limit: integer, mp_limit: integer})
---@return Watch
function smtvv.stat_item_limit.on(fn) end

---@class Unit
---@field name string
---@field level integer
---@field demon integer its number, 0 for a player
---@field place? integer where it stands in the battle that runs: 0 the Nahobino, 1 to 3 his demons, enemies from 5
---@field stock? integer its NkmIndex, nothing for a player and an enemy
---@field side "E_BTL_SIDE_PLAYER"|"E_BTL_SIDE_ENEMY"
---@field hp integer
---@field max_hp integer
---@field mp integer
---@field max_mp integer
---@field actions? integer how many actions it has taken in this battle
---@field in_battle boolean whether it fights in the battle that runs
---@field actor? string the path of the actor that shows it
---@field panel? string its panel on the battle screen, as `parent` of `unreal.widget`: only for the places 0 to 3
---@field skills integer[]
---@field affinities table<string, integer> by element and ailment: `unit.affinities.fire`
---@field ailments table<string, boolean> those it has now: `unit.ailments.sleep`
---@field counters table<string, integer> what the battle counts for it, those not 0: `unit.counters.E_BTL_CNT_BATK`

---A player by name, a demon by its NkmIndex, whoever stands at a place of the battle, or a unit a moment gave.
---@alias Who "E_PLAYER_NAHOBINO"|"E_PLAYER_BOY"|"E_PLAYER_AOGAMI"|integer|{place: integer}|Unit

---Changes a fighter in battle, for an action, a turn, the battle, or until it is removed in every battle.
---@overload fun(description: {unit: Who, set: {affinities?: table<string, integer>, counters?: table<string, integer>}, lasts?: "action"|"turn"|"battle", persistent?: boolean, restore?: boolean}): Definition
smtvv.unit = {}
---A unit as it is now, on the map and in a battle, an enemy too; `nil` when nobody is there.
---@param who Who
---@return Unit?
function smtvv.unit.get(who) end

---One of the game's own ways to aim, by its name in E_BTL_AI_TAR; some need a value: { aim = "E_BTL_AI_TAR_HPRATE", value = 50 }.
---@alias Aim "E_BTL_AI_TAR_AI"|"E_BTL_AI_TAR_RND"|"E_BTL_AI_TAR_WEAK"|"E_BTL_AI_TAR_HPMIN"|"E_BTL_AI_TAR_HPMAX"|"E_BTL_AI_TAR_MINE"|"E_BTL_AI_TAR_MYAI"|{aim: string, value?: integer|string, times?: integer}

---@class BattleMoment
---@field turn integer which turn it is, from 1; each side has its own in it
---@field icons {solid: integer, blinking: integer} the Press Turn icons of the side that acts
---@field units Unit[] everybody who fights

---@class BattleTurn: BattleMoment
---@field side "E_BTL_SIDE_PLAYER"|"E_BTL_SIDE_ENEMY"

---@class BattleUnitTurn: BattleMoment
---@field unit? Unit

---@class BattleHit
---@field place integer
---@field result string what became of it: "E_BTL_REFLECT_RES_BLOCK"
---@field hits integer
---@field damage integer
---@field healing integer
---@field mp_damage integer
---@field mp_healing integer
---@field critical boolean
---@field weak boolean
---@field fell boolean
---@field ailments table<string, boolean>
---@field cured table<string, boolean>

---@class BattleAction: BattleMoment
---@field unit Unit who acts
---@field command string "E_BTL_COMM_ATTACK", "E_BTL_COMM_SKILL", ...; before the action it can become "E_BTL_COMM_WAIT" or "E_BTL_COMM_DEFENCE"
---@field skill? integer 0 for a normal attack; can be changed before the action
---@field kind string "E_BTL_ACT_TYPE_NORMAL" is a turn's own action
---@field ordered_by? string the mod whose smtvv.battle.act it is

---@class BattleChoice: BattleAction
---@field targets Who|Who[]|Aim can be changed
---@field summon? integer|integer[]|{demons: integer|integer[], skill?: integer} whom an enemy calls; can be changed

---@class BattleDone: BattleAction
---@field results BattleHit[]
---@field reflected BattleHit[] what came back at its sender

---@class BattleHitOf: BattleMoment
---@field unit Unit who hits
---@field target Unit who is hit
---@field skill integer 0 for a normal attack; for an item the skill it works by
---@field item? integer
---@field element? string "fire", as in a unit's affinities
---@class BattleHitPre: BattleHitOf
---@field accuracy integer what the game draws with; 255 always hits, 0 never. Can be changed
---@field critical_rate integer level and luck add to it: 255 is always, -1000 never. Can be changed
---@field ailment_chance integer 0 to 255; 255 always works on whoever is not immune. Can be changed
---@class BattleHitPost: BattleHitOf
---@field result string what became of it: "E_BTL_REFLECT_RES_HIT"
---@field critical boolean
---@field weak boolean whether the target is weak to it
---@field reflected boolean whether it is an attack that came back
---@field hp integer the target's HP before this hit
---@field damage integer 0 for none. Can be changed; the last number set counts, damage or healing
---@field healing integer 0 for none. Can be changed
---@field mp_damage integer 0 for none. Can be changed
---@field mp_healing integer 0 for none. Can be changed

---@class BattleFall: BattleMoment
---@field unit Unit
---@field by? Unit who acted then

---@class BattlePlace: BattleMoment
---@field place integer
---@field unit? Unit who stands there now
---@field left? Unit who did before

---@class BattleFinish: BattleMoment
---@field result string how it ended: "E_BTL_END_ENEMY_0" when all enemies fell

---The moments of a battle, and extra actions in it.
smtvv.battle = {start = {}, turn = {}, unit_turn = {}, enemy_ai = {}, action = {}, hit = {}, fall = {}, place = {}, finish = {}}
---@param fn fun(battle: BattleMoment)
---@return Watch
function smtvv.battle.start.on(fn) end
---When a side's turn begins, and when it has used its last icon.
---@param when "pre"|"post"
---@param fn fun(turn: BattleTurn)
---@return Watch
function smtvv.battle.turn.on(when, fn) end
---When it is somebody's turn to act, and when they are done.
---@param when "pre"|"post"
---@param fn fun(turn: BattleUnitTurn)
---@return Watch
function smtvv.battle.unit_turn.on(when, fn) end
---When the game's AI has decided what an enemy does: what you change is done instead.
---@param fn fun(ai: BattleChoice)
---@return Watch
function smtvv.battle.enemy_ai.on(fn) end
---Before anything of an action is done, and when its hits are worked out.
---@param when "pre"
---@param fn fun(action: BattleChoice)
---@return Watch
---@overload fun(when: "post", fn: fun(action: BattleDone)): Watch
function smtvv.battle.action.on(when, fn) end
---Once for each target before the game draws, and once for each hit before it counts.
---@param when "pre"
---@param fn fun(hit: BattleHitPre)
---@return Watch
---@overload fun(when: "post", fn: fun(hit: BattleHitPost)): Watch
function smtvv.battle.hit.on(when, fn) end
---@param fn fun(fall: BattleFall)
---@return Watch
function smtvv.battle.fall.on(fn) end
---When somebody comes to a place or leaves it.
---@param fn fun(place: BattlePlace)
---@return Watch
function smtvv.battle.place.on(fn) end
---@param fn fun(battle: BattleFinish)
---@return Watch
function smtvv.battle.finish.on(fn) end
---Orders an extra action, without a turn or an icon, once the running one is over.
---@param action {unit: Who, skill?: integer, targets?: Who|Who[]|Aim}
function smtvv.battle.act(action) end
