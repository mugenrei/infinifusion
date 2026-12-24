---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Effects of ailments and falling
---@class smtvv.chara_base_table_data
---@field BPL_GetBadStatusDecalSettings GameFunction
---@field BPL_GetBadStatusNecessaries GameFunction
---@field BPL_GetBadStatusParticleSetting GameFunction
---@field BPL_GetBadStatusParticleSettings GameFunction
---@field BPL_GetCharaAttachParticle GameFunction
---@field BPL_GetDeadActionMaterial GameFunction
---@field BPL_GetDeadActionParticle GameFunction
---@field BPL_GetDevilPerformanceData GameFunction
---@field GetCharaBaseTableDataInstance GameFunction
smtvv.chara_base_table_data = {}

---Lists the marks an ailment leaves on the ground.
---@param Kind E_BAD_STATUS the ailment
---@return table[] DecalSettings
function smtvv.chara_base_table_data.BPL_GetBadStatusDecalSettings(Kind) end

---Tells which values of a figure's materials an ailment changes.
---@param BadStatus E_BAD_STATUS the ailment
---@return table Necessaries
function smtvv.chara_base_table_data.BPL_GetBadStatusNecessaries(BadStatus) end

---Gives the effect of an ailment for one moment.
---@param Kind E_BAD_STATUS the ailment
---@param Timing E_CHARA_BAD_STATUS_APPEAR when: as it comes, while it lasts, as it goes
---@return table ParticleSettings
function smtvv.chara_base_table_data.BPL_GetBadStatusParticleSetting(Kind, Timing) end

---Lists the effects of an ailment on a figure.
---@param Kind E_BAD_STATUS the ailment
---@return table[] ParticleSettings
function smtvv.chara_base_table_data.BPL_GetBadStatusParticleSettings(Kind) end

---Gives an effect that stays on a figure, by its name in the table.
---@param name string the name
---@return boolean IsFound
---@return string Particle_Sys
function smtvv.chara_base_table_data.BPL_GetCharaAttachParticle(name) end

---Gives how the materials change in a way to fall.
---@param DeadEffect E_BTL_DEAD_EFFECT the way
---@return string ProgressCurve
---@return string ParamAppplier
---@return boolean IsValid
function smtvv.chara_base_table_data.BPL_GetDeadActionMaterial(DeadEffect) end

---Gives the effects and the sound of a way to fall.
---@param DeadEffect E_BTL_DEAD_EFFECT the way
---@return string[] Particle
---@return string SE
---@return boolean IsValid
---@return string SocketName
function smtvv.chara_base_table_data.BPL_GetDeadActionParticle(DeadEffect) end

---Gives the effects and sounds of something a demon does, such as appearing.
---@param PerformanceType E_DEVIL_PERFORMANCE_TYPE what it does
---@return boolean IsValid
---@return string[] Particle
---@return string SE
---@return string SE_InstantEvent
---@return string ParticleSocketName
---@return string Spawn_Decal_Material
---@return table Spawn_Decal_Size
---@return table[] Spawn_Decal_Material_Anim_Setting
---@return string Spawn_Decal_Socket_Name
---@return boolean SpawnDecalCastOnlyStaticMesh
---@return table Spawn_Mesh_Material_Anim_Setting
---@return E_CHARA_MOTION_ID MotionID
---@return string MaterialParamApplier
function smtvv.chara_base_table_data.BPL_GetDevilPerformanceData(PerformanceType) end

---Gives the object that holds these tables.
---@return string instance
---@return boolean IsValid
function smtvv.chara_base_table_data.GetCharaBaseTableDataInstance() end
