# AndroidPermission

Every function of Unreal's module `AndroidPermission` in the game, with what it takes and gives. `--` marks those the game's own Blueprints use.

## AndroidPermissionFunctionLibrary

A kind of `BlueprintFunctionLibrary`. `unreal.android_permission`.

```lua
AcquirePermissions(Permissions: list of string) -> AndroidPermissionCallbackProxy
CheckPermission(permission: string) -> boolean
```
