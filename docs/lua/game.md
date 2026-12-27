# Ask, change, call, watch

A script can do a few things with the game. This page has the usual way to do each one; the exact rules are in the
[reference](../REFERENCE.md#lua).

| You want to | Write | Where |
| --- | --- | --- |
| [Change data](#change-data) | `unreal.data_table { ... }` | Anywhere |
| [Wait for something](#wait-for-something) | `something.on(function(call) ... end)` | Anywhere |
| [Call a function of the game](#call-a-function-of-the-game) | `smtvv.item_data.ItemGetNum(1)` | Only inside an `on` |
| [Read an object](#read-an-object) | `unreal.object.get(path, "Name")` | Only inside an `on` |
| [Remember something](#remember-something) | `infinifusion.save.set("wins", 3)` | Only inside an `on` |
| [Work with other mods](#work-with-other-mods) | `infinifusion.mod("author.crests").give(...)` | Only inside an `on` |

## Change data

Every service from the JSON side is a function, with the same name: `unreal.data_table`, `smtvv.tbcr`, `smtvv.skill_data`,
`unreal.widget` and [all the others](../REFERENCE.md#definition-services). In Lua you can keep what it returns and change your mind later:

```lua
local bloom = unreal.console_variable { name = "r.BloomQuality", value = 0 }

bloom:replace { name = "r.BloomQuality", value = 1 } -- Another value.
infinifusion.log(bloom:state())                      -- What became of it.
bloom:remove()                                       -- Back to what the game had.
```

This one turns bloom off at the title screen and on again everywhere else:

`no-title-bloom/mod.json`:

```json
{ "id": "yourname.no-title-bloom" }
```

`no-title-bloom/main.lua`:

```lua
local title_screen = 903
local bloom

infinifusion.tick.on(function()
    local at_title = smtvv.map_data.GetMapID() == title_screen
    if at_title and not bloom then
        bloom = unreal.console_variable { name = "r.BloomQuality", value = 0 }
    elseif bloom and not at_title then
        bloom:remove()
        bloom = nil
    end
end)
```

Remember that data only shows when the game reads it. A new value for a table that is already loaded waits until the game loads
it again. See [when a change shows](../concepts/manifest.md#when-a-change-shows).

## Wait for something

`on` belongs to the thing you wait for:

| Write | Your function runs |
| --- | --- |
| `infinifusion.tick.on(fn)` | In every frame |
| `infinifusion.every(1, fn)`, `infinifusion.after(5, fn)` | Every second, or once in five seconds: [Later](timing.md#later) |
| `smtvv.battle.hit.on("post", fn)` and more | At each moment of a battle: [Battles](battles.md) |
| `infinifusion.save.loaded.on(fn)` | When a save was loaded or a new game began |
| `smtvv.<library>.<Function>.on("post", fn)` | After each call of that game function. `"pre"` is before it |
| `unreal.class("/Game/...").<Function>.on("post", fn)` | The same, for a Blueprint's function |
| `smtvv.unit_cap.on(fn)` | When the game works out the HP and MP limit of a party member |
| `smtvv.stat_item_limit.on(fn)` | When an item that raises HP or MP is used or previewed. Steam only |

For a game function, your function gets the call:

```lua
smtvv.god_parameter.GodParameterSkillLearning.on("post", function(call)
    infinifusion.log("Miracle", call.argSkillID, "learned:", call.ReturnValue)
end)
```

`call` has the function's inputs by name, `call.ReturnValue` after it ran, and `call.self`, the object it ran on.

You can also change a call. Set an input in `"pre"`, or the result in `"post"`:

```lua
-- Everything the game hands you as Life Stones comes in threes.
smtvv.item_data.ItemGet.on("pre", function(call)
    if call.ID == 1 then call.Num = call.Num * 3 end
end)
```

Three things to know about that:

- The game's own function always runs, once. You can change what goes in and what comes out, and you can't skip it.
- A function can be called from many places. Check the values before you change something.
- You see the calls that go through Blueprints. When the game's C++ code does the same thing directly, your function does not run. So
  log first, play a bit, and look if it runs when you need it.

A Blueprint's function goes by the class path, which ends in `_C`. If the game hasn't loaded that Blueprint yet, your function
starts to work once it does:

```lua
local window = unreal.class("/Game/Blueprints/UI/KamuiWindow/WB_KamuiWindow.WB_KamuiWindow_C")
window.InitSkillSortList.on("post", function() infinifusion.log("The Miracle window lists its Miracles") end)
```

To stop, keep what `on` returns and call `:remove()` on it.

## Call a function of the game

```lua
infinifusion.tick.on(function()
    local level = smtvv.party_data.GetPlayerLevel("E_PLAYER_NAHOBINO")
    local stones = smtvv.item_data.ItemGetNum(1)
end)
```

- `smtvv.party_data` is the game's library `BPL_PartyData`, in small letters with `_` between the words. The functions keep the
  game's names.
- Give every argument, in order. If one is missing or wrong, the error says what the function takes, like
  `missing Num: ItemGet(ID: integer, Num: integer)`.
- An enum value is its name as text: `"E_PLAYER_NAHOBINO"`.
- If a function gives back several values, you get all of them: `local x, y, z = unreal.math.BreakVector(position)`.
- A call really happens. If you give yourself an item, it is in your save the next time you save.

Unreal's own libraries are under `unreal`, and [their functions](../game/engine/README.md) are explained too:

```lua
infinifusion.tick.on(function()
    local sum = unreal.math.Add_VectorVector({ X = 1, Y = 2, Z = 3 }, { X = 10, Y = 0, Z = 0 })
end)
```

## Finding a function

[The game's functions](../game/README.md) has all 2,433 of them. Search there for what you want to do ("item", "level", "moon"), or
open the library that sounds right. Each entry has what the function takes and gives, what it answered in the running game, and how
sure we are.

These are good ones to wait for:

| When | Function |
| --- | --- |
| The game hands out an item | [`smtvv.item_data.ItemGet`](../game/item_data.md#itemget) |
| A flag is set or cleared | [`smtvv.event_flag.SetEventFlag`](../game/event_flag.md#seteventflag) |
| A Miracle is learned | [`smtvv.god_parameter.GodParameterSkillLearning`](../game/god_parameter.md#godparameterskilllearning) |

To see when a function runs and with what, wait for it, log its inputs and do the thing in the game:

```lua
smtvv.item_data.ItemGet.on("pre", function(call)
    infinifusion.log("ItemGet", call.ID, call.Num)
end)
```

A wrong name is an error that lists the names that come close. To see who calls what, open the paks in [FModel](https://fmodel.app) and
look at the Blueprint that does what you want: a `BPL_` name is a library, `BPL_ItemData` is `smtvv.item_data`.

Test on a save you don't need. A function that no mod has called before can do anything.

## Read an object

```lua
infinifusion.tick.on(function()
    local mash = "/Game/Blueprints/Character/Devil/Dev225/Dev225.Dev225_C:CharaParam_GEN_VARIABLE"
    local ok, scale = pcall(unreal.object.get, mash, "m_NkmScale")
    if ok then infinifusion.log("scale", scale) end
end)
```

| Write | It does |
| --- | --- |
| `unreal.object.get(path, "Property")` | Reads one property. `"ColorAndOpacity.R"` and `"List[0]"` reach inside |
| `unreal.object.call(path, "Function", ...)` | Calls a function of that object |
| `unreal.object.find { class = "/Script/UMG.Image" }` | The paths of all loaded objects of a class |
| `unreal.console_variable.get("r.BloomQuality")` | The value of a console variable |
| `unreal.material.get(actor)` | The [materials](../REFERENCE.md#unrealmaterial) an actor shows, with all their parameters |
| `smtvv.unit.get("E_PLAYER_NAHOBINO")` | A [unit](../REFERENCE.md#a-unit) as it is now, an enemy too: name, level, HP, skills, affinities, ailments, its actor |

An object that is not loaded is an error. `pcall`, as above, lets the script go on.

To **write** a property, define a change with `unreal.object { ... }`, as in JSON. There is no `set`: that way
it goes back when your mod is removed.

`find` looks at every object in the game and takes about 20 ms, more than a whole frame. Do it once and keep the paths. For things
that stand in the world, this is much faster:

```lua
infinifusion.tick.on(function()
    local settings = unreal.gameplay_statics.GetAllActorsOfClass("/Script/Engine.WorldSettings")
end)
```

## Remember something

A variable of your script is gone when the game closes. What belongs to this playthrough goes into the player's save:

```lua
smtvv.battle.finish.on(function(battle)
    if battle.result == "E_BTL_END_ENEMY_0" then -- All enemies fell.
        infinifusion.save.set("wins", (infinifusion.save.get("wins") or 0) + 1)
    end
end)
```

It is saved when the player saves, and an older save brings back what was there then. Names are your own: another mod's `wins` is
another one. More: [the player's save](../REFERENCE.md#the-players-save).

What the player should choose, such as a difficulty, is [a setting](../REFERENCE.md#infinifusionsetting).

## Work with other mods

A mod can offer functions to others. This one, `example.notice`, shows a text on the screen for whoever asks:

```lua
infinifusion.offer("show", function(text) -- What it does with the text.
end)
```

Another mod calls it by the first one's `id`, and says in its `mod.json` that it [needs](../concepts/manifest.md#a-mod-that-needs-another)
it:

```lua
infinifusion.save.loaded.on(function()
    infinifusion.mod("example.notice").show("Welcome back")
end)
```

Two whole mods to try: [notice](https://github.com/mugenrei/infinifusion/tree/master/plugins/examples/lua/notice), and
[map-notice](https://github.com/mugenrei/infinifusion/tree/master/plugins/examples/lua/map-notice), which uses it.
The rules: [functions for other mods](../REFERENCE.md#functions-for-other-mods).

## Values

What you read is a normal Lua value, and you can give it back the same way. An enum value is its name, an object is its path, a
struct is a table with names, a list is a table with places. No object is `nil`.

All kinds: [values](../REFERENCE.md#values).
