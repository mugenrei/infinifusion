# Numbers in help texts

`smtvv.help_message`, the game's `BPL_HelpMessage`.

| Function | What it does |
| --- | --- |
| [`SetTagForItemHelp`](#settagforitemhelp) | Puts an item's values into its help text. |
| [`SetTagForSkillHelp`](#settagforskillhelp) | Puts a skill's values into its help text. |

### SetTagForItemHelp

Puts an item's values into its help text.

```lua
smtvv.help_message.SetTagForItemHelp(pAsset: MessageRichTextWidget, ItemId: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `pAsset` | MessageRichTextWidget | the text's window |
| `ItemId` | integer | the item's number |

**Called by** no Blueprint of the game.

*Read in its code.*

### SetTagForSkillHelp

Puts a skill's values into its help text.

```lua
smtvv.help_message.SetTagForSkillHelp(pAsset: MessageRichTextWidget, SkillId: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `pAsset` | MessageRichTextWidget | the text's window |
| `SkillId` | integer | the skill's number |

**Called by** no Blueprint of the game.

*Read in its code.*
