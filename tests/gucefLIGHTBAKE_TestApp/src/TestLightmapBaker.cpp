/*
 *  gucefLIGHTBAKE_TestApp: GUCEF test application for the LightBake module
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
#include <string.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_LIGHTBAKE_H
#include "gucefLIGHTBAKE.h"
#define GUCEF_LIGHTBAKE_H
#endif /* GUCEF_LIGHTBAKE_H ? */

#include "TestSceneBuilders.h"
#include "TestLightmapBaker.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;
using namespace GUCEF::LIGHTBAKE;
using namespace SceneBuilders;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static const Float64 Pi = 3.14159265358979323846;

/*-------------------------------------------------------------------------*/

/** The irradiance on an upward facing floor point (x, 0, z) from a downward facing square emitter of edge 1 at height h with radiance L: a midpoint rule over the emitter */
static Float64
SquareEmitterIrradiance( Float64 x, Float64 z, Float64 height, Float64 radiance )
{
    const UInt32 cells = 400;
    const Float64 cell = 1.0 / cells;
    Float64 sum = 0.0;
    for ( UInt32 i=0; i<cells; ++i )
    {
        for ( UInt32 j=0; j<cells; ++j )
        {
            const Float64 dx = -0.5 + ( i + 0.5 ) * cell - x;
            const Float64 dz = -0.5 + ( j + 0.5 ) * cell - z;
            const Float64 r2 = dx * dx + dz * dz + height * height;
            sum += height * height / ( r2 * r2 ) * cell * cell;
        }
    }
    return radiance * sum;
}

/*-------------------------------------------------------------------------*/

/** The mean of the radiance of a page over its texels whose centre is covered: the first channel, and the number of texels */
static Float64
MeanRadiance( const CLightmapPage& page, UInt32& texels )
{
    Float64 sum = 0.0;
    texels = 0;
    for ( UInt32 t=0; t<page.GetTexelCount(); ++t )
    {
        if ( 2 != page.GetCoverage( t ) )
            continue;
        sum += page.GetRadiance( t ).x;
        ++texels;
    }
    return texels > 0 ? sum / texels : 0.0;
}

/*-------------------------------------------------------------------------*/

/** Bakes the scene with the settings and returns false when the bake failed or produced no page */
static bool
BakeScene( const CBakeScene& scene, const CBakeSettings& settings, CBakeResult& result )
{
    CLightBaker baker( scene, settings );
    return baker.BakeLightmaps( result ) && result.GetPageCount() > 0;
}

/*-------------------------------------------------------------------------*/

/** The floor of the direct light scenes: 4 x 4 m, lightmapped, with the given light */
static CBakeScene
MakeLitFloorScene( const CBakeLight& light, bool addBlocker, bool isBlockerMasked )
{
    CBakeScene scene;
    const UInt32 floorMaterial = scene.AddMaterial( MakeDiffuse( 0.5f, 0.5f, 0.5f ) );
    UInt32 blockerMaterial = floorMaterial;
    if ( isBlockerMasked )
    {
        // 2 x 1 texture: left half opaque, right half transparent
        const Float32 texels[ 8 ] = { 1.0f, 1.0f, 1.0f, 1.0f,   1.0f, 1.0f, 1.0f, 0.0f };
        CBakeMaterial masked = MakeDiffuse( 0.5f, 0.5f, 0.5f );
        masked.SetAlbedoTexture( 2, 1, texels );
        masked.SetIsAlphaMasked( true );
        masked.SetAlphaCutoff( 0.5f );
        blockerMaterial = scene.AddMaterial( masked );
    }
    scene.AddMesh( MakeFloor( 2.0f, floorMaterial, true ) );
    if ( addBlocker )
    {
        // a 2 x 2 m blocker at height 1 for the masked case, 1 x 1 m else; the surface u runs along x
        const Float32 h = isBlockerMasked ? 1.0f : 0.5f;
        scene.AddMesh( MakeQuad( TVector3( -h, 1.0f, -h ), TVector3( h, 1.0f, -h ), TVector3( h, 1.0f, h ), TVector3( -h, 1.0f, h ), blockerMaterial, false ) );
    }
    scene.AddLight( light );
    return scene;
}

/*-------------------------------------------------------------------------*/

static CBakeLight
MakeSunLight( TLightBakeMode mode )
{
    CBakeLight light;
    light.SetType( LIGHTTYPE_DIRECTIONAL );
    light.SetBakeMode( mode );
    light.SetDirection( TVector3( 0.0f, -1.0f, 0.0f ) );
    light.SetColour( TVector3( 1.0f, 1.0f, 1.0f ) );
    light.SetIntensity( (Float32) Pi );
    return light;
}

/*-------------------------------------------------------------------------*/

static CBakeSettings
MakeDirectSettings( UInt32 samples )
{
    CBakeSettings settings;
    settings.SetTexelsPerMetre( 4.0f );
    settings.SetMaxPageSize( 128 );
    settings.SetPadding( 2 );
    settings.SetSamplesPerTexel( samples );
    settings.SetBounces( 0 );
    settings.SetIsDenoiseEnabled( false );
    return settings;
}

/*-------------------------------------------------------------------------*/

/** Runs a bake on its own thread so the test can cancel it */
class CBakeThread : public MT::CActiveObject
{
    public:

    CBakeThread( CLightBaker& baker, CBakeResult& result )
        : MT::CActiveObject()
        , m_baker( baker )
        , m_result( result )
        , m_succeeded( true )
        , m_endTick( 0 )
    {}

    virtual bool OnThreadStart( void* taskdata ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;
        return true;
    }

    virtual bool OnThreadCycle( void* taskdata ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;
        m_succeeded.Store( m_baker.BakeLightmaps( m_result ) );
        m_endTick.Store( MT::PrecisionTickCount() );
        return true;
    }

    virtual const MT::CILockable* AsLockable( void ) const GUCEF_VIRTUAL_OVERRIDE { return GUCEF_NULL; }

    bool Succeeded( void ) const { return m_succeeded.Load(); }
    UInt64 GetEndTick( void ) const { return m_endTick.Load(); }

    private:

    CLightBaker& m_baker;
    CBakeResult& m_result;
    MT::CTAtomic< bool > m_succeeded;
    MT::CTAtomic< UInt64 > m_endTick;
};

/*-------------------------------------------------------------------------*/

/** Remembers the last stage reported */
class CStageListener : public CIBakeProgressListener
{
    public:

    CStageListener( void ) : CIBakeProgressListener(), m_stage( 0 ), m_calls( 0 ) {}

    virtual void OnBakeProgress( TBakeStage stage, Float32 fraction ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;
        m_stage.Store( (UInt32) stage );
        m_calls.FetchAdd( 1 );
    }

    UInt32 GetStage( void ) const { return m_stage.Load(); }
    UInt32 GetCalls( void ) const { return m_calls.Load(); }

    private:

    MT::CTAtomic< UInt32 > m_stage;
    MT::CTAtomic< UInt32 > m_calls;
};

/*-------------------------------------------------------------------------*/

/** The closed room of the furnace test: 4 m cube, all six walls lightmapped, emitting 1 and reflecting 0.5 */
static CBakeScene
MakeFurnaceScene( void )
{
    CBakeScene scene;
    const UInt32 material = scene.AddMaterial( MakeEmissive( 1.0f, 0.5f ) );
    const UInt32 materials[ 6 ] = { material, material, material, material, material, material };
    AddRoom( scene, 2.0f, materials, 63 );
    return scene;
}

/*-------------------------------------------------------------------------*/

void
PerformLightmapBakerTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "LightmapBaker" );

    GUCEF_TESTFW_TESTCASE( "LightmapBaker: a floor lit by a square emitter matches the numerically integrated irradiance over pi, 3 percent in the middle and 5 percent elsewhere" )
    try
    {
        CBakeScene scene;
        const UInt32 floorMaterial = scene.AddMaterial( MakeDiffuse( 0.5f, 0.5f, 0.5f ) );
        const UInt32 emitterMaterial = scene.AddMaterial( MakeEmissive( 10.0f, 0.0f ) );
        scene.AddMesh( MakeFloor( 2.0f, floorMaterial, true ) );
        scene.AddMesh( MakeCeilingQuad( 0.5f, 2.0f, emitterMaterial, false ) );

        CBakeSettings settings = MakeDirectSettings( 1024 );
        CBakeResult result;
        ASSERT_TRUE( BakeScene( scene, settings, result ) );
        ASSERT_TRUE( 1 == result.GetPageCount() );
        const CLightmapPage& page = result.GetPage( 0 );

        UInt32 checked = 0, central = 0;
        Float64 worst = 0.0, worstCentral = 0.0;
        Float64 centreSum = 0.0, centreReference = 0.0;
        for ( UInt32 t=0; t<page.GetTexelCount(); ++t )
        {
            if ( 2 != page.GetCoverage( t ) )
                continue;
            const TVector3 position = page.GetPosition( t );
            const Float64 reference = SquareEmitterIrradiance( position.x, position.z, 2.0, 10.0 ) / Pi;
            const Float64 value = page.GetRadiance( t ).x;
            const Float64 error = fabs( value - reference ) / reference;
            ++checked;
            if ( error > worst )
                worst = error;
            if ( fabsf( position.x ) < 0.6f && fabsf( position.z ) < 0.6f )
            {
                ++central;
                centreSum += value;
                centreReference += reference;
                if ( error > worstCentral )
                    worstCentral = error;
            }
        }
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "LightmapBaker: emitter floor texels=" << checked << " worst relative error=" << worst << " central texels=" << central << " central worst=" << worstCentral
                   << " central mean relative error=" << ( centreSum - centreReference ) / centreReference );
        ASSERT_TRUE( checked >= 200 );
        ASSERT_TRUE( central >= 4 );
        // the mean of the central texels is a 3 x 3 style average: within 3 percent
        ASSERT_TRUE( IsNear( centreSum, centreReference, 0.03, 0.0 ) );
        ASSERT_TRUE( worst <= 0.05 );
        ASSERT_TRUE( worstCentral <= 0.05 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "LightmapBaker: a closed room that emits 1 and reflects 0.5 bakes to the geometric series of 2 within 2 percent" )
    try
    {
        const CBakeScene scene = MakeFurnaceScene();
        CBakeSettings settings;
        settings.SetTexelsPerMetre( 2.0f );
        settings.SetMaxPageSize( 128 );
        settings.SetPadding( 2 );
        settings.SetSamplesPerTexel( 1024 );
        settings.SetBounces( 8 );
        settings.SetIsDenoiseEnabled( false );

        CBakeResult result;
        ASSERT_TRUE( BakeScene( scene, settings, result ) );

        Float64 sum = 0.0;
        UInt32 count = 0;
        for ( UInt32 p=0; p<result.GetPageCount(); ++p )
        {
            UInt32 texels = 0;
            const Float64 mean = MeanRadiance( result.GetPage( p ), texels );
            sum += mean * texels;
            count += texels;
        }
        ASSERT_TRUE( count >= 6 * 16 );
        const Float64 mean = sum / count;
        // the truncation after 8 bounces leaves 0.5^9 of the series of 2
        const Float64 expected = 2.0 - 2.0 * pow( 0.5, 9.0 );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "LightmapBaker: furnace mean=" << mean << " expected=" << expected << " texels=" << count );
        ASSERT_TRUE( IsNear( mean, expected, 0.02, 0.0 ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LightmapBaker: an open constant sky over a floor bakes to the sky radiance" )
    try
    {
        CBakeScene scene;
        const UInt32 material = scene.AddMaterial( MakeDiffuse( 0.5f, 0.5f, 0.5f ) );
        scene.AddMesh( MakeFloor( 2.0f, material, true ) );
        CBakeSky sky;
        sky.SetConstant( TVector3( 0.8f, 0.6f, 0.4f ) );
        scene.SetSky( sky );

        for ( UInt32 bounces=0; bounces<2; ++bounces )
        {
            CBakeSettings settings = MakeDirectSettings( 64 );
            settings.SetBounces( bounces );
            CBakeResult result;
            ASSERT_TRUE( BakeScene( scene, settings, result ) );
            const CLightmapPage& page = result.GetPage( 0 );
            UInt32 checked = 0;
            for ( UInt32 t=0; t<page.GetTexelCount(); ++t )
            {
                if ( 2 != page.GetCoverage( t ) )
                    continue;
                const TVector3 radiance = page.GetRadiance( t );
                ASSERT_TRUE( IsNear( radiance.x, 0.8, 1.0e-3, 1.0e-4 ) && IsNear( radiance.y, 0.6, 1.0e-3, 1.0e-4 ) && IsNear( radiance.z, 0.4, 1.0e-3, 1.0e-4 ) );
                ++checked;
            }
            ASSERT_TRUE( checked > 100 );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LightmapBaker: a point light bakes to intensity * cos / d^2 / pi, a baked sun to 1 and a blocker casts a hard shadow with the direction map of the sun" )
    try
    {
        // the point light 2 m above the middle of the floor
        {
            CBakeLight point;
            point.SetType( LIGHTTYPE_POINT );
            point.SetBakeMode( LIGHTBAKEMODE_BAKED );
            point.SetPosition( TVector3( 0.0f, 2.0f, 0.0f ) );
            point.SetColour( TVector3( 1.0f, 1.0f, 1.0f ) );
            point.SetIntensity( (Float32) ( 4.0 * Pi ) );
            const CBakeScene scene = MakeLitFloorScene( point, false, false );
            CBakeResult result;
            ASSERT_TRUE( BakeScene( scene, MakeDirectSettings( 16 ), result ) );
            const CLightmapPage& page = result.GetPage( 0 );
            UInt32 checked = 0;
            for ( UInt32 t=0; t<page.GetTexelCount(); ++t )
            {
                if ( 2 != page.GetCoverage( t ) )
                    continue;
                const TVector3 p = page.GetPosition( t );
                const Float64 r2 = (Float64) p.x * p.x + (Float64) p.z * p.z + 4.0;
                const Float64 expected = 4.0 * Pi * ( 2.0 / sqrt( r2 ) ) / r2 / Pi;
                ASSERT_TRUE( IsNear( page.GetRadiance( t ).x, expected, 1.0e-2, 1.0e-4 ) );
                ++checked;
            }
            ASSERT_TRUE( checked > 200 );
        }

        // the sun straight down with a blocker: the radiance is 1 in the light and 0 in the shadow
        {
            CBakeSettings settings = MakeDirectSettings( 16 );
            settings.SetIsDirectionalLightmapEnabled( true );
            const CBakeScene scene = MakeLitFloorScene( MakeSunLight( LIGHTBAKEMODE_BAKED ), true, false );
            CBakeResult result;
            ASSERT_TRUE( BakeScene( scene, settings, result ) );
            const CLightmapPage& page = result.GetPage( 0 );
            ASSERT_TRUE( page.HasDirection() );
            UInt32 lit = 0, shadowed = 0;
            for ( UInt32 t=0; t<page.GetTexelCount(); ++t )
            {
                if ( 2 != page.GetCoverage( t ) )
                    continue;
                const TVector3 p = page.GetPosition( t );
                const Float32 radiance = page.GetRadiance( t ).x;
                if ( fabsf( p.x ) < 0.4f && fabsf( p.z ) < 0.4f )
                {
                    ASSERT_TRUE( radiance < 1.0e-3f );
                    ++shadowed;
                }
                else if ( fabsf( p.x ) > 0.6f || fabsf( p.z ) > 0.6f )
                {
                    ASSERT_TRUE( IsNear( radiance, 1.0, 1.0e-3, 1.0e-4 ) );
                    Float32 direction[ 4 ];
                    page.GetDirection( t, direction );
                    // toward the sun is +y: the xyz are encoded as 0.5 * d + 0.5, w = dot( N, d ) + 0.5
                    ASSERT_TRUE( IsNear( direction[ 0 ], 0.5, 1.0e-3, 1.0e-3 ) && IsNear( direction[ 1 ], 1.0, 1.0e-3, 1.0e-3 ) && IsNear( direction[ 2 ], 0.5, 1.0e-3, 1.0e-3 ) );
                    ASSERT_TRUE( IsNear( direction[ 3 ], 1.5, 1.0e-3, 1.0e-3 ) );
                    ++lit;
                }
            }
            ASSERT_TRUE( shadowed >= 1 && lit > 100 );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LightmapBaker: a mixed light leaves the direct light out of the radiance and bakes its visibility into the shadow mask" )
    try
    {
        CBakeSettings settings = MakeDirectSettings( 16 );
        const CBakeScene scene = MakeLitFloorScene( MakeSunLight( LIGHTBAKEMODE_MIXED ), true, false );
        CBakeResult result;
        ASSERT_TRUE( BakeScene( scene, settings, result ) );
        ASSERT_TRUE( 1 == result.GetShadowMaskChannelCount() );
        ASSERT_TRUE( 0 == result.GetShadowMaskLight( 0 ) );
        const CLightmapPage& page = result.GetPage( 0 );
        ASSERT_TRUE( page.HasShadowMask() );
        UInt32 lit = 0, shadowed = 0;
        for ( UInt32 t=0; t<page.GetTexelCount(); ++t )
        {
            if ( 2 != page.GetCoverage( t ) )
                continue;
            const TVector3 p = page.GetPosition( t );
            ASSERT_TRUE( page.GetRadiance( t ).x < 1.0e-4f );
            if ( fabsf( p.x ) < 0.4f && fabsf( p.z ) < 0.4f )
            {
                ASSERT_TRUE( page.GetShadowMask( t, 0 ) < 1.0e-3f );
                ++shadowed;
            }
            else if ( fabsf( p.x ) > 0.6f || fabsf( p.z ) > 0.6f )
            {
                ASSERT_TRUE( IsNear( page.GetShadowMask( t, 0 ), 1.0, 1.0e-3, 1.0e-3 ) );
                ++lit;
            }
        }
        ASSERT_TRUE( shadowed >= 1 && lit > 100 );

        // a realtime light is not baked at all
        const CBakeScene realtime = MakeLitFloorScene( MakeSunLight( LIGHTBAKEMODE_REALTIME ), false, false );
        CBakeResult realtimeResult;
        ASSERT_TRUE( BakeScene( realtime, settings, realtimeResult ) );
        ASSERT_TRUE( 0 == realtimeResult.GetShadowMaskChannelCount() );
        const CLightmapPage& realtimePage = realtimeResult.GetPage( 0 );
        for ( UInt32 t=0; t<realtimePage.GetTexelCount(); ++t )
            ASSERT_TRUE( realtimePage.GetRadiance( t ).x < 1.0e-6f );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LightmapBaker: an alpha masked blocker casts a shadow only where its texture is opaque" )
    try
    {
        CBakeSettings settings = MakeDirectSettings( 16 );
        const CBakeScene scene = MakeLitFloorScene( MakeSunLight( LIGHTBAKEMODE_BAKED ), true, true );
        CBakeResult result;
        ASSERT_TRUE( BakeScene( scene, settings, result ) );
        const CLightmapPage& page = result.GetPage( 0 );
        UInt32 opaqueSide = 0, clearSide = 0;
        for ( UInt32 t=0; t<page.GetTexelCount(); ++t )
        {
            if ( 2 != page.GetCoverage( t ) )
                continue;
            const TVector3 p = page.GetPosition( t );
            if ( fabsf( p.z ) > 0.9f || fabsf( p.x ) > 0.9f || fabsf( p.x ) < 0.2f )
                continue;
            // the blocker spans -1 ... 1 in x with u = ( x + 1 ) / 2: the left half is opaque
            if ( p.x < 0.0f )
            {
                ASSERT_TRUE( page.GetRadiance( t ).x < 1.0e-3f );
                ++opaqueSide;
            }
            else
            {
                ASSERT_TRUE( IsNear( page.GetRadiance( t ).x, 1.0, 1.0e-3, 1.0e-4 ) );
                ++clearSide;
            }
        }
        ASSERT_TRUE( opaqueSide >= 4 && clearSide >= 4 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LightmapBaker: the bake is byte identical for any thread count and reports its progress stages" )
    try
    {
        CBakeScene scene;
        const UInt32 floorMaterial = scene.AddMaterial( MakeDiffuse( 0.5f, 0.5f, 0.5f ) );
        const UInt32 emitterMaterial = scene.AddMaterial( MakeEmissive( 10.0f, 0.0f ) );
        scene.AddMesh( MakeFloor( 2.0f, floorMaterial, true ) );
        scene.AddMesh( MakeCeilingQuad( 0.5f, 2.0f, emitterMaterial, false ) );

        CBakeSettings settings = MakeDirectSettings( 32 );
        settings.SetBounces( 2 );
        settings.SetIsDenoiseEnabled( true );

        CBakeResult results[ 2 ];
        const UInt32 threads[ 2 ] = { 1, 3 };
        CStageListener listener;
        for ( UInt32 i=0; i<2; ++i )
        {
            settings.SetThreadCount( threads[ i ] );
            CLightBaker baker( scene, settings );
            baker.SetProgressListener( &listener );
            ASSERT_TRUE( baker.BakeLightmaps( results[ i ] ) );
        }
        ASSERT_TRUE( BAKESTAGE_DONE == (TBakeStage) listener.GetStage() );
        ASSERT_TRUE( listener.GetCalls() > 4 );

        ASSERT_TRUE( results[ 0 ].GetPageCount() == results[ 1 ].GetPageCount() );
        ASSERT_TRUE( results[ 0 ].GetBakedTexelCount() == results[ 1 ].GetBakedTexelCount() );
        ASSERT_TRUE( results[ 0 ].GetBakedTexelCount() > 0 );
        for ( UInt32 p=0; p<results[ 0 ].GetPageCount(); ++p )
        {
            const GUCEF::vector< Float32 >& a = results[ 0 ].GetPage( p ).GetRadianceData();
            const GUCEF::vector< Float32 >& b = results[ 1 ].GetPage( p ).GetRadianceData();
            ASSERT_TRUE( a.size() == b.size() && !a.empty() );
            ASSERT_TRUE( 0 == memcmp( &a[ 0 ], &b[ 0 ], a.size() * sizeof( Float32 ) ) );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LightmapBaker: a cancel stops a running bake within 100 ms and the result says it was cancelled" )
    try
    {
        const CBakeScene scene = MakeFurnaceScene();
        CBakeSettings settings;
        settings.SetTexelsPerMetre( 16.0f );
        settings.SetMaxPageSize( 128 );
        settings.SetSamplesPerTexel( 100000 );
        settings.SetBounces( 8 );
        settings.SetThreadCount( 2 );

        const Float64 ticksPerMs = (Float64) MT::PrecisionTimerResolution() / 1000.0;
        bool isInTime = false;
        Float64 latency = 0.0;
        for ( UInt32 attempt=0; attempt<3 && !isInTime; ++attempt )
        {
            CStageListener listener;
            CLightBaker baker( scene, settings );
            baker.SetProgressListener( &listener );
            CBakeResult result;
            CBakeThread thread( baker, result );
            ASSERT_TRUE( thread.Activate( GUCEF_NULL, 0, 0 ) );

            // wait until the texels are being baked, then let it run for a moment
            UInt32 waited = 0;
            while ( BAKESTAGE_LIGHTMAPS != (TBakeStage) listener.GetStage() && waited < 20000 )
            {
                MT::PrecisionDelay( 10 );
                waited += 10;
            }
            ASSERT_TRUE( BAKESTAGE_LIGHTMAPS == (TBakeStage) listener.GetStage() );
            MT::PrecisionDelay( 200 );

            const UInt64 requestTick = MT::PrecisionTickCount();
            baker.RequestCancel();
            ASSERT_TRUE( baker.IsCancelRequested() );
            thread.WaitForThreadToFinish( 20000 );
            ASSERT_TRUE( thread.HasThreadEnded() );
            latency = (Float64) ( thread.GetEndTick() - requestTick ) / ticksPerMs;

            ASSERT_FALSE( thread.Succeeded() );
            ASSERT_TRUE( result.IsCancelled() );
            isInTime = latency <= 100.0;
        }
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "LightmapBaker: cancel latency=" << latency << " ms" );
        ASSERT_TRUE( isInTime );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
