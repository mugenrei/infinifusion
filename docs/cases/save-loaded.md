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

smtvv.game_data.RestoreActivityIDfromGameData.on("post", function()
    local have = smtvv.item_data.ItemGetNum(life_stone)
    if have < wanted then
        smtvv.item_data.ItemGet(life_stone, wanted - have)
        infinifusion.log("Life Stones:", have, "before,", wanted, "now")
    end
end)
```

## Wait for something

```lua
smtvv.game_data.RestoreActivityIDfromGameData.on("post", function() end)
```

The game has 183 libraries of functions, and [`smtvv.game_data`](../game/game_data.md) is one of them. The game calls
`RestoreActivityIDfromGameData` at the end of loading a save, so it is a good sign that everything is there.
`"post"` runs your function after the game's own, `"pre"` before it.

How do you find such a function? [The game's functions](../game/README.md) has all of them, with what each does and which
Blueprints call it. [Finding a function](../lua/game.md#finding-a-function) shows how I go about it.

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
- Only in a Godborn game: ask `smtvv.event_flag.CheckEventFlagValue(801)` first. It is `true` in one.
- Something that already happened before you save stays in the save, like anything you do in the game. Test it on a
  save you don't need.

Next: [a new Miracle](new-miracle.md), which puts JSON and Lua together, or [Lua from the start](../lua/first-script.md).
