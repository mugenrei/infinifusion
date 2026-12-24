# Menus and text on the screen

Everything flat on the screen is a *widget*: a window, a picture, a line of text. Widgets sit inside each other, and the outer ones are the game's own `WB_…` classes ([those of the folder `UI`](../classes.md#blueprint-classes)).

Menus are laid out on a picture 1920 points wide and 1080 high, whatever the resolution; on a wider screen that is the part in the middle. `{ X = 960, Y = 540 }` is the middle.

```lua
-- A text of your own, on the layer with the moon.
local label
infinifusion.tick.on(function()
    if label then return end
    local object, window = unreal.object, nil
    for _, widget in ipairs(unreal.widget.GetAllWidgetsOfClass("/Script/UMG.UserWidget", true)) do
        if widget:find("WB_MoonAge_C", 1, true) then window = widget end
    end
    if not window then return end
    local canvas = object.find { class = "/Script/UMG.CanvasPanel", path = window .. ".WidgetTree.CanvasPanel_0" }[1]
    label = unreal.gameplay_statics.SpawnObject("/Script/UMG.TextBlock", window)
    object.call(label, "SetText", "Hello Da'at")
    object.call(label, "SetColorAndOpacity", { SpecifiedColor = { R = 1, G = 0.8, B = 0.2, A = 1 } })
    local slot = object.call(canvas, "AddChildToCanvas", label)
    object.call(slot, "SetAutoSize", true)
    object.call(slot, "SetPosition", { X = 600, Y = 500 })
end)
```

Such a widget stays when the mod is turned off; `RemoveFromParent` takes it away.

## WidgetBlueprintLibrary

Making and finding, `unreal.widget`. [All its 56 functions](all/UMG.md#widgetblueprintlibrary). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Blueprint/UWidgetBlueprintLibrary?application_version=4.27).

| Function | What it does | Used |
| --- | --- | ---: |
| `Create(WidgetType: class of UserWidget, OwningPlayer: PlayerController) -> UserWidget` | Makes a widget of one of the game's classes. It is not on the screen yet: `AddToPlayerScreen` shows it. | 227 |
| `GetAllWidgetsOfClass(WidgetClass: class of UserWidget, TopLevelOnly: boolean) -> FoundWidgets: list of UserWidget` | All widgets of a class that are there, also hidden ones. `TopLevelOnly` true gives only those that lie on the screen themselves, not inside others. | 13 |
| `GetBrushResourceAsTexture2D(Brush: SlateBrush) -> Texture2D` | The picture in a *brush*, which is what an `Image` paints with. | 48 |
| `SetInputMode_GameAndUIEx(PlayerController: PlayerController, InWidgetToFocus: Widget, InMouseLockMode: EMouseLockMode, bHideCursorDuringCapture: boolean)`<br>`SetInputMode_UIOnlyEx(PlayerController: PlayerController, InWidgetToFocus: Widget, InMouseLockMode: EMouseLockMode)` | Whether keys go to the menus and the game, or only to the menus. The game does its own menus without this, so it is easy to lock the player out. | 1 |
| `DrawLine(Context: PaintContext, PositionA: Vector2D, PositionB: Vector2D, Tint: LinearColor, bAntiAlias: boolean, Thickness: number) -> Context: PaintContext` | Draws a line. Only inside a widget's own `OnPaint`. | 1 |
| `Handled() -> EventReply`<br>`Unhandled() -> EventReply` | The answers a widget gives to a key: it was for me, or let the next one have it. | 4 |

Values: [`EMouseLockMode`](values.md#emouselockmode), [`EventReply`](values.md#eventreply), [`LinearColor`](values.md#linearcolor), [`PaintContext`](values.md#paintcontext), [`SlateBrush`](values.md#slatebrush), [`Vector2D`](values.md#vector2d).

## WidgetLayoutLibrary

Places on the screen, `unreal.widget_layout`. [All its 22 functions](all/UMG.md#widgetlayoutlibrary). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Blueprint/UWidgetLayoutLibrary?application_version=4.27).

| Function | What it does | Used |
| --- | --- | ---: |
| `GetViewportSize() -> Vector2D` | How large the picture really is, in points of the screen. | 5 |
| `GetViewportScale() -> number` | How many points of the screen one point of a menu is: 1.33 for a picture 1440 high. | 3 |
| `ProjectWorldLocationToWidgetPosition(PlayerController: PlayerController, WorldLocation: Vector, bPlayerViewportRelative: boolean) -> boolean, ScreenPosition: Vector2D` | Where in a menu a place of the map is; false when it is behind the camera. For a name above a head. | 5 |
| `SlotAsCanvasSlot(Widget: Widget) -> CanvasPanelSlot`<br>`SlotAsOverlaySlot(Widget: Widget) -> OverlaySlot` | How a widget lies in its panel: the slot, for the functions of `CanvasPanelSlot` or `OverlaySlot`. No object when it lies in another kind of panel. | 222 |

Values: [`Vector`](values.md#vector), [`Vector2D`](values.md#vector2d).

## UserWidget

A window made of widgets. [All its 91 functions](all/UMG.md#userwidget). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Blueprint/UUserWidget?application_version=4.27). It has the functions of [`Widget`](menus.md#widget) too.

### On the screen

| Function | What it does | Used |
| --- | --- | ---: |
| `AddToPlayerScreen(ZOrder: integer) -> boolean`<br>`AddToViewport(ZOrder: integer)` | Shows it over the whole screen. The higher `ZOrder`, the further in front. The game takes the first. | 69 |
| `IsInViewport() -> boolean` | Whether it is on the screen itself, not inside another. | 30 |
| `SetPositionInViewport(Position: Vector2D, bRemoveDPIScale: boolean)`<br>`SetAlignmentInViewport(Alignment: Vector2D)` | Where it is, and which point of it is there: `{ X = 0.5, Y = 0.5 }` is its middle. | 35 |
| `SetColorAndOpacity(InColorAndOpacity: LinearColor)` | Paints all of it over with a colour, and how solid it is. | 1 |
| `Tick(MyGeometry: Geometry, InDeltaTime: number)` | One frame. What the engine calls; a mod only watches it. | 2 |

### Its own movements
A widget can hold animations its makers drew. The game rather uses [sprites](#ssplayerwidget) for this.

| Function | What it does | Used |
| --- | --- | ---: |
| `PlayAnimation(InAnimation: WidgetAnimation, StartAtTime: number, NumLoopsToPlay: integer, PlayMode: EUMGSequencePlayMode, PlaybackSpeed: number, bRestoreState: boolean) -> UMGSequencePlayer` | Plays one. `NumLoopsToPlay` 0 is for ever, `PlayMode` `"Forward"`, `"Reverse"` or `"PingPong"`. | 24 |
| `PauseAnimation(InAnimation: WidgetAnimation) -> number` | Stops it there and gives the second, from which `PlayAnimation` can go on. | 2 |
| `StopAnimation(InAnimation: WidgetAnimation)`<br>`StopAllAnimations()` | Ends one, or all. | 8 |
| `IsAnimationPlaying(InAnimation: WidgetAnimation) -> boolean`<br>`IsPlayingAnimation() -> boolean` | Whether this one plays, or any. | 2 |
| `GetAnimationCurrentTime(InAnimation: WidgetAnimation) -> number` | Where in it, in seconds. | 3 |
| `BindToAnimationFinished(Animation: WidgetAnimation, Delegate: function)` | Tells a function of the game when it ends. A script cannot be that function; look with `IsAnimationPlaying`. | 4 |

Values: [`EUMGSequencePlayMode`](values.md#eumgsequenceplaymode), [`Geometry`](values.md#geometry), [`LinearColor`](values.md#linearcolor), [`Vector2D`](values.md#vector2d).

## Widget

Anything in a menu. [All its 66 functions](all/UMG.md#widget). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/UWidget?application_version=4.27).

### Seen or not

| Function | What it does | Used |
| --- | --- | ---: |
| `SetVisibility(InVisibility: ESlateVisibility)`<br>`GetVisibility() -> ESlateVisibility` | `"Visible"` shown; `"HitTestInvisible"` and `"SelfHitTestInvisible"` shown, but the mouse goes through; `"Hidden"` gone, its room stays empty; `"Collapsed"` gone with its room. Hide things with `"Collapsed"` and show them with `"SelfHitTestInvisible"`, as the game does. | 866 |
| `IsVisible() -> boolean` | Whether it is shown, by that setting. | 96 |
| `SetRenderOpacity(InOpacity: number)`<br>`GetRenderOpacity() -> number` | How solid it is, with all that is in it: 0 to 1. It keeps its room. | 49 |
| `RemoveFromParent()` | Takes it out of its panel or from the screen. | 199 |

### Moved without a new layout
These change only how it is painted, so the things beside it stay.

| Function | What it does | Used |
| --- | --- | ---: |
| `SetRenderTranslation(Translation: Vector2D)` | Moves it, in points of the menu. | 115 |
| `SetRenderScale(Scale: Vector2D)` | Its size: 1 is normal. | 34 |
| `SetRenderTransformAngle(Angle: number)` | Turns it, in degrees. | 39 |
| `SetRenderTransform(InTransform: WidgetTransform)` | All of that at once. | 8 |

### Its size

| Function | What it does | Used |
| --- | --- | ---: |
| `GetDesiredSize() -> Vector2D` | How much room it wants. After a change it is right in the next frame, or after `ForceLayoutPrepass`. | 38 |
| `ForceLayoutPrepass()` | Works that out now. | 41 |
| `GetCachedGeometry() -> Geometry` | Where it was painted last. A script cannot read what it gives: the call ends in an error. | 2 |

### Mouse and keyboard

| Function | What it does | Used |
| --- | --- | ---: |
| `IsHovered() -> boolean` | Whether the mouse is on it. | 1 |
| `SetKeyboardFocus()` | Gives it the keys. | 1 |

Values: [`ESlateVisibility`](values.md#eslatevisibility), [`Geometry`](values.md#geometry), [`Vector2D`](values.md#vector2d), [`WidgetTransform`](values.md#widgettransform).

## PanelWidget

A widget that holds others. [All its 10 functions](all/UMG.md#panelwidget). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/UPanelWidget?application_version=4.27). It has the functions of [`Widget`](menus.md#widget) too.

| Function | What it does | Used |
| --- | --- | ---: |
| `GetAllChildren() -> list of Widget`<br>`GetChildrenCount() -> integer`<br>`GetChildAt(Index: integer) -> Widget` | What is in it: all, how many, or one, counted from 0. | 17 |
| `AddChild(Content: Widget) -> PanelSlot` | Puts a widget into it and gives how it lies there, its slot. | 25 |
| `RemoveChild(Content: Widget) -> boolean`<br>`ClearChildren()` | Takes out one, or all. | 10 |

## CanvasPanel

A panel where each thing has its own place. [What it takes and gives](all/UMG.md#canvaspanel). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/UCanvasPanel?application_version=4.27). It has the functions of [`PanelWidget`](menus.md#panelwidget), [`Widget`](menus.md#widget) too.

| Function | What it does | Used |
| --- | --- | ---: |
| `AddChildToCanvas(Content: Widget) -> CanvasPanelSlot` | Puts a widget into it and gives its slot. | 11 |

## CanvasPanelSlot

How a thing lies in such a panel. [All its 18 functions](all/UMG.md#canvaspanelslot). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/UCanvasPanelSlot?application_version=4.27).

| Function | What it does | Used |
| --- | --- | ---: |
| `SetPosition(InPosition: Vector2D)`<br>`GetPosition() -> Vector2D` | Its place, counted from its anchor. | 144 |
| `SetSize(InSize: Vector2D)`<br>`GetSize() -> Vector2D` | Its size. | 79 |
| `SetAutoSize(InbAutoSize: boolean)` | As large as it wants to be; `SetSize` then does nothing. | 4 |
| `SetAlignment(InAlignment: Vector2D)` | Which point of it lies at the place: `{ X = 0.5, Y = 0.5 }` is its middle. | 10 |
| `SetAnchors(InAnchors: Anchors)`<br>`GetAnchors() -> Anchors` | From where in the panel its place counts: `{ Minimum = { X = 1, Y = 0 }, Maximum = { X = 1, Y = 0 } }` is the top right corner. Two different points stretch it between them. | 13 |
| `SetOffsets(InOffset: Margin)`<br>`GetOffsets() -> Margin` | Place and size in one, as `Left`, `Top`, `Right`, `Bottom`. When it is not stretched, `Right` and `Bottom` are its width and height. | 3 |
| `SetZOrder(InZOrder: integer)` | Which is in front: the higher number. | 13 |

Values: [`Anchors`](values.md#anchors), [`Margin`](values.md#margin), [`Vector2D`](values.md#vector2d).

## Overlay

A panel where things lie over each other. [What it takes and gives](all/UMG.md#overlay). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/UOverlay?application_version=4.27). It has the functions of [`PanelWidget`](menus.md#panelwidget), [`Widget`](menus.md#widget) too.

| Function | What it does | Used |
| --- | --- | ---: |
| `AddChildToOverlay(Content: Widget) -> OverlaySlot` | Puts a widget into it and gives its slot. | 9 |

## OverlaySlot

How a thing lies there. [All its 3 functions](all/UMG.md#overlayslot). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/UOverlaySlot?application_version=4.27).

| Function | What it does | Used |
| --- | --- | ---: |
| `SetPadding(InPadding: Margin)` | How much room stays free around it. | 2 |

Values: [`Margin`](values.md#margin).

## VerticalBox

A panel where things stand below each other. [What it takes and gives](all/UMG.md#verticalbox). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/UVerticalBox?application_version=4.27). It has the functions of [`PanelWidget`](menus.md#panelwidget), [`Widget`](menus.md#widget) too.

| Function | What it does | Used |
| --- | --- | ---: |
| `AddChildToVerticalBox(Content: Widget) -> VerticalBoxSlot` | Puts a widget at its end and gives its slot. | 1 |

## TextBlock

A text. [All its 13 functions](all/UMG.md#textblock). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/UTextBlock?application_version=4.27). It has the functions of [`TextLayoutWidget`](menus.md#textlayoutwidget), [`Widget`](menus.md#widget) too.

| Function | What it does | Used |
| --- | --- | ---: |
| `SetText(InText: text)`<br>`GetText() -> text` | What it says. | 113 |
| `SetColorAndOpacity(InColorAndOpacity: SlateColor)` | Its colour: `{ SpecifiedColor = { R = 1, G = 1, B = 1, A = 1 } }`. | 41 |
| `SetOpacity(InOpacity: number)` | How solid it is. | 1 |
| `SetFont(InFontInfo: SlateFontInfo)` | Its font and size. Take the old one with `unreal.object.get(text, "Font")`, change `Size` and give it back. | 15 |
| `SetShadowOffset(InShadowOffset: Vector2D)` | How far its shadow lies from it. | 1 |

Values: [`SlateColor`](values.md#slatecolor), [`SlateFontInfo`](values.md#slatefontinfo), [`Vector2D`](values.md#vector2d).

## TextLayoutWidget

Any text with lines. [What it takes and gives](all/UMG.md#textlayoutwidget). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/UTextLayoutWidget?application_version=4.27). It has the functions of [`Widget`](menus.md#widget) too.

| Function | What it does | Used |
| --- | --- | ---: |
| `SetJustification(InJustification: ETextJustify)` | `"Left"`, `"Center"` or `"Right"`. | 3 |

Values: [`ETextJustify`](values.md#etextjustify).

## AtRichText

A text with colours and signs in it. [All its 27 functions](all/AtRichTextWidget.md#atrichtext). It has the functions of [`TextLayoutWidget`](menus.md#textlayoutwidget), [`Widget`](menus.md#widget) too.

The game's own kind of text, for sentences with buttons and icons in them. There is no source for it here: what follows is read from the names and from how the game uses them.

| Function | What it does | Used |
| --- | --- | ---: |
| `SetText(InText: text)`<br>`GetText() -> text` | What it says, with its tags. | 16 |
| `SetColorAndOpacity(InColorAndOpacity: SlateColor)`<br>`SetOpacity(InOpacity: number)` | Its colour, and how solid it is. | 8 |
| `SetGrayOutColor(IsGrayOut: boolean)` | Shows it grey, as something that cannot be chosen. | 2 |
| `SetFont(InFontInfo: SlateFontInfo)` | Its font and size. | 3 |
| `SetShadowOffset(InShadowOffset: Vector2D)`<br>`SetShadowColorAndOpacity(InShadowColorAndOpacity: LinearColor)` | Where its shadow is, and its colour. | 1 |
| `SetOffset_TextAndBrushIcon_All(OffsetPos: Vector2D)` | Moves the text and its icons. | 2 |
| `SetInsertImageOffset_All(OffsetPos: Vector2D)` | Moves the icons. | 7 |
| `SetInsertImageColor_All(Color: LinearColor)`<br>`SetInsertImageColor_ContainsTag(InTag: string, InColor: LinearColor)` | The colour of the icons: of all, or of those with this word in their tag. | 7 |
| `GetStrLenExcludingTag() -> integer` | How many letters it has without its tags. | 1 |
| `GetDrawStrLen() -> integer` | How many letters are shown now, while the text is being written out. | 3 |

Values: [`LinearColor`](values.md#linearcolor), [`SlateColor`](values.md#slatecolor), [`SlateFontInfo`](values.md#slatefontinfo), [`Vector2D`](values.md#vector2d).

## Image

A picture. [All its 14 functions](all/UMG.md#image). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/UImage?application_version=4.27). It has the functions of [`Widget`](menus.md#widget) too.

| Function | What it does | Used |
| --- | --- | ---: |
| `SetBrushFromTexture(Texture: Texture2D, bMatchSize: boolean)` | Another picture. `bMatchSize` true takes its size too. | 32 |
| `SetBrushFromMaterial(Material: MaterialInterface)` | A material instead of a picture. | 58 |
| `GetDynamicMaterial() -> MaterialInstanceDynamic` | Its material, made changeable: `SetScalarParameterValue` then moves a bar or changes a glow. | 90 |
| `SetBrush(InBrush: SlateBrush)` | All at once: picture, size and colour. | 3 |
| `SetBrushSize(DesiredSize: Vector2D)` | Its size. | 51 |
| `SetColorAndOpacity(InColorAndOpacity: LinearColor)`<br>`SetOpacity(InOpacity: number)` | The colour it is painted over with, and how solid it is. | 75 |

Values: [`LinearColor`](values.md#linearcolor), [`SlateBrush`](values.md#slatebrush), [`Vector2D`](values.md#vector2d).

## SsPlayerWidget

An animated picture. [All its 46 functions](all/SpriteStudio6.md#ssplayerwidget). It has the functions of [`PanelWidget`](menus.md#panelwidget), [`Widget`](menus.md#widget) too.

Most of what moves in the menus is made with SpriteStudio: bars, frames, icons. Each has animations with names, in packs with names.

| Function | What it does | Used |
| --- | --- | ---: |
| `Play(AnimPackName: name, AnimationName: name, StartFrame: integer, PlayRate: number, LoopCount: integer, bRoundTrip: boolean) -> boolean` | Starts one from a frame. `LoopCount` 0 plays it for ever, 1 once; a `PlayRate` below 0 plays it backwards; `bRoundTrip` true goes there and back. | 404 |
| `PlayByIndex(AnimPackIndex: integer, AnimationIndex: integer, StartFrame: integer, PlayRate: number, LoopCount: integer, bRoundTrip: boolean) -> boolean` | The same by the numbers of pack and animation. | 19 |
| `GetPlayingAnimationName() -> OutAnimPackName: name, OutAnimationName: name`<br>`GetPlayingAnimationIndex() -> OutAnimPackIndex: integer, OutAnimationIndex: integer` | What plays, as two names or two numbers. | 111 |
| `IsPlaying() -> boolean` | Whether it plays. | 31 |
| `Pause()`<br>`Resume() -> boolean` | Stops it where it is, and lets it go on. | 31 |
| `SetPlayFrame(Frame: number)`<br>`GetPlayFrame() -> number` | Which frame it shows. The game sets bars and gauges this way: one frame for each value. | 38 |
| `GetPlayRate() -> number` | How fast it plays. | 1 |
| `UpdatePlayer(DeltaSeconds: number)` | Moves it on by so many seconds. For one that does not do that by itself. | 102 |
| `SetCanSlateTick(bInCanTick: boolean)` | By its name and use, whether it does that by itself. | 41 |
| `SetInstancePartPlayFrame(PartName: name, Frame: number)`<br>`GetInstancePartPlayFrame(PartName: name) -> number` | By name and use, the frame of an animation inside it that one of its parts shows. | 15 |
| `GetPartTransform(PartName: name) -> boolean, OutPosition: Vector2D, OutAngle: number, OutScale: Vector2D` | Whether it has a part with this name, and where that is now, turned how, and how large. | 6 |
| `AddMaterialReplacement(PartName: name, InBaseMaterial: MaterialInterface)` | Paints one of its parts with another material. | 1 |
| `AddMaterialReplacementPerBlendMode(AlphaBlendMode: EAlphaBlendType, ColorBlendMode: EColorBlendType, InBaseMaterial: MaterialInterface)` | The same for all parts that are mixed with the picture in one way. | 11 |
| `RemoveMaterialReplacementAll()` | Takes back what was replaced part by part. | 1 |

Values: [`EAlphaBlendType`](values.md#ealphablendtype), [`EColorBlendType`](values.md#ecolorblendtype), [`Vector2D`](values.md#vector2d).

## Border

A frame around one widget. [All its 11 functions](all/UMG.md#border). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/UBorder?application_version=4.27). It has the functions of [`PanelWidget`](menus.md#panelwidget), [`Widget`](menus.md#widget) too.

| Function | What it does | Used |
| --- | --- | ---: |
| `SetBrushColor(InBrushColor: LinearColor)` | Its own colour. | 2 |
| `SetContentColorAndOpacity(InContentColorAndOpacity: LinearColor)` | The colour of what is in it. | 1 |

Values: [`LinearColor`](values.md#linearcolor).

## BackgroundBlur

A pane that blurs what is behind it. [All its 7 functions](all/UMG.md#backgroundblur). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/UBackgroundBlur?application_version=4.27). It has the functions of [`PanelWidget`](menus.md#panelwidget), [`Widget`](menus.md#widget) too.

| Function | What it does | Used |
| --- | --- | ---: |
| `SetBlurStrength(InStrength: number)` | How much: 0 is not at all. | 1 |

## RetainerBox

A panel that is painted as one picture. [All its 6 functions](all/UMG.md#retainerbox). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/URetainerBox?application_version=4.27). It has the functions of [`PanelWidget`](menus.md#panelwidget), [`Widget`](menus.md#widget) too.

| Function | What it does | Used |
| --- | --- | ---: |
| `GetEffectMaterial() -> MaterialInstanceDynamic`<br>`SetEffectMaterial(EffectMaterial: MaterialInterface)` | The material that picture goes through. | 2 |
| `RequestRender()` | Paints it anew. | 1 |
| `SetRenderingPhase(RenderPhase: integer, TotalPhases: integer)` | Paints it only in each `TotalPhases`-th frame. | 1 |

## ScrollBox

A list that scrolls. [All its 18 functions](all/UMG.md#scrollbox). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/UScrollBox?application_version=4.27). It has the functions of [`PanelWidget`](menus.md#panelwidget), [`Widget`](menus.md#widget) too.

| Function | What it does | Used |
| --- | --- | ---: |
| `SetScrollOffset(NewScrollOffset: number)`<br>`GetScrollOffset() -> number`<br>`GetScrollOffsetOfEnd() -> number` | How far it is scrolled, and how far it can be. | 4 |

## Slider

A slider. [All its 10 functions](all/UMG.md#slider). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/USlider?application_version=4.27). It has the functions of [`Widget`](menus.md#widget) too.

| Function | What it does | Used |
| --- | --- | ---: |
| `SetValue(InValue: number)`<br>`GetValue() -> number` | Where it is, 0 to 1 if its makers left it so. | 14 |

## CheckBox

A box with a tick. [All its 8 functions](all/UMG.md#checkbox). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/UCheckBox?application_version=4.27). It has the functions of [`PanelWidget`](menus.md#panelwidget), [`Widget`](menus.md#widget) too.

| Function | What it does | Used |
| --- | --- | ---: |
| `SetIsChecked(InIsChecked: boolean)` | Whether it has the tick. | 1 |

## EditableTextBox

A line to type in. [All its 11 functions](all/UMG.md#editabletextbox). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/UEditableTextBox?application_version=4.27). It has the functions of [`Widget`](menus.md#widget) too.

| Function | What it does | Used |
| --- | --- | ---: |
| `SetText(InText: text)`<br>`GetText() -> text` | What is in it. | 6 |

## Spacer

Empty room. [What it takes and gives](all/UMG.md#spacer). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/USpacer?application_version=4.27). It has the functions of [`Widget`](menus.md#widget) too.

| Function | What it does | Used |
| --- | --- | ---: |
| `SetSize(InSize: Vector2D)` | How large it is. | 1 |

Values: [`Vector2D`](values.md#vector2d).

## WidgetAnimation

An animation of a widget. [All its 8 functions](all/UMG.md#widgetanimation). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Animation/UWidgetAnimation?application_version=4.27).

| Function | What it does | Used |
| --- | --- | ---: |
| `GetEndTime() -> number` | How long it is, in seconds. | 3 |
