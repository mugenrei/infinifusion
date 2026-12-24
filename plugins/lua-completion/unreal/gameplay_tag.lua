---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Unreal's `BlueprintGameplayTagLibrary`
---@class unreal.gameplay_tag
---@field AddGameplayTag GameFunction
---@field AppendGameplayTagContainers GameFunction
---@field BreakGameplayTagContainer GameFunction
---@field DoesContainerMatchTagQuery GameFunction
---@field DoesTagAssetInterfaceHaveTag GameFunction
---@field EqualEqual_GameplayTag GameFunction
---@field EqualEqual_GameplayTagContainer GameFunction
---@field GetAllActorsOfClassMatchingTagQuery GameFunction
---@field GetDebugStringFromGameplayTag GameFunction
---@field GetDebugStringFromGameplayTagContainer GameFunction
---@field GetNumGameplayTagsInContainer GameFunction
---@field GetTagName GameFunction
---@field HasAllMatchingGameplayTags GameFunction
---@field HasAllTags GameFunction
---@field HasAnyTags GameFunction
---@field HasTag GameFunction
---@field IsGameplayTagValid GameFunction
---@field IsTagQueryEmpty GameFunction
---@field MakeGameplayTagContainerFromArray GameFunction
---@field MakeGameplayTagContainerFromTag GameFunction
---@field MakeGameplayTagQuery GameFunction
---@field MakeLiteralGameplayTag GameFunction
---@field MakeLiteralGameplayTagContainer GameFunction
---@field MatchesAnyTags GameFunction
---@field MatchesTag GameFunction
---@field NotEqual_GameplayTag GameFunction
---@field NotEqual_GameplayTagContainer GameFunction
---@field NotEqual_TagContainerTagContainer GameFunction
---@field NotEqual_TagTag GameFunction
---@field RemoveGameplayTag GameFunction
unreal.gameplay_tag = {}

---@param TagContainer table
---@param Tag table
---@return table TagContainer
function unreal.gameplay_tag.AddGameplayTag(TagContainer, Tag) end

---@param InOutTagContainer table
---@param InTagContainer table
---@return table InOutTagContainer
function unreal.gameplay_tag.AppendGameplayTagContainers(InOutTagContainer, InTagContainer) end

---@param GameplayTagContainer table
---@return table[] GameplayTags
function unreal.gameplay_tag.BreakGameplayTagContainer(GameplayTagContainer) end

---@param TagContainer table
---@param TagQuery table
---@return boolean
function unreal.gameplay_tag.DoesContainerMatchTagQuery(TagContainer, TagQuery) end

---@param TagContainerInterface string
---@param Tag table
---@return boolean
function unreal.gameplay_tag.DoesTagAssetInterfaceHaveTag(TagContainerInterface, Tag) end

---@param A table
---@param B table
---@return boolean
function unreal.gameplay_tag.EqualEqual_GameplayTag(A, B) end

---@param A table
---@param B table
---@return boolean
function unreal.gameplay_tag.EqualEqual_GameplayTagContainer(A, B) end

---@param ActorClass string
---@param GameplayTagQuery table
---@return string[] OutActors
function unreal.gameplay_tag.GetAllActorsOfClassMatchingTagQuery(ActorClass, GameplayTagQuery) end

---@param GameplayTag table
---@return string
function unreal.gameplay_tag.GetDebugStringFromGameplayTag(GameplayTag) end

---@param TagContainer table
---@return string
function unreal.gameplay_tag.GetDebugStringFromGameplayTagContainer(TagContainer) end

---@param TagContainer table
---@return integer
function unreal.gameplay_tag.GetNumGameplayTagsInContainer(TagContainer) end

---@param GameplayTag table
---@return string
function unreal.gameplay_tag.GetTagName(GameplayTag) end

---@param TagContainerInterface string
---@param OtherContainer table
---@return boolean
function unreal.gameplay_tag.HasAllMatchingGameplayTags(TagContainerInterface, OtherContainer) end

---@param TagContainer table
---@param OtherContainer table
---@param bExactMatch boolean
---@return boolean
function unreal.gameplay_tag.HasAllTags(TagContainer, OtherContainer, bExactMatch) end

---@param TagContainer table
---@param OtherContainer table
---@param bExactMatch boolean
---@return boolean
function unreal.gameplay_tag.HasAnyTags(TagContainer, OtherContainer, bExactMatch) end

---@param TagContainer table
---@param Tag table
---@param bExactMatch boolean
---@return boolean
function unreal.gameplay_tag.HasTag(TagContainer, Tag, bExactMatch) end

---@param GameplayTag table
---@return boolean
function unreal.gameplay_tag.IsGameplayTagValid(GameplayTag) end

---@param TagQuery table
---@return boolean
function unreal.gameplay_tag.IsTagQueryEmpty(TagQuery) end

---@param GameplayTags table[]
---@return table
function unreal.gameplay_tag.MakeGameplayTagContainerFromArray(GameplayTags) end

---@param SingleTag table
---@return table
function unreal.gameplay_tag.MakeGameplayTagContainerFromTag(SingleTag) end

---@param TagQuery table
---@return table
function unreal.gameplay_tag.MakeGameplayTagQuery(TagQuery) end

---@param Value table
---@return table
function unreal.gameplay_tag.MakeLiteralGameplayTag(Value) end

---@param Value table
---@return table
function unreal.gameplay_tag.MakeLiteralGameplayTagContainer(Value) end

---@param TagOne table
---@param OtherContainer table
---@param bExactMatch boolean
---@return boolean
function unreal.gameplay_tag.MatchesAnyTags(TagOne, OtherContainer, bExactMatch) end

---@param TagOne table
---@param TagTwo table
---@param bExactMatch boolean
---@return boolean
function unreal.gameplay_tag.MatchesTag(TagOne, TagTwo, bExactMatch) end

---@param A table
---@param B table
---@return boolean
function unreal.gameplay_tag.NotEqual_GameplayTag(A, B) end

---@param A table
---@param B table
---@return boolean
function unreal.gameplay_tag.NotEqual_GameplayTagContainer(A, B) end

---@param A table
---@param B string
---@return boolean
function unreal.gameplay_tag.NotEqual_TagContainerTagContainer(A, B) end

---@param A table
---@param B string
---@return boolean
function unreal.gameplay_tag.NotEqual_TagTag(A, B) end

---@param TagContainer table
---@param Tag table
---@return boolean
---@return table TagContainer
function unreal.gameplay_tag.RemoveGameplayTag(TagContainer, Tag) end
