# Infinifusion modding wiki

Hi, I'm mugenrei. I made Infinifusion because I was tired of my SMT V: Vengeance
mods fighting each other. Two mods that both touch `DevilAssetTable` used to mean
two `.pak` files replacing the same table, and only one of them wins. With
Infinifusion a mod says "change this row" or "set this field" in a small JSON
file, and the game's own tables get edited in memory when they load. Two mods
can change different rows of the same table and both work.

This wiki is how I make my own mods, written up so you can do the same. Most
pages start from a real mod of mine and walk through it.

## What you can change with JSON

- **Data tables**: cameras, Demon Haunt settings, which model a demon uses, and so on.
- **Game text**: demon names, compendium profiles, skill descriptions.
- **Binary tables** (the game calls them TBCR): demon stats, skills, fusion recipes, demon portraits.
- **Blueprint properties**: things like a demon's scale or attack reach, or the free camera's limits.

What JSON can't do is add new models, textures or animations. Those still go
in a `.pak` like always. A new demon is usually a `.pak` with the assets plus
an Infinifusion mod that wires them into the game's tables.

## Where to start

1. [Getting started](getting-started.md): install it and make a first tiny mod.
2. Pick the case closest to what you want:
   - [Renaming a demon](cases/rename-a-demon.md)
   - [Resizing a demon and fixing its cameras](cases/resize-a-demon.md)
   - [Rebalancing skills](cases/skill-tweaks.md)
   - [Changing the Demon Haunt free camera](cases/freecam.md)
   - [Adding a whole new demon](cases/new-demon.md)
3. Look things up in the reference pages and the per-table pages in the sidebar.

The exact rules for every field are in
[MOD-FORMAT.md](https://github.com/mugenrei/infinifusion/blob/master/MOD-FORMAT.md).
The wiki explains, that file is the spec.

## Good to know

- It works with the Steam version, build 17140961. I haven't tested anything else.
- It never touches your saves.
- It doesn't need UE4SS or any other loader. It's one `winmm.dll`.
- If something doesn't work, the log will usually tell you why. See
  [When things go wrong](troubleshooting.md).
