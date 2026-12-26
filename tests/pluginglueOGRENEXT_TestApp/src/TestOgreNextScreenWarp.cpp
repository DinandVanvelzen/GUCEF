/*
 *  pluginglueOGRENEXT_TestApp: tests of the last pass of a look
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
#include <OgreCamera.h>
#include <OgreEntity.h>
#include <OgreHlmsPbsDatablock.h>
#include <OgreImage2.h>
#include <OgreItem.h>
#include <OgreRoot.h>
#include <OgreSceneNode.h>
#include <OgreTextureBox.h>
#include <OgreTimer.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_MATH_SCALARFUNCTIONS_H
#include "gucefMATH_ScalarFunctions.h"
#define GUCEF_MATH_SCALARFUNCTIONS_H
#endif /* GUCEF_MATH_SCALARFUNCTIONS_H ? */

#ifndef GUCEF_MATERIAL_CSCENELOOKDEFINITION_H
#include "gucefMATERIAL_CSceneLookDefinition.h"
#define GUCEF_MATERIAL_CSCENELOOKDEFINITION_H
#endif /* GUCEF_MATERIAL_CSCENELOOKDEFINITION_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENELOOK_H
#include "pluginglueOGRENEXT_COgreNextSceneLook.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENELOOK_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENELOOK_H ? */

#include "TestOgreNextMaterialScene.h"
#include "TestOgreNextScreenWarp.h"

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

#define END_OF_RENDERER_TESTCASE \
        catch ( const Ogre::Exception& e ) \
        { \
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Screen warp tests on " << renderer << ": " << e.getFullDescription().c_str() ); \
            ERRORHERE; \
        } \
        catch ( ... ) \
        { \
            ERRORHERE; \
        } \
    GUCEF_TESTFW_TESTCASE_END

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

typedef PLUGINGLUE::OGRENEXT::COgreNextSceneLook   TLook;
typedef PLUGINGLUE::OGRENEXT::COgreNextScreenWarp  TWarp;
typedef PLUGINGLUE::OGRENEXT::COgreNextOutline     TOutline;

// half the width of the plane z = 0 in the picture, whose camera is 6 metres away
static const Ogre::Real HalfWidth = 6.0f * 0.414213562f;

/*-------------------------------------------------------------------------*/

/** A pattern of coloured squares, some of them turned, on a grey ground */
static void
AddPattern( CLookTestScene& test )
{GUCEF_TRACE;

    test.AddLamp( Ogre::Vector3( 0.2f, 0.22f, 0.25f ), 0.0f, 0.0f, 8.0f )->getParentSceneNode()->translate( 0.0f, 0.0f, -0.2f );
    static const Ogre::Vector3 colours[ 4 ] = { Ogre::Vector3( 0.8f, 0.1f, 0.1f ), Ogre::Vector3( 0.1f, 0.6f, 0.15f ), Ogre::Vector3( 0.1f, 0.2f, 0.9f ), Ogre::Vector3( 0.7f, 0.7f, 0.6f ) };
    for ( Int32 y=0; y<5; ++y )
        for ( Int32 x=0; x<5; ++x )
        {
            Ogre::Item* item = test.AddLamp( colours[ ( x + 2 * y ) % 4 ], (Ogre::Real) ( x - 2 ), (Ogre::Real) ( y - 2 ), 0.6f );
            if ( 0 == ( x + y ) % 2 )
                item->getParentSceneNode()->roll( Ogre::Degree( 17.0f ) );
        }
}

/*-------------------------------------------------------------------------*/

/** The light goes through the exposure 1 and no tone mapping */
static MATERIAL::CSceneLookDefinition
GetPlainLook( void )
{GUCEF_TRACE;

    MATERIAL::CSceneLookDefinition definition;
    definition.look.m_overrides = MATERIAL::CLookSettings::OVERRIDE_EXPOSURE;
    definition.look.m_exposureEv100 = -log2f( 1.2f );
    return definition;
}

/*-------------------------------------------------------------------------*/

static bool
IsSamePicture( const Ogre::Image2& a, const Ogre::Image2& b )
{GUCEF_TRACE;

    if ( a.getWidth() != b.getWidth() || a.getHeight() != b.getHeight() || a.getPixelFormat() != b.getPixelFormat() )
        return false;
    for ( UInt32 y=0; y<a.getHeight(); ++y )
        if ( 0 != memcmp( a.getData( 0 ).at( 0, y, 0 ), b.getData( 0 ).at( 0, y, 0 ), a.getWidth() * 4 ) )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

/** A channel at a place between the texels, 0 to 255 */
static Float32
ReadBetween( const Ogre::Image2& image, Float32 x, Float32 y, UInt32 channel )
{GUCEF_TRACE;

    const Float32 lastX = (Float32) image.getWidth() - 1.0f, lastY = (Float32) image.getHeight() - 1.0f;
    const Float32 left = x < 0.0f ? 0.0f : ( x > lastX ? lastX : x ), top = y < 0.0f ? 0.0f : ( y > lastY ? lastY : y );
    const UInt32 x0 = (UInt32) left, y0 = (UInt32) top;
    const UInt32 x1 = x0 + 1 < image.getWidth() ? x0 + 1 : x0, y1 = y0 + 1 < image.getHeight() ? y0 + 1 : y0;
    const Float32 u = left - (Float32) x0, v = top - (Float32) y0;
    const Ogre::TextureBox box = image.getData( 0 );
    const Float32 upper = (Float32) static_cast< const UInt8* >( box.at( x0, y0, 0 ) )[ channel ] * ( 1.0f - u ) + (Float32) static_cast< const UInt8* >( box.at( x1, y0, 0 ) )[ channel ] * u;
    const Float32 lower = (Float32) static_cast< const UInt8* >( box.at( x0, y1, 0 ) )[ channel ] * ( 1.0f - u ) + (Float32) static_cast< const UInt8* >( box.at( x1, y1, 0 ) )[ channel ] * u;
    return upper * ( 1.0f - v ) + lower * v;
}

/*-------------------------------------------------------------------------*/

/** The pictures of the first renderer, for the comparison with those of the second one */
typedef GUCEF::vector< Ogre::Image2* > TImageVector;
static TImageVector ReferencePictures;
static size_t PictureIndex = 0;

/** Saves the picture; on the second renderer it is compared too */
static bool
CheckPicture( const char* renderer, const char* name, const Ogre::Image2& picture )
{GUCEF_TRACE;

    SaveMaterialTestPicture( CORE::CString( name ) + "_" + renderer, picture );
    const size_t index = PictureIndex++;
    if ( index >= ReferencePictures.size() )
    {
        ReferencePictures.push_back( new Ogre::Image2( picture ) );
        return true;
    }
    Float32 mean = 0.0f;
    const Float32 share = CompareMaterialTestPictures( *ReferencePictures[ index ], picture, 8, mean );
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Screen warp tests on " << renderer << ": " << name << " differs from the other renderer by more than 8 of 255 in " << share * 100.0f << " percent of the pixels, by " << mean << " in the mean" );
    return share < 0.02f && mean < 1.0f;
}

/*-------------------------------------------------------------------------*/

static void
TestOff( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Screen warp: with a strength of 0, without a source and with the features off the picture has every bit of the one without the pass, on both kinds of target" )
        try
        {
            for ( UInt32 target=0; target<2; ++target )
            {
                CLookTestScene test( 1 == target, 256 );
                AddPattern( test );
                test.look.Enable( TLook::FEATURE_ANTIALIASING, false );
                ASSERT_TRUE( test.Create( GetPlainLook() ) );
                test.Draw();
                const Ogre::Image2 plain( test.GetPicture() );
                ASSERT_TRUE( 1 == test.look.GetBuildCount() );

                // values without a strength do not make a pass
                TWarp& warp = test.look.GetScreenWarp();
                warp.SetFilter( Ogre::ColourValue( 0.2f, 0.4f, 0.6f ), Ogre::ColourValue( 1.0f, 0.5f, 0.5f ), 0.3f, 1.5f );
                warp.SetStrength( 0.0f );
                warp.SetFringe( 1.0f );
                ASSERT_TRUE( warp.SetSource( 0, Ogre::Vector3::ZERO, 1.5f, 0.8f, 0.5f, 0.5f ) );
                ASSERT_FALSE( warp.SetSource( TWarp::MaxSources, Ogre::Vector3::ZERO, 1.5f, 0.8f ) );
                test.look.SetAntialiasingStrength( 0.0f );
                test.look.Enable( TLook::FEATURE_ANTIALIASING, true );
                test.look.GetOutline().SetStrength( 0.0f );
                test.Draw();
                ASSERT_TRUE( 1 == test.look.GetBuildCount() && IsSamePicture( plain, test.GetPicture() ) );

                // each part changes the picture alone, and its strength of 0 brings the first picture back
                for ( UInt32 part=0; part<4; ++part )
                {
                    warp.SetStrength( 0 == part || 1 == part ? 1.0f : 0.0f );
                    warp.SetFringe( 1 == part ? 1.0f : 0.0f );
                    if ( 0 != part )
                        warp.RemoveSource( 0 );
                    warp.SetFilterStrength( 2 == part ? 1.0f : 0.0f );
                    test.look.SetAntialiasingStrength( 3 == part ? 1.0f : 0.0f );
                    Ogre::Timer timer;
                    test.look.Update( 0.0f );
                    const UInt64 rebuilt = timer.getMicroseconds();
                    test.Draw();
                    ASSERT_TRUE( 2 + 2 * part == test.look.GetBuildCount() && !IsSamePicture( plain, test.GetPicture() ) );
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Screen warp tests on " << renderer << ": the workspace with the pass is made in " << rebuilt << " microseconds" );

                    // the features first, then the strengths: neither makes the pass
                    const TLook::EFeature feature = 2 == part ? TLook::FEATURE_COLOUR_FILTER : ( 3 == part ? TLook::FEATURE_ANTIALIASING : TLook::FEATURE_SCREEN_WARP );
                    test.look.Enable( feature, false );
                    test.Draw();
                    ASSERT_TRUE( 3 + 2 * part == test.look.GetBuildCount() && IsSamePicture( plain, test.GetPicture() ) );
                    warp.SetStrength( 0.0f );
                    warp.SetFilterStrength( 0.0f );
                    test.look.SetAntialiasingStrength( 0.0f );
                    test.look.Enable( feature, true );
                    test.Draw();
                    ASSERT_TRUE( 3 + 2 * part == test.look.GetBuildCount() && IsSamePicture( plain, test.GetPicture() ) );
                }

                // a source that is behind the camera leaves the pass, which copies the picture
                warp.SetStrength( 1.0f );
                warp.SetFringe( 0.0f );
                ASSERT_TRUE( warp.SetSource( 3, Ogre::Vector3( 0.0f, 0.0f, 20.0f ), 2.0f, 1.0f ) );
                test.Draw();
                ASSERT_TRUE( IsSamePicture( plain, test.GetPicture() ) );
            }
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

static void
TestWarp( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Screen warp: every pixel shows the place that GetUndistortedPlace() gives, outside of the radius the picture stays, sixteen sources move, and the fringe parts red and blue" )
        try
        {
            CLookTestScene test( true, 256 );
            AddPattern( test );
            test.look.Enable( TLook::FEATURE_ANTIALIASING, false );
            ASSERT_TRUE( test.Create( GetPlainLook() ) );
            test.Draw();
            const Ogre::Image2 plain( test.GetPicture() );
            TWarp& warp = test.look.GetScreenWarp();
            static const char* const names[ 5 ] = { "warp_pull", "warp_push", "warp_swirl", "warp_ripple", "warp_sixteen" };
            for ( UInt32 way=0; way<5; ++way )
            {
                warp.RemoveAllSources();
                if ( way < 4 )
                {
                    ASSERT_TRUE( warp.SetSource( 5, Ogre::Vector3( 0.5f, 0.25f, 0.0f ), 1.5f, 0 == way ? 1.0f : ( 1 == way ? -0.8f : 0.0f ), 2 == way ? 0.5f : 0.0f, 3 == way ? 1.0f : 0.0f ) );
                }
                else
                {
                    for ( UInt32 i=0; i<TWarp::MaxSources; ++i )
                        ASSERT_TRUE( warp.SetSource( i, Ogre::Vector3( -1.8f + 1.2f * (Ogre::Real) ( i % 4 ), -1.8f + 1.2f * (Ogre::Real) ( i / 4 ), 0.0f ), 0.6f, 0.7f, 0.2f ) );
                }
                test.Draw( 0.2f );
                Float64 difference = 0.0, change = 0.0;
                UInt32 outsideCount = 0, outsideChanged = 0;
                for ( UInt32 y=0; y<256; ++y )
                    for ( UInt32 x=0; x<256; ++x )
                    {
                        const Ogre::Vector2 place( ( (Ogre::Real) x + 0.5f ) / 256.0f, ( (Ogre::Real) y + 0.5f ) / 256.0f );
                        const Ogre::Vector2 from = warp.GetUndistortedPlace( place );
                        const bool isOutside = from == place;
                        bool isChanged = false;
                        for ( UInt32 c=0; c<3; ++c )
                        {
                            const Float32 shown = ReadBetween( test.GetPicture(), (Float32) x, (Float32) y, c );
                            const Float32 before = ReadBetween( plain, (Float32) x, (Float32) y, c );
                            difference += fabsf( shown - ReadBetween( plain, from.x * 256.0f - 0.5f, from.y * 256.0f - 0.5f, c ) );
                            change += fabsf( shown - before );
                            isChanged = isChanged || shown != before;
                        }
                        outsideCount += isOutside ? 1 : 0;
                        outsideChanged += isOutside && isChanged ? 1 : 0;
                    }
                difference /= 3.0 * 65536.0;
                change /= 3.0 * 65536.0;
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Screen warp tests on " << renderer << ": " << names[ way ] << " differs by " << difference << " from the places of the CPU and by " << change << " from the picture without it" );
                // the texture mixes linear light, ReadBetween() the bytes: what is left is on the edges
                ASSERT_TRUE( difference < 0.2 && change > 0.5 && change > 4.0 * difference );
                ASSERT_TRUE( 0 == outsideChanged && ( 4 == way || outsideCount > 30000 ) );
                ASSERT_TRUE( CheckPicture( renderer, names[ way ], test.GetPicture() ) );
            }

            // the rings run, and what stands still stays the same
            warp.RemoveAllSources();
            ASSERT_TRUE( warp.SetSource( 0, Ogre::Vector3::ZERO, 2.0f, 0.0f, 0.0f, 1.0f ) );
            test.Draw();
            const Ogre::Image2 ring( test.GetPicture() );
            test.Draw();
            ASSERT_TRUE( IsSamePicture( ring, test.GetPicture() ) );
            test.Draw( 0.25f );
            ASSERT_FALSE( IsSamePicture( ring, test.GetPicture() ) );
            test.Draw( 0.75f );
            Float32 mean = 0.0f;
            ASSERT_TRUE( CompareMaterialTestPictures( ring, test.GetPicture(), 8, mean ) < 0.001f );

            // the middle of the picture has no fringe, a corner has
            warp.RemoveAllSources();
            warp.SetFringe( 1.0f );
            test.Draw();
            Float64 inside = 0.0, outside = 0.0;
            for ( UInt32 y=0; y<256; ++y )
                for ( UInt32 x=0; x<256; ++x )
                {
                    const Float32 dx = (Float32) x - 127.5f, dy = (Float32) y - 127.5f, distance = sqrtf( dx * dx + dy * dy );
                    ASSERT_TRUE( ReadBetween( plain, (Float32) x, (Float32) y, 1 ) == ReadBetween( test.GetPicture(), (Float32) x, (Float32) y, 1 ) );
                    const Float32 parted = fabsf( ReadBetween( plain, (Float32) x, (Float32) y, 0 ) - ReadBetween( test.GetPicture(), (Float32) x, (Float32) y, 0 ) );
                    inside += distance < 40.0f ? parted : 0.0f;
                    outside += distance > 120.0f ? parted : 0.0f;
                }
            inside /= 5027.0;
            outside /= 65536.0 - 45239.0;
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Screen warp tests on " << renderer << ": the fringe changes red by " << inside << " in the middle and by " << outside << " at the edges" );
            ASSERT_TRUE( inside < 0.5 && outside > 2.0 );
            ASSERT_TRUE( CheckPicture( renderer, "warp_fringe", test.GetPicture() ) );
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

static void
TestFilter( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Screen warp: the filter gives the colours of its formula on both kinds of target, by its strength, and at the edges alone when it is asked for" )
        try
        {
            for ( UInt32 target=0; target<2; ++target )
            {
                CLookTestScene test( 1 == target, 256 );
                AddPattern( test );
                test.look.Enable( TLook::FEATURE_ANTIALIASING, false );
                ASSERT_TRUE( test.Create( GetPlainLook() ) );
                test.Draw();
                const Ogre::Image2 plain( test.GetPicture() );
                TWarp& warp = test.look.GetScreenWarp();
                const Float32 dark[ 3 ] = { 0.5f, 0.7f, 1.0f }, bright[ 3 ] = { 1.0f, 0.85f, 0.6f };
                for ( UInt32 way=0; way<3; ++way )
                {
                    const Float32 strength = 1 == way ? 0.4f : 1.0f, saturation = 0.5f, contrast = 1.3f, edge = 2 == way ? 1.0f : 0.0f;
                    warp.SetFilter( Ogre::ColourValue( dark[ 0 ], dark[ 1 ], dark[ 2 ] ), Ogre::ColourValue( bright[ 0 ], bright[ 1 ], bright[ 2 ] ), saturation, contrast, edge );
                    warp.SetFilterStrength( strength );
                    test.Draw();
                    UInt32 wrong = 0;
                    for ( UInt32 y=0; y<256; ++y )
                        for ( UInt32 x=0; x<256; ++x )
                        {
                            const UInt8* in = static_cast< const UInt8* >( plain.getData( 0 ).at( x, y, 0 ) );
                            const UInt8* out = static_cast< const UInt8* >( test.GetPicture().getData( 0 ).at( x, y, 0 ) );
                            const Float32 light = ( 0.2126f * (Float32) in[ 0 ] + 0.7152f * (Float32) in[ 1 ] + 0.0722f * (Float32) in[ 2 ] ) / 255.0f;
                            const Float32 share = MATH::Clamp( ( light - 0.5f ) * contrast + 0.5f, 0.0f, 1.0f );
                            const Float32 u = ( (Float32) x + 0.5f ) / 128.0f - 1.0f, v = ( (Float32) y + 0.5f ) / 128.0f - 1.0f;
                            const Float32 ramp = MATH::Clamp( ( u * u + v * v - 0.3f ) / 1.1f, 0.0f, 1.0f );
                            const Float32 amount = strength * ( 1.0f + ( ramp * ramp * ( 3.0f - 2.0f * ramp ) - 1.0f ) * edge );
                            for ( UInt32 c=0; c<3; ++c )
                            {
                                const Float32 value = (Float32) in[ c ] / 255.0f;
                                const Float32 graded = MATH::Clamp( ( light + ( value - light ) * saturation - 0.5f ) * contrast + 0.5f, 0.0f, 1.0f ) * ( dark[ c ] + ( bright[ c ] - dark[ c ] ) * share );
                                wrong += fabsf( ( value + ( graded - value ) * amount ) * 255.0f - (Float32) out[ c ] ) > 2.0f ? 1 : 0;
                            }
                        }
                    ASSERT_TRUE( 0 == wrong );
                    ASSERT_TRUE( CheckPicture( renderer, 0 == way ? "filter" : ( 1 == way ? "filter_part" : "filter_edge" ), test.GetPicture() ) );
                }
            }
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

/** The mean difference of a picture to one with four times as many pixels along each side */
static Float32
GetErrorTo( const Ogre::Image2& large, const Ogre::Image2& picture )
{GUCEF_TRACE;

    Float64 sum = 0.0;
    for ( UInt32 y=0; y<picture.getHeight(); ++y )
        for ( UInt32 x=0; x<picture.getWidth(); ++x )
        {
            Float32 mean = 0.0f;
            for ( UInt32 i=0; i<16; ++i )
                mean += ReadBetween( large, (Float32) ( 4 * x + i % 4 ), (Float32) ( 4 * y + i / 4 ), 1 ) / 16.0f;
            sum += fabsf( mean - ReadBetween( picture, (Float32) x, (Float32) y, 1 ) );
        }
    return (Float32) ( sum / ( (Float64) picture.getWidth() * (Float64) picture.getHeight() ) );
}

/*-------------------------------------------------------------------------*/

static void
TestAntialiasing( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Screen warp: the antialiasing is on without being asked for, brings slanted edges closer to a picture with sixteen times the pixels, and leaves flat areas" )
        try
        {
            const TLook untouched;
            ASSERT_TRUE( untouched.IsEnabled( TLook::FEATURE_ANTIALIASING ) && 1.0f == untouched.GetAntialiasingStrength() );
            Ogre::Image2 pictures[ 3 ];
            for ( UInt32 way=0; way<3; ++way )
            {
                CLookTestScene test( false, 0 == way ? 512 : 128 );
                test.AddLamp( Ogre::Vector3( 0.7f, 0.7f, 0.7f ), 0.0f, 0.0f, 2.6f )->getParentSceneNode()->roll( Ogre::Degree( 11.0f ) );
                test.look.Enable( TLook::FEATURE_ANTIALIASING, 2 == way );
                ASSERT_TRUE( test.Create( GetPlainLook() ) && 1.0f == test.look.GetAntialiasingStrength() );
                test.Draw();
                pictures[ way ] = test.GetPicture();
            }
            const Float32 without = GetErrorTo( pictures[ 0 ], pictures[ 1 ] ), with = GetErrorTo( pictures[ 0 ], pictures[ 2 ] );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Screen warp tests on " << renderer << ": the edges differ by " << without << " without the antialiasing and by " << with << " with it" );
            ASSERT_TRUE( with < 0.6f * without );
            for ( UInt32 i=0; i<128; ++i )
            {
                ASSERT_TRUE( 0 == memcmp( pictures[ 1 ].getData( 0 ).at( i, 64, 0 ), pictures[ 2 ].getData( 0 ).at( i, 64, 0 ), 4 ) || i < 45 || i > 83 );
                ASSERT_TRUE( 0 == memcmp( pictures[ 1 ].getData( 0 ).at( i, 4, 0 ), pictures[ 2 ].getData( 0 ).at( i, 4, 0 ), 4 ) );
            }
            ASSERT_TRUE( CheckPicture( renderer, "antialiasing_off", pictures[ 1 ] ) );
            ASSERT_TRUE( CheckPicture( renderer, "antialiasing_on", pictures[ 2 ] ) );
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

static void
TestOutline( const char* renderer )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Screen warp: an object in the queue of the outline has a line where it is behind the scene and none where it is seen, for both kinds of geometry" )
        try
        {
            for ( UInt32 kind=0; kind<2; ++kind )
            {
                CLookTestScene test( 1 == kind, 256 );
                test.AddLamp( Ogre::Vector3( 0.05f, 0.05f, 0.05f ), 0.0f, 0.0f, 12.0f )->getParentSceneNode()->translate( 0.0f, 0.0f, -3.0f );
                // the wall covers the right half
                test.AddLamp( Ogre::Vector3( 0.1f, 0.1f, 0.5f ), 1.5f, 0.0f, 3.0f );
                const CORE::CString material = CORE::CString( "OutlineTest" ) + renderer + CORE::ToString( kind );
                Ogre::HlmsPbsDatablock* datablock = MakeMaterialTestDatablock( material.C_String(), Ogre::Vector3::ZERO );
                datablock->setSpecular( Ogre::Vector3::ZERO );
                datablock->setEmissive( Ogre::Vector3( 0.6f, 0.1f, 0.1f ) );
                Ogre::MovableObject* object = 0 == kind ? static_cast< Ogre::MovableObject* >( test.scene.AddItem( material.C_String(), Ogre::Vector3( 0.0f, 0.0f, -1.0f ), 1.6f ) )
                                                        : static_cast< Ogre::MovableObject* >( test.scene.AddEntity( material.C_String(), Ogre::Vector3( 0.0f, 0.0f, -1.0f ), 1.6f ) );
                test.look.Enable( TLook::FEATURE_ANTIALIASING, false );
                ASSERT_TRUE( test.Create( GetPlainLook() ) );
                test.Draw();
                const Ogre::Image2 plain( test.GetPicture() );
                ASSERT_TRUE( 1 == test.look.GetBuildCount() );

                TOutline& outline = test.look.GetOutline();
                outline.SetColour( Ogre::ColourValue( 1.0f, 1.0f, 0.0f ) );
                outline.SetWidth( 3.0f );
                object->setRenderQueueGroup( 0 == kind ? (UInt8) TOutline::V2Queue : (UInt8) TOutline::V1Queue );
                test.Draw();
                ASSERT_TRUE( 2 == test.look.GetBuildCount() );
                ASSERT_TRUE( CheckPicture( renderer, 0 == kind ? "outline" : "outline_v1", test.GetPicture() ) );

                // the square ends at 0.8 x 6 / 7 on the plane of the wall
                const Ogre::Real end = 0.8f * 6.0f / 7.0f, pixel = 2.0f * HalfWidth / 256.0f;
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Screen warp tests on " << renderer << ": the line has " << test.Byte( end + 1.5f * pixel, 0.0f, 0 ) << ", the hidden part " << test.Byte( 0.3f, 0.0f, 0 ) << ", the wall " << test.Byte( 1.2f, 0.0f, 0 ) );
                ASSERT_TRUE( test.Byte( end + 1.5f * pixel, 0.0f, 0 ) > 245 && test.Byte( end + 1.5f * pixel, 0.0f, 1 ) > 245 && test.Byte( end + 1.5f * pixel, 0.0f, 2 ) < 20 );
                const Ogre::Real same[ 4 ][ 2 ] = { { -0.4f, 0.0f }, { -1.0f, 0.0f }, { 1.2f, 0.0f }, { -end - 1.5f * pixel, 0.0f } };
                for ( UInt32 i=0; i<4; ++i )
                {
                    const size_t x = (size_t) ( ( same[ i ][ 0 ] / HalfWidth * 0.5f + 0.5f ) * 256.0f );
                    ASSERT_TRUE( 0 == memcmp( plain.getData( 0 ).at( x, 128, 0 ), test.GetPicture().getData( 0 ).at( x, 128, 0 ), 4 ) );
                }
                const size_t hidden = (size_t) ( ( 0.3f / HalfWidth * 0.5f + 0.5f ) * 256.0f );
                const Float32 wall = (Float32) static_cast< const UInt8* >( plain.getData( 0 ).at( hidden, 128, 0 ) )[ 0 ];
                ASSERT_TRUE( fabsf( (Float32) test.Byte( 0.3f, 0.0f, 0 ) - ( wall + ( 255.0f - wall ) * 0.15f ) ) <= 2.0f );

                // in front of the wall there is nothing to show; the pass stays for the next time
                Ogre::Node* node = object->getParentNode();
                node->setPosition( 0.0f, 0.0f, 0.5f );
                test.Draw();
                const Ogre::Image2 front( test.GetPicture() );
                outline.SetStrength( 0.0f );
                test.Draw();
                ASSERT_TRUE( 3 == test.look.GetBuildCount() && IsSamePicture( front, test.GetPicture() ) );

                // off, and off by the feature
                node->setPosition( 0.0f, 0.0f, -1.0f );
                test.Draw();
                ASSERT_TRUE( IsSamePicture( plain, test.GetPicture() ) );
                outline.SetStrength( 1.0f );
                test.look.Enable( TLook::FEATURE_OUTLINE, false );
                test.Draw();
                ASSERT_TRUE( 3 == test.look.GetBuildCount() && IsSamePicture( plain, test.GetPicture() ) );

                // all parts at once
                test.look.Enable( TLook::FEATURE_OUTLINE, true );
                test.look.Enable( TLook::FEATURE_ANTIALIASING, true );
                test.look.GetScreenWarp().SetSource( 0, Ogre::Vector3( 0.6f, 0.3f, 0.0f ), 1.2f, 0.6f, 0.3f );
                test.look.GetScreenWarp().SetFilter( Ogre::ColourValue( 0.6f, 0.8f, 1.0f ), Ogre::ColourValue::White, 0.6f, 1.2f );
                test.look.GetScreenWarp().SetFilterStrength( 0.7f );
                test.Draw();
                ASSERT_TRUE( 4 == test.look.GetBuildCount() );
                ASSERT_TRUE( CheckPicture( renderer, 0 == kind ? "finish_all" : "finish_all_v1", test.GetPicture() ) );
            }
        }
        END_OF_RENDERER_TESTCASE
}

/*-------------------------------------------------------------------------*/

static void
TestScreenWarpOnRenderer( const char* renderer )
{GUCEF_TRACE;

    PictureIndex = 0;
    TestOff( renderer );
    TestWarp( renderer );
    TestFilter( renderer );
    TestAntialiasing( renderer );
    TestOutline( renderer );
}

/*-------------------------------------------------------------------------*/

void
PerformOgreNextScreenWarpTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRENEXT.ScreenWarp" );
    RunOnMaterialTestRenderers( "Screen warp tests", TestScreenWarpOnRenderer );
    for ( size_t p=0; p<ReferencePictures.size(); ++p )
        delete ReferencePictures[ p ];
    ReferencePictures.clear();
}

/*-------------------------------------------------------------------------*/
