# Particles as a mesh that changes

`/Script/Project.ParticleModuleS3N2SubMesh`, a kind of `ParticleModuleMeshMaterial`.

A part of the makers' for Unreal's effects (Cascade): shows the parts of a mesh one after another, as a film.


## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `FirstOwnerAddr` | integer | the effect it belongs to |  |
| `Mesh` | StaticMesh | the mesh |  |
| `FrameRate` | number | how many parts a second, and seconds for each |  |
| `FrameSec` | number | how many parts a second, and seconds for each |  |
| `SpendSec` | number | seconds of this part so far |  |
| `StartIndex` | integer | the part it began with, and the one it shows |  |
| `CurrentSubMeshIndex` | integer | the part it began with, and the one it shows |  |
| `bLoop` | boolean | whether it begins again |  |
| `bCreatedMID` | boolean | whether it made a material of its own |  |
| `bHalt` | boolean | whether it stands still |  |
| `OverrideMaterial` | MaterialInterface | another material, and the slot for it |  |
| `OverrideMaterialName` | name | another material, and the slot for it |  |
| `TargetMaterials` | list of integer | the materials of the parts |  |
