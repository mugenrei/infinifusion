# Lua scripts

JSON changes data: a table row, a name, a property. It can't decide anything
while you play. When a mod needs a rule ("only in a Godborn run", "a bit more
per Miracle learned", "do X after the player does Y"), that part is a Lua script.

A script is a `main.lua` in your mod folder. A mod can have only JSON, only Lua,
or both:

```text
~mods\Infinifusion\
  my-mod\
    mod.json
    main.lua
```

Every folder with a `main.lua` loads when the game starts. Unlike JSON, F6
doesn't reload it; restart the game after changing it. If you only want some
scripts, list their folders in `infinifusion.ini`:

```ini
[API]
LuaMods=my-mod;other-mod
```

## The smallest script

```lua
return {
    id = "me.hello",
    name = "Hello",
    initialize = function()
        infinifusion.log("hello from Lua")
    end
}
```

The file returns a table. `id` must be unique: if your mod has a `mod.json` too,
give the script its own id (`me.my-mod-rules`, say). `initialize` runs once.
`infinifusion.log` writes to `infinifusion.log`; there's no `print`.

## Reacting to the game

`infinifusion.register(point, fn)` calls your function every time the game
reaches that point, on the game's own thread. Inside, `ctx` is the call: read
values with `ctx:get`, change them with `ctx:set`, call game functions with
`ctx:invoke`.

**Unit caps.** `smtvv.unit_cap` runs whenever the game works out a party
member's max HP and MP. This raises the HP cap by whatever HP % the unit's own
passive skills give (Life Spring 999 to 1148):

```lua
infinifusion.register("smtvv.unit_cap", function(ctx)
    ctx:set("hp_percent", ctx:get("hp_percent") + ctx:get("passive_hp_percent"))
end)
```

The values are `hp_amount`, `hp_percent`, `mp_amount`, `mp_percent` (what gets
added to 999) and `passive_hp_percent`, `passive_mp_percent` (read from the
unit's skills). The game still does its own rounding. A cap can go up to 32767,
the most a save holds. Above 9999 the status screen only shows the last four
digits; the party and item lists show them all.

**Stat items.** `smtvv.stat_item_limit` runs when an HP or MP item like Health
Balm is used or previewed. `hp_limit` and `mp_limit` are where it stops
(999 by default). Steam only for now: on Switch, registering it is an error, so
wrap it in `pcall` if your mod should still load there:

```lua
pcall(infinifusion.register, "smtvv.stat_item_limit", function(ctx)
    ctx:set("hp_limit", 9999)
end)
```

**Game functions.** `unreal.function.pre` and `unreal.function.post` run right
before and after a game or Blueprint function. Give the function's path:

```lua
local learn = "/Script/Project.BPL_GodParameter.GodParameterSkillLearning"
infinifusion.register("unreal.function.post", learn, function(ctx)
    infinifusion.log("learned Miracle " .. ctx:get("argSkillID"))
end)
```

The game's function always runs, once. In `pre` you can change its inputs, in
`post` its outputs and return value.

**Every frame.** `infinifusion.tick` runs once per frame. Keep it cheap.

## Calling the game

`ctx:invoke` calls a game function right now and gives back its outputs. Most
of the useful ones are static library functions:

```lua
local outcome = ctx:invoke {
    object = "/Script/Project.BPL_EventFlag", row = "defaults",
    class = "/Script/Project.BPL_EventFlag",
    name = "CheckEventFlagValue", arguments = { flag = "801" }
}
if outcome.error == 0 and outcome.value.outputs.ReturnValue == "True" then
    -- Godborn run
end
```

Arguments and outputs are text, the way Unreal writes them: `"801"`, `"True"`.
Enum names keep their own quotes inside the string: `'"E_PLAYER_NAHOBINO"'`. A non-zero
`error` means it failed; `message` says why.

A call costs about 0.03 ms on a PC, up to 0.09 ms in very big classes. That's
nothing once, but a menu can run your callback a hundred times in one frame. If
you ask the game something in a callback, keep the answer for the rest of the
frame:

```lua
local flag = "/Script/Project.BPL_EventFlag"
local godborn -- nil until the game is asked this frame

local function is_godborn(ctx)
    if godborn == nil then
        local outcome = ctx:invoke { object = flag, row = "defaults", class = flag,
            name = "CheckEventFlagValue", arguments = { flag = "801" } }
        if outcome.error ~= 0 then error(tostring(outcome.message)) end
        godborn = outcome.value.outputs.ReturnValue == "True"
    end
    return godborn
end

-- in initialize:
infinifusion.register("infinifusion.tick", function() godborn = nil end)
```

If something changes the answer mid-frame, clear it in a `post` hook on that
function, before you use it again. When all runs of one callback take more than
8 ms in a frame, the log says so with a `PERF-WARN` line.

## When it goes wrong

An error in a callback is logged with your mod's id, and whatever it set is
thrown away, so the game keeps its own value. If it fails in three frames in a
row, that callback is switched off for the session. An error in `initialize` stops the
whole script.

## What's there

Lua 5.4 with `string`, `table`, `math` and `utf8`, plus `pcall`. No `io`, `os`,
`require` or `load`: a script talks to the game only through `infinifusion`.
It's not a sandbox, though. A script is code the player chose to run, same as a
DLL mod.
