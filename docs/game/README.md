# The game's functions

SMT V: Vengeance has 2,433 functions of its own that a mod can call, in 183 libraries. Each has a name under `smtvv` and an entry in these pages: what it does, what it takes, what it gives back, and how we know. All of them are explained.

```lua
-- Each time a save was loaded.
smtvv.game_data.RestoreActivityIDfromGameData.on("post", function()
    local party = smtvv.party_data
    infinifusion.log("Level", party.GetPlayerLevel("E_PLAYER_NAHOBINO"), "Macca", party.GetPartyMakka())
end)
```

[Every function by name](functions.md) is the index. [The values an input takes](enums.md) has the names of the game's enums, [the tables a function takes and gives](structs.md) their fields. [The game's words](words.md) explains the terms in the functions' names, many of them Japanese.

A mod can also call the game's [other classes](classes.md), and [Unreal's own functions](engine/README.md): things on the map, meshes, menus, sound, maths.

Many functions take a number: [demons](../ids/demons.md), [skills](../ids/skills.md), [items](../ids/items.md), [Miracles](../ids/miracles.md), [quests](../ids/missions.md), [maps](../ids/maps.md) and [flags](../ids/flags.md) have lists.

## How sure an entry is

Nobody outside the game's makers has a description of these functions, so each entry says where ours comes from, often from more than one place:

- **Seen in the running game** (1,092 functions): called there. Where it only answers, the entry shows what it gave.
- **Read in its code** (1,609): the game's own machine code, turned back into something readable.
- **From the texts the game shows** (43): a menu, a help line or a tutorial says it.
- **From the game's own Blueprints that use it** (1,477): what they give it and do with the answer.
- **Only from its name and types** (13): a guess. Try it before you build on it.

## What to know before you call one

- Call them once the game is running, not while a mod is loading: from an event, a hook or `infinifusion.tick.on`. At the top of `main.lua` a call is an error. The one-line examples of the entries leave that out.
- Data comes back as a copy. Changing the table changes nothing in the game; call the function that sets it.
- What changes the party, the items or a flag is part of the save. Try it on a copy of a save.
- The game keeps a Blueprint library only while something uses it. If it is not there, your call loads it: that takes some milliseconds, once, until the game cleans up.
- `on` watches a function, but sees only the calls that go through Unreal's reflection: those of the game's Blueprints and of mods. When the game's own C++ calls it directly, nothing passes by. Each entry tells which Blueprints call it.

## How the game works things out

No function tells these. They are the game's own rules, with the numbers a mod can change:

| Rules | |
| --- | --- |
| [Battle](rules/battle.md) | Damage, chances, Press Turn icons, rewards, what an enemy does |
| [Negotiation](rules/negotiation.md) | What a demon asks for and what it does with your answer |
| [Fusion](rules/fusion.md) | Skills that are handed on, accidents, the price |
| [A level-up](rules/level-up.md) | Stats, HP and MP, gifts |
| [The demons on the map](rules/map-demons.md) | Which demons appear, when they notice you and come back |
| [The moon](rules/moon.md) | Its phases and what they change |
| [The Demon Haunt](rules/demon-haunt.md) | When a demon wants to talk and what it gives |
| [Event scripts](rules/event-scripts.md) | The commands NPCs and scenes are made of |

## Battle

| Library | Functions | |
| --- | ---: | --- |
| [Battlefields](battle_field.md) `smtvv.battle_field` | 4 | The table of the places battles are fought in |
| [Battles of the story and the virtual trainer](event_encount_data.md) `smtvv.event_encount_data` | 7 | The game has 253 battles of the story |
| [Difficulty and small battle rules](battle_calc_statics.md) `smtvv.battle_calc_statics` | 24 | What the difficulty changes, the speed, and small questions of the battle |
| [Fighters, by their data](battle_party.md) `smtvv.battle_party` | 16 | Answers about a fighter in a battle from their data (`BtlParty`, which `BattlePartySystem` keeps) |
| [How a skill is played](battle_skill_action.md) `smtvv.battle_skill_action` | 28 | Builds the description of what a skill just did, which the battle then plays: who acts, whom it hits, the damage, who falls |
| [How the Magatsuhi gauge fills](battle_calc_table.md) `smtvv.battle_calc_table` | 3 | The gauge goes from 0 to 100 |
| [Marks of bosses](battle_boss_flag.md) `smtvv.battle_boss_flag` | 0 | The library has no function |
| [More small questions](battle_util_lib.md) `smtvv.battle_util_lib` | 6 |  |
| [Music of battles](battle_bgm.md) `smtvv.battle_bgm` | 4 | A Blueprint |
| [Places for units on the battlefield](battle_place_in_fileld_lib.md) `smtvv.battle_place_in_fileld_lib` | 5 | The battlefield is a grid, and every unit takes some of its squares |
| [Scenes inside a battle](battle_event_table.md) `smtvv.battle_event_table` | 1 |  |
| [Skills](skill_data.md) `smtvv.skill_data` | 85 | Everything about the game's skills |
| [Small counters around battles](battle_common.md) `smtvv.battle_common` | 11 |  |
| [The battle that runs now](external_reference.md) `smtvv.external_reference` | 8 | A Blueprint |
| [The battle's messages](battle_message_table.md) `smtvv.battle_message_table` | 3 |  |
| [The demon that stands for a battle](map_encount.md) `smtvv.map_encount` | 2 | A Blueprint |
| [The way into a battle](encount_scene.md) `smtvv.encount_scene` | 2 | A Blueprint |
| [What a battle brought](result_data.md) `smtvv.result_data` | 11 | Collects experience, items and Macca of a battle until the result screen shows them |
| [What a skill or item can be used for](async_lib.md) `smtvv.async_lib` | 51 | The battle asks here whether a skill or an item makes sense now: whether it is of some kind (`Check…`) and whether it would do anything to somebody (`IsUsed…`) |
| [What an attack is](battle_attack.md) `smtvv.battle_attack` | 9 | Questions about an attack in a battle, before it happens |
| [Which battles there are](encount_data.md) `smtvv.encount_data` | 9 | The game has 3,001 battles, each with its enemies and music, and 2,082 packs a place on the map draws from |
| [Who endured and who was beaten](battle_main.md) `smtvv.battle_main` | 4 | Lists the battle keeps |

## Party and demons

| Library | Functions | |
| --- | ---: | --- |
| [Demons](devil_data.md) `smtvv.devil_data` | 21 | Everything about each kind of demon, as an ally and as an enemy |
| [Demons whose data the player may see](camp_analyze.md) `smtvv.camp_analyze` | 1 |  |
| [Faces in menus](devil_ui_graphics_data.md) `smtvv.devil_ui_graphics_data` | 1 |  |
| [Figures that break](devil_dm_asset_table.md) `smtvv.devil_dm_asset_table` | 2 | Some demons break into pieces when they fall |
| [Fusion and the Compendium](unite_ctrl_data.md) `smtvv.unite_ctrl_data` | 62 | What the World of Shadows works out: what two demons become, what it costs, what a demon inherits, which accidents happen, which demons can be summoned from the Compendium |
| [Healing by Tao](map_tao_heal.md) `smtvv.map_tao_heal` | 1 | A Blueprint |
| [Healing on the map with one button](map_auto_heal.md) `smtvv.map_auto_heal` | 2 |  |
| [How the Nahobino grows](char_grow.md) `smtvv.char_grow` | 3 |  |
| [Items](item_data.md) `smtvv.item_data` | 72 | What the party has and everything about each item |
| [Items in the menu](camp_item.md) `smtvv.camp_item` | 19 | Which items can be used in the menu, and what they do there |
| [Miracles](god_parameter.md) `smtvv.god_parameter` | 29 | The Miracles and the Glory they cost |
| [Names](chara_name_data.md) `smtvv.chara_name_data` | 1 |  |
| [Names of elements and attributes](skill_category_data.md) `smtvv.skill_category_data` | 5 | Gives the names as the player reads them, in their language |
| [Skills in the menu](camp_skill.md) `smtvv.camp_skill` | 9 | Which skills can be used in the menu, and what they do there |
| [The Demon Compendium](bible_data.md) `smtvv.bible_data` | 14 | The demons the player has entered, each as it was then: level, skills, attributes |
| [The demons' figures](devil_asset_table.md) `smtvv.devil_asset_table` | 4 | Which Blueprint is a demon's figure, and how much room it needs in battle |
| [The party](party_data.md) `smtvv.party_data` | 234 | The party's demons, the Nahobino and their other two forms, Macca, the Magatsuhi gauge, guests and who fights |
| [The World of Shadows](unite.md) `smtvv.unite` | 1 | A Blueprint the game keeps only in the World of Shadows; elsewhere your first call loads it |
| [What a finished game gives the next](benefit_data.md) `smtvv.benefit_data` | 3 |  |
| [What is known about enemies](analyze.md) `smtvv.analyze` | 33 | What the player found out about each kind of demon: its resistances, skills and potentials, and whether it was analysed as a whole |
| [Whom a skill is for, in words](skill_target_data.md) `smtvv.skill_target_data` | 1 |  |

## Player and controls

| Library | Functions | |
| --- | ---: | --- |
| [Keyboards](input.md) `smtvv.input` | 4 |  |
| [Keys and buttons](key_config.md) `smtvv.key_config` | 38 | Which key or button does what |
| [Shared helpers](common.md) `smtvv.common` | 14 | Small helpers the game's Blueprints share |
| [Showing the mouse pointer](show_mouse_cursor.md) `smtvv.show_mouse_cursor` | 10 | Every part of the game that shows or hides the pointer puts its wish on a pile under its own name, and takes it off when it ends |
| [Signs of keys and buttons](button_help_data.md) `smtvv.button_help_data` | 22 | Which picture, letter or word stands for a key or button in the button help and in texts |
| [The camera behind the player](player_camera.md) `smtvv.player_camera` | 12 | A Blueprint |
| [The camera's settings for each map](camera_settings_data.md) `smtvv.camera_settings_data` | 1 |  |
| [The sound of changing form](player_pawn_util.md) `smtvv.player_pawn_util` | 1 |  |
| [What the player presses](pad.md) `smtvv.pad` | 15 | Asks for keys and buttons by what they do in the game, whatever the player has set them to |
| [Which figure the player is](player_manager.md) `smtvv.player_manager` | 10 | The map has four figures for the player and shows one: `"E_SYOUNEN"` the human, `"E_NITIJYO"` the human of everyday life, `"E_NAHOBINO"` the Nahobino, `"E_HEPPIRI"` another figure of the human |

## Screens and windows

| Library | Functions | |
| --- | ---: | --- |
| [Achievements](achievement.md) `smtvv.achievement` | 10 | Tells the platform (Steam) what the player achieved |
| [Counters for achievements](achievement_counter.md) `smtvv.achievement_counter` | 14 | What the game counts for its achievements |
| [Data for the status screen](camp.md) `smtvv.camp` | 9 | Turns the party's data into what the menu shows |
| [Fading the screen](ui_fade.md) `smtvv.ui_fade` | 17 | Makes the screen dark or white and clear again, as between two scenes |
| [Keys in the message window](msg_ctrl.md) `smtvv.msg_ctrl` | 8 | What the player does while a message is shown |
| [Lists, numbers and the mouse in menus](bpl_ui_common.md) `smtvv.bpl_ui_common` | 18 | Small sums the menus' Blueprints share |
| [Messages on the map](map_info_win_ctrl.md) `smtvv.map_info_win_ctrl` | 15 | The lines at the edge of the screen on the map, such as "You got …", and the counters of Macca and Glory |
| [Numbers in help texts](help_message.md) `smtvv.help_message` | 2 |  |
| [Numbers on the party's panels](chara_panel_base.md) `smtvv.chara_panel_base` | 9 |  |
| [Party members on a menu panel](camp_party.md) `smtvv.camp_party` | 15 | Collects what a panel of the menu shows about somebody |
| [Putting windows on the screen](ui_common.md) `smtvv.ui_common` | 5 |  |
| [Reading message files](message_ui.md) `smtvv.message_ui` | 2 |  |
| [Records](record.md) `smtvv.record` | 11 | Counters such as the time played |
| [Shared windows](ui_manager.md) `smtvv.ui_manager` | 73 | The windows several screens share: Macca, Glory, the moon, the name of the place, the tabs at the top, and the fading of the screen |
| [Signs and names in menus](ui_common_blueprint.md) `smtvv.ui_common_blueprint` | 14 | A Blueprint the game keeps only while a menu needs it; at another time your first call loads it |
| [Signs for resistances](camp_party_panel.md) `smtvv.camp_party_panel` | 3 |  |
| [The button help](btn_help2.md) `smtvv.btn_help2` | 28 | The row of buttons with words at the edge of the screen: "Confirm", "Back" and so on |
| [The lines of the sort window](u_sort_window_data.md) `smtvv.u_sort_window_data` | 2 |  |
| [The message window itself](message.md) `smtvv.message` | 3 | A Blueprint |
| [The skill search window](skill_search_sort_window.md) `smtvv.skill_search_sort_window` | 21 | The window in which the player chooses a skill to search the Essences for, with a tab for each element |
| [The sort window](sort_window2.md) `smtvv.sort_window2` | 25 | The small window that asks how a list is sorted |
| [The staff roll's text](staff_roll_data.md) `smtvv.staff_roll_data` | 15 | The lines of the staff roll |
| [The staff roll, by its table](staff_roll_ctrl.md) `smtvv.staff_roll_ctrl` | 14 | The same as [`staff_roll_data`](staff_roll_data.md), read from the table |
| [The status screen](chara_status_object.md) `smtvv.chara_status_object` | 22 | Texts and small answers for the screen that shows a demon or the player |
| [The title screen](title.md) `smtvv.title` | 11 |  |
| [The tutorial window](tutorial_window_ctrl2.md) `smtvv.tutorial_window_ctrl2` | 28 | The large window with a title and a text to scroll, which the game uses for tutorials, rewards and add-ons |
| [The tutorials](tutorial_window_data.md) `smtvv.tutorial_window_data` | 1 |  |

## Sound

| Library | Functions | |
| --- | ---: | --- |
| [Playing sounds](atom_expand.md) `smtvv.atom_expand` | 4 |  |
| [Voices and sounds in the world](sound.md) `smtvv.sound` | 5 |  |

## Story and world

| Library | Functions | |
| --- | ---: | --- |
| [Abscesses and what they unlock](d_base_data.md) `smtvv.d_base_data` | 3 |  |
| [Abscesses on the map](magatsuka.md) `smtvv.magatsuka` | 6 | Switches the look and the music around Abscesses |
| [Amalgams](shinsei_data.md) `smtvv.shinsei_data` | 5 | The masses of Glory on the maps, which the game's data calls shinsei |
| [Aogami husks](aogami_debris_data.md) `smtvv.aogami_debris_data` | 4 | What the broken Aogami models on the maps give, and when |
| [Are Estoma and Riberama there?](estoma_riberama.md) `smtvv.estoma_riberama` | 2 |  |
| [Calling a Leyline Fount](ryuketsu.md) `smtvv.ryuketsu` | 1 | A Blueprint |
| [Calling demons: Riberama](riberama.md) `smtvv.riberama` | 4 | Riberama, by the skill or the Attract Pipe, stops demons on the map from fleeing and makes several battles in a row more likely, until the next new moon, or until Estoma begins |
| [Changing the map](map_common.md) `smtvv.map_common` | 15 | Moves the player to another map, and puts them onto it |
| [Chests](takara_data.md) `smtvv.takara_data` | 3 | What is in the chests of the maps |
| [Demon navigators and what they find](navi_devil_data.md) `smtvv.navi_devil_data` | 9 | The tables of the demon navigators and of the hidden places they lead to |
| [Demons that stand on the map once](unique_symbol_data.md) `smtvv.unique_symbol_data` | 2 |  |
| [Event flags](event_flag.md) `smtvv.event_flag` | 7 | The game remembers what happened in 5,797 named flags, each on or off: a quest is open, a boss is dead, a scene was seen |
| [Events and endings](event_functions.md) `smtvv.event_functions` | 93 | What the story's scenes use: how the game was started, the alignment, endings, forced party members, the scenes' sequences and sounds |
| [Fog and sunlight](height_fog_ctrl.md) `smtvv.height_fog_ctrl` | 8 | Mixes and sets the fog and the sunlight of a map |
| [Gustave's goods](shop.md) `smtvv.shop` | 3 | Which goods the shop offers now |
| [Gustave's shop in the save](facility_shop.md) `smtvv.facility_shop` | 15 | What the shop remembers: which goods the player has seen, and which rewards for Miman were taken |
| [Is this Da'at?](large_map.md) `smtvv.large_map` | 4 |  |
| [Keeping demons away: Estoma](estoma.md) `smtvv.estoma` | 5 | Estoma prevents battles with the demons on the map |
| [Leyline Founts](ryuketsu_data.md) `smtvv.ryuketsu_data` | 6 | The 98 places one can warp to: their map, their name, the levels expected there and the flags that open or close them |
| [Light and air of the maps](env_ctrl.md) `smtvv.env_ctrl` | 13 | Sets the light, the fog and the colours of Da'at from the game's tables |
| [Loading maps early](map_load.md) `smtvv.map_load` | 2 |  |
| [Magatsu rails and the story](coaster.md) `smtvv.coaster` | 1 | A Blueprint |
| [Magatsuhi crystals](map_piece.md) `smtvv.map_piece` | 1 | A Blueprint |
| [Miman](miman_data.md) `smtvv.miman_data` | 5 | How much Glory a Miman gives and which numbers the Miman of an area have in the save |
| [Moving the demons on the map](map_symbol_cpp.md) `smtvv.map_symbol_cpp` | 2 |  |
| [Moving things on the map](move_piece.md) `smtvv.move_piece` | 2 | A Blueprint |
| [Names of places](map_area_name.md) `smtvv.map_area_name` | 1 |  |
| [Names of sets of rewards](miman_reward_data.md) `smtvv.miman_reward_data` | 1 |  |
| [News from the Demon Haunt](garden_info.md) `smtvv.garden_info` | 1 | A Blueprint |
| [Options](system_data.md) `smtvv.system_data` | 103 | What the player chose in the options, and a few things that belong to the save as a whole |
| [Pieces in chests](piece_data.md) `smtvv.piece_data` | 9 | What the small chests on the maps give: items, Macca, healing, Magatsuhi |
| [Quest lines on the map](mission_info.md) `smtvv.mission_info` | 2 | A Blueprint |
| [Quests](mission_data.md) `smtvv.mission_data` | 60 | The game's quests: their texts, conditions and rewards, whether the player took them on, how far they are and the timed ones |
| [Rails](coaster_data.md) `smtvv.coaster_data` | 4 | Which numbers the rails of a map have in the save |
| [Relics on the map](relic_data.md) `smtvv.relic_data` | 7 | The vending machines and other places on the maps that give relics, what they can give and when they are full again |
| [Rotating rooms](map_gimmick.md) `smtvv.map_gimmick` | 3 |  |
| [Saving and loading](save_load.md) `smtvv.save_load` | 38 | Writes, reads and deletes save files |
| [Showing Miman on the map](miman.md) `smtvv.miman` | 1 | A Blueprint |
| [Special air](env_ctrl_special.md) `smtvv.env_ctrl_special` | 1 | A Blueprint |
| [The demon navigator on the map](navi_devil.md) `smtvv.navi_devil` | 13 | The demon that flies along with the player and shows hidden places |
| [The demons on the map](map_symbol_mover.md) `smtvv.map_symbol_mover` | 16 | Makes the demons that walk on the map appear, stop and go |
| [The game as a whole](game_data.md) `smtvv.game_data` | 59 | How a new game starts, the time played, the moon, the route of the story, and what the menus remember |
| [The levels a map is made of](map_level_ctrl.md) `smtvv.map_level_ctrl` | 13 | A map is a main level with many smaller ones, which come and go with the player's place and the story |
| [The map and what was found on it](map_data.md) `smtvv.map_data` | 136 | Where the player is and what the save remembers of the maps: chests, Miman, relics, Abscesses, Leyline Founts, rails, the demons defeated for good |
| [The moon's name](moon_age.md) `smtvv.moon_age` | 1 | The moon itself is in [`map_data`](map_data.md) |
| [The size of demons on the map](map_symbol_scale.md) `smtvv.map_symbol_scale` | 1 | A Blueprint |
| [The story's events](map_event_data.md) `smtvv.map_event_data` | 10 | The table of 701 events of the story: where each is, which event flags it needs and sets, and what follows |
| [The tables of Gustave's shop](shop_table_function.md) `smtvv.shop_table_function` | 6 | What the shop sells from which point of the story on, and the rewards for Miman |
| [Timed quests and the virtual trainer](event_script.md) `smtvv.event_script` | 9 | A Blueprint the scenes of the map use |
| [What to do next](purpose_data.md) `smtvv.purpose_data` | 1 |  |
| [Where to return to](facility_save_data.md) `smtvv.facility_save_data` | 2 |  |

## Tools

| Library | Functions | |
| --- | ---: | --- |
| [Activity cards](activity.md) `smtvv.activity` | 19 | Activity cards belong to the PlayStation |
| [Add-ons and what the game does with them](dlc_check.md) `smtvv.dlc_check` | 7 | Looks which add-ons are there, sets their event flags and tells the player |
| [Bones as the figure was made](skinned_mesh.md) `smtvv.skinned_mesh` | 3 |  |
| [Brightness of the picture](option_brightness.md) `smtvv.option_brightness` | 3 |  |
| [Downloads](download_content.md) `smtvv.download_content` | 0 | The library has no function |
| [Drawing a window into a picture](render_widget_to_target.md) `smtvv.render_widget_to_target` | 2 |  |
| [Effects of ailments and falling](chara_base_table_data.md) `smtvv.chara_base_table_data` | 9 | The tables of which effect, sound and colour a figure gets |
| [Finding assets](asset.md) `smtvv.asset` | 6 |  |
| [Fog, colours and shapes](map_misc.md) `smtvv.map_misc` | 5 |  |
| [Has an object begun?](actor.md) `smtvv.actor` | 1 |  |
| [Helpers for figures](chara_util.md) `smtvv.chara_util` | 8 |  |
| [How steep the ground may be](test_landscape.md) `smtvv.test_landscape` | 1 |  |
| [Is the player inside something?](check_after_load.md) `smtvv.check_after_load` | 1 | A Blueprint |
| [Is this a demo?](trial_checker.md) `smtvv.trial_checker` | 1 |  |
| [Left from a test of the console's keyboard](test_software_keyboard.md) `smtvv.test_software_keyboard` | 3 |  |
| [Left from tests of saving](test_save_load.md) `smtvv.test_save_load` | 4 |  |
| [Left from the makers' tests](test_play_trace.md) `smtvv.test_play_trace` | 3 | These recorded how the game was played, and do nothing in the retail game |
| [Lines and shapes while the game is paused](draw_debug_pause.md) `smtvv.draw_debug_pause` | 12 | For the makers: the retail game draws none of them |
| [Loading of levels](project_level.md) `smtvv.project_level` | 11 | How far the levels around the player are loaded |
| [Logging in](network.md) `smtvv.network` | 1 |  |
| [Making objects for the map's windows](ui_map_info_support.md) `smtvv.ui_map_info_support` | 1 |  |
| [Making the table of signs on the map](minimap_icon_table.md) `smtvv.minimap_icon_table` | 3 |  |
| [Names of a demon's voices](talk_utils.md) `smtvv.talk_utils` | 1 |  |
| [Names of places that start something](map_event_hit_table.md) `smtvv.map_event_hit_table` | 1 | A Blueprint |
| [Numbers for things in dungeons](dg_util.md) `smtvv.dg_util` | 6 | Counts the things of a kind in a level and gives each its number, while the makers build the level |
| [Options](option_data.md) `smtvv.option_data` | 0 | The library has no function |
| [Pictures of the screen](screen_shot.md) `smtvv.screen_shot` | 3 | For the makers |
| [Places, rotations and numbers](math.md) `smtvv.math` | 16 | Sums the game's Blueprints share |
| [Rectangles that do not cover each other](ui_calc.md) `smtvv.ui_calc` | 3 | The battle puts the signs over its units with these |
| [Room for demons, for the makers](devil_post_data.md) `smtvv.devil_post_data` | 3 | The makers wrote how much room a demon needs into files with these |
| [Saves as loose files](pc_save.md) `smtvv.pc_save` | 6 | The makers saved and loaded with these |
| [Saves that came with the makers' game](save_load_rom.md) `smtvv.save_load_rom` | 2 |  |
| [Saving](save.md) `smtvv.save` | 0 | The library has no function |
| [Settings of fixed meshes](static_mesh_table.md) `smtvv.static_mesh_table` | 2 | For the makers: wrote the settings of a table into meshes |
| [Sharpness of textures](test_event_lip_sync.md) `smtvv.test_event_lip_sync` | 7 | Left from the makers' tests |
| [Small helpers](game_util.md) `smtvv.game_util` | 36 | Numbers, bits, asset references and lines for the makers' log |
| [Texts of several lines](multi_line_rich_text.md) `smtvv.multi_line_rich_text` | 2 |  |
| [The brightness option](option_display_brightness.md) `smtvv.option_display_brightness` | 2 | A Blueprint |
| [The makers' healing](camp_debug.md) `smtvv.camp_debug` | 5 | The makers' menu heals with these |
| [The makers' menu](debug_menu_admin.md) `smtvv.debug_menu_admin` | 91 | The makers had a menu with hundreds of tests and switches |
| [The makers' menu, its settings](debug_menu_setting.md) `smtvv.debug_menu_setting` | 1 | What is left of the menu the makers tested with |
| [The makers' switches for talks](talk_debug.md) `smtvv.talk_debug` | 14 | The makers' menu set these to test talks with demons |
| [The makers' tools](debug_utils.md) `smtvv.debug_utils` | 21 | What is left of the makers' tools for levels, pictures and cameras |
| [The player's language](localization.md) `smtvv.localization` | 1 |  |
| [Turning to look at something](battle_rotation_utilities.md) `smtvv.battle_rotation_utilities` | 7 | Works out rotations for the battle's camera and units |
| [Two keys at once](debug_pad.md) `smtvv.debug_pad` | 1 |  |
| [Where enemies stand, for the makers](encount_post_data.md) `smtvv.encount_post_data` | 6 | The makers wrote the places of enemies into files with these |
| [Window, monitors and frame rate](platform_misc.md) `smtvv.platform_misc` | 25 | The settings of a PC's window |
| [Words that differ by platform](platform_terms.md) `smtvv.platform_terms` | 3 |  |
| [Writing out the keys, for the makers](action_axis_mapping.md) `smtvv.action_axis_mapping` | 3 |  |
