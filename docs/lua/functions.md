# Game functions

The game has 118 libraries of functions that its own Blueprints use. All of them can be [called and watched](game.md) from Lua.
Nobody has written down what they all do, me neither. These are the ones I have seen working, with what I know about them.

> [!NOTE]
> Every one of these is called inside an `on` function, never at the top of `main.lua`. `Function.on(...)` means that I use it to
> wait for something.

## The party

`smtvv.party_data`

| Function | What it does |
| --- | --- |
| `GetPlayerLevel("E_PLAYER_NAHOBINO")` | The Nahobino's level |
| `GetPlayerAbilityDataByAbilityName("E_ABILITYNAME_MAXHP")` | One of the Nahobino's stats |
| `GetNkmAbilityDataByAbilityName(i, "E_ABILITYNAME_MAXHP")` | The same for the demon at place `i` of the stock |
| `GetNkmEntryListArray()` | The 30 places of your stock, each with the number of the demon there. 255 is empty |
| `UpdatePlayerParam("E_PLAYER_NAHOBINO")` | Works out the Nahobino's stats again |
| `UpdateNkmParam(i)` | Works out a demon's stats again. Never call it with 255: the game crashes |

The stats are `E_ABILITYNAME_MAXHP`, `_MAXMP`, `_STR`, `_VIT`, `_MGI`, `_AGI` and `_LUC`.

```lua
local empty = 255

local function log_party()
    for _, demon in ipairs(smtvv.party_data.GetNkmEntryListArray()) do
        if demon ~= empty then
            infinifusion.log("demon", demon, "max HP",
                smtvv.party_data.GetNkmAbilityDataByAbilityName(demon, "E_ABILITYNAME_MAXHP"))
        end
    end
end

smtvv.game_data.RestoreActivityIDfromGameData.on("post", log_party)
```

## Items

`smtvv.item_data`. The numbers are on [Item IDs](../ids/items.md).

| Function | What it does |
| --- | --- |
| `ItemGetNum(id)` | How many you have |
| `ItemGet(id, count)` | Gives you `count` of them, up to the most you can carry |
| `ItemGetMaxNum(id)` | The most you can carry: 50 for Life Stones |
| `ItemErase(id, count)` | Takes `count` of them away |
| `GetUseItemData(id)` | The item's data as a table: `m_HPRecovery`, `m_MPRecovery`, `m_HPUp` and more |
| `ItemIsUseTargetPlayer(id)` | Whether the item can be used on the Nahobino |
| `ItemIsUseTargetNkm(id)` | Whether it can be used on a demon |

## Miracles

`smtvv.god_parameter`. The numbers are on [Miracle IDs](../ids/miracles.md).

| Function | What it does |
| --- | --- |
| `IsLearningGodParameterSkill(id)` | Whether a Miracle is learned |
| `GodParameterSkillLearning.on("post", fn)` | Runs when the player learns one. `call.argSkillID` is which, `call.ReturnValue` whether it worked |

## Flags and routes

| Function | What it does |
| --- | --- |
| `smtvv.event_flag.CheckEventFlagValue(flag)` | Whether a story flag is set. 801 is a Godborn run |
| `smtvv.game_data.GetOldNewRoute()` | Which story is played: `"E_OldRoute"`, `"E_NewRoute"` or `"E_CommonRoute"` |

The game has thousands of flags. 801 is the only one I have used.

## Saves and new games

`smtvv.game_data`

| Function | When the game calls it |
| --- | --- |
| `RestoreActivityIDfromGameData.on("post", fn)` | At the end of loading a save |
| `InitNewGame.on("post", fn)` | A new game. Learned Miracles are gone |
| `InitCreationNewGame.on("post", fn)` | A new game as Godborn. It keeps the Miracles and sets flag 801 |
| `InitReincarnationNewGame.on("post", fn)` | A new game that keeps the Miracles and clears flag 801, so I take it for Reborn |
| `InitRenewalNewGame.on("post", fn)` | A new game that keeps neither, so I take it for Newborn |

Only wait for these. Calling them starts a new game over the one you play.

```lua
local starts = { "InitNewGame", "InitCreationNewGame", "InitReincarnationNewGame", "InitRenewalNewGame" }
for _, name in ipairs(starts) do
    smtvv.game_data[name].on("post", function() infinifusion.log("A new game:", name) end)
end
```

## The world

| Function | What it does |
| --- | --- |
| `smtvv.map_data.GetMapID()` | The number of the map. 903 at the title screen, 0 before it |

## Finding more

1. Open the paks in [FModel](https://fmodel.app) and find the Blueprint that does what you want, for example the window of a menu.
2. Look at the functions it calls. A `BPL_` name is one of the libraries: `BPL_ItemData` is `smtvv.item_data`.
3. Wait for the function with `on`, log its inputs, and do the thing in the game. That shows you when it runs and with what:

```lua
smtvv.item_data.ItemGet.on("pre", function(call)
    infinifusion.log("ItemGet", call.ID, call.Num)
end)
```

If the name is wrong, the log says `cannot watch ...: smtvv.item_data has no function ...`. If it takes something else than you gave it,
the error lists its inputs.

Test on a save you don't need. A function that nobody has called from outside before can do anything.
