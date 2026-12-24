# Materials, light and effects

How things look. For most of it Infinifusion has a service of its own that keeps what a mod changed and puts it back: [`unreal.material`](../../REFERENCE.md#unrealmaterial). The functions here change one thing once, and nobody undoes it.

```lua
-- A red lamp above the player for five seconds.
local lamp, time
infinifusion.tick.on(function(frame)
    local world, object = unreal.gameplay_statics, unreal.object
    if not lamp then
        local player = world.GetPlayerPawn(0)
        if not player then return end
        local at = object.call(player, "K2_GetActorLocation")
        local place = unreal.math.MakeTransform({ X = at.X, Y = at.Y, Z = at.Z + 200 }, {}, { X = 1, Y = 1, Z = 1 })
        lamp = world.BeginDeferredActorSpawnFromClass("/Script/Engine.PointLight", place, "AlwaysSpawn", nil)
        world.FinishSpawningActor(lamp, place)
        local light = object.call(lamp, "GetComponentByClass", "/Script/Engine.PointLightComponent")
        object.call(light, "SetMobility", "Movable")
        object.call(light, "SetIntensity", 50000)
        object.call(light, "SetLightColor", { R = 1, G = 0.1, B = 0.1, A = 1 }, true)
        time = 0
    elseif time then
        time = time + frame.seconds
        if time > 5 then object.call(lamp, "K2_DestroyActor") time = nil end
    end
end)
```

## PrimitiveComponent

A part that is seen. [All its 123 functions](all/Engine.md#primitivecomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/UPrimitiveComponent?application_version=4.27). It has the functions of [`SceneComponent`](actors.md#scenecomponent), [`ActorComponent`](actors.md#actorcomponent) too.

| Function | What it does | Used |
| --- | --- | ---: |
| `SetMaterial(ElementIndex: integer, Material: MaterialInterface)`<br>`GetMaterial(ElementIndex: integer) -> MaterialInterface` | The material of one part of the mesh, counted from 0. | 244 |
| `GetNumMaterials() -> integer` | How many parts it has. | 5 |
| `CreateDynamicMaterialInstance(ElementIndex: integer, SourceMaterial: MaterialInterface, OptionalName: name) -> MaterialInstanceDynamic` | Puts a changeable copy of the material on that part and gives it. A second call gives the one that is there. | 46 |
| `SetCastShadow(NewCastShadow: boolean)` | Whether it throws a shadow. | 4 |
| `SetCullDistance(NewCullDistance: number)` | From how far away it is no longer shown; 0 is never. | 1 |
| `SetTranslucentSortPriority(NewTranslucentSortPriority: integer)` | Which of two see-through things is painted over the other: the higher number. | 8 |
| `SetBoundsScale(NewBoundsScale: number)` | How large the box is by which Unreal decides whether it is on the screen. Larger, when something vanishes too early at the edge. | 9 |
| `SetLightingChannels(bChannel0: boolean, bChannel1: boolean, bChannel2: boolean)` | Which of three groups of lights shine on it. | 1 |
| `WasRecentlyRendered(Tolerance: number) -> boolean` | Whether it was on the screen within the last `Tolerance` seconds. | 1 |

## MaterialInstanceDynamic

A material that can change. [All its 16 functions](all/Engine.md#materialinstancedynamic). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Materials/UMaterialInstanceDynamic?application_version=4.27). It has the functions of [`MaterialInterface`](look.md#materialinterface) too.

| Function | What it does | Used |
| --- | --- | ---: |
| `SetScalarParameterValue(ParameterName: name, Value: number)`<br>`SetVectorParameterValue(ParameterName: name, Value: LinearColor)`<br>`SetTextureParameterValue(ParameterName: name, Value: Texture)` | A number, a colour or a picture of it, by the material's own name for it. A name it does not have does nothing. | 215 |
| `K2_GetScalarParameterValue(ParameterName: name) -> number`<br>`K2_GetVectorParameterValue(ParameterName: name) -> LinearColor`<br>`K2_GetTextureParameterValue(ParameterName: name) -> Texture` | What it has now. For a name it does not have: 0, or no picture. | 6 |
| `K2_CopyMaterialInstanceParameters(Source: MaterialInterface, bQuickParametersOnly: boolean)` | Takes all of them from another material. | 1 |

Values: [`LinearColor`](values.md#linearcolor).

## MaterialInterface

Any material. [All its 6 functions](all/Engine.md#materialinterface). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Materials/UMaterialInterface?application_version=4.27).

| Function | What it does | Used |
| --- | --- | ---: |
| `GetBaseMaterial() -> Material` | The material it is made from, at the end of the row of its parents. | 2 |

## KismetMaterialLibrary

Materials, `unreal.material_library`. [All its 5 functions](all/Engine.md#kismetmateriallibrary). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Kismet/UKismetMaterialLibrary?application_version=4.27).

| Function | What it does | Used |
| --- | --- | ---: |
| `CreateDynamicMaterialInstance(Parent: MaterialInterface, OptionalName: name, CreationFlags: EMIDCreationFlags) -> MaterialInstanceDynamic` | A changeable copy of a material that is on nothing yet; `SetMaterial` puts it somewhere. `CreationFlags` is `"None"`. | 34 |
| `SetScalarParameterValue(Collection: MaterialParameterCollection, ParameterName: name, ParameterValue: number)`<br>`SetVectorParameterValue(Collection: MaterialParameterCollection, ParameterName: name, ParameterValue: LinearColor)`<br>`GetScalarParameterValue(Collection: MaterialParameterCollection, ParameterName: name) -> number`<br>`GetVectorParameterValue(Collection: MaterialParameterCollection, ParameterName: name) -> LinearColor` | A number or colour many materials share, in a *parameter collection*, such as the wind. | 38 |

Values: [`EMIDCreationFlags`](values.md#emidcreationflags), [`LinearColor`](values.md#linearcolor).

## DecalComponent

A picture painted onto the ground. [All its 12 functions](all/Engine.md#decalcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/UDecalComponent?application_version=4.27). It has the functions of [`SceneComponent`](actors.md#scenecomponent), [`ActorComponent`](actors.md#actorcomponent) too.

| Function | What it does | Used |
| --- | --- | ---: |
| `SetDecalMaterial(NewDecalMaterial: MaterialInterface)`<br>`GetDecalMaterial() -> MaterialInterface` | Its material. | 5 |
| `CreateDynamicMaterialInstance() -> MaterialInstanceDynamic` | Makes its material changeable and gives it. | 12 |
| `SetFadeOut(StartDelay: number, Duration: number, DestroyOwnerAfterFade: boolean)` | Lets it fade after `StartDelay` seconds, for `Duration` seconds. `DestroyOwnerAfterFade` then removes its actor. | 2 |
| `SetCastOnlyStaticMesh(Enable: boolean)` | Something of this game's own Unreal; by its name, whether it is painted only onto meshes without bones. | 3 |

## LightComponentBase

Any light. [All its 8 functions](all/Engine.md#lightcomponentbase). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/ULightComponentBase?application_version=4.27). It has the functions of [`SceneComponent`](actors.md#scenecomponent), [`ActorComponent`](actors.md#actorcomponent) too.

| Function | What it does | Used |
| --- | --- | ---: |
| `SetCastShadows(bNewValue: boolean)` | Whether it throws shadows. | 1 |

## LightComponent

A light with a colour. [All its 26 functions](all/Engine.md#lightcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/ULightComponent?application_version=4.27). It has the functions of [`LightComponentBase`](look.md#lightcomponentbase), [`SceneComponent`](actors.md#scenecomponent), [`ActorComponent`](actors.md#actorcomponent) too.

| Function | What it does | Used |
| --- | --- | ---: |
| `SetIntensity(NewIntensity: number)` | How bright it is. A lamp needs thousands, the sun a few. | 13 |
| `SetLightColor(NewLightColor: LinearColor, bSRGB: boolean)` | Its colour. `bSRGB` true for a colour as the screen shows it. | 7 |
| `SetVolumetricScatteringIntensity(NewIntensity: number)` | How much it lights up fog. | 1 |
| `SetLightFunctionMaterial(NewLightFunctionMaterial: MaterialInterface)`<br>`SetLightFunctionScale(NewLightFunctionScale: Vector)` | A material that gives its light a pattern, and the size of the pattern. | 2 |
| `SetBloomScale(NewValue: number)`<br>`SetBloomThreshold(NewValue: number)`<br>`SetBloomTint(NewValue: Color)`<br>`SetBloomMaxBrightness(NewValue: number)` | The glow around it: how strong, from which brightness on, its colour, and its limit. | 5 |

Values: [`Color`](values.md#color), [`LinearColor`](values.md#linearcolor), [`Vector`](values.md#vector).

## DirectionalLightComponent

The sun or the moon. [All its 12 functions](all/Engine.md#directionallightcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/UDirectionalLightComponent?application_version=4.27). It has the functions of [`LightComponent`](look.md#lightcomponent), [`LightComponentBase`](look.md#lightcomponentbase), [`SceneComponent`](actors.md#scenecomponent), [`ActorComponent`](actors.md#actorcomponent) too.

| Function | What it does | Used |
| --- | --- | ---: |
| `SetOcclusionMaskDarkness(NewValue: number)` | How dark its rays are where something stands before it: 0 is black, 1 is no difference. | 3 |

## LocalLightComponent

A lamp. [All its 3 functions](all/Engine.md#locallightcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/ULocalLightComponent?application_version=4.27). It has the functions of [`LightComponent`](look.md#lightcomponent), [`LightComponentBase`](look.md#lightcomponentbase), [`SceneComponent`](actors.md#scenecomponent), [`ActorComponent`](actors.md#actorcomponent) too.

| Function | What it does | Used |
| --- | --- | ---: |
| `SetAttenuationRadius(NewRadius: number)` | How far it shines. | 4 |

## PointLightComponent

A lamp that shines all around. [All its 4 functions](all/Engine.md#pointlightcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/UPointLightComponent?application_version=4.27). It has the functions of [`LocalLightComponent`](look.md#locallightcomponent), [`LightComponent`](look.md#lightcomponent), [`LightComponentBase`](look.md#lightcomponentbase), [`SceneComponent`](actors.md#scenecomponent), [`ActorComponent`](actors.md#actorcomponent) too.

| Function | What it does | Used |
| --- | --- | ---: |
| `SetLightFalloffExponent(NewLightFalloffExponent: number)` | How fast its light gets weaker with the distance, when it does not follow nature (`bUseInverseSquaredFalloff` false). | 2 |

## SpotLightComponent

A lamp that shines in a cone. [All its 2 functions](all/Engine.md#spotlightcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/USpotLightComponent?application_version=4.27). It has the functions of [`PointLightComponent`](look.md#pointlightcomponent), [`LocalLightComponent`](look.md#locallightcomponent), [`LightComponent`](look.md#lightcomponent), [`LightComponentBase`](look.md#lightcomponentbase), [`SceneComponent`](actors.md#scenecomponent), [`ActorComponent`](actors.md#actorcomponent) too.

| Function | What it does | Used |
| --- | --- | ---: |
| `SetInnerConeAngle(NewInnerConeAngle: number)`<br>`SetOuterConeAngle(NewOuterConeAngle: number)` | Up to which angle it shines fully, and where it ends, in degrees from its middle. | 1 |

## SkyLightComponent

The light of the sky. [All its 12 functions](all/Engine.md#skylightcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/USkyLightComponent?application_version=4.27). It has the functions of [`LightComponentBase`](look.md#lightcomponentbase), [`SceneComponent`](actors.md#scenecomponent), [`ActorComponent`](actors.md#actorcomponent) too.

| Function | What it does | Used |
| --- | --- | ---: |
| `SetIntensity(NewIntensity: number)`<br>`SetLightColor(NewLightColor: LinearColor)` | How bright it is, and its colour. | 2 |
| `SetCubemap(NewCubemap: TextureCube)` | The picture of a sky it takes its light from. | 1 |
| `RecaptureSky()` | Takes the light anew from the sky that is there. It is slow. | 2 |

Values: [`LinearColor`](values.md#linearcolor).

## ExponentialHeightFogComponent

The fog. [All its 20 functions](all/Engine.md#exponentialheightfogcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/UExponentialHeightFogComponent?application_version=4.27). It has the functions of [`SceneComponent`](actors.md#scenecomponent), [`ActorComponent`](actors.md#actorcomponent) too.

| Function | What it does | Used |
| --- | --- | ---: |
| `SetFogDensity(Value: number)` | How thick it is. | 6 |
| `SetFogHeightFalloff(Value: number)` | How fast it gets thinner upwards. | 5 |
| `SetFogMaxOpacity(Value: number)` | How much it may hide: 1 is all. | 1 |
| `SetStartDistance(Value: number)`<br>`SetFogCutoffDistance(Value: number)` | From how far away it begins, and from where on there is none, as for the sky. | 5 |
| `SetFogInscatteringColor(Value: LinearColor)` | Its colour. | 5 |
| `SetDirectionalInscatteringColor(Value: LinearColor)`<br>`SetDirectionalInscatteringExponent(Value: number)`<br>`SetDirectionalInscatteringStartDistance(Value: number)` | The glow in it around the sun: its colour, how small it is, and from how far away. | 4 |

Values: [`LinearColor`](values.md#linearcolor).

## AtmosphericFogComponent

The air up to the sky. [All its 14 functions](all/Engine.md#atmosphericfogcomponent). It has the functions of [`SceneComponent`](actors.md#scenecomponent), [`ActorComponent`](actors.md#actorcomponent) too.

| Function | What it does | Used |
| --- | --- | ---: |
| `SetDefaultLightColor(NewLightColor: LinearColor)` | The colour of its sun when there is no sun on the map. | 1 |

Values: [`LinearColor`](values.md#linearcolor).

## PostProcessComponent

Effects on the whole picture. [What it takes and gives](all/Engine.md#postprocesscomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/UPostProcessComponent?application_version=4.27). It has the functions of [`SceneComponent`](actors.md#scenecomponent), [`ActorComponent`](actors.md#actorcomponent) too.

| Function | What it does | Used |
| --- | --- | ---: |
| `AddOrUpdateBlendable(InBlendableObject: Interface, InWeight: number)` | Lays a material over the picture; `InWeight` is how strongly, 0 takes it away. | 2 |

## PostProcessVolume

The same for a place on the map. [What it takes and gives](all/Engine.md#postprocessvolume). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Engine/APostProcessVolume?application_version=4.27). It has the functions of [`Actor`](actors.md#actor) too.

| Function | What it does | Used |
| --- | --- | ---: |
| `AddOrUpdateBlendable(InBlendableObject: Interface, InWeight: number)` | Lays a material over the picture while the camera is there. | 2 |

## FXSystemComponent

A particle effect that is there. [All its 11 functions](all/Engine.md#fxsystemcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Particles/UFXSystemComponent?application_version=4.27). It has the functions of [`PrimitiveComponent`](collision.md#primitivecomponent), [`SceneComponent`](actors.md#scenecomponent), [`ActorComponent`](actors.md#actorcomponent) too.

| Function | What it does | Used |
| --- | --- | ---: |
| `SetFloatParameter(ParameterName: name, Param: number)`<br>`SetVectorParameter(ParameterName: name, Param: Vector)`<br>`SetColorParameter(ParameterName: name, Param: LinearColor)`<br>`SetActorParameter(ParameterName: name, Param: Actor)` | A number, a place, a colour or an actor the effect asks for by name. | 16 |

Values: [`LinearColor`](values.md#linearcolor), [`Vector`](values.md#vector).

## ParticleSystemComponent

A particle effect. [All its 24 functions](all/Engine.md#particlesystemcomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Particles/UParticleSystemComponent?application_version=4.27). It has the functions of [`FXSystemComponent`](look.md#fxsystemcomponent), [`PrimitiveComponent`](collision.md#primitivecomponent), [`SceneComponent`](actors.md#scenecomponent), [`ActorComponent`](actors.md#actorcomponent) too.

| Function | What it does | Used |
| --- | --- | ---: |
| `SetTemplate(NewTemplate: ParticleSystem)` | Another effect. | 22 |
| `GetNumActiveParticles() -> integer` | How many particles it has now. | 5 |

## Texture2D

A picture. [All its 2 functions](all/Engine.md#texture2d). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Engine/UTexture2D?application_version=4.27).

| Function | What it does | Used |
| --- | --- | ---: |
| `Blueprint_GetSizeX() -> integer`<br>`Blueprint_GetSizeY() -> integer` | Its size in points. | 48 |

## TextRenderComponent

A text that stands on the map. [All its 14 functions](all/Engine.md#textrendercomponent). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/UTextRenderComponent?application_version=4.27). It has the functions of [`PrimitiveComponent`](collision.md#primitivecomponent), [`SceneComponent`](actors.md#scenecomponent), [`ActorComponent`](actors.md#actorcomponent) too.

| Function | What it does | Used |
| --- | --- | ---: |
| `K2_SetText(Value: text)` | What it says. | 19 |
| `SetTextRenderColor(Value: Color)` | Its colour. | 2 |

Values: [`Color`](values.md#color).
