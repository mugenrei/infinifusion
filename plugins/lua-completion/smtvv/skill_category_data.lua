---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Names of elements and attributes
---@class smtvv.skill_category_data
---@field GetAbilityName GameFunction
---@field GetAttrName GameFunction
---@field GetBadStatusName GameFunction
---@field GetEndureName GameFunction
---@field GetSkillTekiseiName GameFunction
smtvv.skill_category_data = {}

---Gives an attribute's name, such as "MAX HP".
---@param InType E_ABILITYNAME_TYPE the attribute
---@return string
function smtvv.skill_category_data.GetAbilityName(InType) end

---Gives an element's name, such as "Physical".
---@param argrType E_ATTRIBUTE_TYPE the element
---@return string
function smtvv.skill_category_data.GetAttrName(argrType) end

---Gives an ailment's name.
---@param InType E_BAD_STATUS the ailment
---@return string
function smtvv.skill_category_data.GetBadStatusName(InType) end

---Gives the name of a resistance to an element.
---@param argrType E_ENDURE_TYPE the element
---@return string
function smtvv.skill_category_data.GetEndureName(argrType) end

---Gives a potential's name, such as "Phys Potential".
---@param InType E_SKILL_TEKISEI_CATEGORY the potential
---@return string
function smtvv.skill_category_data.GetSkillTekiseiName(InType) end
