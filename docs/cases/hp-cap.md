# HP above 999

The game stops a party member's HP and MP at 999. `smtvv.unit_cap` moves that limit. A fixed limit is one line of
JSON. A limit that depends on something is a script, and this guide does both.

## A fixed limit

`hp-cap/mod.json`:

```json
{ "id": "yourname.hp-cap", "name": "Higher HP cap" }
```

`hp-cap/cap.json`:

```json
{ "smtvv.unit_cap": [
    { "stat": "hp", "name": "higher-hp", "amount": 1000 },
    { "stat": "mp", "name": "higher-mp", "percent": 20 } ] }
```

HP can now reach 1999, and MP 1198, which is 999 and 20 percent.

- The name is yours. If two mods add something under different names, both count. Under the same name, the one with
  the higher priority wins.
- This moves the limit, not the HP. A demon with 700 HP still has 700. It can now grow further than 999.
- The game keeps the limit when it works out a unit's stats: on a level-up, a new skill, an item. A demon in a save
  shows its old HP until then.

## A limit that follows the skills

Life Spring raises a demon's HP by a percentage, but at 999 HP it does nothing, because the limit is applied after
it. This script raises the limit by the same percentage:

`skill-cap/mod.json`:

```json
{ "id": "yourname.skill-cap", "name": "Skills count above the cap" }
```

`skill-cap/main.lua`:

```lua
smtvv.unit_cap.on(function(cap)
    cap.hp_percent = cap.hp_percent + cap.passive_hp_percent
    cap.mp_percent = cap.mp_percent + cap.passive_mp_percent
end)
```

`on` gives the game a function to run. It runs each time the game works out the stats of a party member, and `cap`
is about that one member:

- `cap.passive_hp_percent` is how much HP its own skills add, in percent. You can only read it.
- `cap.hp_percent` is how much the limit grows. Other mods may have added to it already, so I add to what is there
  and don't replace it.

A demon with Life Spring, which gives 15 percent, can now reach 1148.

## A limit that follows the level

The script can ask the game things. Here the limit grows by 10 HP for each level of the Nahobino above 50:

`level-cap/mod.json`:

```json
{ "id": "yourname.level-cap", "name": "HP cap grows with level" }
```

`level-cap/main.lua`:

```lua
local extra -- What was worked out in this frame, or nil.

infinifusion.tick.on(function() extra = nil end)

smtvv.unit_cap.on(function(cap)
    if not extra then
        local level = smtvv.party_data.GetPlayerLevel("E_PLAYER_NAHOBINO")
        extra = math.max(0, level - 50) * 10
    end
    cap.hp_amount = cap.hp_amount + extra
end)
```

The first two lines are there for speed. The game can ask for the limit a hundred times in one frame when you open
the Items menu, and a call to the game is not free. So the script asks once, keeps the answer, and forgets it in the
next frame. [Fast and correct](../lua/timing.md) has more on that.

## Items that raise HP

Health Balm and its friends stop at 999 whatever the limit is, because the game checks it a second time there. That
check has a name of its own:

`balm-cap/mod.json`:

```json
{ "id": "yourname.balm-cap", "name": "Health Balm above 999" }
```

`balm-cap/main.lua`:

```lua
if infinifusion.supports("smtvv.stat_item_limit") then
    smtvv.stat_item_limit.on(function(limit)
        limit.hp_limit = limit.hp_limit + 1000
    end)
end
```

`infinifusion.supports` asks if this version of the game has it. It exists on Steam only for now, and without the
question the script would stop with an error on the Switch.

## Good to know

- The highest possible value is 32767. That is what a save can hold.
- The status screen has room for four digits: 12998 shows as 2998 there. The party and item lists show all five.
- I have not fought a battle with more than 9999 HP yet, so I can't say what happens there.
- If you remove the mod, the next time the game works out a unit's stats it is back to 999.

All the fields, and in which order the game does the sums: [smtvv.unit_cap](../UNIT-CAP-SERVICES.md).
