# Your first script

JSON says what the game's data is. A Lua script is for everything with a "when" or an "if" in it: when a save loads, if this is a
Godborn run, ten more for each level. Players install nothing extra, Lua is inside Infinifusion.

If a fixed value is all you need, stay with JSON. It is shorter, and it reloads while the game runs.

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

`main.lua` runs **once**, from top to bottom, when the game starts. After that, two things stay: what it changed, and the
functions it gave to an `on`.

`infinifusion.tick.on(...)` is such an `on`. It says: run this function in every frame. There are others, for a call of a game
function or for the moment the game works out somebody's HP.

`smtvv.map_data.GetMapID()` asks the game a question. The game has 118 libraries of functions like that, and each is under `smtvv`.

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
unreal.data_table {
    asset = "/Game/Blueprints/Character/Base/PlayerCameraInitParamTbl",
    row = "NewRow_",
    set = { Camera_FOV = 95 }
}
```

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

After you change `main.lua`, restart the game. Only JSON reloads while it runs.

## Next

- [Ask, change, call, watch](game.md): everything a script can do with the game.
- [Fast and correct](timing.md): when things run, and the mistakes everybody makes.
- [Game functions](functions.md): the ones I have used, with an example for each.
- [A gift when a save loads](../cases/save-loaded.md) and [a new Miracle](../cases/new-miracle.md): whole mods.
