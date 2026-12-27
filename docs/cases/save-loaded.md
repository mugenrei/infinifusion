# A gift when a save loads

JSON says what the game's data is. A script can say **when** and **if**. This one waits until you load a save, looks
into your bag, and if you have fewer than ten Life Stones it fills them up to ten.

It is short, and it has all three things a script does: it waits for something, asks a question and does something.

`life-stones/mod.json`:

```json
{ "id": "yourname.life-stones", "name": "Ten Life Stones" }
```

`life-stones/main.lua`:

```lua
local life_stone = 1
local wanted = 10

infinifusion.save.loaded.on(function(game)
    if game.start ~= "load" then return end -- Not for a new game.
    local have = smtvv.item_data.ItemGetNum(life_stone)
    if have < wanted then
        smtvv.item_data.ItemGet(life_stone, wanted - have)
        infinifusion.log("Life Stones:", have, "before,", wanted, "now")
    end
end)
```

## Wait for something

```lua
infinifusion.save.loaded.on(function(game) end)
```

`infinifusion.save.loaded` is the moment after a save was loaded or a new game began, when everything is there. `game.start` says which
of them it was.

There are more such moments, a battle's for example. And you can wait for any function of the game: it has 183 libraries of them, and
[Wait for something](../lua/game.md#wait-for-something) shows how.

## Ask, then do

`ItemGetNum(1)` asks how many of item 1 you have. `ItemGet(1, 4)` gives you four. The numbers are on
[Item IDs](../ids/items.md); 1 is the Life Stone.

The answer is there at once, as a normal Lua number, so `have < wanted` just works.

These calls only work inside a function that the game runs, like this one. At the top of `main.lua` there is no
game to ask yet, and a call there is an error. That is why every question sits inside an `on`.

## See what it did

`infinifusion.log` writes a line under your mod's name:

```text
[API] yourname.life-stones: Life Stones: 3 before, 10 now
```

## Things to try

- Another item: change the number.
- Only once in each playthrough: ask `infinifusion.save.get("gift")` first, and call `infinifusion.save.set("gift", true)`
  when you gave it. The game's save keeps that for you.
- Only in a Godborn game: ask `smtvv.event_flag.CheckEventFlagValue(801)` first. It is `true` in one.
- Something that already happened before you save stays in the save, like anything you do in the game. Test it on a
  save you don't need.

Next: [a new Miracle](new-miracle.md), which puts JSON and Lua together, or [Lua from the start](../lua/first-script.md).
