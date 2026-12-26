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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_PHYSICS_H
#include "gucefPHYSICS.h"
#define GUCEF_PHYSICS_H
#endif /* GUCEF_PHYSICS_H ? */

#include "TestJointBreaking.h"

using namespace GUCEF;
using namespace GUCEF::PHYSICS;

class CTestJointBreakListener : public IPhysicsObjectEventListener
{
    public:

    CTestJointBreakListener( void )
        : m_breakCount( 0U )
        , m_lastReason( PHYSICSJOINTBREAK_FORCE )
    {
    }

    virtual void OnJointBreak( const SPhysicsJointBreakRecord< Float32 >& rec ) GUCEF_VIRTUAL_OVERRIDE
    {
        ++m_breakCount;
        m_lastReason = rec.reason;
    }

    UInt32 m_breakCount;
    TPhysicsJointBreakReason m_lastReason;
};

void
PerformJointBreakingTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefPHYSICS - JointBreaking" );

    GUCEF_TESTFW_TESTCASE( "Joint exceeding breakForce breaks once, routes via dispatcher, and lets body fall" )
        try
        {
            CPhysicsWorldSettings settings;
            settings.SetEnableSleep( false );
            CPhysicsWorld world( settings );
            CPhysicsEventDispatcher dispatcher;
            dispatcher.AttachToNotifier( &world );
            CTestJointBreakListener listener;
            dispatcher.RegisterListener( 77ULL, &listener );

            // GUCEF_ALLOC_JUSTIFIED: shared box shape owned by CTSharedPtr
            TPhysicsShapePtr box( GUCEF_NEW CPhysicsBoxShape( MATH::CTVector3D< Float32 >( 0.5f, 0.5f, 0.5f ) ) );
            CPhysicsBody anchor, load;
            CPhysicsBodyDesc ad( PHYSICSBODYTYPE_STATIC ); ad.AddCollider( CPhysicsColliderDesc( box ) );
            CPhysicsBodyDesc ld( PHYSICSBODYTYPE_DYNAMIC );
            ld.m_initialTransform.position = MATH::CTVector3D< Float32 >( 0.0f, -1.5f, 0.0f );
            ld.m_overrideMassProperties = true;
            ld.m_massProperties.m_mass = 50.0f;
            ld.m_massProperties.m_principalInertia = MATH::CTVector3D< Float32 >( 5.0f, 5.0f, 5.0f );
            ld.AddCollider( CPhysicsColliderDesc( box ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( anchor, ad ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( load, ld ) );

            CTBallJointDesc< Float32 > jd;
            jd.m_bodyIdA = anchor.GetId();
            jd.m_bodyIdB = load.GetId();
            jd.m_localAnchorB = MATH::CTVector3D< Float32 >( 0.0f, 1.5f, 0.0f );
            jd.m_breakForce = 100.0f; /* weight is 50 * 9.81 = 490.5 N > 100 N */
            jd.m_userId = 77ULL;
            CPhysicsJoint j = world.CreateJoint( jd );
            GUCEF_TESTFW_ASSERT_TRUE( j.IsValid() );

            const Float32 dt = 1.0f / 60.0f;
            for ( UInt32 s = 0U; s < 60U; ++s )
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.Step( dt ) );

            GUCEF_TESTFW_ASSERT_TRUE( j.IsBroken() );
            GUCEF_TESTFW_ASSERT_TRUE( listener.m_breakCount == 1U );
            GUCEF_TESTFW_ASSERT_TRUE( listener.m_lastReason == PHYSICSJOINTBREAK_FORCE );
            GUCEF_TESTFW_ASSERT_TRUE( load.GetTransform().position.y < -3.0f );
            dispatcher.DetachFromNotifier();
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Joint exceeding breakTorque breaks once with PHYSICSJOINTBREAK_TORQUE" )
        try
        {
            CPhysicsWorldSettings settings;
            settings.SetEnableSleep( false );
            CPhysicsWorld world( settings );
            CPhysicsEventDispatcher dispatcher;
            dispatcher.AttachToNotifier( &world );
            CTestJointBreakListener listener;
            dispatcher.RegisterListener( 88ULL, &listener );

            // GUCEF_ALLOC_JUSTIFIED: shared box shape owned by CTSharedPtr
            TPhysicsShapePtr box( GUCEF_NEW CPhysicsBoxShape( MATH::CTVector3D< Float32 >( 0.5f, 0.5f, 0.5f ) ) );
            CPhysicsBody anchor, arm;
            CPhysicsBodyDesc ad( PHYSICSBODYTYPE_STATIC ); ad.AddCollider( CPhysicsColliderDesc( box ) );
            CPhysicsBodyDesc ld( PHYSICSBODYTYPE_DYNAMIC );
            ld.m_initialTransform.position = MATH::CTVector3D< Float32 >( 3.0f, 0.0f, 0.0f );
            ld.m_overrideMassProperties = true;
            ld.m_massProperties.m_mass = 20.0f;
            ld.m_massProperties.m_principalInertia = MATH::CTVector3D< Float32 >( 5.0f, 5.0f, 5.0f );
            ld.AddCollider( CPhysicsColliderDesc( box ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( anchor, ad ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( arm, ld ) );

            CTFixedJointDesc< Float32 > jd;
            jd.m_bodyIdA = anchor.GetId();
            jd.m_bodyIdB = arm.GetId();
            jd.m_localAnchorA = MATH::CTVector3D< Float32 >( 3.0f, 0.0f, 0.0f );
            jd.m_breakTorque = 50.0f;
            jd.m_userId = 88ULL;
            CPhysicsJoint j = world.CreateJoint( jd );
            GUCEF_TESTFW_ASSERT_TRUE( j.IsValid() );

            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == arm.AddTorque( MATH::CTVector3D< Float32 >( 0.0f, 0.0f, 5000.0f ) ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.Step( 1.0f / 60.0f ) );

            GUCEF_TESTFW_ASSERT_TRUE( j.IsBroken() );
            GUCEF_TESTFW_ASSERT_TRUE( listener.m_breakCount == 1U );
            GUCEF_TESTFW_ASSERT_TRUE( listener.m_lastReason == PHYSICSJOINTBREAK_TORQUE );
            dispatcher.DetachFromNotifier();
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Removing attached body destroys joint and emits PHYSICSJOINTBREAK_BODY_REMOVED" )
        try
        {
            CPhysicsWorldSettings settings;
            CPhysicsWorld world( settings );
            CPhysicsEventDispatcher dispatcher;
            dispatcher.AttachToNotifier( &world );
            CTestJointBreakListener listener;
            dispatcher.RegisterListener( 99ULL, &listener );

            // GUCEF_ALLOC_JUSTIFIED: shared box shape owned by CTSharedPtr
            TPhysicsShapePtr box( GUCEF_NEW CPhysicsBoxShape( MATH::CTVector3D< Float32 >( 0.5f, 0.5f, 0.5f ) ) );
            CPhysicsBody a, b;
            CPhysicsBodyDesc ad( PHYSICSBODYTYPE_STATIC ); ad.AddCollider( CPhysicsColliderDesc( box ) );
            CPhysicsBodyDesc bd( PHYSICSBODYTYPE_DYNAMIC ); bd.m_initialTransform.position = MATH::CTVector3D< Float32 >( 1.0f, 0.0f, 0.0f ); bd.AddCollider( CPhysicsColliderDesc( box ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( a, ad ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( b, bd ) );

            CTBallJointDesc< Float32 > jd;
            jd.m_bodyIdA = a.GetId();
            jd.m_bodyIdB = b.GetId();
            jd.m_userId = 99ULL;
            CPhysicsJoint j = world.CreateJoint( jd );
            GUCEF_TESTFW_ASSERT_TRUE( j.IsValid() );

            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.RemoveBody( b ) );
            GUCEF_TESTFW_ASSERT_FALSE( j.IsValid() );
            GUCEF_TESTFW_ASSERT_TRUE( world.GetJointCount() == 0U );

            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.Step( 1.0f / 60.0f ) );
            GUCEF_TESTFW_ASSERT_TRUE( listener.m_breakCount == 1U );
            GUCEF_TESTFW_ASSERT_TRUE( listener.m_lastReason == PHYSICSJOINTBREAK_BODY_REMOVED );
            dispatcher.DetachFromNotifier();
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}
