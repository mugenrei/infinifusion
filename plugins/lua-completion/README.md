# Completion for Lua mods

With these files an editor completes the names of a Lua mod, shows what each function does and takes, and marks a wrong name before the game runs.

- `infinifusion.lua`: Infinifusion's own names.
- `smtvv/`: the 2,433 functions of the game's libraries, one file for each library, and the values they take.
- `unreal/`: the functions of Unreal's 61 libraries under `unreal`.

They are only for the editor. Do not copy them into a mod.

In Visual Studio Code, install the extension **Lua** (by sumneko), open the folder with your mods and put this in its `.vscode/settings.json`:

```json
{
  "Lua.runtime.version": "Lua 5.4",
  "Lua.workspace.library": ["C:/path/to/lua-completion"],
  "Lua.runtime.builtin": { "io": "disable", "os": "disable", "debug": "disable", "package": "disable", "coroutine": "disable" }
}
```

Every editor that uses the Lua language server (LuaLS) takes the same settings. The descriptions are those of [the game's functions](../../docs/game/README.md) and [Unreal's](../../docs/game/engine/README.md).
