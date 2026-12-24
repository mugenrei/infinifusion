# AtRichTextWidget

Every function of Unreal's module `AtRichTextWidget` in the game, with what it takes and gives. `--` marks those the game's own Blueprints use.

## AtRichText

A kind of [`TextLayoutWidget`](UMG.md#textlayoutwidget). [Explained](../menus.md#atrichtext).

```lua
ClearInsertText(Tag: string)
ClearInsertTextAll()
GetDrawStrLen() -> integer  --
GetFontGlowColor(argsIndex: integer) -> LinearColor
GetInsertImageNum() -> integer
GetStrLenExcludingTag() -> integer  --
GetText() -> text  --
IsFontGlow() -> boolean
IsUseInsertImage(ImageIndex: integer) -> boolean
SetColor_TextAndBrushIcon_All(InColor_BG: LinearColor, InColor_Text: LinearColor)
SetColorAndOpacity(InColorAndOpacity: SlateColor)  --
SetFont(InFontInfo: SlateFontInfo)  --
SetFontGlow(argbFlag: boolean)
SetFontGlowColor(argsIndex: integer, argsColor: LinearColor)
SetGrayOutColor(IsGrayOut: boolean)  --
SetInsertImageColor(ImageIndex: integer, Color: LinearColor)
SetInsertImageColor_All(Color: LinearColor)  --
SetInsertImageColor_ContainsTag(InTag: string, InColor: LinearColor)  --
SetInsertImageOffset(ImageIndex: integer, OffsetPos: Vector2D)
SetInsertImageOffset_All(OffsetPos: Vector2D)  --
SetInsertImageSize(ImageIndex: integer, Size: Vector2D)
SetInsertText(Tag: string, Index: integer, InText: text)
SetOffset_TextAndBrushIcon_All(OffsetPos: Vector2D)  --
SetOpacity(InOpacity: number)  --
SetShadowColorAndOpacity(InShadowColorAndOpacity: LinearColor)  --
SetShadowOffset(InShadowOffset: Vector2D)  --
SetText(InText: text)  --
```

Values: [`LinearColor`](../values.md#linearcolor), [`SlateColor`](../values.md#slatecolor), [`SlateFontInfo`](../values.md#slatefontinfo), [`Vector2D`](../values.md#vector2d).
