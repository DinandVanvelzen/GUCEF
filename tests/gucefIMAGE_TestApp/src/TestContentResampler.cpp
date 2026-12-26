/*
 *  gucefIMAGE_TestApp: Test application for the gucefIMAGE module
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

#include <string.h>
#include <math.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEFIMAGE_H
#include "gucefIMAGE.h"
#define GUCEFIMAGE_H
#endif /* GUCEFIMAGE_H ? */

#include "TestContentResampler.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

typedef IMAGE::CContentResampler TResampler;

/*-------------------------------------------------------------------------*/

IMAGE::TPixelMapPtr
MakePicture( UInt32 width, UInt32 height, IMAGE::TPixelStorageFormat format )
{
    return IMAGE::TPixelMapPtr( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, width, height, format, GUCEF::DATATYPE_UINT8 ) );
}

/*-------------------------------------------------------------------------*/

UInt8*
GetTexels( IMAGE::TPixelMapPtr& picture )
{
    return static_cast< UInt8* >( picture->GetDataPtr() );
}

/*-------------------------------------------------------------------------*/

Float64
LengthOf( const UInt8* texel )
{
    Float64 sum = 0.0;
    for ( UInt32 c=0; c<3; ++c )
        sum += ( texel[ c ] / 127.5 - 1.0 ) * ( texel[ c ] / 127.5 - 1.0 );
    return sqrt( sum );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformContentResamplerTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefIMAGE.ContentResampler" );

    GUCEF_TESTFW_TESTCASE( "ContentResampler: A tilted plane keeps its tilt at every size and a relief gets normals of unit length" )
    try
    {
        const IMAGE::TResampleFilter filters[ 4 ] = { IMAGE::RESAMPLEFILTER_BOX, IMAGE::RESAMPLEFILTER_TRIANGLE, IMAGE::RESAMPLEFILTER_KAISER, IMAGE::RESAMPLEFILTER_LANCZOS3 };
        IMAGE::TPixelMapPtr plane = MakePicture( 32, 32, IMAGE::PSF_RGB );
        IMAGE::TPixelMapPtr relief = MakePicture( 32, 32, IMAGE::PSF_RGB );
        for ( UInt32 i=0; i<32 * 32; ++i )
        {
            const UInt8 tilted[ 3 ] = { 204, 128, 230 };       // 0.6, 0, 0.8
            memcpy( GetTexels( plane ) + i * 3, tilted, 3 );
            const UInt8 other[ 3 ] = { (UInt8) ( i % 2 ? 204 : 51 ), 128, 230 };
            memcpy( GetTexels( relief ) + i * 3, other, 3 );
        }
        const UInt32 sizes[ 6 ] = { 64, 31, 16, 12, 5, 1 };
        for ( UInt32 f=0; f<4; ++f )
            for ( UInt32 s=0; s<6; ++s )
            {
                IMAGE::TPixelMapPtr result;
                ASSERT_TRUE( TResampler::Resample( *plane, sizes[ s ], sizes[ s ], TResampler::CONTENT_NORMAL, filters[ f ], IMAGE::COLOURSPACE_SRGB, IMAGE::WRAPMODE_REPEAT, false, result ) );
                ASSERT_TRUE( sizes[ s ] == result->GetWidthInPixels() && sizes[ s ] == result->GetHeightInPixels() && IMAGE::PSF_RGB == result->GetPixelStorageFormat() );
                for ( UInt32 i=0; i<sizes[ s ] * sizes[ s ]; ++i )
                    ASSERT_TRUE( abs( GetTexels( result )[ i * 3 ] - 204 ) <= 1 && abs( GetTexels( result )[ i * 3 + 1 ] - 128 ) <= 1 && abs( GetTexels( result )[ i * 3 + 2 ] - 230 ) <= 1 );
                ASSERT_TRUE( TResampler::Resample( *relief, sizes[ s ], sizes[ s ], TResampler::CONTENT_NORMAL, filters[ f ], IMAGE::COLOURSPACE_SRGB, IMAGE::WRAPMODE_REPEAT, false, result ) );
                for ( UInt32 i=0; i<sizes[ s ] * sizes[ s ]; ++i )
                    ASSERT_TRUE( fabs( LengthOf( GetTexels( result ) + i * 3 ) - 1.0 ) < 0.015 );
            }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ContentResampler: The colour of texels without opacity does not reach the others" )
    try
    {
        // green that covers, red that does not
        IMAGE::TPixelMapPtr sprite = MakePicture( 16, 16, IMAGE::PSF_RGBA );
        for ( UInt32 i=0; i<256; ++i )
        {
            const bool isCovering = i % 16 < 7;
            UInt8* texel = GetTexels( sprite ) + i * 4;
            texel[ 0 ] = isCovering ? 0 : 255;
            texel[ 1 ] = isCovering ? 200 : 0;
            texel[ 2 ] = 0;
            texel[ 3 ] = isCovering ? 255 : 0;
        }
        IMAGE::TPixelMapPtr weighted, plain;
        ASSERT_TRUE( TResampler::Resample( *sprite, 4, 4, TResampler::CONTENT_COLOUR_WITH_OPACITY, IMAGE::RESAMPLEFILTER_KAISER, IMAGE::COLOURSPACE_SRGB, IMAGE::WRAPMODE_CLAMP, false, weighted ) );
        ASSERT_TRUE( TResampler::Resample( *sprite, 4, 4, TResampler::CONTENT_COLOUR, IMAGE::RESAMPLEFILTER_KAISER, IMAGE::COLOURSPACE_SRGB, IMAGE::WRAPMODE_CLAMP, false, plain ) );
        UInt32 edges = 0;
        for ( UInt32 i=0; i<16; ++i )
        {
            const UInt8* texel = GetTexels( weighted ) + i * 4;
            ASSERT_TRUE( texel[ 3 ] == GetTexels( plain )[ i * 4 + 3 ] );
            if ( texel[ 3 ] < 20 )
                continue;
            ASSERT_TRUE( texel[ 0 ] <= 2 && abs( texel[ 1 ] - 200 ) <= 2 );
            if ( texel[ 3 ] < 235 )
            {
                ++edges;
                ASSERT_TRUE( GetTexels( plain )[ i * 4 ] > 60 );
            }
        }
        ASSERT_TRUE( edges >= 4 );

        // opacity needs an alpha
        IMAGE::TPixelMapPtr opaque = MakePicture( 16, 16, IMAGE::PSF_RGB );
        const IMAGE::CPixelMap* before = weighted.GetPointerAlways();
        ASSERT_FALSE( TResampler::Resample( *opaque, 4, 4, TResampler::CONTENT_COLOUR_WITH_OPACITY, IMAGE::RESAMPLEFILTER_KAISER, IMAGE::COLOURSPACE_SRGB, IMAGE::WRAPMODE_CLAMP, false, weighted ) );
        ASSERT_TRUE( before == weighted.GetPointerAlways() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ContentResampler: Colour is averaged as light, data as it is and roughness as its fourth power" )
    try
    {
        IMAGE::TPixelMapPtr checker = MakePicture( 16, 16, IMAGE::PSF_RGB );
        for ( UInt32 i=0; i<256 * 3; ++i )
            GetTexels( checker )[ i ] = ( ( i / 3 ) % 16 + ( i / 3 ) / 16 ) % 2 ? 255 : 0;
        const TResampler::TContent contents[ 3 ] = { TResampler::CONTENT_COLOUR, TResampler::CONTENT_DATA, TResampler::CONTENT_ROUGHNESS };
        const Int32 expected[ 3 ] = { 188, 128, 214 };         // 0.5 as sRGB, 0.5, and the fourth root of 0.5
        for ( UInt32 c=0; c<3; ++c )
        {
            IMAGE::TPixelMapPtr result;
            ASSERT_TRUE( TResampler::Resample( *checker, 8, 8, contents[ c ], IMAGE::RESAMPLEFILTER_BOX, IMAGE::COLOURSPACE_SRGB, IMAGE::WRAPMODE_REPEAT, false, result ) );
            for ( UInt32 i=0; i<64 * 3; ++i )
                ASSERT_TRUE( abs( GetTexels( result )[ i ] - expected[ c ] ) <= 1 );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ContentResampler: Data and roughness get no ringing at an edge" )
    try
    {
        IMAGE::TPixelMapPtr step = MakePicture( 64, 8, IMAGE::PSF_SINGLE_CHANNEL_GRAYSCALE );
        for ( UInt32 i=0; i<64 * 8; ++i )
            GetTexels( step )[ i ] = i % 64 < 30 ? 60 : 190;
        const IMAGE::TResampleFilter filters[ 2 ] = { IMAGE::RESAMPLEFILTER_KAISER, IMAGE::RESAMPLEFILTER_LANCZOS3 };
        for ( UInt32 f=0; f<2; ++f )
        {
            IMAGE::TPixelMapPtr data, roughness, ringing;
            ASSERT_TRUE( TResampler::Resample( *step, 17, 8, TResampler::CONTENT_DATA, filters[ f ], IMAGE::COLOURSPACE_LINEAR, IMAGE::WRAPMODE_CLAMP, false, data ) );
            ASSERT_TRUE( TResampler::Resample( *step, 17, 8, TResampler::CONTENT_ROUGHNESS, filters[ f ], IMAGE::COLOURSPACE_LINEAR, IMAGE::WRAPMODE_CLAMP, false, roughness ) );
            ASSERT_TRUE( IMAGE::CPixelMapResampler::Resample( *step, 17, 8, filters[ f ], IMAGE::COLOURSPACE_LINEAR, IMAGE::WRAPMODE_CLAMP, ringing ) );
            UInt32 beyond = 0;
            for ( UInt32 i=0; i<17 * 8; ++i )
            {
                ASSERT_TRUE( GetTexels( data )[ i ] >= 60 && GetTexels( data )[ i ] <= 190 && GetTexels( roughness )[ i ] >= 60 && GetTexels( roughness )[ i ] <= 190 );
                beyond += GetTexels( ringing )[ i ] < 60 || GetTexels( ringing )[ i ] > 190 ? 1 : 0;
            }
            ASSERT_TRUE( beyond > 0 );
        }

        // the mipmaps of roughness are filtered the same way
        IMAGE::CMipChainSettings settings;
        settings.content = IMAGE::IMAGECONTENT_ROUGHNESS;
        IMAGE::TImageContent content = IMAGE::IMAGECONTENT_COLOUR;
        ASSERT_TRUE( IMAGE::FromString( IMAGE::ToString( settings.content ), content ) && IMAGE::IMAGECONTENT_ROUGHNESS == content );
        IMAGE::CMipChainGenerator::TPixelMapPtrVector levels;
        ASSERT_TRUE( IMAGE::CMipChainGenerator::Generate( *step, settings, levels ) && 7 == levels.size() );
        for ( size_t l=0; l<levels.size(); ++l )
            for ( UInt32 i=0; i<levels[ l ]->GetPixelCount(); ++i )
                ASSERT_TRUE( GetTexels( levels[ l ] )[ i ] >= 60 && GetTexels( levels[ l ] )[ i ] <= 190 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ContentResampler: A picture of the target size is copied and what cannot be scaled is refused" )
    try
    {
        IMAGE::TPixelMapPtr picture = MakePicture( 8, 8, IMAGE::PSF_RGBA );
        for ( UInt32 i=0; i<8 * 8 * 4; ++i )
            GetTexels( picture )[ i ] = (UInt8) ( i * 7 );
        for ( UInt32 c=TResampler::CONTENT_COLOUR; c<=TResampler::CONTENT_DATA; ++c )
        {
            IMAGE::TPixelMapPtr copy;
            ASSERT_TRUE( TResampler::Resample( *picture, 8, 8, (TResampler::TContent) c, IMAGE::RESAMPLEFILTER_KAISER, IMAGE::COLOURSPACE_SRGB, IMAGE::WRAPMODE_REPEAT, false, copy ) );
            ASSERT_TRUE( copy.GetPointerAlways() != picture.GetPointerAlways() && 0 == memcmp( GetTexels( copy ), GetTexels( picture ), 8 * 8 * 4 ) );
        }
        IMAGE::TPixelMapPtr result;
        IMAGE::TPixelMapPtr palettised = MakePicture( 8, 8, IMAGE::PSF_PALETTE_INDICES );
        IMAGE::TPixelMapPtr single = MakePicture( 8, 8, IMAGE::PSF_SINGLE_CHANNEL_GRAYSCALE );
        ASSERT_FALSE( TResampler::Resample( *palettised, 8, 8, TResampler::CONTENT_DATA, IMAGE::RESAMPLEFILTER_BOX, IMAGE::COLOURSPACE_LINEAR, IMAGE::WRAPMODE_REPEAT, false, result ) );
        ASSERT_FALSE( TResampler::Resample( *picture, 0, 8, TResampler::CONTENT_COLOUR, IMAGE::RESAMPLEFILTER_BOX, IMAGE::COLOURSPACE_LINEAR, IMAGE::WRAPMODE_REPEAT, false, result ) );
        ASSERT_FALSE( TResampler::Resample( *single, 4, 4, TResampler::CONTENT_NORMAL, IMAGE::RESAMPLEFILTER_BOX, IMAGE::COLOURSPACE_LINEAR, IMAGE::WRAPMODE_REPEAT, false, result ) );
        ASSERT_TRUE( result.IsNULL() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
