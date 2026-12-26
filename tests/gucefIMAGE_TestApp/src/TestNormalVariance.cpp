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

#include "TestNormalVariance.h"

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

/** Random numbers that are the same on every run */
class CRandom
{
    public:

    CRandom( void ) : m_state( 4711 ) {}

    Float64 Next( void )
    {
        m_state = m_state * 1664525u + 1013904223u;
        return ( (Float64) ( m_state >> 8 ) + 0.5 ) / 16777216.0;
    }

    /** Normal distribution with a deviation of 1 */
    Float64 NextGauss( void )
    {
        const Float64 radius = sqrt( -2.0 * log( Next() ) );
        return radius * cos( 6.283185307179586 * Next() );
    }

    private:

    UInt32 m_state;
};

/*-------------------------------------------------------------------------*/

void
SetNormal( Float32* texel, Float64 slopeX, Float64 slopeY )
{
    const Float64 length = sqrt( slopeX * slopeX + slopeY * slopeY + 1.0 );
    texel[ 0 ] = (Float32) ( slopeX / length );
    texel[ 1 ] = (Float32) ( slopeY / length );
    texel[ 2 ] = (Float32) ( 1.0 / length );
}

/*-------------------------------------------------------------------------*/

/** Signed normals of slopes with the spread per axis around a tilt */
IMAGE::TPixelMapPtr
MakeRelief( UInt32 size, Float64 spread, Float64 tilt )
{
    IMAGE::TPixelMapPtr map( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, size, size, IMAGE::PSF_RGB, GUCEF::DATATYPE_LE_FLOAT32 ) );
    Float32* texels = static_cast< Float32* >( map->GetDataPtr() );
    CRandom random;
    for ( UInt32 i=0; i<size * size; ++i )
        SetNormal( texels + (size_t) i * 3, tilt + spread * random.NextGauss(), spread * random.NextGauss() );
    return map;
}

/*-------------------------------------------------------------------------*/

/** The same normals in 8 bits from 0 to 1; without depth the third channel is 0, as BC5 is decoded */
IMAGE::TPixelMapPtr
ToBytes( const IMAGE::CPixelMap& relief, bool withDepth )
{
    IMAGE::TPixelMapPtr map( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, relief.GetWidthInPixels(), relief.GetHeightInPixels(), IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) );
    const Float32* source = static_cast< const Float32* >( relief.GetDataPtr() );
    UInt8* texels = static_cast< UInt8* >( map->GetDataPtr() );
    for ( size_t i=0; i<relief.GetPixelCount(); ++i )
    {
        for ( UInt32 c=0; c<3; ++c )
            texels[ i * 4 + c ] = 2 == c && !withDepth ? 0 : (UInt8) ( ( source[ i * 3 + c ] * 0.5f + 0.5f ) * 255.0f + 0.5f );
        texels[ i * 4 + 3 ] = 255;
    }
    return map;
}

/*-------------------------------------------------------------------------*/

Float64
MeanOf( const IMAGE::CPixelMap& map )
{
    const UInt8* texels = static_cast< const UInt8* >( map.GetDataPtr() );
    Float64 sum = 0.0;
    for ( UInt32 i=0; i<map.GetPixelCount(); ++i )
        sum += texels[ i ] / 255.0;
    return sum / map.GetPixelCount();
}

/*-------------------------------------------------------------------------*/

bool
IsNear( Float64 a, Float64 b, Float64 tolerance )
{
    return fabs( a - b ) <= tolerance;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformNormalVarianceTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefIMAGE.NormalVariance" );

    GUCEF_TESTFW_TESTCASE( "NormalVariance: The width of a lobe on normals with a spread" )
    try
    {
        // the length of the average normal and the width that a lobe of the width 0.1 gets, which is the square of the roughness
        const Float32 table[ 4 ][ 2 ] = { { 0.9975f, 0.122f }, { 0.990f, 0.171f }, { 0.964f, 0.284f }, { 0.907f, 0.436f } };
        const Float32 roughness = (Float32) sqrt( 0.1 );
        for ( UInt32 i=0; i<4; ++i )
        {
            const Float32 widened = IMAGE::CNormalVariance::GetRoughness( roughness, table[ i ][ 0 ] );
            ASSERT_TRUE( IsNear( widened * widened, table[ i ][ 1 ], 0.01 ) );
        }

        // no spread changes nothing, also for a length that rounding brought above 1; normals without a common direction are as rough as it gets
        ASSERT_TRUE( roughness == IMAGE::CNormalVariance::GetRoughness( roughness, 1.0f ) && roughness == IMAGE::CNormalVariance::GetRoughness( roughness, 1.001f ) );
        ASSERT_TRUE( 1.0f == IMAGE::CNormalVariance::GetRoughness( roughness, 0.0f ) && 1.0f == IMAGE::CNormalVariance::GetRoughness( 1.0f, 0.9f ) );
        for ( Float32 length=0.0f; length<1.0f; length+=0.01f )
            ASSERT_TRUE( IMAGE::CNormalVariance::GetRoughness( roughness, length ) >= roughness && IMAGE::CNormalVariance::GetRoughness( roughness, length ) <= 1.0f );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "NormalVariance: The roughness of a relief that is made smaller" )
    try
    {
        const Float64 spreads[ 4 ] = { 0.05, 0.10, 0.20, 0.35 };
        const Float64 widths[ 4 ] = { 0.122, 0.171, 0.284, 0.436 };
        for ( UInt32 i=0; i<4; ++i )
        {
            IMAGE::TPixelMapPtr relief = MakeRelief( 256, spreads[ i ], 0.0 );
            IMAGE::TPixelMapPtr result;
            Float32 gain = 0.0f;
            ASSERT_TRUE( IMAGE::CNormalVariance::MakeRoughness( *relief, true, 1.0f, GUCEF_NULL, 0, (Float32) sqrt( 0.1 ), IMAGE::WRAPMODE_REPEAT, 1, 1, result, gain ) );
            const Float64 roughness = MeanOf( *result );
            ASSERT_TRUE( IsNear( roughness * roughness, widths[ i ], 0.01 ) && IsNear( gain, roughness - sqrt( 0.1 ), 0.01 ) );

            // stored in 8 bits, and without the third channel
            IMAGE::TPixelMapPtr stored, twoChannels;
            ASSERT_TRUE( IMAGE::CNormalVariance::MakeRoughness( *ToBytes( *relief, true ), false, 1.0f, GUCEF_NULL, 0, (Float32) sqrt( 0.1 ), IMAGE::WRAPMODE_REPEAT, 1, 1, stored, gain ) );
            ASSERT_TRUE( IMAGE::CNormalVariance::MakeRoughness( *ToBytes( *relief, false ), false, 1.0f, GUCEF_NULL, 0, (Float32) sqrt( 0.1 ), IMAGE::WRAPMODE_REPEAT, 1, 1, twoChannels, gain ) );
            ASSERT_TRUE( IsNear( MeanOf( *stored ), roughness, 0.01 ) && IsNear( MeanOf( *twoChannels ), roughness, 0.01 ) );
        }

        // the scale of the normal map counts: 0 leaves no relief, half of it half the spread
        IMAGE::TPixelMapPtr relief = MakeRelief( 256, 0.20, 0.0 );
        IMAGE::TPixelMapPtr none, half;
        Float32 gain = 1.0f;
        ASSERT_TRUE( IMAGE::CNormalVariance::MakeRoughness( *relief, true, 0.0f, GUCEF_NULL, 0, 0.5f, IMAGE::WRAPMODE_REPEAT, 4, 4, none, gain ) );
        ASSERT_TRUE( 0.0f == gain && IsNear( MeanOf( *none ), 0.5, 0.003 ) );
        ASSERT_TRUE( IMAGE::CNormalVariance::MakeRoughness( *relief, true, 0.5f, GUCEF_NULL, 0, (Float32) sqrt( 0.1 ), IMAGE::WRAPMODE_REPEAT, 1, 1, half, gain ) );
        ASSERT_TRUE( IsNear( MeanOf( *half ) * MeanOf( *half ), 0.171, 0.01 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "NormalVariance: Normals that are equal change nothing at any size" )
    try
    {
        // a tilted plane, with the rounding of 8 bits
        IMAGE::TPixelMapPtr plane = MakeRelief( 64, 0.0, 0.6 );
        IMAGE::TPixelMapPtr stored = ToBytes( *plane, true );
        IMAGE::TPixelMapPtr roughness( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, 64, 64, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) );
        UInt8* texels = static_cast< UInt8* >( roughness->GetDataPtr() );
        for ( UInt32 i=0; i<64 * 64 * 4; ++i )
            texels[ i ] = 1 == i % 4 ? (UInt8) ( ( i / 4 ) % 256 ) : 77;
        for ( UInt32 size=64; size>0; size/=2 )
        {
            IMAGE::TPixelMapPtr flat;
            Float32 gain = 1.0f;
            ASSERT_TRUE( IMAGE::CNormalVariance::MakeRoughness( *stored, false, 1.0f, GUCEF_NULL, 0, 0.4f, IMAGE::WRAPMODE_CLAMP, size, size, flat, gain ) );
            ASSERT_TRUE( 0.0f == gain && size == flat->GetWidthInPixels() && IMAGE::PSF_SINGLE_CHANNEL_GRAYSCALE == flat->GetPixelStorageFormat() );
            const UInt8* values = static_cast< const UInt8* >( flat->GetDataPtr() );
            for ( UInt32 i=0; i<size * size; ++i )
                ASSERT_TRUE( 102 == values[ i ] );
        }

        // of the same size: the channel as it is, times the factor
        IMAGE::TPixelMapPtr same, scaled;
        Float32 gain = 1.0f;
        ASSERT_TRUE( IMAGE::CNormalVariance::MakeRoughness( *stored, false, 1.0f, &(*roughness), 1, 1.0f, IMAGE::WRAPMODE_REPEAT, 64, 64, same, gain ) );
        ASSERT_TRUE( IMAGE::CNormalVariance::MakeRoughness( *stored, false, 1.0f, &(*roughness), 1, 0.5f, IMAGE::WRAPMODE_REPEAT, 64, 64, scaled, gain ) );
        for ( UInt32 i=0; i<64 * 64; ++i )
        {
            const Int32 value = (Int32) ( i % 256 );
            ASSERT_TRUE( value == static_cast< const UInt8* >( same->GetDataPtr() )[ i ] );
            ASSERT_TRUE( IsNear( static_cast< const UInt8* >( scaled->GetDataPtr() )[ i ], value * 0.5, 0.51 ) );
        }
        ASSERT_TRUE( 0.0f == gain );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "NormalVariance: The variance of both pictures adds up, whatever their sizes" )
    try
    {
        // a checkerboard of smooth and rough: the square of the width is what is averaged
        IMAGE::TPixelMapPtr checker( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, 32, 32, IMAGE::PSF_SINGLE_CHANNEL_GRAYSCALE, GUCEF::DATATYPE_UINT8 ) );
        for ( UInt32 i=0; i<32 * 32; ++i )
            static_cast< UInt8* >( checker->GetDataPtr() )[ i ] = ( i % 32 + i / 32 ) % 2 ? 255 : 0;
        IMAGE::TPixelMapPtr plane = MakeRelief( 8, 0.0, 0.0 );
        IMAGE::TPixelMapPtr result;
        Float32 gain = 1.0f;
        ASSERT_TRUE( IMAGE::CNormalVariance::MakeRoughness( *plane, true, 1.0f, &(*checker), 0, 1.0f, IMAGE::WRAPMODE_REPEAT, 16, 16, result, gain ) );
        ASSERT_TRUE( IsNear( MeanOf( *result ), sqrt( sqrt( 0.5 ) ), 0.003 ) && 0.0f == gain );

        // with a relief of another size: alpha squared 0.01 and the slopes
        IMAGE::TPixelMapPtr relief = MakeRelief( 256, 0.20, 0.3 );
        for ( UInt32 i=0; i<32 * 32; ++i )
            static_cast< UInt8* >( checker->GetDataPtr() )[ i ] = ( i % 32 + i / 32 ) % 2 ? (UInt8) ( sqrt( sqrt( 0.02 ) ) * 255.0 + 0.5 ) : 0;
        ASSERT_TRUE( IMAGE::CNormalVariance::MakeRoughness( *relief, true, 1.0f, &(*checker), 0, 1.0f, IMAGE::WRAPMODE_REPEAT, 1, 1, result, gain ) );
        IMAGE::TPixelMapPtr even;
        ASSERT_TRUE( IMAGE::CNormalVariance::MakeRoughness( *relief, true, 1.0f, GUCEF_NULL, 0, (Float32) sqrt( 0.1 ), IMAGE::WRAPMODE_REPEAT, 1, 1, even, gain ) );
        ASSERT_TRUE( IsNear( MeanOf( *result ), MeanOf( *even ), 0.006 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "NormalVariance: A chain has the levels of a call per level" )
    try
    {
        IMAGE::TPixelMapPtr relief = ToBytes( *MakeRelief( 100, 0.25, 0.2 ), true );
        IMAGE::TPixelMapPtr roughness( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, 40, 60, IMAGE::PSF_RGB, GUCEF::DATATYPE_UINT8 ) );
        for ( UInt32 i=0; i<40 * 60 * 3; ++i )
            static_cast< UInt8* >( roughness->GetDataPtr() )[ i ] = (UInt8) ( 60 + i % 97 );
        const UInt32 targets[ 4 ][ 2 ] = { { 100, 100 }, { 48, 32 }, { 25, 20 }, { 128, 64 } };
        for ( UInt32 c=0; c<4; ++c )
        {
            IMAGE::CNormalVariance::TPixelMapPtrVector levels;
            Float32 largestGain = 0.0f;
            ASSERT_TRUE( IMAGE::CNormalVariance::MakeRoughnessLevels( *relief, false, 1.0f, &(*roughness), 2, 0.9f, IMAGE::WRAPMODE_REPEAT, targets[ c ][ 0 ], targets[ c ][ 1 ], 99, levels, largestGain ) );
            ASSERT_TRUE( levels.size() == IMAGE::CMipChainGenerator::GetLevelCount( targets[ c ][ 0 ], targets[ c ][ 1 ], 1 ) );
            Float32 gains = 0.0f;
            for ( size_t l=0; l<levels.size(); ++l )
            {
                IMAGE::TPixelMapPtr one;
                Float32 gain = 0.0f;
                ASSERT_TRUE( IMAGE::CNormalVariance::MakeRoughness( *relief, false, 1.0f, &(*roughness), 2, 0.9f, IMAGE::WRAPMODE_REPEAT, levels[ l ]->GetWidthInPixels(), levels[ l ]->GetHeightInPixels(), one, gain ) );
                gains = gain > gains ? gain : gains;
                const UInt8* a = static_cast< const UInt8* >( one->GetDataPtr() );
                const UInt8* b = static_cast< const UInt8* >( levels[ l ]->GetDataPtr() );
                for ( UInt32 i=0; i<one->GetPixelCount(); ++i )
                    ASSERT_TRUE( a[ i ] == b[ i ] || a[ i ] + 1 == b[ i ] || a[ i ] == b[ i ] + 1 );
            }
            ASSERT_TRUE( IsNear( gains, largestGain, 0.0001 ) && largestGain > 0.05f );
            IMAGE::CNormalVariance::TPixelMapPtrVector two;
            ASSERT_TRUE( IMAGE::CNormalVariance::MakeRoughnessLevels( *relief, false, 1.0f, &(*roughness), 2, 0.9f, IMAGE::WRAPMODE_REPEAT, targets[ c ][ 0 ], targets[ c ][ 1 ], 2, two, largestGain ) && 2 == two.size() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "NormalVariance: What is not supported leaves the results as they are" )
    try
    {
        IMAGE::TPixelMapPtr relief = MakeRelief( 8, 0.1, 0.0 );
        IMAGE::TPixelMapPtr result = relief;
        Float32 gain = 7.0f;
        IMAGE::CPixelMap single( GUCEF_NULL, 8, 8, IMAGE::PSF_SINGLE_CHANNEL_GRAYSCALE, GUCEF::DATATYPE_UINT8 );
        IMAGE::CPixelMap palettised( GUCEF_NULL, 8, 8, IMAGE::PSF_PALETTE_INDICES, GUCEF::DATATYPE_UINT8 );
        ASSERT_FALSE( IMAGE::CNormalVariance::MakeRoughness( single, false, 1.0f, GUCEF_NULL, 0, 1.0f, IMAGE::WRAPMODE_REPEAT, 4, 4, result, gain ) );
        ASSERT_FALSE( IMAGE::CNormalVariance::MakeRoughness( palettised, false, 1.0f, GUCEF_NULL, 0, 1.0f, IMAGE::WRAPMODE_REPEAT, 4, 4, result, gain ) );
        ASSERT_FALSE( IMAGE::CNormalVariance::MakeRoughness( *relief, true, 1.0f, GUCEF_NULL, 0, 1.0f, IMAGE::WRAPMODE_REPEAT, 0, 4, result, gain ) );
        ASSERT_FALSE( IMAGE::CNormalVariance::MakeRoughness( *relief, true, 1.0f, &single, 1, 1.0f, IMAGE::WRAPMODE_REPEAT, 4, 4, result, gain ) );
        ASSERT_TRUE( 7.0f == gain && result.GetPointerAlways() == relief.GetPointerAlways() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
