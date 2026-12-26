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

#include "TestDeterminism.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      INTERNAL HELPERS                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::PHYSICS;

class CDeterminismTestHelper
{
    public:

    typedef MATH::TFixed32_32 TFix;
    typedef CTPhysicsKindTraits< TFix > TKind;
    typedef MATH::CTVector3D< TFix > TVec3F;
    typedef MATH::CTQuaternion< TFix > TQuatF;

    static TFix Fx( Float64 v ) { return TKind::FromFloat64( v ); }

    /* Scenario 0: 3-row box pyramid on static floor */
    static UInt64 RunFixedScenarioPyramid( CIPhysicsParallelExecutor* exec, UInt32 steps, UInt32& outOverflow )
    {
        CPhysicsWorldSettingsFixed settings;
        settings.SetExecutor( exec );
        settings.SetEnableSleep( false );
        CPhysicsWorldFixed world( settings );

        // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
        TPhysicsShapeFixedPtr floorShape( GUCEF_NEW CPhysicsPlaneShapeFixed( TVec3F( Fx( 0.0 ), Fx( 1.0 ), Fx( 0.0 ) ), Fx( 0.0 ) ) );
        // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
        TPhysicsShapeFixedPtr boxShape( GUCEF_NEW CPhysicsBoxShapeFixed( TVec3F( Fx( 0.45 ), Fx( 0.45 ), Fx( 0.45 ) ) ) );

        CPhysicsBodyFixed floorBody;
        CPhysicsBodyDescFixed fd( PHYSICSBODYTYPE_STATIC );
        fd.AddCollider( CPhysicsColliderDescFixed( floorShape ) );
        world.AddBody( floorBody, fd );

        CPhysicsBodyFixed boxes[ 6 ];
        UInt32 idx = 0U;
        for ( UInt32 row = 0U; row < 3U; ++row )
        {
            const UInt32 cols = 3U - row;
            for ( UInt32 col = 0U; col < cols; ++col )
            {
                CPhysicsBodyDescFixed bd( PHYSICSBODYTYPE_DYNAMIC );
                const Float64 x = ( static_cast< Float64 >( col ) - static_cast< Float64 >( cols - 1U ) * 0.5 ) * 1.05;
                const Float64 y = 0.5 + static_cast< Float64 >( row ) * 0.95;
                bd.m_initialTransform.position = TVec3F( Fx( x ), Fx( y ), Fx( 0.0 ) );
                bd.m_userId = static_cast< UInt64 >( idx + 1U );
                bd.AddCollider( CPhysicsColliderDescFixed( boxShape ) );
                world.AddBody( boxes[ idx ], bd );
                ++idx;
            }
        }

        const TFix dt = Fx( 1.0 / 60.0 );
        outOverflow = 0U;
        for ( UInt32 s = 0U; s < steps; ++s )
        {
            world.Step( dt );
            outOverflow += world.GetStepStatistics().m_fixedOverflowCount;
        }
        return world.ComputeStateHash();
    }

    /* Scenario 1: mixed shapes (sphere, capsule, box, cylinder, cone) dropping into a walled bowl */
    static UInt64 RunFixedScenarioMixedBowl( CIPhysicsParallelExecutor* exec, UInt32 steps, UInt32& outOverflow )
    {
        CPhysicsWorldSettingsFixed settings;
        settings.SetExecutor( exec );
        settings.SetEnableSleep( false );
        CPhysicsWorldFixed world( settings );

        // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
        TPhysicsShapeFixedPtr floorShape( GUCEF_NEW CPhysicsPlaneShapeFixed( TVec3F( Fx( 0.0 ), Fx( 1.0 ), Fx( 0.0 ) ), Fx( 0.0 ) ) );
        // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
        TPhysicsShapeFixedPtr wallShape( GUCEF_NEW CPhysicsBoxShapeFixed( TVec3F( Fx( 0.2 ), Fx( 1.5 ), Fx( 3.0 ) ) ) );
        // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
        TPhysicsShapeFixedPtr sSphere( GUCEF_NEW CPhysicsSphereShapeFixed( Fx( 0.35 ) ) );
        // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
        TPhysicsShapeFixedPtr sCapsule( GUCEF_NEW CPhysicsCapsuleShapeFixed( Fx( 0.25 ), Fx( 0.3 ) ) );
        // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
        TPhysicsShapeFixedPtr sBox( GUCEF_NEW CPhysicsBoxShapeFixed( TVec3F( Fx( 0.3 ), Fx( 0.3 ), Fx( 0.3 ) ) ) );
        // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
        TPhysicsShapeFixedPtr sCyl( GUCEF_NEW CPhysicsCylinderShapeFixed( Fx( 0.25 ), Fx( 0.35 ) ) );
        // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
        TPhysicsShapeFixedPtr sCone( GUCEF_NEW CPhysicsConeShapeFixed( Fx( 0.3 ), Fx( 0.6 ) ) );

        CPhysicsBodyFixed floorBody, wallL, wallR;
        CPhysicsBodyDescFixed fd( PHYSICSBODYTYPE_STATIC );
        fd.AddCollider( CPhysicsColliderDescFixed( floorShape ) );
        world.AddBody( floorBody, fd );

        CPhysicsBodyDescFixed wl( PHYSICSBODYTYPE_STATIC );
        wl.m_initialTransform.position = TVec3F( Fx( -2.2 ), Fx( 1.5 ), Fx( 0.0 ) );
        wl.AddCollider( CPhysicsColliderDescFixed( wallShape ) );
        world.AddBody( wallL, wl );

        CPhysicsBodyDescFixed wr( PHYSICSBODYTYPE_STATIC );
        wr.m_initialTransform.position = TVec3F( Fx( 2.2 ), Fx( 1.5 ), Fx( 0.0 ) );
        wr.AddCollider( CPhysicsColliderDescFixed( wallShape ) );
        world.AddBody( wallR, wr );

        TPhysicsShapeFixedPtr shapes[ 5 ] = { sSphere, sCapsule, sBox, sCyl, sCone };
        CPhysicsBodyFixed items[ 5 ];
        for ( UInt32 i = 0U; i < 5U; ++i )
        {
            CPhysicsBodyDescFixed bd( PHYSICSBODYTYPE_DYNAMIC );
            bd.m_initialTransform.position = TVec3F( Fx( -1.0 + static_cast< Float64 >( i ) * 0.5 ), Fx( 1.2 + static_cast< Float64 >( i ) * 0.4 ), Fx( 0.0 ) );
            bd.m_linearVelocity = TVec3F( Fx( ( i % 2U == 0U ) ? 0.8 : -0.8 ), Fx( 0.0 ), Fx( 0.0 ) );
            bd.m_userId = static_cast< UInt64 >( 10U + i );
            bd.AddCollider( CPhysicsColliderDescFixed( shapes[ i ] ) );
            world.AddBody( items[ i ], bd );
        }

        const TFix dt = Fx( 1.0 / 60.0 );
        outOverflow = 0U;
        for ( UInt32 s = 0U; s < steps; ++s )
        {
            world.Step( dt );
            outOverflow += world.GetStepStatistics().m_fixedOverflowCount;
        }
        return world.ComputeStateHash();
    }

    /* Scenario 2: 3-link ragdoll chain with cone-twist joints */
    static UInt64 RunFixedScenarioRagdollChain( CIPhysicsParallelExecutor* exec, UInt32 steps, UInt32& outOverflow )
    {
        CPhysicsWorldSettingsFixed settings;
        settings.SetExecutor( exec );
        settings.SetEnableSleep( false );
        CPhysicsWorldFixed world( settings );

        // GUCEF_ALLOC_JUSTIFIED: shared shape owned by CTSharedPtr
        TPhysicsShapeFixedPtr linkShape( GUCEF_NEW CPhysicsCapsuleShapeFixed( Fx( 0.15 ), Fx( 0.35 ) ) );

        CPhysicsBodyFixed anchor, links[ 3 ];
        CPhysicsBodyDescFixed ad( PHYSICSBODYTYPE_STATIC );
        ad.m_initialTransform.position = TVec3F( Fx( 0.0 ), Fx( 5.0 ), Fx( 0.0 ) );
        world.AddBody( anchor, ad );

        for ( UInt32 i = 0U; i < 3U; ++i )
        {
            CPhysicsBodyDescFixed ld( PHYSICSBODYTYPE_DYNAMIC );
            ld.m_initialTransform.position = TVec3F( Fx( static_cast< Float64 >( i + 1U ) * 0.9 ), Fx( 5.0 ), Fx( 0.0 ) );
            ld.m_userId = static_cast< UInt64 >( 20U + i );
            ld.AddCollider( CPhysicsColliderDescFixed( linkShape ) );
            world.AddBody( links[ i ], ld );

            CTConeTwistJointDesc< TFix > jd;
            jd.m_bodyIdA = ( i == 0U ) ? anchor.GetId() : links[ i - 1U ].GetId();
            jd.m_bodyIdB = links[ i ].GetId();
            jd.m_localAnchorA = ( i == 0U ) ? TVec3F( Fx( 0.0 ), Fx( 0.0 ), Fx( 0.0 ) ) : TVec3F( Fx( 0.45 ), Fx( 0.0 ), Fx( 0.0 ) );
            jd.m_localAnchorB = TVec3F( Fx( -0.45 ), Fx( 0.0 ), Fx( 0.0 ) );
            jd.m_swingLimitY = Fx( 0.7 );
            jd.m_swingLimitZ = Fx( 0.7 );
            jd.m_twistMin = Fx( -0.4 );
            jd.m_twistMax = Fx( 0.4 );
            jd.m_enableSwingLimit = true;
            jd.m_enableTwistLimit = true;
            world.AddJoint( jd );
        }

        const TFix dt = Fx( 1.0 / 60.0 );
        outOverflow = 0U;
        for ( UInt32 s = 0U; s < steps; ++s )
        {
            world.Step( dt );
            outOverflow += world.GetStepStatistics().m_fixedOverflowCount;
        }
        return world.ComputeStateHash();
    }

    /* Scenario 3: kinematic character controller walking through dynamic debris */
    static UInt64 RunFixedScenarioCharacterDebris( CIPhysicsParallelExecutor* exec, UInt32 steps, UInt32& outOverflow )
    {
        CPhysicsWorldSettingsFixed settings;
        settings.SetExecutor( exec );
        settings.SetEnableSleep( false );
        CPhysicsWorldFixed world( settings );

        // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
        TPhysicsShapeFixedPtr floorShape( GUCEF_NEW CPhysicsPlaneShapeFixed( TVec3F( Fx( 0.0 ), Fx( 1.0 ), Fx( 0.0 ) ), Fx( 0.0 ) ) );
        // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
        TPhysicsShapeFixedPtr boxShape( GUCEF_NEW CPhysicsBoxShapeFixed( TVec3F( Fx( 0.3 ), Fx( 0.3 ), Fx( 0.3 ) ) ) );

        CPhysicsBodyFixed floorBody;
        CPhysicsBodyDescFixed fd( PHYSICSBODYTYPE_STATIC );
        fd.AddCollider( CPhysicsColliderDescFixed( floorShape ) );
        world.AddBody( floorBody, fd );

        CPhysicsBodyFixed debris[ 3 ];
        for ( UInt32 i = 0U; i < 3U; ++i )
        {
            CPhysicsBodyDescFixed dd( PHYSICSBODYTYPE_DYNAMIC );
            dd.m_initialTransform.position = TVec3F( Fx( 1.2 + static_cast< Float64 >( i ) * 0.8 ), Fx( 0.35 ), Fx( 0.0 ) );
            dd.m_userId = static_cast< UInt64 >( 30U + i );
            dd.AddCollider( CPhysicsColliderDescFixed( boxShape ) );
            world.AddBody( debris[ i ], dd );
        }

        CCharacterControllerFixed cc;
        CCharacterControllerSettingsFixed cs;
        cc.Init( world, cs, TVec3F( Fx( 0.0 ), Fx( 0.92 ), Fx( 0.0 ) ), 99ULL );

        const TFix dt = Fx( 1.0 / 60.0 );
        SCharacterMoveResult< TFix, TFix > moveRes;
        outOverflow = 0U;
        for ( UInt32 s = 0U; s < steps; ++s )
        {
            cc.Update( TVec3F( Fx( 2.0 ), Fx( -1.0 ), Fx( 0.0 ) ), dt, moveRes );
            world.Step( dt );
            outOverflow += world.GetStepStatistics().m_fixedOverflowCount;
        }
        return world.ComputeStateHash();
    }

    /* Scenario 4: sensor field with fast bullet projectiles */
    static UInt64 RunFixedScenarioSensorBullets( CIPhysicsParallelExecutor* exec, UInt32 steps, UInt32& outOverflow )
    {
        CPhysicsWorldSettingsFixed settings;
        settings.SetExecutor( exec );
        settings.SetEnableSleep( false );
        settings.SetEnableContinuous( true );
        CPhysicsWorldFixed world( settings );

        // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
        TPhysicsShapeFixedPtr sensorShape( GUCEF_NEW CPhysicsBoxShapeFixed( TVec3F( Fx( 1.0 ), Fx( 2.0 ), Fx( 2.0 ) ) ) );
        // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
        TPhysicsShapeFixedPtr wallShape( GUCEF_NEW CPhysicsBoxShapeFixed( TVec3F( Fx( 0.1 ), Fx( 2.0 ), Fx( 2.0 ) ) ) );
        // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
        TPhysicsShapeFixedPtr bulletShape( GUCEF_NEW CPhysicsSphereShapeFixed( Fx( 0.1 ) ) );

        CPhysicsBodyFixed sensorBody, wallBody;
        CPhysicsBodyDescFixed sd( PHYSICSBODYTYPE_STATIC );
        sd.m_initialTransform.position = TVec3F( Fx( 3.0 ), Fx( 0.0 ), Fx( 0.0 ) );
        CPhysicsColliderDescFixed sc( sensorShape );
        sc.m_flags |= PHYSICSCOLLIDER_SENSOR | PHYSICSCOLLIDER_SENSOR_EVENTS;
        sd.AddCollider( sc );
        world.AddBody( sensorBody, sd );

        CPhysicsBodyDescFixed wd( PHYSICSBODYTYPE_STATIC );
        wd.m_initialTransform.position = TVec3F( Fx( 6.0 ), Fx( 0.0 ), Fx( 0.0 ) );
        wd.AddCollider( CPhysicsColliderDescFixed( wallShape ) );
        world.AddBody( wallBody, wd );

        CPhysicsBodyFixed bullets[ 2 ];
        for ( UInt32 i = 0U; i < 2U; ++i )
        {
            CPhysicsBodyDescFixed bd( PHYSICSBODYTYPE_DYNAMIC );
            bd.m_initialTransform.position = TVec3F( Fx( 0.0 ), Fx( -0.3 + static_cast< Float64 >( i ) * 0.6 ), Fx( 0.0 ) );
            bd.m_linearVelocity = TVec3F( Fx( 60.0 ), Fx( 0.0 ), Fx( 0.0 ) );
            bd.m_gravityScale = Fx( 0.0 );
            bd.m_motionQuality = PHYSICSMOTION_LINEAR_CAST;
            bd.m_flags |= PHYSICSBODY_BULLET;
            bd.m_userId = static_cast< UInt64 >( 40U + i );
            bd.AddCollider( CPhysicsColliderDescFixed( bulletShape ) );
            world.AddBody( bullets[ i ], bd );
        }

        const TFix dt = Fx( 1.0 / 60.0 );
        outOverflow = 0U;
        for ( UInt32 s = 0U; s < steps; ++s )
        {
            world.Step( dt );
            outOverflow += world.GetStepStatistics().m_fixedOverflowCount;
        }
        return world.ComputeStateHash();
    }

    template < typename TWorld, typename TSettings, typename TBody, typename TBodyDesc, typename TColliderDesc, typename TBoxShape, typename TPlaneShape, typename TValue >
    static void BuildSnapshotScene( TWorld& world,
                                    TBody& floorBody,
                                    TBody& bodyA,
                                    TBody& bodyB,
                                    const TValue& halfSize,
                                    const TValue& yA,
                                    const TValue& yB )
    {
        typedef CTPhysicsKindTraits< TValue > TK;
        typedef MATH::CTVector3D< TValue > TV;
        typedef typename CTPhysicsShape< TValue >::TPhysicsShapePtr TSP;

        // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
        TSP floorShape( GUCEF_NEW TPlaneShape( TV( TK::FromFloat64( 0.0 ), TK::FromFloat64( 1.0 ), TK::FromFloat64( 0.0 ) ), TK::FromFloat64( 0.0 ) ) );
        // GUCEF_ALLOC_JUSTIFIED: shared shapes owned by CTSharedPtr
        TSP boxShape( GUCEF_NEW TBoxShape( TV( halfSize, halfSize, halfSize ) ) );

        TBodyDesc fd( PHYSICSBODYTYPE_STATIC );
        fd.m_userId = 1ULL;
        fd.AddCollider( TColliderDesc( floorShape ) );
        world.AddBody( floorBody, fd );

        TBodyDesc da( PHYSICSBODYTYPE_DYNAMIC );
        da.m_userId = 2ULL;
        da.m_initialTransform.position = TV( TK::FromFloat64( 0.0 ), yA, TK::FromFloat64( 0.0 ) );
        da.AddCollider( TColliderDesc( boxShape ) );
        world.AddBody( bodyA, da );

        TBodyDesc db( PHYSICSBODYTYPE_DYNAMIC );
        db.m_userId = 3ULL;
        db.m_initialTransform.position = TV( TK::FromFloat64( 0.0 ), yB, TK::FromFloat64( 0.0 ) );
        db.AddCollider( TColliderDesc( boxShape ) );
        world.AddBody( bodyB, db );

        CTBallJointDesc< TValue > jd;
        jd.m_bodyIdA = bodyA.GetId();
        jd.m_bodyIdB = bodyB.GetId();
        jd.m_localAnchorA = TV( TK::FromFloat64( 0.0 ), TK::FromFloat64( 0.5 ), TK::FromFloat64( 0.0 ) );
        jd.m_localAnchorB = TV( TK::FromFloat64( 0.0 ), TK::FromFloat64( -0.5 ), TK::FromFloat64( 0.0 ) );
        jd.m_collideConnected = true;
        world.AddJoint( jd );
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      TEST SUITE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformDeterminismTests( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "gucefPHYSICS - Determinism" );

    GUCEF_TESTFW_TESTCASE( "5 seeded Q32.32 scenarios match across 0/1/2/4 workers with zero fixed overflow" )
        try
        {
            const UInt32 steps = 60U;
            const UInt32 workerCounts[ 4 ] = { 0U, 1U, 2U, 4U };
            CPhysicsSerialExecutor serialExec;

            for ( UInt32 scen = 0U; scen < 5U; ++scen )
            {
                UInt64 refHash = 0ULL;
                for ( UInt32 w = 0U; w < 4U; ++w )
                {
                    CPhysicsTaskPoolExecutor poolExec( workerCounts[ w ] > 0U ? workerCounts[ w ] : 1U );
                    CIPhysicsParallelExecutor* exec = ( workerCounts[ w ] == 0U )
                        ? static_cast< CIPhysicsParallelExecutor* >( &serialExec )
                        : static_cast< CIPhysicsParallelExecutor* >( &poolExec );
                    UInt32 overflow = 0U;
                    UInt64 h = 0ULL;
                    switch ( scen )
                    {
                        case 0U: h = CDeterminismTestHelper::RunFixedScenarioPyramid( exec, steps, overflow ); break;
                        case 1U: h = CDeterminismTestHelper::RunFixedScenarioMixedBowl( exec, steps, overflow ); break;
                        case 2U: h = CDeterminismTestHelper::RunFixedScenarioRagdollChain( exec, steps, overflow ); break;
                        case 3U: h = CDeterminismTestHelper::RunFixedScenarioCharacterDebris( exec, steps, overflow ); break;
                        case 4U: h = CDeterminismTestHelper::RunFixedScenarioSensorBullets( exec, steps, overflow ); break;
                        default: break;
                    }
                    GUCEF_TESTFW_ASSERT_TRUE( overflow == 0U );
                    if ( w == 0U )
                        refHash = h;
                    else
                        GUCEF_TESTFW_ASSERT_TRUE( h == refHash );
                }
            }
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Binary snapshot exactness at k in {0, 1, 15, 60} continued to step 90 (Fixed and F32)" )
        try
        {
            const UInt32 ks[ 4 ] = { 0U, 1U, 15U, 60U };
            const UInt32 endStep = 90U;

            /* Q32.32 Fixed */
            {
                const MATH::TFixed32_32 dt = CDeterminismTestHelper::Fx( 1.0 / 60.0 );
                for ( UInt32 ki = 0U; ki < 4U; ++ki )
                {
                    const UInt32 k = ks[ ki ];
                    CPhysicsWorldSettingsFixed s1;
                    s1.SetEnableSleep( false );
                    CPhysicsWorldFixed w1( s1 );
                    CPhysicsBodyFixed f1, a1, b1;
                    CDeterminismTestHelper::BuildSnapshotScene< CPhysicsWorldFixed, CPhysicsWorldSettingsFixed, CPhysicsBodyFixed, CPhysicsBodyDescFixed, CPhysicsColliderDescFixed, CPhysicsBoxShapeFixed, CPhysicsPlaneShapeFixed, MATH::TFixed32_32 >(
                        w1, f1, a1, b1, CDeterminismTestHelper::Fx( 0.4 ), CDeterminismTestHelper::Fx( 1.0 ), CDeterminismTestHelper::Fx( 2.0 ) );

                    for ( UInt32 s = 0U; s < k; ++s )
                        w1.Step( dt );

                    CORE::CDynamicBuffer snap;
                    GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == w1.WriteState( snap ) );

                    for ( UInt32 s = k; s < endStep; ++s )
                        w1.Step( dt );
                    const UInt64 expectedHash = w1.ComputeStateHash();

                    CPhysicsWorldSettingsFixed s2;
                    s2.SetEnableSleep( false );
                    CPhysicsWorldFixed w2( s2 );
                    CPhysicsBodyFixed f2, a2, b2;
                    CDeterminismTestHelper::BuildSnapshotScene< CPhysicsWorldFixed, CPhysicsWorldSettingsFixed, CPhysicsBodyFixed, CPhysicsBodyDescFixed, CPhysicsColliderDescFixed, CPhysicsBoxShapeFixed, CPhysicsPlaneShapeFixed, MATH::TFixed32_32 >(
                        w2, f2, a2, b2, CDeterminismTestHelper::Fx( 0.4 ), CDeterminismTestHelper::Fx( 1.0 ), CDeterminismTestHelper::Fx( 2.0 ) );
                    GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == w2.ReadState( snap ) );

                    for ( UInt32 s = k; s < endStep; ++s )
                        w2.Step( dt );
                    GUCEF_TESTFW_ASSERT_TRUE( w2.ComputeStateHash() == expectedHash );
                }
            }

            /* Float32 */
            {
                const Float32 dt = 1.0f / 60.0f;
                for ( UInt32 ki = 0U; ki < 4U; ++ki )
                {
                    const UInt32 k = ks[ ki ];
                    CPhysicsWorldSettings s1;
                    s1.SetEnableSleep( false );
                    CPhysicsWorld w1( s1 );
                    CPhysicsBody f1, a1, b1;
                    CDeterminismTestHelper::BuildSnapshotScene< CPhysicsWorld, CPhysicsWorldSettings, CPhysicsBody, CPhysicsBodyDesc, CPhysicsColliderDesc, CPhysicsBoxShape, CPhysicsPlaneShape, Float32 >(
                        w1, f1, a1, b1, 0.4f, 1.0f, 2.0f );

                    for ( UInt32 s = 0U; s < k; ++s )
                        w1.Step( dt );

                    CORE::CDynamicBuffer snap;
                    GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == w1.WriteState( snap ) );

                    for ( UInt32 s = k; s < endStep; ++s )
                        w1.Step( dt );
                    const UInt64 expectedHash = w1.ComputeStateHash();

                    CPhysicsWorldSettings s2;
                    s2.SetEnableSleep( false );
                    CPhysicsWorld w2( s2 );
                    CPhysicsBody f2, a2, b2;
                    CDeterminismTestHelper::BuildSnapshotScene< CPhysicsWorld, CPhysicsWorldSettings, CPhysicsBody, CPhysicsBodyDesc, CPhysicsColliderDesc, CPhysicsBoxShape, CPhysicsPlaneShape, Float32 >(
                        w2, f2, a2, b2, 0.4f, 1.0f, 2.0f );
                    GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == w2.ReadState( snap ) );

                    for ( UInt32 s = k; s < endStep; ++s )
                        w2.Step( dt );
                    GUCEF_TESTFW_ASSERT_TRUE( w2.ComputeStateHash() == expectedHash );
                }
            }
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Same-binary F32 and F64 determinism across 0/1/2/4 workers" )
        try
        {
            const UInt32 workerCounts[ 4 ] = { 0U, 1U, 2U, 4U };
            CPhysicsSerialExecutor serialExec;

            /* F32 */
            UInt64 ref32 = 0ULL;
            for ( UInt32 w = 0U; w < 4U; ++w )
            {
                CPhysicsTaskPoolExecutor poolExec( workerCounts[ w ] > 0U ? workerCounts[ w ] : 1U );
                CPhysicsWorldSettings s;
                s.SetEnableSleep( false );
                s.SetExecutor( workerCounts[ w ] == 0U ? static_cast< CIPhysicsParallelExecutor* >( &serialExec ) : static_cast< CIPhysicsParallelExecutor* >( &poolExec ) );
                CPhysicsWorld world( s );
                CPhysicsBody f, a, b;
                CDeterminismTestHelper::BuildSnapshotScene< CPhysicsWorld, CPhysicsWorldSettings, CPhysicsBody, CPhysicsBodyDesc, CPhysicsColliderDesc, CPhysicsBoxShape, CPhysicsPlaneShape, Float32 >(
                    world, f, a, b, 0.4f, 1.5f, 2.5f );
                for ( UInt32 st = 0U; st < 60U; ++st )
                    world.Step( 1.0f / 60.0f );
                const UInt64 h = world.ComputeStateHash();
                if ( w == 0U )
                    ref32 = h;
                else
                    GUCEF_TESTFW_ASSERT_TRUE( h == ref32 );
            }

            /* F64 */
            UInt64 ref64 = 0ULL;
            for ( UInt32 w = 0U; w < 4U; ++w )
            {
                CPhysicsTaskPoolExecutor poolExec( workerCounts[ w ] > 0U ? workerCounts[ w ] : 1U );
                CPhysicsWorldSettings64 s;
                s.SetEnableSleep( false );
                s.SetExecutor( workerCounts[ w ] == 0U ? static_cast< CIPhysicsParallelExecutor* >( &serialExec ) : static_cast< CIPhysicsParallelExecutor* >( &poolExec ) );
                CPhysicsWorld64 world( s );
                CPhysicsBody64 f, a, b;
                CDeterminismTestHelper::BuildSnapshotScene< CPhysicsWorld64, CPhysicsWorldSettings64, CPhysicsBody64, CPhysicsBodyDesc64, CPhysicsColliderDesc64, CPhysicsBoxShape64, CPhysicsPlaneShape64, Float64 >(
                    world, f, a, b, 0.4, 1.5, 2.5 );
                for ( UInt32 st = 0U; st < 60U; ++st )
                    world.Step( 1.0 / 60.0 );
                const UInt64 h = world.ComputeStateHash();
                if ( w == 0U )
                    ref64 = h;
                else
                    GUCEF_TESTFW_ASSERT_TRUE( h == ref64 );
            }
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}
