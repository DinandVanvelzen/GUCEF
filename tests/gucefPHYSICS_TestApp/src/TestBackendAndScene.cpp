/*
 *  gucefPHYSICS_TestApp: GUCEF test application for the gucefPHYSICS library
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

#include "TestBackendAndScene.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      INTERNAL HELPERS                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::PHYSICS;

class CMockPhysicsBackend : public CPhysicsBackend
{
    public:

    CMockPhysicsBackend( void ) : CPhysicsBackend() {}
    virtual ~CMockPhysicsBackend() GUCEF_VIRTUAL_OVERRIDE {}

    virtual CORE::CString GetName( void ) const GUCEF_VIRTUAL_OVERRIDE { return CORE::CString( "mock" ); }
    virtual void GetCapabilities( CPhysicsBackendCapabilities& capabilities ) const GUCEF_VIRTUAL_OVERRIDE
    {
        capabilities.Clear();
        capabilities.m_supportedKindPairs = PHYSICSKINDPAIR_F32_F32;
        capabilities.m_supports3D = true;
    }
    virtual TPhysicsResult CreateScene( const CTPhysicsSceneSettings< Float32, Float32 >& settings,
                                        CTPhysicsScene< Float32, Float32 >*& outScene ) GUCEF_VIRTUAL_OVERRIDE
    {
        (void) settings;
        outScene = GUCEF_NULL;
        return PHYSICSRESULT_UNSUPPORTED;
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      TEST SUITE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformBackendAndSceneTests( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "gucefPHYSICS - Backend & Scene" );

    GUCEF_TESTFW_TESTCASE( "TestBackendRegistry: builtin auto-registered, capabilities, and custom register/unregister" )
        try
        {
            CPhysicsBackendRegistry& reg = CPhysicsGlobal::Instance()->GetBackendRegistry();
            TPhysicsBackendPtr builtin;
            GUCEF_TESTFW_ASSERT_TRUE( reg.TryFindBackend( "builtin", builtin ) );
            GUCEF_TESTFW_ASSERT_TRUE( !builtin.IsNULL() );
            GUCEF_TESTFW_ASSERT_TRUE( builtin->GetName() == "builtin" );
            GUCEF_TESTFW_ASSERT_TRUE( !reg.GetDefaultBackend().IsNULL() );
            GUCEF_TESTFW_ASSERT_TRUE( reg.GetDefaultBackend()->GetName() == "builtin" );

            CPhysicsBackendCapabilities caps;
            builtin->GetCapabilities( caps );
            GUCEF_TESTFW_ASSERT_TRUE( caps.m_supports3D && caps.m_supports2D );
            GUCEF_TESTFW_ASSERT_TRUE( caps.SupportsKindPair( PHYSICSKINDPAIR_F32_F32 ) );
            GUCEF_TESTFW_ASSERT_TRUE( caps.SupportsKindPair( PHYSICSKINDPAIR_F32_F64 ) );
            GUCEF_TESTFW_ASSERT_TRUE( caps.SupportsKindPair( PHYSICSKINDPAIR_F64_F64 ) );
            GUCEF_TESTFW_ASSERT_TRUE( caps.SupportsKindPair( PHYSICSKINDPAIR_FIXED_FIXED ) );
            GUCEF_TESTFW_ASSERT_TRUE( caps.m_determinismFixed == PHYSICSDETERMINISM_BITEXACT );
            GUCEF_TESTFW_ASSERT_TRUE( caps.SupportsShape( PHYSICSSHAPE_SPHERE ) );
            GUCEF_TESTFW_ASSERT_TRUE( caps.SupportsShape( PHYSICSSHAPE_BOX ) );
            GUCEF_TESTFW_ASSERT_TRUE( caps.SupportsShape( PHYSICSSHAPE_HEIGHTFIELD ) );
            GUCEF_TESTFW_ASSERT_TRUE( caps.SupportsJoint( PHYSICSJOINT_HINGE ) );
            GUCEF_TESTFW_ASSERT_TRUE( caps.SupportsJoint( PHYSICSJOINT_CONE_TWIST ) );
            GUCEF_TESTFW_ASSERT_TRUE( caps.SupportsFeature( PHYSICSFEATURE_CONTINUOUS ) );
            GUCEF_TESTFW_ASSERT_TRUE( caps.SupportsFeature( PHYSICSFEATURE_CHARACTER ) );
            GUCEF_TESTFW_ASSERT_TRUE( caps.SupportsFeature( PHYSICSFEATURE_STATE_SNAPSHOT ) );
            GUCEF_TESTFW_ASSERT_TRUE( caps.SupportsFeature( PHYSICSFEATURE_STATE_HASH ) );
            GUCEF_TESTFW_ASSERT_TRUE( caps.SupportsFeature( PHYSICSFEATURE_DEBUG_DRAW ) );
            GUCEF_TESTFW_ASSERT_TRUE( caps.SupportsFeature( PHYSICSFEATURE_FORCE_REPORTS ) );

            /* Custom mock backend register / lookup / unregister */
            // GUCEF_ALLOC_JUSTIFIED: mock backend owned by registry shared ptr
            TPhysicsBackendPtr mock( GUCEF_NEW CMockPhysicsBackend() );
            GUCEF_TESTFW_ASSERT_TRUE( reg.RegisterBackend( mock, false ) );
            TPhysicsBackendPtr found;
            GUCEF_TESTFW_ASSERT_TRUE( reg.TryFindBackend( "MOCK", found ) );
            GUCEF_TESTFW_ASSERT_TRUE( found->GetName() == "mock" );

            CPhysicsScene* nullScene = GUCEF_NULL;
            CPhysicsSceneSettings s;
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_UNSUPPORTED == found->CreateScene( s, nullScene ) );
            CPhysicsScene64* nullScene64 = GUCEF_NULL;
            CPhysicsSceneSettings64 s64;
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_UNSUPPORTED == found->CreateScene( s64, nullScene64 ) );

            GUCEF_TESTFW_ASSERT_TRUE( reg.UnregisterBackend( "mock" ) );
            GUCEF_TESTFW_ASSERT_FALSE( reg.TryFindBackend( "mock", found ) );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "TestBuiltinScene: shapes, bodies, colliders, joints, queries, characters, node sync, debug draw and snapshots" )
        try
        {
            TPhysicsBackendPtr builtin = CPhysicsGlobal::Instance()->GetBackendRegistry().GetDefaultBackend();
            GUCEF_TESTFW_ASSERT_TRUE( !builtin.IsNULL() );

            CPhysicsSceneSettings settings;
            settings.m_worldSettings.SetEnableSleep( false );
            CPhysicsScene* scene = GUCEF_NULL;
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == builtin->CreateScene( settings, scene ) );
            GUCEF_TESTFW_ASSERT_TRUE( GUCEF_NULL != scene );
            GUCEF_TESTFW_ASSERT_TRUE( scene->GetBackend() == builtin.GetPointerAlways() );

            /* Shapes */
            // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
            TPhysicsShapePtr floorShape( GUCEF_NEW CPhysicsPlaneShape( MATH::CTVector3D< Float32 >( 0.0f, 1.0f, 0.0f ), 0.0f ) );
            // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
            TPhysicsShapePtr boxShape( GUCEF_NEW CPhysicsBoxShape( MATH::CTVector3D< Float32 >( 0.5f, 0.5f, 0.5f ) ) );
            TPhysicsShapeHandle hFloor = TPhysicsShapeHandle::Invalid();
            TPhysicsShapeHandle hBox = TPhysicsShapeHandle::Invalid();
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == scene->RegisterShape( floorShape, hFloor ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == scene->RegisterShape( boxShape, hBox ) );

            /* Bodies + external CGeoSpace node sync */
            GEOMETRY::CTGeoSpace< Float32 > externalNode;
            SPhysicsObjectId floorId, boxId;
            CPhysicsBodyDesc fd( PHYSICSBODYTYPE_STATIC );
            fd.AddCollider( CPhysicsColliderDesc( floorShape ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == scene->CreateBody( fd, GUCEF_NULL, floorId ) );

            CPhysicsBodyDesc bd( PHYSICSBODYTYPE_DYNAMIC );
            bd.m_initialTransform.position = MATH::CTVector3D< Float32 >( 0.0f, 3.0f, 0.0f );
            bd.AddCollider( CPhysicsColliderDesc( boxShape ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == scene->CreateBody( bd, &externalNode, boxId ) );
            GUCEF_TESTFW_ASSERT_TRUE( scene->GetBodyCount() == 2U );

            /* Joint */
            SPhysicsObjectId jointId;
            CTDistanceJointDesc< Float32 > dj;
            dj.m_bodyIdA = floorId;
            dj.m_bodyIdB = boxId;
            dj.m_localAnchorA = MATH::CTVector3D< Float32 >( 0.0f, 4.0f, 0.0f );
            dj.m_minLength = 1.0f;
            dj.m_maxLength = 1.0f;
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == scene->CreateJoint( dj, jointId ) );
            GUCEF_TESTFW_ASSERT_TRUE( scene->GetJointCount() == 1U );

            /* Character */
            SPhysicsObjectId charId;
            CCharacterControllerSettings cs;
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == scene->CreateCharacter( cs, MATH::CTVector3D< Float32 >( 4.0f, 0.92f, 0.0f ), charId ) );
            SCharacterMoveResult< Float32, Float32 > moveRes;
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == scene->MoveCharacter( charId, MATH::CTVector3D< Float32 >( 1.0f, -1.0f, 0.0f ), 1.0f / 60.0f, moveRes ) );
            GUCEF_TESTFW_ASSERT_TRUE( moveRes.groundState == CHARACTERGROUND_GROUNDED );

            /* Step + node sync */
            for ( UInt32 s = 0U; s < 10U; ++s )
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == scene->Step( 1.0f / 60.0f ) );
            GUCEF_TESTFW_ASSERT_TRUE( scene->GetStepCount() == 10ULL );

            MATH::CTTransform3D< Float32 > boxXf;
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == scene->GetTransform( boxId, boxXf ) );
            GUCEF_TESTFW_ASSERT_TRUE( fabsf( externalNode.GetLocalTransform().position.y - boxXf.position.y ) < 1e-4f );

            /* RayCast query */
            SPhysicsRayHit< Float32, Float32 > rayHit;
            const GEOMETRY::CTRay3D< Float32 > ray(
                MATH::CTPoint3D< Float32 >( 0.0f, 5.0f, 0.0f ),
                MATH::CTDirectionVector3D< Float32 >::FromNormalized( MATH::CTVector3D< Float32 >( 0.0f, -1.0f, 0.0f ) ) );
            GUCEF_TESTFW_ASSERT_TRUE( scene->RayCast( ray, 20.0f, SPhysicsQueryFilter::Default(), rayHit ) );
            GUCEF_TESTFW_ASSERT_TRUE( rayHit.bodyId == boxId );

            /* Debug draw & snapshot */
            CPhysicsDebugDraw dd;
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == scene->GetDebugDraw( dd, PHYSICSDEBUGDRAW_ALL ) );
            GUCEF_TESTFW_ASSERT_TRUE( dd.GetLineCount() > 0U );

            UInt64 hash1 = 0ULL;
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == scene->ComputeStateHash( hash1 ) );
            CORE::CDynamicBuffer snap;
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == scene->WriteState( snap ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == scene->ReadState( snap ) );
            UInt64 hash2 = 0ULL;
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == scene->ComputeStateHash( hash2 ) );
            GUCEF_TESTFW_ASSERT_TRUE( hash1 == hash2 );

            /* Direct access check */
            CBuiltinPhysicsScene* builtinScene = static_cast< CBuiltinPhysicsScene* >( scene );
            GUCEF_TESTFW_ASSERT_TRUE( builtinScene->GetWorld().ComputeStateHash() == hash1 );

            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == scene->DestroyCharacter( charId ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == scene->DestroyJoint( jointId ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == scene->DestroyBody( boxId ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == scene->DestroyBody( floorId ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == scene->ReleaseShape( hBox ) );
            GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == scene->ReleaseShape( hFloor ) );

            builtin->DestroyScene( scene );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "TestSceneConformance: direct CTPhysicsWorld and CTBuiltinPhysicsScene produce identical state hashes (F32 and Fixed)" )
        try
        {
            TPhysicsBackendPtr builtin = CPhysicsGlobal::Instance()->GetBackendRegistry().GetDefaultBackend();
            GUCEF_TESTFW_ASSERT_TRUE( !builtin.IsNULL() );

            /* Float32 */
            {
                CPhysicsWorldSettings ws;
                ws.SetEnableSleep( false );

                CPhysicsWorld directWorld( ws );
                // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
                TPhysicsShapePtr floorShape( GUCEF_NEW CPhysicsPlaneShape( MATH::CTVector3D< Float32 >( 0.0f, 1.0f, 0.0f ), 0.0f ) );
                // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
                TPhysicsShapePtr boxShape( GUCEF_NEW CPhysicsBoxShape( MATH::CTVector3D< Float32 >( 0.4f, 0.4f, 0.4f ) ) );

                CPhysicsBody fBody, aBody, bBody;
                CPhysicsBodyDesc fd( PHYSICSBODYTYPE_STATIC ); fd.m_userId = 1ULL; fd.AddCollider( CPhysicsColliderDesc( floorShape ) );
                CPhysicsBodyDesc ad( PHYSICSBODYTYPE_DYNAMIC ); ad.m_userId = 2ULL; ad.m_initialTransform.position = MATH::CTVector3D< Float32 >( 0.0f, 1.5f, 0.0f ); ad.AddCollider( CPhysicsColliderDesc( boxShape ) );
                CPhysicsBodyDesc bd( PHYSICSBODYTYPE_DYNAMIC ); bd.m_userId = 3ULL; bd.m_initialTransform.position = MATH::CTVector3D< Float32 >( 1.0f, 2.0f, 0.0f ); bd.AddCollider( CPhysicsColliderDesc( boxShape ) );
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == directWorld.AddBody( fBody, fd ) );
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == directWorld.AddBody( aBody, ad ) );
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == directWorld.AddBody( bBody, bd ) );

                CTBallJointDesc< Float32 > bj;
                bj.m_bodyIdA = aBody.GetId();
                bj.m_bodyIdB = bBody.GetId();
                bj.m_localAnchorA = MATH::CTVector3D< Float32 >( 0.5f, 0.0f, 0.0f );
                bj.m_localAnchorB = MATH::CTVector3D< Float32 >( -0.5f, 0.0f, 0.0f );
                bj.m_collideConnected = true;
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == directWorld.AddJoint( bj ) );

                CPhysicsSceneSettings ss( ws );
                CPhysicsScene* scene = GUCEF_NULL;
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == builtin->CreateScene( ss, scene ) );
                SPhysicsObjectId sf, sa, sb, sj;
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == scene->CreateBody( fd, GUCEF_NULL, sf ) );
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == scene->CreateBody( ad, GUCEF_NULL, sa ) );
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == scene->CreateBody( bd, GUCEF_NULL, sb ) );
                bj.m_bodyIdA = sa;
                bj.m_bodyIdB = sb;
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == scene->CreateJoint( bj, sj ) );

                for ( UInt32 s = 0U; s < 60U; ++s )
                {
                    directWorld.Step( 1.0f / 60.0f );
                    scene->Step( 1.0f / 60.0f );
                }

                UInt64 sceneHash = 0ULL;
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == scene->ComputeStateHash( sceneHash ) );
                GUCEF_TESTFW_ASSERT_TRUE( sceneHash == directWorld.ComputeStateHash() );
                builtin->DestroyScene( scene );
            }

            /* Q32.32 Fixed */
            {
                typedef MATH::TFixed32_32 TFix;
                typedef CTPhysicsKindTraits< TFix > TK;
                CPhysicsWorldSettingsFixed ws;
                ws.SetEnableSleep( false );

                CPhysicsWorldFixed directWorld( ws );
                // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
                TPhysicsShapeFixedPtr floorShape( GUCEF_NEW CPhysicsPlaneShapeFixed( MATH::CTVector3D< TFix >( TK::FromFloat64( 0.0 ), TK::FromFloat64( 1.0 ), TK::FromFloat64( 0.0 ) ), TK::FromFloat64( 0.0 ) ) );
                // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
                TPhysicsShapeFixedPtr sphereShape( GUCEF_NEW CPhysicsSphereShapeFixed( TK::FromFloat64( 0.5 ) ) );

                CPhysicsBodyFixed fBody, ball;
                CPhysicsBodyDescFixed fd( PHYSICSBODYTYPE_STATIC ); fd.m_userId = 1ULL; fd.AddCollider( CPhysicsColliderDescFixed( floorShape ) );
                CPhysicsBodyDescFixed bd( PHYSICSBODYTYPE_DYNAMIC ); bd.m_userId = 2ULL; bd.m_initialTransform.position = MATH::CTVector3D< TFix >( TK::FromFloat64( 0.0 ), TK::FromFloat64( 2.0 ), TK::FromFloat64( 0.0 ) ); bd.AddCollider( CPhysicsColliderDescFixed( sphereShape ) );
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == directWorld.AddBody( fBody, fd ) );
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == directWorld.AddBody( ball, bd ) );

                CPhysicsSceneSettingsFixed ss( ws );
                CPhysicsSceneFixed* scene = GUCEF_NULL;
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == builtin->CreateScene( ss, scene ) );
                SPhysicsObjectId sf, sb;
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == scene->CreateBody( fd, GUCEF_NULL, sf ) );
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == scene->CreateBody( bd, GUCEF_NULL, sb ) );

                for ( UInt32 s = 0U; s < 60U; ++s )
                {
                    directWorld.Step( TK::FromFloat64( 1.0 / 60.0 ) );
                    scene->Step( TK::FromFloat64( 1.0 / 60.0 ) );
                }

                UInt64 sceneHash = 0ULL;
                GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == scene->ComputeStateHash( sceneHash ) );
                GUCEF_TESTFW_ASSERT_TRUE( sceneHash == directWorld.ComputeStateHash() );
                builtin->DestroyScene( scene );
            }
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}
