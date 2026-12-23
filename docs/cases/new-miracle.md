# A new Miracle

A Miracle has two parts: what the menu shows, which is data, and what it does, which is a rule. So this mod is JSON
and Lua together. It adds **Deep Well**, a Miracle that lets the Nahobino and his demons have 300 MP more than the
usual 999.

`deep-well/mod.json`:

```json
{ "id": "yourname.deep-well", "name": "Deep Well" }
```

## The Miracle

The game keeps its Miracles in a binary table, 146 of them with the IDs 0 to 145. A new one goes at the end, and its
ID is its place there: 146.

`deep-well/miracle.json`:

```json
{ "smtvv.tbcr": [
    { "asset": "god_parameter_data", "table": "god_parameters", "id": "deep-well",
      "set": { "id": 146,
               "sort_id": 137,
               "premise_god_skill": 0,
               "type": "E_GODPARAMETER_TYPE_KAKUSEI",
               "required_level": 1,
               "premise_event_flag": 0,
               "required_point": 100,
               "enable_skill_off": false,
               "skill_id": 0,
               "user_data": 0 } } ] }
```

- `id` at the top is a name for the new record. The `id` inside `set` is the Miracle's number. A new record must
  write every field, so they are all there.
- `type` is the page in the menu. This one is Awakening. `sort_id` is the place on that page.
- `required_point` is the price in Glory.
- `premise_god_skill` could be another Miracle that must be learned first, and `premise_event_flag` a flag that must
  be set. 0 means none.

[Miracle IDs](../ids/miracles.md) shows all of these for the game's own Miracles.

## Name and description

The game finds them by their place in the list too, so they need one entry each, at the end.

`deep-well/text.json`:

```json
{ "smtvv.script_message": [
    { "asset": "/Game/Blueprints/Gamedata/BinTable/GodParameter/Message/GodParameterName",
      "label": "GP_NAME_146",
      "from": "GP_NAME_145",
      "set": { "MessageID": 146, "MessageTextPages": [ "Deep Well" ] } },
    { "asset": "/Game/Blueprints/Gamedata/BinTable/GodParameter/Message/GodParameterHelpMessage",
      "label": "GP_HM_146",
      "from": "GP_HM_145",
      "set": { "MessageID": 146,
               "MessageTextPages": [ "Raises the MP cap for the Nahobino and his allies by 300." ] } } ] }
```

`from` copies the last entry of the game, so everything I don't set is like the game's own.

With these files you can already learn the Miracle. It does nothing yet.

## What it does

`deep-well/main.lua`:

```lua
local deep_well = 146
local empty_slot = 255
local extra -- What was worked out in this frame, or nil.

infinifusion.tick.on(function() extra = nil end)

local function extra_mp()
    if not extra then
        extra = smtvv.god_parameter.IsLearningGodParameterSkill(deep_well) and 300 or 0
    end
    return extra
end

smtvv.unit_cap.on(function(cap)
    cap.mp_amount = cap.mp_amount + extra_mp()
end)

-- The game works out a unit's stats only when something changes them.
local function recalculate_party()
    extra = nil
    smtvv.party_data.UpdatePlayerParam("E_PLAYER_NAHOBINO")
    for _, demon in ipairs(smtvv.party_data.GetNkmEntryListArray()) do
        if demon ~= empty_slot then
            smtvv.party_data.UpdateNkmParam(demon)
        end
    end
end

smtvv.god_parameter.GodParameterSkillLearning.on("post", function(call)
    if call.argSkillID == deep_well then recalculate_party() end
end)

smtvv.game_data.RestoreActivityIDfromGameData.on("post", recalculate_party)
```

From top to bottom:

1. `extra_mp` asks the game if the Miracle is learned, once per frame.
2. The `unit_cap` function adds that to the limit of whoever is being worked out. [HP above 999](hp-cap.md) explains
   this one.
3. `recalculate_party` makes the game work everybody out again. Without it, your demons would keep the old limit until
   their next level-up.
4. That is needed twice: right after the Miracle is learned, and when a save is loaded.

`GetNkmEntryListArray` gives all 30 places of your stock, and an empty place is 255. Never give 255 to
`UpdateNkmParam`: the game crashes on it.

## Good to know

- Two mods that both add a Miracle: the second one's gets number 147, and its script still asks for 146. There is no way
  yet to let Infinifusion pick this number. Say in your mod's description which numbers it uses.
- The highest number the game can hold is 254.
- A Miracle you learned is in your save. I haven't tested what the game does with one that is gone, so keep a save
  from before.
- New Miracles, their text and a script like this one have run in my game on Steam. Deep Well itself was written for
  this page: its files and its script are checked, but I haven't played it.
