# OnlineSubsystem

Every function of Unreal's module `OnlineSubsystem` in the game, with what it takes and gives. `--` marks those the game's own Blueprints use.

## TurnBasedMatchInterface

A kind of `Interface`.

```lua
OnMatchEnded(Match: string)
OnMatchReceivedTurn(Match: string, bDidBecomeActive: boolean)
```
