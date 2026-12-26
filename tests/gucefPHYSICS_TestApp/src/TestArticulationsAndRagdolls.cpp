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

#include "TestArticulationsAndRagdolls.h"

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

class CArticulationTestHelper
{
    public:

    static bool IsFiniteF32( Float32 v )
    {
        return ( v == v ) && ( fabsf( v ) < 1e20f );
    }

    static UInt64 RunFixedArticulationHash( void )
    {
        typedef MATH::TFixed32_32 TFix;
        typedef CTPhysicsKindTraits< TFix > TK;
        typedef MATH::CTVector3D< TFix > TVec;
        typedef MATH::CTMatrix3D< TFix > TMat;

        CPhysicsArticulationFixed art;
        for ( Int32 i = 0; i < 4; ++i )
        {
            SPhysicsArticulationLinkDesc< TFix > link;
            link.m_parentIndex = i - 1;
            link.m_mass = TK::FromFloat64( 1.0 );
            link.m_centerOfMass = TVec( TK::FromFloat64( 0.0 ), TK::FromFloat64( -0.5 ), TK::FromFloat64( 0.0 ) );
            link.m_inertiaAtCom = TMat::Identity() * TK::FromFloat64( 0.1 );
            link.m_joint.m_type = ARTICULATIONJOINT_REVOLUTE;
            link.m_joint.m_axis = TVec( TK::FromFloat64( 0.0 ), TK::FromFloat64( 0.0 ), TK::FromFloat64( 1.0 ) );
            link.m_joint.m_parentOffset = ( i == 0 )
                ? TVec()
                : TVec( TK::FromFloat64( 0.0 ), TK::FromFloat64( -1.0 ), TK::FromFloat64( 0.0 ) );
            art.AddLink( link );
        }
        art.SetJointPosition( 0U, TK::FromFloat64( 0.5 ), 0U );

        const TVec grav( TK::FromFloat64( 0.0 ), TK::FromFloat64( -9.81 ), TK::FromFloat64( 0.0 ) );
        const TFix dt = TK::FromFloat64( 1.0 / 120.0 );
        for ( UInt32 step = 0; step < 30U; ++step )
            art.Step( dt, grav );

        return art.ComputeStateHash();
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformArticulationsAndRagdollsTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefPHYSICS - ArticulationsAndRagdolls" );

    GUCEF_TESTFW_TESTCASE( "FeatherstoneArticulationStability" )
    {
        try
        {
            const MATH::CTVector3D< Float32 > grav( 0.0f, -9.81f, 0.0f );

            /* 1) 10-link revolute pendulum swings with zero joint separation and bounded energy */
            CPhysicsArticulation pend;
            for ( Int32 i = 0; i < 10; ++i )
            {
                SPhysicsArticulationLinkDesc< Float32 > link;
                link.m_parentIndex = i - 1;
                link.m_mass = 1.0f;
                link.m_centerOfMass = MATH::CTVector3D< Float32 >( 0.0f, -0.5f, 0.0f );
                link.m_inertiaAtCom = MATH::CTMatrix3D< Float32 >::Identity() * 0.1f;
                link.m_joint.m_type = ARTICULATIONJOINT_REVOLUTE;
                link.m_joint.m_axis = MATH::CTVector3D< Float32 >( 0.0f, 0.0f, 1.0f );
                link.m_joint.m_parentOffset = ( i == 0 )
                    ? MATH::CTVector3D< Float32 >()
                    : MATH::CTVector3D< Float32 >( 0.0f, -1.0f, 0.0f );
                GUCEF_TESTFW_ASSERT_TRUE( pend.AddLink( link ) == i );
            }
            pend.SetJointPosition( 0U, 0.8f, 0U );

            const Float32 e0 = pend.ComputeTotalEnergy( grav );
            const Float32 dt = 1.0f / 240.0f;
            for ( UInt32 step = 0; step < 240U; ++step )
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == pend.Step( dt, grav ) );

            /* Check zero joint separation between adjacent links */
            for ( UInt32 i = 1; i < 10U; ++i )
            {
                const MATH::CTVector3D< Float32 > d =
                    pend.GetLinkWorldTransform( i ).position - pend.GetLinkWorldTransform( i - 1U ).position;
                GUCEF_TESTFW_ASSERT_TRUE( fabsf( d.GetLength() - 1.0f ) < 1e-4f );
                GUCEF_TESTFW_ASSERT_TRUE( CArticulationTestHelper::IsFiniteF32( pend.GetJointVelocity( i, 0U ) ) );
            }
            const Float32 e1 = pend.ComputeTotalEnergy( grav );
            GUCEF_TESTFW_ASSERT_TRUE( CArticulationTestHelper::IsFiniteF32( e1 ) );
            GUCEF_TESTFW_ASSERT_TRUE( fabsf( e1 - e0 ) < 15.0f );

            /* 2) RNEA inverse dynamics matches forward ABA torques on 3-link arm */
            CPhysicsArticulation arm;
            for ( Int32 i = 0; i < 3; ++i )
            {
                SPhysicsArticulationLinkDesc< Float32 > link;
                link.m_parentIndex = i - 1;
                link.m_mass = 2.0f;
                link.m_centerOfMass = MATH::CTVector3D< Float32 >( 0.0f, -0.4f, 0.0f );
                link.m_inertiaAtCom = MATH::CTMatrix3D< Float32 >::Identity() * 0.2f;
                link.m_joint.m_type = ARTICULATIONJOINT_REVOLUTE;
                link.m_joint.m_axis = MATH::CTVector3D< Float32 >( 0.0f, 0.0f, 1.0f );
                link.m_joint.m_parentOffset = ( i == 0 )
                    ? MATH::CTVector3D< Float32 >()
                    : MATH::CTVector3D< Float32 >( 0.0f, -0.8f, 0.0f );
                arm.AddLink( link );
            }
            arm.SetJointPosition( 0U, 0.4f, 0U );
            arm.SetJointPosition( 1U, -0.3f, 0U );
            arm.SetJointTorque( 0U, 5.0f, 0U );
            arm.SetJointTorque( 1U, -2.0f, 0U );
            arm.SetJointTorque( 2U, 1.0f, 0U );

            /* Capture q, qd before step, step tiny dt to populate qdd */
            GUCEF::vector< Float32 > q( 3U ), qd( 3U ), qdd( 3U ), idTau;
            for ( UInt32 i = 0; i < 3U; ++i )
            {
                q[ i ] = arm.GetJointPosition( i, 0U );
                qd[ i ] = arm.GetJointVelocity( i, 0U );
            }
            arm.Step( 1e-5f, grav );
            for ( UInt32 i = 0; i < 3U; ++i )
                qdd[ i ] = arm.GetJointAcceleration( i, 0U );

            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == arm.ComputeInverseDynamics( q, qd, qdd, grav, idTau ) );
            GUCEF_TESTFW_ASSERT_TRUE( fabsf( idTau[ 0 ] - 5.0f ) < 1e-2f );
            GUCEF_TESTFW_ASSERT_TRUE( fabsf( idTau[ 1 ] - ( -2.0f ) ) < 1e-2f );
            GUCEF_TESTFW_ASSERT_TRUE( fabsf( idTau[ 2 ] - 1.0f ) < 1e-2f );

            /* 3) 100:1 mass-ratio chain stays stable over 120 steps */
            CPhysicsArticulation heavyChain;
            for ( Int32 i = 0; i < 5; ++i )
            {
                SPhysicsArticulationLinkDesc< Float32 > link;
                link.m_parentIndex = i - 1;
                link.m_mass = ( i == 4 ) ? 100.0f : 1.0f;
                link.m_centerOfMass = MATH::CTVector3D< Float32 >( 0.0f, -0.5f, 0.0f );
                link.m_inertiaAtCom = MATH::CTMatrix3D< Float32 >::Identity() * ( ( i == 4 ) ? 10.0f : 0.1f );
                link.m_joint.m_type = ARTICULATIONJOINT_REVOLUTE;
                link.m_joint.m_axis = MATH::CTVector3D< Float32 >( 0.0f, 0.0f, 1.0f );
                link.m_joint.m_parentOffset = ( i == 0 )
                    ? MATH::CTVector3D< Float32 >()
                    : MATH::CTVector3D< Float32 >( 0.0f, -1.0f, 0.0f );
                link.m_joint.m_friction[ 0 ] = 0.05f;
                heavyChain.AddLink( link );
            }
            heavyChain.SetJointPosition( 0U, 0.6f, 0U );
            for ( UInt32 step = 0; step < 120U; ++step )
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == heavyChain.Step( 1.0f / 120.0f, grav ) );
            for ( UInt32 i = 0; i < 5U; ++i )
                GUCEF_TESTFW_ASSERT_TRUE( CArticulationTestHelper::IsFiniteF32( heavyChain.GetJointVelocity( i, 0U ) ) );

            /* 4) Q32.32 fixed-point articulation determinism */
            const UInt64 h1 = CArticulationTestHelper::RunFixedArticulationHash();
            const UInt64 h2 = CArticulationTestHelper::RunFixedArticulationHash();
            GUCEF_TESTFW_ASSERT_TRUE( h1 == h2 );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ExtendedMechanicalJoints" )
    {
        try
        {
            CPhysicsWorldSettings settings;
            settings.SetGravity( MATH::CTVector3D< Float32 >( 0.0f, 0.0f, 0.0f ) );
            settings.SetEnableSleep( false );
            settings.SetSubStepCount( 4U );
            CPhysicsWorld world( settings );

            // GUCEF_ALLOC_JUSTIFIED: shared shape owned by CTSharedPtr
            TPhysicsShapePtr boxShape( GUCEF_NEW CPhysicsBoxShape( MATH::CTVector3D< Float32 >( 0.5f, 0.5f, 0.5f ) ) );

            /* 1) Gear joint: wA + 2 * wB == 0 */
            CPhysicsBody gearA, gearB;
            CPhysicsBodyDesc bdGearA( PHYSICSBODYTYPE_DYNAMIC );
            bdGearA.AddCollider( CPhysicsColliderDesc( boxShape ) );
            bdGearA.m_initialTransform.position = MATH::CTVector3D< Float32 >( 0.0f, 0.0f, 0.0f );
            world.AddBody( gearA, bdGearA );

            CPhysicsBodyDesc bdGearB( PHYSICSBODYTYPE_DYNAMIC );
            bdGearB.AddCollider( CPhysicsColliderDesc( boxShape ) );
            bdGearB.m_initialTransform.position = MATH::CTVector3D< Float32 >( 3.0f, 0.0f, 0.0f );
            world.AddBody( gearB, bdGearB );

            CTGearJointDesc< Float32 > gd;
            gd.m_bodyIdA = gearA.GetId();
            gd.m_bodyIdB = gearB.GetId();
            gd.m_axisA = MATH::CTVector3D< Float32 >( 0.0f, 0.0f, 1.0f );
            gd.m_axisB = MATH::CTVector3D< Float32 >( 0.0f, 0.0f, 1.0f );
            gd.m_ratio = 2.0f;
            gd.m_collideConnected = false;
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddJoint( gd ) );

            gearA.SetAngularVelocity( MATH::CTVector3D< Float32 >( 0.0f, 0.0f, 6.0f ) );
            for ( UInt32 s = 0; s < 10U; ++s )
                world.Step( 1.0f / 60.0f );
            const Float32 wGA = gearA.GetAngularVelocity().z;
            const Float32 wGB = gearB.GetAngularVelocity().z;
            GUCEF_TESTFW_ASSERT_TRUE( fabsf( wGA ) > 0.1f );
            GUCEF_TESTFW_ASSERT_TRUE( fabsf( wGA + 2.0f * wGB ) / fabsf( wGA ) < 0.01f );

            /* 2) Pulley joint: lenA + lenB <= maxLength */
            CPhysicsBody pulA, pulB;
            CPhysicsBodyDesc bdPulA( PHYSICSBODYTYPE_DYNAMIC );
            bdPulA.AddCollider( CPhysicsColliderDesc( boxShape ) );
            bdPulA.m_initialTransform.position = MATH::CTVector3D< Float32 >( 10.0f, 2.0f, 0.0f );
            world.AddBody( pulA, bdPulA );

            CPhysicsBodyDesc bdPulB( PHYSICSBODYTYPE_DYNAMIC );
            bdPulB.AddCollider( CPhysicsColliderDesc( boxShape ) );
            bdPulB.m_initialTransform.position = MATH::CTVector3D< Float32 >( 14.0f, 2.0f, 0.0f );
            world.AddBody( pulB, bdPulB );

            CTPulleyJointDesc< Float32 > pd;
            pd.m_bodyIdA = pulA.GetId();
            pd.m_bodyIdB = pulB.GetId();
            pd.m_groundAnchorA = MATH::CTVector3D< Float32 >( 10.0f, 5.0f, 0.0f );
            pd.m_groundAnchorB = MATH::CTVector3D< Float32 >( 14.0f, 5.0f, 0.0f );
            pd.m_ratio = 1.0f;
            pd.m_maxLength = 6.0f;
            pd.m_isSlackAllowed = true;
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddJoint( pd ) );

            pulA.SetLinearVelocity( MATH::CTVector3D< Float32 >( 0.0f, -4.0f, 0.0f ) );
            for ( UInt32 s = 0; s < 30U; ++s )
                world.Step( 1.0f / 60.0f );
            const Float32 lenA = ( pulA.GetTransform().position - pd.m_groundAnchorA ).GetLength();
            const Float32 lenB = ( pulB.GetTransform().position - pd.m_groundAnchorB ).GetLength();
            GUCEF_TESTFW_ASSERT_TRUE( ( lenA + lenB ) <= pd.m_maxLength + 0.05f );

            /* 3) Rack-and-pinion: w_pinion - 0.5 * v_rack == 0 */
            CPhysicsBody pinion, rack;
            CPhysicsBodyDesc bdPin( PHYSICSBODYTYPE_DYNAMIC );
            bdPin.AddCollider( CPhysicsColliderDesc( boxShape ) );
            bdPin.m_initialTransform.position = MATH::CTVector3D< Float32 >( 20.0f, 0.0f, 0.0f );
            world.AddBody( pinion, bdPin );

            CPhysicsBodyDesc bdRack( PHYSICSBODYTYPE_DYNAMIC );
            bdRack.AddCollider( CPhysicsColliderDesc( boxShape ) );
            bdRack.m_initialTransform.position = MATH::CTVector3D< Float32 >( 20.0f, -2.0f, 0.0f );
            world.AddBody( rack, bdRack );

            CTRackAndPinionJointDesc< Float32 > rd;
            rd.m_bodyIdA = pinion.GetId();
            rd.m_bodyIdB = rack.GetId();
            rd.m_pinionAxis = MATH::CTVector3D< Float32 >( 0.0f, 0.0f, 1.0f );
            rd.m_rackAxis = MATH::CTVector3D< Float32 >( 1.0f, 0.0f, 0.0f );
            rd.m_ratio = 0.5f;
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddJoint( rd ) );

            pinion.SetAngularVelocity( MATH::CTVector3D< Float32 >( 0.0f, 0.0f, 4.0f ) );
            for ( UInt32 s = 0; s < 10U; ++s )
                world.Step( 1.0f / 60.0f );
            const Float32 wP = pinion.GetAngularVelocity().z;
            const Float32 vR = rack.GetLinearVelocity().x;
            GUCEF_TESTFW_ASSERT_TRUE( fabsf( wP ) > 0.1f );
            GUCEF_TESTFW_ASSERT_TRUE( fabsf( wP - 0.5f * vR ) / fabsf( wP ) < 0.01f );

            /* 4) Spline path joint with motor & followTangent */
            CPhysicsBody railAnchor, cart;
            CPhysicsBodyDesc bdRail( PHYSICSBODYTYPE_STATIC );
            bdRail.AddCollider( CPhysicsColliderDesc( boxShape ) );
            bdRail.m_initialTransform.position = MATH::CTVector3D< Float32 >( 40.0f, 0.0f, 0.0f );
            world.AddBody( railAnchor, bdRail );

            CPhysicsBodyDesc bdCart( PHYSICSBODYTYPE_DYNAMIC );
            bdCart.AddCollider( CPhysicsColliderDesc( boxShape ) );
            bdCart.m_initialTransform.position = MATH::CTVector3D< Float32 >( 40.0f, 0.0f, 0.0f );
            world.AddBody( cart, bdCart );

            CTSplinePathJointDesc< Float32 > sd;
            sd.m_bodyIdA = railAnchor.GetId();
            sd.m_bodyIdB = cart.GetId();
            sd.m_controlPoints.push_back( MATH::CTVector3D< Float32 >( 0.0f, 0.0f, 0.0f ) );
            sd.m_controlPoints.push_back( MATH::CTVector3D< Float32 >( 5.0f, 0.0f, 0.0f ) );
            sd.m_controlPoints.push_back( MATH::CTVector3D< Float32 >( 10.0f, 0.0f, 0.0f ) );
            sd.m_followTangent = true;
            sd.m_motor.m_mode = PHYSICSJOINTMOTOR_VELOCITY;
            sd.m_motor.m_targetVelocity = 2.0f;
            sd.m_motor.m_maxForce = 10000.0f;
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddJoint( sd ) );

            cart.SetLinearVelocity( MATH::CTVector3D< Float32 >( 0.0f, 1.0f, 0.0f ) );
            for ( UInt32 s = 0; s < 30U; ++s )
                world.Step( 1.0f / 60.0f );
            const MATH::CTVector3D< Float32 > cartLocal = cart.GetTransform().position - railAnchor.GetTransform().position;
            GUCEF_TESTFW_ASSERT_TRUE( cartLocal.x > 0.2f );
            GUCEF_TESTFW_ASSERT_TRUE( fabsf( cartLocal.y ) < 0.05f );
            GUCEF_TESTFW_ASSERT_TRUE( fabsf( cartLocal.z ) < 0.05f );
            const MATH::CTVector3D< Float32 > cartX = cart.GetTransform().rotation.Rotate( MATH::CTVector3D< Float32 >( 1.0f, 0.0f, 0.0f ) );
            GUCEF_TESTFW_ASSERT_TRUE( cartX.x > 0.98f );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ActiveRagdollAndPoseMatching" )
    {
        try
        {
            const MATH::CTVector3D< Float32 > grav( 0.0f, -9.81f, 0.0f );
            CPhysicsArticulation art;
            SPhysicsArticulationLinkDesc< Float32 > link0;
            link0.m_parentIndex = -1;
            link0.m_mass = 1.0f;
            link0.m_centerOfMass = MATH::CTVector3D< Float32 >( 0.0f, -0.5f, 0.0f );
            link0.m_inertiaAtCom = MATH::CTMatrix3D< Float32 >::Identity() * 0.1f;
            link0.m_joint.m_type = ARTICULATIONJOINT_REVOLUTE;
            link0.m_joint.m_axis = MATH::CTVector3D< Float32 >( 0.0f, 0.0f, 1.0f );
            art.AddLink( link0 );

            CPhysicsActiveRagdoll ragdoll;
            ragdoll.BindArticulation( &art );

            SPhysicsJointDriveParams< Float32 > drive;
            drive.m_angularStiffness = 250.0f;
            drive.m_angularDamping = 25.0f;
            drive.m_maxTorque = 500.0f;
            ragdoll.AddArticulationBone( 0U, 0U, drive );

            CTPhysicsPoseAdapter< Float32 > pose;
            pose.Resize( 1U );
            const Float32 targetAngle = 0.7f;
            const MATH::CTQuaternion< Float32 > qTarget = MATH::CTQuaternion< Float32 >::FromAxisAngle(
                MATH::CTDirectionVector3D< Float32 >::FromNormalized( MATH::CTVector3D< Float32 >( 0.0f, 0.0f, 1.0f ) ),
                MATH::CTRadian< Float32 >( targetAngle ) );
            pose.SetBoneTarget( 0U, MATH::CTVector3D< Float32 >(), qTarget, 1.0f );

            const Float32 dt = 1.0f / 120.0f;
            for ( UInt32 step = 0; step < 180U; ++step )
            {
                ragdoll.Update( pose, dt, grav );
                art.Step( dt, grav );
            }
            const Float32 trackedAngle = art.GetJointPosition( 0U, 0U );
            GUCEF_TESTFW_ASSERT_TRUE( fabsf( trackedAngle - targetAngle ) < 0.08f );

            /* Hit-reaction weakens stiffness transiently then recovers to 1.0 */
            ragdoll.ApplyHitReaction( 0U, 0.2f, 0.5f );
            GUCEF_TESTFW_ASSERT_TRUE( fabsf( ragdoll.GetBoneStiffnessScale( 0U ) - 0.2f ) < 1e-4f );
            for ( UInt32 step = 0; step < 70U; ++step )
                ragdoll.Update( pose, dt, grav );
            GUCEF_TESTFW_ASSERT_TRUE( ragdoll.GetBoneStiffnessScale( 0U ) > 0.99f );

            /* Blend weight 0 drops passively under gravity toward vertical (0 rad) */
            ragdoll.SetGlobalBlendWeight( 0.0f );
            for ( UInt32 step = 0; step < 120U; ++step )
            {
                ragdoll.Update( pose, dt, grav );
                art.Step( dt, grav );
            }
            GUCEF_TESTFW_ASSERT_TRUE( fabsf( art.GetJointPosition( 0U, 0U ) - targetAngle ) > 0.1f );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    }
    GUCEF_TESTFW_TESTCASE_END
}
