---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Two keys at once
---@class smtvv.debug_pad
---@field RegisterSimultaneouslyInputEvent GameFunction
smtvv.debug_pad = {}

---A help for the makers, meant to call a function when two keys are pressed at once. It does nothing in the retail game.
---@param Input1 table the first key
---@param Input2 table the second key
---@param Event function the function
function smtvv.debug_pad.RegisterSimultaneouslyInputEvent(Input1, Input2, Event) end
