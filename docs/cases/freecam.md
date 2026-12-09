# Case: changing the Demon Haunt free camera

My Fadeless FreeCam mod does three small things in the Demon Haunt's free camera:
it lets the camera look straight up and down, lets it go through walls, and
stops demons from fading out when the camera gets close. All three are Blueprint
property edits, and they're a good example of the different things you can point
at in a Blueprint.

## Class defaults: the view angle limits

The camera manager Blueprint stores its pitch limits as variables. Editing the
class defaults (`selector: "defaults"`) changes them for every camera manager the
game creates from then on:

```json
{
  "schema_version": 1,
  "asset_type": "blueprint_properties",
  "object": "/Game/Blueprints/Map/Garden/FreeCamera/BP_GardenFreeCameraManager.BP_GardenFreeCameraManager_C",
  "selector": "defaults",
  "class": "/Game/Blueprints/Map/Garden/FreeCamera/BP_GardenFreeCameraManager.BP_GardenFreeCameraManager_C",
  "edits": [
    { "property": "Min Up View Angle", "value": -89.9 },
    { "property": "Max Up View Angle", "value": 89.9 }
  ]
}
```

Blueprint variables can have spaces in their names. Write them exactly as FModel
shows them.

## A name value: no collision

The same Blueprint has a `Collision Profile` variable. It's an `FName`, so it's
written with `$type: "name"`:

```json
{ "property": "Collision Profile",
  "value": { "$type": "name", "value": "NoCollision" } }
```

## A component: no fade-out

Demons in the Haunt fade out when the free camera overlaps a capsule around them.
That capsule is a component of `BP_GardenDevil`, so this time the selector names
the component:

```json
{
  "schema_version": 1,
  "asset_type": "blueprint_properties",
  "object": "/Game/Blueprints/Map/Garden/BP_GardenDevil.BP_GardenDevil_C",
  "selector": "component:GardenDevilFreeCameraCollision",
  "class": "/Script/Engine.CapsuleComponent",
  "edits": [ { "property": "bGenerateOverlapEvents", "value": false } ]
}
```

Turning off overlap events means the fade never triggers. I didn't touch any
logic, just a flag on a template.

## Which selector do I use?

- The setting is a variable of the Blueprint itself: `"defaults"`.
- It's on one of the Blueprint's components: `"component:<name>"`.
- It's a specific object that exists in a package, not a Blueprint class: leave `selector` out.

More in [Blueprint properties](concepts/blueprint-properties.md).
