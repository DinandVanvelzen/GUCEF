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

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CTASK_H
#include "gucefCORE_CTask.h"
#define GUCEF_CORE_CTASK_H
#endif /* GUCEF_CORE_CTASK_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_PHYSICS_H
#include "gucefPHYSICS.h"
#define GUCEF_PHYSICS_H
#endif /* GUCEF_PHYSICS_H ? */

#include "TestShapeCooking.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformShapeCookingTests( void )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING ShapeCooking TESTS" );

    GUCEF_TESTFW_SUITE_SCOPE( "gucefPHYSICS - ShapeCooking" );

    GUCEF_TESTFW_TESTCASE( "Cook vs CookAsync produce identical shapes" )
        try
        {
            GUCEF::vector< MATH::CTPoint3D< Float64 > > pts;
            for ( UInt32 i = 0; i < 8; ++i )
            {
                pts.push_back( MATH::CTPoint3D< Float64 >(
                    0 != ( i & 1 ) ? 1.5 : -1.5,
                    0 != ( i & 2 ) ? 0.75 : -0.75,
                    0 != ( i & 4 ) ? 2.0 : -2.0 ) );
            }
            const PHYSICS::CPhysicsShapeDesc64 desc = PHYSICS::CPhysicsShapeDesc64::ConvexHullPoints( pts, 0.02 );

            PHYSICS::TPhysicsShape64Ptr syncShape;
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == PHYSICS::CPhysicsShapeCooker64::Cook( desc, syncShape ) );
            ASSERT_FALSE( syncShape.IsNULL() );

            CORE::CFutureResult future = PHYSICS::CPhysicsShapeCooker64::CookAsync( desc );
            future.Await( 10000 );
            ASSERT_TRUE( future.IsReady() );
            CORE::CTaskPtr task = future.GetResult();
            ASSERT_FALSE( task.IsNULL() );
            ASSERT_TRUE( CORE::TASKSTATUS_FINISHED == task->GetTaskStatus() );

            PHYSICS::TPhysicsShape64Ptr* asyncPtr = static_cast< PHYSICS::TPhysicsShape64Ptr* >( task->GetTaskData() );
            ASSERT_TRUE( GUCEF_NULL != asyncPtr && !asyncPtr->IsNULL() );
            const PHYSICS::TPhysicsShape64Ptr& asyncShape = *asyncPtr;

            ASSERT_TRUE( asyncShape->GetShapeType() == syncShape->GetShapeType() );
            ASSERT_TRUE( asyncShape->GetLocalBounds() == syncShape->GetLocalBounds() );
            ASSERT_TRUE( asyncShape->GetUnitMassProperties() == syncShape->GetUnitMassProperties() );
            ASSERT_TRUE( asyncShape->GetFlags() == syncShape->GetFlags() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "DataNode round-trip with and without cooked data and stale version re-cook" )
        try
        {
            PHYSICS::CPhysicsShapeDesc64 desc = PHYSICS::CPhysicsShapeDesc64::Cone( 1.0, 3.0 );
            PHYSICS::TPhysicsShape64Ptr cooked;
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == PHYSICS::CPhysicsShapeCooker64::Cook( desc, cooked ) );
            desc.AttachCookedShape( cooked );

            /* Without cooked data */
            CORE::CDataNode nodeNoCooked;
            ASSERT_TRUE( desc.Serialize( nodeNoCooked, false ) );
            PHYSICS::CPhysicsShapeDesc64 loadedNoCooked;
            ASSERT_TRUE( loadedNoCooked.Deserialize( nodeNoCooked ) );
            ASSERT_FALSE( loadedNoCooked.HasCookedData() );
            ASSERT_TRUE( loadedNoCooked.GetCookedShape().IsNULL() );
            PHYSICS::TPhysicsShape64Ptr recookedFromDesc;
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == PHYSICS::CPhysicsShapeCooker64::Cook( loadedNoCooked, recookedFromDesc ) );
            ASSERT_TRUE( recookedFromDesc->GetUnitMassProperties() == cooked->GetUnitMassProperties() );

            /* With current cooked data: reuses cached cooked shape */
            CORE::CDataNode nodeWithCooked;
            ASSERT_TRUE( desc.Serialize( nodeWithCooked, true ) );
            PHYSICS::CPhysicsShapeDesc64 loadedWithCooked;
            ASSERT_TRUE( loadedWithCooked.Deserialize( nodeWithCooked ) );
            ASSERT_TRUE( loadedWithCooked.HasCookedData() );
            ASSERT_FALSE( loadedWithCooked.GetCookedShape().IsNULL() );
            PHYSICS::TPhysicsShape64Ptr reused;
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == PHYSICS::CPhysicsShapeCooker64::Cook( loadedWithCooked, reused ) );
            ASSERT_TRUE( reused.GetPointerAlways() == loadedWithCooked.GetCookedShape().GetPointerAlways() );

            /* Stale cooked version triggers re-cook */
            CORE::CDataNode* cookedChild = nodeWithCooked.FindChild( "cooked" );
            ASSERT_FALSE( GUCEF_NULL == cookedChild );
            ASSERT_TRUE( cookedChild->SetAttribute( CORE::CString( "cookedFormatVersion" ), static_cast< UInt32 >( 0 ) ) );
            PHYSICS::CPhysicsShapeDesc64 loadedStale;
            ASSERT_TRUE( loadedStale.Deserialize( nodeWithCooked ) );
            ASSERT_TRUE( loadedStale.HasCookedData() );
            ASSERT_TRUE( 0 == loadedStale.GetCookedFormatVersion() );
            ASSERT_TRUE( loadedStale.GetCookedShape().IsNULL() );

            PHYSICS::TPhysicsShape64Ptr recookedStale;
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == PHYSICS::CPhysicsShapeCooker64::Cook( loadedStale, recookedStale ) );
            ASSERT_FALSE( recookedStale.IsNULL() );
            ASSERT_TRUE( recookedStale->IsCookedDataCurrent() );
            ASSERT_TRUE( recookedStale->GetUnitMassProperties() == cooked->GetUnitMassProperties() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Non-uniform scale rejected on analytic shapes and baked on hulls and meshes" )
        try
        {
            const MATH::CTVector3D< Float64 > nonUniform( 2.0, 1.0, 3.0 );
            PHYSICS::TPhysicsShape64Ptr out;

            PHYSICS::CPhysicsShapeDesc64 sphereDesc = PHYSICS::CPhysicsShapeDesc64::Sphere( 1.0 );
            sphereDesc.SetScale( nonUniform );
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_INVALID_ARGUMENT == PHYSICS::CPhysicsShapeCooker64::Cook( sphereDesc, out ) );

            PHYSICS::CPhysicsShapeDesc64 boxDesc = PHYSICS::CPhysicsShapeDesc64::Box( MATH::CTVector3D< Float64 >( 1.0, 1.0, 1.0 ) );
            boxDesc.SetScale( nonUniform );
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_INVALID_ARGUMENT == PHYSICS::CPhysicsShapeCooker64::Cook( boxDesc, out ) );

            PHYSICS::CPhysicsShapeDesc64 capsuleDesc = PHYSICS::CPhysicsShapeDesc64::Capsule( 0.5, 1.0 );
            capsuleDesc.SetScale( nonUniform );
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_INVALID_ARGUMENT == PHYSICS::CPhysicsShapeCooker64::Cook( capsuleDesc, out ) );

            PHYSICS::CPhysicsShapeDesc64 cylDesc = PHYSICS::CPhysicsShapeDesc64::Cylinder( 0.5, 1.0 );
            cylDesc.SetScale( nonUniform );
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_INVALID_ARGUMENT == PHYSICS::CPhysicsShapeCooker64::Cook( cylDesc, out ) );

            PHYSICS::CPhysicsShapeDesc64 coneDesc = PHYSICS::CPhysicsShapeDesc64::Cone( 0.5, 1.0 );
            coneDesc.SetScale( nonUniform );
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_INVALID_ARGUMENT == PHYSICS::CPhysicsShapeCooker64::Cook( coneDesc, out ) );

            PHYSICS::CPhysicsShapeDesc64 planeDesc = PHYSICS::CPhysicsShapeDesc64::Plane( MATH::CTVector3D< Float64 >( 0.0, 1.0, 0.0 ), 0.0 );
            planeDesc.SetScale( nonUniform );
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_INVALID_ARGUMENT == PHYSICS::CPhysicsShapeCooker64::Cook( planeDesc, out ) );

            /* Baked onto convex hull: unit cube [-1,1]^3 (vol 8) scaled by (2, 1, 3) -> vol 48 */
            GUCEF::vector< MATH::CTPoint3D< Float64 > > pts;
            for ( UInt32 i = 0; i < 8; ++i )
            {
                pts.push_back( MATH::CTPoint3D< Float64 >(
                    0 != ( i & 1 ) ? 1.0 : -1.0,
                    0 != ( i & 2 ) ? 1.0 : -1.0,
                    0 != ( i & 4 ) ? 1.0 : -1.0 ) );
            }
            PHYSICS::CPhysicsShapeDesc64 hullDesc = PHYSICS::CPhysicsShapeDesc64::ConvexHullPoints( pts );
            hullDesc.SetScale( nonUniform );
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == PHYSICS::CPhysicsShapeCooker64::Cook( hullDesc, out ) );
            ASSERT_TRUE( MATH::CTNumericTraits< Float64 >::EqualsWithin( out->GetUnitMassProperties().m_mass, 48.0, 1e-10, 1e-10 ) );

            /* Baked onto mesh with mirroring scale (-2, 1, 3) flips winding cleanly */
            GUCEF::vector< MATH::CTPoint3D< Float64 > > meshVerts;
            meshVerts.push_back( MATH::CTPoint3D< Float64 >( 0.0, 0.0, 0.0 ) );
            meshVerts.push_back( MATH::CTPoint3D< Float64 >( 0.0, 0.0, 1.0 ) );
            meshVerts.push_back( MATH::CTPoint3D< Float64 >( 1.0, 0.0, 1.0 ) );
            GUCEF::vector< UInt32 > meshIdx;
            meshIdx.push_back( 0 ); meshIdx.push_back( 1 ); meshIdx.push_back( 2 );
            PHYSICS::CPhysicsShapeDesc64 meshDesc = PHYSICS::CPhysicsShapeDesc64::Mesh( meshVerts, meshIdx );
            meshDesc.SetScale( MATH::CTVector3D< Float64 >( -2.0, 1.0, 3.0 ) );
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == PHYSICS::CPhysicsShapeCooker64::Cook( meshDesc, out ) );
            ASSERT_TRUE( MATH::CTNumericTraits< Float64 >::EqualsWithin( out->GetLocalBounds().min.x, -2.0, 1e-12, 1e-12 ) );
            ASSERT_TRUE( MATH::CTNumericTraits< Float64 >::EqualsWithin( out->GetLocalBounds().max.z, 3.0, 1e-12, 1e-12 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Degenerate shape handling and fixed-point cooking" )
        try
        {
            PHYSICS::TPhysicsShape64Ptr out;

            /* Invalid negative radius rejected */
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_INVALID_ARGUMENT == PHYSICS::CPhysicsShapeCooker64::Cook( PHYSICS::CPhysicsShapeDesc64::Sphere( -1.0 ), out ) );

            /* Zero radius produces degenerate fallback with unit mass */
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == PHYSICS::CPhysicsShapeCooker64::Cook( PHYSICS::CPhysicsShapeDesc64::Sphere( 0.0 ), out ) );
            ASSERT_TRUE( out->IsDegenerateFallback() );
            ASSERT_TRUE( MATH::CTNumericTraits< Float64 >::EqualsWithin( out->GetUnitMassProperties().m_mass, 1.0, 1e-12, 1e-12 ) );

            /* Coplanar hull points produce degenerate fallback */
            GUCEF::vector< MATH::CTPoint3D< Float64 > > coplanar;
            coplanar.push_back( MATH::CTPoint3D< Float64 >( 0.0, 0.0, 0.0 ) );
            coplanar.push_back( MATH::CTPoint3D< Float64 >( 1.0, 0.0, 0.0 ) );
            coplanar.push_back( MATH::CTPoint3D< Float64 >( 1.0, 0.0, 1.0 ) );
            coplanar.push_back( MATH::CTPoint3D< Float64 >( 0.0, 0.0, 1.0 ) );
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == PHYSICS::CPhysicsShapeCooker64::Cook( PHYSICS::CPhysicsShapeDesc64::ConvexHullPoints( coplanar ), out ) );
            ASSERT_TRUE( out->IsDegenerateFallback() );
            ASSERT_TRUE( out->GetUnitMassProperties().IsValid() );

            /* Fixed-point Q32.32 cooking via CPhysicsShapeCookerFixed */
            PHYSICS::TPhysicsShapeFixedPtr fixedShape;
            const PHYSICS::CPhysicsShapeDescFixed fixedCone = PHYSICS::CPhysicsShapeDescFixed::Cone(
                MATH::TFixed32_32( 1 ),
                MATH::TFixed32_32( 4 ) );
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == PHYSICS::CPhysicsShapeCookerFixed::Cook( fixedCone, fixedShape ) );
            ASSERT_FALSE( fixedShape.IsNULL() );
            ASSERT_TRUE( fixedShape->GetUnitMassProperties().m_centreOfMass.y == MATH::TFixed32_32( -1 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
