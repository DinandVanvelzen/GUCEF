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

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_PHYSICS_H
#include "gucefPHYSICS.h"
#define GUCEF_PHYSICS_H
#endif /* GUCEF_PHYSICS_H ? */

#include "TestBodies.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformBodiesTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefPHYSICS - Bodies" );

    GUCEF_TESTFW_TESTCASE( "Lifecycle, LIFO generation-checked ID reuse and destructor auto-removal" )
        try
        {
            PHYSICS::CPhysicsWorld world;
            PHYSICS::CPhysicsBodyDesc desc( PHYSICS::PHYSICSBODYTYPE_DYNAMIC );

            PHYSICS::CPhysicsBody b0;
            PHYSICS::CPhysicsBody b1;
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == world.AddBody( b0, desc ) );
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == world.AddBody( b1, desc ) );
            const PHYSICS::SPhysicsObjectId id0 = b0.GetId();
            const PHYSICS::SPhysicsObjectId id1 = b1.GetId();
            ASSERT_TRUE( world.GetBodyCount() == 2 );
            ASSERT_TRUE( world.FindBody( id0 ) == &b0 );
            ASSERT_TRUE( world.FindBody( id1 ) == &b1 );

            /* Adding an already-attached body is refused */
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_ALREADY_EXISTS == world.AddBody( b0, desc ) );

            /* Remove b0, then re-add b2: LIFO reuses id0.index with incremented generation */
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == world.RemoveBody( b0 ) );
            ASSERT_FALSE( b0.IsInWorld() );
            ASSERT_TRUE( GUCEF_NULL == world.FindBody( id0 ) );
            ASSERT_TRUE( world.GetBodyCount() == 1 );

            {
                PHYSICS::CPhysicsBody b2;
                ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == world.AddBody( b2, desc ) );
                const PHYSICS::SPhysicsObjectId id2 = b2.GetId();
                ASSERT_TRUE( id2.index == id0.index );
                ASSERT_TRUE( id2.generation > id0.generation );
                ASSERT_TRUE( GUCEF_NULL == world.FindBody( id0 ) ); /* stale id rejected */
                ASSERT_TRUE( world.FindBody( id2 ) == &b2 );
                ASSERT_TRUE( world.GetBodyCount() == 2 );
                /* b2 destructor auto-removes from world */
            }
            ASSERT_TRUE( world.GetBodyCount() == 1 );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Inline and overflow colliders, mass overrides and unsupported dynamic shapes" )
        try
        {
            PHYSICS::CPhysicsWorld world;

            PHYSICS::TPhysicsShapePtr sphere;
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == PHYSICS::CPhysicsShapeCooker::Cook(
                PHYSICS::CPhysicsShapeDesc::Sphere( 1.0f ), sphere ) );
            PHYSICS::TPhysicsShapePtr plane;
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == PHYSICS::CPhysicsShapeCooker::Cook(
                PHYSICS::CPhysicsShapeDesc::Plane( MATH::CTVector3D< Float32 >( 0.0f, 1.0f, 0.0f ), 0.0f ), plane ) );

            /* Plane on dynamic body must be refused */
            PHYSICS::CPhysicsBodyDesc badDynDesc( PHYSICS::PHYSICSBODYTYPE_DYNAMIC );
            badDynDesc.AddCollider( PHYSICS::CPhysicsColliderDesc( plane ) );
            PHYSICS::CPhysicsBody badDyn;
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_UNSUPPORTED_SHAPE_FOR_BODY_TYPE == world.AddBody( badDyn, badDynDesc ) );

            /* Plane on static body is accepted */
            PHYSICS::CPhysicsBodyDesc statDesc( PHYSICS::PHYSICSBODYTYPE_STATIC );
            statDesc.AddCollider( PHYSICS::CPhysicsColliderDesc( plane ) );
            PHYSICS::CPhysicsBody ground;
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == world.AddBody( ground, statDesc ) );

            /* Inline + 2 overflow colliders on dynamic body */
            PHYSICS::CPhysicsBodyDesc dynDesc( PHYSICS::PHYSICSBODYTYPE_DYNAMIC );
            PHYSICS::CPhysicsColliderDesc c0( sphere );
            c0.m_material.m_density = 2.0f;
            dynDesc.AddCollider( c0 );

            PHYSICS::CPhysicsBody body;
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == world.AddBody( body, dynDesc ) );
            ASSERT_TRUE( body.GetColliderCount() == 1 );
            const Float32 m1 = body.GetMassProperties().m_mass;
            ASSERT_TRUE( m1 > 0.0f );

            PHYSICS::SPhysicsObjectId c1Id;
            PHYSICS::SPhysicsObjectId c2Id;
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == body.AddCollider( c0, &c1Id ) );
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == body.AddCollider( c0, &c2Id ) );
            ASSERT_TRUE( body.GetColliderCount() == 3 );
            ASSERT_TRUE( world.GetColliderCount() == 4 ); /* 1 static + 3 dynamic */
            ASSERT_TRUE( MATH::CTNumericTraits< Float32 >::EqualsWithin( body.GetMassProperties().m_mass, m1 * 3.0f, 1e-3f, 1e-3f ) );

            /* Remove overflow collider c1 -> mass drops back to 2x */
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == body.RemoveCollider( c1Id ) );
            ASSERT_TRUE( body.GetColliderCount() == 2 );
            ASSERT_TRUE( MATH::CTNumericTraits< Float32 >::EqualsWithin( body.GetMassProperties().m_mass, m1 * 2.0f, 1e-3f, 1e-3f ) );

            /* Explicit mass override persists across collider updates */
            PHYSICS::CMassProperties overrideProps;
            overrideProps.SetUnitSphereFallback();
            overrideProps.m_mass = 42.0f;
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == body.SetMassProperties( overrideProps ) );
            ASSERT_TRUE( MATH::CTNumericTraits< Float32 >::EqualsWithin( body.GetMassProperties().m_mass, 42.0f, 1e-5f, 1e-5f ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "FixedCapacity refuses bodies beyond configured limit" )
        try
        {
            PHYSICS::CPhysicsWorldSettings settings;
            settings.SetBodyCapacity( 2 );
            settings.SetFixedCapacity( true );
            PHYSICS::CPhysicsWorld world( settings );

            PHYSICS::CPhysicsBodyDesc desc( PHYSICS::PHYSICSBODYTYPE_DYNAMIC );
            PHYSICS::CPhysicsBody b0, b1, b2;
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == world.AddBody( b0, desc ) );
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == world.AddBody( b1, desc ) );
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_CAPACITY_REACHED == world.AddBody( b2, desc ) );
            ASSERT_TRUE( world.GetBodyCount() == 2 );

            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == world.RemoveBody( b1 ) );
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == world.AddBody( b2, desc ) );
            ASSERT_TRUE( world.GetBodyCount() == 2 );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
