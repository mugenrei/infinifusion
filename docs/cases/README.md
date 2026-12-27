# Guides

Each guide is one whole mod, step by step, with why it is done that way. Most of them come from mods of
mine. Copy the files, change the numbers, and you have a start for your own.

**With JSON only**

- [Renaming a demon](rename-a-demon.md): game text, and a name per language.
- [Resizing a demon and fixing its cameras](resize-a-demon.md): a Blueprint, three tables, and how I find
  good numbers with the game open.
- [Rebalancing skills](skill-tweaks.md): the game's binary tables, and the text that goes with a skill.
- [The Demon Haunt free camera](freecam.md): the settings inside a Blueprint.
- [Adding a new demon](new-demon.md): a whole demon in one file, and what goes in the pak when she gets a model of her own.

**With a script**

- [HP above 999](hp-cap.md): a fixed cap in one line of JSON, then a cap that follows the demon's own skills.
- [A gift when a save loads](save-loaded.md): the script waits for the game to do something, asks it a
  question and calls one of its functions.
- [Battles](../lua/battles.md): short scripts that change a hit, order an extra action, or decide what an enemy does.
- [A new Miracle](new-miracle.md): JSON for the Miracle, its name and its text, Lua for what it does.
- [A First Request](first-request.md): a small quest. An NPC asks for something, the save remembers it, and
  there is a reward.

New here? Do [your first mod](../getting-started.md) before.
