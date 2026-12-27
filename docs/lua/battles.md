# Battles

A script is told every moment of a battle, can change what is about to happen, and can give orders of its own. This page starts small and
has one example for each kind of thing. Each is a whole `main.lua`.

## Know what happens

This writes everything that is done in a battle to the log:

```lua
smtvv.battle.action.on("post", function(action)
    for _, hit in ipairs(action.results) do
        infinifusion.log(action.unit.name, "skill", action.skill,
                         "at place", hit.place, "damage", hit.damage)
    end
end)
```

Play one battle with it and read the log. It is the fastest way to see what a moment has for you.

| Moment | When |
| --- | --- |
| `start`, `finish` | The battle begins, or is over: `finish` has the `result` |
| `turn` | A side's turn. `"pre"` is its beginning, `"post"` its end |
| `unit_turn` | Somebody's turn to act |
| `enemy_ai` | The game has decided what an enemy does |
| `action` | `"pre"`: chosen, nothing done yet. `"post"`: worked out |
| `hit` | One hit at one target. `"pre"`: before the game draws. `"post"`: the numbers are there |
| `fall`, `place` | Somebody fell, came or left |

They are all under `smtvv.battle`. Places say who is who: 0 is the Nahobino, 1 to 3 are his demons, enemies count from 5.

## Change a number

`hit` is where damage and healing can be changed. The Nahobino takes half:

```lua
smtvv.battle.hit.on("post", function(hit)
    if hit.target.place == 0 then hit.damage = hit.damage / 2 end
end)
```

The number you set is the one the game shows, and whoever has no HP left falls. In `"pre"` you can change how likely a hit, a
critical or an ailment is:

```lua
smtvv.battle.hit.on("pre", function(hit)
    if hit.unit.place ~= 0 or hit.element ~= "physical" then return end
    hit.accuracy = 255                          -- Always hits.
    hit.critical_rate = hit.critical_rate + 30
end)
```

## Do something extra

`smtvv.battle.act` is a whole action beside the turns: no turn, no Press Turn icon. When the Nahobino hits a weakness, the first demon
follows with Zio (31):

```lua
smtvv.battle.action.on("post", function(action)
    if action.unit.place ~= 0 or action.ordered_by then return end
    local demon = smtvv.unit.get { place = 1 }
    for _, hit in ipairs(action.results) do
        if demon and hit.weak and not hit.fell then
            smtvv.battle.act { unit = demon, skill = 31, targets = hit }
        end
    end
end)
```

`ordered_by` is there when a mod ordered the action. Ask for it, as here, or one extra action brings the next, without end.

## Change a fighter for a while

`smtvv.unit` changes affinities, and values such as a raised attack, and gives everything back when its time is over. Whoever the Nahobino
hits at a weakness is weak to fire for the rest of the turn:

```lua
smtvv.battle.action.on("post", function(action)
    if action.unit.place ~= 0 then return end
    for _, hit in ipairs(action.results) do
        if hit.weak and not hit.fell then
            smtvv.unit { unit = hit, lasts = "turn", set = { affinities = { fire = 125 } } }
        end
    end
end)
```

If it should be so in every battle, you don't need a script. This is JSON, and the Nahobino drains fire:

```json
{ "smtvv.unit": [ { "unit": "E_PLAYER_NAHOBINO", "set": { "affinities": { "fire": 1000 } } } ] }
```

## Decide what an enemy does

The game decides first, then your function runs, and what you don't touch stays. Every Pixie (59) uses skill 41, at whoever it hurts
most:

```lua
smtvv.battle.enemy_ai.on(function(ai)
    if ai.unit.demon == 59 then
        ai.skill = 41
        ai.targets = "E_BTL_AI_TAR_WEAK"
    end
end)
```

An enemy can also guard, wait or call others. A boss with three phases is on
[the rules of battle](../game/rules/battle.md#an-ai-of-your-own).

## Things to know

- **An error costs only that run.** If your function fails, the action goes on as the game decided.
- **Don't keep `action` or `hit`.** They are good while your function runs. Copy the numbers you need.
- **Empty your tables at `smtvv.battle.start`**, or the next battle begins with what you remembered from this one.
- **A boss's skill can look odd on others.** Its scene waits for a sign in the boss's own animation. It works, but the figure may just
  stand there until the hit.
- Most of this I have tried on the console as well, in battles that a script started.

Every value of every moment: [the reference](../REFERENCE.md#battles). How the game works out damage, turns and the rest:
[the rules of battle](../game/rules/battle.md). A passive skill with a rule of its own is JSON and a script together:
[A passive skill of your own](../assets/skills/SkillData.md#a-passive-skill-of-your-own).
