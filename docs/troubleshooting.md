# When things go wrong

Open `infinifusion.log` next to `winmm.dll` (the previous run is in
`infinifusion.previous.log`). Search for your mod's `id`. Here's what the
lines mean and what to do.

## "left out"

```text
JSON mod com.me.my-mod left out: name.json: ...
```

The whole mod wasn't used. The rest of the line says which file and why. Usually
it's one of these:

- A JSON typo: a missing comma, a trailing comma, a missing quote. Paste the file
  into any JSON validator.
- A field name that doesn't exist. Copy names from FModel, tails and all.
- A `/Game/L10N/...` path. Use the original asset, see [Languages](concepts/languages.md).
- An `op` other than `"remove"`. Just leave `op` out.

## "kept its previous version"

You saved a broken file while the game was running. The last version that worked
is still active. Fix the file and save again.

## The mod loads but nothing changes

1. Find the asset in the log. `TABLE asset=...` or `TBCR asset=...` with
   `state=Applied` means your values are in the game's data.
2. No line for it at all? The game hasn't loaded that asset yet. Go to where it's
   used (the menu, the Demon Haunt, a battle).
3. `rows refused` or `labels refused`: a new `$id` entry wasn't free anymore. The
   line above it says which one.
4. `added rows:` lists something you meant to update? The row name has a typo,
   so a new row was added instead.
5. Applied, but the screen still shows the old thing? The game made its own copy
   before your change. Reopen the menu, change area or restart.

## Two mods change the same thing

The one with the higher `priority` wins, and the log says which one won and which
one lost. If you want the other one to win, raise its priority in its `mod.json`.

## Reporting a bug

1. Set `DebugMode=true` in `infinifusion.ini`.
2. Start the game and do whatever goes wrong.
3. Close the game and send me `infinifusion.log`, your mod list and the steps.
4. Set `DebugMode=false` again.

The log has your folder paths in it. Have a look before you post it publicly.
