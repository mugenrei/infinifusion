---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Texts of several lines
---@class smtvv.multi_line_rich_text
---@field CreateLineStringArray GameFunction
---@field GetLocalizedOffset GameFunction
smtvv.multi_line_rich_text = {}

---Splits a text into its lines.
---@param srcStr string the text
---@return string[]
---@return string srcStr
function smtvv.multi_line_rich_text.CreateLineStringArray(srcStr) end

---Tells how far a text must be moved for the language's letters.
---@param InFont table the font
---@return table
---@return table InFont
function smtvv.multi_line_rich_text.GetLocalizedOffset(InFont) end
