# The rules of the moon

**Read in the game's code and Blueprints; how it moves, and what a mod can do with it, was checked in the running game** (Windows).

The moon has 16 phases: new (`E_MOON_AGE_SILENT`), seven growing, full (`E_MOON_AGE_FULL`), seven shrinking (`_REV`).

## How it moves

A phase takes **15 seconds of walking**, so the whole moon takes 4 minutes. Time counts while

- you move the stick or the keys, or an animation moves you, and
- you may move at all: not in a talk, a menu or a scene.

On the large map of Tokyo a phase takes 3 seconds. In a battle the moon stands still. On map 35 it stands still while the flag `sflag0017_time_stopped` is set. The flag `sflag0024_MoonAgeLock` only hides it: no sign in the corner, no sound; it still moves.

A scene of the story can set it: `LV_E0235` sets it to the shrinking half moon, `MM_M060_EM2332` moves it one phase on.

## What it changes

| When | What happens |
| --- | --- |
| New moon | [Beaten demons come back](map-demons.md#when-they-come-back) in Da'at. |
| New moon | Riberama ends. |
| Each phase | [Estoma](../estoma.md) takes Magatsuhi: 20 of 100, or 16 with the Miracle Estoma Field II. |
| Each phase | [Timed quests](../mission_data.md#timeattackmissionupdatemoonage) lose time: the moon is their clock. |
| New moon | The skills that wait for a new moon come one turn closer. |
| New and full moon | [Demons are in a good mood](negotiation.md#its-mood-and-the-moon), or do not talk at all. |
| New and full moon | [Fusion accidents](fusion.md#accidents) happen more often. |

## What a mod can do

```lua
local ui, data = smtvv.ui_manager, smtvv.game_data

-- Runs at every change.
data.AddMoonAge.on("post", function()
    -- A phase takes 30 seconds. 1 is the game's own speed, 0 stops the moon, 100 is the slowest.
    ui.MoonAge_SetCounterUpdateSecond(2)
    if data.GetMoonAge() == "E_MOON_AGE_FULL" then
        infinifusion.log("full moon")
    end
end)
```

`smtvv.ui_manager.MoonAge_addMoonAge()` lets the moon go one phase on, with its sign and sound.

The speed goes back to 1 with each map, so set it again there. `smtvv.game_data.SetMoonAge` sets the phase but leaves the sign in the corner as it is; `smtvv.ui_manager.MoonAge_changeMoonAge` changes both.
