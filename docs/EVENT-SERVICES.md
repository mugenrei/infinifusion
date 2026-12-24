# smtvv.event_script, smtvv.mission_data and smtvv.event_flag

What an NPC says, the answers it gives you, and many scenes are tables of commands
the game runs one by one ([event scripts, command by command](game/rules/event-scripts.md)).
`smtvv.event_script` puts commands of your own into such a table, with their texts.
`smtvv.mission_data` gives you a quest of your own, in the log like the game's.
`smtvv.event_flag` gives you a flag that the save keeps, so a script remembers what
happened. A whole quest that runs as the game's delivery quests do is in
[`plugins/examples/first-request`](cases/first-request.md).

## The example in each form

The Mandrake in Minato greets the player once, before its own line:

```json
{ "smtvv.event_flag": [ { "name": "my_mod_greeted" } ],
  "smtvv.event_script": [
    { "asset": "/Game/Blueprints/Event/Script/esNPC_m061/esNPC_m061_07a",
      "messages": "/Game/Blueprints/Gamedata/BinTable/Event/EventMessage/npc_m061",
      "before": "NewRow_0",
      "commands": [
        { "command": "FLAG_CHECK", "flag": "my_mod_greeted", "to": "NewRow_0" },
        { "command": "FLAG_SET", "flag": "my_mod_greeted" },
        { "command": "MESSAGE", "speaker": 45, "text": { "en": "Oh, a new face!", "ja": "見ない顔だね！" } } ] } ] }
```

```lua
smtvv.event_flag { name = "my_mod_greeted" }
smtvv.event_script {
    asset = "/Game/Blueprints/Event/Script/esNPC_m061/esNPC_m061_07a",
    messages = "/Game/Blueprints/Gamedata/BinTable/Event/EventMessage/npc_m061",
    before = "NewRow_0",
    commands = {
        { command = "FLAG_CHECK", flag = "my_mod_greeted", to = "NewRow_0" },
        { command = "FLAG_SET", flag = "my_mod_greeted" },
        { command = "MESSAGE", speaker = 45, text = { en = "Oh, a new face!", ja = "見ない顔だね！" } },
    },
}
```

```cpp
mod.define("smtvv.event_flag", sdk::object({{"name", "my_mod_greeted"}}));
mod.define("smtvv.event_script",
    sdk::object({{"asset", "/Game/Blueprints/Event/Script/esNPC_m061/esNPC_m061_07a"},
                 {"messages", "/Game/Blueprints/Gamedata/BinTable/Event/EventMessage/npc_m061"},
                 {"before", "NewRow_0"},
                 {"commands", sdk::list({
                     sdk::object({{"command", "FLAG_CHECK"}, {"flag", "my_mod_greeted"}, {"to", "NewRow_0"}}),
                     sdk::object({{"command", "FLAG_SET"}, {"flag", "my_mod_greeted"}}),
                     sdk::object({{"command", "MESSAGE"}, {"speaker", 45},
                                  {"text", sdk::object({{"en", "Oh, a new face!"}, {"ja", "見ない顔だね！"}})}})})}}));
```

## smtvv.event_script

| Field | Required | Meaning |
| --- | --- | --- |
| `asset` | yes | The script table. |
| `messages` | for `text` | The script message asset the script takes its lines from. |
| `before` or `after` | no | The row of the table your commands go beside. Without it they go to the end, where only a `GOTO_LABEL` or another mod's `to` reaches them. |
| `commands` | yes | The commands, in the order they run. |

Each command has its name in `command`, and may have a `label`, a name of its own
for a `to` to lead to. `to` takes a label of this script or the name of a row the
table has.

| Command | Fields |
| --- | --- |
| `MESSAGE` | `text`: a string, one for each language, or a list of pages. `speaker`: the character's number ([demons](ids/demons.md)), for the name over the line; without it the line is one of the system. `voice`: the path of the sound heard with it, one of the speaker's under `/Game/Sound/CueSheet/Devil/Devil_vo`. `actor`: who moves their lips, for most NPCs their script's name. In place of `text`, `message`: the number or the label of a line that is there. |
| `SEL_MESSAGE` | `text` or `message`, and `speaker`: a question that stays in the window while the answers of the `SELECT` after it are there. |
| `SELECT`, `SELECT_WAIT` | `choices`: two or three, each with `text` (or `message`, a number) and `to`. A choice without `to` goes on with the next command, or behind the script. |
| `GOTO_LABEL` | `to` |
| `FLAG_CHECK` | `flag`, `to`: goes there if the flag is set, otherwise on. |
| `FLAG_SET` | `flag`, and `value`: `false` takes it away. |
| `TMP_FLAG_CHECK`, `TMP_FLAG_SET` | The same with `mark`, a number that is remembered only during this talk. |
| `ITEM_CHECK` | `item` ([its number](ids/items.md)), `count` (1 without it), `to`: goes there if the player has that many. |
| `ITEM_ADD2`, `ITEM_ADD`, `ITEM_ERASE` | `item`, `count` |
| `LV_CHECK` | `level`, `to`: goes there if the hero is at least at this level. |
| `MISSION_ENTRY`, `MISSION_REPORT` | `mission`: takes the quest on, or completes it, with the game's window for it. The name of a quest of [your own](#smtvvmission_data), or the number of [one of the game's](ids/missions.md). |
| `PLAY_BGM` | `music`: plays it over the map's, one of the game's by its name (`BGM_E40`) or the path of a sound. `seconds`: how long it fades in. |
| `STOP_BGM` | `seconds`: how long it fades out. The map's own music goes on. |
| `MOTION`, `ONESHOT_MOTION`, `STACK_MOTION` | `motion`: the path of an animation, `actor`: who plays it, `seconds`: how long it blends in. `MOTION` repeats it; `ONESHOT_MOTION` plays it once and goes back to the pose before; `STACK_MOTION` plays it over that pose, again and again with `loop = true`. |
| every other | The row's own fields, `Value_1` to `Value_3`, `Text_1`, `Text_2`, `Motion` and `Sound`, as [the list](game/rules/event-scripts.md#the-commands) says. |

- **It goes in whole or not at all.** A script with a gap, or one that leads to a row
  that is not there, would hold the player for good. So if the table has no such row,
  or one command is refused, the whole script is, and the log says why.
- **Lines that do not show, or empty answers**, mean that the NPC uses another message asset than
  the one in `messages`: the game leaves out a line it does not find. The
  [example](cases/first-request.md#whom-you-talk-to) shows how to ask an NPC for its two assets.
- **A loop needs something that takes time**, such as `MESSAGE`, `SELECT` or `WAIT`. Commands
  that lead back to each other without one hang the game.
- **It ends as it should.** Without a place it gets an `END` if it does not end
  itself; before or after a row it runs on into the table's own commands.
- **Two mods at one place** run one after the other, in the order of their ids. A
  script that runs on when it has nothing to say leaves the next one its turn; one that
  jumps past the place does not.
- **An NPC can have several tables**, one for each route or stage of the story. Its
  Blueprint picks one; a mod gives its commands to each it wants.
- The rows and lines are ordinary ones of [`unreal.data_table`](DATATABLE-SERVICES.md)
  and [`smtvv.script_message`](TEXT-SERVICES.md), and go in when the game loads the two
  assets. An NPC's table loads with its map, so a script changed while the game runs shows
  the next time the map loads.
- To see what is there, read a table in
  [FModel](https://fmodel.app/) or a similar program: its rows are the commands, and
  `EventScriptStruct` is their struct.

## smtvv.mission_data

A quest of your own. The log has it with everything the game shows of its own quests, the save keeps it, and
the game itself counts the items, takes them and gives the reward. Your script says when, with `MISSION_ENTRY` and
`MISSION_REPORT`.

```json
{ "smtvv.mission_data": [
    { "name": "my_mod_flowers", "title": "Flowers for Pixie", "client": 59,
      "description": "Bring <c look_begin>2<c look_end> <c item_begin>Beads<c item_end> to <enemy 059>.\nHave: <mission_cond_now {mission} 0>/2",
      "help": "Quest accepted in Minato.", "level": 5, "map": 61,
      "items": [ { "item": 4, "count": 2 } ],
      "rewards": [ { "item": 1, "count": 3 } ], "macca": 300, "exp": 80 } ] }
```

```lua
smtvv.mission_data {
    name = "my_mod_flowers", title = "Flowers for Pixie", client = 59,
    description = "Bring <c look_begin>2<c look_end> <c item_begin>Beads<c item_end> to <enemy 059>.\n"
        .. "Have: <mission_cond_now {mission} 0>/2",
    help = "Quest accepted in Minato.", level = 5, map = 61,
    items = { { item = 4, count = 2 } },
    rewards = { { item = 1, count = 3 } }, macca = 300, exp = 80,
}
```

```cpp
mod.define("smtvv.mission_data",
    sdk::object({{"name", "my_mod_flowers"}, {"title", "Flowers for Pixie"}, {"client", 59},
                 {"description", "Bring <c look_begin>2<c look_end> <c item_begin>Beads<c item_end> to <enemy 059>.\n"
                                 "Have: <mission_cond_now {mission} 0>/2"},
                 {"help", "Quest accepted in Minato."}, {"level", 5}, {"map", 61},
                 {"items", sdk::list({sdk::object({{"item", 4}, {"count", 2}})})},
                 {"rewards", sdk::list({sdk::object({{"item", 1}, {"count", 3}})})},
                 {"macca", 300}, {"exp", 80}}));
```

| Field | Required | Meaning |
| --- | --- | --- |
| `name` | yes | Your name for it. Scripts use it, and its flags begin with it. Begin it with a short name of your mod. |
| `title` | yes | The name in the log and in the game's windows. |
| `client` | no | Who asks: the number of a [demon](ids/demons.md), whose name then is in the player's language, or a text. |
| `description` | no | What the log says about it. |
| `help` | no | The line at the bottom of the log; the game says there where the quest was taken on. |
| `items` | no | What it asks for: one to four, each an `item` ([its number](ids/items.md)) and a `count`, 1 without it. |
| `rewards`, `macca`, `exp` | no | What it pays: one to four items, Macca, experience for the party. |
| `level` | no | The level the game recommends for it. |
| `map` | no | The [map](ids/maps.md) where it is reported. |

Each text is a string, or one for each language.

- **It sets three flags for you**: `<name>_accepted` when it is taken on, `<name>_ready` while the player has all
  the items it asks for, `<name>_completed` when it is done. Check them in your script; do not define them.
  `<name>_ready` exists only for a quest with `items`.
- **Signs in a text**: `{mission}` stands for the quest's number, `<mission_cond_now {mission} 0>` for how many of the
  first item the player has. `<c item_begin>`, `<c look_begin>` and `<c item_end>`, `<c look_end>` colour what is between
  them. `<flag_begin_true my_mod_flowers_ready>` ... `<flag_end>` shows a part only with that flag, `flag_begin_false` only
  without it. `<enemy 059>` and `<item 004>` are names in the player's language.
- **The reward line of the log** is written for you, in all 13 languages. As in the game's own quests, it leaves experience out.
- **A game has room for 14 quests of mods**: that many places the game's list has and never uses. Which one a quest gets
  comes from the mod's id and its name, as with [a flag](#smtvvevent_flag). When all are taken, the next mod's quest is refused and the log says so.
- **A new game clears them**, as it does the flags.
- **Without the mod** a quest it left in the save shows nowhere: Infinifusion hides its place, by the numbers it keeps in
  `infinifusion-ids.json`. The save still has it, so with the mod back it goes on where it was. Without Infinifusion the log
  shows the bare place, `NOT USED:mis_info_0213_name`, and the game announces it as ready to be completed; nothing else happens.
- Where a quest stands: `smtvv.mission_data.GetMissionState(number)`, with [the other functions](game/mission_data.md). A script
  needs only the flags.
- To change a quest of the game, use its record in [`smtvv.tbcr`](assets/quests/MissionTable.md) and its texts in
  [`smtvv.script_message`](TEXT-SERVICES.md).
- Marks on the map, a sign over the giver's head, quests to beat demons and timed ones: not in this service yet.

## smtvv.event_flag

| Field | Required | Meaning |
| --- | --- | --- |
| `name` | yes | The flag's name: up to 31 plain characters, new to the game and to every other mod. Begin it with a short name of your mod. |

- The game then knows the name: scripts use it, and so do its functions,
  `smtvv.event_flag.CheckEventFlag("my_mod_greeted")` and
  `SetEventFlag("my_mod_greeted", true)`.
- **To act when a flag is set**, watch the function that does it. This runs whoever sets it:

```lua
smtvv.event_flag.SetEventFlag.on("post", function(call)
    if call.Name == "my_mod_greeted" and call.sw then
        smtvv.party_data.AddPartyMakka(100)
    end
end)
```

- The save keeps it by its number, one of 2,394 the game leaves free. It is chosen from
  the mod's id and the name, so another installation has the same
  ([`$id`](REFERENCE.md#new-entries-id)). A renamed flag is a new one.
- **Every new game clears all flags**, also Newborn, Reborn and Godborn ones.
- Without the mod the flag stays in the save and does nothing.
- The game reads the names once, when it starts. A flag added while the game runs is known after a restart.
- A name the game does not know is never set, and nothing says so. If a check never
  holds, look at the spelling: `smtvv.event_flag.NameToValue(name)` answers -1 for such a name.
