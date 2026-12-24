---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Unreal's `WidgetBlueprintLibrary`
---@class unreal.widget
---@field CancelDragDrop GameFunction
---@field CaptureJoystick GameFunction
---@field CaptureMouse GameFunction
---@field ClearUserFocus GameFunction
---@field Create GameFunction
---@field CreateDragDropOperation GameFunction
---@field DetectDrag GameFunction
---@field DetectDragIfPressed GameFunction
---@field DismissAllMenus GameFunction
---@field DrawBox GameFunction
---@field DrawLine GameFunction
---@field DrawLines GameFunction
---@field DrawText GameFunction
---@field DrawTextFormatted GameFunction
---@field EndDragDrop GameFunction
---@field GetAllWidgetsOfClass GameFunction
---@field GetAllWidgetsWithInterface GameFunction
---@field GetBrushResource GameFunction
---@field GetBrushResourceAsMaterial GameFunction
---@field GetBrushResourceAsTexture2D GameFunction
---@field GetDragDroppingContent GameFunction
---@field GetDynamicMaterial GameFunction
---@field GetInputEventFromCharacterEvent GameFunction
---@field GetInputEventFromKeyEvent GameFunction
---@field GetInputEventFromNavigationEvent GameFunction
---@field GetInputEventFromPointerEvent GameFunction
---@field GetKeyEventFromAnalogInputEvent GameFunction
---@field GetSafeZonePadding GameFunction
---@field Handled GameFunction
---@field IsDragDropping GameFunction
---@field LockMouse GameFunction
---@field MakeBrushFromAsset GameFunction
---@field MakeBrushFromMaterial GameFunction
---@field MakeBrushFromTexture GameFunction
---@field NoResourceBrush GameFunction
---@field OnGameWindowCloseButtonClickedDelegate__DelegateSignature GameFunction
---@field ReleaseJoystickCapture GameFunction
---@field ReleaseMouseCapture GameFunction
---@field RestorePreviousWindowTitleBarState GameFunction
---@field SetBrushResourceToMaterial GameFunction
---@field SetBrushResourceToTexture GameFunction
---@field SetColorVisionDeficiencyType GameFunction
---@field SetFocusToGameViewport GameFunction
---@field SetHardwareCursor GameFunction
---@field SetInputMode_GameAndUI GameFunction
---@field SetInputMode_GameAndUIEx GameFunction
---@field SetInputMode_GameOnly GameFunction
---@field SetInputMode_UIOnly GameFunction
---@field SetInputMode_UIOnlyEx GameFunction
---@field SetMousePosition GameFunction
---@field SetUserFocus GameFunction
---@field SetWindowTitleBarCloseButtonActive GameFunction
---@field SetWindowTitleBarOnCloseClickedDelegate GameFunction
---@field SetWindowTitleBarState GameFunction
---@field Unhandled GameFunction
---@field UnlockMouse GameFunction
unreal.widget = {}

function unreal.widget.CancelDragDrop() end

---@param Reply table
---@param CapturingWidget string
---@param bInAllJoysticks boolean
---@return table
---@return table Reply
function unreal.widget.CaptureJoystick(Reply, CapturingWidget, bInAllJoysticks) end

---@param Reply table
---@param CapturingWidget string
---@return table
---@return table Reply
function unreal.widget.CaptureMouse(Reply, CapturingWidget) end

---@param Reply table
---@param bInAllUsers boolean
---@return table
---@return table Reply
function unreal.widget.ClearUserFocus(Reply, bInAllUsers) end

---Makes a widget of one of the game's classes. It is not on the screen yet: `AddToPlayerScreen` shows it.
---@param WidgetType string
---@param OwningPlayer string
---@return string
function unreal.widget.Create(WidgetType, OwningPlayer) end

---@param OperationClass string
---@return string
function unreal.widget.CreateDragDropOperation(OperationClass) end

---@param Reply table
---@param WidgetDetectingDrag string
---@param DragKey table
---@return table
---@return table Reply
function unreal.widget.DetectDrag(Reply, WidgetDetectingDrag, DragKey) end

---@param PointerEvent table
---@param WidgetDetectingDrag string
---@param DragKey table
---@return table
function unreal.widget.DetectDragIfPressed(PointerEvent, WidgetDetectingDrag, DragKey) end

function unreal.widget.DismissAllMenus() end

---@param Context table
---@param Position table
---@param Size table
---@param Brush string
---@param Tint table
---@return table Context
function unreal.widget.DrawBox(Context, Position, Size, Brush, Tint) end

---Draws a line. Only inside a widget's own `OnPaint`.
---@param Context table
---@param PositionA table
---@param PositionB table
---@param Tint table
---@param bAntiAlias boolean
---@param Thickness number
---@return table Context
function unreal.widget.DrawLine(Context, PositionA, PositionB, Tint, bAntiAlias, Thickness) end

---@param Context table
---@param Points table[]
---@param Tint table
---@param bAntiAlias boolean
---@param Thickness number
---@return table Context
function unreal.widget.DrawLines(Context, Points, Tint, bAntiAlias, Thickness) end

---@param Context table
---@param inString string
---@param Position table
---@param Tint table
---@return table Context
function unreal.widget.DrawText(Context, inString, Position, Tint) end

---@param Context table
---@param Text string
---@param Position table
---@param Font string
---@param FontSize integer
---@param FontTypeFace string
---@param Tint table
---@return table Context
function unreal.widget.DrawTextFormatted(Context, Text, Position, Font, FontSize, FontTypeFace, Tint) end

---@param Reply table
---@return table
---@return table Reply
function unreal.widget.EndDragDrop(Reply) end

---All widgets of a class that are there, also hidden ones. `TopLevelOnly` true gives only those that lie on the screen themselves, not inside others.
---@param WidgetClass string
---@param TopLevelOnly boolean
---@return string[] FoundWidgets
function unreal.widget.GetAllWidgetsOfClass(WidgetClass, TopLevelOnly) end

---@param Interface string
---@param TopLevelOnly boolean
---@return string[] FoundWidgets
function unreal.widget.GetAllWidgetsWithInterface(Interface, TopLevelOnly) end

---@param Brush table
---@return string
function unreal.widget.GetBrushResource(Brush) end

---@param Brush table
---@return string
function unreal.widget.GetBrushResourceAsMaterial(Brush) end

---The picture in a *brush*, which is what an `Image` paints with.
---@param Brush table
---@return string
function unreal.widget.GetBrushResourceAsTexture2D(Brush) end

---@return string
function unreal.widget.GetDragDroppingContent() end

---@param Brush table
---@return string
---@return table Brush
function unreal.widget.GetDynamicMaterial(Brush) end

---@param Event table
---@return table
function unreal.widget.GetInputEventFromCharacterEvent(Event) end

---@param Event table
---@return table
function unreal.widget.GetInputEventFromKeyEvent(Event) end

---@param Event table
---@return table
function unreal.widget.GetInputEventFromNavigationEvent(Event) end

---@param Event table
---@return table
function unreal.widget.GetInputEventFromPointerEvent(Event) end

---@param Event table
---@return table
function unreal.widget.GetKeyEventFromAnalogInputEvent(Event) end

---@return table SafePadding
---@return table SafePaddingScale
---@return table SpillOverPadding
function unreal.widget.GetSafeZonePadding() end

---The answers a widget gives to a key: it was for me, or let the next one have it.
---@return table
function unreal.widget.Handled() end

---@return boolean
function unreal.widget.IsDragDropping() end

---@param Reply table
---@param CapturingWidget string
---@return table
---@return table Reply
function unreal.widget.LockMouse(Reply, CapturingWidget) end

---@param BrushAsset string
---@return table
function unreal.widget.MakeBrushFromAsset(BrushAsset) end

---@param Material string
---@param Width integer
---@param Height integer
---@return table
function unreal.widget.MakeBrushFromMaterial(Material, Width, Height) end

---@param Texture string
---@param Width integer
---@param Height integer
---@return table
function unreal.widget.MakeBrushFromTexture(Texture, Width, Height) end

---@return table
function unreal.widget.NoResourceBrush() end

function unreal.widget.OnGameWindowCloseButtonClickedDelegate__DelegateSignature() end

---@param Reply table
---@param bInAllJoysticks boolean
---@return table
---@return table Reply
function unreal.widget.ReleaseJoystickCapture(Reply, bInAllJoysticks) end

---@param Reply table
---@return table
---@return table Reply
function unreal.widget.ReleaseMouseCapture(Reply) end

function unreal.widget.RestorePreviousWindowTitleBarState() end

---@param Brush table
---@param Material string
---@return table Brush
function unreal.widget.SetBrushResourceToMaterial(Brush, Material) end

---@param Brush table
---@param Texture string
---@return table Brush
function unreal.widget.SetBrushResourceToTexture(Brush, Texture) end

---@param Type EColorVisionDeficiency
---@param Severity number
---@param CorrectDeficiency boolean
---@param ShowCorrectionWithDeficiency boolean
function unreal.widget.SetColorVisionDeficiencyType(Type, Severity, CorrectDeficiency, ShowCorrectionWithDeficiency) end

function unreal.widget.SetFocusToGameViewport() end

---@param CursorShape EMouseCursor
---@param CursorName string
---@param HotSpot table
---@return boolean
function unreal.widget.SetHardwareCursor(CursorShape, CursorName, HotSpot) end

---@param target string
---@param InWidgetToFocus string
---@param bLockMouseToViewport boolean
---@param bHideCursorDuringCapture boolean
function unreal.widget.SetInputMode_GameAndUI(target, InWidgetToFocus, bLockMouseToViewport, bHideCursorDuringCapture) end

---Whether keys go to the menus and the game, or only to the menus. The game does its own menus without this, so it is easy to lock the player out.
---@param PlayerController string
---@param InWidgetToFocus string
---@param InMouseLockMode EMouseLockMode
---@param bHideCursorDuringCapture boolean
function unreal.widget.SetInputMode_GameAndUIEx(PlayerController, InWidgetToFocus, InMouseLockMode, bHideCursorDuringCapture) end

---@param PlayerController string
function unreal.widget.SetInputMode_GameOnly(PlayerController) end

---@param target string
---@param InWidgetToFocus string
---@param bLockMouseToViewport boolean
function unreal.widget.SetInputMode_UIOnly(target, InWidgetToFocus, bLockMouseToViewport) end

---Whether keys go to the menus and the game, or only to the menus. The game does its own menus without this, so it is easy to lock the player out.
---@param PlayerController string
---@param InWidgetToFocus string
---@param InMouseLockMode EMouseLockMode
function unreal.widget.SetInputMode_UIOnlyEx(PlayerController, InWidgetToFocus, InMouseLockMode) end

---@param Reply table
---@param NewMousePosition table
---@return table
---@return table Reply
function unreal.widget.SetMousePosition(Reply, NewMousePosition) end

---@param Reply table
---@param FocusWidget string
---@param bInAllUsers boolean
---@return table
---@return table Reply
function unreal.widget.SetUserFocus(Reply, FocusWidget, bInAllUsers) end

---@param bActive boolean
function unreal.widget.SetWindowTitleBarCloseButtonActive(bActive) end

---@param Delegate function
function unreal.widget.SetWindowTitleBarOnCloseClickedDelegate(Delegate) end

---@param TitleBarContent string
---@param Mode EWindowTitleBarMode
---@param bTitleBarDragEnabled boolean
---@param bWindowButtonsVisible boolean
---@param bTitleBarVisible boolean
function unreal.widget.SetWindowTitleBarState(TitleBarContent, Mode, bTitleBarDragEnabled, bWindowButtonsVisible, bTitleBarVisible) end

---The answers a widget gives to a key: it was for me, or let the next one have it.
---@return table
function unreal.widget.Unhandled() end

---@param Reply table
---@return table
---@return table Reply
function unreal.widget.UnlockMouse(Reply) end
