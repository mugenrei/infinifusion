---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Drawing a window into a picture
---@class smtvv.render_widget_to_target
---@field CreateSlateBrushByWidgetToRender2D GameFunction
---@field DrawWidgetToTargetTex GameFunction
smtvv.render_widget_to_target = {}

---Draws a window into a picture, and makes a brush of it that other windows can show.
---@param InSourceWidget string the window
---@param InRenderTarget string the picture
---@return table InBlush
function smtvv.render_widget_to_target.CreateSlateBrushByWidgetToRender2D(InSourceWidget, InRenderTarget) end

---Draws a window into a picture.
---@param target string the picture
---@param WidgetToRender string the window
---@param DrawSize table its size
---@param UseGamma boolean true for the screen's colours
---@param Filter TextureFilter how the picture is smoothed
---@param DeltaTime number the seconds since the last time
---@return boolean
function smtvv.render_widget_to_target.DrawWidgetToTargetTex(target, WidgetToRender, DrawSize, UseGamma, Filter, DeltaTime) end
