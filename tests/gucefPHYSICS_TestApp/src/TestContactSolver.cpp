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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_PHYSICS_H
#include "gucefPHYSICS.h"
#define GUCEF_PHYSICS_H
#endif /* GUCEF_PHYSICS_H ? */

#include "TestContactSolver.h"

using namespace GUCEF;
using namespace GUCEF::PHYSICS;

/*-------------------------------------------------------------------------//
//                                                                         //
//      LOCAL TEST HELPERS                                                 //
//                                                                         //
//-------------------------------------------------------------------------*/

class CTestConveyorModifier : public CContactModifier
{
    public:

    CTestConveyorModifier( void )
        : m_conveyorVelocity( 2.0f, 0.0f, 0.0f )
        , m_disablePair( false )
        , m_callCount( 0 )
    {
    }

    virtual void OnContactBegin( SPhysicsContactModification< Float32, Float32 >& mod ) GUCEF_VIRTUAL_OVERRIDE
    {
        ++m_callCount;
        if ( m_disablePair )
            mod.enabled = false;
        else
            mod.surfaceVelocity = m_conveyorVelocity;
    }

    MATH::CTVector3D< Float32 > m_conveyorVelocity;
    bool m_disablePair;
    UInt32 m_callCount;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformContactSolverTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefPHYSICS - ContactSolver" );

    GUCEF_TESTFW_TESTCASE( "Resting box stays within linearSlop for 2000 steps across F32, F64 and Q32.32" )
        try
        {
            /* Float32 */
            {
                CPhysicsWorldSettings settings;
                settings.SetEnableSleep( false );
                CPhysicsWorld world( settings );

                // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
                TPhysicsShapePtr plane( GUCEF_NEW CPhysicsPlaneShape( MATH::CTVector3D< Float32 >( 0.0f, 1.0f, 0.0f ), 0.0f ) );
                // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
                TPhysicsShapePtr box( GUCEF_NEW CPhysicsBoxShape( MATH::CTVector3D< Float32 >( 0.5f, 0.5f, 0.5f ) ) );

                CPhysicsBody floorBody;
                CPhysicsBodyDesc floorDesc( PHYSICSBODYTYPE_STATIC );
                floorDesc.AddCollider( CPhysicsColliderDesc( plane ) );
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( floorBody, floorDesc ) );

                CPhysicsBody boxBody;
                CPhysicsBodyDesc boxDesc( PHYSICSBODYTYPE_DYNAMIC );
                boxDesc.m_initialTransform.position = MATH::CTVector3D< Float32 >( 0.0f, 0.5f, 0.0f );
                boxDesc.AddCollider( CPhysicsColliderDesc( box ) );
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( boxBody, boxDesc ) );

                const Float32 dt = 1.0f / 60.0f;
                for ( UInt32 i = 0; i < 2000U; ++i )
                    GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.Step( dt ) );

                const Float32 y = boxBody.GetTransform().position.y;
                const Float32 err = ( y > 0.5f ) ? ( y - 0.5f ) : ( 0.5f - y );
                GUCEF_TESTFW_ASSERT_TRUE( err <= settings.GetLinearSlop() * 2.0f );
            }

            /* Float64 */
            {
                CPhysicsWorldSettings64 settings;
                settings.SetEnableSleep( false );
                CPhysicsWorld64 world( settings );

                // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
                TPhysicsShape64Ptr plane( GUCEF_NEW CPhysicsPlaneShape64( MATH::CTVector3D< Float64 >( 0.0, 1.0, 0.0 ), 0.0 ) );
                // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
                TPhysicsShape64Ptr box( GUCEF_NEW CPhysicsBoxShape64( MATH::CTVector3D< Float64 >( 0.5, 0.5, 0.5 ) ) );

                CPhysicsBody64 floorBody;
                CPhysicsBodyDesc64 floorDesc( PHYSICSBODYTYPE_STATIC );
                floorDesc.AddCollider( CPhysicsColliderDesc64( plane ) );
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( floorBody, floorDesc ) );

                CPhysicsBody64 boxBody;
                CPhysicsBodyDesc64 boxDesc( PHYSICSBODYTYPE_DYNAMIC );
                boxDesc.m_initialTransform.position = MATH::CTVector3D< Float64 >( 0.0, 0.5, 0.0 );
                boxDesc.AddCollider( CPhysicsColliderDesc64( box ) );
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( boxBody, boxDesc ) );

                const Float64 dt = 1.0 / 60.0;
                for ( UInt32 i = 0; i < 2000U; ++i )
                    GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.Step( dt ) );

                const Float64 y = boxBody.GetTransform().position.y;
                const Float64 err = ( y > 0.5 ) ? ( y - 0.5 ) : ( 0.5 - y );
                GUCEF_TESTFW_ASSERT_TRUE( err <= settings.GetLinearSlop() * 2.0 );
            }

            /* Q32.32 fixed-point */
            {
                typedef MATH::TFixed32_32 TFix;
                typedef MATH::CTNumericTraits< TFix > TFixNum;
                typedef CTPhysicsKindTraits< TFix > TFixTraits;
                CPhysicsWorldSettingsFixed settings;
                settings.SetEnableSleep( false );
                CPhysicsWorldFixed world( settings );

                const TFix zero = TFixNum::Zero();
                const TFix one = TFixNum::One();
                const TFix half = TFixTraits::FromFloat64( 0.5 );

                // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
                TPhysicsShapeFixedPtr plane( GUCEF_NEW CPhysicsPlaneShapeFixed( MATH::CTVector3D< TFix >( zero, one, zero ), zero ) );
                // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
                TPhysicsShapeFixedPtr box( GUCEF_NEW CPhysicsBoxShapeFixed( MATH::CTVector3D< TFix >( half, half, half ) ) );

                CPhysicsBodyFixed floorBody;
                CPhysicsBodyDescFixed floorDesc( PHYSICSBODYTYPE_STATIC );
                floorDesc.AddCollider( CPhysicsColliderDescFixed( plane ) );
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( floorBody, floorDesc ) );

                CPhysicsBodyFixed boxBody;
                CPhysicsBodyDescFixed boxDesc( PHYSICSBODYTYPE_DYNAMIC );
                boxDesc.m_initialTransform.position = MATH::CTVector3D< TFix >( zero, half, zero );
                boxDesc.AddCollider( CPhysicsColliderDescFixed( box ) );
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( boxBody, boxDesc ) );

                const TFix dt = one / TFixNum::FromInt32( 60 );
                for ( UInt32 i = 0; i < 2000U; ++i )
                    GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.Step( dt ) );

                const TFix y = boxBody.GetTransform().position.y;
                const TFix err = ( y > half ) ? ( y - half ) : ( half - y );
                GUCEF_TESTFW_ASSERT_TRUE( err <= settings.GetLinearSlop() * TFixNum::FromInt32( 2 ) );
            }
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Elastic bounce matches restitution height without gaining energy" )
        try
        {
            CPhysicsWorldSettings settings;
            settings.SetEnableSleep( false );
            settings.SetSubStepCount( 4 );
            settings.SetRestitutionThreshold( 0.5f );
            CPhysicsWorld world( settings );

            // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
            TPhysicsShapePtr plane( GUCEF_NEW CPhysicsPlaneShape( MATH::CTVector3D< Float32 >( 0.0f, 1.0f, 0.0f ), 0.0f ) );
            // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
            TPhysicsShapePtr sphere( GUCEF_NEW CPhysicsSphereShape( 0.5f ) );

            CPhysicsColliderDesc floorCol( plane );
            floorCol.m_material.m_restitution = 0.8f;
            floorCol.m_material.m_restitutionCombine = PHYSICSCOMBINE_MAXIMUM;

            CPhysicsColliderDesc ballCol( sphere );
            ballCol.m_material.m_restitution = 0.8f;
            ballCol.m_material.m_restitutionCombine = PHYSICSCOMBINE_MAXIMUM;

            CPhysicsBody floorBody;
            CPhysicsBodyDesc floorDesc( PHYSICSBODYTYPE_STATIC );
            floorDesc.AddCollider( floorCol );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( floorBody, floorDesc ) );

            const Float32 dropHeight = 2.0f; /* centre at 2.5 */
            CPhysicsBody ballBody;
            CPhysicsBodyDesc ballDesc( PHYSICSBODYTYPE_DYNAMIC );
            ballDesc.m_initialTransform.position = MATH::CTVector3D< Float32 >( 0.0f, 0.5f + dropHeight, 0.0f );
            ballDesc.m_linearDamping = 0.0f;
            ballDesc.m_angularDamping = 0.0f;
            ballDesc.AddCollider( ballCol );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( ballBody, ballDesc ) );

            const Float32 dt = 1.0f / 60.0f;
            bool touchedFloor = false;
            bool ascendingAfterBounce = false;
            Float32 peakAfterBounce = 0.0f;
            Float32 prevY = ballBody.GetTransform().position.y;
            for ( UInt32 i = 0; i < 180U; ++i )
            {
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.Step( dt ) );
                const Float32 curY = ballBody.GetTransform().position.y;
                if ( world.GetContactCache().GetTouchingCount() > 0U )
                    touchedFloor = true;
                if ( touchedFloor && curY > prevY )
                    ascendingAfterBounce = true;
                if ( ascendingAfterBounce && curY > peakAfterBounce )
                    peakAfterBounce = curY;
                if ( ascendingAfterBounce && curY < peakAfterBounce - 0.05f )
                    break;
                prevY = curY;
            }

            const Float32 expectedBounce = dropHeight * 0.8f * 0.8f; /* 1.28 m */
            const Float32 actualBounce = peakAfterBounce - 0.5f;
            GUCEF_TESTFW_ASSERT_TRUE( touchedFloor );
            GUCEF_TESTFW_ASSERT_TRUE( ascendingAfterBounce );
            GUCEF_TESTFW_ASSERT_TRUE( actualBounce <= dropHeight );
            GUCEF_TESTFW_ASSERT_TRUE( actualBounce > expectedBounce * 0.80f && actualBounce < expectedBounce * 1.15f );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Friction cone sticks at 20 degrees and slides at 32 degrees for mu=0.5" )
        try
        {
            const Float32 anglesDeg[ 2 ] = { 20.0f, 32.0f };
            Float32 displacements[ 2 ] = { 0.0f, 0.0f };

            for ( UInt32 c = 0; c < 2U; ++c )
            {
                CPhysicsWorldSettings settings;
                settings.SetEnableSleep( false );
                CPhysicsWorld world( settings );

                const Float32 rad = anglesDeg[ c ] * 3.14159265359f / 180.0f;
                const Float32 sn = static_cast< Float32 >( sin( rad ) );
                const Float32 cs = static_cast< Float32 >( cos( rad ) );
                const Float32 halfRad = rad * 0.5f;
                const MATH::CTQuaternion< Float32 > qTilt = MATH::CTQuaternion< Float32 >::FromXYZW(
                    0.0f, 0.0f, -static_cast< Float32 >( sin( halfRad ) ), static_cast< Float32 >( cos( halfRad ) ) );

                // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
                TPhysicsShapePtr plane( GUCEF_NEW CPhysicsPlaneShape( MATH::CTVector3D< Float32 >( sn, cs, 0.0f ), 0.0f ) );
                // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
                TPhysicsShapePtr box( GUCEF_NEW CPhysicsBoxShape( MATH::CTVector3D< Float32 >( 0.5f, 0.5f, 0.5f ) ) );

                CPhysicsColliderDesc rampCol( plane );
                rampCol.m_material.m_friction = 0.5f;
                rampCol.m_material.m_frictionCombine = PHYSICSCOMBINE_AVERAGE;

                CPhysicsColliderDesc boxCol( box );
                boxCol.m_material.m_friction = 0.5f;
                boxCol.m_material.m_frictionCombine = PHYSICSCOMBINE_AVERAGE;

                CPhysicsBody rampBody;
                CPhysicsBodyDesc rampDesc( PHYSICSBODYTYPE_STATIC );
                rampDesc.AddCollider( rampCol );
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( rampBody, rampDesc ) );

                CPhysicsBody boxBody;
                CPhysicsBodyDesc boxDesc( PHYSICSBODYTYPE_DYNAMIC );
                boxDesc.m_initialTransform.position = MATH::CTVector3D< Float32 >( sn * 0.5f, cs * 0.5f, 0.0f );
                boxDesc.m_initialTransform.rotation = qTilt;
                boxDesc.AddCollider( boxCol );
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( boxBody, boxDesc ) );

                const Float32 startX = boxBody.GetTransform().position.x;
                const Float32 dt = 1.0f / 60.0f;
                for ( UInt32 i = 0; i < 120U; ++i )
                    GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.Step( dt ) );

                displacements[ c ] = boxBody.GetTransform().position.x - startX;
            }

            /* At 20 deg: tan(20) = 0.364 < 0.5 -> sticks (tiny slip) */
            GUCEF_TESTFW_ASSERT_TRUE( displacements[ 0 ] < 0.05f );
            /* At 32 deg: tan(32) = 0.625 > 0.5 -> accelerates downhill */
            GUCEF_TESTFW_ASSERT_TRUE( displacements[ 1 ] > 0.5f );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "CTContactModifier applies conveyor surfaceVelocity and can disable contact" )
        try
        {
            /* Conveyor test */
            {
                CPhysicsWorldSettings settings;
                settings.SetEnableSleep( false );
                CPhysicsWorld world( settings );
                CTestConveyorModifier mod;
                world.SetContactModifier( &mod );

                // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
                TPhysicsShapePtr plane( GUCEF_NEW CPhysicsPlaneShape( MATH::CTVector3D< Float32 >( 0.0f, 1.0f, 0.0f ), 0.0f ) );
                // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
                TPhysicsShapePtr box( GUCEF_NEW CPhysicsBoxShape( MATH::CTVector3D< Float32 >( 0.5f, 0.5f, 0.5f ) ) );

                CPhysicsColliderDesc floorCol( plane );
                floorCol.m_flags |= PHYSICSCOLLIDER_MODIFY_CONTACTS;
                floorCol.m_material.m_friction = 0.8f;

                CPhysicsBody floorBody;
                CPhysicsBodyDesc floorDesc( PHYSICSBODYTYPE_STATIC );
                floorDesc.AddCollider( floorCol );
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( floorBody, floorDesc ) );

                CPhysicsBody boxBody;
                CPhysicsBodyDesc boxDesc( PHYSICSBODYTYPE_DYNAMIC );
                boxDesc.m_initialTransform.position = MATH::CTVector3D< Float32 >( 0.0f, 0.5f, 0.0f );
                boxDesc.AddCollider( CPhysicsColliderDesc( box ) );
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( boxBody, boxDesc ) );

                const Float32 dt = 1.0f / 60.0f;
                for ( UInt32 i = 0; i < 60U; ++i )
                    GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.Step( dt ) );

                GUCEF_TESTFW_ASSERT_TRUE( mod.m_callCount > 0U );
                GUCEF_TESTFW_ASSERT_TRUE( boxBody.GetTransform().position.x > 0.25f || boxBody.GetTransform().position.x < -0.25f );
            }

            /* Disable-contact test */
            {
                CPhysicsWorldSettings settings;
                settings.SetEnableSleep( false );
                CPhysicsWorld world( settings );
                CTestConveyorModifier mod;
                mod.m_disablePair = true;
                world.SetContactModifier( &mod );

                // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
                TPhysicsShapePtr plane( GUCEF_NEW CPhysicsPlaneShape( MATH::CTVector3D< Float32 >( 0.0f, 1.0f, 0.0f ), 0.0f ) );
                // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
                TPhysicsShapePtr box( GUCEF_NEW CPhysicsBoxShape( MATH::CTVector3D< Float32 >( 0.5f, 0.5f, 0.5f ) ) );

                CPhysicsColliderDesc floorCol( plane );
                floorCol.m_flags |= PHYSICSCOLLIDER_MODIFY_CONTACTS;

                CPhysicsBody floorBody;
                CPhysicsBodyDesc floorDesc( PHYSICSBODYTYPE_STATIC );
                floorDesc.AddCollider( floorCol );
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( floorBody, floorDesc ) );

                CPhysicsBody boxBody;
                CPhysicsBodyDesc boxDesc( PHYSICSBODYTYPE_DYNAMIC );
                boxDesc.m_initialTransform.position = MATH::CTVector3D< Float32 >( 0.0f, 0.5f, 0.0f );
                boxDesc.AddCollider( CPhysicsColliderDesc( box ) );
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( boxBody, boxDesc ) );

                const Float32 dt = 1.0f / 60.0f;
                for ( UInt32 i = 0; i < 60U; ++i )
                    GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.Step( dt ) );

                GUCEF_TESTFW_ASSERT_TRUE( mod.m_callCount > 0U );
                GUCEF_TESTFW_ASSERT_TRUE( boxBody.GetTransform().position.y < -2.0f );
            }
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
