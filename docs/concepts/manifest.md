# mod.json

Every mod is a folder directly inside `~mods\Infinifusion\` with a `mod.json` in it.
Folders without one are ignored, and so are folders nested deeper.

```json
{
  "schema_version": 1,
  "id": "com.mugenrei.zanni",
  "name": "Zanni",
  "version": "1.0",
  "enabled": true,
  "priority": 200,
  "patches": ["nkm-base.json", "name.json"]
}
```

- `schema_version`: always `1`.
- `id`: your mod's unique name. I use `com.<me>.<mod>` so it never clashes with
  anyone else's. It's also what `$id` numbers are recorded under, so don't change
  it after release.
- `name`: what the log shows. Optional.
- `version`: for you and your users. Infinifusion ignores it.
- `enabled`: `false` turns the mod off without deleting it.
- `priority`: when two mods set the same value, the higher number wins and the log
  says who won. Default is 0.
- `patches`: your patch files, relative to the folder. Files not listed aren't read,
  which is handy for keeping a work-in-progress file around.

Folder names don't matter to Infinifusion. I number mine (`100-zanni`,
`120-morrigan`) so they sort nicely in Explorer, but who wins a conflict comes
from `priority`, not the folder name.

## All or nothing

A mod is used whole or not at all. One broken file (a missing comma, a field name
that doesn't exist, a path outside the folder) leaves the whole mod out, and the
log says which file and why. Every other mod still loads. That way you never end
up with half a demon in your game.

The exact rules are in
[MOD-FORMAT.md](https://github.com/mugenrei/infinifusion/blob/master/MOD-FORMAT.md).
