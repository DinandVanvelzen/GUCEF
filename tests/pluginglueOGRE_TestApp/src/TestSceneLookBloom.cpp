/*
 *  pluginglueOGRE_TestApp: Tests of the bloom of the scene look (CSceneLookBloom)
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
#include <algorithm>

#include "OgreMaterialManager.h"
#include "OgreException.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSCENELOOK_H
#include "pluginglueOGRE_CSceneLook.h"
#define GUCEF_PLUGINGLUE_OGRE_CSCENELOOK_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSCENELOOK_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSCENELOOKBLOOM_H
#include "pluginglueOGRE_CSceneLookBloom.h"
#define GUCEF_PLUGINGLUE_OGRE_CSCENELOOKBLOOM_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSCENELOOKBLOOM_H ? */

#include "TestRenderScene.h"
#include "TestSceneLookBloom.h"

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
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef PLUGINGLUE::OGRE::CSceneLook TLook;
typedef MATERIAL::CSceneLookDefinition TDefinition;
typedef MATERIAL::CLookSettings TSettings;
typedef PLUGINGLUE::OGRE::CSceneLookBloom TBloom;

/*-------------------------------------------------------------------------*/

/** An image of three channels with the bilinear lookup of the render system (clamp to the edge) */
struct SImage
{
    UInt32 size;
    GUCEF::vector< Float64 > rgb;
    /** The 8 bit pixels of the target of the look */
    GUCEF::vector< UInt8 > bytes;

    explicit SImage( UInt32 s ) : size( s ), rgb( (size_t) s * s * 3, 0.0 ), bytes( (size_t) s * s * 3, 0 ) {}

    Float64& At( Int32 x, Int32 y, UInt32 c )
    {
        const Int32 cx = std::min( std::max( x, 0 ), (Int32) size - 1 ), cy = std::min( std::max( y, 0 ), (Int32) size - 1 );
        return rgb[ ( (size_t) cy * size + cx ) * 3 + c ];
    }

    Float64 Get( Int32 x, Int32 y, UInt32 c ) const
    {
        return const_cast< SImage* >( this )->At( x, y, c );
    }

    Float64 Sample( Float64 u, Float64 v, UInt32 c ) const
    {
        const Float64 x = u * size - 0.5, y = v * size - 0.5;
        const Int32 x0 = (Int32) ::floor( x ), y0 = (Int32) ::floor( y );
        const Float64 fx = x - x0, fy = y - y0;
        return ( Get( x0, y0, c ) * ( 1.0 - fx ) + Get( x0 + 1, y0, c ) * fx ) * ( 1.0 - fy ) + ( Get( x0, y0 + 1, c ) * ( 1.0 - fx ) + Get( x0 + 1, y0 + 1, c ) * fx ) * fy;
    }
};

/*-------------------------------------------------------------------------*/

/** The bloom of the scene by the passes of data/GucefBloom.compositor, on the CPU: returns scene + intensity x tint x level 0 */
SImage
ReferenceBloom( const SImage& scene, Float64 threshold, Float64 scatter, Float64 intensity )
{GUCEF_TRACE;

    const UInt32 levels = TBloom::LevelCount;
    GUCEF::vector< SImage > down;
    // the prefilter: the four texels under a texel of half size, each by the amount of its luminance
    {
        SImage half( scene.size / 2 );
        for ( UInt32 y=0; y<half.size; ++y )
            for ( UInt32 x=0; x<half.size; ++x )
                for ( UInt32 dy=0; dy<2; ++dy )
                    for ( UInt32 dx=0; dx<2; ++dx )
                    {
                        const Int32 sx = (Int32) ( 2 * x + dx ), sy = (Int32) ( 2 * y + dy );
                        const Float64 amount = TBloom::GetPrefilterAmount( (Float32) TBloom::GetLuminance( (Float32) scene.Get( sx, sy, 0 ), (Float32) scene.Get( sx, sy, 1 ), (Float32) scene.Get( sx, sy, 2 ) ), (Float32) threshold );
                        for ( UInt32 c=0; c<3; ++c )
                            half.At( (Int32) x, (Int32) y, c ) += 0.25 * amount * scene.Get( sx, sy, c );
                    }
        down.push_back( half );
    }
    // the 13 taps of Jimenez
    static const Float64 taps[ 13 ][ 3 ] = { { -2, 2, 0.03125 }, { 0, 2, 0.0625 }, { 2, 2, 0.03125 }, { -2, 0, 0.0625 }, { 0, 0, 0.125 }, { 2, 0, 0.0625 },
                                             { -2, -2, 0.03125 }, { 0, -2, 0.0625 }, { 2, -2, 0.03125 }, { -1, 1, 0.125 }, { 1, 1, 0.125 }, { -1, -1, 0.125 }, { 1, -1, 0.125 } };
    for ( UInt32 k=1; k<levels; ++k )
    {
        const SImage& source = down[ k - 1 ];
        SImage target( source.size / 2 );
        for ( UInt32 y=0; y<target.size; ++y )
            for ( UInt32 x=0; x<target.size; ++x )
                for ( UInt32 c=0; c<3; ++c )
                {
                    Float64 sum = 0.0;
                    for ( UInt32 t=0; t<13; ++t )
                        sum += taps[ t ][ 2 ] * source.Sample( ( x + 0.5 ) / target.size + taps[ t ][ 0 ] / source.size, ( y + 0.5 ) / target.size + taps[ t ][ 1 ] / source.size, c );
                    target.At( (Int32) x, (Int32) y, c ) = sum;
                }
        down.push_back( target );
    }
    // the way up: lerp( fine, tent( coarse ), scatter )
    SImage coarse = down[ levels - 1 ];
    for ( Int32 k=(Int32) levels-2; k>=0; --k )
    {
        SImage up( down[ k ].size );
        for ( UInt32 y=0; y<up.size; ++y )
            for ( UInt32 x=0; x<up.size; ++x )
                for ( UInt32 c=0; c<3; ++c )
                {
                    Float64 tent = 0.0;
                    for ( Int32 j=-1; j<=1; ++j )
                        for ( Int32 i=-1; i<=1; ++i )
                            tent += ( 2 - ::abs( i ) ) * ( 2 - ::abs( j ) ) / 16.0 * coarse.Sample( ( x + 0.5 ) / up.size + i / (Float64) coarse.size, ( y + 0.5 ) / up.size + j / (Float64) coarse.size, c );
                    up.At( (Int32) x, (Int32) y, c ) = down[ k ].Get( (Int32) x, (Int32) y, c ) * ( 1.0 - scatter ) + tent * scatter;
                }
        coarse = up;
    }
    SImage out( scene.size );
    for ( UInt32 y=0; y<out.size; ++y )
        for ( UInt32 x=0; x<out.size; ++x )
            for ( UInt32 c=0; c<3; ++c )
                out.At( (Int32) x, (Int32) y, c ) = scene.Get( (Int32) x, (Int32) y, c ) + intensity * coarse.Sample( ( x + 0.5 ) / out.size, ( y + 0.5 ) / out.size, c );
    return out;
}

/*-------------------------------------------------------------------------*/

SImage
ReadScene( const CLookTestScene& scene )
{GUCEF_TRACE;

    SImage image( RenderTargetSize );
    for ( UInt32 y=0; y<RenderTargetSize; ++y )
        for ( UInt32 x=0; x<RenderTargetSize; ++x )
            for ( UInt32 c=0; c<3; ++c )
            {
                image.At( (Int32) x, (Int32) y, c ) = scene.Hdr( x, y, c );
                image.bytes[ ( (size_t) y * RenderTargetSize + x ) * 3 + c ] = scene.Byte( x, y, c );
            }
    return image;
}

/*-------------------------------------------------------------------------*/

/** A relative scene (exposure 1) without tonemapping and a bloom that the feature switch turns on and off */
TDefinition
BloomLook( Float32 intensity, Float32 threshold, Float32 scatter )
{GUCEF_TRACE;

    TDefinition definition;
    definition.lightingUnits = "relative";
    definition.look.overrides = TSettings::OVERRIDE_TONEMAP | TSettings::OVERRIDE_BLOOM;
    definition.look.tonemapper = TSettings::TONEMAPPER_NONE;
    definition.look.bloomIntensity = intensity;
    definition.look.bloomThreshold = threshold;
    definition.look.bloomScatter = scatter;
    return definition;
}

/*-------------------------------------------------------------------------*/

/**
 *  A square of 'emissive' (unlit) in a black view, 'height' above its middle, drawn without and with the bloom: 'plain' and 'bloomed' are the scene
 *  textures. False when the look cannot be made.
 */
bool
DrawBloom( const char* name, Float32 emissive, Float32 intensity, Float32 threshold, Float32 scatter, Float32 height, SImage& plain, SImage& bloomed )
{GUCEF_TRACE;

    const CORE::CString material = CORE::CString( "pluginglueOGRE_TestApp/Bloom/" ) + name;
    const Float32 colour[ 3 ] = { emissive, emissive, emissive };
    if ( !MakeGraphUnlitMaterial( material, RenderTestGroup, colour ) )
        return false;
    CLookTestScene scene( ( CORE::CString( "pluginglueOGRE_TestApp/Bloom/Scene" ) + name ).C_String() );
    const Float32 white[ 3 ] = { 1.0f, 1.0f, 1.0f };
    scene.AddSquare( material, RenderTestGroup, 1.0f, 0.0f, height, white );
    TLook look;
    CORE::CString problem;
    if ( !look.Create( scene.sceneManager, scene.viewport, BloomLook( intensity, threshold, scatter ), RenderTestGroup, problem ) )
    {
        GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "Bloom tests: " << problem );
        return false;
    }
    look.Enable( TLook::FEATURE_BLOOM, false );
    scene.Draw( &look );
    scene.Draw( &look );
    plain = ReadScene( scene );
    look.Enable( TLook::FEATURE_BLOOM, true );
    scene.Draw( &look );
    scene.Draw( &look );
    bloomed = ReadScene( scene );
    look.Destroy();
    Ogre::MaterialManager::getSingleton().remove( material.C_String(), RenderTestGroup );
    return true;
}

/*-------------------------------------------------------------------------*/

void
TestPrefilterAmount( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Bloom: the prefilter keeps saturate( ( luminance - threshold ) x 0.5 ) of a colour, all of it for a threshold of -1 or less; the luminance is 0.3 r + 0.59 g + 0.11 b" )
        try
        {
            ASSERT_TRUE( 0.0f == TBloom::GetPrefilterAmount( 1.0f, 1.0f ) && 0.0f == TBloom::GetPrefilterAmount( 0.2f, 1.0f ) );
            ASSERT_TRUE( ::fabs( 0.25f - TBloom::GetPrefilterAmount( 1.5f, 1.0f ) ) < 1e-6f && 1.0f == TBloom::GetPrefilterAmount( 3.0f, 1.0f ) && 1.0f == TBloom::GetPrefilterAmount( 10.0f, 1.0f ) );
            ASSERT_TRUE( 1.0f == TBloom::GetPrefilterAmount( 0.0f, -1.0f ) && 1.0f == TBloom::GetPrefilterAmount( 0.0f, -2.0f ) && ::fabs( 0.5f - TBloom::GetPrefilterAmount( 1.0f, 0.0f ) ) < 1e-6f );
            ASSERT_TRUE( ::fabs( 1.0f - TBloom::GetLuminance( 1.0f, 1.0f, 1.0f ) ) < 1e-6f && ::fabs( 0.3f - TBloom::GetLuminance( 1.0f, 0.0f, 0.0f ) ) < 1e-6f );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestBloomPixels( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Bloom: a square of 4 in a black view blooms as the CPU reference of the pyramid says, in the pixels around the square, for two scatters and for a square above the middle; the pixels of the square gain too" )
        try
        {
            const Float32 scatters[ 3 ] = { 0.7f, 0.0f, 0.7f };
            // a square off the middle shows a pass that turns the picture over
            const Float32 heights[ 3 ] = { 0.0f, 0.0f, 1.5f };
            const char* const names[ 3 ] = { "Scatter07", "Scatter0", "Above" };
            for ( UInt32 s=0; s<3; ++s )
            {
                SImage plain( RenderTargetSize ), bloomed( RenderTargetSize );
                ASSERT_TRUE( DrawBloom( names[ s ], 4.0f, 0.5f, 1.0f, scatters[ s ], heights[ s ], plain, bloomed ) );
                const SImage expected = ReferenceBloom( plain, 1.0, scatters[ s ], 0.5 );
                Float64 maxError = 0.0, maxBloom = 0.0;
                for ( UInt32 y=0; y<RenderTargetSize; ++y )
                    for ( UInt32 x=0; x<RenderTargetSize; ++x )
                        for ( UInt32 c=0; c<3; ++c )
                        {
                            const Float64 a = expected.Get( (Int32) x, (Int32) y, c ), b = bloomed.Get( (Int32) x, (Int32) y, c );
                            maxError = std::max( maxError, ::fabs( a - b ) - 0.005 * ::fabs( a ) );
                            maxBloom = std::max( maxBloom, b - plain.Get( (Int32) x, (Int32) y, c ) );
                        }
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Bloom tests: scatter " << scatters[ s ] << ": largest difference to the reference " << maxError << ", largest bloom " << maxBloom );
                ASSERT_TRUE( maxError < 0.01 );
                // the bloom exists: 8 texels outside the square (its edge is at 5.5 texels from the middle) it is well above the black of the view
                ASSERT_TRUE( maxBloom > 0.05 );
                if ( heights[ s ] > 0.0f )
                    continue;
                const Float64 outside = bloomed.Get( 32 + 14, 32, 1 ), inside = bloomed.Get( 32, 32, 1 );
                // the pixels around the square get light only through the coarser levels: with the scatter 0 the bloom is the half size level alone
                ASSERT_TRUE( inside > plain.Get( 32, 32, 1 ) + 0.01 && plain.Get( 32 + 14, 32, 1 ) == 0.0 );
                ASSERT_TRUE( scatters[ s ] <= 0.0f || outside > 0.005 );
            }
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "Bloom tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestBloomKeepsPlainScenes( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Bloom: a scene that does not exceed the threshold is the same with the bloom enabled; a threshold of -1 blooms it" )
        try
        {
            SImage plain( RenderTargetSize ), bloomed( RenderTargetSize );
            ASSERT_TRUE( DrawBloom( "Plain", 0.5f, 0.675f, 1.0f, 0.7f, 0.0f, plain, bloomed ) );
            Float64 maxDifference = 0.0;
            for ( size_t i=0; i<plain.rgb.size(); ++i )
                maxDifference = std::max( maxDifference, ::fabs( plain.rgb[ i ] - bloomed.rgb[ i ] ) );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Bloom tests: a plain scene with the bloom: largest difference " << maxDifference );
            ASSERT_TRUE( maxDifference <= 1.0e-4 && ::fabs( 0.5 - plain.Get( 32, 32, 0 ) ) < 2.0e-3 );

            // the 8 bit target of the look: a scene below the threshold is the same pixel for pixel, to one level of the byte
            Int32 maxByteDifference = 0;
            for ( size_t i=0; i<plain.bytes.size(); ++i )
                maxByteDifference = std::max( maxByteDifference, (Int32) ::abs( (Int32) plain.bytes[ i ] - (Int32) bloomed.bytes[ i ] ) );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Bloom tests: a plain scene with the bloom: largest difference in the 8 bit target " << maxByteDifference );
            ASSERT_TRUE( maxByteDifference <= 1 );

            // threshold -1: the whole scene feeds the bloom (Unreal's default), so the surroundings of the square light up
            SImage all( RenderTargetSize ), allBloomed( RenderTargetSize );
            ASSERT_TRUE( DrawBloom( "Everything", 0.5f, 0.675f, -1.0f, 0.7f, 0.0f, all, allBloomed ) );
            const SImage expected = ReferenceBloom( all, -1.0, 0.7, 0.675 );
            Float64 maxError = 0.0;
            for ( size_t i=0; i<all.rgb.size(); ++i )
                maxError = std::max( maxError, ::fabs( expected.rgb[ i ] - allBloomed.rgb[ i ] ) - 0.005 * ::fabs( expected.rgb[ i ] ) );
            ASSERT_TRUE( maxError < 0.01 && allBloomed.Get( 32 + 14, 32, 1 ) > 0.001 );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "Bloom tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformBloomRenderTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRE.Bloom" );

    TestPrefilterAmount();
    TestBloomPixels();
    TestBloomKeepsPlainScenes();
}

/*-------------------------------------------------------------------------*/
