# Moving a mod from 1.x

Mods made for Infinifusion 1.0, 1.1 and 1.2 do not load any more. The log says `left out` and what it did
not know. The data is the same, only the way to write it changed, and most mods take a few minutes.

I changed it because JSON, Lua and C++ each had their own way to say the same thing. Now there is one, and
the files are shorter.

## An example

Before, two files and a list of them:

```text
mod.json    { "schema_version": 1, "id": "me.mod", "patches": ["haunt.json"] }

haunt.json  { "schema_version": 1, "asset_type": "data_table",
              "table": "/Game/Blueprints/Map/Garden/Tables/GardenDevilParamTable.GardenDevilParamTable",
              "rows": [ { "row": "0225_ネコショウグン", "fields": { "DevilScale": 1 } } ] }
```

Now:

`haunt-scale/mod.json`:

```json
{ "id": "me.mod" }
```

`haunt-scale/haunt.json`:

```json
{ "unreal.data_table": [
    { "asset": "/Game/Blueprints/Map/Garden/Tables/GardenDevilParamTable",
      "row": "0225_ネコショウグン",
      "set": { "DevilScale": 1 } } ] }
```

## mod.json

Remove `schema_version` and `patches`. Every `.json` in the folder is read now, so move files you do not
want out of it. `id`, `name`, `version`, `enabled` and `priority` stay as they are.

If the mod had a script with an `id` of its own, that id is gone: the script belongs to the folder's mod.

## The files

A file is now the service's name with a list. One file can hold more than one service.

| 1.x `asset_type` | Now |
| --- | --- |
| `data_table` | `unreal.data_table` |
| `script_message` | `smtvv.script_message` |
| `tbcr` | `smtvv.tbcr` |
| `blueprint_properties` | `unreal.object` |

Each entry of `rows`, `definitions` or `edits` becomes one entry of the list, and says itself which
asset it is for.

**Tables and text**

| 1.x | Now |
| --- | --- |
| `table` | `asset` |
| `fields` | `set` |
| `"op": "remove"` | `"remove": true` |
| `/Game/X/Table.Table` | `/Game/X/Table` is enough. The long form still works. |
| `Camera_FOV_12_706467AF40ACBCF117A47CBACC9E162F` | `Camera_FOV` is enough. The long form still works. |
| `{ "$type": "text", "value": "Mugen" }` | `"Mugen"` is enough. The long form still works, and text per language still needs it. |

**Binary tables**

| 1.x | Now |
| --- | --- |
| `"entry": { "index": 1003 }` | `"entry": 1003` |
| `"entry": { "index": { "$id": "demon" } }` | `"entry": { "$id": "demon" }` |
| `"writes": [ { "property": "level", "value": 10 } ]` | `"set": { "level": 10 }` |
| `"writes": [ { "offset": 44, "type": "u8", "value": 2 } ]` | `"raw": [ { "offset": 44, "type": "u8", "value": 2 } ]` |
| `id` on every edit | `id` only for a new record. An edit with an `entry` has none. |

**Blueprints**

| 1.x | Now |
| --- | --- |
| `"selector": "defaults"` | `"defaults": true` |
| `"selector": "component:CharaParam"` | `"component": "CharaParam"` |
| `"edits": [ { "property": "m_NkmScale", "value": 1 } ]` | `"set": { "m_NkmScale": 1 }` |
| `"restore_policy": "none"` | `"restore": false` |
| `"drift_policy": "persistent_overlay"` | `"persistent": true` |

## Scripts

`main.lua` returns nothing now. What was inside `initialize` stands in the file itself.

| 1.x | Now |
| --- | --- |
| `return { id = ..., initialize = function() ... end }` | Just the lines that were inside. |
| `infinifusion.register("smtvv.unit_cap", fn)` | `smtvv.unit_cap.on(fn)` |
| `infinifusion.register("unreal.function.post", "/Script/Project.BPL_GodParameter.GodParameterSkillLearning", fn)` | `smtvv.god_parameter.GodParameterSkillLearning.on("post", fn)` |
| `infinifusion.register("infinifusion.tick", fn)` | `infinifusion.tick.on(fn)` |
| `ctx:get("hp_percent")`, `ctx:set("hp_percent", 15)` | `ctx.hp_percent`, `ctx.hp_percent = 15` |
| `ctx:invoke { object = "/Script/Project.BPL_EventFlag", name = "CheckEventFlagValue", ... }` | `smtvv.event_flag.CheckEventFlagValue(801)` |
| Text answers: `"True"`, `"801"` | Real values: `true`, `801` |
| `[API] LuaMods` in the ini | Gone. `"enabled": false` in `mod.json` turns a mod off. |

An error in a callback no longer switches it off after three frames. It runs again the next time.

[Your first script](lua/first-script.md) starts from zero.

## Native plugins

A DLL built for 1.x has to be built again with the new headers, and its code changes: `sdk.hpp` has the same shape as Lua now.
[Native plugins](native-plugins.md) shows a whole one.

## What stays

- `infinifusion-ids.json` and the numbers in it, as long as the mod keeps its `id` and its labels.
- `infinifusion.ini` from 1.0 or later.
- Your `.pak` files.

When the log says something you do not know, [When things go wrong](troubleshooting.md) has the usual lines.
