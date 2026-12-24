# A First Request

A small quest for SMT V: Vengeance, made with Infinifusion alone: no pak, no Unreal
Editor. The Mandrake in Minato, the game's first region, asks for three Life Stones.
It runs as the game's own delivery quests do: with their music, "Accept the quest?", a place in the quest log,
"Hand over Life Stone x3?", and the window that gives the reward. All of it is one file, [`main.lua`](https://github.com/mugenrei/infinifusion/blob/master/plugins/examples/first-request/main.lua).

**To play it**, copy [this folder](https://github.com/mugenrei/infinifusion/tree/master/plugins/examples/first-request) into your mods folder and start the game. The Mandrake
stands on a rock near the first leyline fount. Remove the folder and it has its own line back.

This page goes through the file, so you can make your own.

## The quest

```lua
smtvv.mission_data {
    name = "mandrake_request",
    title = TITLE,
    client = MANDRAKE,
    description = { en = "Find ...", ja = "..." },
    help = { en = "Quest accepted in Minato.", ja = "港区で受注したクエストです。" },
    level = 5,
    map = 61,
    items = { { item = LIFE_STONE, count = 3 } },
    rewards = { { item = GLORY_CRYSTAL } },
    macca = 500,
    exp = 100,
}
```

This is all the game needs to treat it as one of its own: the log shows it, counts the stones, and at the end takes
them and pays. The numbers are in the lists of [demons](../ids/demons.md), [items](../ids/items.md)
and [maps](../ids/maps.md). A text is one string, or one for each language.

`name` is yours alone, so begin it with something of your mod. The save keeps the quest by it, and the game sets three
flags that begin with it:

| Flag | On |
| --- | --- |
| `mandrake_request_accepted` | from the moment you accept |
| `mandrake_request_ready` | while you have all three stones |
| `mandrake_request_completed` | when it is done |

The description uses them, as the game's own do: a part between `<flag_begin_true mandrake_request_ready>` and
`<flag_end>` shows only while you have the stones. `<mission_cond_now {mission} 0>` is how many you have.
[All the signs](../EVENT-SERVICES.md#smtvvmission_data).

## Whom you talk to

The game keeps what an NPC says in two assets: a **script**, a table with one command in each
row, and the **messages**, its lines. The Mandrake has a pair for each route of the story,
because the story can go two ways. The mod gives both the same talk:

```lua
for script, messages in pairs { ... } do
    smtvv.event_script { asset = script, messages = messages, before = "NewRow_0", commands = talk }
end
```

`before = "NewRow_0"` says where: the Mandrake's own script turns to you, says its line
(`NewRow_0`), lets the camera go (`NewRow_4`) and ends. The quest comes before the line.

**To find the two assets of another NPC**, put this into a mod, talk to them, and look into `infinifusion.log`:

```lua
local NPC = unreal.class("/Game/Blueprints/Event/Script/BP_EventScriptBase.BP_EventScriptBase_C")
NPC.StartScript.on("pre", function(call)
    infinifusion.log(call.self)
    infinifusion.log(unreal.object.get(call.self, "DataTable"), unreal.object.get(call.self, "MessageAsset"))
end)
```

The rows of a script you can read in FModel or a similar program.

## The talk

`talk` is a list of commands. The game runs them from the top.

**A check** leads somewhere when it is true; otherwise the next command runs. So the talk
begins with the latest state and falls through to the first meeting:

```lua
{ command = "FLAG_CHECK", flag = "mandrake_request_completed", to = "after" },
{ command = "FLAG_CHECK", flag = "mandrake_request_accepted", to = "accepted" },
```

`to` is a `label` further down, or a row of the game's own table, such as `NewRow_4`.

**Music.** Each of the game's delivery quests has one tune of its own, among `BGM_E30` to `BGM_E49`. It plays while you hear the request,
and again when you come back with everything; not for a reminder or the thanks afterwards. `STOP_BGM` at the end lets the map's music go on.

**A line** has its text, who says it and, on the lines that matter, their voice. `says` is a small helper of the file, so that the
rest is written once. In the game's quests the first line often comes from somebody you do not know yet: speaker 617, "Demon".

**A question** stays in the window while its answers are there:

```lua
{ command = "SEL_MESSAGE", text = "Accept the quest\n\"<c look_begin>Rooting for You<c look_end>\"?" },
{ command = "SELECT", choices = {
    { text = "Yes", to = "accept" },
    { text = "No", to = "decline" },
} },
```

**Accepting** is a gesture, a line and `MISSION_ENTRY`, which opens "Accepted quest" and puts the quest into the log.
**No** has a line of its own, and nothing else happens.

**Handing over** starts with a check of the stones, asks once more, and ends with `MISSION_REPORT`:

```lua
{ label = "accepted", command = "ITEM_CHECK", item = LIFE_STONE, count = 3, to = "ready" },
...
{ command = "MISSION_REPORT", mission = "mandrake_request" },
```

That one command opens "Completed quest", takes the stones, gives the Macca, the crystal and the experience, and sets the last flag.

Each branch ends at `end`, which stops the music and goes to `NewRow_4`, where the Mandrake's own script ends the talk.

You need not fear a typo: if a `to` leads nowhere, Infinifusion leaves the whole talk
out and says why in the log, and the NPC keeps its own.

## When something else should happen

The flags are how the parts of a mod talk to each other: whatever cares about the quest listens. This runs right after the quest is done:

```lua
smtvv.event_flag.SetEventFlag.on("post", function(call)
    if call.Name == "mandrake_request_completed" and call.sw then
        infinifusion.log("The Mandrake is happy")
    end
end)
```

## What to know

- Change `main.lua` while the game runs and it starts again, but the talk of an NPC goes in when
  its map loads, and a new quest or flag is known after a restart of the game.
- A new game clears the quest and its flags, also Newborn, Reborn and Godborn ones, so the quest is there again.
- The game has room for [14 quests of mods](../EVENT-SERVICES.md#smtvvmission_data).

More: [all commands](../game/rules/event-scripts.md), [event scripts, quests and flags](../EVENT-SERVICES.md),
[the game's functions](../game/README.md).

## The whole mod

`first-request/mod.json`:

```json
{
  "id": "mugenrei.first-request",
  "name": "A First Request",
  "version": "2.0"
}
```

`first-request/main.lua`:

```lua
-- A small quest: the Mandrake in Minato asks for three Life Stones. It runs as the game's own delivery quests do.
-- README.md goes through it step by step.

local MANDRAKE, SOMEONE = 45, 617         -- https://mugenrei.com/infinifusion/#/ids/demons; 617 is "Demon", for one not known yet
local LIFE_STONE, GLORY_CRYSTAL = 1, 109  -- https://mugenrei.com/infinifusion/#/ids/items
local NPC = "esNPC_m061_07"               -- The Mandrake that stands there.

local TITLE = { en = "Rooting for You", ja = "根っこの悩み" }

-- The quest: what the log shows, what it asks for and what it pays. The game takes and gives it all by itself.
smtvv.mission_data {
    name = "mandrake_request",
    title = TITLE,
    client = MANDRAKE,
    description = {
        en = "Find <c look_begin>3<c look_end> <c item_begin>Life Stones<c item_end> for <enemy 045>.\n"
          .. "<flag_begin_false mandrake_request_completed>Have: <mission_cond_now {mission} 0>/3\n"
          .. "(Recommended level: 5)<flag_end>\n\n"
          .. "<flag_begin_true mandrake_request_ready>Deliver the 3 <c item_begin>Life Stones<c item_end> to "
          .. "<enemy 045>.<flag_end>\n\n"
          .. "<flag_begin_true mandrake_request_completed>The requested items were delivered to\n<enemy 045>.<flag_end>",
        ja = "<enemy 045>に<c item_begin>魔石<c item_end>を<c look_begin>３個<c look_end>届ける\n"
          .. "<flag_begin_false mandrake_request_completed>現在：<mission_cond_now {mission} 0>／３個\n"
          .. "　　　　　　　　　　　【適正レベル　５】<flag_end>\n\n"
          .. "<flag_begin_true mandrake_request_ready><c item_begin>魔石<c item_end>を３個集めた\n"
          .. "<enemy 045>に届けに行こう<flag_end>\n\n"
          .. "<flag_begin_true mandrake_request_completed>要望の品を<enemy 045>に届け\n依頼は完了した<flag_end>",
    },
    help = { en = "Quest accepted in Minato.", ja = "港区で受注したクエストです。" },
    level = 5,
    map = 61,
    items = { { item = LIFE_STONE, count = 3 } },
    rewards = { { item = GLORY_CRYSTAL } },
    macca = 500,
    exp = 100,
}

-- A line of the Mandrake. The number of the voice is the mood: 71 glad, 72 delighted, 73 sighing, 76 greeting,
-- 78 asking, 79 pleading, 80 let down.
local function says(voice, text, more)
    local line = more or {}
    line.command, line.text, line.actor = "MESSAGE", text, NPC
    line.speaker = line.speaker or MANDRAKE
    line.voice = voice and "/Game/Sound/CueSheet/Devil/Devil_vo/dev045_vo_mandrake/dev045_vo_" .. voice
    return line
end
local function yes_or_no(yes, no)
    return { command = "SELECT", choices = {
        { text = { en = "Yes", ja = "はい" }, to = yes },
        { text = { en = "No", ja = "いいえ" }, to = no },
    } }
end
local function music(label)
    return { label = label, command = "PLAY_BGM", music = "BGM_E40" }
end
local function nods(label)
    return { label = label, command = "ONESHOT_MOTION", actor = NPC, seconds = 0.25,
             motion = "/Game/Design/Character/Devil/dev045_mandrake/Anim/AN_dev045_51yes" }
end

local talk = {
    { command = "FLAG_CHECK", flag = "mandrake_request_completed", to = "after" },
    { command = "FLAG_CHECK", flag = "mandrake_request_accepted", to = "accepted" },

    -- The request.
    music(),
    says(73, { en = "Ow, ow, ow... My roots ache something awful...",
               ja = "いたた... 根っこが すっごく 痛いんだ..." }, { speaker = SOMEONE }),
    says(78, { en = "Hey, you! I'm <enemy 045>.\nThree Life Stones would fix me right up. Will you help?",
               ja = "ねえ、キミ！ ボクは <enemy 045>。\n魔石があれば 治ると思うんだけど... 助けてくれない？" }),
    { command = "SEL_MESSAGE", text = {
        en = "Accept the quest\n\"<c look_begin>" .. TITLE.en .. "<c look_end>\"?",
        ja = "クエスト\n「<c look_begin>" .. TITLE.ja .. "<c look_end>」\nを受注しますか？" } },
    yes_or_no("accept", "decline"),

    nods("accept"),
    says(71, { en = "Really? You're the best!", ja = "ホント？ やったー！" }),
    says(nil, { en = "Bring me <c look_begin>3<c look_end> <c item_begin>Life Stones<c item_end>.\nI'll wait right here!",
                ja = "<c item_begin>魔石<c item_end>を <c look_begin>３個<c look_end> 持ってきてね。\nここで 待ってるよ！" }),
    { command = "MISSION_ENTRY", mission = "mandrake_request" },
    { command = "GOTO_LABEL", to = "end" },

    says(80, { en = "Aww... My poor roots...", ja = "ちぇっ... かわいそうな ボクの根っこ..." }, { label = "decline" }),
    { command = "GOTO_LABEL", to = "end" },

    -- While it runs.
    { label = "accepted", command = "ITEM_CHECK", item = LIFE_STONE, count = 3, to = "ready" },
    says(79, { en = "<c look_begin>3<c look_end> <c item_begin>Life Stones<c item_end>, remember?\nI'm counting on you!",
               ja = "<c item_begin>魔石<c item_end>を <c look_begin>３個<c look_end>だよ。\n頼りにしてるからね！" }),
    { command = "GOTO_LABEL", to = "end" },

    -- Handing over.
    music("ready"),
    says(76, { en = "You're back! Did you get my <c item_begin>Life Stones<c item_end>?",
               ja = "おかえり！ <c item_begin>魔石<c item_end>は 見つかった？" }),
    { command = "SEL_MESSAGE", text = {
        en = "Hand over <c item_begin>Life Stone<c item_end> x<c look_begin>3<c look_end>?",
        ja = "<c item_begin>魔石<c item_end>を<c look_begin>３個<c look_end>\n渡しますか？" } },
    yes_or_no("give", "keep"),

    nods("give"),
    says(72, { en = "Aaah, much better!\nMy roots feel brand new!", ja = "はぁ〜、生き返った！\n根っこも 新品みたいだよ！" }),
    says(nil, { en = "Here, take what I dug up.\nThis shiny thing, too!",
                ja = "お礼に 掘り出したものを あげる。\nこの キラキラもね！" }),
    { command = "MISSION_REPORT", mission = "mandrake_request" },
    { command = "GOTO_LABEL", to = "end" },

    says(80, { en = "Ehhh?! But they're right there in your bag...",
               ja = "ええっ！？ すぐそこに 持ってるのに..." }, { label = "keep" }),
    { command = "GOTO_LABEL", to = "end" },

    -- When it is done.
    says(71, { en = "My roots feel great, thanks to you!", ja = "キミのおかげで 根っこの調子は バッチリだよ！" },
         { label = "after" }),

    { label = "end", command = "STOP_BGM", seconds = 2 },
    { command = "GOTO_LABEL", to = "NewRow_4" },
}

-- The Mandrake has one script for each route of the story. In both, NewRow_0 is the Mandrake's own line and
-- NewRow_4 lets the camera go back and ends the talk.
for script, messages in pairs {
    ["/Game/Blueprints/Event/Script/esNPC_m061/esNPC_m061_07a"] =
        "/Game/Blueprints/Gamedata/BinTable/Event/EventMessage/npc_m061",
    ["/Game/Blueprints/Event/Script/esNPC_m061/esNPC_m061b_07a"] =
        "/Game/Blueprints/Gamedata/BinTable/Event/EventMessage/npc_m061_b",
} do
    smtvv.event_script { asset = script, messages = messages, before = "NewRow_0", commands = talk }
end
```
