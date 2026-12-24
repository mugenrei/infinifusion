# Saves that came with the makers' game

`smtvv.save_load_rom`, the game's `BPL_SaveLoadROM`.

| Function | What it does |
| --- | --- |
| [`SaveLoadROM_Load`](#saveloadrom_load) | Loads a save that is an asset of the game. |
| [`SaveLoadROM_LoadObject`](#saveloadrom_loadobject) | Loads a save that is an asset of the game. The makers' menu used it. |

### SaveLoadROM_Load

Loads a save that is an asset of the game.

```lua
smtvv.save_load_rom.SaveLoadROM_Load(pAsset: MMIAsset)
```

| Takes | Type | |
| --- | --- | --- |
| `pAsset` | MMIAsset | the asset |

**Called by** no Blueprint of the game.

*Read in its code.*

### SaveLoadROM_LoadObject

Loads a save that is an asset of the game. The makers' menu used it.

```lua
smtvv.save_load_rom.SaveLoadROM_LoadObject(pObject: Object)
```

| Takes | Type | |
| --- | --- | --- |
| `pObject` | Object | the asset |

**Called by** 1 function of the game's Blueprints, in `BP_DebugLoadRom`.

*Read in its code. From the game's own Blueprints that use it.*
