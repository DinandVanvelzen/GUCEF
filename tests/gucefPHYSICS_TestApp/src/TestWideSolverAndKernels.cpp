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

#include "TestWideSolverAndKernels.h"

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

class CTestStepAccelerator : public CIPhysicsStepAccelerator
{
    public:

    CTestStepAccelerator( void ) : m_dispatchCount( 0U ) {}
    virtual ~CTestStepAccelerator() GUCEF_VIRTUAL_OVERRIDE {}

    virtual const char* GetName( void ) const GUCEF_VIRTUAL_OVERRIDE { return "test-accelerator"; }
    virtual bool SupportsPipeline( UInt32 pipelineId ) const GUCEF_VIRTUAL_OVERRIDE
    {
        return 0U != ( pipelineId & PHYSICSPIPELINE_INTEGRATION );
    }
    virtual TPhysicsResult DispatchBatch( UInt32, const void*, UInt32 ) GUCEF_VIRTUAL_OVERRIDE
    {
        ++m_dispatchCount;
        return PHYSICSRESULT_SUCCESS;
    }

    UInt32 m_dispatchCount;
};

class CTestWideSolverHelper
{
    public:

    static UInt64 RunBoxPyramid( bool useWide, UInt32 workerCount )
    {
        CPhysicsSerialExecutor serialExec;
        CPhysicsTaskPoolExecutor pool( workerCount > 0U ? workerCount : 1U );
        CPhysicsWorldSettings settings;
        settings.SetGravity( MATH::CTVector3D< Float32 >( 0.0f, -9.81f, 0.0f ) );
        settings.SetSubStepCount( 4U );
        settings.SetEnableSleep( false );
        settings.SetExecutor( ( workerCount == 0U ) ? static_cast< CIPhysicsParallelExecutor* >( &serialExec ) : static_cast< CIPhysicsParallelExecutor* >( &pool ) );

        CPhysicsWorld world( settings );
        world.SetUseWideContactSolver( useWide );

        /* Ground box */
        CPhysicsBody groundBody;
        CPhysicsBodyDesc groundDesc( PHYSICSBODYTYPE_STATIC );
        // GUCEF_ALLOC_JUSTIFIED: shared shape owned by CTSharedPtr
        TPhysicsShapePtr groundShape( GUCEF_NEW CPhysicsBoxShape( MATH::CTVector3D< Float32 >( 20.0f, 0.5f, 20.0f ) ) );
        CPhysicsColliderDesc groundCol( groundShape );
        groundDesc.AddCollider( groundCol );
        groundDesc.m_initialTransform.position = MATH::CTVector3D< Float32 >( 0.0f, -0.5f, 0.0f );
        world.AddBody( groundBody, groundDesc );

        /* 10-box pyramid (4-3-2-1) */
        CPhysicsBody boxes[ 10 ];
        // GUCEF_ALLOC_JUSTIFIED: shared shape owned by CTSharedPtr
        TPhysicsShapePtr boxShape( GUCEF_NEW CPhysicsBoxShape( MATH::CTVector3D< Float32 >( 0.5f, 0.5f, 0.5f ) ) );
        UInt32 idx = 0U;
        for ( Int32 row = 0; row < 4; ++row )
        {
            const Int32 cols = 4 - row;
            for ( Int32 c = 0; c < cols; ++c )
            {
                CPhysicsBodyDesc desc( PHYSICSBODYTYPE_DYNAMIC );
                CPhysicsColliderDesc col( boxShape );
                col.m_material.m_friction = 0.5f;
                col.m_material.m_restitution = 0.0f;
                desc.AddCollider( col );
                const Float32 x = ( static_cast< Float32 >( c ) - static_cast< Float32 >( cols - 1 ) * 0.5f ) * 1.02f;
                const Float32 y = 0.5f + static_cast< Float32 >( row ) * 1.01f;
                desc.m_initialTransform.position = MATH::CTVector3D< Float32 >( x, y, 0.0f );
                desc.m_userId = static_cast< UInt64 >( idx + 1U );
                world.AddBody( boxes[ idx ], desc );
                ++idx;
            }
        }

        const Float32 dt = 1.0f / 60.0f;
        for ( UInt32 step = 0; step < 60U; ++step )
            world.Step( dt );

        return world.ComputeStateHash();
    }

    static UInt64 RunBouncingSpheres( bool useWide, UInt32 workerCount )
    {
        CPhysicsSerialExecutor serialExec;
        CPhysicsTaskPoolExecutor pool( workerCount > 0U ? workerCount : 1U );
        CPhysicsWorldSettings settings;
        settings.SetGravity( MATH::CTVector3D< Float32 >( 0.0f, -9.81f, 0.0f ) );
        settings.SetEnableSleep( false );
        settings.SetExecutor( ( workerCount == 0U ) ? static_cast< CIPhysicsParallelExecutor* >( &serialExec ) : static_cast< CIPhysicsParallelExecutor* >( &pool ) );

        CPhysicsWorld world( settings );
        world.SetUseWideContactSolver( useWide );

        CPhysicsBody groundBody;
        CPhysicsBodyDesc groundDesc( PHYSICSBODYTYPE_STATIC );
        // GUCEF_ALLOC_JUSTIFIED: shared shape owned by CTSharedPtr
        TPhysicsShapePtr groundShape( GUCEF_NEW CPhysicsBoxShape( MATH::CTVector3D< Float32 >( 30.0f, 0.5f, 30.0f ) ) );
        CPhysicsColliderDesc groundCol( groundShape );
        groundDesc.AddCollider( groundCol );
        groundDesc.m_initialTransform.position = MATH::CTVector3D< Float32 >( 0.0f, -0.5f, 0.0f );
        world.AddBody( groundBody, groundDesc );

        CPhysicsBody spheres[ 16 ];
        // GUCEF_ALLOC_JUSTIFIED: shared shape owned by CTSharedPtr
        TPhysicsShapePtr sphereShape( GUCEF_NEW CPhysicsSphereShape( 0.4f ) );
        for ( Int32 i = 0; i < 16; ++i )
        {
            CPhysicsBodyDesc desc( PHYSICSBODYTYPE_DYNAMIC );
            CPhysicsColliderDesc col( sphereShape );
            col.m_material.m_friction = 0.4f;
            col.m_material.m_restitution = 0.6f;
            desc.AddCollider( col );
            const Float32 x = ( static_cast< Float32 >( i % 4 ) - 1.5f ) * 1.1f;
            const Float32 z = ( static_cast< Float32 >( i / 4 ) - 1.5f ) * 1.1f;
            desc.m_initialTransform.position = MATH::CTVector3D< Float32 >( x, 1.5f + static_cast< Float32 >( i ) * 0.1f, z );
            desc.m_userId = static_cast< UInt64 >( i + 1 );
            world.AddBody( spheres[ i ], desc );
        }

        const Float32 dt = 1.0f / 60.0f;
        for ( UInt32 step = 0; step < 60U; ++step )
            world.Step( dt );

        return world.ComputeStateHash();
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformWideSolverAndKernelsTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefPHYSICS - WideSolverAndKernels" );

    GUCEF_TESTFW_TESTCASE( "PhysicsBatchKernelsRegisteredAndBitExact" )
    {
        try
        {
            CPhysicsGlobal::Instance();
            MATH::CMathBatchDispatcher& dispatcher = MATH::CMathGlobal::Instance()->GetBatchDispatcher();

            /* All 14 PHYSICS.* kernels must be registered with at least a scalar provider */
            for ( UInt32 k = PHYSICSBATCHKERNEL_INTEGRATE_VELOCITIES_F32; k < PHYSICSBATCHKERNEL_INTEGRATE_VELOCITIES_F32 + PHYSICSBATCHKERNEL_COUNT; ++k )
            {
                const MATH::TMathBatchKernel mk = static_cast< MATH::TMathBatchKernel >( k );
                GUCEF_TESTFW_ASSERT_TRUE( GUCEF_NULL != dispatcher.GetKernelId( mk ) );
                GUCEF_TESTFW_ASSERT_TRUE( dispatcher.GetProviderCount( mk ) >= 1U );
            }

            /* Verify FX64 kernels are flagged always deterministic */
            GUCEF_TESTFW_ASSERT_TRUE( dispatcher.IsKernelAlwaysDeterministic( static_cast< MATH::TMathBatchKernel >( PHYSICSBATCHKERNEL_INTEGRATE_VELOCITIES_FX64 ) ) );
            GUCEF_TESTFW_ASSERT_TRUE( dispatcher.IsKernelAlwaysDeterministic( static_cast< MATH::TMathBatchKernel >( PHYSICSBATCHKERNEL_INTEGRATE_POSITIONS_FX64 ) ) );
            GUCEF_TESTFW_ASSERT_TRUE( dispatcher.IsKernelAlwaysDeterministic( static_cast< MATH::TMathBatchKernel >( PHYSICSBATCHKERNEL_UPDATE_WORLD_INERTIA_FX64 ) ) );

            /* Bit-exact check: IntegrateVelocities.F32 scalar vs SIMD (including tail: 13 bodies) */
            const UInt32 N = 13U;
            Float32 linVelScalar[ N * 3 ], angVelScalar[ N * 3 ];
            Float32 linVelSimd[ N * 3 ], angVelSimd[ N * 3 ];
            Float32 forces[ N * 3 ], invMass[ N ];
            for ( UInt32 i = 0; i < N; ++i )
            {
                invMass[ i ] = ( i == 5U ) ? 0.0f : ( 0.5f + static_cast< Float32 >( i ) * 0.1f );
                for ( UInt32 c = 0; c < 3U; ++c )
                {
                    linVelScalar[ i * 3 + c ] = static_cast< Float32 >( i + c ) * 0.25f;
                    angVelScalar[ i * 3 + c ] = static_cast< Float32 >( i ) * -0.1f + static_cast< Float32 >( c ) * 0.3f;
                    forces[ i * 3 + c ] = static_cast< Float32 >( c + 1U ) * 2.0f;
                }
            }
            memcpy( linVelSimd, linVelScalar, sizeof( linVelScalar ) );
            memcpy( angVelSimd, angVelScalar, sizeof( angVelScalar ) );

            SPhysicsIntegrateVelocitiesF32Args argsScalar;
            memset( &argsScalar, 0, sizeof( argsScalar ) );
            argsScalar.linVel = linVelScalar;
            argsScalar.angVel = angVelScalar;
            argsScalar.force = forces;
            argsScalar.invMass = invMass;
            argsScalar.gravityX = 0.0f;
            argsScalar.gravityY = -9.81f;
            argsScalar.gravityZ = 0.0f;
            argsScalar.dt = 1.0f / 60.0f;
            argsScalar.count = N;

            SPhysicsIntegrateVelocitiesF32Args argsSimd = argsScalar;
            argsSimd.linVel = linVelSimd;
            argsSimd.angVel = angVelSimd;

            GUCEF_TESTFW_ASSERT_TRUE( MATH::MATHSTATUS_OK == dispatcher.Execute( static_cast< MATH::TMathBatchKernel >( PHYSICSBATCHKERNEL_INTEGRATE_VELOCITIES_F32 ), argsScalar, N, MATH::MATHBATCH_FORCE_SCALAR, linVelScalar, linVelScalar ) );
            GUCEF_TESTFW_ASSERT_TRUE( MATH::MATHSTATUS_OK == dispatcher.Execute( static_cast< MATH::TMathBatchKernel >( PHYSICSBATCHKERNEL_INTEGRATE_VELOCITIES_F32 ), argsSimd, N, MATH::MATHBATCH_DETERMINISTIC, linVelSimd, linVelSimd ) );
            GUCEF_TESTFW_ASSERT_TRUE( 0 == memcmp( linVelScalar, linVelSimd, sizeof( linVelScalar ) ) );
            GUCEF_TESTFW_ASSERT_TRUE( 0 == memcmp( angVelScalar, angVelSimd, sizeof( angVelScalar ) ) );

            /* Bit-exact check: IntegratePositions.F32 scalar vs SIMD */
            Float32 posS[ N * 3 ], quatS[ N * 4 ];
            Float32 posV[ N * 3 ], quatV[ N * 4 ];
            for ( UInt32 i = 0; i < N; ++i )
            {
                posS[ i * 3 + 0 ] = static_cast< Float32 >( i );
                posS[ i * 3 + 1 ] = static_cast< Float32 >( i ) * 0.5f;
                posS[ i * 3 + 2 ] = -static_cast< Float32 >( i ) * 0.25f;
                quatS[ i * 4 + 0 ] = 0.0f;
                quatS[ i * 4 + 1 ] = 0.0f;
                quatS[ i * 4 + 2 ] = 0.0f;
                quatS[ i * 4 + 3 ] = 1.0f;
            }
            memcpy( posV, posS, sizeof( posS ) );
            memcpy( quatV, quatS, sizeof( quatS ) );

            SPhysicsIntegratePositionsF32Args pArgsS = { posS, quatS, linVelScalar, angVelScalar, 1.0f / 60.0f, N };
            SPhysicsIntegratePositionsF32Args pArgsV = { posV, quatV, linVelScalar, angVelScalar, 1.0f / 60.0f, N };
            GUCEF_TESTFW_ASSERT_TRUE( MATH::MATHSTATUS_OK == dispatcher.Execute( static_cast< MATH::TMathBatchKernel >( PHYSICSBATCHKERNEL_INTEGRATE_POSITIONS_F32 ), pArgsS, N, MATH::MATHBATCH_FORCE_SCALAR, posS, posS ) );
            GUCEF_TESTFW_ASSERT_TRUE( MATH::MATHSTATUS_OK == dispatcher.Execute( static_cast< MATH::TMathBatchKernel >( PHYSICSBATCHKERNEL_INTEGRATE_POSITIONS_F32 ), pArgsV, N, MATH::MATHBATCH_DETERMINISTIC, posV, posV ) );
            GUCEF_TESTFW_ASSERT_TRUE( 0 == memcmp( posS, posV, sizeof( posS ) ) );
            GUCEF_TESTFW_ASSERT_TRUE( 0 == memcmp( quatS, quatV, sizeof( quatS ) ) );

            /* Bit-exact check: SpherePairContacts.F32 scalar vs SIMD */
            Float32 pA[ N * 3 ], pB[ N * 3 ], rA[ N ], rB[ N ];
            Float32 nS[ N * 3 ], cS[ N * 3 ], sepS[ N ]; UInt8 hS[ N ];
            Float32 nV[ N * 3 ], cV[ N * 3 ], sepV[ N ]; UInt8 hV[ N ];
            for ( UInt32 i = 0; i < N; ++i )
            {
                pA[ i * 3 + 0 ] = 0.0f; pA[ i * 3 + 1 ] = 0.0f; pA[ i * 3 + 2 ] = 0.0f;
                pB[ i * 3 + 0 ] = static_cast< Float32 >( i ) * 0.25f;
                pB[ i * 3 + 1 ] = 0.1f; pB[ i * 3 + 2 ] = 0.0f;
                rA[ i ] = 0.75f; rB[ i ] = 0.75f;
            }
            SPhysicsSpherePairContactsF32Args sArgsS = { pA, rA, pB, rB, nS, cS, sepS, hS, N };
            SPhysicsSpherePairContactsF32Args sArgsV = { pA, rA, pB, rB, nV, cV, sepV, hV, N };
            GUCEF_TESTFW_ASSERT_TRUE( MATH::MATHSTATUS_OK == dispatcher.Execute( static_cast< MATH::TMathBatchKernel >( PHYSICSBATCHKERNEL_SPHERE_PAIR_CONTACTS_F32 ), sArgsS, N, MATH::MATHBATCH_FORCE_SCALAR, pA, nS ) );
            GUCEF_TESTFW_ASSERT_TRUE( MATH::MATHSTATUS_OK == dispatcher.Execute( static_cast< MATH::TMathBatchKernel >( PHYSICSBATCHKERNEL_SPHERE_PAIR_CONTACTS_F32 ), sArgsV, N, MATH::MATHBATCH_DETERMINISTIC, pA, nV ) );
            GUCEF_TESTFW_ASSERT_TRUE( 0 == memcmp( nS, nV, sizeof( nS ) ) );
            GUCEF_TESTFW_ASSERT_TRUE( 0 == memcmp( cS, cV, sizeof( cS ) ) );
            GUCEF_TESTFW_ASSERT_TRUE( 0 == memcmp( sepS, sepV, sizeof( sepS ) ) );
            GUCEF_TESTFW_ASSERT_TRUE( 0 == memcmp( hS, hV, sizeof( hS ) ) );
            GUCEF_TESTFW_ASSERT_TRUE( hS[ 0 ] == 1U );
            GUCEF_TESTFW_ASSERT_TRUE( hS[ N - 1U ] == 0U );

            /* Also smoke-test F64 & FX64 kernels */
            Float64 lv64[ 3 ] = { 1.0, 2.0, 3.0 }, av64[ 3 ] = { 0.0, 0.0, 0.0 }, im64[ 1 ] = { 1.0 };
            SPhysicsIntegrateVelocitiesF64Args v64 = { lv64, av64, GUCEF_NULL, GUCEF_NULL, im64, GUCEF_NULL, GUCEF_NULL, GUCEF_NULL, GUCEF_NULL, 0.0, -9.81, 0.0, 1.0 / 60.0, 1U };
            GUCEF_TESTFW_ASSERT_TRUE( MATH::MATHSTATUS_OK == dispatcher.Execute( static_cast< MATH::TMathBatchKernel >( PHYSICSBATCHKERNEL_INTEGRATE_VELOCITIES_F64 ), v64, 1U, MATH::MATHBATCH_DETERMINISTIC, lv64, lv64 ) );
            GUCEF_TESTFW_ASSERT_TRUE( lv64[ 1 ] < 2.0 );

            typedef MATH::CTNumericTraits< MATH::TFixed32_32 > TFixTraits;
            MATH::TFixed32_32 lvFx[ 3 ] = { TFixTraits::FromInt32( 0 ), TFixTraits::FromInt32( 0 ), TFixTraits::FromInt32( 0 ) };
            MATH::TFixed32_32 avFx[ 3 ] = { TFixTraits::FromInt32( 0 ), TFixTraits::FromInt32( 0 ), TFixTraits::FromInt32( 0 ) };
            MATH::TFixed32_32 imFx[ 1 ] = { TFixTraits::FromInt32( 1 ) };
            SPhysicsIntegrateVelocitiesFx64Args vFx = { lvFx, avFx, GUCEF_NULL, GUCEF_NULL, imFx, GUCEF_NULL, GUCEF_NULL, GUCEF_NULL, GUCEF_NULL,
                TFixTraits::FromInt32( 0 ), TFixTraits::FromInt32( -10 ), TFixTraits::FromInt32( 0 ),
                TFixTraits::FromInt32( 1 ) / TFixTraits::FromInt32( 60 ), 1U };
            GUCEF_TESTFW_ASSERT_TRUE( MATH::MATHSTATUS_OK == dispatcher.Execute( static_cast< MATH::TMathBatchKernel >( PHYSICSBATCHKERNEL_INTEGRATE_VELOCITIES_FX64 ), vFx, 1U, MATH::MATHBATCH_DETERMINISTIC, lvFx, lvFx ) );
            GUCEF_TESTFW_ASSERT_TRUE( lvFx[ 1 ] < TFixTraits::FromInt32( 0 ) );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "WideContactSolverBitExactWithScalar" )
    {
        try
        {
            const UInt32 workers[ 4 ] = { 0U, 1U, 2U, 4U };
            const UInt64 pyramidScalar = CTestWideSolverHelper::RunBoxPyramid( false, 0U );
            const UInt64 spheresScalar = CTestWideSolverHelper::RunBouncingSpheres( false, 0U );

            for ( UInt32 i = 0; i < 4U; ++i )
            {
                GUCEF_TESTFW_ASSERT_TRUE( pyramidScalar == CTestWideSolverHelper::RunBoxPyramid( true, workers[ i ] ) );
                GUCEF_TESTFW_ASSERT_TRUE( spheresScalar == CTestWideSolverHelper::RunBouncingSpheres( true, workers[ i ] ) );
            }
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "StepAcceleratorLifecycle" )
    {
        try
        {
            CPhysicsGlobal* pg = CPhysicsGlobal::Instance();
            GUCEF_TESTFW_ASSERT_TRUE( GUCEF_NULL != pg );
            CIPhysicsStepAccelerator* prior = pg->GetStepAccelerator();

            CTestStepAccelerator accel;
            CIPhysicsStepAccelerator* replaced = pg->SetStepAccelerator( &accel );
            GUCEF_TESTFW_ASSERT_TRUE( replaced == prior );
            GUCEF_TESTFW_ASSERT_TRUE( pg->GetStepAccelerator() == &accel );
            GUCEF_TESTFW_ASSERT_TRUE( pg->GetStepAccelerator()->SupportsPipeline( PHYSICSPIPELINE_INTEGRATION ) );
            GUCEF_TESTFW_ASSERT_TRUE( !pg->GetStepAccelerator()->SupportsPipeline( PHYSICSPIPELINE_NARROWPHASE ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == pg->GetStepAccelerator()->DispatchBatch( PHYSICSBATCHKERNEL_INTEGRATE_VELOCITIES_F32, GUCEF_NULL, 0U ) );
            GUCEF_TESTFW_ASSERT_TRUE( 1U == accel.m_dispatchCount );

            CIPhysicsStepAccelerator* detached = pg->SetStepAccelerator( prior );
            GUCEF_TESTFW_ASSERT_TRUE( detached == &accel );
            GUCEF_TESTFW_ASSERT_TRUE( pg->GetStepAccelerator() == prior );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    }
    GUCEF_TESTFW_TESTCASE_END
}
