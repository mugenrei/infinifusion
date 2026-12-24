# Texts of several lines

`smtvv.multi_line_rich_text`, the game's `BPL_MultiLineRichText`.

| Function | What it does |
| --- | --- |
| [`CreateLineStringArray`](#createlinestringarray) | Splits a text into its lines. |
| [`GetLocalizedOffset`](#getlocalizedoffset) | Tells how far a text must be moved for the language's letters. |

### CreateLineStringArray

Splits a text into its lines.

```lua
smtvv.multi_line_rich_text.CreateLineStringArray(srcStr: string) -> list of string, srcStr: string
```

| Takes | Type | |
| --- | --- | --- |
| `srcStr` | string | the text |

**Gives** list of string, `srcStr` (string)

In the game: `CreateLineStringArray("test")` gave `{"test"}, "test"` on the map and in a battle

**Called by** 5 functions of the game's Blueprints, in `WB_MultiLineRichText`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetLocalizedOffset

Tells how far a text must be moved for the language's letters.

```lua
smtvv.multi_line_rich_text.GetLocalizedOffset(InFont: SlateFontInfo) -> Margin, InFont: SlateFontInfo
```

| Takes | Type | |
| --- | --- | --- |
| `InFont` | [SlateFontInfo](engine/values.md#slatefontinfo) | the font |

**Gives** [Margin](engine/values.md#margin), `InFont` ([SlateFontInfo](engine/values.md#slatefontinfo))

**Called by** 1 function of the game's Blueprints, in `WB_MultiLineRichText`.

*From the game's own Blueprints that use it.*
