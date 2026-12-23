# Resizing a demon and fixing its cameras

Mash's model replaces Neko Shogun. But Neko Shogun is a tiny cat, and Mash is a nice girl! The game scales
the cat up a bit, films it with cameras made for a cat and gives it a short reach. So the mod fixes a few
things, in more than one place. That is typical for SMT V.

The files go in the folder from [renaming a demon](rename-a-demon.md):

`mash/mod.json`:

```json
{ "id": "yourname.mash", "name": "Mash" }
```

## 1. Scale and reach, in the Blueprint

Each demon has a Blueprint. Neko Shogun's is `Dev225`. In it is a component, `CharaParam`, with the scale,
the size for the battle camera and the attack settings.

`mash/blueprint.json`:

```json
{ "unreal.object": [
    { "object": "/Game/Blueprints/Character/Devil/Dev225/Dev225.Dev225_C",
      "component": "CharaParam",
      "class": "/Script/Project.CharaParamComponent",
      "set": {
        "m_NkmScale": 1.0,
        "m_AttackReach": 250,
        "m_AttackHitStampType": "E_SKILL_HIT_STAMP_TYPE_SLASH",
        "m_BattleCamCategory": { "$type": "localized_text", "namespace": "",
                                 "key": "A107B06544F2BCF12C4DBE813F2FA8B2", "source": "M" }
      } } ] }
```

- `object` is the Blueprint's class. Its path ends in `_C`.
- `component` picks the component by its name.
- `class` is a safety check: if what is found is not a `CharaParamComponent`, nothing is written.
- `m_BattleCamCategory` is the size class for the battle camera, S for the cat. It is a text the game already
  has, so I give its key, which I copied from an M-sized demon in FModel.

This changes the template the game makes demons from. A demon that already stands in front of you stays as it
is; the next one is new. [Blueprint properties](../concepts/blueprint-properties.md) explains the rest.

## 2. Scale in the Demon Haunt

The Demon Haunt has its own scale for each demon, in a table. Neko Shogun is 1.28 there.

`mash/haunt.json`:

```json
{ "unreal.data_table": [
    { "asset": "/Game/Blueprints/Map/Garden/Tables/GardenDevilParamTable",
      "row": "0225_ネコショウグン",
      "set": { "DevilScale": 1 } } ] }
```

Yes, the row names are in Japanese. Copy them.

## 3. The status screens

The status screen in the camp menu and the one in battle have a camera table each. Their rows are named after
the Blueprint's class, `Dev225_C`. Mash is taller than the cat, so the camera moves up and back.

`mash/cameras.json`:

```json
{ "unreal.data_table": [
    { "asset": "/Game/Blueprints/Camp/Status/StatusCameraSetUpTable",
      "row": "Dev225_C",
      "set": { "pos": { "X": 28.45, "Y": 407.72, "Z": 56.71 },
               "rot": { "Yaw": -90 } } } ] }
```

`pos` is a struct with X, Y and Z. You can give only the ones you want to change; the others keep their
value. The table for the battle screen, `StatusBattleCameraSetUpTable`, works the same way with fields of its
own. What each field moves is on [Cameras](../assets/cameras.md).

## 4. How I find good numbers

Honestly: trial and error with the game open.

1. Open the camp menu and the demon's status screen.
2. Change a number in `cameras.json` and save.
3. Close the status screen and open it again. The game reads that table each time.

For the Blueprint, change area or start a battle, so the game makes a new demon.

## Check it

- The log has a `state=Applied` line for `blueprint.json` once a Neko Shogun is loaded, and a `TABLE` line for
  each table once the game loads it.
- Look at the places you changed: the status screen, the Demon Haunt and one battle.

Next: [rebalancing skills](skill-tweaks.md), or [a whole new demon](new-demon.md).
