# CinematicCamera

Every function of Unreal's module `CinematicCamera` in the game, with what it takes and gives. `--` marks those the game's own Blueprints use.

## CameraRig_Rail

A kind of [`Actor`](Engine.md#actor). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/CinematicCamera/ACameraRig_Rail?application_version=4.27).

```lua
GetRailSplineComponent() -> SplineComponent
```

## CineCameraActor

A kind of [`CameraActor`](Engine.md#cameraactor). [Explained](../camera.md#cinecameraactor). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/CinematicCamera/ACineCameraActor?application_version=4.27).

```lua
GetCineCameraComponent() -> CineCameraComponent  --
```

## CineCameraComponent

A kind of [`CameraComponent`](Engine.md#cameracomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/CinematicCamera/UCineCameraComponent?application_version=4.27).

```lua
GetDefaultFilmbackPresetName() -> string
GetFilmbackPresetName() -> string
GetFilmbackPresetsCopy() -> list of NamedFilmbackPreset
GetHorizontalFieldOfView() -> number
GetLensPresetName() -> string
GetLensPresetsCopy() -> list of NamedLensPreset
GetVerticalFieldOfView() -> number
SetCurrentFocalLength(InFocalLength: number)
SetFilmbackPresetByName(InPresetName: string)
SetLensPresetByName(InPresetName: string)
```

Values: [`NamedFilmbackPreset`](../values.md#namedfilmbackpreset), [`NamedLensPreset`](../values.md#namedlenspreset).
