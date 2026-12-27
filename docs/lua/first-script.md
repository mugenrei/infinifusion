# Your first script

JSON says what the game's data is. A Lua script is for everything with a "when" or an "if" in it: when a save loads, if this is a
Godborn game, ten more for each level. Players install nothing extra, Lua is inside Infinifusion.

If a fixed value is all you need, stay with JSON. It is shorter.

A script is a file called `main.lua` in the mod's folder, next to `mod.json`. It can be alone there or together with JSON files.

## Hello

`hello/mod.json`:

```json
{ "id": "yourname.hello", "name": "Hello" }
```

`hello/main.lua`:

```lua
infinifusion.log("Hello from Lua")

local last

infinifusion.tick.on(function()
    local map = smtvv.map_data.GetMapID()
    if map ~= last then
        last = map
        infinifusion.log("You are on map", map)
    end
end)
```

Start the game, walk to another area, and look into `infinifusion.log`:

```text
[API] yourname.hello: Hello from Lua
[API] yourname.hello: started: 0 JSON definitions, main.lua
[API] yourname.hello: You are on map 0
[API] yourname.hello: You are on map 903
```

903 is the title screen.

## What happened

`main.lua` runs **once**, from top to bottom, when the game starts and again when you save the file. After that, two things stay: what it changed, and the
functions it gave to an `on`.

`infinifusion.tick.on(...)` is such an `on`. It says: run this function in every frame. There are others, for a hit in a battle,
a loaded save or a call of a game function.

`smtvv.map_data.GetMapID()` asks the game a question. The game has 183 libraries of functions like that, and each is
under `smtvv`. [The game's functions](../game/README.md) tells what every one of them does.

> [!WARNING]
> You can ask the game only **inside** such a function, not at the top of the file. `main.lua` runs while the game is still
> starting, and on another thread. A question there is an error, and the script stops.

`infinifusion.log` writes a line under your mod's name. Use it a lot. There is no `print`.

## A change in Lua

Everything you can write in JSON, you can write in Lua too. It has the same names and the same values, in Lua's brackets:

`hello-camera/mod.json`:

```json
{ "id": "yourname.hello-camera" }
```

`hello-camera/main.lua`:

```lua
-- See wider while you walk. The game's own is 60 to 70.
smtvv.tbcr {
    asset = "camera_settings", table = "map_presets", entry = "all",
    set = { ["standard.fov"] = 85 }
}
```

The game reads this one when it starts, so restart to see it.

That is handy when you need the same change twenty times:

`cheap-skills/mod.json`:

```json
{ "id": "yourname.cheap-skills" }
```

`cheap-skills/main.lua`:

```lua
-- Agi, Bufu, Zio and Zan for 5 MP. The entry is the skill's ID minus 1.
for _, skill in ipairs({ 1, 16, 31, 46 }) do
    smtvv.tbcr {
        asset = "skill_data", table = "skills", entry = skill - 1,
        expect = { mp_cost = 10 },
        set = { mp_cost = 5 }
    }
end
```

## When it doesn't work

An error in `main.lua` stops the whole mod, its JSON files too, and the log has the line:

```text
[API] yourname.hello: error: left out: hello/main.lua:5: attempt to index a nil value (global 'smtv')
```

An error inside a function you gave to `on` ends only that run. The game goes on, and the function runs again the next time.

After you change `main.lua`, save it. If the game runs, the script starts again from the top a moment later, and what the old one
changed is taken back first. What it did in the game, such as giving you an item, stays done.

## Let the editor help

Infinifusion comes with files that make an editor complete the names of a script, show what each function does and mark a wrong
name before the game runs. [How to set it up](https://github.com/mugenrei/infinifusion/tree/master/plugins/lua-completion) takes a
minute in Visual Studio Code.

## Next

- [Ask, change, call, watch](game.md): everything a script can do with the game, battles too.
- [Fast and correct](timing.md): when things run, and the mistakes everybody makes.
- [The game's functions](../game/README.md): all of them, by subject and by name.
- [A gift when a save loads](../cases/save-loaded.md), [a new Miracle](../cases/new-miracle.md) and
  [a small quest](../cases/first-request.md): whole mods.
