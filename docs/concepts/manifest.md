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
    tables.lua    optional: more of the script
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
- **`needs`**: other mods this one can't do without, [below](#a-mod-that-needs-another).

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
whose name sorts later wins, or the mod that [needs](#a-mod-that-needs-another) the other. The log names both sides:

```text
[API] example.camera: wide.json: smtvv.tbcr[0]: state=Shadowed error=None won by yourname.big-pixie
```

`Shadowed` means "another mod has this one". If the winner is removed, yours takes over.

What counts as the same thing is in the
[reference](../REFERENCE.md#ownership-and-conflicts).

## A mod that needs another

A patch for somebody's overhaul makes no sense without the overhaul. Say so, with the lowest version that will do:

```json
{ "id": "yourname.overhaul-patch", "needs": { "author.overhaul": "1.2" } }
```

Without that mod, or with an older version of it, yours stays out, and the log says why. It starts by itself when the other one is
there. With the same priority yours wins over it, whatever the folders are called. `"0"` takes any version.

Scripts can also use what another mod offers: [functions for other mods](../REFERENCE.md#functions-for-other-mods).

## Let the player choose

Instead of three versions of your mod, make one with a setting:

`big-pixie/camera.json`:

```json
{ "infinifusion.setting": [
    { "setting": "fov", "name": "Field of view", "default": 80, "min": 60, "max": 120 } ],
  "smtvv.tbcr": [
    { "asset": "camera_settings", "table": "map_presets", "entry": "all",
      "set": { "standard.fov": { "$setting": "fov" } } } ] }
```

The player finds it in `infinifusion-mods.ini`, with your text, and what they write there stays when they get your next version.
A setting can also switch whole files on and off, with `when`. All of it: [infinifusion.setting](../REFERENCE.md#infinifusionsetting).

## Only if it is what I think it is

`expect` says what the game must hold before you change it. This changes the camera of the large maps only while its
field of view is the game's own 60:

```json
{ "smtvv.tbcr": [
    { "asset": "camera_settings", "table": "map_presets", "entry": 1,
      "expect": { "standard.fov": 60 },
      "set": { "standard.fov": 80 } } ] }
```

I use it where a wrong entry would be worse than no change. In a data table it also makes sure that the row exists: without
`expect`, a row name with a typo makes a **new** row.

## When a change shows

Infinifusion takes a changed file while the game runs, by itself or with **F6**. What you see then
depends on when the game reads that data:

| What you changed | Read again |
| --- | --- |
| A status screen camera | Each time you open the screen |
| A demon's Blueprint: scale, reach | When the game makes the next one: another area, another battle |
| A demon's name in the party menu | After a restart |
| The camera while you walk | After a restart |
| `main.lua` and the script's other files | At once: it runs again from the top, and what the old one changed is taken back |
| Anything the game copied when it started | After a restart |

When in doubt: reopen the menu, then change area, then restart.

If you save a broken file while the game runs, the last version that worked stays in use, and the log says
`kept its previous version`.

The exact rules are in the reference: [a mod](../REFERENCE.md#a-mod) and
[when a change reaches the game](../REFERENCE.md#when-a-change-reaches-the-game).
