# Blueprint properties

Some settings are in no table. They are properties of a Blueprint: a demon's scale, the limits of the free camera.
`unreal.object` changes those.

```json
{ "unreal.object": [
    { "object": "/Game/Blueprints/Character/Devil/Dev225/Dev225.Dev225_C",
      "component": "CharaParam",
      "class": "/Script/Project.CharaParamComponent",
      "set": { "m_NkmScale": 1.0 } } ] }
```

## Which object

`object` is the full path. For a Blueprint it is the class, and it ends in `_C`. Then say which part of it:

| Write | You change |
| --- | --- |
| `"component": "CharaParam"` | One of its components, by the name you see in FModel |
| `"defaults": true` | The Blueprint's own variables |
| Neither | The object at that path itself |

`class` is what you expect to find there. If it is something else, nothing is written. I always add it.

## Which property

`set` has the property's name and its value. A dot goes into a struct, and `[n]` into a list that is already there:

```json
{ "unreal.object": [
    { "object": "/Game/Blueprints/Map/Garden/BP_GardenDevil.BP_GardenDevil_C",
      "component": "GardenDevilFreeCameraCollision",
      "class": "/Script/Engine.CapsuleComponent",
      "set": { "bGenerateOverlapEvents": false,
               "BodyInstance.MassScale": 2.0 } } ] }
```

One entry of a map has its key in the brackets: `"DevilMap[58].VoiceMap[Attack]"`.

The [values](../REFERENCE.md#values) are the same as in a table, with one difference: text per language does not work here.

## When it shows

The game makes its demons, cameras and widgets from the Blueprint, like from a mold. You change the mold. A demon that already stands in
front of you keeps its old values, and the next one gets the new ones. Change area, start a battle or reopen the menu.

Until the game has loaded the Blueprint once, the log says `WaitingForTarget`. That is normal.

## When the game changes it back

Sometimes the game writes to the same property later. The log then says `Drifted`, and the game's value stays.

- `"persistent": true` writes yours again each time. Use it only when you need it.
- `"restore": false` leaves your value in place when the mod is removed. Normally the old one comes back.

If the log says `LifetimeUnverifiable`, the object is one that Infinifusion can't follow safely. It takes the change only with
both of these.

All fields and rules: [unreal.object](../OBJECT-SERVICES.md).
