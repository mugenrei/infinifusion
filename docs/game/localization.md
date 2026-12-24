# The player's language

`smtvv.localization`, the game's `BPL_Localization`.

| Function | What it does |
| --- | --- |
| [`GetPlatformLanguage`](#getplatformlanguage) | Tells the language Steam starts the game in, such as "en". |

### GetPlatformLanguage

Tells the language Steam starts the game in, such as "en".

```lua
smtvv.localization.GetPlatformLanguage() -> string
```

**Gives** string

In the game: `GetPlatformLanguage()` gave `"en"` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*
