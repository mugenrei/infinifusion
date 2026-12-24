# The tutorials

`smtvv.tutorial_window_data`, the game's `BPL_TutorialWindowData`.

| Function | What it does |
| --- | --- |
| [`getTutorialWindowData`](#gettutorialwindowdata) | Gives one of the game's tutorials: the numbers of its title and text, its place in the list. |

### getTutorialWindowData

Gives one of the game's tutorials: the numbers of its title and text, its place in the list.

```lua
smtvv.tutorial_window_data.getTutorialWindowData(Type: E_TUTORIAL_WINDOW_MESSAGE_TYPE) -> TutorialWindowBuffer
```

| Takes | Type | |
| --- | --- | --- |
| `Type` | [E_TUTORIAL_WINDOW_MESSAGE_TYPE](enums.md#e_tutorial_window_message_type) | which one, such as `"DASH"` |

**Gives** [TutorialWindowBuffer](structs.md#tutorialwindowbuffer)

In the game: `getTutorialWindowData("DASH")` gave `{m_SortId = 2101, m_categoryId = 1, m_conditionId = 0, m_messageTextId = 1, m_titleTextId = 0}` on the map and in a battle

**Called by** 3 functions of the game's Blueprints, in `BP_EventScript`, `BP_JakyoEvent`, `WB_TutorialWindow2`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*
