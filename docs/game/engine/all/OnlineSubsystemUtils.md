# OnlineSubsystemUtils

Every function of Unreal's module `OnlineSubsystemUtils` in the game, with what it takes and gives. `--` marks those the game's own Blueprints use.

## AchievementBlueprintLibrary

A kind of `BlueprintFunctionLibrary`. `unreal.achievement`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Plugins/OnlineSubsystemUtils/UAchievementBlueprintLibrary?application_version=4.27).

```lua
GetCachedAchievementDescription(PlayerController: PlayerController, AchievementID: name) -> bFoundID: boolean, Title: text, LockedDescription: text, UnlockedDescription: text, bHidden: boolean
GetCachedAchievementProgress(PlayerController: PlayerController, AchievementID: name) -> bFoundID: boolean, Progress: number
```

## AchievementQueryCallbackProxy

A kind of `OnlineBlueprintCallProxyBase`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Plugins/OnlineSubsystemUtils/UAchievementQueryCallbackProxy?application_version=4.27).

```lua
CacheAchievementDescriptions(PlayerController: PlayerController) -> AchievementQueryCallbackProxy
CacheAchievements(PlayerController: PlayerController) -> AchievementQueryCallbackProxy
```

## AchievementWriteCallbackProxy

A kind of `OnlineBlueprintCallProxyBase`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Plugins/OnlineSubsystemUtils/UAchievementWriteCallbackProxy?application_version=4.27).

```lua
WriteAchievementProgress(PlayerController: PlayerController, AchievementName: name, Progress: number, UserTag: integer) -> AchievementWriteCallbackProxy
```

## ConnectionCallbackProxy

A kind of `OnlineBlueprintCallProxyBase`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Plugins/OnlineSubsystemUtils/UConnectionCallbackProxy?application_version=4.27).

```lua
ConnectToService(PlayerController: PlayerController) -> ConnectionCallbackProxy
```

## CreateSessionCallbackProxy

A kind of `OnlineBlueprintCallProxyBase`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Plugins/OnlineSubsystemUtils/UCreateSessionCallbackProxy?application_version=4.27).

```lua
CreateSession(PlayerController: PlayerController, PublicConnections: integer, bUseLAN: boolean) -> CreateSessionCallbackProxy
```

## DestroySessionCallbackProxy

A kind of `OnlineBlueprintCallProxyBase`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Plugins/OnlineSubsystemUtils/UDestroySessionCallbackProxy?application_version=4.27).

```lua
DestroySession(PlayerController: PlayerController) -> DestroySessionCallbackProxy
```

## EndMatchCallbackProxy

A kind of `OnlineBlueprintCallProxyBase`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Plugins/OnlineSubsystemUtils/UEndMatchCallbackProxy?application_version=4.27).

```lua
EndMatch(PlayerController: PlayerController, MatchActor: Interface, MatchID: string, LocalPlayerOutcome: EMPMatchOutcome, OtherPlayersOutcome: EMPMatchOutcome) -> EndMatchCallbackProxy
```

Values: [`EMPMatchOutcome`](../values.md#empmatchoutcome).

## EndTurnCallbackProxy

A kind of `OnlineBlueprintCallProxyBase`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Plugins/OnlineSubsystemUtils/UEndTurnCallbackProxy?application_version=4.27).

```lua
EndTurn(PlayerController: PlayerController, MatchID: string, TurnBasedMatchInterface: Interface) -> EndTurnCallbackProxy
```

## FindSessionsCallbackProxy

A kind of `OnlineBlueprintCallProxyBase`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Plugins/OnlineSubsystemUtils/UFindSessionsCallbackProxy?application_version=4.27).

```lua
FindSessions(PlayerController: PlayerController, MaxResults: integer, bUseLAN: boolean) -> FindSessionsCallbackProxy
GetCurrentPlayers(result: BlueprintSessionResult) -> integer
GetMaxPlayers(result: BlueprintSessionResult) -> integer
GetPingInMs(result: BlueprintSessionResult) -> integer
GetServerName(result: BlueprintSessionResult) -> string
```

Values: [`BlueprintSessionResult`](../values.md#blueprintsessionresult).

## FindTurnBasedMatchCallbackProxy

A kind of `OnlineBlueprintCallProxyBase`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Plugins/OnlineSubsystemUtils/UFindTurnBasedMatchCallbackProxy?application_version=4.27).

```lua
FindTurnBasedMatch(PlayerController: PlayerController, MatchActor: Interface, MinPlayers: integer, MaxPlayers: integer, PlayerGroup: integer, ShowExistingMatches: boolean) -> FindTurnBasedMatchCallbackProxy
```

## InAppPurchaseCallbackProxy

A kind of [`Object`](CoreUObject.md#object).

```lua
CreateProxyObjectForInAppPurchase(PlayerController: PlayerController, ProductRequest: InAppPurchaseProductRequest) -> InAppPurchaseCallbackProxy
```

Values: [`InAppPurchaseProductRequest`](../values.md#inapppurchaseproductrequest).

## InAppPurchaseCallbackProxy2

A kind of [`Object`](CoreUObject.md#object). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Plugins/OnlineSubsystemUtils/UInAppPurchaseCallbackProxy2?application_version=4.27).

```lua
CreateProxyObjectForInAppPurchase(PlayerController: PlayerController, ProductRequest: InAppPurchaseProductRequest2) -> InAppPurchaseCallbackProxy2
CreateProxyObjectForInAppPurchaseQueryOwned(PlayerController: PlayerController) -> InAppPurchaseCallbackProxy2
CreateProxyObjectForInAppPurchaseUnprocessedPurchases(PlayerController: PlayerController) -> InAppPurchaseCallbackProxy2
```

Values: [`InAppPurchaseProductRequest2`](../values.md#inapppurchaseproductrequest2).

## InAppPurchaseQueryCallbackProxy

A kind of [`Object`](CoreUObject.md#object).

```lua
CreateProxyObjectForInAppPurchaseQuery(PlayerController: PlayerController, ProductIdentifiers: list of string) -> InAppPurchaseQueryCallbackProxy
```

## InAppPurchaseQueryCallbackProxy2

A kind of [`Object`](CoreUObject.md#object).

```lua
CreateProxyObjectForInAppPurchaseQuery(PlayerController: PlayerController, ProductIdentifiers: list of string) -> InAppPurchaseQueryCallbackProxy2
```

## InAppPurchaseRestoreCallbackProxy

A kind of [`Object`](CoreUObject.md#object).

```lua
CreateProxyObjectForInAppPurchaseRestore(ConsumableProductFlags: list of InAppPurchaseProductRequest, PlayerController: PlayerController) -> InAppPurchaseRestoreCallbackProxy
```

Values: [`InAppPurchaseProductRequest`](../values.md#inapppurchaseproductrequest).

## InAppPurchaseRestoreCallbackProxy2

A kind of [`Object`](CoreUObject.md#object).

```lua
CreateProxyObjectForInAppPurchaseRestore(ConsumableProductFlags: list of InAppPurchaseProductRequest2, PlayerController: PlayerController) -> InAppPurchaseRestoreCallbackProxy2
```

Values: [`InAppPurchaseProductRequest2`](../values.md#inapppurchaseproductrequest2).

## JoinSessionCallbackProxy

A kind of `OnlineBlueprintCallProxyBase`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Plugins/OnlineSubsystemUtils/UJoinSessionCallbackProxy?application_version=4.27).

```lua
JoinSession(PlayerController: PlayerController, SearchResult: BlueprintSessionResult) -> JoinSessionCallbackProxy
```

Values: [`BlueprintSessionResult`](../values.md#blueprintsessionresult).

## LeaderboardBlueprintLibrary

A kind of `BlueprintFunctionLibrary`. `unreal.leaderboard`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Plugins/OnlineSubsystemUtils/ULeaderboardBlueprintLibrary?application_version=4.27).

```lua
WriteLeaderboardInteger(PlayerController: PlayerController, StatName: name, StatValue: integer) -> boolean
```

## LeaderboardFlushCallbackProxy

A kind of [`Object`](CoreUObject.md#object). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Plugins/OnlineSubsystemUtils/ULeaderboardFlushCallbackProxy?application_version=4.27).

```lua
CreateProxyObjectForFlush(PlayerController: PlayerController, SessionName: name) -> LeaderboardFlushCallbackProxy
```

## LeaderboardQueryCallbackProxy

A kind of [`Object`](CoreUObject.md#object). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Plugins/OnlineSubsystemUtils/ULeaderboardQueryCallbackProxy?application_version=4.27).

```lua
CreateProxyObjectForIntQuery(PlayerController: PlayerController, StatName: name) -> LeaderboardQueryCallbackProxy
```

## LogoutCallbackProxy

A kind of [`BlueprintAsyncActionBase`](Engine.md#blueprintasyncactionbase). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Plugins/OnlineSubsystemUtils/ULogoutCallbackProxy?application_version=4.27).

```lua
Logout(PlayerController: PlayerController) -> LogoutCallbackProxy
```

## OnlineBeaconClient

A kind of `OnlineBeacon`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Plugins/OnlineSubsystemUtils/AOnlineBeaconClient?application_version=4.27).

```lua
ClientOnConnected()
```

## PartyBeaconClient

A kind of [`OnlineBeaconClient`](OnlineSubsystemUtils.md#onlinebeaconclient). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Plugins/OnlineSubsystemUtils/APartyBeaconClient?application_version=4.27).

```lua
ClientCancelReservationResponse(ReservationResponse: EPartyReservationResult)
ClientReservationResponse(ReservationResponse: EPartyReservationResult)
ClientSendReservationFull()
ClientSendReservationUpdates(NumRemainingReservations: integer)
ServerAddOrUpdateReservationRequest(SessionId: string, Reservation: PartyReservation)
ServerCancelReservationRequest(PartyLeader: UniqueNetIdRepl)
ServerRemoveMemberFromReservationRequest(SessionId: string, ReservationUpdate: PartyReservation)
ServerReservationRequest(SessionId: string, Reservation: PartyReservation)
ServerUpdateReservationRequest(SessionId: string, ReservationUpdate: PartyReservation)
```

Values: [`EPartyReservationResult`](../values.md#epartyreservationresult), [`PartyReservation`](../values.md#partyreservation), [`UniqueNetIdRepl`](../values.md#uniquenetidrepl).

## QuitMatchCallbackProxy

A kind of `OnlineBlueprintCallProxyBase`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Plugins/OnlineSubsystemUtils/UQuitMatchCallbackProxy?application_version=4.27).

```lua
QuitMatch(PlayerController: PlayerController, MatchID: string, Outcome: EMPMatchOutcome, TurnTimeoutInSeconds: integer) -> QuitMatchCallbackProxy
```

Values: [`EMPMatchOutcome`](../values.md#empmatchoutcome).

## ShowLoginUICallbackProxy

A kind of [`BlueprintAsyncActionBase`](Engine.md#blueprintasyncactionbase). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Plugins/OnlineSubsystemUtils/UShowLoginUICallbackProxy?application_version=4.27).

```lua
ShowExternalLoginUI(InPlayerController: PlayerController) -> ShowLoginUICallbackProxy
```

## SpectatorBeaconClient

A kind of [`OnlineBeaconClient`](OnlineSubsystemUtils.md#onlinebeaconclient). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Plugins/OnlineSubsystemUtils/ASpectatorBeaconClient?application_version=4.27).

```lua
ClientCancelReservationResponse(ReservationResponse: ESpectatorReservationResult)
ClientReservationResponse(ReservationResponse: ESpectatorReservationResult)
ClientSendReservationFull()
ClientSendReservationUpdates(NumRemainingReservations: integer)
ServerCancelReservationRequest(Spectator: UniqueNetIdRepl)
ServerReservationRequest(SessionId: string, Reservation: SpectatorReservation)
```

Values: [`ESpectatorReservationResult`](../values.md#espectatorreservationresult), [`SpectatorReservation`](../values.md#spectatorreservation), [`UniqueNetIdRepl`](../values.md#uniquenetidrepl).

## TestBeaconClient

A kind of [`OnlineBeaconClient`](OnlineSubsystemUtils.md#onlinebeaconclient). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Plugins/OnlineSubsystemUtils/ATestBeaconClient?application_version=4.27).

```lua
ClientPing()
ServerPong()
```

## TurnBasedBlueprintLibrary

A kind of `BlueprintFunctionLibrary`. `unreal.turn_based`. [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Plugins/OnlineSubsystemUtils/UTurnBasedBlueprintLibrary?application_version=4.27).

```lua
GetIsMyTurn(PlayerController: PlayerController, MatchID: string) -> bIsMyTurn: boolean
GetMyPlayerIndex(PlayerController: PlayerController, MatchID: string) -> PlayerIndex: integer
GetPlayerDisplayName(PlayerController: PlayerController, MatchID: string, PlayerIndex: integer) -> PlayerDisplayName: string
RegisterTurnBasedMatchInterfaceObject(PlayerController: PlayerController, Object: Object)
```

## VoipListenerSynthComponent

A kind of [`SynthComponent`](AudioMixer.md#synthcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Plugins/OnlineSubsystemUtils/UVoipListenerSynthComponent?application_version=4.27).

```lua
IsIdling() -> boolean
```
