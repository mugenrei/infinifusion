---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Fog and sunlight
---@class smtvv.height_fog_ctrl
---@field DirectionalLightParamStr GameFunction
---@field HeightFogParamStr GameFunction
---@field InterpDirectionalLightParameter GameFunction
---@field InterpHeightFogParameter GameFunction
---@field OnBattleStart_HeightFogCtrl GameFunction
---@field SetDirectionalLightParameterFromComponent GameFunction
---@field SetHeightFogFadeRate GameFunction
---@field SetHeightFogParameterFromComponent GameFunction
smtvv.height_fog_ctrl = {}

---Writes a sunlight's values as text. A help for the makers.
---@param InParam table
---@return table InParam
---@return string OutStr
function smtvv.height_fog_ctrl.DirectionalLightParamStr(InParam) end

---Writes a fog's values as text. A help for the makers.
---@param InParam table
---@return table InParam
---@return string OutStr
function smtvv.height_fog_ctrl.HeightFogParamStr(InParam) end

---Mixes two sunlights.
---@param Alpha number how much of the second, 0 to 1
---@param Src table the first
---@param Dst table the second
---@return table Src
---@return table Dst
---@return table Result
function smtvv.height_fog_ctrl.InterpDirectionalLightParameter(Alpha, Src, Dst) end

---Mixes two fogs.
---@param Alpha number how much of the second, 0 to 1
---@param Src table the first
---@param Dst table the second
---@return table Src
---@return table Dst
---@return table Result
function smtvv.height_fog_ctrl.InterpHeightFogParameter(Alpha, Src, Dst) end

---Turns off the fogs of the map for a battle.
function smtvv.height_fog_ctrl.OnBattleStart_HeightFogCtrl() end

---Reads the values out of a sunlight.
---@param Param table the values so far
---@param Component string the light
---@return table Param
function smtvv.height_fog_ctrl.SetDirectionalLightParameterFromComponent(Param, Component) end

---Sets how fast the fog changes from one place to the next: 1 is the usual, 1,000 at once.
---@param InRate number how fast
function smtvv.height_fog_ctrl.SetHeightFogFadeRate(InRate) end

---Reads the values out of a fog.
---@param Param table the values so far
---@param Component string the fog
---@return table Param
function smtvv.height_fog_ctrl.SetHeightFogParameterFromComponent(Param, Component) end
