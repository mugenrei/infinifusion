---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Unreal's `WidgetLayoutLibrary`
---@class unreal.widget_layout
---@field GetMousePositionOnPlatform GameFunction
---@field GetMousePositionOnViewport GameFunction
---@field GetMousePositionScaledByDPI GameFunction
---@field GetPlayerScreenWidgetGeometry GameFunction
---@field GetViewportScale GameFunction
---@field GetViewportSize GameFunction
---@field GetViewportWidgetGeometry GameFunction
---@field ProjectWorldLocationToWidgetPosition GameFunction
---@field RemoveAllWidgets GameFunction
---@field SlotAsBorderSlot GameFunction
---@field SlotAsCanvasSlot GameFunction
---@field SlotAsGridSlot GameFunction
---@field SlotAsHorizontalBoxSlot GameFunction
---@field SlotAsOverlaySlot GameFunction
---@field SlotAsSafeBoxSlot GameFunction
---@field SlotAsScaleBoxSlot GameFunction
---@field SlotAsScrollBoxSlot GameFunction
---@field SlotAsSizeBoxSlot GameFunction
---@field SlotAsUniformGridSlot GameFunction
---@field SlotAsVerticalBoxSlot GameFunction
---@field SlotAsWidgetSwitcherSlot GameFunction
---@field SlotAsWrapBoxSlot GameFunction
unreal.widget_layout = {}

---@return table
function unreal.widget_layout.GetMousePositionOnPlatform() end

---@return table
function unreal.widget_layout.GetMousePositionOnViewport() end

---@param Player string
---@return boolean
---@return number LocationX
---@return number LocationY
function unreal.widget_layout.GetMousePositionScaledByDPI(Player) end

---@param PlayerController string
---@return table
function unreal.widget_layout.GetPlayerScreenWidgetGeometry(PlayerController) end

---How many points of the screen one point of a menu is: 1.33 for a picture 1440 high.
---@return number
function unreal.widget_layout.GetViewportScale() end

---How large the picture really is, in points of the screen.
---@return table
function unreal.widget_layout.GetViewportSize() end

---@return table
function unreal.widget_layout.GetViewportWidgetGeometry() end

---Where in a menu a place of the map is; false when it is behind the camera. For a name above a head.
---@param PlayerController string
---@param WorldLocation table
---@param bPlayerViewportRelative boolean
---@return boolean
---@return table ScreenPosition
function unreal.widget_layout.ProjectWorldLocationToWidgetPosition(PlayerController, WorldLocation, bPlayerViewportRelative) end

function unreal.widget_layout.RemoveAllWidgets() end

---@param Widget string
---@return string
function unreal.widget_layout.SlotAsBorderSlot(Widget) end

---How a widget lies in its panel: the slot, for the functions of `CanvasPanelSlot` or `OverlaySlot`. No object when it lies in another kind of panel.
---@param Widget string
---@return string
function unreal.widget_layout.SlotAsCanvasSlot(Widget) end

---@param Widget string
---@return string
function unreal.widget_layout.SlotAsGridSlot(Widget) end

---@param Widget string
---@return string
function unreal.widget_layout.SlotAsHorizontalBoxSlot(Widget) end

---How a widget lies in its panel: the slot, for the functions of `CanvasPanelSlot` or `OverlaySlot`. No object when it lies in another kind of panel.
---@param Widget string
---@return string
function unreal.widget_layout.SlotAsOverlaySlot(Widget) end

---@param Widget string
---@return string
function unreal.widget_layout.SlotAsSafeBoxSlot(Widget) end

---@param Widget string
---@return string
function unreal.widget_layout.SlotAsScaleBoxSlot(Widget) end

---@param Widget string
---@return string
function unreal.widget_layout.SlotAsScrollBoxSlot(Widget) end

---@param Widget string
---@return string
function unreal.widget_layout.SlotAsSizeBoxSlot(Widget) end

---@param Widget string
---@return string
function unreal.widget_layout.SlotAsUniformGridSlot(Widget) end

---@param Widget string
---@return string
function unreal.widget_layout.SlotAsVerticalBoxSlot(Widget) end

---@param Widget string
---@return string
function unreal.widget_layout.SlotAsWidgetSwitcherSlot(Widget) end

---@param Widget string
---@return string
function unreal.widget_layout.SlotAsWrapBoxSlot(Widget) end
