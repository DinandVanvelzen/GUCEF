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

#include "TestForceFieldsBuoyancyVehicles.h"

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

class CWaveP8TestHelper
{
    public:

    static UInt64 RunFixedVehicleHash( void )
    {
        typedef MATH::TFixed32_32 TFix;
        typedef CTPhysicsKindTraits< TFix > TK;
        typedef MATH::CTVector3D< TFix > TVec;

        CPhysicsWorldSettingsFixed settings;
        settings.SetGravity( TVec( TK::FromFloat64( 0.0 ), TK::FromFloat64( -9.81 ), TK::FromFloat64( 0.0 ) ) );
        settings.SetEnableSleep( false );
        CPhysicsWorldFixed world( settings );

        // GUCEF_ALLOC_JUSTIFIED: shared shape owned by CTSharedPtr
        TPhysicsShapeFixedPtr floorShape( GUCEF_NEW CPhysicsBoxShapeFixed( TVec( TK::FromFloat64( 50.0 ), TK::FromFloat64( 0.5 ), TK::FromFloat64( 50.0 ) ) ) );
        CPhysicsBodyFixed floorBody;
        CPhysicsBodyDescFixed fd( PHYSICSBODYTYPE_STATIC );
        fd.AddCollider( CPhysicsColliderDescFixed( floorShape ) );
        fd.m_initialTransform.position = TVec( TK::FromFloat64( 0.0 ), TK::FromFloat64( -0.5 ), TK::FromFloat64( 0.0 ) );
        world.AddBody( floorBody, fd );

        // GUCEF_ALLOC_JUSTIFIED: shared shape owned by CTSharedPtr
        TPhysicsShapeFixedPtr chassisShape( GUCEF_NEW CPhysicsBoxShapeFixed( TVec( TK::FromFloat64( 0.9 ), TK::FromFloat64( 0.4 ), TK::FromFloat64( 2.0 ) ) ) );
        CPhysicsBodyFixed chassis;
        CPhysicsBodyDescFixed cd( PHYSICSBODYTYPE_DYNAMIC );
        CPhysicsColliderDescFixed ccol( chassisShape );
        ccol.m_material.m_density = TK::FromFloat64( 200.0 );
        cd.AddCollider( ccol );
        cd.m_initialTransform.position = TVec( TK::FromFloat64( 0.0 ), TK::FromFloat64( 0.8 ), TK::FromFloat64( 0.0 ) );
        world.AddBody( chassis, cd );

        CPhysicsVehicleFixed veh;
        veh.SetChassisBodyId( chassis.GetId() );
        const Float64 wx[ 4 ] = { -0.8, 0.8, -0.8, 0.8 };
        const Float64 wz[ 4 ] = { 1.3, 1.3, -1.3, -1.3 };
        for ( UInt32 i = 0; i < 4U; ++i )
        {
            SPhysicsWheelDesc< TFix > wd;
            wd.m_localAttachment = TVec( TK::FromFloat64( wx[ i ] ), TK::FromFloat64( -0.2 ), TK::FromFloat64( wz[ i ] ) );
            wd.m_steerFactor = ( i < 2U ) ? TK::FromFloat64( 1.0 ) : TK::FromFloat64( 0.0 );
            wd.m_isDriven = ( i >= 2U );
            veh.AddWheel( wd );
        }
        veh.SetControls( TK::FromFloat64( 0.5 ), TK::FromFloat64( 0.0 ), TK::FromFloat64( 0.0 ), TK::FromFloat64( 0.1 ) );

        const TFix dt = TK::FromFloat64( 1.0 / 60.0 );
        for ( UInt32 step = 0; step < 20U; ++step )
        {
            veh.Step( world, dt );
            world.Step( dt );
        }
        return veh.ComputeStateHash() ^ world.ComputeStateHash();
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformForceFieldsBuoyancyVehiclesTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefPHYSICS - ForceFieldsBuoyancyVehicles" );

    GUCEF_TESTFW_TESTCASE( "ForceFieldsAndAreaOverrides" )
    {
        try
        {
            /* 1) Sphere falloff accuracy */
            SPhysicsForceFieldDesc< Float32, Float32 > spDesc;
            spDesc.m_shape = PHYSICSFIELD_SPHERE;
            spDesc.m_falloff = PHYSICSFALLOFF_LINEAR;
            spDesc.m_radius = 10.0f;
            spDesc.m_channels = PHYSICSFIELDCHANNEL_LINEAR_FORCE | PHYSICSFIELDCHANNEL_STRAIN_DAMAGE;
            spDesc.m_linearForce = MATH::CTVector3D< Float32 >( 100.0f, 0.0f, 0.0f );
            spDesc.m_strainMagnitude = 50.0f;
            CTPhysicsForceField< Float32, Float32 > spField( 1U, spDesc );

            SPhysicsForceFieldSample< Float32 > sample;
            GUCEF_TESTFW_ASSERT_TRUE( spField.EvaluatePoint( MATH::CTVector3D< Float32 >( 5.0f, 0.0f, 0.0f ), MATH::CTVector3D< Float32 >(), sample ) );
            GUCEF_TESTFW_ASSERT_TRUE( fabsf( sample.force.x - 50.0f ) < 1e-3f );
            GUCEF_TESTFW_ASSERT_TRUE( fabsf( sample.strain - 25.0f ) < 1e-3f );

            sample = SPhysicsForceFieldSample< Float32 >();
            spField.GetDescMutable().m_falloff = PHYSICSFALLOFF_QUADRATIC;
            GUCEF_TESTFW_ASSERT_TRUE( spField.EvaluatePoint( MATH::CTVector3D< Float32 >( 5.0f, 0.0f, 0.0f ), MATH::CTVector3D< Float32 >(), sample ) );
            GUCEF_TESTFW_ASSERT_TRUE( fabsf( sample.force.x - 25.0f ) < 1e-3f );

            /* 2) Manager priority override + ENTER / EXIT events */
            CPhysicsWorldSettings settings;
            settings.SetGravity( MATH::CTVector3D< Float32 >( 0.0f, -9.81f, 0.0f ) );
            settings.SetEnableSleep( false );
            CPhysicsWorld world( settings );

            // GUCEF_ALLOC_JUSTIFIED: shared shape owned by CTSharedPtr
            TPhysicsShapePtr sphereShape( GUCEF_NEW CPhysicsSphereShape( 0.5f ) );
            CPhysicsBody body;
            CPhysicsBodyDesc bd( PHYSICSBODYTYPE_DYNAMIC );
            bd.AddCollider( CPhysicsColliderDesc( sphereShape ) );
            bd.m_initialTransform.position = MATH::CTVector3D< Float32 >( 0.0f, 0.0f, 0.0f );
            world.AddBody( body, bd );

            CTPhysicsForceFieldManager< Float32, Float32 > mgr;
            SPhysicsForceFieldDesc< Float32, Float32 > lowBox;
            lowBox.m_shape = PHYSICSFIELD_BOX;
            lowBox.m_halfExtents = MATH::CTVector3D< Float32 >( 2.0f, 2.0f, 2.0f );
            lowBox.m_priority = 1;
            lowBox.m_isOverride = true;
            lowBox.m_channels = PHYSICSFIELDCHANNEL_GRAVITY_OVERRIDE | PHYSICSFIELDCHANNEL_DAMPING_OVERRIDE;
            lowBox.m_gravityOverride = MATH::CTVector3D< Float32 >( 0.0f, 5.0f, 0.0f );
            lowBox.m_linearDampingOverride = 0.25f;
            lowBox.m_angularDampingOverride = 0.5f;
            mgr.AddField( lowBox );

            SPhysicsForceFieldDesc< Float32, Float32 > highBox = lowBox;
            highBox.m_priority = 10;
            highBox.m_gravityOverride = MATH::CTVector3D< Float32 >( 0.0f, 2.0f, 0.0f );
            highBox.m_linearDampingOverride = 0.75f;
            const UInt32 highId = mgr.AddField( highBox );

            SPhysicsForceFieldSample< Float32 > ptSample;
            mgr.EvaluateAtPoint( MATH::CTVector3D< Float32 >( 0.0f, 0.0f, 0.0f ), MATH::CTVector3D< Float32 >(), 0xFFFFFFFFFFFFFFFFULL, ptSample );
            GUCEF_TESTFW_ASSERT_TRUE( ptSample.hasGravityOverride );
            GUCEF_TESTFW_ASSERT_TRUE( fabsf( ptSample.gravityOverride.y - 2.0f ) < 1e-4f );
            GUCEF_TESTFW_ASSERT_TRUE( fabsf( ptSample.linearDampingOverride - 0.75f ) < 1e-4f );

            GUCEF::vector< SPhysicsObjectId > ids;
            ids.push_back( body.GetId() );
            GUCEF::vector< SPhysicsAreaEventRecord > events;
            mgr.ApplyToWorld( world, ids, 0xFFFFFFFFFFFFFFFFULL, events );
            GUCEF_TESTFW_ASSERT_TRUE( events.size() == 2U );
            GUCEF_TESTFW_ASSERT_TRUE( events[ 0 ].eventType == PHYSICSAREA_ENTER );

            /* Move body out of highBox and lowBox -> expect EXIT events */
            MATH::CTTransform3D< Float32, Float32 > outXf = body.GetTransform();
            outXf.position = MATH::CTVector3D< Float32 >( 20.0f, 0.0f, 0.0f );
            body.SetTransform( outXf );
            mgr.ApplyToWorld( world, ids, 0xFFFFFFFFFFFFFFFFULL, events );
            GUCEF_TESTFW_ASSERT_TRUE( events.size() == 2U );
            GUCEF_TESTFW_ASSERT_TRUE( events[ 0 ].eventType == PHYSICSAREA_EXIT );
            GUCEF_TESTFW_ASSERT_TRUE( mgr.RemoveField( highId ) );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "BuoyancyAndAerodynamics" )
    {
        try
        {
            const MATH::CTVector3D< Float32 > grav( 0.0f, -9.81f, 0.0f );
            CTPhysicsWaterPlaneQuery< Float32, Float32 > water( 0.0f, MATH::CTVector3D< Float32 >() );

            /* Half-density 1m cube (rho_obj = 500 kg/m^3 in 1000 kg/m^3 water) floats at y = 0.0 (50% submerged) */
            CPhysicsWorldSettings settings;
            settings.SetGravity( grav );
            settings.SetEnableSleep( false );
            CPhysicsWorld world( settings );

            // GUCEF_ALLOC_JUSTIFIED: shared shape owned by CTSharedPtr
            TPhysicsShapePtr cubeShape( GUCEF_NEW CPhysicsBoxShape( MATH::CTVector3D< Float32 >( 0.5f, 0.5f, 0.5f ) ) );
            CPhysicsBody box;
            CPhysicsBodyDesc bd( PHYSICSBODYTYPE_DYNAMIC );
            CPhysicsColliderDesc col( cubeShape );
            col.m_material.m_density = 500.0f;
            bd.AddCollider( col );
            bd.m_initialTransform.position = MATH::CTVector3D< Float32 >( 0.0f, 0.25f, 0.0f );
            world.AddBody( box, bd );

            CPhysicsBuoyancyBody meshBuoy;
            meshBuoy.SetFluidDensity( 1000.0f );
            meshBuoy.SetHydroDrag( 800.0f, 200.0f );
            meshBuoy.SetBoxMesh( MATH::CTVector3D< Float32 >( 0.5f, 0.5f, 0.5f ) );

            const Float32 dt = 1.0f / 60.0f;
            for ( UInt32 step = 0; step < 360U; ++step )
            {
                meshBuoy.ApplyToBody( world, box.GetId(), water, MATH::CTVector3D< Float32 >(), grav );
                world.Step( dt );
            }
            const Float32 eqY = box.GetTransform().position.y;
            GUCEF_TESTFW_ASSERT_TRUE( fabsf( eqY ) < 0.03f ); /* within 3% of 1m box height */

            /* Pontoon integrator gives upward force when submerged */
            CPhysicsBuoyancyBody pontoonBuoy;
            pontoonBuoy.SetFluidDensity( 1000.0f );
            SPhysicsPontoonDesc< Float32 > pt;
            pt.m_radius = 0.5f;
            pontoonBuoy.AddPontoon( pt );
            MATH::CTVector3D< Float32 > pForce, pTorque;
            Float32 pVol = 0.0f;
            MATH::CTTransform3D< Float32, Float32 > halfSubXf;
            halfSubXf.position = MATH::CTVector3D< Float32 >( 0.0f, 0.0f, 0.0f );
            pontoonBuoy.ComputeBuoyancyWrench( halfSubXf, MATH::CTVector3D< Float32 >(), MATH::CTVector3D< Float32 >(), water, grav, pForce, pTorque, pVol );
            const Float32 expectedHalfSphereVol = ( 2.0f / 3.0f ) * 3.14159265f * 0.5f * 0.5f * 0.5f;
            GUCEF_TESTFW_ASSERT_TRUE( fabsf( pVol - expectedHalfSphereVol ) < 1e-3f );
            GUCEF_TESTFW_ASSERT_TRUE( pForce.y > 0.0f );

            /* Aerodynamic foil produces positive lift & drag in pitched headwind */
            CPhysicsBuoyancyBody aero;
            SPhysicsAeroSurfaceDesc< Float32 > wing;
            wing.m_localNormal = MATH::CTVector3D< Float32 >( 0.0f, 0.985f, 0.174f ).Normalized(); /* tilted slightly upward into +Z headwind */
            wing.m_area = 2.0f;
            wing.m_liftSlope = 5.0f;
            aero.AddAeroSurface( wing );
            MATH::CTVector3D< Float32 > aForce, aTorque;
            aero.ComputeAeroWrench( MATH::CTTransform3D< Float32, Float32 >(), MATH::CTVector3D< Float32 >(), MATH::CTVector3D< Float32 >(),
                                    MATH::CTVector3D< Float32 >( 0.0f, 0.0f, -20.0f ), aForce, aTorque );
            GUCEF_TESTFW_ASSERT_TRUE( aForce.y > 10.0f );
            GUCEF_TESTFW_ASSERT_TRUE( aForce.z < -1.0f );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "WheeledAndTrackedVehicles" )
    {
        try
        {
            /* 1) Ackermann steering geometry check */
            Float32 inner = 0.0f, outer = 0.0f;
            CPhysicsVehicle::ComputeAckermannAngles( 0.4f, 2.6f, 1.6f, inner, outer );
            GUCEF_TESTFW_ASSERT_TRUE( inner > outer );
            GUCEF_TESTFW_ASSERT_TRUE( outer > 0.0f );
            const Float32 turnR = 2.6f / tanf( 0.4f );
            GUCEF_TESTFW_ASSERT_TRUE( fabsf( inner - atan2f( 2.6f, turnR - 0.8f ) ) < 1e-4f );
            GUCEF_TESTFW_ASSERT_TRUE( fabsf( outer - atan2f( 2.6f, turnR + 0.8f ) ) < 1e-4f );

            /* 2) Pacejka & Brush tire curve checks */
            SPhysicsTireModelParams< Float32 > pacejka;
            pacejka.m_model = PHYSICSTIRE_PACEJKA;
            Float32 fLong = 0.0f, fLat = 0.0f, mAlign = 0.0f;
            CPhysicsVehicle::EvaluateTireForce( pacejka, 0.15f, 0.1f, 3000.0f, 1.0f, fLong, fLat, mAlign );
            GUCEF_TESTFW_ASSERT_TRUE( fLong > 0.0f );
            GUCEF_TESTFW_ASSERT_TRUE( fLat < 0.0f );
            GUCEF_TESTFW_ASSERT_TRUE( sqrtf( fLong * fLong + fLat * fLat ) <= 3000.0f + 1.0f );

            SPhysicsTireModelParams< Float32 > brush;
            brush.m_model = PHYSICSTIRE_BRUSH;
            CPhysicsVehicle::EvaluateTireForce( brush, 0.15f, 0.1f, 3000.0f, 1.0f, fLong, fLat, mAlign );
            GUCEF_TESTFW_ASSERT_TRUE( fLong > 0.0f );
            GUCEF_TESTFW_ASSERT_TRUE( fLat < 0.0f );

            /* 3) 4-wheel vehicle drives forward stably on flat ground */
            CPhysicsWorldSettings settings;
            settings.SetGravity( MATH::CTVector3D< Float32 >( 0.0f, -9.81f, 0.0f ) );
            settings.SetEnableSleep( false );
            CPhysicsWorld world( settings );

            // GUCEF_ALLOC_JUSTIFIED: shared shape owned by CTSharedPtr
            TPhysicsShapePtr floorShape( GUCEF_NEW CPhysicsBoxShape( MATH::CTVector3D< Float32 >( 100.0f, 0.5f, 100.0f ) ) );
            CPhysicsBody floorBody;
            CPhysicsBodyDesc fd( PHYSICSBODYTYPE_STATIC );
            fd.AddCollider( CPhysicsColliderDesc( floorShape ) );
            fd.m_initialTransform.position = MATH::CTVector3D< Float32 >( 0.0f, -0.5f, 0.0f );
            world.AddBody( floorBody, fd );

            // GUCEF_ALLOC_JUSTIFIED: shared shape owned by CTSharedPtr
            TPhysicsShapePtr chassisShape( GUCEF_NEW CPhysicsBoxShape( MATH::CTVector3D< Float32 >( 0.9f, 0.4f, 2.0f ) ) );
            CPhysicsBody chassis;
            CPhysicsBodyDesc cd( PHYSICSBODYTYPE_DYNAMIC );
            CPhysicsColliderDesc ccol( chassisShape );
            ccol.m_material.m_density = 200.0f;
            cd.AddCollider( ccol );
            cd.m_initialTransform.position = MATH::CTVector3D< Float32 >( 0.0f, 0.8f, 0.0f );
            world.AddBody( chassis, cd );

            CPhysicsVehicle vehicle;
            vehicle.SetChassisBodyId( chassis.GetId() );
            const Float32 wx[ 4 ] = { -0.8f, 0.8f, -0.8f, 0.8f };
            const Float32 wz[ 4 ] = { 1.3f, 1.3f, -1.3f, -1.3f };
            for ( UInt32 i = 0; i < 4U; ++i )
            {
                SPhysicsWheelDesc< Float32 > wd;
                wd.m_localAttachment = MATH::CTVector3D< Float32 >( wx[ i ], -0.2f, wz[ i ] );
                wd.m_steerFactor = ( i < 2U ) ? 1.0f : 0.0f;
                wd.m_isDriven = ( i >= 2U );
                wd.m_antiRollPartnerIndex = ( i % 2U == 0U ) ? static_cast< Int32 >( i + 1U ) : static_cast< Int32 >( i - 1U );
                vehicle.AddWheel( wd );
            }
            vehicle.SetControls( 0.8f, 0.0f, 0.0f, 0.0f );

            const Float32 dt = 1.0f / 60.0f;
            for ( UInt32 step = 0; step < 90U; ++step )
            {
                vehicle.Step( world, dt );
                world.Step( dt );
            }
            GUCEF_TESTFW_ASSERT_TRUE( chassis.GetTransform().position.z > 1.0f );
            GUCEF_TESTFW_ASSERT_TRUE( chassis.GetTransform().position.y > 0.2f );

            /* 4) Tracked vehicle skid-steers under opposing track throttles */
            CPhysicsBody tank;
            CPhysicsBodyDesc td( PHYSICSBODYTYPE_DYNAMIC );
            CPhysicsColliderDesc tcol( chassisShape );
            tcol.m_material.m_density = 250.0f;
            td.AddCollider( tcol );
            td.m_initialTransform.position = MATH::CTVector3D< Float32 >( 20.0f, 0.8f, 0.0f );
            world.AddBody( tank, td );

            CPhysicsTrackedVehicle tracked;
            tracked.SetChassisBodyId( tank.GetId() );
            for ( Int32 i = -1; i <= 1; ++i )
            {
                SPhysicsWheelDesc< Float32 > lw;
                lw.m_localAttachment = MATH::CTVector3D< Float32 >( -0.9f, -0.2f, static_cast< Float32 >( i ) * 1.2f );
                tracked.AddLeftRoadWheel( lw );
                SPhysicsWheelDesc< Float32 > rw = lw;
                rw.m_localAttachment.x = 0.9f;
                tracked.AddRightRoadWheel( rw );
            }
            tracked.SetTrackControls( 1.0f, -1.0f, 0.0f, 0.0f );
            for ( UInt32 step = 0; step < 60U; ++step )
            {
                tracked.Step( world, dt );
                world.Step( dt );
            }
            GUCEF_TESTFW_ASSERT_TRUE( fabsf( tank.GetAngularVelocity().y ) > 0.1f );

            /* 5) Fixed-point Q32.32 vehicle determinism */
            GUCEF_TESTFW_ASSERT_TRUE( CWaveP8TestHelper::RunFixedVehicleHash() == CWaveP8TestHelper::RunFixedVehicleHash() );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    }
    GUCEF_TESTFW_TESTCASE_END
}
