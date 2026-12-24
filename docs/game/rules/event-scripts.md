# Event scripts, command by command

What an NPC says, the choices it gives, many scenes and the talk in boss battles are tables of commands: 644 data tables whose rows are `EventScriptStruct`, most of them under `/Game/Blueprints/Event/Script`.
This page says what each command does. A mod adds its own with [`smtvv.event_script`](../../EVENT-SERVICES.md).

**How we know**: read in the Blueprint that runs them, `BP_EventScript`, on Windows; the count is how often the game's own tables use the command.

## How a script runs

- **An NPC picks its script** by the story: its Blueprint (`esNPC_...`, on `BP_EventScriptBase`) asks some flags and the route, then sets a table and a script message asset for the lines.
- **A row is a command**: `Type`, the numbers `Value_1` to `Value_3`, the names `Text_1` and `Text_2`, `Motion` and `Sound`. It uses what it needs and ignores the rest.
- **Rows run in the order of the table.** The row's name is its label.
- **The table is read row by row while the script runs**, so what it holds when the player talks counts.
- **A script ends only with `END`.** After the last row nothing gives the player control back.
- **A line that is not in the message asset is left out**: a `MESSAGE` with such a number goes on at once, an answer of a `SELECT` is empty.
- **A `GOTO_LABEL` to a label that is not there never ends**: it runs the same row again and again until the game stops.
- After the talk the NPC sets its own flag, `script_<table>`, if it has one.

A **check** lets the next row run when it is true, and leaves it out when it is false. So a check is followed by a `GOTO_LABEL`:

```text
FLAG_CHECK  Text_1 = quest_done
GOTO_LABEL  Text_1 = Thanks        runs only when the flag is set
MESSAGE     ...                    comes next when it is not
```

A **choice** goes to the row right after it for the first answer, the second row for the second one, and so on. So as many `GOTO_LABEL` as there are answers follow it.

Lines are found by number: `MESSAGE` with `Value_1 = 20` shows the entry whose `MessageID` is 20, wherever it is in the asset. A name plate shows for a line that begins with `<chara N>`, N the character's number; without a speaker the game
takes the line as one of the system.

## The commands

Times are hundredths of a second: `WAIT` with 50 waits half a second. An actor is named by one of its tags, which is its script's name for most NPCs; where a command names none, the one of `SET_DEFAULT_TEXT` counts.

### Talk

| No. | Command | What it does | Fields | Used |
| ---: | --- | --- | --- | ---: |
| 1 | `MESSAGE` | Shows a line and waits for the player | `Value_1` the line's number, `Text_1` who moves their lips | 1,418 |
| 53 | `MESSAGE_LABEL` | The same, the line by its label | `Text_2` the line's label, `Text_1` who moves their lips | 0 |
| 46 | `LIP_MESSAGE` | Shows a line with the voice's lip movement | `Value_1` the line's number, `Text_1` who speaks | 267 |
| 54 | `LIP_MESSAGE_LABEL` | The same, the line by its label | `Text_2` the line's label, `Text_1` who speaks | 0 |
| 40 | `MESSAGE_CAMERA` | A line while the camera moves to another one | `Value_1` line, `Value_2` time, `Text_1` who speaks, `Text_2` the camera | 19 |
| 41 | `MESSAGE_RET_CAMERA` | A line while the camera moves back | `Value_1` line, `Value_2` time, `Text_1` who speaks | 2 |
| 2 | `SELECT` | Gives two or three answers; the cursor starts on one not chosen yet in this talk | `Value_1` to `Value_3` the lines' numbers; 0 for no third | 15 |
| 55 | `SELECT_WAIT` | The same, but the player can answer only after three seconds | as `SELECT` | 0 |
| 14 | `SEL_MESSAGE` | Puts a question in the window without waiting for the player; the answers of the next `SELECT` stand beside it | `Value_1` the line's number | 8 |
| 57 | `WARNING_TEXT` | One of the game's own warnings, picked at random | | 0 |
| 34 | `MES_WINDOW_IN` | Opens the message window | `Value_1` other than 0 opens it at once | 68 |
| 35 | `MES_WINDOW_OUT` | Closes it and waits until it is closed | `Value_1` other than 0 closes it at once | 83 |
| 48 | `TUTORIAL` | The window for tutorials, with texts by label | `Text_1` title, `Text_2` text | 1 |
| 49 | `TUTORIAL_ID` | The same with one of the game's tutorials | `Value_1` its number | 0 |
| 59 | `TUTORIAL_AMULET` | The tutorial of talismans, unless it was shown | `Value_1` the talisman, by its number in [`E_AmuletTutorial_MsgType`](../enums.md) | 18 |

### Flow

| No. | Command | What it does | Fields | Used |
| ---: | --- | --- | --- | ---: |
| 0 | `END` | Ends the script: closes the window, gives the camera and the player back | `Value_1` time of the camera's way back | 645 |
| 5 | `GOTO_LABEL` | Goes on at a row | `Text_1` the row's name | 251 |
| 4 | `GOTO_INDEX` | Goes on at a row, by its place counted from 0 | `Value_1` the place | 0 |
| 3 | `WAIT` | Waits | `Value_1` the time | 96 |
| 6 | `FLAG_CHECK` | Is a [flag](../../ids/flags.md) set? | `Text_1` its name | 104 |
| 7 | `FLAG_SET` | Sets a flag, or takes it away | `Text_1` its name, `Value_1` 1 or 0 | 70 |
| 32 | `TMP_FLAG_CHECK` | Is a mark of this talk set? | `Value_1` its number | 4 |
| 33 | `TMP_FLAG_SET` | Sets a mark that lasts as long as this talk | `Value_1` its number, `Value_2` 1 or 0 | 4 |
| 43 | `ITEM_CHECK` | Does the player have that many of an [item](../../ids/items.md)? | `Value_1` the item's number, `Value_2` how many | 3 |
| 50 | `LV_CHECK` | Is the hero at least at this level? | `Value_1` the level | 0 |

A check on an item number that does not exist is true: the next row runs.

### Items and quests

| No. | Command | What it does | Fields | Used |
| ---: | --- | --- | --- | ---: |
| 51 | `ITEM_ADD2` | Gives an item, with the window, the sound and the message for it | `Value_1` the item's number, `Value_2` how many | 22 |
| 44 | `ITEM_ADD` | Gives an item, with the small note at the side | the same | 0 |
| 45 | `ITEM_ERASE` | Takes an item, with the small note at the side | the same | 0 |
| 17 | `MISSION_ENTRY` | Takes a quest on, with the window "Accepted quest" | `Value_1` the quest's number | 0 |
| 18 | `MISSION_REPORT` | Completes a quest, with the window "Completed quest"; for a delivery it takes the items, and it gives the reward | `Value_1` the quest's number | 0 |
| 21 | `ADD_NAKAMA` | Waits for a button and leaves out the next row; it adds nobody | | 0 |

### Characters

| No. | Command | What it does | Fields | Used |
| ---: | --- | --- | --- | ---: |
| 27 | `AUTO_ROT_FOC` | Turns the NPC to the player and the camera to the NPC | `Text_1` the NPC, `Text_2` a camera of its own | 294 |
| 24 | `FACE_ROTATE` | Turns the NPC to the player | `Text_1` | 3 |
| 25 | `DEF_ROTATE` | Turns the NPC back | `Text_1` | 0 |
| 47 | `LOOK_AT` | Lets one look at another | `Text_1` who, `Text_2` at whom; none ends it | 31 |
| 10 | `MOTION` | Plays an animation in a loop | `Motion`, `Text_1` who, `Value_1` hundredths of a second it blends in | 18 |
| 28 | `ONESHOT_MOTION` | Plays an animation once, then the pose before it | `Motion`, `Text_1` who, `Value_1` hundredths of a second it blends in | 13 |
| 58 | `STACK_MOTION` | Plays an animation over the one that runs | `Motion`, `Text_1` who, `Value_1` hundredths of a second it blends in, `Value_2` 1 repeats it | 68 |
| 26 | `HEAD_BLEND` | An animation for the head | `Motion`, `Text_1` who | 0 |
| 42 | `ONESHOT_TALK` | The character's own gesture for talking, once | `Text_1` who | 1 |
| 20 | `NPC_VISIBLE` | Shows or hides the scene's characters | `Value_1` 1 or 0 | 3 |
| 13 | `PLAYER_VISIBLE` | Shows or hides the player | `Value_1` 1 or 0 | 22 |
| 52 | `ADD_ACTOR_LIST` | Lets the script use one more actor | `Text_1` its tag | 5 |
| 29 | `SET_DEFAULT_TEXT` | Whom the commands mean that name nobody | `Text_1`, `Text_2` | 3 |
| 19 | `SPAWN_REFRESH` | When the talk is over, lets the NPCs of the scene that can do it choose their place and script again | | 6 |

### Camera, light and sound

| No. | Command | What it does | Fields | Used |
| ---: | --- | --- | --- | ---: |
| 15 | `AUTO_FOCUS` | Points the camera at someone | `Text_1` whom, `Text_2` a camera of its own | 179 |
| 38 | `MOVE_FOCUS` | Moves it to someone else | `Text_1` whom, `Value_1` the time | 17 |
| 16 | `RETURN_FOCUS` | Closes the window and lets the camera go back | | 473 |
| 12 | `CAMERA` | Shows the picture of a camera of the scene | `Text_1` its tag, `Value_1` the time to get there, `Value_2` how | 46 |
| 39 | `RETURN_CAMERA` | Goes back to the camera before it | `Value_1` the time, `Value_2` how | 21 |
| 22 | `SHAKE_START` | Shakes the camera | `Value_1` how strong, 100 is normal | 0 |
| 23 | `SHAKE_STOP` | Stops it | | 0 |
| 8 | `FADE_IN` | Brings the picture back from black | `Value_1` the time | 0 |
| 9 | `FADE_OUT` | Turns the picture black | `Value_1` the time | 6 |
| 36 | `LOCAL_FADE_IN` | The same for the scene behind the window | `Value_1` the time, `Value_2` 0 black, 1 white | 3 |
| 37 | `LOCAL_FADE_OUT` | The same, to black or white | `Value_1` the time, `Value_2` 0 black, 1 white | 6 |
| 56 | `DIRECTIONAL_LIGHT` | Changes a light of the scene | `Text_1` its tag, `Value_1` strength, `Value_2` pitch, `Value_3` yaw, all in hundredths | 25 |
| 11 | `SOUND` | Plays a sound | `Sound` | 2 |
| 30 | `PLAY_BGM` | Plays music over the map's | `Sound`, `Value_1` hundredths of a second it fades in | 5 |
| 31 | `STOP_BGM` | Stops it | `Value_1` hundredths of a second it fades out | 2 |

## Flags

A script remembers with [flags](../../ids/flags.md). The game keeps 8,191 of them in every save, by number, and knows their names from `EventFlagTable`, which it reads once at its start. A name it does not know is never set.
The numbers 1702 to 4095 belong to nothing; [`smtvv.event_flag`](../../EVENT-SERVICES.md#smtvvevent_flag) gives a mod one of them, with a name.

Every new game clears the flags, also Newborn, Reborn and Godborn ones, and puts back only a few of the game's own. A flag of a mod would be clear again then.
