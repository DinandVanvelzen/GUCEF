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

#ifndef GUCEF_CORE_CDATANODESERIALIZABLESETTINGS_H
#include "gucefCORE_CDataNodeSerializableSettings.h"
#define GUCEF_CORE_CDATANODESERIALIZABLESETTINGS_H
#endif /* GUCEF_CORE_CDATANODESERIALIZABLESETTINGS_H ? */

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

#include "TestPhysicsShapes.h"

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
PerformPhysicsShapesTests( void )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING PhysicsShapes TESTS" );

    GUCEF_TESTFW_SUITE_SCOPE( "gucefPHYSICS - PhysicsShapes" );

    GUCEF_TESTFW_TESTCASE( "Material defaults, combine rule precedence and round-trip" )
        try
        {
            PHYSICS::CPhysicsMaterial64 a;
            PHYSICS::CPhysicsMaterial64 b;
            ASSERT_TRUE( MATH::CTNumericTraits< Float64 >::EqualsWithin( a.m_friction, 0.6, 1e-12, 1e-12 ) );
            ASSERT_TRUE( MATH::CTNumericTraits< Float64 >::EqualsWithin( a.m_restitution, 0.0, 1e-12, 1e-12 ) );
            ASSERT_TRUE( MATH::CTNumericTraits< Float64 >::EqualsWithin( a.m_rollingResistance, 0.0, 1e-12, 1e-12 ) );
            ASSERT_TRUE( MATH::CTNumericTraits< Float64 >::EqualsWithin( a.m_density, 1000.0, 1e-12, 1e-12 ) );
            ASSERT_TRUE( PHYSICS::PHYSICSCOMBINE_GEOMETRIC_MEAN == a.m_frictionCombine );
            ASSERT_TRUE( PHYSICS::PHYSICSCOMBINE_MAXIMUM == a.m_restitutionCombine );

            /* Precedence: MAX > MULTIPLY > MIN > AVERAGE > GEOMETRIC_MEAN */
            ASSERT_TRUE( PHYSICS::PHYSICSCOMBINE_MAXIMUM == PHYSICS::CPhysicsMaterial64::ResolveCombineRule( PHYSICS::PHYSICSCOMBINE_GEOMETRIC_MEAN, PHYSICS::PHYSICSCOMBINE_MAXIMUM ) );
            ASSERT_TRUE( PHYSICS::PHYSICSCOMBINE_MULTIPLY == PHYSICS::CPhysicsMaterial64::ResolveCombineRule( PHYSICS::PHYSICSCOMBINE_MULTIPLY, PHYSICS::PHYSICSCOMBINE_MINIMUM ) );
            ASSERT_TRUE( PHYSICS::PHYSICSCOMBINE_MINIMUM == PHYSICS::CPhysicsMaterial64::ResolveCombineRule( PHYSICS::PHYSICSCOMBINE_AVERAGE, PHYSICS::PHYSICSCOMBINE_MINIMUM ) );
            ASSERT_TRUE( PHYSICS::PHYSICSCOMBINE_AVERAGE == PHYSICS::CPhysicsMaterial64::ResolveCombineRule( PHYSICS::PHYSICSCOMBINE_AVERAGE, PHYSICS::PHYSICSCOMBINE_GEOMETRIC_MEAN ) );

            a.m_friction = 0.25;
            b.m_friction = 1.0;
            a.m_frictionCombine = PHYSICS::PHYSICSCOMBINE_GEOMETRIC_MEAN;
            b.m_frictionCombine = PHYSICS::PHYSICSCOMBINE_GEOMETRIC_MEAN;
            ASSERT_TRUE( MATH::CTNumericTraits< Float64 >::EqualsWithin( PHYSICS::CPhysicsMaterial64::CombineFriction( a, b ), 0.5, 1e-12, 1e-12 ) );

            b.m_frictionCombine = PHYSICS::PHYSICSCOMBINE_MAXIMUM;
            ASSERT_TRUE( MATH::CTNumericTraits< Float64 >::EqualsWithin( PHYSICS::CPhysicsMaterial64::CombineFriction( a, b ), 1.0, 1e-12, 1e-12 ) );

            a.m_restitution = 0.2;
            b.m_restitution = 0.8;
            a.m_restitutionCombine = PHYSICS::PHYSICSCOMBINE_MINIMUM;
            b.m_restitutionCombine = PHYSICS::PHYSICSCOMBINE_AVERAGE;
            ASSERT_TRUE( MATH::CTNumericTraits< Float64 >::EqualsWithin( PHYSICS::CPhysicsMaterial64::CombineRestitution( a, b ), 0.2, 1e-12, 1e-12 ) );

            /* Fixed-point material DataNode round-trip */
            PHYSICS::CPhysicsMaterialFixed mf;
            mf.m_friction = PHYSICS::CTPhysicsKindTraits< MATH::TFixed32_32 >::FromFloat64( 0.42 );
            mf.m_restitution = PHYSICS::CTPhysicsKindTraits< MATH::TFixed32_32 >::FromFloat64( 0.75 );
            mf.m_userMaterialId = 42;
            mf.m_frictionCombine = PHYSICS::PHYSICSCOMBINE_MULTIPLY;
            CORE::CDataNode node;
            ASSERT_TRUE( mf.Serialize( node ) );
            PHYSICS::CPhysicsMaterialFixed mfLoaded;
            ASSERT_TRUE( mfLoaded.Deserialize( node ) );
            ASSERT_TRUE( mf == mfLoaded );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "All 10 shape types bounds, mass and DataNode round-trip" )
        try
        {
            CORE::CDataNodeSerializableSettings settings;

            GUCEF::vector< PHYSICS::TPhysicsShapePtr > shapes;

            PHYSICS::TPhysicsShapePtr s;
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == PHYSICS::CPhysicsShapeCooker::Cook( PHYSICS::CPhysicsShapeDesc::Sphere( 1.5f ), s ) );
            ASSERT_TRUE( s->GetShapeType() == PHYSICS::PHYSICSSHAPE_SPHERE && s->IsConvex() && s->SupportsDynamicBody() && s->IsCookedDataCurrent() );
            shapes.push_back( s );

            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == PHYSICS::CPhysicsShapeCooker::Cook( PHYSICS::CPhysicsShapeDesc::Capsule( 0.5f, 1.0f ), s ) );
            ASSERT_TRUE( s->GetShapeType() == PHYSICS::PHYSICSSHAPE_CAPSULE && s->IsConvex() && s->SupportsDynamicBody() );
            shapes.push_back( s );

            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == PHYSICS::CPhysicsShapeCooker::Cook( PHYSICS::CPhysicsShapeDesc::Box( MATH::CTVector3D< Float32 >( 1.0f, 2.0f, 3.0f ), 0.05f ), s ) );
            ASSERT_TRUE( s->GetShapeType() == PHYSICS::PHYSICSSHAPE_BOX && s->IsConvex() && s->SupportsDynamicBody() );
            shapes.push_back( s );

            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == PHYSICS::CPhysicsShapeCooker::Cook( PHYSICS::CPhysicsShapeDesc::Cylinder( 0.75f, 1.5f ), s ) );
            ASSERT_TRUE( s->GetShapeType() == PHYSICS::PHYSICSSHAPE_CYLINDER && s->IsConvex() && s->SupportsDynamicBody() );
            shapes.push_back( s );

            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == PHYSICS::CPhysicsShapeCooker::Cook( PHYSICS::CPhysicsShapeDesc::Cone( 1.0f, 2.0f ), s ) );
            ASSERT_TRUE( s->GetShapeType() == PHYSICS::PHYSICSSHAPE_CONE && s->IsConvex() && s->SupportsDynamicBody() );
            ASSERT_TRUE( MATH::CTNumericTraits< Float32 >::EqualsWithin( s->GetUnitMassProperties().m_centreOfMass.y, -0.5f, 1e-5f, 1e-5f ) );
            shapes.push_back( s );

            /* Convex hull (cube points) */
            GUCEF::vector< MATH::CTPoint3D< Float32 > > hullPts;
            for ( UInt32 i = 0; i < 8; ++i )
            {
                hullPts.push_back( MATH::CTPoint3D< Float32 >(
                    0 != ( i & 1 ) ? 1.0f : -1.0f,
                    0 != ( i & 2 ) ? 1.0f : -1.0f,
                    0 != ( i & 4 ) ? 1.0f : -1.0f ) );
            }
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == PHYSICS::CPhysicsShapeCooker::Cook( PHYSICS::CPhysicsShapeDesc::ConvexHullPoints( hullPts ), s ) );
            ASSERT_TRUE( s->GetShapeType() == PHYSICS::PHYSICSSHAPE_CONVEX_HULL && s->IsConvex() && s->SupportsDynamicBody() );
            shapes.push_back( s );

            /* Mesh (flat 2-triangle quad) */
            GUCEF::vector< MATH::CTPoint3D< Float32 > > meshVerts;
            meshVerts.push_back( MATH::CTPoint3D< Float32 >( 0.0f, 0.0f, 0.0f ) );
            meshVerts.push_back( MATH::CTPoint3D< Float32 >( 0.0f, 0.0f, 1.0f ) );
            meshVerts.push_back( MATH::CTPoint3D< Float32 >( 1.0f, 0.0f, 1.0f ) );
            meshVerts.push_back( MATH::CTPoint3D< Float32 >( 1.0f, 0.0f, 0.0f ) );
            GUCEF::vector< UInt32 > meshIdx;
            meshIdx.push_back( 0 ); meshIdx.push_back( 1 ); meshIdx.push_back( 2 );
            meshIdx.push_back( 0 ); meshIdx.push_back( 2 ); meshIdx.push_back( 3 );
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == PHYSICS::CPhysicsShapeCooker::Cook( PHYSICS::CPhysicsShapeDesc::Mesh( meshVerts, meshIdx ), s ) );
            ASSERT_TRUE( s->GetShapeType() == PHYSICS::PHYSICSSHAPE_MESH && !s->IsConvex() && !s->SupportsDynamicBody() );
            const PHYSICS::CPhysicsMeshShape* meshPtr = static_cast< const PHYSICS::CPhysicsMeshShape* >( s.GetPointerAlways() );
            ASSERT_TRUE( meshPtr->GetBvhNodeCount() > 0 );
            ASSERT_FALSE( meshPtr->IsEdgeActive( 0, 2 ) );  /* shared diagonal (2->0) is flat internal edge */
            ASSERT_TRUE( meshPtr->IsEdgeActive( 0, 0 ) );   /* boundary edge (0->1) is active */
            shapes.push_back( s );

            /* HeightField (flat 3x3 grid -> 8 triangles) */
            GUCEF::vector< Float32 > heights( 9, 0.0f );
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == PHYSICS::CPhysicsShapeCooker::Cook(
                PHYSICS::CPhysicsShapeDesc::HeightField( heights, 3, 3, MATH::CTPoint3D< Float32 >( 0.0f, 0.0f, 0.0f ), 1.0f, 1.0f ), s ) );
            ASSERT_TRUE( s->GetShapeType() == PHYSICS::PHYSICSSHAPE_HEIGHTFIELD && !s->IsConvex() && !s->SupportsDynamicBody() );
            const PHYSICS::CPhysicsHeightFieldShape* hfPtr = static_cast< const PHYSICS::CPhysicsHeightFieldShape* >( s.GetPointerAlways() );
            ASSERT_TRUE( hfPtr->GetTriangleCount() == 8 );
            ASSERT_FALSE( hfPtr->IsEdgeActive( 0, 2 ) );    /* cell diagonal is flat internal edge */
            ASSERT_TRUE( hfPtr->IsEdgeActive( 0, 0 ) );     /* outer left border is active */
            shapes.push_back( s );

            /* Plane */
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == PHYSICS::CPhysicsShapeCooker::Cook(
                PHYSICS::CPhysicsShapeDesc::Plane( MATH::CTVector3D< Float32 >( 0.0f, 2.0f, 0.0f ), 1.0f ), s ) );
            ASSERT_TRUE( s->GetShapeType() == PHYSICS::PHYSICSSHAPE_PLANE && !s->IsConvex() && !s->SupportsDynamicBody() );
            shapes.push_back( s );

            /* Decorated offset-COM compound */
            PHYSICS::CPhysicsShapeDesc compDesc = PHYSICS::CPhysicsShapeDesc::Compound();
            MATH::CTTransform3D< Float32 > offsetXf;
            offsetXf.position = MATH::CTVector3D< Float32 >( 0.0f, 2.0f, 0.0f );
            compDesc.AddChild( PHYSICS::CPhysicsShapeDesc::Sphere( 0.5f ), offsetXf );
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == PHYSICS::CPhysicsShapeCooker::Cook( compDesc, s ) );
            ASSERT_TRUE( s->GetShapeType() == PHYSICS::PHYSICSSHAPE_COMPOUND && !s->IsConvex() && s->SupportsDynamicBody() );
            ASSERT_TRUE( MATH::CTNumericTraits< Float32 >::EqualsWithin( s->GetUnitMassProperties().m_centreOfMass.y, 2.0f, 1e-5f, 1e-5f ) );
            shapes.push_back( s );

            ASSERT_TRUE( shapes.size() == 10 );

            /* Round-trip every shape through DataNode */
            for ( size_t i = 0; i < shapes.size(); ++i )
            {
                CORE::CDataNode node;
                ASSERT_TRUE( shapes[ i ]->Serialize( node, settings ) );
                const PHYSICS::TPhysicsShapePtr loaded = PHYSICS::CPhysicsShape::CreateFromDataNode( node, settings );
                ASSERT_FALSE( loaded.IsNULL() );
                ASSERT_TRUE( loaded->GetShapeType() == shapes[ i ]->GetShapeType() );
                ASSERT_TRUE( loaded->IsCookedDataCurrent() );
                ASSERT_TRUE( MATH::CTNumericTraits< Float32 >::EqualsWithin(
                    loaded->GetUnitMassProperties().m_mass,
                    shapes[ i ]->GetUnitMassProperties().m_mass,
                    1e-5f, 1e-5f ) );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Decorated shape offset-COM shift, scaling and DataNode round-trip" )
        try
        {
            const CORE::CDataNodeSerializableSettings settings;
            PHYSICS::TPhysicsShapePtr boxShape;
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == PHYSICS::CPhysicsShapeCooker::Cook(
                PHYSICS::CPhysicsShapeDesc::Box( MATH::CTVector3D< Float32 >( 1.0f, 1.0f, 1.0f ) ), boxShape ) );
            const Float32 baseMass = boxShape->GetUnitMassProperties().m_mass;
            const Float32 baseIyy = boxShape->GetUnitMassProperties().m_inertia( 1, 1 );

            /* Uniform scale 2.0 -> mass scales by 8, COM offset by (3, 0, 0) shifts Iyy by m * 9 */
            const MATH::CTVector3D< Float32 > offset( 0.0f, 0.0f, 0.0f );
            const MATH::CTVector3D< Float32 > comShift( 3.0f, 0.0f, 0.0f );
            // GUCEF_ALLOC_JUSTIFIED: polymorphic shape owned by CTSharedPtr
            PHYSICS::CPhysicsDecoratedShape* rawDec = GUCEF_NEW PHYSICS::CPhysicsDecoratedShape(
                boxShape, offset, MATH::CTQuaternion< Float32 >(), 2.0f, comShift, true );
            const PHYSICS::TPhysicsShapePtr decPtr = static_cast< PHYSICS::CPhysicsShape* >( rawDec )->CreateSharedPtr();

            ASSERT_TRUE( decPtr->GetShapeType() == PHYSICS::PHYSICSSHAPE_DECORATED );
            ASSERT_TRUE( decPtr->IsConvex() );
            ASSERT_TRUE( decPtr->SupportsDynamicBody() );
            const Float32 expectedMass = baseMass * 8.0f;
            const Float32 expectedIyy = baseIyy * 32.0f + expectedMass * 9.0f;
            ASSERT_TRUE( MATH::CTNumericTraits< Float32 >::EqualsWithin( decPtr->GetUnitMassProperties().m_mass, expectedMass, 1e-3f, 1e-3f ) );
            ASSERT_TRUE( MATH::CTNumericTraits< Float32 >::EqualsWithin( decPtr->GetUnitMassProperties().m_centreOfMass.x, 3.0f, 1e-4f, 1e-4f ) );
            ASSERT_TRUE( MATH::CTNumericTraits< Float32 >::EqualsWithin( decPtr->GetUnitMassProperties().m_inertia( 1, 1 ), expectedIyy, 1e-2f, 1e-2f ) );
            ASSERT_TRUE( MATH::CTNumericTraits< Float32 >::EqualsWithin( decPtr->GetLocalBounds().max.x, 2.0f, 1e-4f, 1e-4f ) );

            CORE::CDataNode node;
            ASSERT_TRUE( decPtr->Serialize( node, settings ) );
            const PHYSICS::TPhysicsShapePtr loaded = PHYSICS::CPhysicsShape::CreateFromDataNode( node, settings );
            ASSERT_FALSE( loaded.IsNULL() );
            ASSERT_TRUE( loaded->GetShapeType() == PHYSICS::PHYSICSSHAPE_DECORATED );
            ASSERT_TRUE( MATH::CTNumericTraits< Float32 >::EqualsWithin( loaded->GetUnitMassProperties().m_mass, expectedMass, 1e-3f, 1e-3f ) );
            ASSERT_TRUE( MATH::CTNumericTraits< Float32 >::EqualsWithin( loaded->GetUnitMassProperties().m_inertia( 1, 1 ), expectedIyy, 1e-2f, 1e-2f ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Mutable compound dynamic add, move, remove, BVH refit and DataNode round-trip" )
        try
        {
            const CORE::CDataNodeSerializableSettings settings;
            PHYSICS::TPhysicsShapePtr sphereShape;
            ASSERT_TRUE( PHYSICS::PHYSICSRESULT_SUCCESS == PHYSICS::CPhysicsShapeCooker::Cook(
                PHYSICS::CPhysicsShapeDesc::Sphere( 0.5f ), sphereShape ) );
            const Float32 sphereMass = sphereShape->GetUnitMassProperties().m_mass;

            // GUCEF_ALLOC_JUSTIFIED: polymorphic shape owned by CTSharedPtr
            PHYSICS::CPhysicsMutableCompoundShape* rawMut = GUCEF_NEW PHYSICS::CPhysicsMutableCompoundShape();
            const PHYSICS::TPhysicsShapePtr mutPtr = static_cast< PHYSICS::CPhysicsShape* >( rawMut )->CreateSharedPtr();

            MATH::CTTransform3D< Float32 > xf0;
            xf0.position = MATH::CTVector3D< Float32 >( -2.0f, 0.0f, 0.0f );
            MATH::CTTransform3D< Float32 > xf1;
            xf1.position = MATH::CTVector3D< Float32 >( 2.0f, 0.0f, 0.0f );
            MATH::CTTransform3D< Float32 > xf2;
            xf2.position = MATH::CTVector3D< Float32 >( 0.0f, 3.0f, 0.0f );

            ASSERT_TRUE( 0 == rawMut->AddChild( sphereShape, xf0 ) );
            ASSERT_TRUE( 1 == rawMut->AddChild( sphereShape, xf1 ) );
            ASSERT_TRUE( 2 == rawMut->AddChild( sphereShape, xf2 ) );
            ASSERT_TRUE( rawMut->HasPendingChanges() );
            rawMut->CommitChanges();
            ASSERT_FALSE( rawMut->HasPendingChanges() );
            ASSERT_TRUE( rawMut->GetChildCount() == 3 );
            ASSERT_TRUE( rawMut->GetBvhNodeCount() > 0 );
            ASSERT_TRUE( MATH::CTNumericTraits< Float32 >::EqualsWithin( rawMut->GetUnitMassProperties().m_mass, sphereMass * 3.0f, 1e-4f, 1e-4f ) );

            /* Move child 1 outward and verify incremental BVH refit updates root bounds */
            xf1.position = MATH::CTVector3D< Float32 >( 5.0f, 0.0f, 0.0f );
            ASSERT_TRUE( rawMut->ModifyChildTransform( 1, xf1 ) );
            rawMut->CommitChanges();
            ASSERT_TRUE( MATH::CTNumericTraits< Float32 >::EqualsWithin( rawMut->GetLocalBounds().max.x, 5.5f, 1e-4f, 1e-4f ) );
            ASSERT_TRUE( MATH::CTNumericTraits< Float32 >::EqualsWithin( rawMut->GetBvhNodes()[ 0 ].bounds.max.x, 5.5f, 1e-4f, 1e-4f ) );

            /* Remove child 2 and verify mass and bounds shrink */
            ASSERT_TRUE( rawMut->RemoveChild( 2 ) );
            rawMut->CommitChanges();
            ASSERT_TRUE( rawMut->GetChildCount() == 2 );
            ASSERT_TRUE( MATH::CTNumericTraits< Float32 >::EqualsWithin( rawMut->GetUnitMassProperties().m_mass, sphereMass * 2.0f, 1e-4f, 1e-4f ) );
            ASSERT_TRUE( MATH::CTNumericTraits< Float32 >::EqualsWithin( rawMut->GetLocalBounds().max.y, 0.5f, 1e-4f, 1e-4f ) );

            CORE::CDataNode node;
            ASSERT_TRUE( mutPtr->Serialize( node, settings ) );
            const PHYSICS::TPhysicsShapePtr loaded = PHYSICS::CPhysicsShape::CreateFromDataNode( node, settings );
            ASSERT_FALSE( loaded.IsNULL() );
            ASSERT_TRUE( loaded->GetShapeType() == PHYSICS::PHYSICSSHAPE_MUTABLE_COMPOUND );
            ASSERT_TRUE( MATH::CTNumericTraits< Float32 >::EqualsWithin( loaded->GetUnitMassProperties().m_mass, sphereMass * 2.0f, 1e-4f, 1e-4f ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
