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
