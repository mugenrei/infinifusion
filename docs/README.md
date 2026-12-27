# Make mods for SMT V: Vengeance

Hi, I'm mugenrei. I made Infinifusion because I was tired of my mods fighting each other. Two mods
that both touch `DevilAssetTable` used to mean two `.pak` files replacing the same table, and only
one of them won.

With Infinifusion a mod says "change this row" or "set this field" in a small JSON file, and the
game's own data is changed in memory when it loads. Two mods can change different rows of the same
table and both work. When a mod needs a rule and not only a value, it can have a Lua script that
reacts to the game while you play.

This is a whole file of a mod. It renames Pixie:

```json
{ "smtvv.script_message": [
    { "asset": "/Game/Blueprints/Gamedata/BinTable/Common/CharacterName",
      "label": "CHR_NAME_059_PIXIE",
      "set": { "MessageTextPages": [ "Mugen" ] } } ] }
```

And this is a whole script. The Nahobino takes half the damage in every battle:

```lua
smtvv.battle.hit.on("post", function(hit)
    if hit.target.place == 0 then hit.damage = hit.damage / 2 end
end)
```

## Where to go

- [Install it](install.md)
  Steam or Switch, and how to add mods made by others.
- [Make a first mod](getting-started.md)
  Two small files, and a name in the game is different.
- [Follow a guide](cases/README.md)
  Whole mods, step by step: a bigger demon, stronger skills, a new demon, a new Miracle, a small quest.
- [Find where something lives](concepts/asset-types.md)
  Which kind of asset holds it, and which service changes it.
- [Look up an ID](ids/README.md)
  Demons, skills, items, quests, maps, flags and more, with a filter and copy on click.
- [Look up a function](game/README.md)
  What the game's 2,433 functions do, take and give, and the rules of its battles, fusions and level-ups.
- [Write a script](lua/first-script.md)
  Lua that follows a battle, changes what the game decides, and remembers things in the save.
- [Move an older mod over](from-1x.md)
  Mods for 1.0, 1.1 and 1.2 do not load any more. Most take a few minutes.
- [Read the reference](REFERENCE.md)
  Every field, value, state and error, exactly.

Something doesn't work? [Start with the log](troubleshooting.md).

## Good to know

- It works with the Steam version, build 17140961, and with version 1.0.3 on a Switch with
  Atmosphere. I haven't tested any other version. On the console I have checked the map, menus, battles, fusions and the
  [example quest](cases/first-request.md), always in handheld mode. Docked mode and hours of play are not checked yet.
- It is one `winmm.dll` on Steam. It needs no UE4SS and no other loader.
- It never edits a save you have. What you do in the game with a mod is saved like anything else: a demon you
  fused, an item you got. A mod can also keep something of its own in the saves you make, such as how far its quest
  is. The game loads such a save without Infinifusion too.
- It does not make new models, textures or animations. Those still go in a `.pak`, and
  Infinifusion wires them into the game's tables.
