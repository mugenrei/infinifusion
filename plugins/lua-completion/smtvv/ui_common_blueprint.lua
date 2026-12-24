---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Signs and names in menus
---@class smtvv.ui_common_blueprint
---@field DeleteButtonHelp GameFunction
---@field GetBtlNkmIndex GameFunction
---@field GetCampMessagePos GameFunction
---@field GetCharaName GameFunction
---@field GetCharaSkillCount GameFunction
---@field GetIconSprID_Item GameFunction
---@field GetIconSprId_Skill GameFunction
---@field GetIconSprId_Skill_Attr GameFunction
---@field GetItemIconId GameFunction
---@field GetNkmIndex_DevilId GameFunction
---@field GetSkillIconFromSkillTekisei GameFunction
---@field GetWBSlotArrange GameFunction
---@field IsSkillMasterIconView GameFunction
---@field SetElementIcon GameFunction
smtvv.ui_common_blueprint = {}

---Does nothing in the retail game.
function smtvv.ui_common_blueprint.DeleteButtonHelp() end

---Tells which of the three battle places a demon has, or 255.
---@param NkmIndex integer the demon's place in the party's data, 0 to 29
---@return integer BtlNkmIndex
function smtvv.ui_common_blueprint.GetBtlNkmIndex(NkmIndex) end

---Tells where the menu's messages stand.
---@return table Anchors
---@return table Pos
---@return table Alignment
function smtvv.ui_common_blueprint.GetCampMessagePos() end

---Tells a demon's name. For the protagonist it gives the inner name of the human's data, not the one the player chose.
---@param NkmIndex integer the demon's place in the party's data, or below 0 for the protagonist
---@return string Name
function smtvv.ui_common_blueprint.GetCharaName(NkmIndex) end

---Tells how often a demon's skill was raised.
---@param NkmIndex integer the demon's place in the party's data, 0 to 29
---@param SkillId integer the skill's number
---@return integer Count
function smtvv.ui_common_blueprint.GetCharaSkillCount(NkmIndex, SkillId) end

---Tells the sign for a kind of item.
---@param ItemIconId E_ITEM_ICON_ID the kind of item
---@return E_ICON_SPR_ID SprId
function smtvv.ui_common_blueprint.GetIconSprID_Item(ItemIconId) end

---Tells the sign for a kind of skill.
---@param SkillIcon E_SKILL_ICON the kind of skill
---@return E_ICON_SPR_ID SprId
function smtvv.ui_common_blueprint.GetIconSprId_Skill(SkillIcon) end

---Tells the sign for an element.
---@param Selection E_ATTRIBUTE_TYPE the element
---@return E_ICON_SPR_ID SprId
function smtvv.ui_common_blueprint.GetIconSprId_Skill_Attr(Selection) end

---Tells which kind of sign an item has.
---@param ItemId integer the item's number
---@return E_ITEM_ICON_ID IconId
function smtvv.ui_common_blueprint.GetItemIconId(ItemId) end

---Tells where a kind of demon is in the party's data, or -1.
---@param DevilId integer the kind of demon, by its number
---@return integer NkmIndex
function smtvv.ui_common_blueprint.GetNkmIndex_DevilId(DevilId) end

---Tells the kind of skill a potential is for.
---@param Tekisei E_SKILL_TEKISEI_CATEGORY the potential
---@return E_SKILL_ICON SkillIcon
function smtvv.ui_common_blueprint.GetSkillIconFromSkillTekisei(Tekisei) end

---Tells where a window is held for a place on the screen.
---@param PosType E_UI_POS_TYPE the place
---@return table Anchors
---@return table Alignment
function smtvv.ui_common_blueprint.GetWBSlotArrange(PosType) end

---Tells whether a skill has the sign of an innate skill.
---@param SkillId integer the skill's number
---@return boolean ret
function smtvv.ui_common_blueprint.IsSkillMasterIconView(SkillId) end

---Puts a sign onto a picture of a window.
---@param Img string the picture
---@param SprId E_ICON_SPR_ID the sign
function smtvv.ui_common_blueprint.SetElementIcon(Img, SprId) end
