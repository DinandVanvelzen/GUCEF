/*
 *  gucefPHYSICS: GUCEF module providing rigid-body physics simulation
 *
 *  Copyright (C) 1998 - 2026.  Dinand Vanvelzen
 *
 *  Licensed under the Apache License, Version 2.0 (the "License");
 *  you may not use this file except in compliance with the License.
 *  You may obtain a copy of the License at
 *
 *    http://www.apache.org/licenses/LICENSE-2.0
 *
 *  Unless required by applicable law or agreed to in writing, software
 *  distributed under the License is distributed on an "AS IS" BASIS,
 *  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the License for the specific language governing permissions and
 *  limitations under the License.
 */

#ifndef GUCEF_PHYSICS_PHYSICSBATCHKERNELS_H
#define GUCEF_PHYSICS_PHYSICSBATCHKERNELS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_FIXEDPOINT_H
#include "gucefMATH_fixedpoint.h"
#define GUCEF_MATH_FIXEDPOINT_H
#endif /* GUCEF_MATH_FIXEDPOINT_H ? */

#ifndef GUCEF_MATH_CMATHBATCHDISPATCHER_H
#include "gucefMATH_CMathBatchDispatcher.h"
#define GUCEF_MATH_CMATHBATCHDISPATCHER_H
#endif /* GUCEF_MATH_CMATHBATCHDISPATCHER_H ? */

#ifndef GUCEF_PHYSICS_MACROS_H
#include "gucefPHYSICS_macros.h"
#define GUCEF_PHYSICS_MACROS_H
#endif /* GUCEF_PHYSICS_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      KERNEL IDS (reserved range 320..383 in MATH::EMathBatchKernel)     //
//                                                                         //
//-------------------------------------------------------------------------*/

enum EPhysicsBatchKernel
{
    PHYSICSBATCHKERNEL_INTEGRATE_VELOCITIES_F32   = 320 , /**< "PHYSICS.IntegrateVelocities.F32" */
    PHYSICSBATCHKERNEL_INTEGRATE_VELOCITIES_F64   = 321 , /**< "PHYSICS.IntegrateVelocities.F64" */
    PHYSICSBATCHKERNEL_INTEGRATE_VELOCITIES_FX64  = 322 , /**< "PHYSICS.IntegrateVelocities.FX64" (Q32.32) */
    PHYSICSBATCHKERNEL_INTEGRATE_POSITIONS_F32    = 323 , /**< "PHYSICS.IntegratePositions.F32" */
    PHYSICSBATCHKERNEL_INTEGRATE_POSITIONS_F64    = 324 , /**< "PHYSICS.IntegratePositions.F64" */
    PHYSICSBATCHKERNEL_INTEGRATE_POSITIONS_FX64   = 325 , /**< "PHYSICS.IntegratePositions.FX64" (Q32.32) */
    PHYSICSBATCHKERNEL_UPDATE_WORLD_INERTIA_F32   = 326 , /**< "PHYSICS.UpdateWorldInertia.F32" */
    PHYSICSBATCHKERNEL_UPDATE_WORLD_INERTIA_F64   = 327 , /**< "PHYSICS.UpdateWorldInertia.F64" */
    PHYSICSBATCHKERNEL_UPDATE_WORLD_INERTIA_FX64  = 328 , /**< "PHYSICS.UpdateWorldInertia.FX64" (Q32.32) */
    PHYSICSBATCHKERNEL_UPDATE_BOUNDS_F32          = 329 , /**< "PHYSICS.UpdateBounds.F32" */
    PHYSICSBATCHKERNEL_UPDATE_BOUNDS_F64          = 330 , /**< "PHYSICS.UpdateBounds.F64" */
    PHYSICSBATCHKERNEL_SPHERE_PAIR_CONTACTS_F32   = 331 , /**< "PHYSICS.SpherePairContacts.F32" */
    PHYSICSBATCHKERNEL_CAPSULE_PAIR_CONTACTS_F32  = 332 , /**< "PHYSICS.CapsulePairContacts.F32" */
    PHYSICSBATCHKERNEL_BOX_PAIR_CONTACTS_F32      = 333 , /**< "PHYSICS.BoxPairContacts.F32" */
    PHYSICSBATCHKERNEL_FLUID_PREDICT_F32          = 334 , /**< "PHYSICS.FluidPredict.F32" */
    PHYSICSBATCHKERNEL_CLOTH_DISTANCE_COLOR_F32   = 335 , /**< "PHYSICS.ClothDistanceColor.F32" */
    PHYSICSBATCHKERNEL_FORCEFIELD_EVAL_BODIES_F32 = 336 , /**< "PHYSICS.ForceFieldEvalBodies.F32" */
    PHYSICSBATCHKERNEL_QUERY_RAY_BATCH_F32        = 337 , /**< "PHYSICS.QueryRayBatch.F32" */
    PHYSICSBATCHKERNEL_NBODY_GRAVITY_F64          = 338 , /**< "PHYSICS.NBodyGravity.F64" */
    PHYSICSBATCHKERNEL_KEPLER_PROPAGATE_F64             = 339 , /**< "PHYSICS.KeplerPropagate.F64" */
    PHYSICSBATCHKERNEL_ATMO_DRAG_F64                    = 340 , /**< "PHYSICS.AtmoDrag.F64" */
    PHYSICSBATCHKERNEL_CHARGED_PARTICLE_BORIS_F64       = 341 , /**< "PHYSICS.ChargedParticleBoris.F64" */
    PHYSICSBATCHKERNEL_COULOMB_NBODY_F64                = 342 , /**< "PHYSICS.CoulombNBody.F64" */
    PHYSICSBATCHKERNEL_ISOTOPE_DECAY_BATCH_F64          = 343 , /**< "PHYSICS.IsotopeDecayBatch.F64" */
    PHYSICSBATCHKERNEL_SCHWARZSCHILD_GEODESIC_BATCH_F64 = 344 , /**< "PHYSICS.SchwarzschildGeodesicBatch.F64" */
    PHYSICSBATCHKERNEL_LENNARD_JONES_NBODY_F64          = 345 , /**< "PHYSICS.LennardJonesNBody.F64" */
    PHYSICSBATCHKERNEL_YUKAWA_SCREENED_NBODY_F64        = 346 , /**< "PHYSICS.YukawaScreenedNBody.F64" */
    PHYSICSBATCHKERNEL_AERODYNAMIC_LIFT_DRAG_F64        = 347 , /**< "PHYSICS.AerodynamicLiftDrag.F64" */
    PHYSICSBATCHKERNEL_WAVE1D_STEP_F64                  = 348 , /**< "PHYSICS.Wave1DStep.F64" */
    PHYSICSBATCHKERNEL_HAIR_STRAND_STEP_F64             = 349 , /**< "PHYSICS.HairStrandStep.F64" */
    PHYSICSBATCHKERNEL_SHALLOW_WATER_STEP_F64           = 350 , /**< "PHYSICS.ShallowWaterStep.F64" */
    PHYSICSBATCHKERNEL_TERRAIN_IMPRINT_F64              = 351 , /**< "PHYSICS.TerrainImprint.F64" */
    PHYSICSBATCHKERNEL_PHYSICS_LOD_EVAL_F64             = 352 , /**< "PHYSICS.PhysicsLodEval.F64" */

    PHYSICSBATCHKERNEL_COUNT                            = 33
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      KERNEL ARGUMENT STRUCTS                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

// GUCEF_STRUCT_JUSTIFIED: POD batch kernel arguments for PHYSICS.IntegrateVelocities.F32
struct SPhysicsIntegrateVelocitiesF32Args
{
    Float32* linVel;                 /**< 3 * count */
    Float32* angVel;                 /**< 3 * count */
    const Float32* force;            /**< 3 * count, optional (may be NULL) */
    const Float32* torque;           /**< 3 * count, optional (may be NULL) */
    const Float32* invMass;          /**< count */
    const Float32* invInertiaWorld;  /**< 9 * count column-major, optional (may be NULL) */
    const Float32* gravityScale;     /**< count, optional (defaults to 1) */
    const Float32* linearDamping;    /**< count, optional (defaults to 0) */
    const Float32* angularDamping;   /**< count, optional (defaults to 0) */
    Float32 gravityX;
    Float32 gravityY;
    Float32 gravityZ;
    Float32 dt;
    UInt32 count;
};

// GUCEF_STRUCT_JUSTIFIED: POD batch kernel arguments for PHYSICS.IntegrateVelocities.F64
struct SPhysicsIntegrateVelocitiesF64Args
{
    Float64* linVel;
    Float64* angVel;
    const Float64* force;
    const Float64* torque;
    const Float64* invMass;
    const Float64* invInertiaWorld;
    const Float64* gravityScale;
    const Float64* linearDamping;
    const Float64* angularDamping;
    Float64 gravityX;
    Float64 gravityY;
    Float64 gravityZ;
    Float64 dt;
    UInt32 count;
};

// GUCEF_STRUCT_JUSTIFIED: POD batch kernel arguments for PHYSICS.IntegrateVelocities.FX64 (Q32.32)
struct SPhysicsIntegrateVelocitiesFx64Args
{
    MATH::TFixed32_32* linVel;
    MATH::TFixed32_32* angVel;
    const MATH::TFixed32_32* force;
    const MATH::TFixed32_32* torque;
    const MATH::TFixed32_32* invMass;
    const MATH::TFixed32_32* invInertiaWorld;
    const MATH::TFixed32_32* gravityScale;
    const MATH::TFixed32_32* linearDamping;
    const MATH::TFixed32_32* angularDamping;
    MATH::TFixed32_32 gravityX;
    MATH::TFixed32_32 gravityY;
    MATH::TFixed32_32 gravityZ;
    MATH::TFixed32_32 dt;
    UInt32 count;
};

// GUCEF_STRUCT_JUSTIFIED: POD batch kernel arguments for PHYSICS.IntegratePositions.F32
struct SPhysicsIntegratePositionsF32Args
{
    Float32* positions;              /**< 3 * count */
    Float32* orientations;           /**< 4 * count (x, y, z, w) */
    const Float32* linVel;           /**< 3 * count */
    const Float32* angVel;           /**< 3 * count */
    Float32 dt;
    UInt32 count;
};

// GUCEF_STRUCT_JUSTIFIED: POD batch kernel arguments for PHYSICS.IntegratePositions.F64
struct SPhysicsIntegratePositionsF64Args
{
    Float64* positions;
    Float64* orientations;
    const Float64* linVel;
    const Float64* angVel;
    Float64 dt;
    UInt32 count;
};

// GUCEF_STRUCT_JUSTIFIED: POD batch kernel arguments for PHYSICS.IntegratePositions.FX64 (Q32.32)
struct SPhysicsIntegratePositionsFx64Args
{
    MATH::TFixed32_32* positions;
    MATH::TFixed32_32* orientations;
    const MATH::TFixed32_32* linVel;
    const MATH::TFixed32_32* angVel;
    MATH::TFixed32_32 dt;
    UInt32 count;
};

// GUCEF_STRUCT_JUSTIFIED: POD batch kernel arguments for PHYSICS.UpdateWorldInertia.F32
struct SPhysicsUpdateWorldInertiaF32Args
{
    const Float32* orientations;     /**< 4 * count (x, y, z, w) */
    const Float32* localInvInertia;  /**< 3 * count diagonal entries */
    Float32* worldInvInertia;        /**< 9 * count column-major */
    UInt32 count;
};

// GUCEF_STRUCT_JUSTIFIED: POD batch kernel arguments for PHYSICS.UpdateWorldInertia.F64
struct SPhysicsUpdateWorldInertiaF64Args
{
    const Float64* orientations;
    const Float64* localInvInertia;
    Float64* worldInvInertia;
    UInt32 count;
};

// GUCEF_STRUCT_JUSTIFIED: POD batch kernel arguments for PHYSICS.UpdateWorldInertia.FX64 (Q32.32)
struct SPhysicsUpdateWorldInertiaFx64Args
{
    const MATH::TFixed32_32* orientations;
    const MATH::TFixed32_32* localInvInertia;
    MATH::TFixed32_32* worldInvInertia;
    UInt32 count;
};

// GUCEF_STRUCT_JUSTIFIED: POD batch kernel arguments for PHYSICS.UpdateBounds.F32
struct SPhysicsUpdateBoundsF32Args
{
    const Float32* positions;        /**< 3 * count */
    const Float32* halfExtents;      /**< 3 * count */
    const Float32* orientations;     /**< 4 * count (x, y, z, w), optional (NULL = identity) */
    Float32* aabbMin;                /**< 3 * count */
    Float32* aabbMax;                /**< 3 * count */
    Float32 margin;
    UInt32 count;
};

// GUCEF_STRUCT_JUSTIFIED: POD batch kernel arguments for PHYSICS.UpdateBounds.F64
struct SPhysicsUpdateBoundsF64Args
{
    const Float64* positions;
    const Float64* halfExtents;
    const Float64* orientations;
    Float64* aabbMin;
    Float64* aabbMax;
    Float64 margin;
    UInt32 count;
};

// GUCEF_STRUCT_JUSTIFIED: POD batch kernel arguments for PHYSICS.SpherePairContacts.F32
struct SPhysicsSpherePairContactsF32Args
{
    const Float32* posA;             /**< 3 * count */
    const Float32* radA;             /**< count */
    const Float32* posB;             /**< 3 * count */
    const Float32* radB;             /**< count */
    Float32* outNormal;              /**< 3 * count (A -> B) */
    Float32* outPoint;               /**< 3 * count */
    Float32* outSeparation;          /**< count (negative = overlap) */
    UInt8* outHit;                   /**< count (1 if separation <= 0) */
    UInt32 count;
};

// GUCEF_STRUCT_JUSTIFIED: POD batch kernel arguments for PHYSICS.CapsulePairContacts.F32
struct SPhysicsCapsulePairContactsF32Args
{
    const Float32* a0;               /**< 3 * count */
    const Float32* a1;               /**< 3 * count */
    const Float32* radA;             /**< count */
    const Float32* b0;               /**< 3 * count */
    const Float32* b1;               /**< 3 * count */
    const Float32* radB;             /**< count */
    Float32* outNormal;              /**< 3 * count (A -> B) */
    Float32* outPoint;               /**< 3 * count */
    Float32* outSeparation;          /**< count */
    UInt8* outHit;                   /**< count */
    UInt32 count;
};

// GUCEF_STRUCT_JUSTIFIED: POD batch kernel arguments for PHYSICS.BoxPairContacts.F32
struct SPhysicsBoxPairContactsF32Args
{
    const Float32* posA;             /**< 3 * count */
    const Float32* quatA;            /**< 4 * count (x, y, z, w) */
    const Float32* halfA;            /**< 3 * count */
    const Float32* posB;             /**< 3 * count */
    const Float32* quatB;            /**< 4 * count (x, y, z, w) */
    const Float32* halfB;            /**< 3 * count */
    Float32* outNormal;              /**< 3 * count (A -> B) */
    Float32* outPoint;               /**< 3 * count */
    Float32* outSeparation;          /**< count */
    UInt8* outHit;                   /**< count */
    UInt32 count;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      ADL ARGUMENT VALIDATION & ALIGNMENT                                //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PHYSICS_FORCE_INLINE size_t
MathBatchAlignmentBits( const SPhysicsIntegrateVelocitiesF32Args& a )
{
    return (size_t) a.linVel | (size_t) a.angVel | (size_t) a.invMass;
}

GUCEF_PHYSICS_FORCE_INLINE bool
MathBatchArgumentsValid( MATH::TMathBatchKernel, const SPhysicsIntegrateVelocitiesF32Args& a )
{
    return a.count == 0U || ( GUCEF_NULL != a.linVel && GUCEF_NULL != a.angVel && GUCEF_NULL != a.invMass );
}

GUCEF_PHYSICS_FORCE_INLINE size_t
MathBatchAlignmentBits( const SPhysicsIntegrateVelocitiesF64Args& a )
{
    return (size_t) a.linVel | (size_t) a.angVel | (size_t) a.invMass;
}

GUCEF_PHYSICS_FORCE_INLINE bool
MathBatchArgumentsValid( MATH::TMathBatchKernel, const SPhysicsIntegrateVelocitiesF64Args& a )
{
    return a.count == 0U || ( GUCEF_NULL != a.linVel && GUCEF_NULL != a.angVel && GUCEF_NULL != a.invMass );
}

GUCEF_PHYSICS_FORCE_INLINE size_t
MathBatchAlignmentBits( const SPhysicsIntegrateVelocitiesFx64Args& a )
{
    return (size_t) a.linVel | (size_t) a.angVel | (size_t) a.invMass;
}

GUCEF_PHYSICS_FORCE_INLINE bool
MathBatchArgumentsValid( MATH::TMathBatchKernel, const SPhysicsIntegrateVelocitiesFx64Args& a )
{
    return a.count == 0U || ( GUCEF_NULL != a.linVel && GUCEF_NULL != a.angVel && GUCEF_NULL != a.invMass );
}

GUCEF_PHYSICS_FORCE_INLINE size_t
MathBatchAlignmentBits( const SPhysicsIntegratePositionsF32Args& a )
{
    return (size_t) a.positions | (size_t) a.orientations | (size_t) a.linVel | (size_t) a.angVel;
}

GUCEF_PHYSICS_FORCE_INLINE bool
MathBatchArgumentsValid( MATH::TMathBatchKernel, const SPhysicsIntegratePositionsF32Args& a )
{
    return a.count == 0U || ( GUCEF_NULL != a.positions && GUCEF_NULL != a.orientations && GUCEF_NULL != a.linVel && GUCEF_NULL != a.angVel );
}

GUCEF_PHYSICS_FORCE_INLINE size_t
MathBatchAlignmentBits( const SPhysicsIntegratePositionsF64Args& a )
{
    return (size_t) a.positions | (size_t) a.orientations | (size_t) a.linVel | (size_t) a.angVel;
}

GUCEF_PHYSICS_FORCE_INLINE bool
MathBatchArgumentsValid( MATH::TMathBatchKernel, const SPhysicsIntegratePositionsF64Args& a )
{
    return a.count == 0U || ( GUCEF_NULL != a.positions && GUCEF_NULL != a.orientations && GUCEF_NULL != a.linVel && GUCEF_NULL != a.angVel );
}

GUCEF_PHYSICS_FORCE_INLINE size_t
MathBatchAlignmentBits( const SPhysicsIntegratePositionsFx64Args& a )
{
    return (size_t) a.positions | (size_t) a.orientations | (size_t) a.linVel | (size_t) a.angVel;
}

GUCEF_PHYSICS_FORCE_INLINE bool
MathBatchArgumentsValid( MATH::TMathBatchKernel, const SPhysicsIntegratePositionsFx64Args& a )
{
    return a.count == 0U || ( GUCEF_NULL != a.positions && GUCEF_NULL != a.orientations && GUCEF_NULL != a.linVel && GUCEF_NULL != a.angVel );
}

GUCEF_PHYSICS_FORCE_INLINE size_t
MathBatchAlignmentBits( const SPhysicsUpdateWorldInertiaF32Args& a )
{
    return (size_t) a.orientations | (size_t) a.localInvInertia | (size_t) a.worldInvInertia;
}

GUCEF_PHYSICS_FORCE_INLINE bool
MathBatchArgumentsValid( MATH::TMathBatchKernel, const SPhysicsUpdateWorldInertiaF32Args& a )
{
    return a.count == 0U || ( GUCEF_NULL != a.orientations && GUCEF_NULL != a.localInvInertia && GUCEF_NULL != a.worldInvInertia );
}

GUCEF_PHYSICS_FORCE_INLINE size_t
MathBatchAlignmentBits( const SPhysicsUpdateWorldInertiaF64Args& a )
{
    return (size_t) a.orientations | (size_t) a.localInvInertia | (size_t) a.worldInvInertia;
}

GUCEF_PHYSICS_FORCE_INLINE bool
MathBatchArgumentsValid( MATH::TMathBatchKernel, const SPhysicsUpdateWorldInertiaF64Args& a )
{
    return a.count == 0U || ( GUCEF_NULL != a.orientations && GUCEF_NULL != a.localInvInertia && GUCEF_NULL != a.worldInvInertia );
}

GUCEF_PHYSICS_FORCE_INLINE size_t
MathBatchAlignmentBits( const SPhysicsUpdateWorldInertiaFx64Args& a )
{
    return (size_t) a.orientations | (size_t) a.localInvInertia | (size_t) a.worldInvInertia;
}

GUCEF_PHYSICS_FORCE_INLINE bool
MathBatchArgumentsValid( MATH::TMathBatchKernel, const SPhysicsUpdateWorldInertiaFx64Args& a )
{
    return a.count == 0U || ( GUCEF_NULL != a.orientations && GUCEF_NULL != a.localInvInertia && GUCEF_NULL != a.worldInvInertia );
}

GUCEF_PHYSICS_FORCE_INLINE size_t
MathBatchAlignmentBits( const SPhysicsUpdateBoundsF32Args& a )
{
    return (size_t) a.positions | (size_t) a.halfExtents | (size_t) a.aabbMin | (size_t) a.aabbMax;
}

GUCEF_PHYSICS_FORCE_INLINE bool
MathBatchArgumentsValid( MATH::TMathBatchKernel, const SPhysicsUpdateBoundsF32Args& a )
{
    return a.count == 0U || ( GUCEF_NULL != a.positions && GUCEF_NULL != a.halfExtents && GUCEF_NULL != a.aabbMin && GUCEF_NULL != a.aabbMax );
}

GUCEF_PHYSICS_FORCE_INLINE size_t
MathBatchAlignmentBits( const SPhysicsUpdateBoundsF64Args& a )
{
    return (size_t) a.positions | (size_t) a.halfExtents | (size_t) a.aabbMin | (size_t) a.aabbMax;
}

GUCEF_PHYSICS_FORCE_INLINE bool
MathBatchArgumentsValid( MATH::TMathBatchKernel, const SPhysicsUpdateBoundsF64Args& a )
{
    return a.count == 0U || ( GUCEF_NULL != a.positions && GUCEF_NULL != a.halfExtents && GUCEF_NULL != a.aabbMin && GUCEF_NULL != a.aabbMax );
}

GUCEF_PHYSICS_FORCE_INLINE size_t
MathBatchAlignmentBits( const SPhysicsSpherePairContactsF32Args& a )
{
    return (size_t) a.posA | (size_t) a.radA | (size_t) a.posB | (size_t) a.radB |
           (size_t) a.outNormal | (size_t) a.outPoint | (size_t) a.outSeparation | (size_t) a.outHit;
}

GUCEF_PHYSICS_FORCE_INLINE bool
MathBatchArgumentsValid( MATH::TMathBatchKernel, const SPhysicsSpherePairContactsF32Args& a )
{
    return a.count == 0U || ( GUCEF_NULL != a.posA && GUCEF_NULL != a.radA && GUCEF_NULL != a.posB && GUCEF_NULL != a.radB &&
                              GUCEF_NULL != a.outNormal && GUCEF_NULL != a.outPoint && GUCEF_NULL != a.outSeparation && GUCEF_NULL != a.outHit );
}

GUCEF_PHYSICS_FORCE_INLINE size_t
MathBatchAlignmentBits( const SPhysicsCapsulePairContactsF32Args& a )
{
    return (size_t) a.a0 | (size_t) a.a1 | (size_t) a.radA | (size_t) a.b0 | (size_t) a.b1 | (size_t) a.radB |
           (size_t) a.outNormal | (size_t) a.outPoint | (size_t) a.outSeparation | (size_t) a.outHit;
}

GUCEF_PHYSICS_FORCE_INLINE bool
MathBatchArgumentsValid( MATH::TMathBatchKernel, const SPhysicsCapsulePairContactsF32Args& a )
{
    return a.count == 0U || ( GUCEF_NULL != a.a0 && GUCEF_NULL != a.a1 && GUCEF_NULL != a.radA &&
                              GUCEF_NULL != a.b0 && GUCEF_NULL != a.b1 && GUCEF_NULL != a.radB &&
                              GUCEF_NULL != a.outNormal && GUCEF_NULL != a.outPoint && GUCEF_NULL != a.outSeparation && GUCEF_NULL != a.outHit );
}

GUCEF_PHYSICS_FORCE_INLINE size_t
MathBatchAlignmentBits( const SPhysicsBoxPairContactsF32Args& a )
{
    return (size_t) a.posA | (size_t) a.quatA | (size_t) a.halfA |
           (size_t) a.posB | (size_t) a.quatB | (size_t) a.halfB |
           (size_t) a.outNormal | (size_t) a.outPoint | (size_t) a.outSeparation | (size_t) a.outHit;
}

GUCEF_PHYSICS_FORCE_INLINE bool
MathBatchArgumentsValid( MATH::TMathBatchKernel, const SPhysicsBoxPairContactsF32Args& a )
{
    return a.count == 0U || ( GUCEF_NULL != a.posA && GUCEF_NULL != a.quatA && GUCEF_NULL != a.halfA &&
                              GUCEF_NULL != a.posB && GUCEF_NULL != a.quatB && GUCEF_NULL != a.halfB &&
                              GUCEF_NULL != a.outNormal && GUCEF_NULL != a.outPoint && GUCEF_NULL != a.outSeparation && GUCEF_NULL != a.outHit );
}

// GUCEF_STRUCT_JUSTIFIED: POD batch kernel arguments for PHYSICS.FluidPredict.F32
struct SPhysicsFluidPredictF32Args
{
    const Float32* pos;              /**< 3 * count */
    Float32* predPos;                /**< 3 * count */
    Float32* vel;                    /**< 3 * count */
    const UInt8* pinned;             /**< count, optional (may be NULL) */
    Float32 gravityX;
    Float32 gravityY;
    Float32 gravityZ;
    Float32 dt;
    Float32 maxSpeed;
    UInt32 count;
};

GUCEF_PHYSICS_FORCE_INLINE size_t
MathBatchAlignmentBits( const SPhysicsFluidPredictF32Args& a )
{
    return (size_t) a.pos | (size_t) a.predPos | (size_t) a.vel | (size_t) a.pinned;
}

GUCEF_PHYSICS_FORCE_INLINE bool
MathBatchArgumentsValid( MATH::TMathBatchKernel, const SPhysicsFluidPredictF32Args& a )
{
    return a.count == 0U || ( GUCEF_NULL != a.pos && GUCEF_NULL != a.predPos && GUCEF_NULL != a.vel );
}

// GUCEF_STRUCT_JUSTIFIED: POD batch kernel arguments for PHYSICS.ClothDistanceColor.F32
struct SPhysicsClothDistanceColorF32Args
{
    Float32* pos;                    /**< 3 * vertexCount (vertex-disjoint colour bucket) */
    const Float32* invMass;          /**< vertexCount */
    const UInt32* idxA;              /**< count */
    const UInt32* idxB;              /**< count */
    const Float32* restLen;          /**< count */
    const Float32* compliance;       /**< count */
    Float32* lambda;                 /**< count */
    Float32 dt;
    UInt32 count;
};

GUCEF_PHYSICS_FORCE_INLINE size_t
MathBatchAlignmentBits( const SPhysicsClothDistanceColorF32Args& a )
{
    return (size_t) a.pos | (size_t) a.invMass | (size_t) a.idxA | (size_t) a.idxB |
           (size_t) a.restLen | (size_t) a.compliance | (size_t) a.lambda;
}

GUCEF_PHYSICS_FORCE_INLINE bool
MathBatchArgumentsValid( MATH::TMathBatchKernel, const SPhysicsClothDistanceColorF32Args& a )
{
    return a.count == 0U || ( GUCEF_NULL != a.pos && GUCEF_NULL != a.invMass &&
                              GUCEF_NULL != a.idxA && GUCEF_NULL != a.idxB &&
                              GUCEF_NULL != a.restLen && GUCEF_NULL != a.compliance && GUCEF_NULL != a.lambda );
}

// GUCEF_STRUCT_JUSTIFIED: POD batch kernel arguments for PHYSICS.ForceFieldEvalBodies.F32
struct SPhysicsForceFieldEvalBodiesF32Args
{
    const Float32* pos;              /**< 3 * count */
    Float32* outForce;               /**< 3 * count */
    Float32 centerX;
    Float32 centerY;
    Float32 centerZ;
    Float32 radius;
    Float32 radialStrength;
    Float32 linearFX;
    Float32 linearFY;
    Float32 linearFZ;
    UInt32 count;
};

GUCEF_PHYSICS_FORCE_INLINE size_t
MathBatchAlignmentBits( const SPhysicsForceFieldEvalBodiesF32Args& a )
{
    return (size_t) a.pos | (size_t) a.outForce;
}

GUCEF_PHYSICS_FORCE_INLINE bool
MathBatchArgumentsValid( MATH::TMathBatchKernel, const SPhysicsForceFieldEvalBodiesF32Args& a )
{
    return a.count == 0U || ( GUCEF_NULL != a.pos && GUCEF_NULL != a.outForce );
}

// GUCEF_STRUCT_JUSTIFIED: POD batch kernel arguments for PHYSICS.QueryRayBatch.F32
struct SPhysicsQueryRayBatchF32Args
{
    const Float32* rayOrigins;       /**< 3 * count */
    const Float32* rayDirs;          /**< 3 * count (unit directions) */
    const Float32* rayMaxDists;      /**< count */
    const Float32* sphereCenters;    /**< 3 * sphereCount */
    const Float32* sphereRadii;      /**< sphereCount */
    UInt32 sphereCount;
    Float32* outHitDist;             /**< count */
    Int32* outHitIndex;              /**< count (-1 on miss) */
    UInt32 count;
};

GUCEF_PHYSICS_FORCE_INLINE size_t
MathBatchAlignmentBits( const SPhysicsQueryRayBatchF32Args& a )
{
    return (size_t) a.rayOrigins | (size_t) a.rayDirs | (size_t) a.rayMaxDists |
           (size_t) a.sphereCenters | (size_t) a.sphereRadii |
           (size_t) a.outHitDist | (size_t) a.outHitIndex;
}

GUCEF_PHYSICS_FORCE_INLINE bool
MathBatchArgumentsValid( MATH::TMathBatchKernel, const SPhysicsQueryRayBatchF32Args& a )
{
    return a.count == 0U || ( GUCEF_NULL != a.rayOrigins && GUCEF_NULL != a.rayDirs && GUCEF_NULL != a.rayMaxDists &&
                              ( a.sphereCount == 0U || ( GUCEF_NULL != a.sphereCenters && GUCEF_NULL != a.sphereRadii ) ) &&
                              GUCEF_NULL != a.outHitDist && GUCEF_NULL != a.outHitIndex );
}

// GUCEF_STRUCT_JUSTIFIED: POD batch kernel arguments for PHYSICS.NBodyGravity.F64
struct SPhysicsNBodyGravityF64Args
{
    const Float64* pos;              /**< 3 * bodyCount */
    const Float64* mass;             /**< bodyCount */
    Float64* outAcc;                 /**< 3 * bodyCount */
    Float64 gravitationalConstant;
    Float64 softeningSq;
    UInt32 bodyCount;
    UInt32 targetBegin;
    UInt32 targetCount;
};

GUCEF_PHYSICS_FORCE_INLINE size_t
MathBatchAlignmentBits( const SPhysicsNBodyGravityF64Args& a )
{
    return (size_t) a.pos | (size_t) a.mass | (size_t) a.outAcc;
}

GUCEF_PHYSICS_FORCE_INLINE bool
MathBatchArgumentsValid( MATH::TMathBatchKernel, const SPhysicsNBodyGravityF64Args& a )
{
    return a.targetCount == 0U ||
           ( GUCEF_NULL != a.pos && GUCEF_NULL != a.mass && GUCEF_NULL != a.outAcc &&
             a.targetBegin <= a.bodyCount && a.targetCount <= ( a.bodyCount - a.targetBegin ) );
}

// GUCEF_STRUCT_JUSTIFIED: POD batch kernel arguments for PHYSICS.KeplerPropagate.F64
struct SPhysicsKeplerPropagateF64Args
{
    Float64* pos;                    /**< 3 * count */
    Float64* vel;                    /**< 3 * count */
    const Float64* mu;               /**< count, optional (falls back to defaultMu) */
    Float64 defaultMu;
    Float64 dt;
    UInt32 count;
};

GUCEF_PHYSICS_FORCE_INLINE size_t
MathBatchAlignmentBits( const SPhysicsKeplerPropagateF64Args& a )
{
    return (size_t) a.pos | (size_t) a.vel | (size_t) a.mu;
}

GUCEF_PHYSICS_FORCE_INLINE bool
MathBatchArgumentsValid( MATH::TMathBatchKernel, const SPhysicsKeplerPropagateF64Args& a )
{
    return a.count == 0U || ( GUCEF_NULL != a.pos && GUCEF_NULL != a.vel );
}

// GUCEF_STRUCT_JUSTIFIED: POD batch kernel arguments for PHYSICS.AtmoDrag.F64
struct SPhysicsAtmoDragF64Args
{
    const Float64* pos;              /**< 3 * count */
    const Float64* vel;              /**< 3 * count */
    const Float64* dragAreaOverMass; /**< count (Cd * A / m) */
    Float64* outAcc;                 /**< 3 * count */
    Float64 planetRadiusM;
    Float64 surfaceDensityKgM3;
    Float64 scaleHeightM;
    UInt32 useUS76;                  /**< 0 = exponential, 1 = US Standard 1976 */
    UInt32 count;
};

GUCEF_PHYSICS_FORCE_INLINE size_t
MathBatchAlignmentBits( const SPhysicsAtmoDragF64Args& a )
{
    return (size_t) a.pos | (size_t) a.vel | (size_t) a.dragAreaOverMass | (size_t) a.outAcc;
}

GUCEF_PHYSICS_FORCE_INLINE bool
MathBatchArgumentsValid( MATH::TMathBatchKernel, const SPhysicsAtmoDragF64Args& a )
{
    return a.count == 0U ||
           ( GUCEF_NULL != a.pos && GUCEF_NULL != a.vel &&
             GUCEF_NULL != a.dragAreaOverMass && GUCEF_NULL != a.outAcc );
}

// GUCEF_STRUCT_JUSTIFIED: POD batch kernel arguments for PHYSICS.ChargedParticleBoris.F64
struct SPhysicsChargedParticleBorisF64Args
{
    Float64* pos;                    /**< 3 * count (m) */
    Float64* vel;                    /**< 3 * count (m/s, relativistic Boris pusher) */
    const Float64* chargeC;          /**< count (C) */
    const Float64* massKg;           /**< count (kg) */
    Float64 ex;
    Float64 ey;
    Float64 ez;
    Float64 bx;
    Float64 by;
    Float64 bz;
    Float64 dt;
    UInt32 count;
};

GUCEF_PHYSICS_FORCE_INLINE size_t
MathBatchAlignmentBits( const SPhysicsChargedParticleBorisF64Args& a )
{
    return (size_t) a.pos | (size_t) a.vel | (size_t) a.chargeC | (size_t) a.massKg;
}

GUCEF_PHYSICS_FORCE_INLINE bool
MathBatchArgumentsValid( MATH::TMathBatchKernel, const SPhysicsChargedParticleBorisF64Args& a )
{
    return a.count == 0U ||
           ( GUCEF_NULL != a.pos && GUCEF_NULL != a.vel &&
             GUCEF_NULL != a.chargeC && GUCEF_NULL != a.massKg );
}

// GUCEF_STRUCT_JUSTIFIED: POD batch kernel arguments for PHYSICS.CoulombNBody.F64
struct SPhysicsCoulombNBodyF64Args
{
    const Float64* pos;              /**< 3 * bodyCount */
    const Float64* chargeC;          /**< bodyCount */
    const Float64* massKg;           /**< bodyCount */
    Float64* outAcc;                 /**< 3 * bodyCount */
    Float64 coulombK;
    Float64 softeningSq;
    UInt32 bodyCount;
    UInt32 targetBegin;
    UInt32 targetCount;
};

GUCEF_PHYSICS_FORCE_INLINE size_t
MathBatchAlignmentBits( const SPhysicsCoulombNBodyF64Args& a )
{
    return (size_t) a.pos | (size_t) a.chargeC | (size_t) a.massKg | (size_t) a.outAcc;
}

GUCEF_PHYSICS_FORCE_INLINE bool
MathBatchArgumentsValid( MATH::TMathBatchKernel, const SPhysicsCoulombNBodyF64Args& a )
{
    return a.targetCount == 0U ||
           ( GUCEF_NULL != a.pos && GUCEF_NULL != a.chargeC && GUCEF_NULL != a.massKg && GUCEF_NULL != a.outAcc &&
             a.targetBegin <= a.bodyCount && a.targetCount <= ( a.bodyCount - a.targetBegin ) );
}

// GUCEF_STRUCT_JUSTIFIED: POD batch kernel arguments for PHYSICS.IsotopeDecayBatch.F64
struct SPhysicsIsotopeDecayBatchF64Args
{
    Float64* nucleiCount;            /**< count (updated in-place) */
    const Float64* halfLifeS;        /**< count (<= 0 denotes stable) */
    const Float64* decayEnergyMeV;   /**< count, optional */
    Float64* outActivityBq;          /**< count, optional */
    Float64* outDecayHeatW;          /**< count, optional */
    Float64 dt;
    UInt32 count;
};

GUCEF_PHYSICS_FORCE_INLINE size_t
MathBatchAlignmentBits( const SPhysicsIsotopeDecayBatchF64Args& a )
{
    return (size_t) a.nucleiCount | (size_t) a.halfLifeS | (size_t) a.decayEnergyMeV |
           (size_t) a.outActivityBq | (size_t) a.outDecayHeatW;
}

GUCEF_PHYSICS_FORCE_INLINE bool
MathBatchArgumentsValid( MATH::TMathBatchKernel, const SPhysicsIsotopeDecayBatchF64Args& a )
{
    return a.count == 0U || ( GUCEF_NULL != a.nucleiCount && GUCEF_NULL != a.halfLifeS );
}

// GUCEF_STRUCT_JUSTIFIED: POD batch kernel arguments for PHYSICS.SchwarzschildGeodesicBatch.F64
struct SPhysicsSchwarzschildGeodesicBatchF64Args
{
    Float64* r;                      /**< count */
    Float64* phi;                    /**< count */
    Float64* pr;                     /**< count */
    const Float64* angularMomentumL; /**< count */
    const Float64* energyE;          /**< count, optional */
    const UInt8* isNull;             /**< count (1 = photon, 0 = massive) */
    UInt8* captured;                 /**< count (1 if captured at horizon) */
    Float64 massKg;
    Float64 dLambda;
    UInt32 subSteps;
    UInt32 count;
};

GUCEF_PHYSICS_FORCE_INLINE size_t
MathBatchAlignmentBits( const SPhysicsSchwarzschildGeodesicBatchF64Args& a )
{
    return (size_t) a.r | (size_t) a.phi | (size_t) a.pr |
           (size_t) a.angularMomentumL | (size_t) a.energyE |
           (size_t) a.isNull | (size_t) a.captured;
}

GUCEF_PHYSICS_FORCE_INLINE bool
MathBatchArgumentsValid( MATH::TMathBatchKernel, const SPhysicsSchwarzschildGeodesicBatchF64Args& a )
{
    return a.count == 0U ||
           ( GUCEF_NULL != a.r && GUCEF_NULL != a.phi && GUCEF_NULL != a.pr &&
             GUCEF_NULL != a.angularMomentumL && GUCEF_NULL != a.isNull && GUCEF_NULL != a.captured );
}

// GUCEF_STRUCT_JUSTIFIED: POD batch kernel arguments for PHYSICS.LennardJonesNBody.F64
struct SPhysicsLennardJonesNBodyF64Args
{
    const Float64* pos;              /**< 3 * bodyCount */
    const Float64* massKg;           /**< bodyCount */
    Float64* outAcc;                 /**< 3 * bodyCount */
    Float64 epsilon;
    Float64 sigma;
    Float64 cutoffRadius;
    UInt32 bodyCount;
    UInt32 targetBegin;
    UInt32 targetCount;
};

GUCEF_PHYSICS_FORCE_INLINE size_t
MathBatchAlignmentBits( const SPhysicsLennardJonesNBodyF64Args& a )
{
    return (size_t) a.pos | (size_t) a.massKg | (size_t) a.outAcc;
}

GUCEF_PHYSICS_FORCE_INLINE bool
MathBatchArgumentsValid( MATH::TMathBatchKernel, const SPhysicsLennardJonesNBodyF64Args& a )
{
    return a.targetCount == 0U ||
           ( GUCEF_NULL != a.pos && GUCEF_NULL != a.massKg && GUCEF_NULL != a.outAcc &&
             a.targetBegin <= a.bodyCount && a.targetCount <= ( a.bodyCount - a.targetBegin ) );
}

// GUCEF_STRUCT_JUSTIFIED: POD batch kernel arguments for PHYSICS.YukawaScreenedNBody.F64
struct SPhysicsYukawaScreenedNBodyF64Args
{
    const Float64* pos;              /**< 3 * bodyCount */
    const Float64* charge;           /**< bodyCount */
    const Float64* massKg;           /**< bodyCount */
    Float64* outAcc;                 /**< 3 * bodyCount */
    Float64 couplingG;
    Float64 screeningKappa;
    Float64 softeningSq;
    UInt32 bodyCount;
    UInt32 targetBegin;
    UInt32 targetCount;
};

GUCEF_PHYSICS_FORCE_INLINE size_t
MathBatchAlignmentBits( const SPhysicsYukawaScreenedNBodyF64Args& a )
{
    return (size_t) a.pos | (size_t) a.charge | (size_t) a.massKg | (size_t) a.outAcc;
}

GUCEF_PHYSICS_FORCE_INLINE bool
MathBatchArgumentsValid( MATH::TMathBatchKernel, const SPhysicsYukawaScreenedNBodyF64Args& a )
{
    return a.targetCount == 0U ||
           ( GUCEF_NULL != a.pos && GUCEF_NULL != a.charge && GUCEF_NULL != a.massKg && GUCEF_NULL != a.outAcc &&
             a.targetBegin <= a.bodyCount && a.targetCount <= ( a.bodyCount - a.targetBegin ) );
}

// GUCEF_STRUCT_JUSTIFIED: POD batch kernel arguments for PHYSICS.AerodynamicLiftDrag.F64
struct SPhysicsAerodynamicLiftDragF64Args
{
    const Float64* densityKgM3;      /**< count */
    const Float64* speedMS;          /**< count */
    const Float64* refAreaM2;        /**< count */
    const Float64* cl;               /**< count */
    const Float64* cd;               /**< count */
    Float64* outLiftN;               /**< count */
    Float64* outDragN;               /**< count */
    UInt32 count;
};

GUCEF_PHYSICS_FORCE_INLINE size_t
MathBatchAlignmentBits( const SPhysicsAerodynamicLiftDragF64Args& a )
{
    return (size_t) a.densityKgM3 | (size_t) a.speedMS | (size_t) a.refAreaM2 |
           (size_t) a.cl | (size_t) a.cd | (size_t) a.outLiftN | (size_t) a.outDragN;
}

GUCEF_PHYSICS_FORCE_INLINE bool
MathBatchArgumentsValid( MATH::TMathBatchKernel, const SPhysicsAerodynamicLiftDragF64Args& a )
{
    return a.count == 0U ||
           ( GUCEF_NULL != a.densityKgM3 && GUCEF_NULL != a.speedMS && GUCEF_NULL != a.refAreaM2 &&
             GUCEF_NULL != a.cl && GUCEF_NULL != a.cd && GUCEF_NULL != a.outLiftN && GUCEF_NULL != a.outDragN );
}

// GUCEF_STRUCT_JUSTIFIED: POD batch kernel arguments for PHYSICS.Wave1DStep.F64
struct SPhysicsWave1DStepF64Args
{
    const Float64* uPrev;            /**< full grid (interior at [offset..offset+count)) */
    const Float64* uCurr;            /**< full grid */
    Float64* uNext;                  /**< full grid */
    Float64 cflSq;
    UInt32 gridBegin;                /**< first interior index to update (usually 1) */
    UInt32 count;                    /**< number of interior points to update */
};

GUCEF_PHYSICS_FORCE_INLINE size_t
MathBatchAlignmentBits( const SPhysicsWave1DStepF64Args& a )
{
    return (size_t) a.uPrev | (size_t) a.uCurr | (size_t) a.uNext;
}

GUCEF_PHYSICS_FORCE_INLINE bool
MathBatchArgumentsValid( MATH::TMathBatchKernel, const SPhysicsWave1DStepF64Args& a )
{
    return a.count == 0U || ( GUCEF_NULL != a.uPrev && GUCEF_NULL != a.uCurr && GUCEF_NULL != a.uNext && a.gridBegin >= 1U );
}

// GUCEF_STRUCT_JUSTIFIED: POD batch kernel arguments for PHYSICS.HairStrandStep.F64
struct SPhysicsHairStrandStepF64Args
{
    Float64* pos;               /**< 3 * count * particlesPerStrand */
    Float64* prevPos;           /**< 3 * count * particlesPerStrand */
    const Float64* restLen;     /**< count * (particlesPerStrand - 1) */
    Float64 gravityX;
    Float64 gravityY;
    Float64 gravityZ;
    Float64 windX;
    Float64 windY;
    Float64 windZ;
    Float64 damping;            /**< velocity damping in [0..1] per step */
    Float64 dt;
    UInt32 particlesPerStrand;  /**< >= 2 */
    UInt32 solverIterations;    /**< >= 1 */
    UInt32 count;               /**< number of strands */
};

GUCEF_PHYSICS_FORCE_INLINE size_t
MathBatchAlignmentBits( const SPhysicsHairStrandStepF64Args& a )
{
    return (size_t) a.pos | (size_t) a.prevPos | (size_t) a.restLen;
}

GUCEF_PHYSICS_FORCE_INLINE bool
MathBatchArgumentsValid( MATH::TMathBatchKernel, const SPhysicsHairStrandStepF64Args& a )
{
    return a.count == 0U ||
           ( GUCEF_NULL != a.pos && GUCEF_NULL != a.prevPos && GUCEF_NULL != a.restLen &&
             a.particlesPerStrand >= 2U );
}

// GUCEF_STRUCT_JUSTIFIED: POD batch kernel arguments for PHYSICS.ShallowWaterStep.F64
struct SPhysicsShallowWaterStepF64Args
{
    const Float64* hPrev;       /**< full grid (nx * nz) */
    const Float64* hCurr;       /**< full grid (nx * nz) */
    Float64* hNext;             /**< full grid (nx * nz) */
    Float64 cflSq;              /**< (c * dt / cellSize)^2 */
    Float64 dampingFactor;      /**< velocity damping multiplier in [0..1] */
    UInt32 nx;                  /**< grid width (>= 3) */
    UInt32 nz;                  /**< grid height (>= 3) */
    UInt32 cellBegin;           /**< first flat cell index */
    UInt32 count;               /**< number of flat cells to process */
};

GUCEF_PHYSICS_FORCE_INLINE size_t
MathBatchAlignmentBits( const SPhysicsShallowWaterStepF64Args& a )
{
    return (size_t) a.hPrev | (size_t) a.hCurr | (size_t) a.hNext;
}

GUCEF_PHYSICS_FORCE_INLINE bool
MathBatchArgumentsValid( MATH::TMathBatchKernel, const SPhysicsShallowWaterStepF64Args& a )
{
    return a.count == 0U ||
           ( GUCEF_NULL != a.hPrev && GUCEF_NULL != a.hCurr && GUCEF_NULL != a.hNext &&
             a.nx >= 3U && a.nz >= 3U &&
             a.cellBegin <= ( a.nx * a.nz ) && a.count <= ( a.nx * a.nz - a.cellBegin ) );
}

// GUCEF_STRUCT_JUSTIFIED: POD batch kernel arguments for PHYSICS.TerrainImprint.F64
struct SPhysicsTerrainImprintF64Args
{
    const Float64* contactPressure;  /**< count */
    const Float64* tireWidthB;       /**< count */
    Float64* outSinkage;             /**< count */
    Float64* outRutDepth;            /**< count, optional (may be GUCEF_NULL) */
    Float64 kc;
    Float64 kphi;
    Float64 n;
    Float64 elastoplasticRecovery;
    Float64 maxSinkage;
    UInt32 count;
};

GUCEF_PHYSICS_FORCE_INLINE size_t
MathBatchAlignmentBits( const SPhysicsTerrainImprintF64Args& a )
{
    return (size_t) a.contactPressure | (size_t) a.tireWidthB | (size_t) a.outSinkage | (size_t) a.outRutDepth;
}

GUCEF_PHYSICS_FORCE_INLINE bool
MathBatchArgumentsValid( MATH::TMathBatchKernel, const SPhysicsTerrainImprintF64Args& a )
{
    return a.count == 0U ||
           ( GUCEF_NULL != a.contactPressure && GUCEF_NULL != a.tireWidthB && GUCEF_NULL != a.outSinkage );
}

// GUCEF_STRUCT_JUSTIFIED: POD batch kernel arguments for PHYSICS.PhysicsLodEval.F64
struct SPhysicsPhysicsLodEvalF64Args
{
    const Float64* bodyPos;          /**< 3 * count */
    const UInt8* prevTier;           /**< count, optional (may be GUCEF_NULL) */
    Float64* outDistance;            /**< count */
    UInt8* outTier;                  /**< count */
    Float64 observerX;
    Float64 observerY;
    Float64 observerZ;
    Float64 fullMaxDist;
    Float64 reducedMaxDist;
    Float64 kinematicMaxDist;
    Float64 hysteresis;
    UInt32 count;
};

GUCEF_PHYSICS_FORCE_INLINE size_t
MathBatchAlignmentBits( const SPhysicsPhysicsLodEvalF64Args& a )
{
    return (size_t) a.bodyPos | (size_t) a.prevTier | (size_t) a.outDistance | (size_t) a.outTier;
}

GUCEF_PHYSICS_FORCE_INLINE bool
MathBatchArgumentsValid( MATH::TMathBatchKernel, const SPhysicsPhysicsLodEvalF64Args& a )
{
    return a.count == 0U ||
           ( GUCEF_NULL != a.bodyPos && GUCEF_NULL != a.outDistance && GUCEF_NULL != a.outTier );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Registers and implements the 14 built-in PHYSICS.* batch kernels (IDs 320..333)
 *  in MATH::CMathBatchDispatcher, providing bit-exact SCALAR reference implementations
 *  for all 14 kernels and bit-exact non-FMA SSE2 SIMD providers for F32 hot kernels.
 */
class GUCEF_PHYSICS_PUBLIC_CPP CPhysicsBatchKernels
{
    public:

    static UInt32 RegisterBuiltInKernels( MATH::CMathBatchDispatcher& dispatcher, const void* owner );
    static UInt32 UnregisterBuiltInKernels( MATH::CMathBatchDispatcher& dispatcher, const void* owner );

    static const char* GetKernelId( UInt32 kernelId );
    static bool IsKernelAlwaysDeterministic( UInt32 kernelId );

    /* Scalar bit-exact entry points (also usable by bridge plugins for chunked multicore runs) */
    static MATH::TMathStatus IntegrateVelocitiesF32Scalar( void* context, const SPhysicsIntegrateVelocitiesF32Args& args );
    static MATH::TMathStatus IntegrateVelocitiesF64Scalar( void* context, const SPhysicsIntegrateVelocitiesF64Args& args );
    static MATH::TMathStatus IntegrateVelocitiesFx64Scalar( void* context, const SPhysicsIntegrateVelocitiesFx64Args& args );
    static MATH::TMathStatus IntegratePositionsF32Scalar( void* context, const SPhysicsIntegratePositionsF32Args& args );
    static MATH::TMathStatus IntegratePositionsF64Scalar( void* context, const SPhysicsIntegratePositionsF64Args& args );
    static MATH::TMathStatus IntegratePositionsFx64Scalar( void* context, const SPhysicsIntegratePositionsFx64Args& args );
    static MATH::TMathStatus UpdateWorldInertiaF32Scalar( void* context, const SPhysicsUpdateWorldInertiaF32Args& args );
    static MATH::TMathStatus UpdateWorldInertiaF64Scalar( void* context, const SPhysicsUpdateWorldInertiaF64Args& args );
    static MATH::TMathStatus UpdateWorldInertiaFx64Scalar( void* context, const SPhysicsUpdateWorldInertiaFx64Args& args );
    static MATH::TMathStatus UpdateBoundsF32Scalar( void* context, const SPhysicsUpdateBoundsF32Args& args );
    static MATH::TMathStatus UpdateBoundsF64Scalar( void* context, const SPhysicsUpdateBoundsF64Args& args );
    static MATH::TMathStatus SpherePairContactsF32Scalar( void* context, const SPhysicsSpherePairContactsF32Args& args );
    static MATH::TMathStatus CapsulePairContactsF32Scalar( void* context, const SPhysicsCapsulePairContactsF32Args& args );
    static MATH::TMathStatus BoxPairContactsF32Scalar( void* context, const SPhysicsBoxPairContactsF32Args& args );
    static MATH::TMathStatus FluidPredictF32Scalar( void* context, const SPhysicsFluidPredictF32Args& args );
    static MATH::TMathStatus ClothDistanceColorF32Scalar( void* context, const SPhysicsClothDistanceColorF32Args& args );
    static MATH::TMathStatus ForceFieldEvalBodiesF32Scalar( void* context, const SPhysicsForceFieldEvalBodiesF32Args& args );
    static MATH::TMathStatus QueryRayBatchF32Scalar( void* context, const SPhysicsQueryRayBatchF32Args& args );
    static MATH::TMathStatus NBodyGravityF64Scalar( void* context, const SPhysicsNBodyGravityF64Args& args );
    static MATH::TMathStatus KeplerPropagateF64Scalar( void* context, const SPhysicsKeplerPropagateF64Args& args );
    static MATH::TMathStatus AtmoDragF64Scalar( void* context, const SPhysicsAtmoDragF64Args& args );
    static MATH::TMathStatus ChargedParticleBorisF64Scalar( void* context, const SPhysicsChargedParticleBorisF64Args& args );
    static MATH::TMathStatus CoulombNBodyF64Scalar( void* context, const SPhysicsCoulombNBodyF64Args& args );
    static MATH::TMathStatus IsotopeDecayBatchF64Scalar( void* context, const SPhysicsIsotopeDecayBatchF64Args& args );
    static MATH::TMathStatus SchwarzschildGeodesicBatchF64Scalar( void* context, const SPhysicsSchwarzschildGeodesicBatchF64Args& args );
    static MATH::TMathStatus LennardJonesNBodyF64Scalar( void* context, const SPhysicsLennardJonesNBodyF64Args& args );
    static MATH::TMathStatus YukawaScreenedNBodyF64Scalar( void* context, const SPhysicsYukawaScreenedNBodyF64Args& args );
    static MATH::TMathStatus AerodynamicLiftDragF64Scalar( void* context, const SPhysicsAerodynamicLiftDragF64Args& args );
    static MATH::TMathStatus Wave1DStepF64Scalar( void* context, const SPhysicsWave1DStepF64Args& args );
    static MATH::TMathStatus HairStrandStepF64Scalar( void* context, const SPhysicsHairStrandStepF64Args& args );
    static MATH::TMathStatus ShallowWaterStepF64Scalar( void* context, const SPhysicsShallowWaterStepF64Args& args );
    static MATH::TMathStatus TerrainImprintF64Scalar( void* context, const SPhysicsTerrainImprintF64Args& args );
    static MATH::TMathStatus PhysicsLodEvalF64Scalar( void* context, const SPhysicsPhysicsLodEvalF64Args& args );

    /* SSE2 bit-exact entry points (non-FMA; fall back cleanly to scalar when SSE2 is disabled) */
    static MATH::TMathStatus IntegrateVelocitiesF32Simd( void* context, const SPhysicsIntegrateVelocitiesF32Args& args );
    static MATH::TMathStatus IntegratePositionsF32Simd( void* context, const SPhysicsIntegratePositionsF32Args& args );
    static MATH::TMathStatus SpherePairContactsF32Simd( void* context, const SPhysicsSpherePairContactsF32Args& args );
    static MATH::TMathStatus FluidPredictF32Simd( void* context, const SPhysicsFluidPredictF32Args& args );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_PHYSICSBATCHKERNELS_H ? */
