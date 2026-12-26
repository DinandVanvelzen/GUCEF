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

#include "TestFracture.h"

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

class CWaveP10TestHelper
{
    public:

    static UInt64 RunFixedFractureHash( void )
    {
        typedef MATH::TFixed32_32 TFix;
        typedef CTPhysicsKindTraits< TFix > TK;
        typedef MATH::CTVector3D< TFix > TVec;

        const TVec halfExtents( TK::FromFloat64( 1.0 ), TK::FromFloat64( 0.5 ), TK::FromFloat64( 0.5 ) );
        const TFix density = TK::FromFloat64( 500.0 );

        CPhysicsGeometryCollectionFixed sliceCol;
        CPhysicsFractureCookerFixed::FracturePlanarSlice( halfExtents, TVec( TK::FromFloat64( 1.0 ), TK::FromFloat64( 0.0 ), TK::FromFloat64( 0.0 ) ), TK::FromFloat64( 0.0 ), density, sliceCol, 3U );

        GUCEF::vector< TVec > seeds;
        CPhysicsFractureCookerFixed::GenerateUniformSeeds( halfExtents, 6U, 999U, seeds );
        CPhysicsGeometryCollectionFixed vorCol;
        CPhysicsFractureCookerFixed::FractureVoronoi( halfExtents, seeds, density, vorCol, 5U );

        CPhysicsWorldSettingsFixed settings;
        settings.SetGravity( TVec( TK::FromFloat64( 0.0 ), TK::FromFloat64( -9.81 ), TK::FromFloat64( 0.0 ) ) );
        settings.SetEnableSleep( false );
        CPhysicsWorldFixed world( settings );

        MATH::CTTransform3D< TFix, TFix > initXf = MATH::CTTransform3D< TFix, TFix >::Identity();
        initXf.position = TVec( TK::FromFloat64( 0.0 ), TK::FromFloat64( 5.0 ), TK::FromFloat64( 0.0 ) );

        CPhysicsClusterUnionFixed clusterUnion;
        clusterUnion.Initialize( world, vorCol, initXf, TK::FromFloat64( 5.0 ), 16U );
        clusterUnion.ApplyRadialStrain( world, TVec( TK::FromFloat64( 0.0 ), TK::FromFloat64( 5.0 ), TK::FromFloat64( 0.0 ) ), TK::FromFloat64( 2.0 ), TK::FromFloat64( 50.0 ) );

        GUCEF::vector< SPhysicsClusterSplitRecord< TFix > > splits;
        clusterUnion.ProcessFractures( world, splits, 3U );

        const TFix dt = TK::FromFloat64( 1.0 / 60.0 );
        for ( UInt32 s = 0U; s < 10U; ++s )
            world.Step( dt );

        CPhysicsStateHasher hasher;
        hasher.UpdateUInt64( sliceCol.ComputeHash() );
        hasher.UpdateUInt64( vorCol.ComputeHash() );
        hasher.UpdateUInt64( clusterUnion.ComputeStateHash() );
        hasher.UpdateUInt64( world.ComputeStateHash() );
        return hasher.GetHash();
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformFractureTests( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "gucefPHYSICS - Fracture" );

    GUCEF_TESTFW_TESTCASE( "VoronoiAndPlanarFractureCooking" )
        try
        {
            typedef MATH::CTVector3D< Float32 > TVec3;
            const TVec3 he( 1.0f, 1.0f, 1.0f );
            const Float32 sourceVol = 8.0f;

            /* 1. Oblique planar slice */
            CPhysicsGeometryCollection sliceCol;
            const bool sliceOk = CPhysicsFractureCooker::FracturePlanarSlice( he, TVec3( 1.0f, 0.5f, 0.25f ), 0.2f, 1000.0f, sliceCol, 7U );
            GUCEF_TESTFW_ASSERT_TRUE( sliceOk );
            GUCEF_TESTFW_ASSERT_TRUE( sliceCol.GetChunkCount() == 2U );

            bool sawInternalMeta = false;
            for ( UInt32 i = 0U; i < sliceCol.GetChunkCount(); ++i )
            {
                const SPhysicsFractureChunk< Float32 >& ch = sliceCol.GetChunk( i );
                GUCEF_TESTFW_ASSERT_TRUE( ch.m_shape.GetPointerAlways() != GUCEF_NULL );
                GUCEF_TESTFW_ASSERT_TRUE( !ch.m_shape->IsDegenerateFallback() );
                for ( size_t f = 0; f < ch.m_faceMeta.size(); ++f )
                {
                    if ( ch.m_faceMeta[ f ].m_isInternal && ch.m_faceMeta[ f ].m_materialId == 7U )
                        sawInternalMeta = true;
                }
            }
            GUCEF_TESTFW_ASSERT_TRUE( sawInternalMeta );
            const Float32 sliceVol = sliceCol.ComputeTotalRestVolume();
            GUCEF_TESTFW_ASSERT_TRUE( fabsf( sliceVol - sourceVol ) / sourceVol < 0.005f );

            /* 2. Uniform Voronoi fracture (12 seeds) */
            GUCEF::vector< TVec3 > uniSeeds;
            CPhysicsFractureCooker::GenerateUniformSeeds( he, 12U, 2026U, uniSeeds );
            CPhysicsGeometryCollection vorUni;
            GUCEF_TESTFW_ASSERT_TRUE( CPhysicsFractureCooker::FractureVoronoi( he, uniSeeds, 1000.0f, vorUni, 3U ) );
            GUCEF_TESTFW_ASSERT_TRUE( vorUni.GetChunkCount() >= 8U );
            for ( UInt32 i = 0U; i < vorUni.GetChunkCount(); ++i )
                GUCEF_TESTFW_ASSERT_TRUE( !vorUni.GetChunk( i ).m_shape->IsDegenerateFallback() );
            const Float32 vorUniVol = vorUni.ComputeTotalRestVolume();
            GUCEF_TESTFW_ASSERT_TRUE( fabsf( vorUniVol - sourceVol ) / sourceVol < 0.005f );

            /* 3. Radial-impact Voronoi fracture */
            GUCEF::vector< TVec3 > radSeeds;
            CPhysicsFractureCooker::GenerateRadialSeeds( he, TVec3( 0.0f, 0.2f, 0.0f ), 2U, 5U, 77U, radSeeds );
            CPhysicsGeometryCollection vorRad;
            GUCEF_TESTFW_ASSERT_TRUE( CPhysicsFractureCooker::FractureVoronoi( he, radSeeds, 1000.0f, vorRad, 4U ) );
            GUCEF_TESTFW_ASSERT_TRUE( vorRad.GetChunkCount() >= 6U );
            const Float32 vorRadVol = vorRad.ComputeTotalRestVolume();
            GUCEF_TESTFW_ASSERT_TRUE( fabsf( vorRadVol - sourceVol ) / sourceVol < 0.005f );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ConnectivityGraphAndClusterUnionSplit" )
        try
        {
            typedef MATH::CTVector3D< Float32 > TVec3;

            /* Build a 2x1x1 beam fractured into 4 deterministic slices along X */
            GUCEF::vector< TVec3 > beamSeeds;
            beamSeeds.push_back( TVec3( -0.75f, 0.0f, 0.0f ) );
            beamSeeds.push_back( TVec3( -0.25f, 0.0f, 0.0f ) );
            beamSeeds.push_back( TVec3(  0.25f, 0.0f, 0.0f ) );
            beamSeeds.push_back( TVec3(  0.75f, 0.0f, 0.0f ) );

            CPhysicsGeometryCollection beamCol;
            GUCEF_TESTFW_ASSERT_TRUE( CPhysicsFractureCooker::FractureVoronoi( TVec3( 1.0f, 0.5f, 0.5f ), beamSeeds, 100.0f, beamCol, 2U ) );
            GUCEF_TESTFW_ASSERT_TRUE( beamCol.GetChunkCount() == 4U );
            const Float32 totalRestMass = beamCol.ComputeTotalRestMass();

            CPhysicsWorldSettings settings;
            settings.SetGravity( TVec3( 0.0f, -9.81f, 0.0f ) );
            settings.SetEnableSleep( false );
            CPhysicsWorld world( settings );

            MATH::CTTransform3D< Float32, Float32 > initXf = MATH::CTTransform3D< Float32, Float32 >::Identity();
            initXf.position = TVec3( 0.0f, 5.0f, 0.0f );

            CPhysicsClusterUnion clusterUnion;
            GUCEF_TESTFW_ASSERT_TRUE( clusterUnion.Initialize( world, beamCol, initXf, 10.0f, 16U ) );
            GUCEF_TESTFW_ASSERT_TRUE( clusterUnion.GetActiveClusterCount() == 1U );
            const SPhysicsObjectId rootBodyId = clusterUnion.GetCluster( 0U ).m_bodyId;
            const Float32 initialBodyMass = world.GetBodyMassProperties( rootBodyId ).m_mass;
            GUCEF_TESTFW_ASSERT_TRUE( fabsf( initialBodyMass - totalRestMass ) < 5.0f );

            const TVec3 parentLinVel( 0.0f, 2.0f, 0.0f );
            const TVec3 parentAngVel( 0.0f, 3.0f, 0.0f );
            world.SetBodyLinearVelocity( rootBodyId, parentLinVel );
            world.SetBodyAngularVelocity( rootBodyId, parentAngVel );

            /* Inject strain via both force field manager & radial strain */
            CPhysicsForceFieldManager ffMgr;
            SPhysicsForceFieldDesc< Float32, Float32 > ff;
            ff.m_shape = PHYSICSFIELD_SPHERE;
            ff.m_transform.position = TVec3( 0.0f, 5.0f, 0.0f );
            ff.m_radius = 2.0f;
            ff.m_channels = PHYSICSFIELDCHANNEL_STRAIN_DAMAGE;
            ff.m_strainMagnitude = 25.0f;
            ffMgr.AddField( ff );
            clusterUnion.ApplyForceFieldStrain( world, ffMgr );
            clusterUnion.ApplyRadialStrain( world, TVec3( 0.0f, 5.0f, 0.0f ), 1.5f, 40.0f );

            GUCEF::vector< SPhysicsClusterSplitRecord< Float32 > > splits;
            const UInt32 spawned = clusterUnion.ProcessFractures( world, splits, 3U );
            GUCEF_TESTFW_ASSERT_TRUE( spawned >= 1U );
            GUCEF_TESTFW_ASSERT_TRUE( splits.size() >= 1U );
            GUCEF_TESTFW_ASSERT_TRUE( clusterUnion.GetActiveClusterCount() >= 2U );

            const Float32 keptMass = world.GetBodyMassProperties( rootBodyId ).m_mass;
            GUCEF_TESTFW_ASSERT_TRUE( keptMass < initialBodyMass );

            /* Detached cluster velocity must match vParent + wParent x r */
            const SPhysicsActiveCluster< Float32 >& detached = clusterUnion.GetCluster( 1U );
            const TVec3 rChild = world.GetBodyTransform( detached.m_bodyId ).position - initXf.position;
            const TVec3 expectedVel = parentLinVel + parentAngVel.Cross( rChild );
            const TVec3 actualVel = world.GetBodyLinearVelocity( detached.m_bodyId );
            GUCEF_TESTFW_ASSERT_TRUE( ( actualVel - expectedVel ).GetLength() < 0.05f );

            for ( UInt32 s = 0U; s < 15U; ++s )
                world.Step( 1.0f / 60.0f );
            clusterUnion.Clear( &world );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "DebrisBudgetPoolingAndCulling" )
        try
        {
            typedef MATH::CTVector3D< Float32 > TVec3;

            CPhysicsDebrisBudget budget;
            budget.Initialize( 4U, 1.0f, 10.0f, 0.5f );
            GUCEF_TESTFW_ASSERT_TRUE( budget.GetMaxActiveChunks() == 4U );

            for ( UInt32 i = 0U; i < 4U; ++i )
            {
                SPhysicsObjectId id;
                id.index = i + 10U;
                id.generation = 1U;
                SPhysicsObjectId evicted = SPhysicsObjectId::Invalid();
                const UInt32 slot = budget.AcquireSlot( id, i, &evicted );
                GUCEF_TESTFW_ASSERT_TRUE( slot == i );
                GUCEF_TESTFW_ASSERT_TRUE( !evicted.IsValid() );
            }
            GUCEF_TESTFW_ASSERT_TRUE( budget.GetActiveCount() == 4U );
            GUCEF_TESTFW_ASSERT_TRUE( budget.GetEvictionCount() == 0U );

            /* Ring eviction returns oldest bodies in FIFO order */
            for ( UInt32 i = 0U; i < 3U; ++i )
            {
                SPhysicsObjectId id;
                id.index = i + 100U;
                id.generation = 1U;
                SPhysicsObjectId evicted = SPhysicsObjectId::Invalid();
                const UInt32 slot = budget.AcquireSlot( id, i + 10U, &evicted );
                GUCEF_TESTFW_ASSERT_TRUE( slot == i );
                GUCEF_TESTFW_ASSERT_TRUE( evicted.index == i + 10U );
            }
            GUCEF_TESTFW_ASSERT_TRUE( budget.GetEvictionCount() == 3U );
            GUCEF_TESTFW_ASSERT_TRUE( budget.GetActiveCount() == 4U );

            /* Distance & age culling */
            GUCEF::vector< TVec3 > positions( 4U, TVec3( 0.0f, 0.0f, 0.0f ) );
            positions[ 2 ] = TVec3( 25.0f, 0.0f, 0.0f );
            GUCEF::vector< UInt32 > culled;
            budget.Update( 0.5f, TVec3( 0.0f, 0.0f, 0.0f ), positions, culled );
            GUCEF_TESTFW_ASSERT_TRUE( culled.size() == 1U && culled[ 0 ] == 2U );
            GUCEF_TESTFW_ASSERT_TRUE( budget.GetSlot( 2U ).m_culledByDistance );

            budget.Update( 0.6f, TVec3( 0.0f, 0.0f, 0.0f ), positions, culled );
            GUCEF_TESTFW_ASSERT_TRUE( culled.size() == 4U );
            GUCEF_TESTFW_ASSERT_TRUE( budget.GetSlot( 0U ).m_culledByAge );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "FractureFixedPointDeterminism" )
        try
        {
            const UInt64 h1 = CWaveP10TestHelper::RunFixedFractureHash();
            const UInt64 h2 = CWaveP10TestHelper::RunFixedFractureHash();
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
