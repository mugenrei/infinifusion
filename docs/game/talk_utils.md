# Names of a demon's voices

`smtvv.talk_utils`, the game's `BPL_TalkUtils`.

| Function | What it does |
| --- | --- |
| [`GetStringToDevilTalkVoice`](#getstringtodeviltalkvoice) | Turns the name of a voice in a talk into the voice. |

### GetStringToDevilTalkVoice

Turns the name of a voice in a talk into the voice.

```lua
smtvv.talk_utils.GetStringToDevilTalkVoice(string: string) -> EDevilTalkVoice
```

| Takes | Type | |
| --- | --- | --- |
| `string` | string | the name |

**Gives** [EDevilTalkVoice](enums.md#edeviltalkvoice)

In the game: `GetStringToDevilTalkVoice("test")` gave `"None"` on the map and in a battle

**Called by** 1 function of the game's Blueprints, in `BPL_TalkDebug`.

*From the game's own Blueprints that use it. Seen in the running game.*
