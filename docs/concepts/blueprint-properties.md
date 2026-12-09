# Blueprint properties

Some settings aren't in any table. They're properties on a Blueprint: a demon's
scale on its `CharaParam` component, the free camera's angle limits on the camera
manager. `blueprint_properties` edits those.

```json
{
  "schema_version": 1,
  "asset_type": "blueprint_properties",
  "object": "/Game/Blueprints/Character/Devil/Dev225/Dev225.Dev225_C",
  "selector": "component:CharaParam",
  "class": "/Script/Project.CharaParamComponent",
  "edits": [
    { "property": "m_NkmScale", "value": 1.0 }
  ]
}
```

## Picking the object

- `object` is a full path. For a Blueprint class it ends in `_C`.
- `selector` says which part:
  - `"defaults"`: the Blueprint's own variables (its class defaults).
  - `"component:<name>"`: a component of the Blueprint, by the name you see in FModel.
  - leave it out: `object` is itself the object to change.
- `class` is the class you expect to find there. If it doesn't match, nothing is
  written. Always add it.

## Edits

Each edit is a `property` and its new `value`.

`property` can reach into structs and existing array slots: `SomeStruct.Member`,
`SomeArray[2]`. Values use the same forms as tables. A plain string is read as an
enum (`"E_SKILL_HIT_STAMP_TYPE::E_SKILL_HIT_STAMP_TYPE_SLASH"`), and names need
`{ "$type": "name", "value": "NoCollision" }`.

## When does it show up?

Defaults and component templates are what the game copies when it creates
something. So the change applies to things created **after** the edit. A demon
already standing in front of you keeps its old scale until it's spawned again.

Two optional settings, both rarely needed:

- `restore_policy: "none"`: when your mod is removed, leave the value as it is
  instead of putting the original back.
- `drift_policy: "persistent_overlay"`: if the game itself changes the value later,
  write yours back. The default just reports that it happened. This one keeps
  checking, so it costs more. Only use it when you need it.

More examples: [Resizing a demon](cases/resize-a-demon.md) and
[the free camera](cases/freecam.md).
