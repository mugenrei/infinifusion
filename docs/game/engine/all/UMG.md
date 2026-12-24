# UMG

Every function of Unreal's module `UMG` in the game, with what it takes and gives. `--` marks those the game's own Blueprints use.

## AsyncTaskDownloadImage

A kind of [`BlueprintAsyncActionBase`](Engine.md#blueprintasyncactionbase). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Blueprint/UAsyncTaskDownloadImage?application_version=4.27).

```lua
DownloadImage(URL: string) -> AsyncTaskDownloadImage
```

## BackgroundBlur

A kind of [`ContentWidget`](UMG.md#contentwidget). [Explained](../menus.md#backgroundblur). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/UBackgroundBlur?application_version=4.27).

```lua
SetApplyAlphaToBlur(bInApplyAlphaToBlur: boolean)
SetBlurRadius(InBlurRadius: integer)
SetBlurStrength(InStrength: number)  --
SetHorizontalAlignment(InHorizontalAlignment: EHorizontalAlignment)
SetLowQualityFallbackBrush(InBrush: SlateBrush)
SetPadding(InPadding: Margin)
SetVerticalAlignment(InVerticalAlignment: EVerticalAlignment)
```

Values: [`EHorizontalAlignment`](../values.md#ehorizontalalignment), [`EVerticalAlignment`](../values.md#everticalalignment), [`Margin`](../values.md#margin), [`SlateBrush`](../values.md#slatebrush).

## BackgroundBlurSlot

A kind of `PanelSlot`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/UBackgroundBlurSlot?application_version=4.27).

```lua
SetHorizontalAlignment(InHorizontalAlignment: EHorizontalAlignment)
SetPadding(InPadding: Margin)
SetVerticalAlignment(InVerticalAlignment: EVerticalAlignment)
```

Values: [`EHorizontalAlignment`](../values.md#ehorizontalalignment), [`EVerticalAlignment`](../values.md#everticalalignment), [`Margin`](../values.md#margin).

## BoolBinding

A kind of `PropertyBinding`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Binding/UBoolBinding?application_version=4.27).

```lua
GetValue() -> boolean
```

## Border

A kind of [`ContentWidget`](UMG.md#contentwidget). [Explained](../menus.md#border). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/UBorder?application_version=4.27).

```lua
GetDynamicMaterial() -> MaterialInstanceDynamic
SetBrush(InBrush: SlateBrush)
SetBrushColor(InBrushColor: LinearColor)  --
SetBrushFromAsset(Asset: SlateBrushAsset)
SetBrushFromMaterial(Material: MaterialInterface)
SetBrushFromTexture(Texture: Texture2D)
SetContentColorAndOpacity(InContentColorAndOpacity: LinearColor)  --
SetDesiredSizeScale(InScale: Vector2D)
SetHorizontalAlignment(InHorizontalAlignment: EHorizontalAlignment)
SetPadding(InPadding: Margin)
SetVerticalAlignment(InVerticalAlignment: EVerticalAlignment)
```

Values: [`EHorizontalAlignment`](../values.md#ehorizontalalignment), [`EVerticalAlignment`](../values.md#everticalalignment), [`LinearColor`](../values.md#linearcolor), [`Margin`](../values.md#margin), [`SlateBrush`](../values.md#slatebrush), [`Vector2D`](../values.md#vector2d).

## BorderSlot

A kind of `PanelSlot`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/UBorderSlot?application_version=4.27).

```lua
SetHorizontalAlignment(InHorizontalAlignment: EHorizontalAlignment)
SetPadding(InPadding: Margin)
SetVerticalAlignment(InVerticalAlignment: EVerticalAlignment)
```

Values: [`EHorizontalAlignment`](../values.md#ehorizontalalignment), [`EVerticalAlignment`](../values.md#everticalalignment), [`Margin`](../values.md#margin).

## BrushBinding

A kind of `PropertyBinding`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Binding/UBrushBinding?application_version=4.27).

```lua
GetValue() -> SlateBrush
```

Values: [`SlateBrush`](../values.md#slatebrush).

## Button

A kind of [`ContentWidget`](UMG.md#contentwidget). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/UButton?application_version=4.27).

```lua
IsPressed() -> boolean
SetBackgroundColor(InBackgroundColor: LinearColor)
SetClickMethod(InClickMethod: EButtonClickMethod)
SetColorAndOpacity(InColorAndOpacity: LinearColor)
SetPressMethod(InPressMethod: EButtonPressMethod)
SetStyle(InStyle: ButtonStyle)
SetTouchMethod(InTouchMethod: EButtonTouchMethod)
```

Values: [`ButtonStyle`](../values.md#buttonstyle), [`EButtonClickMethod`](../values.md#ebuttonclickmethod), [`EButtonPressMethod`](../values.md#ebuttonpressmethod), [`EButtonTouchMethod`](../values.md#ebuttontouchmethod), [`LinearColor`](../values.md#linearcolor).

## ButtonSlot

A kind of `PanelSlot`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/UButtonSlot?application_version=4.27).

```lua
SetHorizontalAlignment(InHorizontalAlignment: EHorizontalAlignment)
SetPadding(InPadding: Margin)
SetVerticalAlignment(InVerticalAlignment: EVerticalAlignment)
```

Values: [`EHorizontalAlignment`](../values.md#ehorizontalalignment), [`EVerticalAlignment`](../values.md#everticalalignment), [`Margin`](../values.md#margin).

## CanvasPanel

A kind of [`PanelWidget`](UMG.md#panelwidget). [Explained](../menus.md#canvaspanel). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/UCanvasPanel?application_version=4.27).

```lua
AddChildToCanvas(Content: Widget) -> CanvasPanelSlot  --
```

## CanvasPanelSlot

A kind of `PanelSlot`. [Explained](../menus.md#canvaspanelslot). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/UCanvasPanelSlot?application_version=4.27).

```lua
GetAlignment() -> Vector2D
GetAnchors() -> Anchors  --
GetAutoSize() -> boolean
GetLayout() -> AnchorData
GetOffsets() -> Margin  --
GetPosition() -> Vector2D  --
GetSize() -> Vector2D  --
GetZOrder() -> integer
SetAlignment(InAlignment: Vector2D)  --
SetAnchors(InAnchors: Anchors)  --
SetAutoSize(InbAutoSize: boolean)  --
SetLayout(InLayoutData: AnchorData)
SetMaximum(InMaximumAnchors: Vector2D)
SetMinimum(InMinimumAnchors: Vector2D)
SetOffsets(InOffset: Margin)  --
SetPosition(InPosition: Vector2D)  --
SetSize(InSize: Vector2D)  --
SetZOrder(InZOrder: integer)  --
```

Values: [`AnchorData`](../values.md#anchordata), [`Anchors`](../values.md#anchors), [`Margin`](../values.md#margin), [`Vector2D`](../values.md#vector2d).

## CheckBox

A kind of [`ContentWidget`](UMG.md#contentwidget). [Explained](../menus.md#checkbox). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/UCheckBox?application_version=4.27).

```lua
GetCheckedState() -> ECheckBoxState
IsChecked() -> boolean
IsPressed() -> boolean
SetCheckedState(InCheckedState: ECheckBoxState)
SetClickMethod(InClickMethod: EButtonClickMethod)
SetIsChecked(InIsChecked: boolean)  --
SetPressMethod(InPressMethod: EButtonPressMethod)
SetTouchMethod(InTouchMethod: EButtonTouchMethod)
```

Values: [`EButtonClickMethod`](../values.md#ebuttonclickmethod), [`EButtonPressMethod`](../values.md#ebuttonpressmethod), [`EButtonTouchMethod`](../values.md#ebuttontouchmethod), [`ECheckBoxState`](../values.md#echeckboxstate).

## CheckedStateBinding

A kind of `PropertyBinding`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Binding/UCheckedStateBinding?application_version=4.27).

```lua
GetValue() -> ECheckBoxState
```

Values: [`ECheckBoxState`](../values.md#echeckboxstate).

## CircularThrobber

A kind of [`Widget`](UMG.md#widget). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/UCircularThrobber?application_version=4.27).

```lua
SetNumberOfPieces(InNumberOfPieces: integer)
SetPeriod(InPeriod: number)
SetRadius(InRadius: number)
```

## ColorBinding

A kind of `PropertyBinding`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Binding/UColorBinding?application_version=4.27).

```lua
GetLinearValue() -> LinearColor
GetSlateValue() -> SlateColor
```

Values: [`LinearColor`](../values.md#linearcolor), [`SlateColor`](../values.md#slatecolor).

## ComboBoxString

A kind of [`Widget`](UMG.md#widget). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/UComboBoxString?application_version=4.27).

```lua
AddOption(option: string)
ClearOptions()
ClearSelection()
FindOptionIndex(option: string) -> integer
GetOptionAtIndex(Index: integer) -> string
GetOptionCount() -> integer
GetSelectedIndex() -> integer
GetSelectedOption() -> string
IsOpen() -> boolean
OnOpeningEvent__DelegateSignature()
OnSelectionChangedEvent__DelegateSignature(SelectedItem: string, SelectionType: ESelectInfo)
RefreshOptions()
RemoveOption(option: string) -> boolean
SetSelectedIndex(Index: integer)
SetSelectedOption(option: string)
```

Values: [`ESelectInfo`](../values.md#eselectinfo).

## ContentWidget

A kind of [`PanelWidget`](UMG.md#panelwidget). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/UContentWidget?application_version=4.27).

```lua
GetContent() -> Widget
GetContentSlot() -> PanelSlot
SetContent(Content: Widget) -> PanelSlot
```

## DragDropOperation

A kind of [`Object`](CoreUObject.md#object). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Blueprint/UDragDropOperation?application_version=4.27).

```lua
DragCancelled(PointerEvent: PointerEvent)
Dragged(PointerEvent: PointerEvent)
Drop(PointerEvent: PointerEvent)
```

Values: [`PointerEvent`](../values.md#pointerevent).

## DynamicEntryBox

A kind of [`DynamicEntryBoxBase`](UMG.md#dynamicentryboxbase). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/UDynamicEntryBox?application_version=4.27).

```lua
BP_CreateEntry() -> UserWidget
BP_CreateEntryOfClass(EntryClass: class of UserWidget) -> UserWidget
RemoveEntry(EntryWidget: UserWidget)
Reset(bDeleteWidgets: boolean)
```

## DynamicEntryBoxBase

A kind of [`Widget`](UMG.md#widget). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/UDynamicEntryBoxBase?application_version=4.27).

```lua
GetAllEntries() -> list of UserWidget
GetNumEntries() -> integer
SetEntrySpacing(InEntrySpacing: Vector2D)
SetRadialSettings(InSettings: RadialBoxSettings)
```

Values: [`RadialBoxSettings`](../values.md#radialboxsettings), [`Vector2D`](../values.md#vector2d).

## EditableText

A kind of [`Widget`](UMG.md#widget). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/UEditableText?application_version=4.27).

```lua
GetText() -> text
OnEditableTextChangedEvent__DelegateSignature(Text: text)
OnEditableTextCommittedEvent__DelegateSignature(Text: text, CommitMethod: ETextCommit)
SetHintText(InHintText: text)
SetIsPassword(InbIsPassword: boolean)
SetIsReadOnly(InbIsReadyOnly: boolean)
SetJustification(InJustification: ETextJustify)
SetText(InText: text)
```

Values: [`ETextCommit`](../values.md#etextcommit), [`ETextJustify`](../values.md#etextjustify).

## EditableTextBox

A kind of [`Widget`](UMG.md#widget). [Explained](../menus.md#editabletextbox). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/UEditableTextBox?application_version=4.27).

```lua
ClearError()
GetText() -> text  --
HasError() -> boolean
OnEditableTextBoxChangedEvent__DelegateSignature(Text: text)
OnEditableTextBoxCommittedEvent__DelegateSignature(Text: text, CommitMethod: ETextCommit)
SetError(InError: text)
SetHintText(InText: text)
SetIsPassword(bIsPassword: boolean)
SetIsReadOnly(bReadOnly: boolean)
SetJustification(InJustification: ETextJustify)
SetText(InText: text)  --
```

Values: [`ETextCommit`](../values.md#etextcommit), [`ETextJustify`](../values.md#etextjustify).

## ExpandableArea

A kind of [`Widget`](UMG.md#widget). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/UExpandableArea?application_version=4.27).

```lua
GetIsExpanded() -> boolean
SetIsExpanded(IsExpanded: boolean)
SetIsExpanded_Animated(IsExpanded: boolean)
```

## FloatBinding

A kind of `PropertyBinding`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Binding/UFloatBinding?application_version=4.27).

```lua
GetValue() -> number
```

## GridPanel

A kind of [`PanelWidget`](UMG.md#panelwidget). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/UGridPanel?application_version=4.27).

```lua
AddChildToGrid(Content: Widget, InRow: integer, InColumn: integer) -> GridSlot
SetColumnFill(ColumnIndex: integer, Coefficient: number)
SetRowFill(ColumnIndex: integer, Coefficient: number)
```

## GridSlot

A kind of `PanelSlot`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/UGridSlot?application_version=4.27).

```lua
SetColumn(InColumn: integer)
SetColumnSpan(InColumnSpan: integer)
SetHorizontalAlignment(InHorizontalAlignment: EHorizontalAlignment)
SetLayer(InLayer: integer)
SetNudge(InNudge: Vector2D)
SetPadding(InPadding: Margin)
SetRow(InRow: integer)
SetRowSpan(InRowSpan: integer)
SetVerticalAlignment(InVerticalAlignment: EVerticalAlignment)
```

Values: [`EHorizontalAlignment`](../values.md#ehorizontalalignment), [`EVerticalAlignment`](../values.md#everticalalignment), [`Margin`](../values.md#margin), [`Vector2D`](../values.md#vector2d).

## HorizontalBox

A kind of [`PanelWidget`](UMG.md#panelwidget). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/UHorizontalBox?application_version=4.27).

```lua
AddChildToHorizontalBox(Content: Widget) -> HorizontalBoxSlot
```

## HorizontalBoxSlot

A kind of `PanelSlot`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/UHorizontalBoxSlot?application_version=4.27).

```lua
SetHorizontalAlignment(InHorizontalAlignment: EHorizontalAlignment)
SetPadding(InPadding: Margin)
SetSize(InSize: SlateChildSize)
SetVerticalAlignment(InVerticalAlignment: EVerticalAlignment)
```

Values: [`EHorizontalAlignment`](../values.md#ehorizontalalignment), [`EVerticalAlignment`](../values.md#everticalalignment), [`Margin`](../values.md#margin), [`SlateChildSize`](../values.md#slatechildsize).

## Image

A kind of [`Widget`](UMG.md#widget). [Explained](../menus.md#image). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/UImage?application_version=4.27).

```lua
GetDynamicMaterial() -> MaterialInstanceDynamic  --
SetBrush(InBrush: SlateBrush)  --
SetBrushFromAsset(Asset: SlateBrushAsset)
SetBrushFromAtlasInterface(AtlasRegion: Interface, bMatchSize: boolean)
SetBrushFromMaterial(Material: MaterialInterface)  --
SetBrushFromSoftMaterial(SoftMaterial: MaterialInterface)
SetBrushFromSoftTexture(SoftTexture: Texture2D, bMatchSize: boolean)
SetBrushFromTexture(Texture: Texture2D, bMatchSize: boolean)  --
SetBrushFromTextureDynamic(Texture: Texture2DDynamic, bMatchSize: boolean)
SetBrushResourceObject(ResourceObject: Object)
SetBrushSize(DesiredSize: Vector2D)  --
SetBrushTintColor(TintColor: SlateColor)
SetColorAndOpacity(InColorAndOpacity: LinearColor)  --
SetOpacity(InOpacity: number)  --
```

Values: [`LinearColor`](../values.md#linearcolor), [`SlateBrush`](../values.md#slatebrush), [`SlateColor`](../values.md#slatecolor), [`Vector2D`](../values.md#vector2d).

## InputKeySelector

A kind of [`Widget`](UMG.md#widget). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/UInputKeySelector?application_version=4.27).

```lua
GetIsSelectingKey() -> boolean
OnIsSelectingKeyChanged__DelegateSignature()
OnKeySelected__DelegateSignature(SelectedKey: InputChord)
SetAllowGamepadKeys(bInAllowGamepadKeys: boolean)
SetAllowModifierKeys(bInAllowModifierKeys: boolean)
SetEscapeKeys(InKeys: list of Key)
SetKeySelectionText(InKeySelectionText: text)
SetNoKeySpecifiedText(InNoKeySpecifiedText: text)
SetSelectedKey(InSelectedKey: InputChord)
SetTextBlockVisibility(InVisibility: ESlateVisibility)
```

Values: [`ESlateVisibility`](../values.md#eslatevisibility), [`InputChord`](../values.md#inputchord), [`Key`](../values.md#key).

## Int32Binding

A kind of `PropertyBinding`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Binding/UInt32Binding?application_version=4.27).

```lua
GetValue() -> integer
```

## InvalidationBox

A kind of [`ContentWidget`](UMG.md#contentwidget). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/UInvalidationBox?application_version=4.27).

```lua
GetCanCache() -> boolean
InvalidateCache()
SetCanCache(CanCache: boolean)
```

## ListView

A kind of [`ListViewBase`](UMG.md#listviewbase). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/UListView?application_version=4.27).

```lua
AddItem(Item: Object)
BP_CancelScrollIntoView()
BP_ClearSelection()
BP_GetNumItemsSelected() -> integer
BP_GetSelectedItem() -> Object
BP_GetSelectedItems() -> boolean, Items: list of Object
BP_IsItemVisible(Item: Object) -> boolean
BP_NavigateToItem(Item: Object)
BP_ScrollItemIntoView(Item: Object)
BP_SetItemSelection(Item: Object, bSelected: boolean)
BP_SetListItems(InListItems: list of Object)
BP_SetSelectedItem(Item: Object)
ClearListItems()
GetIndexForItem(Item: Object) -> integer
GetItemAt(Index: integer) -> Object
GetListItems() -> list of Object
GetNumItems() -> integer
IsRefreshPending() -> boolean
NavigateToIndex(Index: integer)
RemoveItem(Item: Object)
ScrollIndexIntoView(Index: integer)
SetSelectedIndex(Index: integer)
SetSelectionMode(SelectionMode: ESelectionMode)
```

Values: [`ESelectionMode`](../values.md#eselectionmode).

## ListViewBase

A kind of [`Widget`](UMG.md#widget). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/UListViewBase?application_version=4.27).

```lua
GetDisplayedEntryWidgets() -> list of UserWidget
RegenerateAllEntries()
RequestRefresh()
ScrollToBottom()
ScrollToTop()
SetScrollbarVisibility(InVisibility: ESlateVisibility)
SetScrollOffset(InScrollOffset: number)
SetWheelScrollMultiplier(NewWheelScrollMultiplier: number)
```

Values: [`ESlateVisibility`](../values.md#eslatevisibility).

## MenuAnchor

A kind of [`ContentWidget`](UMG.md#contentwidget). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/UMenuAnchor?application_version=4.27).

```lua
Close()
FitInWindow(bFit: boolean)
GetMenuPosition() -> Vector2D
GetUserWidget__DelegateSignature() -> UserWidget
HasOpenSubMenus() -> boolean
IsOpen() -> boolean
Open(bFocusMenu: boolean)
SetPlacement(InPlacement: EMenuPlacement)
ShouldOpenDueToClick() -> boolean
ToggleOpen(bFocusOnOpen: boolean)
```

Values: [`EMenuPlacement`](../values.md#emenuplacement), [`Vector2D`](../values.md#vector2d).

## MouseCursorBinding

A kind of `PropertyBinding`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Binding/UMouseCursorBinding?application_version=4.27).

```lua
GetValue() -> EMouseCursor
```

Values: [`EMouseCursor`](../values.md#emousecursor).

## MultiLineEditableText

A kind of [`TextLayoutWidget`](UMG.md#textlayoutwidget). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/UMultiLineEditableText?application_version=4.27).

```lua
GetHintText() -> text
GetText() -> text
OnMultiLineEditableTextChangedEvent__DelegateSignature(Text: text)
OnMultiLineEditableTextCommittedEvent__DelegateSignature(Text: text, CommitMethod: ETextCommit)
SetHintText(InHintText: text)
SetIsReadOnly(bReadOnly: boolean)
SetText(InText: text)
SetWidgetStyle(InWidgetStyle: TextBlockStyle)
```

Values: [`ETextCommit`](../values.md#etextcommit), [`TextBlockStyle`](../values.md#textblockstyle).

## MultiLineEditableTextBox

A kind of [`TextLayoutWidget`](UMG.md#textlayoutwidget). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/UMultiLineEditableTextBox?application_version=4.27).

```lua
GetHintText() -> text
GetText() -> text
OnMultiLineEditableTextBoxChangedEvent__DelegateSignature(Text: text)
OnMultiLineEditableTextBoxCommittedEvent__DelegateSignature(Text: text, CommitMethod: ETextCommit)
SetError(InError: text)
SetHintText(InHintText: text)
SetIsReadOnly(bReadOnly: boolean)
SetText(InText: text)
SetTextStyle(InTextStyle: TextBlockStyle)
```

Values: [`ETextCommit`](../values.md#etextcommit), [`TextBlockStyle`](../values.md#textblockstyle).

## Overlay

A kind of [`PanelWidget`](UMG.md#panelwidget). [Explained](../menus.md#overlay). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/UOverlay?application_version=4.27).

```lua
AddChildToOverlay(Content: Widget) -> OverlaySlot  --
```

## OverlaySlot

A kind of `PanelSlot`. [Explained](../menus.md#overlayslot). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/UOverlaySlot?application_version=4.27).

```lua
SetHorizontalAlignment(InHorizontalAlignment: EHorizontalAlignment)
SetPadding(InPadding: Margin)  --
SetVerticalAlignment(InVerticalAlignment: EVerticalAlignment)
```

Values: [`EHorizontalAlignment`](../values.md#ehorizontalalignment), [`EVerticalAlignment`](../values.md#everticalalignment), [`Margin`](../values.md#margin).

## PanelWidget

A kind of [`Widget`](UMG.md#widget). [Explained](../menus.md#panelwidget). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/UPanelWidget?application_version=4.27).

```lua
AddChild(Content: Widget) -> PanelSlot  --
ClearChildren()  --
GetAllChildren() -> list of Widget  --
GetChildAt(Index: integer) -> Widget  --
GetChildIndex(Content: Widget) -> integer
GetChildrenCount() -> integer  --
HasAnyChildren() -> boolean
HasChild(Content: Widget) -> boolean
RemoveChild(Content: Widget) -> boolean  --
RemoveChildAt(Index: integer) -> boolean
```

## ProgressBar

A kind of [`Widget`](UMG.md#widget). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/UProgressBar?application_version=4.27).

```lua
SetFillColorAndOpacity(InColor: LinearColor)
SetIsMarquee(InbIsMarquee: boolean)
SetPercent(InPercent: number)
```

Values: [`LinearColor`](../values.md#linearcolor).

## RetainerBox

A kind of [`ContentWidget`](UMG.md#contentwidget). [Explained](../menus.md#retainerbox). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/URetainerBox?application_version=4.27).

```lua
GetEffectMaterial() -> MaterialInstanceDynamic  --
RequestRender()  --
SetEffectMaterial(EffectMaterial: MaterialInterface)  --
SetRenderingPhase(RenderPhase: integer, TotalPhases: integer)  --
SetRetainRendering(bInRetainRendering: boolean)
SetTextureParameter(TextureParameter: name)
```

## RichTextBlock

A kind of [`TextLayoutWidget`](UMG.md#textlayoutwidget). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/URichTextBlock?application_version=4.27).

```lua
ClearAllDefaultStyleOverrides()
GetDecoratorByClass(DecoratorClass: class of RichTextBlockDecorator) -> RichTextBlockDecorator
GetText() -> text
SetAutoWrapText(InAutoTextWrap: boolean)
SetDefaultColorAndOpacity(InColorAndOpacity: SlateColor)
SetDefaultFont(InFontInfo: SlateFontInfo)
SetDefaultShadowColorAndOpacity(InShadowColorAndOpacity: LinearColor)
SetDefaultShadowOffset(InShadowOffset: Vector2D)
SetDefaultStrikeBrush() -> InStrikeBrush: SlateBrush
SetDefaultTextStyle(InDefaultTextStyle: TextBlockStyle)
SetMinDesiredWidth(InMinDesiredWidth: number)
SetText(InText: text)
SetTextStyleSet(NewTextStyleSet: DataTable)
SetTextTransformPolicy(InTransformPolicy: ETextTransformPolicy)
```

Values: [`ETextTransformPolicy`](../values.md#etexttransformpolicy), [`LinearColor`](../values.md#linearcolor), [`SlateBrush`](../values.md#slatebrush), [`SlateColor`](../values.md#slatecolor), [`SlateFontInfo`](../values.md#slatefontinfo), [`TextBlockStyle`](../values.md#textblockstyle), [`Vector2D`](../values.md#vector2d).

## SafeZone

A kind of [`ContentWidget`](UMG.md#contentwidget). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/USafeZone?application_version=4.27).

```lua
SetSidesToPad(InPadLeft: boolean, InPadRight: boolean, InPadTop: boolean, InPadBottom: boolean)
```

## ScaleBox

A kind of [`ContentWidget`](UMG.md#contentwidget). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/UScaleBox?application_version=4.27).

```lua
SetIgnoreInheritedScale(bInIgnoreInheritedScale: boolean)
SetStretch(InStretch: EStretch)
SetStretchDirection(InStretchDirection: EStretchDirection)
SetUserSpecifiedScale(InUserSpecifiedScale: number)
```

Values: [`EStretch`](../values.md#estretch), [`EStretchDirection`](../values.md#estretchdirection).

## ScaleBoxSlot

A kind of `PanelSlot`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/UScaleBoxSlot?application_version=4.27).

```lua
SetHorizontalAlignment(InHorizontalAlignment: EHorizontalAlignment)
SetPadding(InPadding: Margin)
SetVerticalAlignment(InVerticalAlignment: EVerticalAlignment)
```

Values: [`EHorizontalAlignment`](../values.md#ehorizontalalignment), [`EVerticalAlignment`](../values.md#everticalalignment), [`Margin`](../values.md#margin).

## ScrollBar

A kind of [`Widget`](UMG.md#widget). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/UScrollBar?application_version=4.27).

```lua
SetState(InOffsetFraction: number, InThumbSizeFraction: number)
```

## ScrollBox

A kind of [`PanelWidget`](UMG.md#panelwidget). [Explained](../menus.md#scrollbox). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/UScrollBox?application_version=4.27).

```lua
EndInertialScrolling()
GetScrollOffset() -> number  --
GetScrollOffsetOfEnd() -> number  --
GetViewOffsetFraction() -> number
ScrollToEnd()
ScrollToStart()
ScrollWidgetIntoView(WidgetToFind: Widget, AnimateScroll: boolean, ScrollDestination: EDescendantScrollDestination, Padding: number)
SetAllowOverscroll(NewAllowOverscroll: boolean)
SetAlwaysShowScrollbar(NewAlwaysShowScrollbar: boolean)
SetAnimateWheelScrolling(bShouldAnimateWheelScrolling: boolean)
SetConsumeMouseWheel(NewConsumeMouseWheel: EConsumeMouseWheel)
SetOrientation(NewOrientation: EOrientation)
SetScrollbarPadding(NewScrollbarPadding: Margin)
SetScrollbarThickness(NewScrollbarThickness: Vector2D)
SetScrollbarVisibility(NewScrollBarVisibility: ESlateVisibility)
SetScrollOffset(NewScrollOffset: number)  --
SetScrollWhenFocusChanges(NewScrollWhenFocusChanges: EScrollWhenFocusChanges)
SetWheelScrollMultiplier(NewWheelScrollMultiplier: number)
```

Values: [`EConsumeMouseWheel`](../values.md#econsumemousewheel), [`EDescendantScrollDestination`](../values.md#edescendantscrolldestination), [`EOrientation`](../values.md#eorientation), [`EScrollWhenFocusChanges`](../values.md#escrollwhenfocuschanges), [`ESlateVisibility`](../values.md#eslatevisibility), [`Margin`](../values.md#margin), [`Vector2D`](../values.md#vector2d).

## ScrollBoxSlot

A kind of `PanelSlot`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/UScrollBoxSlot?application_version=4.27).

```lua
SetHorizontalAlignment(InHorizontalAlignment: EHorizontalAlignment)
SetPadding(InPadding: Margin)
SetVerticalAlignment(InVerticalAlignment: EVerticalAlignment)
```

Values: [`EHorizontalAlignment`](../values.md#ehorizontalalignment), [`EVerticalAlignment`](../values.md#everticalalignment), [`Margin`](../values.md#margin).

## SizeBox

A kind of [`ContentWidget`](UMG.md#contentwidget). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/USizeBox?application_version=4.27).

```lua
ClearHeightOverride()
ClearMaxAspectRatio()
ClearMaxDesiredHeight()
ClearMaxDesiredWidth()
ClearMinAspectRatio()
ClearMinDesiredHeight()
ClearMinDesiredWidth()
ClearWidthOverride()
SetHeightOverride(InHeightOverride: number)
SetMaxAspectRatio(InMaxAspectRatio: number)
SetMaxDesiredHeight(InMaxDesiredHeight: number)
SetMaxDesiredWidth(InMaxDesiredWidth: number)
SetMinAspectRatio(InMinAspectRatio: number)
SetMinDesiredHeight(InMinDesiredHeight: number)
SetMinDesiredWidth(InMinDesiredWidth: number)
SetWidthOverride(InWidthOverride: number)
```

## SizeBoxSlot

A kind of `PanelSlot`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/USizeBoxSlot?application_version=4.27).

```lua
SetHorizontalAlignment(InHorizontalAlignment: EHorizontalAlignment)
SetPadding(InPadding: Margin)
SetVerticalAlignment(InVerticalAlignment: EVerticalAlignment)
```

Values: [`EHorizontalAlignment`](../values.md#ehorizontalalignment), [`EVerticalAlignment`](../values.md#everticalalignment), [`Margin`](../values.md#margin).

## SlateBlueprintLibrary

A kind of `BlueprintFunctionLibrary`. `unreal.slate`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Blueprint/USlateBlueprintLibrary?application_version=4.27).

```lua
AbsoluteToLocal(Geometry: Geometry, AbsoluteCoordinate: Vector2D) -> Vector2D
AbsoluteToViewport(AbsoluteDesktopCoordinate: Vector2D) -> PixelPosition: Vector2D, ViewportPosition: Vector2D
EqualEqual_SlateBrush(A: SlateBrush, B: SlateBrush) -> boolean
GetAbsoluteSize(Geometry: Geometry) -> Vector2D
GetLocalSize(Geometry: Geometry) -> Vector2D
GetLocalTopLeft(Geometry: Geometry) -> Vector2D
IsUnderLocation(Geometry: Geometry, AbsoluteCoordinate: Vector2D) -> boolean
LocalToAbsolute(Geometry: Geometry, LocalCoordinate: Vector2D) -> Vector2D
LocalToViewport(Geometry: Geometry, LocalCoordinate: Vector2D) -> PixelPosition: Vector2D, ViewportPosition: Vector2D
ScreenToViewport(ScreenPosition: Vector2D) -> ViewportPosition: Vector2D
ScreenToWidgetAbsolute(ScreenPosition: Vector2D, bIncludeWindowPosition: boolean) -> AbsoluteCoordinate: Vector2D
ScreenToWidgetLocal(Geometry: Geometry, ScreenPosition: Vector2D, bIncludeWindowPosition: boolean) -> LocalCoordinate: Vector2D
TransformScalarAbsoluteToLocal(Geometry: Geometry, AbsoluteScalar: number) -> number
TransformScalarLocalToAbsolute(Geometry: Geometry, LocalScalar: number) -> number
TransformVectorAbsoluteToLocal(Geometry: Geometry, AbsoluteVector: Vector2D) -> Vector2D
TransformVectorLocalToAbsolute(Geometry: Geometry, LocalVector: Vector2D) -> Vector2D
```

Values: [`Geometry`](../values.md#geometry), [`SlateBrush`](../values.md#slatebrush), [`Vector2D`](../values.md#vector2d).

## Slider

A kind of [`Widget`](UMG.md#widget). [Explained](../menus.md#slider). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/USlider?application_version=4.27).

```lua
GetNormalizedValue() -> number
GetValue() -> number  --
SetIndentHandle(InValue: boolean)
SetLocked(InValue: boolean)
SetMaxValue(InValue: number)
SetMinValue(InValue: number)
SetSliderBarColor(InValue: LinearColor)
SetSliderHandleColor(InValue: LinearColor)
SetStepSize(InValue: number)
SetValue(InValue: number)  --
```

Values: [`LinearColor`](../values.md#linearcolor).

## Spacer

A kind of [`Widget`](UMG.md#widget). [Explained](../menus.md#spacer). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/USpacer?application_version=4.27).

```lua
SetSize(InSize: Vector2D)  --
```

Values: [`Vector2D`](../values.md#vector2d).

## SpinBox

A kind of [`Widget`](UMG.md#widget). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/USpinBox?application_version=4.27).

```lua
ClearMaxSliderValue()
ClearMaxValue()
ClearMinSliderValue()
ClearMinValue()
GetAlwaysUsesDeltaSnap() -> boolean
GetDelta() -> number
GetMaxFractionalDigits() -> integer
GetMaxSliderValue() -> number
GetMaxValue() -> number
GetMinFractionalDigits() -> integer
GetMinSliderValue() -> number
GetMinValue() -> number
GetValue() -> number
OnSpinBoxBeginSliderMovement__DelegateSignature()
OnSpinBoxValueChangedEvent__DelegateSignature(InValue: number)
OnSpinBoxValueCommittedEvent__DelegateSignature(InValue: number, CommitMethod: ETextCommit)
SetAlwaysUsesDeltaSnap(bNewValue: boolean)
SetDelta(NewValue: number)
SetForegroundColor(InForegroundColor: SlateColor)
SetMaxFractionalDigits(NewValue: integer)
SetMaxSliderValue(NewValue: number)
SetMaxValue(NewValue: number)
SetMinFractionalDigits(NewValue: integer)
SetMinSliderValue(NewValue: number)
SetMinValue(NewValue: number)
SetValue(NewValue: number)
```

Values: [`ETextCommit`](../values.md#etextcommit), [`SlateColor`](../values.md#slatecolor).

## TextBinding

A kind of `PropertyBinding`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Binding/UTextBinding?application_version=4.27).

```lua
GetStringValue() -> string
GetTextValue() -> text
```

## TextBlock

A kind of [`TextLayoutWidget`](UMG.md#textlayoutwidget). [Explained](../menus.md#textblock). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/UTextBlock?application_version=4.27).

```lua
GetDynamicFontMaterial() -> MaterialInstanceDynamic
GetDynamicOutlineMaterial() -> MaterialInstanceDynamic
GetText() -> text  --
SetAutoWrapText(InAutoTextWrap: boolean)
SetColorAndOpacity(InColorAndOpacity: SlateColor)  --
SetFont(InFontInfo: SlateFontInfo)  --
SetMinDesiredWidth(InMinDesiredWidth: number)
SetOpacity(InOpacity: number)  --
SetShadowColorAndOpacity(InShadowColorAndOpacity: LinearColor)
SetShadowOffset(InShadowOffset: Vector2D)  --
SetStrikeBrush(InStrikeBrush: SlateBrush)
SetText(InText: text)  --
SetTextTransformPolicy(InTransformPolicy: ETextTransformPolicy)
```

Values: [`ETextTransformPolicy`](../values.md#etexttransformpolicy), [`LinearColor`](../values.md#linearcolor), [`SlateBrush`](../values.md#slatebrush), [`SlateColor`](../values.md#slatecolor), [`SlateFontInfo`](../values.md#slatefontinfo), [`Vector2D`](../values.md#vector2d).

## TextLayoutWidget

A kind of [`Widget`](UMG.md#widget). [Explained](../menus.md#textlayoutwidget). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/UTextLayoutWidget?application_version=4.27).

```lua
SetJustification(InJustification: ETextJustify)  --
```

Values: [`ETextJustify`](../values.md#etextjustify).

## Throbber

A kind of [`Widget`](UMG.md#widget). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/UThrobber?application_version=4.27).

```lua
SetAnimateHorizontally(bInAnimateHorizontally: boolean)
SetAnimateOpacity(bInAnimateOpacity: boolean)
SetAnimateVertically(bInAnimateVertically: boolean)
SetNumberOfPieces(InNumberOfPieces: integer)
```

## TileView

A kind of [`ListView`](UMG.md#listview). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/UTileView?application_version=4.27).

```lua
GetEntryHeight() -> number
GetEntryWidth() -> number
SetEntryHeight(NewHeight: number)
SetEntryWidth(NewWidth: number)
```

## TreeView

A kind of [`ListView`](UMG.md#listview). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/UTreeView?application_version=4.27).

```lua
CollapseAll()
ExpandAll()
SetItemExpansion(Item: Object, bExpandItem: boolean)
```

## UMGSequencePlayer

A kind of [`Object`](CoreUObject.md#object). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Animation/UUMGSequencePlayer?application_version=4.27).

```lua
GetUserTag() -> name
SetUserTag(InUserTag: name)
```

## UniformGridPanel

A kind of [`PanelWidget`](UMG.md#panelwidget). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/UUniformGridPanel?application_version=4.27).

```lua
AddChildToUniformGrid(Content: Widget, InRow: integer, InColumn: integer) -> UniformGridSlot
SetMinDesiredSlotHeight(InMinDesiredSlotHeight: number)
SetMinDesiredSlotWidth(InMinDesiredSlotWidth: number)
SetSlotPadding(InSlotPadding: Margin)
```

Values: [`Margin`](../values.md#margin).

## UniformGridSlot

A kind of `PanelSlot`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/UUniformGridSlot?application_version=4.27).

```lua
SetColumn(InColumn: integer)
SetHorizontalAlignment(InHorizontalAlignment: EHorizontalAlignment)
SetRow(InRow: integer)
SetVerticalAlignment(InVerticalAlignment: EVerticalAlignment)
```

Values: [`EHorizontalAlignment`](../values.md#ehorizontalalignment), [`EVerticalAlignment`](../values.md#everticalalignment).

## UserListEntry

A kind of `Interface`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Blueprint/UUserListEntry?application_version=4.27).

```lua
BP_OnEntryReleased()
BP_OnItemExpansionChanged(bIsExpanded: boolean)
BP_OnItemSelectionChanged(bIsSelected: boolean)
```

## UserListEntryLibrary

A kind of `BlueprintFunctionLibrary`. `unreal.user_list_entry`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Blueprint/UUserListEntryLibrary?application_version=4.27).

```lua
GetOwningListView(UserListEntry: Interface) -> ListViewBase
IsListItemExpanded(UserListEntry: Interface) -> boolean
IsListItemSelected(UserListEntry: Interface) -> boolean
```

## UserObjectListEntry

A kind of [`UserListEntry`](UMG.md#userlistentry). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Blueprint/UUserObjectListEntry?application_version=4.27).

```lua
OnListItemObjectSet(ListItemObject: Object)
```

## UserObjectListEntryLibrary

A kind of `BlueprintFunctionLibrary`. `unreal.user_object_list_entry`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Blueprint/UUserObjectListEntryLibrary?application_version=4.27).

```lua
GetListItemObject(UserObjectListEntry: Interface) -> Object
```

## UserWidget

A kind of [`Widget`](UMG.md#widget). [Explained](../menus.md#userwidget). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Blueprint/UUserWidget?application_version=4.27).

```lua
AddToPlayerScreen(ZOrder: integer) -> boolean  --
AddToViewport(ZOrder: integer)  --
BindToAnimationEvent(Animation: WidgetAnimation, Delegate: function, AnimationEvent: EWidgetAnimationEvent, UserTag: name)
BindToAnimationFinished(Animation: WidgetAnimation, Delegate: function)  --
BindToAnimationStarted(Animation: WidgetAnimation, Delegate: function)
CancelLatentActions()
Construct()
Destruct()
FlushAnimations()
GetAlignmentInViewport() -> Vector2D
GetAnchorsInViewport() -> Anchors
GetAnimationCurrentTime(InAnimation: WidgetAnimation) -> number  --
GetIsVisible() -> boolean
GetOwningPlayerCameraManager() -> PlayerCameraManager
GetOwningPlayerPawn() -> Pawn
IsAnimationPlaying(InAnimation: WidgetAnimation) -> boolean  --
IsAnimationPlayingForward(InAnimation: WidgetAnimation) -> boolean
IsAnyAnimationPlaying() -> boolean
IsInteractable() -> boolean
IsInViewport() -> boolean  --
IsListeningForInputAction(ActionName: name) -> boolean
IsPlayingAnimation() -> boolean  --
ListenForInputAction(ActionName: name, EventType: EInputEvent, bConsume: boolean, Callback: function)
OnAddedToFocusPath(InFocusEvent: FocusEvent)
OnAnalogValueChanged(MyGeometry: Geometry, InAnalogInputEvent: AnalogInputEvent) -> EventReply
OnAnimationFinished(Animation: WidgetAnimation)
OnAnimationStarted(Animation: WidgetAnimation)
OnDragCancelled(PointerEvent: PointerEvent, Operation: DragDropOperation)
OnDragDetected(MyGeometry: Geometry, PointerEvent: PointerEvent) -> Operation: DragDropOperation
OnDragEnter(MyGeometry: Geometry, PointerEvent: PointerEvent, Operation: DragDropOperation)
OnDragLeave(PointerEvent: PointerEvent, Operation: DragDropOperation)
OnDragOver(MyGeometry: Geometry, PointerEvent: PointerEvent, Operation: DragDropOperation) -> boolean
OnDrop(MyGeometry: Geometry, PointerEvent: PointerEvent, Operation: DragDropOperation) -> boolean
OnFocusLost(InFocusEvent: FocusEvent)
OnFocusReceived(MyGeometry: Geometry, InFocusEvent: FocusEvent) -> EventReply
OnInitialized()
OnKeyChar(MyGeometry: Geometry, InCharacterEvent: CharacterEvent) -> EventReply
OnKeyDown(MyGeometry: Geometry, InKeyEvent: KeyEvent) -> EventReply
OnKeyUp(MyGeometry: Geometry, InKeyEvent: KeyEvent) -> EventReply
OnMotionDetected(MyGeometry: Geometry, InMotionEvent: MotionEvent) -> EventReply
OnMouseButtonDoubleClick(InMyGeometry: Geometry, InMouseEvent: PointerEvent) -> EventReply
OnMouseButtonDown(MyGeometry: Geometry, MouseEvent: PointerEvent) -> EventReply
OnMouseButtonUp(MyGeometry: Geometry, MouseEvent: PointerEvent) -> EventReply
OnMouseCaptureLost()
OnMouseEnter(MyGeometry: Geometry, MouseEvent: PointerEvent)
OnMouseLeave(MouseEvent: PointerEvent)
OnMouseMove(MyGeometry: Geometry, MouseEvent: PointerEvent) -> EventReply
OnMouseWheel(MyGeometry: Geometry, MouseEvent: PointerEvent) -> EventReply
OnPaint(Context: PaintContext) -> Context: PaintContext
OnPreviewKeyDown(MyGeometry: Geometry, InKeyEvent: KeyEvent) -> EventReply
OnPreviewMouseButtonDown(MyGeometry: Geometry, MouseEvent: PointerEvent) -> EventReply
OnRemovedFromFocusPath(InFocusEvent: FocusEvent)
OnTouchEnded(MyGeometry: Geometry, InTouchEvent: PointerEvent) -> EventReply
OnTouchForceChanged(MyGeometry: Geometry, InTouchEvent: PointerEvent) -> EventReply
OnTouchGesture(MyGeometry: Geometry, GestureEvent: PointerEvent) -> EventReply
OnTouchMoved(MyGeometry: Geometry, InTouchEvent: PointerEvent) -> EventReply
OnTouchStarted(MyGeometry: Geometry, InTouchEvent: PointerEvent) -> EventReply
PauseAnimation(InAnimation: WidgetAnimation) -> number  --
PlayAnimation(InAnimation: WidgetAnimation, StartAtTime: number, NumLoopsToPlay: integer, PlayMode: EUMGSequencePlayMode, PlaybackSpeed: number, bRestoreState: boolean) -> UMGSequencePlayer  --
PlayAnimationForward(InAnimation: WidgetAnimation, PlaybackSpeed: number, bRestoreState: boolean) -> UMGSequencePlayer
PlayAnimationReverse(InAnimation: WidgetAnimation, PlaybackSpeed: number, bRestoreState: boolean) -> UMGSequencePlayer
PlayAnimationTimeRange(InAnimation: WidgetAnimation, StartAtTime: number, EndAtTime: number, NumLoopsToPlay: integer, PlayMode: EUMGSequencePlayMode, PlaybackSpeed: number, bRestoreState: boolean) -> UMGSequencePlayer
PlaySound(SoundToPlay: SoundBase)
PreConstruct(IsDesignTime: boolean)
RegisterInputComponent()
RemoveFromViewport()
ReverseAnimation(InAnimation: WidgetAnimation)
SetAlignmentInViewport(Alignment: Vector2D)  --
SetAnchorsInViewport(Anchors: Anchors)
SetAnimationCurrentTime(InAnimation: WidgetAnimation, InTime: number)
SetColorAndOpacity(InColorAndOpacity: LinearColor)  --
SetDesiredSizeInViewport(Size: Vector2D)
SetForegroundColor(InForegroundColor: SlateColor)
SetInputActionBlocking(bShouldBlock: boolean)
SetInputActionPriority(NewPriority: integer)
SetNumLoopsToPlay(InAnimation: WidgetAnimation, NumLoopsToPlay: integer)
SetOwningPlayer(LocalPlayerController: PlayerController)
SetPadding(InPadding: Margin)
SetPlaybackSpeed(InAnimation: WidgetAnimation, PlaybackSpeed: number)
SetPositionInViewport(Position: Vector2D, bRemoveDPIScale: boolean)  --
StopAllAnimations()  --
StopAnimation(InAnimation: WidgetAnimation)  --
StopAnimationsAndLatentActions()
StopListeningForAllInputActions()
StopListeningForInputAction(ActionName: name, EventType: EInputEvent)
Tick(MyGeometry: Geometry, InDeltaTime: number)  --
UnbindAllFromAnimationFinished(Animation: WidgetAnimation)
UnbindAllFromAnimationStarted(Animation: WidgetAnimation)
UnbindFromAnimationFinished(Animation: WidgetAnimation, Delegate: function)
UnbindFromAnimationStarted(Animation: WidgetAnimation, Delegate: function)
UnregisterInputComponent()
```

Values: [`AnalogInputEvent`](../values.md#analoginputevent), [`Anchors`](../values.md#anchors), [`CharacterEvent`](../values.md#characterevent), [`EInputEvent`](../values.md#einputevent), [`EUMGSequencePlayMode`](../values.md#eumgsequenceplaymode), [`EWidgetAnimationEvent`](../values.md#ewidgetanimationevent), [`EventReply`](../values.md#eventreply), [`FocusEvent`](../values.md#focusevent), [`Geometry`](../values.md#geometry), [`KeyEvent`](../values.md#keyevent), [`LinearColor`](../values.md#linearcolor), [`Margin`](../values.md#margin), [`MotionEvent`](../values.md#motionevent), [`PaintContext`](../values.md#paintcontext), [`PointerEvent`](../values.md#pointerevent), [`SlateColor`](../values.md#slatecolor), [`Vector2D`](../values.md#vector2d).

## VerticalBox

A kind of [`PanelWidget`](UMG.md#panelwidget). [Explained](../menus.md#verticalbox). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/UVerticalBox?application_version=4.27).

```lua
AddChildToVerticalBox(Content: Widget) -> VerticalBoxSlot  --
```

## VerticalBoxSlot

A kind of `PanelSlot`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/UVerticalBoxSlot?application_version=4.27).

```lua
SetHorizontalAlignment(InHorizontalAlignment: EHorizontalAlignment)
SetPadding(InPadding: Margin)
SetSize(InSize: SlateChildSize)
SetVerticalAlignment(InVerticalAlignment: EVerticalAlignment)
```

Values: [`EHorizontalAlignment`](../values.md#ehorizontalalignment), [`EVerticalAlignment`](../values.md#everticalalignment), [`Margin`](../values.md#margin), [`SlateChildSize`](../values.md#slatechildsize).

## Viewport

A kind of [`ContentWidget`](UMG.md#contentwidget). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/UViewport?application_version=4.27).

```lua
GetViewLocation() -> Vector
GetViewportWorld() -> World
GetViewRotation() -> Rotator
SetViewLocation(Location: Vector)
SetViewRotation(Rotation: Rotator)
Spawn(ActorClass: class of Actor) -> Actor
```

Values: [`Rotator`](../values.md#rotator), [`Vector`](../values.md#vector).

## VisibilityBinding

A kind of `PropertyBinding`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Binding/UVisibilityBinding?application_version=4.27).

```lua
GetValue() -> ESlateVisibility
```

Values: [`ESlateVisibility`](../values.md#eslatevisibility).

## Widget

A kind of `Visual`. [Explained](../menus.md#widget). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/UWidget?application_version=4.27).

```lua
ForceLayoutPrepass()  --
ForceVolatile(bForce: boolean)
GenerateWidgetForObject__DelegateSignature(Item: Object) -> Widget
GenerateWidgetForString__DelegateSignature(Item: string) -> Widget
GetAccessibleSummaryText() -> text
GetAccessibleText() -> text
GetBool__DelegateSignature() -> boolean
GetCachedGeometry() -> Geometry  --
GetCheckBoxState__DelegateSignature() -> ECheckBoxState
GetClipping() -> EWidgetClipping
GetDesiredSize() -> Vector2D  --
GetFloat__DelegateSignature() -> number
GetGameInstance() -> GameInstance
GetInt32__DelegateSignature() -> integer
GetIsEnabled() -> boolean
GetLinearColor__DelegateSignature() -> LinearColor
GetMouseCursor__DelegateSignature() -> EMouseCursor
GetOwningLocalPlayer() -> LocalPlayer
GetOwningPlayer() -> PlayerController
GetPaintSpaceGeometry() -> Geometry
GetParent() -> PanelWidget
GetRenderOpacity() -> number  --
GetRenderTransformAngle() -> number
GetSlateBrush__DelegateSignature() -> SlateBrush
GetSlateColor__DelegateSignature() -> SlateColor
GetSlateVisibility__DelegateSignature() -> ESlateVisibility
GetText__DelegateSignature() -> text
GetTickSpaceGeometry() -> Geometry
GetVisibility() -> ESlateVisibility  --
GetWidget__DelegateSignature() -> Widget
HasAnyUserFocus() -> boolean
HasFocusedDescendants() -> boolean
HasKeyboardFocus() -> boolean
HasMouseCapture() -> boolean
HasMouseCaptureByUser(UserIndex: integer, PointerIndex: integer) -> boolean
HasUserFocus(PlayerController: PlayerController) -> boolean
HasUserFocusedDescendants(PlayerController: PlayerController) -> boolean
InvalidateLayoutAndVolatility()
IsHovered() -> boolean  --
IsVisible() -> boolean  --
OnPointerEvent__DelegateSignature(MyGeometry: Geometry, MouseEvent: PointerEvent) -> EventReply
OnReply__DelegateSignature() -> EventReply
RemoveFromParent()  --
ResetCursor()
SetAllNavigationRules(Rule: EUINavigationRule, WidgetToFocus: name)
SetClipping(InClipping: EWidgetClipping)
SetCursor(InCursor: EMouseCursor)
SetFocus()
SetIsEnabled(bInIsEnabled: boolean)
SetKeyboardFocus()  --
SetNavigationRule(Direction: EUINavigation, Rule: EUINavigationRule, WidgetToFocus: name)
SetNavigationRuleBase(Direction: EUINavigation, Rule: EUINavigationRule)
SetNavigationRuleCustom(Direction: EUINavigation, InCustomDelegate: function)
SetNavigationRuleCustomBoundary(Direction: EUINavigation, InCustomDelegate: function)
SetNavigationRuleExplicit(Direction: EUINavigation, InWidget: Widget)
SetRenderOpacity(InOpacity: number)  --
SetRenderScale(Scale: Vector2D)  --
SetRenderShear(Shear: Vector2D)
SetRenderTransform(InTransform: WidgetTransform)  --
SetRenderTransformAngle(Angle: number)  --
SetRenderTransformPivot(Pivot: Vector2D)
SetRenderTranslation(Translation: Vector2D)  --
SetToolTip(Widget: Widget)
SetToolTipText(InToolTipText: text)
SetUserFocus(PlayerController: PlayerController)
SetVisibility(InVisibility: ESlateVisibility)  --
```

Values: [`ECheckBoxState`](../values.md#echeckboxstate), [`EMouseCursor`](../values.md#emousecursor), [`ESlateVisibility`](../values.md#eslatevisibility), [`EUINavigation`](../values.md#euinavigation), [`EUINavigationRule`](../values.md#euinavigationrule), [`EWidgetClipping`](../values.md#ewidgetclipping), [`EventReply`](../values.md#eventreply), [`Geometry`](../values.md#geometry), [`LinearColor`](../values.md#linearcolor), [`PointerEvent`](../values.md#pointerevent), [`SlateBrush`](../values.md#slatebrush), [`SlateColor`](../values.md#slatecolor), [`Vector2D`](../values.md#vector2d), [`WidgetTransform`](../values.md#widgettransform).

## WidgetAnimation

A kind of [`MovieSceneSequence`](MovieScene.md#moviescenesequence). [Explained](../menus.md#widgetanimation). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Animation/UWidgetAnimation?application_version=4.27).

```lua
BindToAnimationFinished(Widget: UserWidget, Delegate: function)
BindToAnimationStarted(Widget: UserWidget, Delegate: function)
GetEndTime() -> number  --
GetStartTime() -> number
UnbindAllFromAnimationFinished(Widget: UserWidget)
UnbindAllFromAnimationStarted(Widget: UserWidget)
UnbindFromAnimationFinished(Widget: UserWidget, Delegate: function)
UnbindFromAnimationStarted(Widget: UserWidget, Delegate: function)
```

## WidgetAnimationPlayCallbackProxy

A kind of [`Object`](CoreUObject.md#object).

```lua
CreatePlayAnimationProxyObject(Widget: UserWidget, InAnimation: WidgetAnimation, StartAtTime: number, NumLoopsToPlay: integer, PlayMode: EUMGSequencePlayMode, PlaybackSpeed: number) -> WidgetAnimationPlayCallbackProxy, result: UMGSequencePlayer
CreatePlayAnimationTimeRangeProxyObject(Widget: UserWidget, InAnimation: WidgetAnimation, StartAtTime: number, EndAtTime: number, NumLoopsToPlay: integer, PlayMode: EUMGSequencePlayMode, PlaybackSpeed: number) -> WidgetAnimationPlayCallbackProxy, result: UMGSequencePlayer
```

Values: [`EUMGSequencePlayMode`](../values.md#eumgsequenceplaymode).

## WidgetBinding

A kind of `PropertyBinding`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Binding/UWidgetBinding?application_version=4.27).

```lua
GetValue() -> Widget
```

## WidgetBlueprintLibrary

A kind of `BlueprintFunctionLibrary`. `unreal.widget`. [Explained](../menus.md#widgetblueprintlibrary). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Blueprint/UWidgetBlueprintLibrary?application_version=4.27).

```lua
CancelDragDrop()
CaptureJoystick(Reply: EventReply, CapturingWidget: Widget, bInAllJoysticks: boolean) -> EventReply, Reply: EventReply
CaptureMouse(Reply: EventReply, CapturingWidget: Widget) -> EventReply, Reply: EventReply
ClearUserFocus(Reply: EventReply, bInAllUsers: boolean) -> EventReply, Reply: EventReply
Create(WidgetType: class of UserWidget, OwningPlayer: PlayerController) -> UserWidget  --
CreateDragDropOperation(OperationClass: class of DragDropOperation) -> DragDropOperation
DetectDrag(Reply: EventReply, WidgetDetectingDrag: Widget, DragKey: Key) -> EventReply, Reply: EventReply
DetectDragIfPressed(PointerEvent: PointerEvent, WidgetDetectingDrag: Widget, DragKey: Key) -> EventReply
DismissAllMenus()
DrawBox(Context: PaintContext, Position: Vector2D, Size: Vector2D, Brush: SlateBrushAsset, Tint: LinearColor) -> Context: PaintContext
DrawLine(Context: PaintContext, PositionA: Vector2D, PositionB: Vector2D, Tint: LinearColor, bAntiAlias: boolean, Thickness: number) -> Context: PaintContext  --
DrawLines(Context: PaintContext, Points: list of Vector2D, Tint: LinearColor, bAntiAlias: boolean, Thickness: number) -> Context: PaintContext
DrawText(Context: PaintContext, inString: string, Position: Vector2D, Tint: LinearColor) -> Context: PaintContext
DrawTextFormatted(Context: PaintContext, Text: text, Position: Vector2D, Font: Font, FontSize: integer, FontTypeFace: name, Tint: LinearColor) -> Context: PaintContext
EndDragDrop(Reply: EventReply) -> EventReply, Reply: EventReply
GetAllWidgetsOfClass(WidgetClass: class of UserWidget, TopLevelOnly: boolean) -> FoundWidgets: list of UserWidget  --
GetAllWidgetsWithInterface(Interface: class of Interface, TopLevelOnly: boolean) -> FoundWidgets: list of UserWidget
GetBrushResource(Brush: SlateBrush) -> Object
GetBrushResourceAsMaterial(Brush: SlateBrush) -> MaterialInterface
GetBrushResourceAsTexture2D(Brush: SlateBrush) -> Texture2D  --
GetDragDroppingContent() -> DragDropOperation
GetDynamicMaterial(Brush: SlateBrush) -> MaterialInstanceDynamic, Brush: SlateBrush
GetInputEventFromCharacterEvent(Event: CharacterEvent) -> InputEvent
GetInputEventFromKeyEvent(Event: KeyEvent) -> InputEvent
GetInputEventFromNavigationEvent(Event: NavigationEvent) -> InputEvent
GetInputEventFromPointerEvent(Event: PointerEvent) -> InputEvent
GetKeyEventFromAnalogInputEvent(Event: AnalogInputEvent) -> KeyEvent
GetSafeZonePadding() -> SafePadding: Vector4, SafePaddingScale: Vector2D, SpillOverPadding: Vector4
Handled() -> EventReply  --
IsDragDropping() -> boolean
LockMouse(Reply: EventReply, CapturingWidget: Widget) -> EventReply, Reply: EventReply
MakeBrushFromAsset(BrushAsset: SlateBrushAsset) -> SlateBrush
MakeBrushFromMaterial(Material: MaterialInterface, Width: integer, Height: integer) -> SlateBrush
MakeBrushFromTexture(Texture: Texture2D, Width: integer, Height: integer) -> SlateBrush
NoResourceBrush() -> SlateBrush
OnGameWindowCloseButtonClickedDelegate__DelegateSignature()
ReleaseJoystickCapture(Reply: EventReply, bInAllJoysticks: boolean) -> EventReply, Reply: EventReply
ReleaseMouseCapture(Reply: EventReply) -> EventReply, Reply: EventReply
RestorePreviousWindowTitleBarState()
SetBrushResourceToMaterial(Brush: SlateBrush, Material: MaterialInterface) -> Brush: SlateBrush
SetBrushResourceToTexture(Brush: SlateBrush, Texture: Texture2D) -> Brush: SlateBrush
SetColorVisionDeficiencyType(Type: EColorVisionDeficiency, Severity: number, CorrectDeficiency: boolean, ShowCorrectionWithDeficiency: boolean)
SetFocusToGameViewport()
SetHardwareCursor(CursorShape: EMouseCursor, CursorName: name, HotSpot: Vector2D) -> boolean
SetInputMode_GameAndUI(target: PlayerController, InWidgetToFocus: Widget, bLockMouseToViewport: boolean, bHideCursorDuringCapture: boolean)
SetInputMode_GameAndUIEx(PlayerController: PlayerController, InWidgetToFocus: Widget, InMouseLockMode: EMouseLockMode, bHideCursorDuringCapture: boolean)  --
SetInputMode_GameOnly(PlayerController: PlayerController)
SetInputMode_UIOnly(target: PlayerController, InWidgetToFocus: Widget, bLockMouseToViewport: boolean)
SetInputMode_UIOnlyEx(PlayerController: PlayerController, InWidgetToFocus: Widget, InMouseLockMode: EMouseLockMode)  --
SetMousePosition(Reply: EventReply, NewMousePosition: Vector2D) -> EventReply, Reply: EventReply
SetUserFocus(Reply: EventReply, FocusWidget: Widget, bInAllUsers: boolean) -> EventReply, Reply: EventReply
SetWindowTitleBarCloseButtonActive(bActive: boolean)
SetWindowTitleBarOnCloseClickedDelegate(Delegate: function)
SetWindowTitleBarState(TitleBarContent: Widget, Mode: EWindowTitleBarMode, bTitleBarDragEnabled: boolean, bWindowButtonsVisible: boolean, bTitleBarVisible: boolean)
Unhandled() -> EventReply  --
UnlockMouse(Reply: EventReply) -> EventReply, Reply: EventReply
```

Values: [`AnalogInputEvent`](../values.md#analoginputevent), [`CharacterEvent`](../values.md#characterevent), [`EColorVisionDeficiency`](../values.md#ecolorvisiondeficiency), [`EMouseCursor`](../values.md#emousecursor), [`EMouseLockMode`](../values.md#emouselockmode), [`EWindowTitleBarMode`](../values.md#ewindowtitlebarmode), [`EventReply`](../values.md#eventreply), [`InputEvent`](../values.md#inputevent), [`Key`](../values.md#key), [`KeyEvent`](../values.md#keyevent), [`LinearColor`](../values.md#linearcolor), [`NavigationEvent`](../values.md#navigationevent), [`PaintContext`](../values.md#paintcontext), [`PointerEvent`](../values.md#pointerevent), [`SlateBrush`](../values.md#slatebrush), [`Vector2D`](../values.md#vector2d), [`Vector4`](../values.md#vector4).

## WidgetComponent

A kind of [`MeshComponent`](Engine.md#meshcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/UWidgetComponent?application_version=4.27).

```lua
GetCurrentDrawSize() -> Vector2D
GetCylinderArcAngle() -> number
GetDrawAtDesiredSize() -> boolean
GetDrawSize() -> Vector2D
GetGeometryMode() -> EWidgetGeometryMode
GetManuallyRedraw() -> boolean
GetMaterialInstance() -> MaterialInstanceDynamic
GetOwnerPlayer() -> LocalPlayer
GetPivot() -> Vector2D
GetRedrawTime() -> number
GetRenderTarget() -> TextureRenderTarget2D
GetTickWhenOffscreen() -> boolean
GetTwoSided() -> boolean
GetUserWidgetObject() -> UserWidget
GetWidget() -> UserWidget
GetWidgetSpace() -> EWidgetSpace
GetWindowFocusable() -> boolean
GetWindowVisiblility() -> EWindowVisibility
IsWidgetVisible() -> boolean
RequestRedraw()
RequestRenderUpdate()
SetBackgroundColor(NewBackgroundColor: LinearColor)
SetCylinderArcAngle(InCylinderArcAngle: number)
SetDrawAtDesiredSize(bInDrawAtDesiredSize: boolean)
SetDrawSize(Size: Vector2D)
SetGeometryMode(InGeometryMode: EWidgetGeometryMode)
SetManuallyRedraw(bUseManualRedraw: boolean)
SetOwnerPlayer(LocalPlayer: LocalPlayer)
SetPivot(InPivot: Vector2D)
SetRedrawTime(InRedrawTime: number)
SetTickMode(InTickMode: ETickMode)
SetTickWhenOffscreen(bWantTickWhenOffscreen: boolean)
SetTintColorAndOpacity(NewTintColorAndOpacity: LinearColor)
SetTwoSided(bWantTwoSided: boolean)
SetWidget(Widget: UserWidget)
SetWidgetSpace(NewSpace: EWidgetSpace)
SetWindowFocusable(bInWindowFocusable: boolean)
SetWindowVisibility(InVisibility: EWindowVisibility)
```

Values: [`ETickMode`](../values.md#etickmode), [`EWidgetGeometryMode`](../values.md#ewidgetgeometrymode), [`EWidgetSpace`](../values.md#ewidgetspace), [`EWindowVisibility`](../values.md#ewindowvisibility), [`LinearColor`](../values.md#linearcolor), [`Vector2D`](../values.md#vector2d).

## WidgetInteractionComponent

A kind of [`SceneComponent`](Engine.md#scenecomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/UWidgetInteractionComponent?application_version=4.27).

```lua
Get2DHitLocation() -> Vector2D
GetHoveredWidgetComponent() -> WidgetComponent
GetLastHitResult() -> HitResult
IsOverFocusableWidget() -> boolean
IsOverHitTestVisibleWidget() -> boolean
IsOverInteractableWidget() -> boolean
PressAndReleaseKey(Key: Key) -> boolean
PressKey(Key: Key, bRepeat: boolean) -> boolean
PressPointerKey(Key: Key)
ReleaseKey(Key: Key) -> boolean
ReleasePointerKey(Key: Key)
ScrollWheel(ScrollDelta: number)
SendKeyChar(Characters: string, bRepeat: boolean) -> boolean
SetCustomHitResult(HitResult: HitResult)
SetFocus(FocusWidget: Widget)
```

Values: [`HitResult`](../values.md#hitresult), [`Key`](../values.md#key), [`Vector2D`](../values.md#vector2d).

## WidgetLayoutLibrary

A kind of `BlueprintFunctionLibrary`. `unreal.widget_layout`. [Explained](../menus.md#widgetlayoutlibrary). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Blueprint/UWidgetLayoutLibrary?application_version=4.27).

```lua
GetMousePositionOnPlatform() -> Vector2D
GetMousePositionOnViewport() -> Vector2D
GetMousePositionScaledByDPI(Player: PlayerController) -> boolean, LocationX: number, LocationY: number
GetPlayerScreenWidgetGeometry(PlayerController: PlayerController) -> Geometry
GetViewportScale() -> number  --
GetViewportSize() -> Vector2D  --
GetViewportWidgetGeometry() -> Geometry
ProjectWorldLocationToWidgetPosition(PlayerController: PlayerController, WorldLocation: Vector, bPlayerViewportRelative: boolean) -> boolean, ScreenPosition: Vector2D  --
RemoveAllWidgets()
SlotAsBorderSlot(Widget: Widget) -> BorderSlot
SlotAsCanvasSlot(Widget: Widget) -> CanvasPanelSlot  --
SlotAsGridSlot(Widget: Widget) -> GridSlot
SlotAsHorizontalBoxSlot(Widget: Widget) -> HorizontalBoxSlot
SlotAsOverlaySlot(Widget: Widget) -> OverlaySlot  --
SlotAsSafeBoxSlot(Widget: Widget) -> SafeZoneSlot
SlotAsScaleBoxSlot(Widget: Widget) -> ScaleBoxSlot
SlotAsScrollBoxSlot(Widget: Widget) -> ScrollBoxSlot
SlotAsSizeBoxSlot(Widget: Widget) -> SizeBoxSlot
SlotAsUniformGridSlot(Widget: Widget) -> UniformGridSlot
SlotAsVerticalBoxSlot(Widget: Widget) -> VerticalBoxSlot
SlotAsWidgetSwitcherSlot(Widget: Widget) -> WidgetSwitcherSlot
SlotAsWrapBoxSlot(Widget: Widget) -> WrapBoxSlot
```

Values: [`Geometry`](../values.md#geometry), [`Vector`](../values.md#vector), [`Vector2D`](../values.md#vector2d).

## WidgetSwitcher

A kind of [`PanelWidget`](UMG.md#panelwidget). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/UWidgetSwitcher?application_version=4.27).

```lua
GetActiveWidget() -> Widget
GetActiveWidgetIndex() -> integer
GetNumWidgets() -> integer
GetWidgetAtIndex(Index: integer) -> Widget
SetActiveWidget(Widget: Widget)
SetActiveWidgetIndex(Index: integer)
```

## WidgetSwitcherSlot

A kind of `PanelSlot`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/UWidgetSwitcherSlot?application_version=4.27).

```lua
SetHorizontalAlignment(InHorizontalAlignment: EHorizontalAlignment)
SetPadding(InPadding: Margin)
SetVerticalAlignment(InVerticalAlignment: EVerticalAlignment)
```

Values: [`EHorizontalAlignment`](../values.md#ehorizontalalignment), [`EVerticalAlignment`](../values.md#everticalalignment), [`Margin`](../values.md#margin).

## WindowTitleBarArea

A kind of [`ContentWidget`](UMG.md#contentwidget). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/UWindowTitleBarArea?application_version=4.27).

```lua
SetHorizontalAlignment(InHorizontalAlignment: EHorizontalAlignment)
SetPadding(InPadding: Margin)
SetVerticalAlignment(InVerticalAlignment: EVerticalAlignment)
```

Values: [`EHorizontalAlignment`](../values.md#ehorizontalalignment), [`EVerticalAlignment`](../values.md#everticalalignment), [`Margin`](../values.md#margin).

## WindowTitleBarAreaSlot

A kind of `PanelSlot`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/UWindowTitleBarAreaSlot?application_version=4.27).

```lua
SetHorizontalAlignment(InHorizontalAlignment: EHorizontalAlignment)
SetPadding(InPadding: Margin)
SetVerticalAlignment(InVerticalAlignment: EVerticalAlignment)
```

Values: [`EHorizontalAlignment`](../values.md#ehorizontalalignment), [`EVerticalAlignment`](../values.md#everticalalignment), [`Margin`](../values.md#margin).

## WrapBox

A kind of [`PanelWidget`](UMG.md#panelwidget). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/UWrapBox?application_version=4.27).

```lua
AddChildToWrapBox(Content: Widget) -> WrapBoxSlot
SetInnerSlotPadding(InPadding: Vector2D)
```

Values: [`Vector2D`](../values.md#vector2d).

## WrapBoxSlot

A kind of `PanelSlot`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/UMG/Components/UWrapBoxSlot?application_version=4.27).

```lua
SetFillEmptySpace(InbFillEmptySpace: boolean)
SetFillSpanWhenLessThan(InFillSpanWhenLessThan: number)
SetHorizontalAlignment(InHorizontalAlignment: EHorizontalAlignment)
SetPadding(InPadding: Margin)
SetVerticalAlignment(InVerticalAlignment: EVerticalAlignment)
```

Values: [`EHorizontalAlignment`](../values.md#ehorizontalalignment), [`EVerticalAlignment`](../values.md#everticalalignment), [`Margin`](../values.md#margin).
