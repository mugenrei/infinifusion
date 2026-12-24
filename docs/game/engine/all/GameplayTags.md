# GameplayTags

Every function of Unreal's module `GameplayTags` in the game, with what it takes and gives. `--` marks those the game's own Blueprints use.

## BlueprintGameplayTagLibrary

A kind of `BlueprintFunctionLibrary`. `unreal.gameplay_tag`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/GameplayTags/UBlueprintGameplayTagLibrary?application_version=4.27).

```lua
AddGameplayTag(TagContainer: GameplayTagContainer, Tag: GameplayTag) -> TagContainer: GameplayTagContainer
AppendGameplayTagContainers(InOutTagContainer: GameplayTagContainer, InTagContainer: GameplayTagContainer) -> InOutTagContainer: GameplayTagContainer
BreakGameplayTagContainer(GameplayTagContainer: GameplayTagContainer) -> GameplayTags: list of GameplayTag
DoesContainerMatchTagQuery(TagContainer: GameplayTagContainer, TagQuery: GameplayTagQuery) -> boolean
DoesTagAssetInterfaceHaveTag(TagContainerInterface: Interface, Tag: GameplayTag) -> boolean
EqualEqual_GameplayTag(A: GameplayTag, B: GameplayTag) -> boolean
EqualEqual_GameplayTagContainer(A: GameplayTagContainer, B: GameplayTagContainer) -> boolean
GetAllActorsOfClassMatchingTagQuery(ActorClass: class of Actor, GameplayTagQuery: GameplayTagQuery) -> OutActors: list of Actor
GetDebugStringFromGameplayTag(GameplayTag: GameplayTag) -> string
GetDebugStringFromGameplayTagContainer(TagContainer: GameplayTagContainer) -> string
GetNumGameplayTagsInContainer(TagContainer: GameplayTagContainer) -> integer
GetTagName(GameplayTag: GameplayTag) -> name
HasAllMatchingGameplayTags(TagContainerInterface: Interface, OtherContainer: GameplayTagContainer) -> boolean
HasAllTags(TagContainer: GameplayTagContainer, OtherContainer: GameplayTagContainer, bExactMatch: boolean) -> boolean
HasAnyTags(TagContainer: GameplayTagContainer, OtherContainer: GameplayTagContainer, bExactMatch: boolean) -> boolean
HasTag(TagContainer: GameplayTagContainer, Tag: GameplayTag, bExactMatch: boolean) -> boolean
IsGameplayTagValid(GameplayTag: GameplayTag) -> boolean
IsTagQueryEmpty(TagQuery: GameplayTagQuery) -> boolean
MakeGameplayTagContainerFromArray(GameplayTags: list of GameplayTag) -> GameplayTagContainer
MakeGameplayTagContainerFromTag(SingleTag: GameplayTag) -> GameplayTagContainer
MakeGameplayTagQuery(TagQuery: GameplayTagQuery) -> GameplayTagQuery
MakeLiteralGameplayTag(Value: GameplayTag) -> GameplayTag
MakeLiteralGameplayTagContainer(Value: GameplayTagContainer) -> GameplayTagContainer
MatchesAnyTags(TagOne: GameplayTag, OtherContainer: GameplayTagContainer, bExactMatch: boolean) -> boolean
MatchesTag(TagOne: GameplayTag, TagTwo: GameplayTag, bExactMatch: boolean) -> boolean
NotEqual_GameplayTag(A: GameplayTag, B: GameplayTag) -> boolean
NotEqual_GameplayTagContainer(A: GameplayTagContainer, B: GameplayTagContainer) -> boolean
NotEqual_TagContainerTagContainer(A: GameplayTagContainer, B: string) -> boolean
NotEqual_TagTag(A: GameplayTag, B: string) -> boolean
RemoveGameplayTag(TagContainer: GameplayTagContainer, Tag: GameplayTag) -> boolean, TagContainer: GameplayTagContainer
```

Values: [`GameplayTag`](../values.md#gameplaytag), [`GameplayTagContainer`](../values.md#gameplaytagcontainer), [`GameplayTagQuery`](../values.md#gameplaytagquery).

## GameplayTagAssetInterface

A kind of `Interface`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/GameplayTags/UGameplayTagAssetInterface?application_version=4.27).

```lua
GetOwnedGameplayTags() -> TagContainer: GameplayTagContainer
HasAllMatchingGameplayTags(TagContainer: GameplayTagContainer) -> boolean
HasAnyMatchingGameplayTags(TagContainer: GameplayTagContainer) -> boolean
HasMatchingGameplayTag(TagToCheck: GameplayTag) -> boolean
```

Values: [`GameplayTag`](../values.md#gameplaytag), [`GameplayTagContainer`](../values.md#gameplaytagcontainer).
