# Particles that hit something

`/Script/Project.ParticleModuleS3N2ActorCollision`, a kind of `ParticleModuleS3N2Base`.

A part of the makers' for Unreal's effects (Cascade). The values are Unreal's own for its collision.


## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `DampingFactor` | [RawDistributionVector](../engine/values.md#rawdistributionvector) | how much of its speed and turning a particle keeps when it hits |  |
| `DampingFactorRotation` | [RawDistributionVector](../engine/values.md#rawdistributionvector) | how much of its speed and turning a particle keeps when it hits |  |
| `MaxCollisions` | [RawDistributionFloat](../engine/values.md#rawdistributionfloat) | how often it can hit |  |
| `CollisionCompletionOption` | [EParticleCollisionComplete](../engine/values.md#eparticlecollisioncomplete) | what it does after the last hit |  |
| `CollisionType` | [ES3N2ParticleCollisionType](../enums.md#es3n2particlecollisiontype) | what counts as a hit |  |
| `bApplyPhysics` | boolean | whether it pushes what it hits, and how heavy it is |  |
| `bIgnoreTriggerVolumes` | boolean | whether it goes through triggers and through who made it |  |
| `ParticleMass` | [RawDistributionFloat](../engine/values.md#rawdistributionfloat) | whether it pushes what it hits, and how heavy it is |  |
| `DirScalar` | number | how far ahead it looks, in centimetres |  |
| `bPawnsDoNotDecrementCount` | boolean | which hits do not count: those of characters, and those not on the ground |  |
| `bOnlyVerticalNormalsDecrementCount` | boolean | which hits do not count: those of characters, and those not on the ground |  |
| `VerticalFudgeFactor` | number | how flat the ground has to be for that |  |
| `DelayAmount` | [RawDistributionFloat](../engine/values.md#rawdistributionfloat) | how long after its birth it begins to hit, in seconds |  |
| `bCollideOnlyIfVisible` | boolean | whether only effects on the screen hit |  |
| `bIgnoreSourceActor` | boolean | whether it goes through triggers and through who made it |  |
| `MaxCollisionDistance` | number | how near to the camera it has to be, in centimetres |  |
