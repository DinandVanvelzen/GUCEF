/*
 *  gucefPHYSICS_TestApp: GUCEF test application for the Physics module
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

#include <math.h>
#include <string.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_MATH_CMATHGLOBAL_H
#include "gucefMATH_CMathGlobal.h"
#define GUCEF_MATH_CMATHGLOBAL_H
#endif /* GUCEF_MATH_CMATHGLOBAL_H ? */

#ifndef GUCEF_PHYSICS_H
#include "gucefPHYSICS.h"
#define GUCEF_PHYSICS_H
#endif /* GUCEF_PHYSICS_H ? */

#include "TestFluidsAndGranular.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::PHYSICS;

/*-------------------------------------------------------------------------//
//                                                                         //
//      HELPERS                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CWaveP11TestHelper
{
    public:

    static UInt64 RunFixedFluidsHash( void )
    {
        typedef MATH::TFixed32_32 TFix;
        typedef CTPhysicsKindTraits< TFix > TK;
        typedef MATH::CTVector3D< TFix > TVec;

        CPhysicsFluidSystemFixed fluid;
        SPhysicsFluidDesc< TFix > desc;
        desc.m_subSteps = 1U;
        desc.m_solverIterations = 3U;
        desc.m_smoothingRadius = TK::FromFloat64( 0.25 );
        desc.m_boundsMin = TVec( TK::FromFloat64( 0.0 ), TK::FromFloat64( 0.0 ), TK::FromFloat64( 0.0 ) );
        desc.m_boundsMax = TVec( TK::FromFloat64( 2.0 ), TK::FromFloat64( 2.0 ), TK::FromFloat64( 1.0 ) );
        fluid.SetDesc( desc );

        const UInt32 sandPhase = fluid.AddPhase( SPhysicsParticlePhaseParams< TFix >::GranularSand() );
        fluid.EmitBlock( TVec( TK::FromFloat64( 0.1 ), TK::FromFloat64( 0.1 ), TK::FromFloat64( 0.1 ) ), 3U, 3U, 2U, TK::FromFloat64( 0.12 ), 0U );
        fluid.EmitBlock( TVec( TK::FromFloat64( 1.0 ), TK::FromFloat64( 0.1 ), TK::FromFloat64( 0.1 ) ), 3U, 3U, 2U, TK::FromFloat64( 0.13 ), sandPhase );

        const TFix dt = TK::FromFloat64( 1.0 / 60.0 );
        for ( UInt32 s = 0U; s < 20U; ++s )
            fluid.Step( dt );
        return fluid.ComputeStateHash();
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformFluidsAndGranularTests( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "gucefPHYSICS - FluidsAndGranular" );

    GUCEF_TESTFW_TESTCASE( "FluidDamBreakDensityAndFoam" )
        try
        {
            typedef MATH::CTVector3D< Float32 > TVec3;
            const Float32 dt = 1.0f / 60.0f;

            CPhysicsFluidSystem fluid;
            SPhysicsFluidDesc< Float32 > desc;
            desc.m_subSteps = 2U;
            desc.m_solverIterations = 4U;
            desc.m_smoothingRadius = 0.25f;
            desc.m_relaxationEpsilon = 2.0f;
            desc.m_boundsMin = TVec3( 0.0f, 0.0f, 0.0f );
            desc.m_boundsMax = TVec3( 2.0f, 2.0f, 1.0f );
            desc.m_maxFoamParticles = 64U;
            desc.m_foamVelocityThreshold = 0.8f;
            desc.m_foamVorticityThreshold = 1.5f;
            fluid.SetDesc( desc );

            SPhysicsParticlePhaseParams< Float32 > water = SPhysicsParticlePhaseParams< Float32 >::Water();
            water.m_particleMass = 3.0f;
            water.m_restDensity = 1000.0f;
            fluid.SetPhase( 0U, water );

            fluid.EmitBlock( TVec3( 0.08f, 0.10f, 0.10f ), 4U, 5U, 4U, 0.14f, 0U );
            GUCEF_TESTFW_ASSERT_TRUE( fluid.GetParticleCount() == 80U );
            const Float32 initialMaxX = 0.08f + 3.0f * 0.14f;

            for ( UInt32 s = 0U; s < 45U; ++s )
                fluid.Step( dt );

            Float32 maxX = 0.0f;
            for ( UInt32 i = 0U; i < fluid.GetParticleCount(); ++i )
            {
                const TVec3 p = fluid.GetParticlePosition( i );
                GUCEF_TESTFW_ASSERT_TRUE( p.x >= 0.0f && p.x <= 2.0f );
                GUCEF_TESTFW_ASSERT_TRUE( p.y >= 0.0f && p.y <= 2.0f );
                GUCEF_TESTFW_ASSERT_TRUE( p.z >= 0.0f && p.z <= 1.0f );
                if ( p.x > maxX )
                    maxX = p.x;
            }
            GUCEF_TESTFW_ASSERT_TRUE( maxX > initialMaxX + 0.25f );
            GUCEF_TESTFW_ASSERT_TRUE( fluid.ComputeMaxDensityError() < 0.35f );
            GUCEF_TESTFW_ASSERT_TRUE( fluid.GetActiveFoamCount() > 0U );
            GUCEF_TESTFW_ASSERT_TRUE( fluid.GetActiveFoamCount() <= desc.m_maxFoamParticles );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "GranularPileAngleOfRepose" )
        try
        {
            typedef MATH::CTVector3D< Float32 > TVec3;
            const Float32 dt = 1.0f / 60.0f;

            CPhysicsFluidSystem sandSys;
            CPhysicsFluidSystem slipSys;
            SPhysicsFluidDesc< Float32 > desc;
            desc.m_subSteps = 2U;
            desc.m_solverIterations = 4U;
            desc.m_smoothingRadius = 0.22f;
            desc.m_boundsMin = TVec3( -2.5f, 0.0f, -2.5f );
            desc.m_boundsMax = TVec3(  2.5f, 3.0f,  2.5f );
            desc.m_boundaryFriction = 0.9f;
            sandSys.SetDesc( desc );
            desc.m_boundaryFriction = 0.0f;
            slipSys.SetDesc( desc );

            SPhysicsParticlePhaseParams< Float32 > sand = SPhysicsParticlePhaseParams< Float32 >::GranularSand();
            sand.m_staticFriction = 0.95f;
            sand.m_dynamicFriction = 0.80f;
            sand.m_cohesion = 0.15f;
            sandSys.SetPhase( 0U, sand );

            SPhysicsParticlePhaseParams< Float32 > slip = SPhysicsParticlePhaseParams< Float32 >::GranularSand();
            slip.m_staticFriction = 0.0f;
            slip.m_dynamicFriction = 0.0f;
            slip.m_cohesion = 0.0f;
            slipSys.SetPhase( 0U, slip );

            sandSys.EmitBlock( TVec3( -0.24f, 0.10f, -0.24f ), 5U, 5U, 5U, 0.12f, 0U );
            slipSys.EmitBlock( TVec3( -0.24f, 0.10f, -0.24f ), 5U, 5U, 5U, 0.12f, 0U );

            for ( UInt32 s = 0U; s < 60U; ++s )
            {
                sandSys.Step( dt );
                slipSys.Step( dt );
            }

            Float32 sandApexY = 0.0f;
            Float32 slipApexY = 0.0f;
            for ( UInt32 i = 0U; i < sandSys.GetParticleCount(); ++i )
            {
                if ( sandSys.GetParticlePosition( i ).y > sandApexY )
                    sandApexY = sandSys.GetParticlePosition( i ).y;
                if ( slipSys.GetParticlePosition( i ).y > slipApexY )
                    slipApexY = slipSys.GetParticlePosition( i ).y;
            }
            GUCEF_TESTFW_ASSERT_TRUE( sandApexY > 0.25f );
            GUCEF_TESTFW_ASSERT_TRUE( sandApexY > slipApexY + 0.05f );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "FluidTwoWayRigidCoupling" )
        try
        {
            typedef MATH::CTVector3D< Float32 > TVec3;
            const Float32 dt = 1.0f / 60.0f;

            CPhysicsWorldSettings settings;
            settings.SetGravity( TVec3( 0.0f, 0.0f, 0.0f ) );
            settings.SetEnableSleep( false );
            CPhysicsWorld world( settings );

            // GUCEF_ALLOC_JUSTIFIED: shared shape owned by CTSharedPtr
            TPhysicsShapePtr boxShape( GUCEF_NEW CPhysicsBoxShape( TVec3( 0.5f, 0.25f, 0.5f ) ) );
            CPhysicsBody boxBody;
            CPhysicsBodyDesc bd( PHYSICSBODYTYPE_DYNAMIC );
            CPhysicsColliderDesc bcol( boxShape );
            bcol.m_material.m_density = 4.0f;
            bd.AddCollider( bcol );
            bd.m_initialTransform.position = TVec3( 0.0f, 0.5f, 0.0f );
            world.AddBody( boxBody, bd );

            CPhysicsFluidSystem fluid;
            SPhysicsFluidDesc< Float32 > desc;
            desc.m_subSteps = 2U;
            desc.m_solverIterations = 3U;
            desc.m_smoothingRadius = 0.25f;
            desc.m_boundsMin = TVec3( -2.0f, -1.0f, -2.0f );
            desc.m_boundsMax = TVec3(  2.0f,  4.0f,  2.0f );
            desc.m_gravity = TVec3( 0.0f, -9.81f, 0.0f );
            fluid.SetDesc( desc );

            SPhysicsParticlePhaseParams< Float32 > heavyWater = SPhysicsParticlePhaseParams< Float32 >::Water();
            heavyWater.m_particleMass = 2.0f;
            fluid.SetPhase( 0U, heavyWater );
            fluid.EmitBlock( TVec3( -0.3f, 0.85f, -0.3f ), 4U, 3U, 4U, 0.16f, 0U );

            SPhysicsDeformableColliderProxy< Float32 > proxy;
            proxy.m_type = PHYSICSDEFORMABLEPROXY_BOX;
            proxy.m_bodyId = boxBody.GetId();
            proxy.m_halfExtents = TVec3( 0.5f, 0.25f, 0.5f );
            fluid.AddColliderProxy( proxy );

            for ( UInt32 s = 0U; s < 30U; ++s )
            {
                fluid.Step( dt, &world );
                world.Step( dt );
            }
            const TVec3 v = world.GetBodyLinearVelocity( boxBody.GetId() );
            GUCEF_TESTFW_ASSERT_TRUE( v.y < -0.05f );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ExtendedPhysicsBatchKernelsBitExact" )
        try
        {
            CPhysicsGlobal::Instance();
            MATH::CMathBatchDispatcher& dispatcher = MATH::CMathGlobal::Instance()->GetBatchDispatcher();

            /* Verify all 18 PHYSICS.* kernels registered */
            for ( UInt32 k = PHYSICSBATCHKERNEL_INTEGRATE_VELOCITIES_F32; k < PHYSICSBATCHKERNEL_INTEGRATE_VELOCITIES_F32 + PHYSICSBATCHKERNEL_COUNT; ++k )
            {
                const MATH::TMathBatchKernel mk = static_cast< MATH::TMathBatchKernel >( k );
                GUCEF_TESTFW_ASSERT_TRUE( GUCEF_NULL != dispatcher.GetKernelId( mk ) );
                GUCEF_TESTFW_ASSERT_TRUE( dispatcher.GetProviderCount( mk ) >= 1U );
            }

            /* 1. FluidPredict.F32: scalar vs SSE2 SIMD bit-exact (137 particles incl. tail & pinned) */
            const UInt32 N = 137U;
            GUCEF::vector< Float32 > pos( N * 3U );
            GUCEF::vector< Float32 > velS( N * 3U ), velV( N * 3U );
            GUCEF::vector< Float32 > predS( N * 3U, 0.0f ), predV( N * 3U, 0.0f );
            GUCEF::vector< UInt8 > pinned( N, 0U );
            for ( UInt32 i = 0U; i < N; ++i )
            {
                pos[ i * 3U + 0U ] = static_cast< Float32 >( i ) * 0.1f;
                pos[ i * 3U + 1U ] = 1.0f + static_cast< Float32 >( i % 7U ) * 0.2f;
                pos[ i * 3U + 2U ] = static_cast< Float32 >( i % 5U ) * -0.15f;
                velS[ i * 3U + 0U ] = ( i % 11U == 0U ) ? 30.0f : 1.0f;
                velS[ i * 3U + 1U ] = 2.0f;
                velS[ i * 3U + 2U ] = -0.5f;
                if ( i % 19U == 0U )
                    pinned[ i ] = 1U;
            }
            velV = velS;
            SPhysicsFluidPredictF32Args fpS;
            fpS.pos = &pos[ 0 ]; fpS.predPos = &predS[ 0 ]; fpS.vel = &velS[ 0 ]; fpS.pinned = &pinned[ 0 ];
            fpS.gravityX = 0.0f; fpS.gravityY = -9.81f; fpS.gravityZ = 0.0f; fpS.dt = 1.0f / 60.0f; fpS.maxSpeed = 10.0f; fpS.count = N;
            SPhysicsFluidPredictF32Args fpV = fpS;
            fpV.predPos = &predV[ 0 ]; fpV.vel = &velV[ 0 ];
            GUCEF_TESTFW_ASSERT_TRUE( MATH::MATHSTATUS_OK == CPhysicsBatchKernels::FluidPredictF32Scalar( GUCEF_NULL, fpS ) );
            GUCEF_TESTFW_ASSERT_TRUE( MATH::MATHSTATUS_OK == CPhysicsBatchKernels::FluidPredictF32Simd( GUCEF_NULL, fpV ) );
            GUCEF_TESTFW_ASSERT_TRUE( 0 == memcmp( &predS[ 0 ], &predV[ 0 ], N * 3U * sizeof( Float32 ) ) );
            GUCEF_TESTFW_ASSERT_TRUE( 0 == memcmp( &velS[ 0 ], &velV[ 0 ], N * 3U * sizeof( Float32 ) ) );

            /* 2. ClothDistanceColor.F32: converges stretched edge toward restLen */
            Float32 cPos[ 6 ] = { 0.0f, 0.0f, 0.0f,  2.0f, 0.0f, 0.0f };
            const Float32 cInvM[ 2 ] = { 1.0f, 1.0f };
            const UInt32 cA[ 1 ] = { 0U };
            const UInt32 cB[ 1 ] = { 1U };
            const Float32 cRest[ 1 ] = { 1.0f };
            const Float32 cComp[ 1 ] = { 0.0f };
            Float32 cLam[ 1 ] = { 0.0f };
            SPhysicsClothDistanceColorF32Args cdArgs;
            cdArgs.pos = cPos; cdArgs.invMass = cInvM; cdArgs.idxA = cA; cdArgs.idxB = cB;
            cdArgs.restLen = cRest; cdArgs.compliance = cComp; cdArgs.lambda = cLam; cdArgs.dt = 1.0f / 60.0f; cdArgs.count = 1U;
            GUCEF_TESTFW_ASSERT_TRUE( MATH::MATHSTATUS_OK == CPhysicsBatchKernels::ClothDistanceColorF32Scalar( GUCEF_NULL, cdArgs ) );
            GUCEF_TESTFW_ASSERT_TRUE( fabsf( ( cPos[ 3 ] - cPos[ 0 ] ) - 1.0f ) < 1e-4f );

            /* 3. ForceFieldEvalBodies.F32: analytical radial + linear */
            const Float32 ffPos[ 3 ] = { 2.0f, 0.0f, 0.0f };
            Float32 ffOut[ 3 ] = { 0.0f, 0.0f, 0.0f };
            SPhysicsForceFieldEvalBodiesF32Args ffArgs;
            ffArgs.pos = ffPos; ffArgs.outForce = ffOut;
            ffArgs.centerX = 0.0f; ffArgs.centerY = 0.0f; ffArgs.centerZ = 0.0f;
            ffArgs.radius = 4.0f; ffArgs.radialStrength = 10.0f;
            ffArgs.linearFX = 1.0f; ffArgs.linearFY = -2.0f; ffArgs.linearFZ = 3.0f; ffArgs.count = 1U;
            GUCEF_TESTFW_ASSERT_TRUE( MATH::MATHSTATUS_OK == CPhysicsBatchKernels::ForceFieldEvalBodiesF32Scalar( GUCEF_NULL, ffArgs ) );
            /* At dist=2 of radius=4, falloff=0.5 -> radial=(5,0,0) + linear=(1,-2,3) = (6,-2,3) */
            GUCEF_TESTFW_ASSERT_TRUE( fabsf( ffOut[ 0 ] - 6.0f ) < 1e-4f );
            GUCEF_TESTFW_ASSERT_TRUE( fabsf( ffOut[ 1 ] + 2.0f ) < 1e-4f );
            GUCEF_TESTFW_ASSERT_TRUE( fabsf( ffOut[ 2 ] - 3.0f ) < 1e-4f );

            /* 4. QueryRayBatch.F32: 1024 rays vs 32 spheres */
            const UInt32 nRays = 1024U;
            const UInt32 nSpheres = 32U;
            GUCEF::vector< Float32 > rOrig( nRays * 3U, 0.0f );
            GUCEF::vector< Float32 > rDir( nRays * 3U, 0.0f );
            GUCEF::vector< Float32 > rMax( nRays, 100.0f );
            GUCEF::vector< Float32 > sCen( nSpheres * 3U, 0.0f );
            GUCEF::vector< Float32 > sRad( nSpheres, 0.4f );
            GUCEF::vector< Float32 > outDist( nRays, 0.0f );
            GUCEF::vector< Int32 > outIdx( nRays, -1 );
            for ( UInt32 s = 0U; s < nSpheres; ++s )
            {
                sCen[ s * 3U + 0U ] = static_cast< Float32 >( s ) * 2.0f;
                sCen[ s * 3U + 2U ] = 5.0f;
            }
            for ( UInt32 r = 0U; r < nRays; ++r )
            {
                rOrig[ r * 3U + 0U ] = static_cast< Float32 >( r % 32U ) * 2.0f;
                rDir[ r * 3U + 2U ] = 1.0f;
            }
            SPhysicsQueryRayBatchF32Args qArgs;
            qArgs.rayOrigins = &rOrig[ 0 ]; qArgs.rayDirs = &rDir[ 0 ]; qArgs.rayMaxDists = &rMax[ 0 ];
            qArgs.sphereCenters = &sCen[ 0 ]; qArgs.sphereRadii = &sRad[ 0 ]; qArgs.sphereCount = nSpheres;
            qArgs.outHitDist = &outDist[ 0 ]; qArgs.outHitIndex = &outIdx[ 0 ]; qArgs.count = nRays;
            GUCEF_TESTFW_ASSERT_TRUE( MATH::MATHSTATUS_OK == CPhysicsBatchKernels::QueryRayBatchF32Scalar( GUCEF_NULL, qArgs ) );
            for ( UInt32 r = 0U; r < nRays; ++r )
            {
                GUCEF_TESTFW_ASSERT_TRUE( outIdx[ r ] == static_cast< Int32 >( r % 32U ) );
                GUCEF_TESTFW_ASSERT_TRUE( fabsf( outDist[ r ] - 4.6f ) < 1e-4f );
            }
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "FluidsFixedPointDeterminism" )
        try
        {
            const UInt64 h1 = CWaveP11TestHelper::RunFixedFluidsHash();
            const UInt64 h2 = CWaveP11TestHelper::RunFixedFluidsHash();
            GUCEF_TESTFW_ASSERT_TRUE( h1 != 0ULL );
            GUCEF_TESTFW_ASSERT_TRUE( h1 == h2 );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
