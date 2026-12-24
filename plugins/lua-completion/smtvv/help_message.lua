---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Numbers in help texts
---@class smtvv.help_message
---@field SetTagForItemHelp GameFunction
---@field SetTagForSkillHelp GameFunction
smtvv.help_message = {}

---Puts an item's values into its help text.
---@param pAsset string the text's window
---@param ItemId integer the item's number
function smtvv.help_message.SetTagForItemHelp(pAsset, ItemId) end

---Puts a skill's values into its help text.
---@param pAsset string the text's window
---@param SkillId integer the skill's number
function smtvv.help_message.SetTagForSkillHelp(pAsset, SkillId) end
