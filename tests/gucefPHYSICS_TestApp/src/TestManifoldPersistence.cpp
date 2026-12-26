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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_PHYSICS_H
#include "gucefPHYSICS.h"
#define GUCEF_PHYSICS_H
#endif /* GUCEF_PHYSICS_H ? */

#include "TestManifoldPersistence.h"

using namespace GUCEF;
using namespace GUCEF::PHYSICS;

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformManifoldPersistenceTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefPHYSICS - ManifoldPersistence" );

    GUCEF_TESTFW_TESTCASE( "Resting box on box keeps 4 points, persistent feature IDs and cached impulses over 100 steps" )
        try
        {
            CPhysicsWorldSettings settings;
            settings.SetGravity( MATH::CTVector3D< Float32 >( 0.0f, 0.0f, 0.0f ) );
            settings.SetSpeculativeDistance( 0.05f );
            CPhysicsWorld world( settings );

            // GUCEF_ALLOC_JUSTIFIED: shared box shapes owned by CTSharedPtr
            TPhysicsShapePtr floorBox( GUCEF_NEW CTPhysicsBoxShape< Float32 >( MATH::CTVector3D< Float32 >( 1.0f, 0.5f, 1.0f ) ) );
            // GUCEF_ALLOC_JUSTIFIED: shared box shapes owned by CTSharedPtr
            TPhysicsShapePtr topBox( GUCEF_NEW CTPhysicsBoxShape< Float32 >( MATH::CTVector3D< Float32 >( 0.5f, 0.5f, 0.5f ) ) );
            CPhysicsColliderDesc floorCol( floorBox );
            CPhysicsColliderDesc topCol( topBox );

            CPhysicsBody floorBody;
            CPhysicsBodyDesc floorDesc( PHYSICSBODYTYPE_STATIC );
            floorDesc.AddCollider( floorCol );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( floorBody, floorDesc ) );

            CPhysicsBody topBody;
            CPhysicsBodyDesc topDesc( PHYSICSBODYTYPE_DYNAMIC );
            topDesc.m_initialTransform.position = MATH::CTVector3D< Float32 >( 0.0f, 0.99f, 0.0f );
            topDesc.AddCollider( topCol );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( topBody, topDesc ) );

            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.Step( 0.0f ) );
            GUCEF_TESTFW_ASSERT_TRUE( world.GetContactCache().GetContactCount() == 1U );

            CContactCache::SContactRecord& rec = world.GetContactCacheMutable().GetContacts()[ 0 ];
            GUCEF_TESTFW_ASSERT_TRUE( rec.isTouching );
            GUCEF_TESTFW_ASSERT_TRUE( rec.manifold.GetPointCount() == 4U );

            UInt32 initialFeatures[ 4 ];
            for ( UInt32 i = 0; i < 4U; ++i )
            {
                initialFeatures[ i ] = rec.manifold.m_points[ i ].featureId;
                GUCEF_TESTFW_ASSERT_TRUE( 0U != initialFeatures[ i ] );
                rec.manifold.m_points[ i ].normalImpulse = 1.5f + static_cast< Float32 >( i );
                rec.manifold.m_points[ i ].tangentImpulse1 = 0.25f;
                rec.manifold.m_points[ i ].tangentImpulse2 = -0.5f;
                rec.manifold.m_points[ i ].rollingImpulse = 0.125f;
            }

            /* 100 resting steps with tiny lateral micro-slides keep all 4 featureIds & impulses */
            for ( UInt32 step = 0; step < 100U; ++step )
            {
                const Float32 slide = ( 0 == ( step & 1U ) ) ? 0.002f : -0.002f;
                topBody.SetTransform( MATH::CTTransform3D< Float32 >(
                    MATH::CTVector3D< Float32 >( slide, 0.99f, 0.0f ),
                    MATH::CTQuaternion< Float32 >::Identity(),
                    MATH::CTVector3D< Float32 >::One() ) );
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.Step( 0.0f ) );
                GUCEF_TESTFW_ASSERT_TRUE( world.GetContactCache().GetContactCount() == 1U );

                const CContactCache::SContactRecord& cur = world.GetContactCache().GetContacts()[ 0 ];
                GUCEF_TESTFW_ASSERT_TRUE( cur.manifold.GetPointCount() == 4U );
                bool seenInitial[ 4 ] = { false, false, false, false };
                for ( UInt32 i = 0; i < 4U; ++i )
                {
                    GUCEF_TESTFW_ASSERT_TRUE( cur.manifold.m_points[ i ].persisted );
                    Int32 matchedSlot = -1;
                    for ( UInt32 j = 0; j < 4U; ++j )
                    {
                        if ( !seenInitial[ j ] && cur.manifold.m_points[ i ].featureId == initialFeatures[ j ] )
                        {
                            seenInitial[ j ] = true;
                            matchedSlot = static_cast< Int32 >( j );
                            break;
                        }
                    }
                    GUCEF_TESTFW_ASSERT_TRUE( matchedSlot >= 0 );
                    if ( matchedSlot >= 0 )
                    {
                        GUCEF_TESTFW_ASSERT_TRUE( cur.manifold.m_points[ i ].normalImpulse == 1.5f + static_cast< Float32 >( matchedSlot ) );
                        GUCEF_TESTFW_ASSERT_TRUE( cur.manifold.m_points[ i ].tangentImpulse1 == 0.25f );
                        GUCEF_TESTFW_ASSERT_TRUE( cur.manifold.m_points[ i ].tangentImpulse2 == -0.5f );
                        GUCEF_TESTFW_ASSERT_TRUE( cur.manifold.m_points[ i ].rollingImpulse == 0.125f );
                    }
                }
            }
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Speculative contacts kept within speculativeDistance and dropped beyond it" )
        try
        {
            CPhysicsWorldSettings settings;
            settings.SetGravity( MATH::CTVector3D< Float32 >( 0.0f, 0.0f, 0.0f ) );
            settings.SetSpeculativeDistance( 0.1f );
            CPhysicsWorld world( settings );

            // GUCEF_ALLOC_JUSTIFIED: shared sphere shape owned by CTSharedPtr
            TPhysicsShapePtr sphere( GUCEF_NEW CTPhysicsSphereShape< Float32 >( 0.5f ) );
            CPhysicsColliderDesc col( sphere );

            CPhysicsBody bodyA;
            CPhysicsBodyDesc descA( PHYSICSBODYTYPE_STATIC );
            descA.AddCollider( col );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( bodyA, descA ) );

            CPhysicsBody bodyB;
            CPhysicsBodyDesc descB( PHYSICSBODYTYPE_DYNAMIC );
            descB.m_initialTransform.position = MATH::CTVector3D< Float32 >( 0.0f, 1.05f, 0.0f ); /* gap = 0.05 < 0.1 */
            descB.AddCollider( col );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.AddBody( bodyB, descB ) );

            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.Step( 0.0f ) );
            GUCEF_TESTFW_ASSERT_TRUE( world.GetContactCache().GetContactCount() == 1U );
            const CContactCache::SContactRecord& spec = world.GetContactCache().GetContacts()[ 0 ];
            GUCEF_TESTFW_ASSERT_FALSE( spec.isTouching );
            GUCEF_TESTFW_ASSERT_TRUE( spec.manifold.GetPointCount() == 1U );
            GUCEF_TESTFW_ASSERT_TRUE( spec.manifold.m_points[ 0 ].separation > 0.04f && spec.manifold.m_points[ 0 ].separation < 0.06f );

            /* Move beyond speculativeDistance: gap = 0.15 > 0.1 */
            bodyB.SetTransform( MATH::CTTransform3D< Float32 >(
                MATH::CTVector3D< Float32 >( 0.0f, 1.15f, 0.0f ),
                MATH::CTQuaternion< Float32 >::Identity(),
                MATH::CTVector3D< Float32 >::One() ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == world.Step( 0.0f ) );
            if ( world.GetContactCache().GetContactCount() > 0U )
            {
                const CContactCache::SContactRecord& farRec = world.GetContactCache().GetContacts()[ 0 ];
                GUCEF_TESTFW_ASSERT_FALSE( farRec.isTouching );
                GUCEF_TESTFW_ASSERT_TRUE( farRec.manifold.GetPointCount() == 0U );
            }
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Binary WriteState/ReadState preserves active contacts and produces exact hash continuation" )
        try
        {
            CPhysicsWorldSettings settings;
            settings.SetGravity( MATH::CTVector3D< Float32 >( 0.0f, -1.0f, 0.0f ) );
            CPhysicsWorld worldA( settings );
            CPhysicsWorld worldB( settings );

            // GUCEF_ALLOC_JUSTIFIED: shared box shape owned by CTSharedPtr
            TPhysicsShapePtr box( GUCEF_NEW CTPhysicsBoxShape< Float32 >( MATH::CTVector3D< Float32 >( 0.5f, 0.5f, 0.5f ) ) );
            CPhysicsColliderDesc col( box );

            CPhysicsBody a1, a2, b1, b2;
            CPhysicsBodyDesc d1( PHYSICSBODYTYPE_STATIC ); d1.AddCollider( col );
            CPhysicsBodyDesc d2( PHYSICSBODYTYPE_DYNAMIC ); d2.m_initialTransform.position = MATH::CTVector3D< Float32 >( 0.0f, 0.99f, 0.0f ); d2.AddCollider( col );

            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == worldA.AddBody( a1, d1 ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == worldA.AddBody( a2, d2 ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == worldB.AddBody( b1, d1 ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == worldB.AddBody( b2, d2 ) );

            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == worldA.Step( 1.0f / 60.0f ) );
            GUCEF_TESTFW_ASSERT_TRUE( worldA.GetContactCache().GetTouchingCount() == 1U );

            /* Seed impulse on contact point to confirm warm-start state survives round-trip */
            worldA.GetContactCacheMutable().GetContacts()[ 0 ].manifold.m_points[ 0 ].normalImpulse = 4.25f;

            CORE::CDynamicBuffer snapshot;
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == worldA.WriteState( snapshot ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == worldB.ReadState( snapshot ) );
            GUCEF_TESTFW_ASSERT_TRUE( worldA.ComputeStateHash() == worldB.ComputeStateHash() );
            GUCEF_TESTFW_ASSERT_TRUE( worldB.GetContactCache().GetTouchingCount() == 1U );
            GUCEF_TESTFW_ASSERT_TRUE( worldB.GetContactCache().GetContacts()[ 0 ].manifold.m_points[ 0 ].normalImpulse == 4.25f );

            for ( UInt32 i = 0; i < 5U; ++i )
            {
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == worldA.Step( 1.0f / 60.0f ) );
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == worldB.Step( 1.0f / 60.0f ) );
                GUCEF_TESTFW_ASSERT_TRUE( worldA.ComputeStateHash() == worldB.ComputeStateHash() );
            }
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
