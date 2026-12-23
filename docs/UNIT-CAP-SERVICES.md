# smtvv.unit_cap

The game finalizes a party member's stats in one native function: it adds the
unit's passive skills (Life Bonus, Life Spring, ...) and then caps HP and MP at
999 (the five stats at 999). Enemy setup calls the same function with a 9999
cap. Infinifusion hooks that function on both platforms and makes it a **rule
point**, `smtvv.unit_cap`:

- **Definitions**: a fixed amount or percent added to the party cap, in JSON,
  Lua or native code. Their fields are listed in the
  [reference](REFERENCE.md#smtvvunit_cap).
- **Callbacks** (Lua and native): run each time the game finalizes a party unit,
  see the summed inputs and the unit's own passive skill %, and change the
  inputs. Conditions (a Miracle learned, a Godborn run, a skill) are written
  here: they are logic, and JSON holds none.

## Definitions

```json
{ "smtvv.unit_cap": [
    { "stat": "hp", "name": "limit-break", "amount": 9000 },
    { "stat": "mp", "name": "mana-boost", "percent": 20 } ] }
```

```lua
smtvv.unit_cap { stat = "hp", name = "limit-break", amount = 9000 }
```

```cpp
mod.define("smtvv.unit_cap",
    sdk::object({{"stat", "hp"}, {"name", "limit-break"}, {"amount", 9000}}));
```

A contribution is one rule, admitted or refused whole. The same `stat` and
`name` from two mods is one contribution, decided by priority; different names
add up. Amounts are added first, then percents ([What the game gets](#what-the-game-gets)).

## Callbacks

Register at the point `smtvv.unit_cap` (no target). The frame holds:

| Name | Access | Meaning |
| --- | --- | --- |
| `hp_amount`, `mp_amount` | read, write | What the formula adds to 999: the sum of the static amounts, then what earlier callbacks set. |
| `hp_percent`, `mp_percent` | read, write | The percent the cap grows by, the same way. |
| `passive_hp_percent`, `passive_mp_percent` | read | The HP (MP) % the unit's own passive skills give, from the game's skill records (SkillData: HP % at +0x10, MP % at +0x11), the records the game's function reads. Asked only when read. |

Values are whole numbers (int64). Callbacks of all mods run in
ascending priority, each seeing what the previous ones set. A failing callback's
writes are discarded, as at every callback point.

```lua
-- The cap grows by the unit's passive HP %.
smtvv.unit_cap.on(function(cap)
    cap.hp_percent = cap.hp_percent + cap.passive_hp_percent
end)
```

Game state a condition needs is asked inside the callback, by calling the game's own
functions at that moment:

| Question | Call |
| --- | --- |
| Is Miracle `id` learned? | `smtvv.god_parameter.IsLearningGodParameterSkill(id)` |
| Is event flag `id` set? A Godborn run sets 801 (`pflag0033_CreationMode`). | `smtvv.event_flag.CheckEventFlagValue(id)` |

Both return `true` or `false`.

The game can run these callbacks many times a frame: opening the Items menu asked for
the stat item limit 105 times in one. A call costs 0.01 to 0.02 ms on a PC and
0.2 to 0.5 ms on the Switch. Ask the game once and keep the answer for the
rest of the frame:

```lua
local amount -- What the game answered this frame, or nil.
infinifusion.tick.on(function() amount = nil end)

local function miracle_amount()
    amount = amount or (smtvv.god_parameter.IsLearningGodParameterSkill(146) and 301 or 0)
    return amount
end

smtvv.unit_cap.on(function(cap) cap.hp_amount = cap.hp_amount + miracle_amount() end)
smtvv.god_parameter.GodParameterSkillLearning.on("post", function()
    amount = nil -- After the call, or the old answer could be kept again.
    -- Recalculate here the units that must take the new cap at once.
end)
```

Clear it **after** what changes the answer (`"post"`), before you recalculate
anything. A whole mod that does this is in the guide
[A new Miracle](http://mugenrei.com/infinifusion/#/cases/new-miracle).

Callbacks run only when the game finalizes a unit on the game thread, outside
Infinifusion's own request executor; a call on another thread, or one reached
inside the executor (a one-shot `invoke` that recalculates a unit), gets the
static contributions alone and the executor case is logged.

## What the game gets

For a party unit the cap is `(999 + amount) * (100 + percent) / 100` from the
final inputs, rounded down, with the bracket and the result each kept within
`[1, 32767]`, in the game's own clamp, multiply, clamp order and rounding (a
percent above 100 that changes nothing adds 1); HP and MP are each capped after
the game has added passive skills (with its larger cap). With Life Spring (+15 %)
and `percent` set to the passive %, the cap is 999 * 115 / 100 = 1148.

Enemy calls (the game's own 9999 cap) are never changed, and when the final
inputs are all zero the game's call runs untouched.

The game's function knows one larger cap, 9999, for enemies. The first time a party
unit needs more, Infinifusion raises that constant and logs `Unit stat larger cap
9999 -> 32767`; enemy calls are then held at 9999 by the hook. If the constant does not
match the build, party caps stop at 9999 and the log says so once. 32767 is what a save
holds: it stores HP and MP as signed 16-bit numbers. When owned static contributions
could add up beyond it, the log line `Unit cap rules: ...` says so; it is written each
time the rules change.

The status screen has room for four digits: 12998 HP shows there as 2998. The party
and item lists show all five.

The cap is applied when the game recalculates a unit (level up, equipment,
skills, item use). Units the game does not recalculate keep their values; after a
save loads they show the max HP the save holds until their next recalculation.
A mod that changes what a callback returns (a Miracle was learned) recalculates
the units itself with the game's own functions. For a cap that depends on the save, do
it once a save has loaded, after `smtvv.game_data.RestoreActivityIDfromGameData`, which
every Blueprint of the game that loads a save calls at the end:

| Call | Recalculates |
| --- | --- |
| `smtvv.party_data.UpdatePlayerParam("E_PLAYER_NAHOBINO")` | the Nahobino |
| `smtvv.party_data.UpdateNkmParam(i)` | the demon at stock index `i` |
| `smtvv.party_data.GetNkmEntryListArray()` | (no change) returns all 30 stock slots, `{ 17, 9, ..., 255 }`; 255 is an empty slot, which `UpdateNkmParam` must not be given (the game faults on it) |

Learning a Miracle recalculates only the Nahobino in the game. A mod whose cap depends
on one watches `smtvv.god_parameter.GodParameterSkillLearning` (`"post"`) and
recalculates every demon in the stock.

## Stat item limits

The HP and MP stat items (Health Balm, Stamina Balm) add to a unit's bonus only
while base + bonus is below 999, and never past it, so they stop at 999 whatever
the cap is. The callback point `smtvv.stat_item_limit` (no target) decides that
limit per unit, each time the game adds an item, previews how many fit, or uses
one. The frame holds:

| Name | Access | Meaning |
| --- | --- | --- |
| `unit` | read | `"nahobino"` or `"demon"` |
| `demon` | read | The demon's stock index (`NkmIndex`); null for the Nahobino |
| `hp_limit`, `mp_limit` | read, write | The limit on base + bonus; 999 to start. 0 to 2147483647: the game's compare is signed 32-bit. |

Passive skills and the cap come after this: the finalization multiplies base +
bonus by the passive % and then caps it. So a limit equal to the cap before the
passive % (`999 + hp_amount`) lets Health Balm fill a unit exactly to its cap:

```lua
smtvv.stat_item_limit.on(function(limit) limit.hp_limit = limit.hp_limit + 3001 end)
```

The game writes the limit into six of its functions; before each call
Infinifusion moves that function's instructions to the limits the callbacks
returned, only when they differ, and then runs the game's function once. A
change that fails is logged once, and that function keeps the limit it holds.

## Availability

`smtvv.unit_cap` (definitions and callback point) is offered only when the
backend installed its certified hook and the passive skill record function
matches the game build (Windows Steam build 17140961, Switch 1.0.3). The
`smtvv.unit_cap` capability reports it. Without it a definition is refused, so a
JSON mod with one is left out, and a registration names an unknown point;
nothing is silently ignored. `smtvv.stat_item_limit` is offered when all six item
functions and their 26 limit instructions match the build (Windows Steam build
17140961); its capability reports it. On Switch the item functions are not
mapped yet, so it is not offered there, and watching it is an error that would stop the whole
script. A mod that can do without it asks first:

```lua
if infinifusion.supports("smtvv.stat_item_limit") then
    smtvv.stat_item_limit.on(function(limit) limit.hp_limit = 9999 end)
end
```
