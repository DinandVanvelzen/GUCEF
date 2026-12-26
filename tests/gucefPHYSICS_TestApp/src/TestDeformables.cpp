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

#include "TestDeformables.h"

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

class CWaveP9TestHelper
{
    public:

    static UInt64 RunFixedDeformablesHash( void )
    {
        typedef MATH::TFixed32_32 TFix;
        typedef CTPhysicsKindTraits< TFix > TK;
        typedef MATH::CTVector3D< TFix > TVec;
        typedef MATH::CTQuaternion< TFix > TQuat;

        const TFix dt = TK::FromFloat64( 1.0 / 60.0 );

        /* Fixed cloth */
        CPhysicsClothFixed cloth;
        SPhysicsClothDesc< TFix > cd;
        cd.m_subSteps = 2U;
        cd.m_solverIterations = 3U;
        cd.m_thickness = TK::FromFloat64( 0.03 );
        cd.m_enableSelfCollision = true;
        cloth.SetDesc( cd );
        cloth.InitializeGrid( 4U, 4U, TK::FromFloat64( 0.25 ), TK::FromFloat64( 0.25 ),
                              TVec( TK::FromFloat64( 0.0 ), TK::FromFloat64( 2.0 ), TK::FromFloat64( 0.0 ) ),
                              TK::FromFloat64( 0.2 ) );
        cloth.PinVertex( 0U, true );
        cloth.PinVertex( 3U, true );
        cloth.BuildTethersFromPinnedVertices();
        cloth.SetConstantWind( TVec( TK::FromFloat64( 2.0 ), TK::FromFloat64( 0.0 ), TK::FromFloat64( 0.5 ) ) );

        SPhysicsDeformableColliderProxy< TFix > sphere;
        sphere.m_type = PHYSICSDEFORMABLEPROXY_SPHERE;
        sphere.m_center = TVec( TK::FromFloat64( 0.35 ), TK::FromFloat64( 1.5 ), TK::FromFloat64( 0.35 ) );
        sphere.m_radius = TK::FromFloat64( 0.3 );
        cloth.AddColliderProxy( sphere );

        /* Fixed Cosserat rope */
        CPhysicsRopeFixed rope;
        SPhysicsRopeDesc< TFix > rd;
        rd.m_subSteps = 2U;
        rd.m_solverIterations = 3U;
        rope.SetDesc( rd );
        rope.InitializeChain( TVec( TK::FromFloat64( 0.0 ), TK::FromFloat64( 3.0 ), TK::FromFloat64( 0.0 ) ),
                              TVec( TK::FromFloat64( 1.2 ), TK::FromFloat64( 3.0 ), TK::FromFloat64( 0.0 ) ),
                              6U,
                              TK::FromFloat64( 1.5 ) );
        rope.PinParticle( 0U, true );
        rope.PinSegmentOrientation( 0U, true );
        rope.SetSegmentOrientation( 5U, TQuat::FromAxisAngle( MATH::CTDirectionVector3D< TFix >::FromNormalized( TVec( TK::FromFloat64( 1.0 ), TK::FromFloat64( 0.0 ), TK::FromFloat64( 0.0 ) ) ), MATH::CTRadian< TFix >( TK::FromFloat64( 0.5 ) ) ) );

        /* Fixed tetrahedral FEM soft body */
        CPhysicsSoftBodyFixed soft;
        SPhysicsSoftBodyDesc< TFix > sd;
        sd.m_model = PHYSICSSOFTBODY_NEO_HOOKEAN;
        sd.m_subSteps = 2U;
        sd.m_solverIterations = 3U;
        sd.m_youngsModulus = TK::FromFloat64( 800.0 );
        sd.m_poissonsRatio = TK::FromFloat64( 0.3 );
        soft.SetDesc( sd );
        soft.InitializeTetBox( TVec( TK::FromFloat64( 0.4 ), TK::FromFloat64( 0.4 ), TK::FromFloat64( 0.4 ) ),
                               TVec( TK::FromFloat64( 0.0 ), TK::FromFloat64( 1.2 ), TK::FromFloat64( 0.0 ) ),
                               TK::FromFloat64( 2.0 ) );
        SPhysicsDeformableColliderProxy< TFix > floorProxy;
        floorProxy.m_type = PHYSICSDEFORMABLEPROXY_PLANE;
        floorProxy.m_center = TVec( TK::FromFloat64( 0.0 ), TK::FromFloat64( 0.0 ), TK::FromFloat64( 0.0 ) );
        floorProxy.m_normal = TVec( TK::FromFloat64( 0.0 ), TK::FromFloat64( 1.0 ), TK::FromFloat64( 0.0 ) );
        soft.AddColliderProxy( floorProxy );

        for ( UInt32 step = 0U; step < 30U; ++step )
        {
            cloth.Step( dt );
            rope.Step( dt );
            soft.Step( dt );
        }

        CPhysicsStateHasher hasher;
        hasher.UpdateUInt64( cloth.ComputeStateHash() );
        hasher.UpdateUInt64( rope.ComputeStateHash() );
        hasher.UpdateUInt64( soft.ComputeStateHash() );
        return hasher.GetHash();
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformDeformablesTests( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "gucefPHYSICS - Deformables" );

    GUCEF_TESTFW_TESTCASE( "ClothDistanceBendWindAndCollisions" )
        try
        {
            typedef MATH::CTVector3D< Float32 > TVec3;
            const Float32 dt = 1.0f / 60.0f;

            /* 1. Hanging cloth with tethers & wind billowing */
            CPhysicsCloth clothCalm;
            CPhysicsCloth clothWind;
            SPhysicsClothDesc< Float32 > desc;
            desc.m_subSteps = 4U;
            desc.m_solverIterations = 4U;
            desc.m_thickness = 0.03f;
            desc.m_dragCoeff = 1.2f;
            desc.m_liftCoeff = 0.4f;
            clothCalm.SetDesc( desc );
            clothWind.SetDesc( desc );

            clothCalm.InitializeGrid( 6U, 6U, 0.2f, 0.2f, TVec3( 0.0f, 3.0f, 0.0f ), 0.1f );
            clothWind.InitializeGrid( 6U, 6U, 0.2f, 0.2f, TVec3( 0.0f, 3.0f, 0.0f ), 0.1f );
            GUCEF_TESTFW_ASSERT_TRUE( clothCalm.GetVertexCount() == 36U );
            GUCEF_TESTFW_ASSERT_TRUE( clothCalm.GetTriangleCount() == 50U );
            GUCEF_TESTFW_ASSERT_TRUE( clothCalm.GetDistanceColorCount() >= 2U );
            GUCEF_TESTFW_ASSERT_TRUE( clothCalm.GetBendConstraintCount() > 0U );

            /* Pin top row (row 0) */
            for ( UInt32 c = 0U; c < 6U; ++c )
            {
                clothCalm.PinVertex( c, true );
                clothWind.PinVertex( c, true );
            }
            clothCalm.BuildTethersFromPinnedVertices();
            clothWind.BuildTethersFromPinnedVertices();
            GUCEF_TESTFW_ASSERT_TRUE( clothCalm.GetTetherConstraintCount() == 30U );

            /* Add wind force field via CTPhysicsForceFieldManager */
            CPhysicsForceFieldManager ffMgr;
            SPhysicsForceFieldDesc< Float32, Float32 > ff;
            ff.m_shape = PHYSICSFIELD_GLOBAL;
            ff.m_channels = PHYSICSFIELDCHANNEL_WIND;
            ff.m_windVelocity = TVec3( 0.0f, 0.0f, 8.0f );
            ffMgr.AddField( ff );

            for ( UInt32 step = 0U; step < 60U; ++step )
            {
                clothCalm.Step( dt );
                clothWind.Step( dt, GUCEF_NULL, &ffMgr );
            }

            /* Check no NaNs & tether bounds hold on calm cloth */
            const TVec3 pCorner = clothCalm.GetVertexPosition( 35U );
            GUCEF_TESTFW_ASSERT_TRUE( pCorner.y < 2.95f && pCorner.y > 1.5f );
            const TVec3 pCalmBottom = clothCalm.GetVertexPosition( 32U );
            const TVec3 pWindBottom = clothWind.GetVertexPosition( 32U );
            GUCEF_TESTFW_ASSERT_TRUE( pWindBottom.z > pCalmBottom.z + 0.15f );

            /* 2. Sphere collision prevents penetration */
            CPhysicsCloth clothSphere;
            clothSphere.SetDesc( desc );
            clothSphere.InitializeGrid( 5U, 5U, 0.25f, 0.25f, TVec3( -0.5f, 2.0f, -0.5f ), 0.1f );
            SPhysicsDeformableColliderProxy< Float32 > sph;
            sph.m_type = PHYSICSDEFORMABLEPROXY_SPHERE;
            sph.m_center = TVec3( 0.0f, 1.0f, 0.0f );
            sph.m_radius = 0.45f;
            clothSphere.AddColliderProxy( sph );
            for ( UInt32 step = 0U; step < 60U; ++step )
                clothSphere.Step( dt );
            for ( UInt32 i = 0U; i < clothSphere.GetVertexCount(); ++i )
            {
                const Float32 dist = ( clothSphere.GetVertexPosition( i ) - sph.m_center ).GetLength();
                GUCEF_TESTFW_ASSERT_TRUE( dist >= sph.m_radius + desc.m_thickness - 0.03f );
            }

            /* 3. Spatial-hash self-collision activates on two overlapping unpinned cloth sheets */
            CPhysicsCloth clothSelf;
            SPhysicsClothDesc< Float32 > selfDesc = desc;
            selfDesc.m_enableSelfCollision = true;
            selfDesc.m_thickness = 0.15f;
            selfDesc.m_gravity = TVec3( 0.0f, 0.0f, 0.0f );
            clothSelf.SetDesc( selfDesc );
            GUCEF::vector< TVec3 > scVerts;
            scVerts.push_back( TVec3( 0.0f, 1.00f, 0.0f ) );
            scVerts.push_back( TVec3( 0.5f, 1.00f, 0.0f ) );
            scVerts.push_back( TVec3( 0.0f, 1.00f, 0.5f ) );
            scVerts.push_back( TVec3( 0.0f, 1.04f, 0.0f ) );
            scVerts.push_back( TVec3( 0.5f, 1.04f, 0.0f ) );
            scVerts.push_back( TVec3( 0.0f, 1.04f, 0.5f ) );
            GUCEF::vector< Float32 > scInvM( 6U, 10.0f );
            GUCEF::vector< UInt32 > scTris;
            scTris.push_back( 0U ); scTris.push_back( 1U ); scTris.push_back( 2U );
            scTris.push_back( 3U ); scTris.push_back( 4U ); scTris.push_back( 5U );
            clothSelf.InitializeMesh( scVerts, scInvM, scTris );
            clothSelf.Step( dt );
            GUCEF_TESTFW_ASSERT_TRUE( clothSelf.GetSelfCollisionContactCount() > 0U );

            /* 4. Backstop sphere constrains displacement */
            CPhysicsCloth clothBack;
            clothBack.SetDesc( desc );
            clothBack.InitializeGrid( 3U, 3U, 0.25f, 0.25f, TVec3( 0.0f, 2.0f, 0.0f ), 0.1f );
            GUCEF::vector< SPhysicsSkinTargetVertex< Float32 > > targets( clothBack.GetVertexCount() );
            for ( UInt32 i = 0U; i < clothBack.GetVertexCount(); ++i )
            {
                targets[ i ].m_targetPosition = clothBack.GetVertexPosition( i );
                targets[ i ].m_backstopNormal = TVec3( 0.0f, 1.0f, 0.0f );
                targets[ i ].m_backstopRadius = 0.25f;
                targets[ i ].m_pinWeight = 0.0f;
            }
            clothBack.SetSkinTargets( targets );
            for ( UInt32 step = 0U; step < 30U; ++step )
                clothBack.Step( dt );
            /* Vertices must remain above or on top of the backstop sphere tangent at y=2.0 */
            GUCEF_TESTFW_ASSERT_TRUE( clothBack.GetVertexPosition( 4U ).y >= 1.98f );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "CosseratRopeTwistBendAndBreaking" )
        try
        {
            typedef MATH::CTVector3D< Float32 > TVec3;
            typedef MATH::CTQuaternion< Float32 > TQuat;
            const Float32 dt = 1.0f / 60.0f;

            /* 1. Twist energy preservation on a horizontal twisted rod */
            CPhysicsRope twistedRope;
            SPhysicsRopeDesc< Float32 > twistDesc;
            twistDesc.m_subSteps = 6U;
            twistDesc.m_solverIterations = 6U;
            twistDesc.m_gravity = TVec3( 0.0f, 0.0f, 0.0f );
            twistDesc.m_damping = 0.002f;
            twistDesc.m_angularDamping = 0.002f;
            twistedRope.SetDesc( twistDesc );
            twistedRope.InitializeChain( TVec3( 0.0f, 2.0f, 0.0f ), TVec3( 0.0f, 2.0f, 2.0f ), 8U, 2.0f );
            twistedRope.PinParticle( 0U, true );
            twistedRope.PinParticle( 8U, true );
            twistedRope.PinSegmentOrientation( 0U, true );
            twistedRope.PinSegmentOrientation( 7U, true );
            const TQuat qTwist = TQuat::FromAxisAngle(
                MATH::CTDirectionVector3D< Float32 >::FromNormalized( TVec3( 0.0f, 0.0f, 1.0f ) ),
                MATH::CTRadian< Float32 >( 1.2f ) );
            twistedRope.SetSegmentOrientation( 7U, qTwist );
            const Float32 initialTwistE = twistedRope.ComputeTwistEnergy();
            GUCEF_TESTFW_ASSERT_TRUE( initialTwistE > 0.1f );
            for ( UInt32 step = 0U; step < 60U; ++step )
                twistedRope.Step( dt );
            const Float32 midTwistE = twistedRope.ComputeTwistEnergy();
            GUCEF_TESTFW_ASSERT_TRUE( midTwistE > 0.05f );
            /* Middle segment should have twisted to share the load */
            const TQuat qMid = twistedRope.GetSegmentOrientation( 4U );
            GUCEF_TESTFW_ASSERT_TRUE( fabsf( qMid.z ) > 0.05f );

            /* 2. Hanging rope bends smoothly with bounded stretch (< 5%) */
            CPhysicsRope hangRope;
            SPhysicsRopeDesc< Float32 > hangDesc;
            hangDesc.m_subSteps = 6U;
            hangDesc.m_solverIterations = 8U;
            hangRope.SetDesc( hangDesc );
            hangRope.InitializeChain( TVec3( 0.0f, 4.0f, 0.0f ), TVec3( 2.0f, 4.0f, 0.0f ), 8U, 2.0f );
            hangRope.PinParticle( 0U, true );
            for ( UInt32 step = 0U; step < 60U; ++step )
                hangRope.Step( dt );
            Float32 totalCurLen = 0.0f;
            for ( UInt32 i = 0U; i < hangRope.GetSegmentCount(); ++i )
                totalCurLen += ( hangRope.GetParticlePosition( i + 1U ) - hangRope.GetParticlePosition( i ) ).GetLength();
            GUCEF_TESTFW_ASSERT_TRUE( fabsf( totalCurLen - 2.0f ) < 0.10f );
            GUCEF_TESTFW_ASSERT_TRUE( hangRope.GetParticlePosition( 8U ).y < 3.0f );

            /* 3. Two-way rigid attachment imparts impulse to a dynamic body */
            CPhysicsWorldSettings settings;
            settings.SetGravity( TVec3( 0.0f, 0.0f, 0.0f ) );
            settings.SetEnableSleep( false );
            CPhysicsWorld world( settings );

            // GUCEF_ALLOC_JUSTIFIED: shared shape owned by CTSharedPtr
            TPhysicsShapePtr boxShape( GUCEF_NEW CPhysicsBoxShape( TVec3( 0.25f, 0.25f, 0.25f ) ) );
            CPhysicsBody boxBody;
            CPhysicsBodyDesc bd( PHYSICSBODYTYPE_DYNAMIC );
            CPhysicsColliderDesc bcol( boxShape );
            bcol.m_material.m_density = 8.0f;
            bd.AddCollider( bcol );
            bd.m_initialTransform.position = TVec3( 2.0f, 4.0f, 0.0f );
            world.AddBody( boxBody, bd );

            CPhysicsRope coupledRope;
            coupledRope.SetDesc( hangDesc );
            coupledRope.InitializeChain( TVec3( 0.0f, 4.0f, 0.0f ), TVec3( 2.0f, 4.0f, 0.0f ), 6U, 4.0f );
            coupledRope.PinParticle( 0U, true );
            coupledRope.AttachParticleToBody( 6U, boxBody.GetId(), TVec3( 0.0f, 0.0f, 0.0f ) );
            for ( UInt32 step = 0U; step < 30U; ++step )
            {
                coupledRope.Step( dt, &world );
                world.Step( dt );
            }
            const TVec3 boxPos = world.GetBodyTransform( boxBody.GetId() ).position;
            GUCEF_TESTFW_ASSERT_TRUE( boxPos.y < 3.99f );

            /* 4. Breaking threshold snaps over-tensioned rope */
            CPhysicsRope breakRope;
            SPhysicsRopeDesc< Float32 > breakDesc;
            breakDesc.m_breakForce = 5.0f;
            breakDesc.m_subSteps = 4U;
            breakDesc.m_solverIterations = 6U;
            breakRope.SetDesc( breakDesc );
            breakRope.InitializeChain( TVec3( 0.0f, 4.0f, 0.0f ), TVec3( 1.0f, 4.0f, 0.0f ), 4U, 1.0f );
            breakRope.PinParticle( 0U, true );
            breakRope.PinParticle( 4U, true );
            /* Stretch far beyond rest length to exceed breakForce */
            breakRope.SetParticlePosition( 4U, TVec3( 3.0f, 4.0f, 0.0f ) );
            for ( UInt32 step = 0U; step < 10U; ++step )
                breakRope.Step( dt );
            GUCEF_TESTFW_ASSERT_TRUE( breakRope.GetBrokenSegmentCount() >= 1U );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SoftBodyNeoHookeanStvkAndPlasticity" )
        try
        {
            typedef MATH::CTVector3D< Float32 > TVec3;
            typedef MATH::CTQuaternion< Float32 > TQuat;
            const Float32 dt = 1.0f / 60.0f;

            /* 1. Neo-Hookean tet box compressed 30% recovers rest volume */
            CPhysicsSoftBody nh;
            SPhysicsSoftBodyDesc< Float32 > nhDesc;
            nhDesc.m_model = PHYSICSSOFTBODY_NEO_HOOKEAN;
            nhDesc.m_gravity = TVec3( 0.0f, 0.0f, 0.0f );
            nhDesc.m_youngsModulus = 2000.0f;
            nhDesc.m_poissonsRatio = 0.35f;
            nhDesc.m_damping = 0.05f;
            nh.SetDesc( nhDesc );
            nh.InitializeTetBox( TVec3( 0.5f, 0.5f, 0.5f ), TVec3( 0.0f, 1.0f, 0.0f ), 2.0f );
            const Float32 restVol = nh.GetRestTotalVolume();
            GUCEF_TESTFW_ASSERT_TRUE( fabsf( restVol - 1.0f ) < 0.01f );
            for ( UInt32 i = 0U; i < nh.GetVertexCount(); ++i )
            {
                TVec3 p = nh.GetVertexPosition( i );
                p.y = 1.0f + ( p.y - 1.0f ) * 0.70f;
                nh.SetVertexPosition( i, p );
            }
            for ( UInt32 step = 0U; step < 60U; ++step )
                nh.Step( dt );
            const Float32 nhVol = nh.ComputeTotalVolume();
            GUCEF_TESTFW_ASSERT_TRUE( nhVol > restVol * 0.90f && nhVol < restVol * 1.15f );

            /* 2. StVK tet box compressed 20% recovers rest volume */
            CPhysicsSoftBody stvk;
            SPhysicsSoftBodyDesc< Float32 > stvkDesc = nhDesc;
            stvkDesc.m_model = PHYSICSSOFTBODY_STVK;
            stvk.SetDesc( stvkDesc );
            stvk.InitializeTetBox( TVec3( 0.5f, 0.5f, 0.5f ), TVec3( 0.0f, 1.0f, 0.0f ), 2.0f );
            for ( UInt32 i = 0U; i < stvk.GetVertexCount(); ++i )
            {
                TVec3 p = stvk.GetVertexPosition( i );
                p.y = 1.0f + ( p.y - 1.0f ) * 0.80f;
                stvk.SetVertexPosition( i, p );
            }
            for ( UInt32 step = 0U; step < 60U; ++step )
                stvk.Step( dt );
            const Float32 stvkVol = stvk.ComputeTotalVolume();
            GUCEF_TESTFW_ASSERT_TRUE( stvkVol > restVol * 0.90f && stvkVol < restVol * 1.15f );

            /* 3. Plasticity: pure rotation -> zero plastic yield; large compression -> permanent yield */
            CPhysicsSoftBody rotBody;
            SPhysicsSoftBodyDesc< Float32 > pDesc = nhDesc;
            pDesc.m_enablePlasticity = true;
            pDesc.m_yieldThreshold = 0.12f;
            pDesc.m_creepRate = 0.4f;
            pDesc.m_maxPlasticity = 0.6f;
            rotBody.SetDesc( pDesc );
            rotBody.InitializeTetBox( TVec3( 0.5f, 0.5f, 0.5f ), TVec3( 0.0f, 1.0f, 0.0f ), 2.0f );
            const TQuat qRot = TQuat::FromAxisAngle(
                MATH::CTDirectionVector3D< Float32 >::FromNormalized( TVec3( 0.0f, 1.0f, 0.0f ) ),
                MATH::CTRadian< Float32 >( 1.1f ) );
            for ( UInt32 i = 0U; i < rotBody.GetVertexCount(); ++i )
            {
                const TVec3 rel = rotBody.GetVertexPosition( i ) - TVec3( 0.0f, 1.0f, 0.0f );
                rotBody.SetVertexPosition( i, TVec3( 0.0f, 1.0f, 0.0f ) + qRot.Rotate( rel ) );
            }
            for ( UInt32 step = 0U; step < 20U; ++step )
                rotBody.Step( dt );
            Float32 maxRotPlastic = 0.0f;
            for ( UInt32 t = 0U; t < rotBody.GetTetCount(); ++t )
            {
                if ( rotBody.GetTetPlasticAmount( t ) > maxRotPlastic )
                    maxRotPlastic = rotBody.GetTetPlasticAmount( t );
            }
            GUCEF_TESTFW_ASSERT_TRUE( maxRotPlastic < 1e-4f );

            CPhysicsSoftBody plastBody;
            plastBody.SetDesc( pDesc );
            plastBody.InitializeTetBox( TVec3( 0.5f, 0.5f, 0.5f ), TVec3( 0.0f, 1.0f, 0.0f ), 2.0f );
            for ( UInt32 i = 0U; i < plastBody.GetVertexCount(); ++i )
            {
                TVec3 p = plastBody.GetVertexPosition( i );
                p.y = 1.0f + ( p.y - 1.0f ) * 0.55f;
                plastBody.SetVertexPosition( i, p );
            }
            for ( UInt32 step = 0U; step < 40U; ++step )
                plastBody.Step( dt );
            Float32 maxCompPlastic = 0.0f;
            for ( UInt32 t = 0U; t < plastBody.GetTetCount(); ++t )
            {
                if ( plastBody.GetTetPlasticAmount( t ) > maxCompPlastic )
                    maxCompPlastic = plastBody.GetTetPlasticAmount( t );
            }
            GUCEF_TESTFW_ASSERT_TRUE( maxCompPlastic > 0.01f );

            /* 4. Two-way vertex-rigid coupling imparts downward momentum to a dynamic box */
            CPhysicsWorldSettings settings;
            settings.SetGravity( TVec3( 0.0f, 0.0f, 0.0f ) );
            settings.SetEnableSleep( false );
            CPhysicsWorld world( settings );

            // GUCEF_ALLOC_JUSTIFIED: shared shape owned by CTSharedPtr
            TPhysicsShapePtr rigidBoxShape( GUCEF_NEW CPhysicsBoxShape( TVec3( 1.0f, 0.3f, 1.0f ) ) );
            CPhysicsBody rigidBoxBody;
            CPhysicsBodyDesc sd( PHYSICSBODYTYPE_DYNAMIC );
            CPhysicsColliderDesc scol( rigidBoxShape );
            scol.m_material.m_density = 2.0f;
            sd.AddCollider( scol );
            sd.m_initialTransform.position = TVec3( 0.0f, 0.5f, 0.0f );
            world.AddBody( rigidBoxBody, sd );

            CPhysicsSoftBody dropBody;
            SPhysicsSoftBodyDesc< Float32 > dropDesc = nhDesc;
            dropDesc.m_gravity = TVec3( 0.0f, -9.81f, 0.0f );
            dropBody.SetDesc( dropDesc );
            dropBody.InitializeTetBox( TVec3( 0.45f, 0.45f, 0.45f ), TVec3( 0.0f, 1.35f, 0.0f ), 4.0f );
            SPhysicsDeformableColliderProxy< Float32 > proxy;
            proxy.m_type = PHYSICSDEFORMABLEPROXY_BOX;
            proxy.m_bodyId = rigidBoxBody.GetId();
            proxy.m_halfExtents = TVec3( 1.0f, 0.3f, 1.0f );
            dropBody.AddColliderProxy( proxy );
            for ( UInt32 step = 0U; step < 30U; ++step )
            {
                dropBody.Step( dt, &world );
                world.Step( dt );
            }
            GUCEF_TESTFW_ASSERT_TRUE( world.GetBodyLinearVelocity( rigidBoxBody.GetId() ).y < -0.05f );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "DeformablesFixedPointDeterminism" )
        try
        {
            const UInt64 h1 = CWaveP9TestHelper::RunFixedDeformablesHash();
            const UInt64 h2 = CWaveP9TestHelper::RunFixedDeformablesHash();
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
