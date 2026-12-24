---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Light and air of the maps
---@class smtvv.env_ctrl
---@field BeginBattleEnvCtrl GameFunction
---@field EndBattleEnvCtrl GameFunction
---@field GetDaathEnvCtrl GameFunction
---@field GetDaathEnvCtrl_Index GameFunction
---@field GetMapBEffectParam_Index GameFunction
---@field SetDaathEnvCtrl GameFunction
---@field SetDaathEnvCtrl_Base GameFunction
---@field SetDaathEnvCtrl_Start GameFunction
---@field SetDushEnvCtrl_Base GameFunction
---@field SetMagatsukaEnvCtrl_Base GameFunction
---@field SetMagatukaEnvCtrl_Base GameFunction
---@field SetSpecialEnvCtrl_Base GameFunction
---@field SetWarplEnvCtrl_Base GameFunction
smtvv.env_ctrl = {}

---Sets the world's materials to battle.
function smtvv.env_ctrl.BeginBattleEnvCtrl() end

---Sets the world's materials back from battle.
function smtvv.env_ctrl.EndBattleEnvCtrl() end

---Gives one of the game's lights of Da'at by its name in the table.
---@param RowName string the name
---@return table LightParam
function smtvv.env_ctrl.GetDaathEnvCtrl(RowName) end

---Gives one of the game's lights of Da'at: colours and strengths of sun, sky and fog.
---@param Index integer the row
---@return table LightParam
function smtvv.env_ctrl.GetDaathEnvCtrl_Index(Index) end

---Gives the colours of dust, leaves and other effects for a light.
---@param Index integer the row
---@return table EffectParam
function smtvv.env_ctrl.GetMapBEffectParam_Index(Index) end

---Sets the light of Da'at to one of the game's, by its name in the table.
---@param RowName string the name
function smtvv.env_ctrl.SetDaathEnvCtrl(RowName) end

---Sets the light of Da'at to values of your own, in the form `GetDaathEnvCtrl_Index` gives them.
---@param ST_LightParam table the values
function smtvv.env_ctrl.SetDaathEnvCtrl_Base(ST_LightParam) end

---Sets the light of Da'at to one of the game's.
---@param NowDaathLightType DaathTypeList the row, such as `"Red1"`; see [`DaathTypeList`](https://mugenrei.com/infinifusion/#/game/enums?id=daathtypelist)
function smtvv.env_ctrl.SetDaathEnvCtrl_Start(NowDaathLightType) end

---Sets the dust in the air.
---@param Intensity number how strong
---@param startOffset number how far away it starts
function smtvv.env_ctrl.SetDushEnvCtrl_Base(Intensity, startOffset) end

---Sets how strongly the picture changes near an Abscess.
---@param weight number 0 to 1
function smtvv.env_ctrl.SetMagatsukaEnvCtrl_Base(weight) end

---Sets the air around an Abscess.
---@param Intensity number how strong
---@param startOffset number how far away it starts
---@param misc table
function smtvv.env_ctrl.SetMagatukaEnvCtrl_Base(Intensity, startOffset, misc) end

---Sets the air of a special place.
---@param Intensity number how strong
---@param startOffset number how far away it starts
---@param Misc table
function smtvv.env_ctrl.SetSpecialEnvCtrl_Base(Intensity, startOffset, Misc) end

---Sets how strongly the picture changes while the player is moved to another place.
---@param weight number 0 to 1
function smtvv.env_ctrl.SetWarplEnvCtrl_Base(weight) end
