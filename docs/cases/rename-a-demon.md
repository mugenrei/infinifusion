# Renaming a demon

My Mash mod turns Neko Shogun into Mash from FGO. The new model is in a pak. The rest is Infinifusion, and
the name is the easy part, so let's start there.

## Find the label

Demon names are in one asset, `CharacterName`. Every name is an entry with a label, and the label has the
demon's ID in it. [Demon IDs](../ids/demons.md) lists them all: type "neko" in the box there and click the
label to copy it.

Neko Shogun is demon 225 and his label is `CHR_NAME_225_NEKOSHOGUN`.

## The mod

`mash/mod.json`:

```json
{ "id": "yourname.mash", "name": "Mash" }
```

`mash/name.json`:

```json
{ "smtvv.script_message": [
    { "asset": "/Game/Blueprints/Gamedata/BinTable/Common/CharacterName",
      "label": "CHR_NAME_225_NEKOSHOGUN",
      "set": { "MessageTextPages": [ "Mash" ] } } ] }
```

`MessageTextPages` is a list because dialogue can have more than one page. A name has one.

Some demons share a name: Abdiel is demon 240 and demon 264, and both read the same entry. Rename that and
both change.

## Another name in another language

The file above gives every language the same name. For one name in Japanese and another everywhere else,
write the text like this:

```json
{ "smtvv.script_message": [
    { "asset": "/Game/Blueprints/Gamedata/BinTable/Common/CharacterName",
      "label": "CHR_NAME_225_NEKOSHOGUN",
      "set": { "MessageTextPages": [
        { "$type": "text", "value": { "ja": "マシュ", "default": "Mash" } } ] } } ] }
```

`default` is for every language that is not in the list.

The path is the original asset, `/Game/Blueprints/...`, also when you play in English. The game swaps in
its English copy on its own, and Infinifusion changes the copy the game loaded. A path with `/Game/L10N/`
is refused. More on [Languages](../concepts/languages.md).

## Check it

Restart the game, because it reads names when it starts. Then look at the party menu with Neko Shogun in
your party. In the log, this line says that the name went in:

```text
[INFO] TABLE asset=/Game/Blueprints/Gamedata/BinTable/Common/CharacterName.CharacterName application=1 state=Applied error=None updated=1 added=0 removed=0 fields=1 0 labels refused; elapsed_us=426
```

If it says `added=1` instead, the label has a typo, and there is now a new entry that nobody reads.

Next: [resizing the demon](resize-a-demon.md), the rest of the Mash mod.
