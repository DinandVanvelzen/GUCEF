/*
 *  computebridgePHYSICS: GUCEF compute bridge plugin for gucefPHYSICS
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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_MATH_CMATHGLOBAL_H
#include "gucefMATH_CMathGlobal.h"
#define GUCEF_MATH_CMATHGLOBAL_H
#endif /* GUCEF_MATH_CMATHGLOBAL_H ? */

#ifndef GUCEF_COMPUTE_CCOMPUTEGLOBAL_H
#include "gucefCOMPUTE_CComputeGlobal.h"
#define GUCEF_COMPUTE_CCOMPUTEGLOBAL_H
#endif /* GUCEF_COMPUTE_CCOMPUTEGLOBAL_H ? */

#ifndef GUCEF_PHYSICS_CPHYSICSGLOBAL_H
#include "gucefPHYSICS_CPhysicsGlobal.h"
#define GUCEF_PHYSICS_CPHYSICSGLOBAL_H
#endif /* GUCEF_PHYSICS_CPHYSICSGLOBAL_H ? */

#ifndef GUCEF_PHYSICS_PHYSICSBATCHKERNELS_H
#include "gucefPHYSICS_PhysicsBatchKernels.h"
#define GUCEF_PHYSICS_PHYSICSBATCHKERNELS_H
#endif /* GUCEF_PHYSICS_PHYSICSBATCHKERNELS_H ? */

#include "computebridgePHYSICS_CPhysicsBridgeGlobal.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace COMPUTEBRIDGEPHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      MULTICORE CHUNK BODIES                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

class CPhysicsBatchChunkBody : public COMPUTE::CCpuParallelFor::CBody
{
    public:

    static const UInt32 ChunkItems = 64U;

    CPhysicsBatchChunkBody( UInt32 kernelId, const void* args, UInt32 totalCount )
        : m_kernelId( kernelId )
        , m_args( args )
        , m_totalCount( totalCount )
    {
    }

    virtual ~CPhysicsBatchChunkBody() GUCEF_VIRTUAL_OVERRIDE {}

    virtual void ExecuteChunk( UInt32 chunkIndex, void*, UInt32 ) GUCEF_VIRTUAL_OVERRIDE
    {
        const UInt32 begin = chunkIndex * ChunkItems;
        if ( begin >= m_totalCount )
            return;
        UInt32 count = m_totalCount - begin;
        if ( count > ChunkItems )
            count = ChunkItems;
        DispatchSlice( m_kernelId, m_args, begin, count );
    }

    static MATH::TMathStatus DispatchSlice( UInt32 kernelId, const void* rawArgs, UInt32 begin, UInt32 count )
    {
        using namespace PHYSICS;
        switch ( kernelId )
        {
            case PHYSICSBATCHKERNEL_INTEGRATE_VELOCITIES_F32:
            {
                const SPhysicsIntegrateVelocitiesF32Args& src = *static_cast< const SPhysicsIntegrateVelocitiesF32Args* >( rawArgs );
                SPhysicsIntegrateVelocitiesF32Args s = src;
                s.linVel = src.linVel + begin * 3U;
                s.angVel = src.angVel + begin * 3U;
                s.force = ( GUCEF_NULL != src.force ) ? ( src.force + begin * 3U ) : GUCEF_NULL;
                s.torque = ( GUCEF_NULL != src.torque ) ? ( src.torque + begin * 3U ) : GUCEF_NULL;
                s.invMass = src.invMass + begin;
                s.invInertiaWorld = ( GUCEF_NULL != src.invInertiaWorld ) ? ( src.invInertiaWorld + begin * 9U ) : GUCEF_NULL;
                s.gravityScale = ( GUCEF_NULL != src.gravityScale ) ? ( src.gravityScale + begin ) : GUCEF_NULL;
                s.linearDamping = ( GUCEF_NULL != src.linearDamping ) ? ( src.linearDamping + begin ) : GUCEF_NULL;
                s.angularDamping = ( GUCEF_NULL != src.angularDamping ) ? ( src.angularDamping + begin ) : GUCEF_NULL;
                s.count = count;
                return CPhysicsBatchKernels::IntegrateVelocitiesF32Simd( GUCEF_NULL, s );
            }
            case PHYSICSBATCHKERNEL_INTEGRATE_POSITIONS_F32:
            {
                const SPhysicsIntegratePositionsF32Args& src = *static_cast< const SPhysicsIntegratePositionsF32Args* >( rawArgs );
                SPhysicsIntegratePositionsF32Args s = src;
                s.positions = src.positions + begin * 3U;
                s.orientations = src.orientations + begin * 4U;
                s.linVel = src.linVel + begin * 3U;
                s.angVel = src.angVel + begin * 3U;
                s.count = count;
                return CPhysicsBatchKernels::IntegratePositionsF32Simd( GUCEF_NULL, s );
            }
            case PHYSICSBATCHKERNEL_UPDATE_WORLD_INERTIA_F32:
            {
                const SPhysicsUpdateWorldInertiaF32Args& src = *static_cast< const SPhysicsUpdateWorldInertiaF32Args* >( rawArgs );
                SPhysicsUpdateWorldInertiaF32Args s = src;
                s.orientations = src.orientations + begin * 4U;
                s.localInvInertia = src.localInvInertia + begin * 3U;
                s.worldInvInertia = src.worldInvInertia + begin * 9U;
                s.count = count;
                return CPhysicsBatchKernels::UpdateWorldInertiaF32Scalar( GUCEF_NULL, s );
            }
            case PHYSICSBATCHKERNEL_UPDATE_BOUNDS_F32:
            {
                const SPhysicsUpdateBoundsF32Args& src = *static_cast< const SPhysicsUpdateBoundsF32Args* >( rawArgs );
                SPhysicsUpdateBoundsF32Args s = src;
                s.positions = src.positions + begin * 3U;
                s.halfExtents = src.halfExtents + begin * 3U;
                s.orientations = ( GUCEF_NULL != src.orientations ) ? ( src.orientations + begin * 4U ) : GUCEF_NULL;
                s.aabbMin = src.aabbMin + begin * 3U;
                s.aabbMax = src.aabbMax + begin * 3U;
                s.count = count;
                return CPhysicsBatchKernels::UpdateBoundsF32Scalar( GUCEF_NULL, s );
            }
            case PHYSICSBATCHKERNEL_SPHERE_PAIR_CONTACTS_F32:
            {
                const SPhysicsSpherePairContactsF32Args& src = *static_cast< const SPhysicsSpherePairContactsF32Args* >( rawArgs );
                SPhysicsSpherePairContactsF32Args s = src;
                s.posA = src.posA + begin * 3U;
                s.radA = src.radA + begin;
                s.posB = src.posB + begin * 3U;
                s.radB = src.radB + begin;
                s.outNormal = src.outNormal + begin * 3U;
                s.outPoint = src.outPoint + begin * 3U;
                s.outSeparation = src.outSeparation + begin;
                s.outHit = src.outHit + begin;
                s.count = count;
                return CPhysicsBatchKernels::SpherePairContactsF32Simd( GUCEF_NULL, s );
            }
            case PHYSICSBATCHKERNEL_FLUID_PREDICT_F32:
            {
                const SPhysicsFluidPredictF32Args& src = *static_cast< const SPhysicsFluidPredictF32Args* >( rawArgs );
                SPhysicsFluidPredictF32Args s = src;
                s.pos = src.pos + begin * 3U;
                s.predPos = src.predPos + begin * 3U;
                s.vel = src.vel + begin * 3U;
                s.pinned = ( GUCEF_NULL != src.pinned ) ? ( src.pinned + begin ) : GUCEF_NULL;
                s.count = count;
                return CPhysicsBatchKernels::FluidPredictF32Simd( GUCEF_NULL, s );
            }
            case PHYSICSBATCHKERNEL_CLOTH_DISTANCE_COLOR_F32:
            {
                const SPhysicsClothDistanceColorF32Args& src = *static_cast< const SPhysicsClothDistanceColorF32Args* >( rawArgs );
                SPhysicsClothDistanceColorF32Args s = src;
                s.idxA = src.idxA + begin;
                s.idxB = src.idxB + begin;
                s.restLen = src.restLen + begin;
                s.compliance = src.compliance + begin;
                s.lambda = src.lambda + begin;
                s.count = count;
                return CPhysicsBatchKernels::ClothDistanceColorF32Scalar( GUCEF_NULL, s );
            }
            case PHYSICSBATCHKERNEL_FORCEFIELD_EVAL_BODIES_F32:
            {
                const SPhysicsForceFieldEvalBodiesF32Args& src = *static_cast< const SPhysicsForceFieldEvalBodiesF32Args* >( rawArgs );
                SPhysicsForceFieldEvalBodiesF32Args s = src;
                s.pos = src.pos + begin * 3U;
                s.outForce = src.outForce + begin * 3U;
                s.count = count;
                return CPhysicsBatchKernels::ForceFieldEvalBodiesF32Scalar( GUCEF_NULL, s );
            }
            case PHYSICSBATCHKERNEL_QUERY_RAY_BATCH_F32:
            {
                const SPhysicsQueryRayBatchF32Args& src = *static_cast< const SPhysicsQueryRayBatchF32Args* >( rawArgs );
                SPhysicsQueryRayBatchF32Args s = src;
                s.rayOrigins = src.rayOrigins + begin * 3U;
                s.rayDirs = src.rayDirs + begin * 3U;
                s.rayMaxDists = src.rayMaxDists + begin;
                s.outHitDist = src.outHitDist + begin;
                s.outHitIndex = src.outHitIndex + begin;
                s.count = count;
                return CPhysicsBatchKernels::QueryRayBatchF32Scalar( GUCEF_NULL, s );
            }
            case PHYSICSBATCHKERNEL_NBODY_GRAVITY_F64:
            {
                const SPhysicsNBodyGravityF64Args& src = *static_cast< const SPhysicsNBodyGravityF64Args* >( rawArgs );
                SPhysicsNBodyGravityF64Args s = src;
                s.targetBegin = src.targetBegin + begin;
                s.targetCount = count;
                return CPhysicsBatchKernels::NBodyGravityF64Scalar( GUCEF_NULL, s );
            }
            case PHYSICSBATCHKERNEL_KEPLER_PROPAGATE_F64:
            {
                const SPhysicsKeplerPropagateF64Args& src = *static_cast< const SPhysicsKeplerPropagateF64Args* >( rawArgs );
                SPhysicsKeplerPropagateF64Args s = src;
                s.pos = src.pos + begin * 3U;
                s.vel = src.vel + begin * 3U;
                s.mu = ( GUCEF_NULL != src.mu ) ? ( src.mu + begin ) : GUCEF_NULL;
                s.count = count;
                return CPhysicsBatchKernels::KeplerPropagateF64Scalar( GUCEF_NULL, s );
            }
            case PHYSICSBATCHKERNEL_ATMO_DRAG_F64:
            {
                const SPhysicsAtmoDragF64Args& src = *static_cast< const SPhysicsAtmoDragF64Args* >( rawArgs );
                SPhysicsAtmoDragF64Args s = src;
                s.pos = src.pos + begin * 3U;
                s.vel = src.vel + begin * 3U;
                s.dragAreaOverMass = src.dragAreaOverMass + begin;
                s.outAcc = src.outAcc + begin * 3U;
                s.count = count;
                return CPhysicsBatchKernels::AtmoDragF64Scalar( GUCEF_NULL, s );
            }
            case PHYSICSBATCHKERNEL_CHARGED_PARTICLE_BORIS_F64:
            {
                const SPhysicsChargedParticleBorisF64Args& src = *static_cast< const SPhysicsChargedParticleBorisF64Args* >( rawArgs );
                SPhysicsChargedParticleBorisF64Args s = src;
                s.pos = src.pos + begin * 3U;
                s.vel = src.vel + begin * 3U;
                s.chargeC = src.chargeC + begin;
                s.massKg = src.massKg + begin;
                s.count = count;
                return CPhysicsBatchKernels::ChargedParticleBorisF64Scalar( GUCEF_NULL, s );
            }
            case PHYSICSBATCHKERNEL_COULOMB_NBODY_F64:
            {
                const SPhysicsCoulombNBodyF64Args& src = *static_cast< const SPhysicsCoulombNBodyF64Args* >( rawArgs );
                SPhysicsCoulombNBodyF64Args s = src;
                s.targetBegin = src.targetBegin + begin;
                s.targetCount = count;
                return CPhysicsBatchKernels::CoulombNBodyF64Scalar( GUCEF_NULL, s );
            }
            case PHYSICSBATCHKERNEL_ISOTOPE_DECAY_BATCH_F64:
            {
                const SPhysicsIsotopeDecayBatchF64Args& src = *static_cast< const SPhysicsIsotopeDecayBatchF64Args* >( rawArgs );
                SPhysicsIsotopeDecayBatchF64Args s = src;
                s.nucleiCount = src.nucleiCount + begin;
                s.halfLifeS = src.halfLifeS + begin;
                s.decayEnergyMeV = ( GUCEF_NULL != src.decayEnergyMeV ) ? ( src.decayEnergyMeV + begin ) : GUCEF_NULL;
                s.outActivityBq = ( GUCEF_NULL != src.outActivityBq ) ? ( src.outActivityBq + begin ) : GUCEF_NULL;
                s.outDecayHeatW = ( GUCEF_NULL != src.outDecayHeatW ) ? ( src.outDecayHeatW + begin ) : GUCEF_NULL;
                s.count = count;
                return CPhysicsBatchKernels::IsotopeDecayBatchF64Scalar( GUCEF_NULL, s );
            }
            case PHYSICSBATCHKERNEL_SCHWARZSCHILD_GEODESIC_BATCH_F64:
            {
                const SPhysicsSchwarzschildGeodesicBatchF64Args& src = *static_cast< const SPhysicsSchwarzschildGeodesicBatchF64Args* >( rawArgs );
                SPhysicsSchwarzschildGeodesicBatchF64Args s = src;
                s.r = src.r + begin;
                s.phi = src.phi + begin;
                s.pr = src.pr + begin;
                s.angularMomentumL = src.angularMomentumL + begin;
                s.energyE = ( GUCEF_NULL != src.energyE ) ? ( src.energyE + begin ) : GUCEF_NULL;
                s.isNull = src.isNull + begin;
                s.captured = src.captured + begin;
                s.count = count;
                return CPhysicsBatchKernels::SchwarzschildGeodesicBatchF64Scalar( GUCEF_NULL, s );
            }
            case PHYSICSBATCHKERNEL_LENNARD_JONES_NBODY_F64:
            {
                const SPhysicsLennardJonesNBodyF64Args& src = *static_cast< const SPhysicsLennardJonesNBodyF64Args* >( rawArgs );
                SPhysicsLennardJonesNBodyF64Args s = src;
                s.targetBegin = src.targetBegin + begin;
                s.targetCount = count;
                return CPhysicsBatchKernels::LennardJonesNBodyF64Scalar( GUCEF_NULL, s );
            }
            case PHYSICSBATCHKERNEL_YUKAWA_SCREENED_NBODY_F64:
            {
                const SPhysicsYukawaScreenedNBodyF64Args& src = *static_cast< const SPhysicsYukawaScreenedNBodyF64Args* >( rawArgs );
                SPhysicsYukawaScreenedNBodyF64Args s = src;
                s.targetBegin = src.targetBegin + begin;
                s.targetCount = count;
                return CPhysicsBatchKernels::YukawaScreenedNBodyF64Scalar( GUCEF_NULL, s );
            }
            case PHYSICSBATCHKERNEL_AERODYNAMIC_LIFT_DRAG_F64:
            {
                const SPhysicsAerodynamicLiftDragF64Args& src = *static_cast< const SPhysicsAerodynamicLiftDragF64Args* >( rawArgs );
                SPhysicsAerodynamicLiftDragF64Args s = src;
                s.densityKgM3 = src.densityKgM3 + begin;
                s.speedMS = src.speedMS + begin;
                s.refAreaM2 = src.refAreaM2 + begin;
                s.cl = src.cl + begin;
                s.cd = src.cd + begin;
                s.outLiftN = src.outLiftN + begin;
                s.outDragN = src.outDragN + begin;
                s.count = count;
                return CPhysicsBatchKernels::AerodynamicLiftDragF64Scalar( GUCEF_NULL, s );
            }
            case PHYSICSBATCHKERNEL_WAVE1D_STEP_F64:
            {
                const SPhysicsWave1DStepF64Args& src = *static_cast< const SPhysicsWave1DStepF64Args* >( rawArgs );
                SPhysicsWave1DStepF64Args s = src;
                s.gridBegin = src.gridBegin + begin;
                s.count = count;
                return CPhysicsBatchKernels::Wave1DStepF64Scalar( GUCEF_NULL, s );
            }
            case PHYSICSBATCHKERNEL_HAIR_STRAND_STEP_F64:
            {
                const SPhysicsHairStrandStepF64Args& src = *static_cast< const SPhysicsHairStrandStepF64Args* >( rawArgs );
                SPhysicsHairStrandStepF64Args s = src;
                const size_t pStride = static_cast< size_t >( begin ) * src.particlesPerStrand * 3U;
                const size_t rStride = static_cast< size_t >( begin ) * ( src.particlesPerStrand - 1U );
                s.pos = src.pos + pStride;
                s.prevPos = src.prevPos + pStride;
                s.restLen = src.restLen + rStride;
                s.count = count;
                return CPhysicsBatchKernels::HairStrandStepF64Scalar( GUCEF_NULL, s );
            }
            case PHYSICSBATCHKERNEL_SHALLOW_WATER_STEP_F64:
            {
                const SPhysicsShallowWaterStepF64Args& src = *static_cast< const SPhysicsShallowWaterStepF64Args* >( rawArgs );
                SPhysicsShallowWaterStepF64Args s = src;
                s.cellBegin = src.cellBegin + begin;
                s.count = count;
                return CPhysicsBatchKernels::ShallowWaterStepF64Scalar( GUCEF_NULL, s );
            }
            case PHYSICSBATCHKERNEL_TERRAIN_IMPRINT_F64:
            {
                const SPhysicsTerrainImprintF64Args& src = *static_cast< const SPhysicsTerrainImprintF64Args* >( rawArgs );
                SPhysicsTerrainImprintF64Args s = src;
                s.contactPressure = src.contactPressure + begin;
                s.tireWidthB = src.tireWidthB + begin;
                s.outSinkage = src.outSinkage + begin;
                s.outRutDepth = ( GUCEF_NULL != src.outRutDepth ) ? ( src.outRutDepth + begin ) : GUCEF_NULL;
                s.count = count;
                return CPhysicsBatchKernels::TerrainImprintF64Scalar( GUCEF_NULL, s );
            }
            case PHYSICSBATCHKERNEL_PHYSICS_LOD_EVAL_F64:
            {
                const SPhysicsPhysicsLodEvalF64Args& src = *static_cast< const SPhysicsPhysicsLodEvalF64Args* >( rawArgs );
                SPhysicsPhysicsLodEvalF64Args s = src;
                s.bodyPos = src.bodyPos + static_cast< size_t >( begin ) * 3U;
                s.prevTier = ( GUCEF_NULL != src.prevTier ) ? ( src.prevTier + begin ) : GUCEF_NULL;
                s.outDistance = src.outDistance + begin;
                s.outTier = src.outTier + begin;
                s.count = count;
                return CPhysicsBatchKernels::PhysicsLodEvalF64Scalar( GUCEF_NULL, s );
            }
            default:
                return MATH::MATHSTATUS_INVALID_OPERAND;
        }
    }

    private:

    UInt32 m_kernelId;
    const void* m_args;
    UInt32 m_totalCount;
};

/** Provider trampoline helpers for MATH::CMathBatchDispatcher */
class CPhysicsMultiCoreProviders
{
    public:

    static MATH::TMathStatus RunKernel( void* ctx, UInt32 kernelId, const void* args, UInt32 count )
    {
        if ( 0U == count )
            return MATH::MATHSTATUS_OK;
        CPhysicsCpuStepAccelerator* accel = static_cast< CPhysicsCpuStepAccelerator* >( ctx );
        if ( GUCEF_NULL == accel )
            return MATH::MATHSTATUS_INVALID_OPERAND;
        return ( PHYSICS::PHYSICSRESULT_SUCCESS == accel->DispatchBatch( kernelId, args, count ) )
            ? MATH::MATHSTATUS_OK
            : MATH::MATHSTATUS_INVALID_OPERAND;
    }

    static MATH::TMathStatus IntegrateVelocitiesF32( void* ctx, const PHYSICS::SPhysicsIntegrateVelocitiesF32Args& args )
    {
        return RunKernel( ctx, PHYSICS::PHYSICSBATCHKERNEL_INTEGRATE_VELOCITIES_F32, &args, args.count );
    }

    static MATH::TMathStatus IntegratePositionsF32( void* ctx, const PHYSICS::SPhysicsIntegratePositionsF32Args& args )
    {
        return RunKernel( ctx, PHYSICS::PHYSICSBATCHKERNEL_INTEGRATE_POSITIONS_F32, &args, args.count );
    }

    static MATH::TMathStatus UpdateWorldInertiaF32( void* ctx, const PHYSICS::SPhysicsUpdateWorldInertiaF32Args& args )
    {
        return RunKernel( ctx, PHYSICS::PHYSICSBATCHKERNEL_UPDATE_WORLD_INERTIA_F32, &args, args.count );
    }

    static MATH::TMathStatus UpdateBoundsF32( void* ctx, const PHYSICS::SPhysicsUpdateBoundsF32Args& args )
    {
        return RunKernel( ctx, PHYSICS::PHYSICSBATCHKERNEL_UPDATE_BOUNDS_F32, &args, args.count );
    }

    static MATH::TMathStatus SpherePairContactsF32( void* ctx, const PHYSICS::SPhysicsSpherePairContactsF32Args& args )
    {
        return RunKernel( ctx, PHYSICS::PHYSICSBATCHKERNEL_SPHERE_PAIR_CONTACTS_F32, &args, args.count );
    }

    static MATH::TMathStatus FluidPredictF32( void* ctx, const PHYSICS::SPhysicsFluidPredictF32Args& args )
    {
        return RunKernel( ctx, PHYSICS::PHYSICSBATCHKERNEL_FLUID_PREDICT_F32, &args, args.count );
    }

    static MATH::TMathStatus ClothDistanceColorF32( void* ctx, const PHYSICS::SPhysicsClothDistanceColorF32Args& args )
    {
        return RunKernel( ctx, PHYSICS::PHYSICSBATCHKERNEL_CLOTH_DISTANCE_COLOR_F32, &args, args.count );
    }

    static MATH::TMathStatus ForceFieldEvalBodiesF32( void* ctx, const PHYSICS::SPhysicsForceFieldEvalBodiesF32Args& args )
    {
        return RunKernel( ctx, PHYSICS::PHYSICSBATCHKERNEL_FORCEFIELD_EVAL_BODIES_F32, &args, args.count );
    }

    static MATH::TMathStatus QueryRayBatchF32( void* ctx, const PHYSICS::SPhysicsQueryRayBatchF32Args& args )
    {
        return RunKernel( ctx, PHYSICS::PHYSICSBATCHKERNEL_QUERY_RAY_BATCH_F32, &args, args.count );
    }

    static MATH::TMathStatus NBodyGravityF64( void* ctx, const PHYSICS::SPhysicsNBodyGravityF64Args& args )
    {
        return RunKernel( ctx, PHYSICS::PHYSICSBATCHKERNEL_NBODY_GRAVITY_F64, &args, args.targetCount );
    }

    static MATH::TMathStatus KeplerPropagateF64( void* ctx, const PHYSICS::SPhysicsKeplerPropagateF64Args& args )
    {
        return RunKernel( ctx, PHYSICS::PHYSICSBATCHKERNEL_KEPLER_PROPAGATE_F64, &args, args.count );
    }

    static MATH::TMathStatus AtmoDragF64( void* ctx, const PHYSICS::SPhysicsAtmoDragF64Args& args )
    {
        return RunKernel( ctx, PHYSICS::PHYSICSBATCHKERNEL_ATMO_DRAG_F64, &args, args.count );
    }

    static MATH::TMathStatus ChargedParticleBorisF64( void* ctx, const PHYSICS::SPhysicsChargedParticleBorisF64Args& args )
    {
        return RunKernel( ctx, PHYSICS::PHYSICSBATCHKERNEL_CHARGED_PARTICLE_BORIS_F64, &args, args.count );
    }

    static MATH::TMathStatus CoulombNBodyF64( void* ctx, const PHYSICS::SPhysicsCoulombNBodyF64Args& args )
    {
        return RunKernel( ctx, PHYSICS::PHYSICSBATCHKERNEL_COULOMB_NBODY_F64, &args, args.targetCount );
    }

    static MATH::TMathStatus IsotopeDecayBatchF64( void* ctx, const PHYSICS::SPhysicsIsotopeDecayBatchF64Args& args )
    {
        return RunKernel( ctx, PHYSICS::PHYSICSBATCHKERNEL_ISOTOPE_DECAY_BATCH_F64, &args, args.count );
    }

    static MATH::TMathStatus SchwarzschildGeodesicBatchF64( void* ctx, const PHYSICS::SPhysicsSchwarzschildGeodesicBatchF64Args& args )
    {
        return RunKernel( ctx, PHYSICS::PHYSICSBATCHKERNEL_SCHWARZSCHILD_GEODESIC_BATCH_F64, &args, args.count );
    }

    static MATH::TMathStatus LennardJonesNBodyF64( void* ctx, const PHYSICS::SPhysicsLennardJonesNBodyF64Args& args )
    {
        return RunKernel( ctx, PHYSICS::PHYSICSBATCHKERNEL_LENNARD_JONES_NBODY_F64, &args, args.targetCount );
    }

    static MATH::TMathStatus YukawaScreenedNBodyF64( void* ctx, const PHYSICS::SPhysicsYukawaScreenedNBodyF64Args& args )
    {
        return RunKernel( ctx, PHYSICS::PHYSICSBATCHKERNEL_YUKAWA_SCREENED_NBODY_F64, &args, args.targetCount );
    }

    static MATH::TMathStatus AerodynamicLiftDragF64( void* ctx, const PHYSICS::SPhysicsAerodynamicLiftDragF64Args& args )
    {
        return RunKernel( ctx, PHYSICS::PHYSICSBATCHKERNEL_AERODYNAMIC_LIFT_DRAG_F64, &args, args.count );
    }

    static MATH::TMathStatus Wave1DStepF64( void* ctx, const PHYSICS::SPhysicsWave1DStepF64Args& args )
    {
        return RunKernel( ctx, PHYSICS::PHYSICSBATCHKERNEL_WAVE1D_STEP_F64, &args, args.count );
    }

    static MATH::TMathStatus HairStrandStepF64( void* ctx, const PHYSICS::SPhysicsHairStrandStepF64Args& args )
    {
        return RunKernel( ctx, PHYSICS::PHYSICSBATCHKERNEL_HAIR_STRAND_STEP_F64, &args, args.count );
    }

    static MATH::TMathStatus ShallowWaterStepF64( void* ctx, const PHYSICS::SPhysicsShallowWaterStepF64Args& args )
    {
        return RunKernel( ctx, PHYSICS::PHYSICSBATCHKERNEL_SHALLOW_WATER_STEP_F64, &args, args.count );
    }

    static MATH::TMathStatus TerrainImprintF64( void* ctx, const PHYSICS::SPhysicsTerrainImprintF64Args& args )
    {
        return RunKernel( ctx, PHYSICS::PHYSICSBATCHKERNEL_TERRAIN_IMPRINT_F64, &args, args.count );
    }

    static MATH::TMathStatus PhysicsLodEvalF64( void* ctx, const PHYSICS::SPhysicsPhysicsLodEvalF64Args& args )
    {
        return RunKernel( ctx, PHYSICS::PHYSICSBATCHKERNEL_PHYSICS_LOD_EVAL_F64, &args, args.count );
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      CPhysicsCpuStepAccelerator                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

CPhysicsCpuStepAccelerator::CPhysicsCpuStepAccelerator( const COMPUTE::TCpuParallelForPtr& parallelFor )
    : m_parallelFor( parallelFor )
{GUCEF_TRACE;

}

CPhysicsCpuStepAccelerator::~CPhysicsCpuStepAccelerator()
{GUCEF_TRACE;

}

const char*
CPhysicsCpuStepAccelerator::GetName( void ) const
{
    return "computebridgePHYSICS-CPU";
}

bool
CPhysicsCpuStepAccelerator::SupportsPipeline( UInt32 pipelineId ) const
{
    return 0U != ( pipelineId & PHYSICS::PHYSICSPIPELINE_ALL );
}

PHYSICS::TPhysicsResult
CPhysicsCpuStepAccelerator::DispatchBatch( UInt32 kernelId, const void* args, UInt32 count )
{GUCEF_TRACE;

    if ( 0U == count )
        return PHYSICS::PHYSICSRESULT_SUCCESS;
    if ( GUCEF_NULL == args )
        return PHYSICS::PHYSICSRESULT_INVALID_ARGUMENT;

    if ( m_parallelFor.IsNULL() || count < CPhysicsBatchChunkBody::ChunkItems )
    {
        return ( MATH::MATHSTATUS_OK == CPhysicsBatchChunkBody::DispatchSlice( kernelId, args, 0U, count ) )
            ? PHYSICS::PHYSICSRESULT_SUCCESS
            : PHYSICS::PHYSICSRESULT_UNSUPPORTED;
    }

    const UInt32 chunks = ( count + CPhysicsBatchChunkBody::ChunkItems - 1U ) / CPhysicsBatchChunkBody::ChunkItems;
    CPhysicsBatchChunkBody body( kernelId, args, count );
    const COMPUTE::TComputeResult res = m_parallelFor->Run( body, chunks, 0U, COMPUTE::EXECUTIONPOLICY_DEFAULT );
    return ( COMPUTE::COMPUTERESULT_SUCCESS == res )
        ? PHYSICS::PHYSICSRESULT_SUCCESS
        : PHYSICS::PHYSICSRESULT_BACKEND_ERROR;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      CPhysicsBridgeGlobal                                               //
//                                                                         //
//-------------------------------------------------------------------------*/

static CPhysicsBridgeGlobal* g_physicsBridgeInstance = GUCEF_NULL;

CPhysicsBridgeGlobal*
CPhysicsBridgeGlobal::Instance( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == g_physicsBridgeInstance )
    {
        // GUCEF_ALLOC_JUSTIFIED: plugin singleton managed by Load/Unload/Deinstance
        g_physicsBridgeInstance = GUCEF_NEW CPhysicsBridgeGlobal();
    }
    return g_physicsBridgeInstance;
}

void
CPhysicsBridgeGlobal::Deinstance( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == g_physicsBridgeInstance )
        return;
    g_physicsBridgeInstance->Unload();
    // GUCEF_ALLOC_JUSTIFIED: plugin singleton teardown at unload
    GUCEF_DELETE g_physicsBridgeInstance;
    g_physicsBridgeInstance = GUCEF_NULL;
}

CPhysicsBridgeGlobal::CPhysicsBridgeGlobal( void )
    : m_lock()
    , m_executor( GUCEF_NULL )
    , m_accelerator( GUCEF_NULL )
    , m_previousExecutor( GUCEF_NULL )
    , m_previousAccelerator( GUCEF_NULL )
    , m_registeredProviders( 0U )
    , m_loaded( false )
    , m_providerOwner( 0 )
{GUCEF_TRACE;

}

CPhysicsBridgeGlobal::~CPhysicsBridgeGlobal()
{GUCEF_TRACE;

    Unload();
}

bool
CPhysicsBridgeGlobal::IsLoaded( void ) const
{
    MT::CScopeMutex lock( m_lock );
    return m_loaded;
}

UInt32
CPhysicsBridgeGlobal::GetRegisteredProviderCount( void ) const
{
    MT::CScopeMutex lock( m_lock );
    return m_registeredProviders;
}

void
CPhysicsBridgeGlobal::RegisterMultiCoreProviders( void )
{
    MATH::CMathBatchDispatcher& dispatcher = MATH::CMathGlobal::Instance()->GetBatchDispatcher();

    // GUCEF_STRUCT_JUSTIFIED: local registration table
    struct SProviderSpec
    {
        UInt32 kernelId;
        MATH::TMathBatchGenericFunction fn;
    };

    const SProviderSpec specs[ 24 ] =
    {
        { PHYSICS::PHYSICSBATCHKERNEL_INTEGRATE_VELOCITIES_F32,          reinterpret_cast< MATH::TMathBatchGenericFunction >( &CPhysicsMultiCoreProviders::IntegrateVelocitiesF32 ) },
        { PHYSICS::PHYSICSBATCHKERNEL_INTEGRATE_POSITIONS_F32,           reinterpret_cast< MATH::TMathBatchGenericFunction >( &CPhysicsMultiCoreProviders::IntegratePositionsF32 ) },
        { PHYSICS::PHYSICSBATCHKERNEL_UPDATE_WORLD_INERTIA_F32,          reinterpret_cast< MATH::TMathBatchGenericFunction >( &CPhysicsMultiCoreProviders::UpdateWorldInertiaF32 ) },
        { PHYSICS::PHYSICSBATCHKERNEL_UPDATE_BOUNDS_F32,                 reinterpret_cast< MATH::TMathBatchGenericFunction >( &CPhysicsMultiCoreProviders::UpdateBoundsF32 ) },
        { PHYSICS::PHYSICSBATCHKERNEL_SPHERE_PAIR_CONTACTS_F32,          reinterpret_cast< MATH::TMathBatchGenericFunction >( &CPhysicsMultiCoreProviders::SpherePairContactsF32 ) },
        { PHYSICS::PHYSICSBATCHKERNEL_FLUID_PREDICT_F32,                 reinterpret_cast< MATH::TMathBatchGenericFunction >( &CPhysicsMultiCoreProviders::FluidPredictF32 ) },
        { PHYSICS::PHYSICSBATCHKERNEL_CLOTH_DISTANCE_COLOR_F32,          reinterpret_cast< MATH::TMathBatchGenericFunction >( &CPhysicsMultiCoreProviders::ClothDistanceColorF32 ) },
        { PHYSICS::PHYSICSBATCHKERNEL_FORCEFIELD_EVAL_BODIES_F32,        reinterpret_cast< MATH::TMathBatchGenericFunction >( &CPhysicsMultiCoreProviders::ForceFieldEvalBodiesF32 ) },
        { PHYSICS::PHYSICSBATCHKERNEL_QUERY_RAY_BATCH_F32,               reinterpret_cast< MATH::TMathBatchGenericFunction >( &CPhysicsMultiCoreProviders::QueryRayBatchF32 ) },
        { PHYSICS::PHYSICSBATCHKERNEL_NBODY_GRAVITY_F64,                 reinterpret_cast< MATH::TMathBatchGenericFunction >( &CPhysicsMultiCoreProviders::NBodyGravityF64 ) },
        { PHYSICS::PHYSICSBATCHKERNEL_KEPLER_PROPAGATE_F64,              reinterpret_cast< MATH::TMathBatchGenericFunction >( &CPhysicsMultiCoreProviders::KeplerPropagateF64 ) },
        { PHYSICS::PHYSICSBATCHKERNEL_ATMO_DRAG_F64,                     reinterpret_cast< MATH::TMathBatchGenericFunction >( &CPhysicsMultiCoreProviders::AtmoDragF64 ) },
        { PHYSICS::PHYSICSBATCHKERNEL_CHARGED_PARTICLE_BORIS_F64,        reinterpret_cast< MATH::TMathBatchGenericFunction >( &CPhysicsMultiCoreProviders::ChargedParticleBorisF64 ) },
        { PHYSICS::PHYSICSBATCHKERNEL_COULOMB_NBODY_F64,                 reinterpret_cast< MATH::TMathBatchGenericFunction >( &CPhysicsMultiCoreProviders::CoulombNBodyF64 ) },
        { PHYSICS::PHYSICSBATCHKERNEL_ISOTOPE_DECAY_BATCH_F64,           reinterpret_cast< MATH::TMathBatchGenericFunction >( &CPhysicsMultiCoreProviders::IsotopeDecayBatchF64 ) },
        { PHYSICS::PHYSICSBATCHKERNEL_SCHWARZSCHILD_GEODESIC_BATCH_F64,  reinterpret_cast< MATH::TMathBatchGenericFunction >( &CPhysicsMultiCoreProviders::SchwarzschildGeodesicBatchF64 ) },
        { PHYSICS::PHYSICSBATCHKERNEL_LENNARD_JONES_NBODY_F64,           reinterpret_cast< MATH::TMathBatchGenericFunction >( &CPhysicsMultiCoreProviders::LennardJonesNBodyF64 ) },
        { PHYSICS::PHYSICSBATCHKERNEL_YUKAWA_SCREENED_NBODY_F64,         reinterpret_cast< MATH::TMathBatchGenericFunction >( &CPhysicsMultiCoreProviders::YukawaScreenedNBodyF64 ) },
        { PHYSICS::PHYSICSBATCHKERNEL_AERODYNAMIC_LIFT_DRAG_F64,         reinterpret_cast< MATH::TMathBatchGenericFunction >( &CPhysicsMultiCoreProviders::AerodynamicLiftDragF64 ) },
        { PHYSICS::PHYSICSBATCHKERNEL_WAVE1D_STEP_F64,                   reinterpret_cast< MATH::TMathBatchGenericFunction >( &CPhysicsMultiCoreProviders::Wave1DStepF64 ) },
        { PHYSICS::PHYSICSBATCHKERNEL_HAIR_STRAND_STEP_F64,              reinterpret_cast< MATH::TMathBatchGenericFunction >( &CPhysicsMultiCoreProviders::HairStrandStepF64 ) },
        { PHYSICS::PHYSICSBATCHKERNEL_SHALLOW_WATER_STEP_F64,            reinterpret_cast< MATH::TMathBatchGenericFunction >( &CPhysicsMultiCoreProviders::ShallowWaterStepF64 ) },
        { PHYSICS::PHYSICSBATCHKERNEL_TERRAIN_IMPRINT_F64,               reinterpret_cast< MATH::TMathBatchGenericFunction >( &CPhysicsMultiCoreProviders::TerrainImprintF64 ) },
        { PHYSICS::PHYSICSBATCHKERNEL_PHYSICS_LOD_EVAL_F64,              reinterpret_cast< MATH::TMathBatchGenericFunction >( &CPhysicsMultiCoreProviders::PhysicsLodEvalF64 ) }
    };

    for ( UInt32 i = 0; i < 24U; ++i )
    {
        MATH::SMathBatchProvider prov;
        prov.tier = MATH::MATHBATCHTIER_MULTICORE;
        prov.name = "computebridgePHYSICS multi-core";
        prov.function = specs[ i ].fn;
        prov.minCount = 256U;
        prov.maxCount = 0xFFFFFFFFU;
        prov.flags = MATH::MATHPROVIDER_BITEXACT | MATH::MATHPROVIDER_MAY_FAIL;
        prov.alignment = 0U;
        prov.requiredCpuFeatures = 0ULL;
        prov.context = m_accelerator;
        if ( dispatcher.RegisterProvider( static_cast< MATH::TMathBatchKernel >( specs[ i ].kernelId ), prov, &m_providerOwner ) )
            ++m_registeredProviders;
    }
}

bool
CPhysicsBridgeGlobal::Load( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    if ( m_loaded )
        return true;

    COMPUTE::CComputeGlobal* compute = COMPUTE::CComputeGlobal::Instance();
    PHYSICS::CPhysicsGlobal* physics = PHYSICS::CPhysicsGlobal::Instance();
    if ( GUCEF_NULL == compute || GUCEF_NULL == physics )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "computebridgePHYSICS: gucefCOMPUTE or gucefPHYSICS is not available" );
        return false;
    }

    COMPUTE::TCpuParallelForPtr parallelFor = compute->GetCpuParallelForPtr();

    // GUCEF_ALLOC_JUSTIFIED: owned by CPhysicsBridgeGlobal until Unload()
    m_executor = GUCEF_NEW CComputeCpuPhysicsExecutor( parallelFor );
    // GUCEF_ALLOC_JUSTIFIED: owned by CPhysicsBridgeGlobal until Unload()
    m_accelerator = GUCEF_NEW CPhysicsCpuStepAccelerator( parallelFor );

    m_previousExecutor = physics->SetDefaultExecutor( m_executor );
    m_previousAccelerator = physics->SetStepAccelerator( m_accelerator );
    m_registeredProviders = 0U;
    RegisterMultiCoreProviders();
    m_loaded = true;

    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "computebridgePHYSICS: loaded, " << m_registeredProviders << " multi-core providers installed" );
    return true;
}

void
CPhysicsBridgeGlobal::Unload( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    if ( !m_loaded )
        return;

    MATH::CMathGlobal* mathGlobal = MATH::CMathGlobal::Instance();
    if ( GUCEF_NULL != mathGlobal )
        mathGlobal->GetBatchDispatcher().UnregisterProviders( &m_providerOwner );

    PHYSICS::CPhysicsGlobal* physics = PHYSICS::CPhysicsGlobal::Instance();
    if ( GUCEF_NULL != physics )
    {
        if ( physics->GetStepAccelerator() == m_accelerator )
            physics->SetStepAccelerator( m_previousAccelerator );
        if ( &physics->GetDefaultExecutor() == m_executor )
            physics->SetDefaultExecutor( m_previousExecutor );
    }

    // GUCEF_ALLOC_JUSTIFIED: teardown after uninstalling from CPhysicsGlobal and CMathBatchDispatcher
    GUCEF_DELETE m_accelerator;
    m_accelerator = GUCEF_NULL;
    // GUCEF_ALLOC_JUSTIFIED: teardown after uninstalling from CPhysicsGlobal
    GUCEF_DELETE m_executor;
    m_executor = GUCEF_NULL;

    m_previousExecutor = GUCEF_NULL;
    m_previousAccelerator = GUCEF_NULL;
    m_registeredProviders = 0U;
    m_loaded = false;

    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "computebridgePHYSICS: unloaded" );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace COMPUTEBRIDGEPHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
