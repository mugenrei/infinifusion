# The Demon Haunt free camera

My Fadeless FreeCam mod does three small things to the free camera in the Demon Haunt: it can look straight up
and down, it goes through walls, and demons don't fade out when it gets close. All three are settings inside
Blueprints. They show the two places a setting can be in.

`freecam/mod.json`:

```json
{ "id": "yourname.freecam", "name": "Free camera" }
```

`freecam/camera.json`:

```json
{ "unreal.object": [
    { "object": "/Game/Blueprints/Map/Garden/FreeCamera/BP_GardenFreeCameraManager.BP_GardenFreeCameraManager_C",
      "defaults": true,
      "class": "/Game/Blueprints/Map/Garden/FreeCamera/BP_GardenFreeCameraManager.BP_GardenFreeCameraManager_C",
      "set": {
        "Min Up View Angle": -89.9,
        "Max Up View Angle": 89.9,
        "Collision Profile": "NoCollision" } },
    { "object": "/Game/Blueprints/Map/Garden/BP_GardenDevil.BP_GardenDevil_C",
      "component": "GardenDevilFreeCameraCollision",
      "class": "/Script/Engine.CapsuleComponent",
      "set": { "bGenerateOverlapEvents": false } } ] }
```

## The Blueprint's own variables

The camera manager keeps its limits as variables: how far down and up it looks, and which collision it uses.
`"defaults": true` means the values every new camera manager starts with.

Variables made in the Blueprint editor can have spaces in their names. Write them as FModel shows them.

## A component

Demons fade out when the camera touches an invisible capsule around them. That capsule is a component of the
demon Blueprint, so here it is `component` with its name. Without overlap events the capsule never notices the
camera, and nothing fades. I change no logic, only a switch on the part that starts it.

## Which one do I need?

| Where the setting is | Write |
| --- | --- |
| A variable of the Blueprint itself | `"defaults": true` |
| On one of the Blueprint's components | `"component": "<its name>"` |
| On an object that exists by itself, not a class | Neither. `object` is that object. |

More on [Blueprint properties](../concepts/blueprint-properties.md).

## Check it

Go to the Demon Haunt and open the free camera. If you change the numbers while you are there, leave and come
back: the camera manager you are using was already made.
