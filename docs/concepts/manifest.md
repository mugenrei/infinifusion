# How a mod works

A mod is one folder inside the mods folder. This page is about the folder: what is in it, who wins
when two mods want the same thing, and when a change shows.

## The folder

```text
~mods\Infinifusion\
  my-mod\
    mod.json      who the mod is
    names.json    what it changes
    cameras.json  more of what it changes
    main.lua      optional: a script
```

Every `.json` next to `mod.json` is read, in the order of the file names. Files in deeper folders are
not read, which is a good place for something you are still working on.

A folder needs a `mod.json`, even if it has only a script.

## mod.json

`big-pixie/mod.json`:

```json
{
  "id": "yourname.big-pixie",
  "name": "Big Pixie",
  "version": "1.0.0",
  "priority": 10,
  "enabled": true
}
```

Only `id` is required.

- **`id`** never changes after you release the mod. The numbers Infinifusion
  [picks for your mod](new-entries.md) are kept under it.
- **`name`** and **`version`** are for people. The log shows the version.
- **`priority`** decides who wins, see below. Without it, it is 0.
- **`enabled`**: `false` turns the mod off.

Anything else in the file is refused, so a typo in a field name does not go unnoticed.

## All or nothing

A mod loads whole or not at all. A missing comma, an unknown service or a field that a service does not
have leaves the whole mod out, and the log says which file and why. Every other mod still loads. That way
nobody gets half a demon.

Some mistakes only show when the game loads the asset, such as a field name the table does not have.
Then that one row is left out, and the log says so.

## Two mods, one value

Two mods can change the same table, and even the same row, as long as they change different fields. When
both want the same field, the one with the higher `priority` wins. With the same priority, the folder
whose name sorts later wins. The log names both sides:

```text
[API] example.length: length.json: unreal.data_table[0]: state=Shadowed error=None won by yourname.camera
```

`Shadowed` means "another mod has this one". If the winner is removed, yours takes over.

What counts as the same thing is in the
[reference](../REFERENCE.md#ownership-and-conflicts).

## Only if it is what I think it is

`expect` says what the game must hold before you change it. This changes the camera only while its
field of view is the game's own 65:

`big-pixie/camera.json`:

```json
{ "unreal.data_table": [
    { "asset": "/Game/Blueprints/Character/Base/PlayerCameraInitParamTbl",
      "row": "NewRow_",
      "expect": { "Camera_FOV": 65 },
      "set": { "Camera_FOV": 95 } } ] }
```

I use it where a wrong row would be worse than no change, and to be sure a row exists: without `expect`,
a row name with a typo makes a **new** row.

## When a change shows

Infinifusion takes a changed file while the game runs, by itself or with **F6**. What you see then
depends on when the game reads that data:

| What you changed | Read again |
| --- | --- |
| A status screen camera | Each time you open the screen |
| A demon's Blueprint: scale, reach | When the game makes the next one: another area, another battle |
| A demon's name in the party menu | After a restart |
| `main.lua` | At once: it runs again from the top, and what the old one changed is taken back |
| Anything the game copied when it started | After a restart |

When in doubt: reopen the menu, then change area, then restart.

If you save a broken file while the game runs, the last version that worked stays in use, and the log says
`kept its previous version`.

The exact rules are in the reference: [a mod](../REFERENCE.md#a-mod) and
[when a change reaches the game](../REFERENCE.md#when-a-change-reaches-the-game).
