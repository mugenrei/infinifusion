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
---The function does not run any more.
function Watch:remove() end

---A definition service: call it with a description, or watch what it did to the assets the game loads.
---@class AssetService
---@field on fun(fn: fun(event: {asset: string, error?: string})): Watch

---A function of the game can be watched too. `call` has its inputs by name, `self` and, after it, `ReturnValue`.
---@class GameFunction: function
---@field on fun(when: "pre"|"post", fn: fun(call: table)): Watch

---@class infinifusion
infinifusion = {}
---Writes the values on one line of the log, tables as JSON.
---@param ... any
function infinifusion.log(...) end
---Whether this build has a service on this platform, by its name.
---@param name string such as "smtvv.stat_item_limit"
---@return boolean
function infinifusion.supports(name) end
---No object, where `nil` cannot be: in a description and in a list.
infinifusion.null = nil
infinifusion.tick = {}
---Runs once per frame, while the game is ready. `seconds` is how long the frame is.
---@param fn fun(frame: {seconds: number})
---@return Watch
function infinifusion.tick.on(fn) end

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
---@overload fun(description: {asset: string, row: string|table, set?: table, expect?: table, from?: string, remove?: boolean, before?: string, after?: string, row_struct?: string}): Definition
unreal.data_table = {}

---Changes the materials an actor shows.
---@overload fun(description: {object: string, set: table<string, number|table>, persistent?: boolean, restore?: boolean}): Definition
unreal.material = {}
---What the materials an actor shows hold now, one after the other.
---@param object string the path of the actor
---@return {mesh: string, slot: integer, material: string, set: table<string, number|table>}[]
---@overload fun(object: string, parameter: string): number|table
function unreal.material.get(object, parameter) end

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
---@overload fun(description: {asset: string, table: string|integer, entry?: integer|table, id?: string, set?: table, raw?: table, record_size?: integer, expect?: table}): Definition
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
---@field hp integer
---@field max_hp integer
---@field mp integer
---@field max_mp integer
---@field in_battle boolean whether it fights in the battle that runs
---@field actor? string the path of the actor that shows it

smtvv.unit = {}
---A unit of the party as it is now, on the map and in a battle; `nil` for a number without a demon.
---@param who integer a demon by its NkmIndex, or a player by name
---@return Unit?
---@overload fun(who: "E_PLAYER_NAHOBINO"|"E_PLAYER_BOY"|"E_PLAYER_AOGAMI"): Unit
function smtvv.unit.get(who) end
