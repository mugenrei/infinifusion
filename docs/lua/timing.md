# Fast and correct

## When things run

1. The game starts. Infinifusion reads your JSON files, then runs `main.lua` once, from top to bottom.
2. Only when `main.lua` is done do your `on` functions start to run, on the game's own thread.
3. From then on the game waits for each of them. It can't draw the next frame before yours is done.

So `main.lua` can take its time, and an `on` function can't.

## One frame is 16 ms

At 60 frames per second, everything the game does in a frame has to fit in 16 ms. This is what I measured:

| | PC | Switch |
| --- | --- | --- |
| One call to the game | 0.01 to 0.02 ms | 0.2 to 0.5 ms |
| `unreal.object.find` | About 20 ms | Not measured |

One call is nothing. A hundred in one frame are up to 2 ms on a PC and 20 to 50 ms on the Switch, which is more than the whole
frame. That happens faster than you think: when you open the Items menu, the game asks for the HP limit again and again.

If your functions take more than 8 ms in a frame, the log says which:

```text
[API] yourname.skill-cap: slow: callback at smtvv.unit_cap held the game for 11 ms in one frame
```

## Ask once, keep the answer

```lua
local godborn -- What the game said in this frame, or nil.

infinifusion.tick.on(function() godborn = nil end)

smtvv.unit_cap.on(function(cap)
    if godborn == nil then
        godborn = smtvv.event_flag.CheckEventFlagValue(801)
    end
    if godborn then cap.hp_amount = cap.hp_amount + 1000 end
end)
```

The first function forgets the answer in every new frame. The second one asks only if there is none yet. It runs a hundred times
and asks once.

Compare with `== nil` and not with `not godborn`. A `false` is an answer too.

For something that changes slowly, ask less than once a frame:

```lua
infinifusion.every(1, function() -- Once a second.
    infinifusion.log("Level", smtvv.party_data.GetPlayerLevel("E_PLAYER_NAHOBINO"))
end)
```

Better still, don't ask again and again at all. Wait for the function that changes it.

## Later

| Write | It runs |
| --- | --- |
| `infinifusion.after(2, fn)` | Once, two seconds later |
| `infinifusion.every(0.5, fn)` | Every half second, until you `:remove()` it |
| `infinifusion.wait(2)` | Inside a function: the rest of it goes on two seconds later |

`wait` does not stop the game. It is good for things that come one after the other:

```lua
smtvv.battle.start.on(function()
    infinifusion.wait(2)
    for left = 3, 1, -1 do
        infinifusion.log("in " .. left)
        infinifusion.wait(1)
    end
    infinifusion.log("now")
end)
```

After a `wait` the moment has passed. What the function was given, such as `hit` or `call`, is gone, so read what you need before it.
Work that is too long for one frame can use `infinifusion.wait(0)` between the pieces: each goes on in the next frame.

## Mistakes everybody makes

**Asking the game at the top of `main.lua`.** The game isn't there yet. Put the question inside an `on`.

**Changing a value and wondering why nothing happens.** The game works out a unit's HP when something changes: a level-up, an item,
a skill. If your rule changes and theirs doesn't, ask the game to do it again, like
[the Miracle guide](../cases/new-miracle.md#what-it-does) does.

**Giving 255 to `UpdateNkmParam`.** `GetNkmEntryListArray` gives all 30 places of the stock, and an empty one is 255. The game crashes
if you pass it on.

**Overwriting other mods.** In `unit_cap`, write `cap.hp_amount = cap.hp_amount + 100`, not `= 100`. Other mods add there too.

**Keeping the `call`.** It is only good while your function runs. Copy the values you need into variables of your own.

**Hiding errors with `pcall`.** It is for things you expect, like an object that isn't loaded. Everywhere else, let it fail: the log
then has the line and the reason.

**An endless loop.** There is no limit that stops it. In an `on` it hangs the game.

**Forgetting `local`.** `count = 0` works, and is one variable for your whole script. Other mods don't see it, each mod has its own Lua.

## When it fails

- An error in `main.lua` stops the mod and takes back everything it did.
- An error in an `on` function ends that run. What it had changed in the call is dropped, and the game keeps its own values. The next
  time it runs again. If it fails every time, the log has it once every 10 seconds, not in every frame.

## What Lua has here

Lua 5.4, with `string`, `table`, `math`, `utf8` and `pcall`. There is no `io`, `os`, `load`, `print` and no coroutines; `infinifusion.wait`
does what you would want them for. A mod can't read files.

A long script can have several files. `require "battle.hits"` gives what `battle/hits.lua` in your mod's folder returns:
[a script in several files](../REFERENCE.md#a-script-in-several-files).

That is not a safety wall. A mod is a program you choose to run, so take mods from people you trust.

## Steam and Switch

The same script runs on both. Where one has something the other doesn't, ask first:

```lua
if infinifusion.supports("smtvv.stat_item_limit") then
    smtvv.stat_item_limit.on(function(limit) limit.hp_limit = limit.hp_limit + 1000 end)
end
```

On the Switch everything takes longer, see the table above. Test your mod there, if you say it works there.
