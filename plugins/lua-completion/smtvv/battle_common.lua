---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Small counters around battles
---@class smtvv.battle_common
---@field BattleCommonClearInochigoiCnt GameFunction
---@field BattleCommonDelInochigoiCnt GameFunction
---@field BattleCommonGetCurrentHeroType GameFunction
---@field BattleCommonGetInochigoiCnt GameFunction
---@field BattleCommonGetPreFirstActor GameFunction
---@field BattleCommonSetCurrentHeroType GameFunction
---@field BattleUIDrawWidgetToTarget GameFunction
---@field GetUpliftingGaugeConsumptionValue GameFunction
---@field GetUpliftingGaugeMax GameFunction
---@field RetrieveCameraNameInner GameFunction
---@field TalkQuizNotCountAdd GameFunction
smtvv.battle_common = {}

---Starts that wait again, as after an enemy begged. The length is one of the game's constants.
function smtvv.battle_common.BattleCommonClearInochigoiCnt() end

---Lets that wait be shorter. The game takes off 1 after every battle.
---@param Value integer by how many battles
function smtvv.battle_common.BattleCommonDelInochigoiCnt(Value) end

---Tells the player's form at the end of the last battle: 1 the Nahobino, 0 another form. It is 0 too until a battle has ended.
---@return integer
function smtvv.battle_common.BattleCommonGetCurrentHeroType() end

---Tells how many battles have to pass before an enemy may beg for its life again.
---@return integer
function smtvv.battle_common.BattleCommonGetInochigoiCnt() end

---Tells who would act first in a battle, and the kind of demon.
---@param encountID integer the battle's number
---@param isEvent boolean true for a battle of the story
---@return E_BTL_CHAR_TYPE Type
---@return integer DevilID
function smtvv.battle_common.BattleCommonGetPreFirstActor(encountID, isEvent) end

---Notes the player's form at the end of a battle.
---@param Type integer 1 the Nahobino, 0 another form
function smtvv.battle_common.BattleCommonSetCurrentHeroType(Type) end

---Draws a window into a picture.
---@param target string the picture
---@param WidgetToRender string the window
---@param DrawSize table its size
---@param UseGamma boolean true for the screen's colours
---@param Filter TextureFilter how the picture is smoothed
---@param DeltaTime number the seconds since the last time
function smtvv.battle_common.BattleUIDrawWidgetToTarget(target, WidgetToRender, DrawSize, UseGamma, Filter, DeltaTime) end

---Tells what a Magatsuhi skill takes from the gauge: always 100.
---@return integer
function smtvv.battle_common.GetUpliftingGaugeConsumptionValue() end

---Tells when the Magatsuhi gauge is full: always 100.
---@return integer
function smtvv.battle_common.GetUpliftingGaugeMax() end

---Lists the cameras that fit a skill.
---@param CameraTable string the table of cameras
---@param CoreName string the start of their name
---@param FB integer 0 for the front, 1 for behind, -1 for either
---@param LR integer 0 for left, 1 for right, -1 for either
---@param IsNoWildCard boolean true only the exact name
---@return string[]
function smtvv.battle_common.RetrieveCameraNameInner(CameraTable, CoreName, FB, LR, IsNoWildCard) end

---Counts a talk with a demon that had no quiz. The more, the more likely is one.
function smtvv.battle_common.TalkQuizNotCountAdd() end
