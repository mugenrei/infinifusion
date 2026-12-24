---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Abscesses and what they unlock
---@class smtvv.d_base_data
---@field CheckMagatsukaDead_FromGodParam GameFunction
---@field GetDBaseData GameFunction
---@field GetMagatsukaID_FromGodParam GameFunction
smtvv.d_base_data = {}

---Tells whether an Abscess that unlocks a Miracle is gone.
---@param godParamID integer the Miracle's number, as in [the list](https://mugenrei.com/infinifusion/#/ids/miracles)
---@return boolean
function smtvv.d_base_data.CheckMagatsukaDead_FromGodParam(godParamID) end

---Gives an Abscess: its battle, the event flag that ends it, the Miracles it unlocks.
---@param ID integer the Abscess's number
---@return table
function smtvv.d_base_data.GetDBaseData(ID) end

---Lists the Abscesses that unlock a Miracle.
---@param godParamID integer the Miracle's number, as in [the list](https://mugenrei.com/infinifusion/#/ids/miracles)
---@return integer[]
function smtvv.d_base_data.GetMagatsukaID_FromGodParam(godParamID) end
