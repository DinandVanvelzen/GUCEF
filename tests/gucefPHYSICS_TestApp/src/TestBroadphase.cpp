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

#include "TestBroadphase.h"

using namespace GUCEF;
using namespace GUCEF::PHYSICS;

/*-------------------------------------------------------------------------//
//                                                                         //
//      HELPERS                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CBroadphaseTestHelpers
{
    public:

    static UInt32 NextRng( UInt32& state )
    {
        state ^= state << 13;
        state ^= state >> 17;
        state ^= state << 5;
        return state;
    }

    static Float32 NextFloat( UInt32& state, Float32 lo, Float32 hi )
    {
        const Float32 t = static_cast< Float32 >( NextRng( state ) & 0x00FFFFFFU ) / static_cast< Float32 >( 0x01000000U );
        return lo + ( hi - lo ) * t;
    }

    class CTestExclusion : public IBroadphaseExclusionFilter
    {
        public:

        UInt32 m_a;
        UInt32 m_b;

        CTestExclusion( UInt32 a, UInt32 b ) : m_a( a ), m_b( b ) {}
        virtual ~CTestExclusion() GUCEF_VIRTUAL_OVERRIDE {}

        virtual bool IsBodyPairExcluded( UInt32 bodyIndexA, UInt32 bodyIndexB ) const GUCEF_VIRTUAL_OVERRIDE
        {
            return ( bodyIndexA == m_a && bodyIndexB == m_b ) || ( bodyIndexA == m_b && bodyIndexB == m_a );
        }
    };
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformBroadphaseTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefPHYSICS - Broadphase" );

    GUCEF_TESTFW_TESTCASE( "Broadphase matches brute-force overlap over seeded moving proxies" )
        try
        {
            CBroadphase bp;
            bp.Configure( 0.1f, 2.0f );
            CPhysicsLayerMatrix layers;

            const UInt32 proxyCount = 160U;
            GUCEF::vector< UInt32 > keys;
            GUCEF::vector< MATH::CTVector3D< Float32 > > centers;
            GUCEF::vector< MATH::CTVector3D< Float32 > > halfs;
            keys.reserve( proxyCount );
            centers.reserve( proxyCount );
            halfs.reserve( proxyCount );

            UInt32 rng = 0x13579BDFU;
            for ( UInt32 i = 0; i < proxyCount; ++i )
            {
                const MATH::CTVector3D< Float32 > c(
                    CBroadphaseTestHelpers::NextFloat( rng, -15.0f, 15.0f ),
                    CBroadphaseTestHelpers::NextFloat( rng, -15.0f, 15.0f ),
                    CBroadphaseTestHelpers::NextFloat( rng, -15.0f, 15.0f ) );
                const MATH::CTVector3D< Float32 > h(
                    CBroadphaseTestHelpers::NextFloat( rng, 0.5f, 1.5f ),
                    CBroadphaseTestHelpers::NextFloat( rng, 0.5f, 1.5f ),
                    CBroadphaseTestHelpers::NextFloat( rng, 0.5f, 1.5f ) );
                const TPhysicsBodyType bt = ( i < 40U ) ? PHYSICSBODYTYPE_STATIC
                                          : ( i < 60U ) ? PHYSICSBODYTYPE_KINEMATIC
                                                        : PHYSICSBODYTYPE_DYNAMIC;
                const GEOMETRY::CTAxisAlignedBox3D< Float32 > box(
                    MATH::CTPoint3D< Float32 >( c.x - h.x, c.y - h.y, c.z - h.z ),
                    MATH::CTPoint3D< Float32 >( c.x + h.x, c.y + h.y, c.z + h.z ) );

                const UInt32 key = bp.CreateProxy(
                    bt, PHYSICSSHAPE_BOX, i,
                    SPhysicsObjectId::Make( i, 1U ),
                    SPhysicsObjectId::Make( i, 1U ),
                    box, SPhysicsCollisionFilter::Default(), PHYSICSCOLLIDER_NONE, false );
                keys.push_back( key );
                centers.push_back( c );
                halfs.push_back( h );
            }

            GUCEF_TESTFW_ASSERT_TRUE( bp.Validate() );
            GUCEF_TESTFW_ASSERT_TRUE( 0 == bp.GetStaticStaticExaminedCount() );

            GUCEF::vector< SBroadphasePair > foundPairs;
            bp.FindNewPairs( layers, GUCEF_NULL, GUCEF_NULL, 64U, foundPairs );

            /* Maintain persistent set of overlapping fat-bounds pairs across 25 moving steps */
            CContactCache cache;
            for ( size_t i = 0; i < foundPairs.size(); ++i )
                cache.AddPair( foundPairs[ i ].proxyKeyA, foundPairs[ i ].proxyKeyB,
                               SPhysicsObjectId::Make( foundPairs[ i ].proxyKeyA, 1U ),
                               SPhysicsObjectId::Make( foundPairs[ i ].proxyKeyB, 1U ),
                               SPhysicsObjectId::Make( foundPairs[ i ].proxyKeyA, 1U ),
                               SPhysicsObjectId::Make( foundPairs[ i ].proxyKeyB, 1U ),
                               false, false, false, 0U, GUCEF_NULL );

            for ( UInt32 step = 0; step < 25U; ++step )
            {
                for ( UInt32 i = 60U; i < proxyCount; ++i )
                {
                    const MATH::CTVector3D< Float32 > d(
                        CBroadphaseTestHelpers::NextFloat( rng, -0.8f, 0.8f ),
                        CBroadphaseTestHelpers::NextFloat( rng, -0.8f, 0.8f ),
                        CBroadphaseTestHelpers::NextFloat( rng, -0.8f, 0.8f ) );
                    centers[ i ] += d;
                    const GEOMETRY::CTAxisAlignedBox3D< Float32 > box(
                        MATH::CTPoint3D< Float32 >( centers[ i ].x - halfs[ i ].x, centers[ i ].y - halfs[ i ].y, centers[ i ].z - halfs[ i ].z ),
                        MATH::CTPoint3D< Float32 >( centers[ i ].x + halfs[ i ].x, centers[ i ].y + halfs[ i ].y, centers[ i ].z + halfs[ i ].z ) );
                    bp.MoveProxy( keys[ i ], box, d );
                }

                bp.FindNewPairs( layers, GUCEF_NULL, GUCEF_NULL, 64U, foundPairs );
                for ( size_t i = 0; i < foundPairs.size(); ++i )
                {
                    cache.AddPair( foundPairs[ i ].proxyKeyA, foundPairs[ i ].proxyKeyB,
                                   SPhysicsObjectId::Make( foundPairs[ i ].proxyKeyA, 1U ),
                                   SPhysicsObjectId::Make( foundPairs[ i ].proxyKeyB, 1U ),
                                   SPhysicsObjectId::Make( foundPairs[ i ].proxyKeyA, 1U ),
                                   SPhysicsObjectId::Make( foundPairs[ i ].proxyKeyB, 1U ),
                                   false, false, false, 0U, GUCEF_NULL );
                }
                UInt32 ci = 0;
                while ( ci < cache.GetContactCount() )
                {
                    const CContactCache::SContactRecord& c = cache.GetContacts()[ ci ];
                    if ( !bp.TestOverlap( c.proxyKeyA, c.proxyKeyB ) )
                        cache.RemoveContactAt( ci );
                    else
                        ++ci;
                }

                /* Every brute-force tight-box eligible pair must be present in the cache */
                UInt32 bruteCount = 0;
                for ( UInt32 a = 0; a < proxyCount; ++a )
                {
                    for ( UInt32 b = a + 1U; b < proxyCount; ++b )
                    {
                        if ( !bp.PassesPairFilter( keys[ a ], keys[ b ], layers, GUCEF_NULL ) )
                            continue;
                        const bool tightOverlap =
                            ( centers[ a ].x - halfs[ a ].x <= centers[ b ].x + halfs[ b ].x && centers[ a ].x + halfs[ a ].x >= centers[ b ].x - halfs[ b ].x ) &&
                            ( centers[ a ].y - halfs[ a ].y <= centers[ b ].y + halfs[ b ].y && centers[ a ].y + halfs[ a ].y >= centers[ b ].y - halfs[ b ].y ) &&
                            ( centers[ a ].z - halfs[ a ].z <= centers[ b ].z + halfs[ b ].z && centers[ a ].z + halfs[ a ].z >= centers[ b ].z - halfs[ b ].z );
                        if ( tightOverlap )
                        {
                            ++bruteCount;
                            const UInt64 pk = CContactCache::MakePairKey( keys[ a ], keys[ b ] );
                            GUCEF_TESTFW_ASSERT_TRUE( GUCEF_NULL != cache.FindContact( pk ) );
                        }
                    }
                }
                GUCEF_TESTFW_ASSERT_TRUE( cache.GetContactCount() >= bruteCount );
                GUCEF_TESTFW_ASSERT_TRUE( bp.Validate() );
            }
            GUCEF_TESTFW_ASSERT_TRUE( 0 == bp.GetStaticStaticExaminedCount() );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Layer matrix, groups, exclusion, disabled and sensor-detects-static filters" )
        try
        {
            CBroadphase bp;
            CPhysicsLayerMatrix layers;
            layers.SetCollides( 1U, 2U, false );

            const GEOMETRY::CTAxisAlignedBox3D< Float32 > unitBox(
                MATH::CTPoint3D< Float32 >( -1.0f, -1.0f, -1.0f ),
                MATH::CTPoint3D< Float32 >(  1.0f,  1.0f,  1.0f ) );

            SPhysicsCollisionFilter fDefault = SPhysicsCollisionFilter::Default();
            SPhysicsCollisionFilter fLayer1 = fDefault; fLayer1.layer = 1U;
            SPhysicsCollisionFilter fLayer2 = fDefault; fLayer2.layer = 2U;
            SPhysicsCollisionFilter fGroup7 = fDefault; fGroup7.group = 7U;

            const UInt32 pStaticA = bp.CreateProxy( PHYSICSBODYTYPE_STATIC, PHYSICSSHAPE_BOX, 0U, SPhysicsObjectId::Make( 0U, 1U ), SPhysicsObjectId::Make( 0U, 1U ), unitBox, fDefault, PHYSICSCOLLIDER_NONE, false );
            const UInt32 pStaticB = bp.CreateProxy( PHYSICSBODYTYPE_STATIC, PHYSICSSHAPE_BOX, 1U, SPhysicsObjectId::Make( 1U, 1U ), SPhysicsObjectId::Make( 1U, 1U ), unitBox, fDefault, PHYSICSCOLLIDER_NONE, false );
            const UInt32 pDynA = bp.CreateProxy( PHYSICSBODYTYPE_DYNAMIC, PHYSICSSHAPE_BOX, 2U, SPhysicsObjectId::Make( 2U, 1U ), SPhysicsObjectId::Make( 2U, 1U ), unitBox, fLayer1, PHYSICSCOLLIDER_NONE, false );
            const UInt32 pDynB = bp.CreateProxy( PHYSICSBODYTYPE_DYNAMIC, PHYSICSSHAPE_BOX, 3U, SPhysicsObjectId::Make( 3U, 1U ), SPhysicsObjectId::Make( 3U, 1U ), unitBox, fLayer2, PHYSICSCOLLIDER_NONE, false );
            const UInt32 pDynGrpA = bp.CreateProxy( PHYSICSBODYTYPE_DYNAMIC, PHYSICSSHAPE_BOX, 4U, SPhysicsObjectId::Make( 4U, 1U ), SPhysicsObjectId::Make( 4U, 1U ), unitBox, fGroup7, PHYSICSCOLLIDER_NONE, false );
            const UInt32 pDynGrpB = bp.CreateProxy( PHYSICSBODYTYPE_DYNAMIC, PHYSICSSHAPE_BOX, 5U, SPhysicsObjectId::Make( 5U, 1U ), SPhysicsObjectId::Make( 5U, 1U ), unitBox, fGroup7, PHYSICSCOLLIDER_NONE, false );
            const UInt32 pSameBody = bp.CreateProxy( PHYSICSBODYTYPE_DYNAMIC, PHYSICSSHAPE_BOX, 2U, SPhysicsObjectId::Make( 2U, 1U ), SPhysicsObjectId::Make( 99U, 1U ), unitBox, fDefault, PHYSICSCOLLIDER_NONE, false );
            const UInt32 pDisabled = bp.CreateProxy( PHYSICSBODYTYPE_DYNAMIC, PHYSICSSHAPE_BOX, 6U, SPhysicsObjectId::Make( 6U, 1U ), SPhysicsObjectId::Make( 6U, 1U ), unitBox, fDefault, PHYSICSCOLLIDER_DISABLED, false );
            const UInt32 pKinSens = bp.CreateProxy( PHYSICSBODYTYPE_KINEMATIC, PHYSICSSHAPE_BOX, 7U, SPhysicsObjectId::Make( 7U, 1U ), SPhysicsObjectId::Make( 7U, 1U ), unitBox, fDefault, PHYSICSCOLLIDER_SENSOR | PHYSICSCOLLIDER_SENSOR_DETECTS_STATIC, false );
            const UInt32 pMeshA = bp.CreateProxy( PHYSICSBODYTYPE_STATIC, PHYSICSSHAPE_MESH, 8U, SPhysicsObjectId::Make( 8U, 1U ), SPhysicsObjectId::Make( 8U, 1U ), unitBox, fDefault, PHYSICSCOLLIDER_NONE, false );
            const UInt32 pMeshB = bp.CreateProxy( PHYSICSBODYTYPE_STATIC, PHYSICSSHAPE_MESH, 9U, SPhysicsObjectId::Make( 9U, 1U ), SPhysicsObjectId::Make( 9U, 1U ), unitBox, fDefault, PHYSICSCOLLIDER_NONE, false );

            CBroadphaseTestHelpers::CTestExclusion excl( 4U, 5U );

            GUCEF_TESTFW_ASSERT_FALSE( bp.PassesPairFilter( pStaticA, pStaticB, layers, GUCEF_NULL ) );
            GUCEF_TESTFW_ASSERT_FALSE( bp.PassesPairFilter( pDynA, pDynB, layers, GUCEF_NULL ) );
            GUCEF_TESTFW_ASSERT_FALSE( bp.PassesPairFilter( pDynGrpA, pDynGrpB, layers, GUCEF_NULL ) );
            GUCEF_TESTFW_ASSERT_FALSE( bp.PassesPairFilter( pDynA, pSameBody, layers, GUCEF_NULL ) );
            GUCEF_TESTFW_ASSERT_FALSE( bp.PassesPairFilter( pDynA, pDisabled, layers, GUCEF_NULL ) );
            GUCEF_TESTFW_ASSERT_TRUE( bp.PassesPairFilter( pKinSens, pStaticA, layers, GUCEF_NULL ) );
            GUCEF_TESTFW_ASSERT_FALSE( bp.PassesPairFilter( pMeshA, pMeshB, layers, GUCEF_NULL ) );
            GUCEF_TESTFW_ASSERT_FALSE( bp.PassesPairFilter( pDynGrpA, pDynGrpB, layers, &excl ) );
            GUCEF_TESTFW_ASSERT_TRUE( bp.PassesPairFilter( pDynA, pStaticA, layers, GUCEF_NULL ) );
            GUCEF_TESTFW_ASSERT_TRUE( 0 == bp.GetStaticStaticExaminedCount() );
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Broadphase pair order is identical across 0, 1, 2 and 4 workers" )
        try
        {
            const UInt32 workerCounts[ 4 ] = { 0U, 1U, 2U, 4U };
            GUCEF::vector< SBroadphasePair > baseline;
            bool hasBaseline = false;

            for ( UInt32 w = 0; w < 4U; ++w )
            {
                CBroadphase bp;
                bp.Configure( 0.05f, 2.0f );
                CPhysicsLayerMatrix layers;

                UInt32 rng = 0xCAFEBABEU;
                for ( UInt32 i = 0; i < 120U; ++i )
                {
                    const MATH::CTVector3D< Float32 > c(
                        CBroadphaseTestHelpers::NextFloat( rng, -5.0f, 5.0f ),
                        CBroadphaseTestHelpers::NextFloat( rng, -5.0f, 5.0f ),
                        CBroadphaseTestHelpers::NextFloat( rng, -5.0f, 5.0f ) );
                    const GEOMETRY::CTAxisAlignedBox3D< Float32 > box(
                        MATH::CTPoint3D< Float32 >( c.x - 1.0f, c.y - 1.0f, c.z - 1.0f ),
                        MATH::CTPoint3D< Float32 >( c.x + 1.0f, c.y + 1.0f, c.z + 1.0f ) );
                    bp.CreateProxy( PHYSICSBODYTYPE_DYNAMIC, PHYSICSSHAPE_SPHERE, i,
                                    SPhysicsObjectId::Make( i, 1U ), SPhysicsObjectId::Make( i, 1U ),
                                    box, SPhysicsCollisionFilter::Default(), PHYSICSCOLLIDER_NONE, false );
                }

                GUCEF::vector< SBroadphasePair > pairs;
                if ( 0U == workerCounts[ w ] )
                {
                    CPhysicsSerialExecutor serialExec;
                    GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == bp.FindNewPairs( layers, GUCEF_NULL, &serialExec, 1U, pairs ) );
                }
                else
                {
                    CPhysicsTaskPoolExecutor poolExec( workerCounts[ w ] );
                    GUCEF_TESTFW_ASSERT_TRUE( PHYSICSRESULT_SUCCESS == bp.FindNewPairs( layers, GUCEF_NULL, &poolExec, 1U, pairs ) );
                }

                GUCEF_TESTFW_ASSERT_TRUE( !pairs.empty() );
                if ( !hasBaseline )
                {
                    baseline = pairs;
                    hasBaseline = true;
                }
                else
                {
                    GUCEF_TESTFW_ASSERT_TRUE( pairs.size() == baseline.size() );
                    for ( size_t k = 0; k < pairs.size(); ++k )
                    {
                        GUCEF_TESTFW_ASSERT_TRUE( pairs[ k ] == baseline[ k ] );
                    }
                }
            }
        }
        catch ( ... )
        {
            GUCEF_TESTFW_ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
