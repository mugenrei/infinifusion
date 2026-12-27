# Your first mod

Let's rename Pixie. It is the smallest change you can see in the game, and everybody has met her.
Infinifusion must be [installed](install.md) already. You need a text editor, nothing else.

## 1. Make the folder

In the mods folder, `Project\Content\Paks\~mods\Infinifusion`, make a folder `my-first-mod`.
Everything of your mod goes in it.

## 2. Say who the mod is

`my-first-mod/mod.json`:

```json
{ "id": "yourname.first-mod", "name": "My first mod" }
```

The `id` is the mod's own name, and no two mods may share one, so put your name in it.

## 3. Say what it changes

`my-first-mod/names.json`:

```json
{ "smtvv.script_message": [
    { "asset": "/Game/Blueprints/Gamedata/BinTable/Common/CharacterName",
      "label": "CHR_NAME_059_PIXIE",
      "set": { "MessageTextPages": [ "Mugen" ] } } ] }
```

Read it from the outside in:

- `smtvv.script_message` is the **service**: the part of Infinifusion that changes game text.
- `asset` is the game file the text is in.
- `label` is the entry in that file. 059 is Pixie's demon ID.
- `set` is what the entry should hold. A name is one page of text.

Every JSON mod looks like this: a service, then a list of changes, each with the place and the new
values. The file's name is up to you, and a mod can have as many files as you like.

## 4. Look at it

Start the game and load a save where Pixie is in your party. In the party menu she is called Mugen.

Then close the game and look for your mod in `infinifusion.log`, next to `winmm.dll`:

```text
[API] yourname.first-mod: started: 1 JSON definitions
```

If the line says `left out` instead, it also says which file and why.
[When things go wrong](troubleshooting.md) has the usual reasons.

## Change it while the game runs

Leave the game open, change a value in a file and save it. Infinifusion sees it and uses the new
version. **F6** does the same right away.

What you see then depends on when the game reads the data. A name is read when the game starts, so
Pixie keeps the old one until a restart. A camera on the status screen is read every time you open
the screen, so there you save, reopen it and look. That is how I find most numbers.
[When a change shows](concepts/manifest.md#when-a-change-shows) has the details.

## Where do the names come from?

You need two things for any change: the asset's path, and the names inside it.

- For the common tables, the pages under **Tables** in the sidebar have them, ready to copy.
- For IDs and labels there are [lists you can filter](ids/README.md).
- For everything else I use [FModel](https://fmodel.app) to look into the game's paks. The path is what
  FModel shows, starting with `/Game/`. A field that shows as
  `MsgAsset_2_BE129CF040410E30C604E1A9FAB1549C` can be written `MsgAsset`.

A table can also be one the game never reads. I once changed a camera table that only the debug menu uses, and wondered for
a while. If the log says your change is in and nothing looks different, that is worth a thought.

Copy names, don't type them. A row name like `0225_ネコショウグン` is hard to type right.

Next: [how a mod works](concepts/manifest.md), or straight to a [guide](cases/README.md).
