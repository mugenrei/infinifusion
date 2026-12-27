# What am I looking at?

Everything you can change in the game is in one of a few kinds of assets, and each kind has its own service. Find the
asset in [FModel](https://fmodel.app), look at its type, and this table tells you where to go.

| FModel shows | It is | Service |
| --- | --- | --- |
| `DataTable`, a list of named rows | A [data table](data-tables.md) | `unreal.data_table` |
| `DataTable` with a `Command` in each row | What an NPC or a scene does, an [event script](../game/rules/event-scripts.md) | `smtvv.event_script` |
| `ScriptMessageAsset`, with `Messages` and labels | [Game text](script-messages.md) | `smtvv.script_message` |
| `MMIAsset`, with a block of bytes | A [binary table](tbcr-records.md) (TBCR) | `smtvv.tbcr` |
| A Blueprint: `BlueprintGeneratedClass`, `Default__...`, components | An object with [properties](blueprint-properties.md) | `unreal.object` |
| `SkeletalMesh`, `Texture2D`, `AnimSequence`, sounds | A real asset, and that [needs a pak](#what-still-needs-a-pak) | |

Some things you can change are not assets at all:

| What | It is | Service |
| --- | --- | --- |
| `r.BloomQuality` and the like | A [console variable](console-variables.md) of the engine | `unreal.console_variable` |
| The 999 limit of HP and MP | A [rule in the game's code](../cases/hp-cap.md) | `smtvv.unit_cap` |
| Something the save should remember | A [flag](../EVENT-SERVICES.md#smtvvevent_flag), or [a value of your script](../REFERENCE.md#the-players-save) | `smtvv.event_flag`, `infinifusion.save` |
| A text or picture of your own on the screen | A [widget](../REFERENCE.md#unrealwidget) in one of the game's windows | `unreal.widget` |
| How a fighter stands in battle: weak, blocking, stronger | A [unit](../REFERENCE.md#smtvvunit) | `smtvv.unit` |
| The colour or glow of a figure on the map | A [material](../REFERENCE.md#unrealmaterial) it shows | `unreal.material` |

## I want to change...

| This | Look here |
| --- | --- |
| A demon's stats, skills, affinities, race | [NKMBaseTable](../assets/demons/NKMBaseTable.md) |
| An enemy's HP, EXP, Macca, drops | [NKMBaseTable](../assets/demons/NKMBaseTable.md#table-enemy) |
| The enemies of a Godborn game | [NKMBaseTable](../assets/demons/NKMBaseTable.md#table-godborn) |
| A skill's power, cost, hits, ailments | [SkillData](../assets/skills/SkillData.md) |
| A new skill, active or passive | [A skill of your own](../assets/skills/SkillData.md#a-skill-of-your-own) |
| A new demon | [Adding a new demon](../cases/new-demon.md) |
| Which demons you meet, and how many | [EncountData](../assets/battle/EncountData.md), for the story [EventEncountData](../assets/battle/EventEncountData.md) |
| What an enemy does, how much a hit does | A script: [battles](../lua/battles.md) |
| What a boss is immune to and may do | [BossFlag](../assets/battle/BossFlag.md) |
| Items, essences, the shop | [ItemTable](../assets/items/ItemTable.md), [ShopTable](../assets/items/ShopTable.md) |
| A name, a profile, a skill's description | [Names and profiles](../assets/names-and-profiles.md) |
| A special fusion | [UniteTable](../assets/fusion/UniteTable.md) |
| Accidents and prices of fusion | [The rules of fusion](../game/rules/fusion.md#what-a-mod-can-do) |
| What demons ask for when you talk to them | [TalkBaseData](../assets/battle/TalkBaseData.md) |
| How the Magatsuhi gauge fills | [BattleCalcTable](../assets/battle/BattleCalcTable.md) |
| A demon's size, reach, attack | Its Blueprint: [Resizing a demon](../cases/resize-a-demon.md) |
| How a demon is framed on a screen | [Cameras](../assets/cameras.md) |
| The camera while you walk | [CameraSettingsTable](../assets/map/CameraSettingsTable.md) |
| A demon in the Demon Haunt | [Demon Haunt](../assets/demon-haunt.md) |
| Which model a demon uses, its lines, the fusion scene | [Model, lines and fusion scene](../assets/demon-setup.md) |
| A portrait | [DevilUIGraphicsTable](../assets/demons/DevilUIGraphicsTable.md) |
| A Miracle | Its price: [GodParameterDataTable](../assets/miracles/GodParameterDataTable.md). One more: [a new Miracle](../cases/new-miracle.md) |
| What an NPC says and does, a quest | [A First Request](../cases/first-request.md) |
| Something that depends on what happens in the game | A script: [Lua](../lua/first-script.md) |
| Something you don't know the workings of | [How the game works things out](../game/README.md#how-the-game-works-things-out) |

## What still needs a pak

Models, textures, animations, sounds, new Blueprints and whole new assets are files the engine loads. Infinifusion does
not make files. You cook them and put them in a `.pak` in `~mods`, like any other mod.

The two work well together. The pak brings **new** files, under paths the game does not have. Infinifusion then points
the game's tables at them. So your pak replaces no table, and it can't break another mod's.

[Adding a new demon](../cases/new-demon.md) does exactly that.

> [!TIP]
> If a pak in `~mods` replaces a whole table that your JSON changes too, both work: the game loads the pak's table, and
> your change goes on top of that.
