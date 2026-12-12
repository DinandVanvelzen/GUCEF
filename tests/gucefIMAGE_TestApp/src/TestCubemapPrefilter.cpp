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

#include <math.h>
#include <string.h>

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

#include "TestCubemapPrefilter.h"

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

typedef IMAGE::CCubemapPrefilter TPrefilter;

/** A cube of 6 faces, filled by a callback of the face direction */
struct SCube
{
    UInt32 size;
    TPrefilter::TFloatVector faces[ 6 ];
    const Float32* pointers[ 6 ];

    explicit SCube( UInt32 sizeOfSide ) : size( sizeOfSide )
    {
        for ( UInt32 f=0; f<6; ++f )
            faces[ f ].assign( (size_t) size * size * 4, 0.0f );
        UpdatePointers();
    }

    void UpdatePointers( void )
    {
        for ( UInt32 f=0; f<6; ++f )
            pointers[ f ] = &faces[ f ][ 0 ];
    }
};

/*-------------------------------------------------------------------------*/

void
FillUniform( SCube& cube, Float32 r, Float32 g, Float32 b, Float32 a )
{
    for ( UInt32 f=0; f<6; ++f )
        for ( size_t i=0; i<cube.faces[ f ].size(); i+=4 )
        {
            cube.faces[ f ][ i ] = r; cube.faces[ f ][ i + 1 ] = g; cube.faces[ f ][ i + 2 ] = b; cube.faces[ f ][ i + 3 ] = a;
        }
}

/*-------------------------------------------------------------------------*/

void
FillDirectionEncoded( SCube& cube )
{
    for ( UInt32 f=0; f<6; ++f )
        for ( UInt32 y=0; y<cube.size; ++y )
            for ( UInt32 x=0; x<cube.size; ++x )
            {
                Float32 d[ 3 ];
                TPrefilter::GetTexelDirection( f, x, y, cube.size, d );
                const Float32 length = sqrtf( d[ 0 ] * d[ 0 ] + d[ 1 ] * d[ 1 ] + d[ 2 ] * d[ 2 ] );
                Float32* p = &cube.faces[ f ][ (size_t) ( y * cube.size + x ) * 4 ];
                p[ 0 ] = d[ 0 ] / length; p[ 1 ] = d[ 1 ] / length; p[ 2 ] = d[ 2 ] / length; p[ 3 ] = 1.0f;
            }
}

/*-------------------------------------------------------------------------*/

/** The centre texel of the face of a level, the cube size being even: texel ( size / 2, size / 2 ) */
const Float32*
Texel( const TPrefilter::TLevel& level, UInt32 face, UInt32 x, UInt32 y )
{
    return &level.faces[ face ][ (size_t) ( y * level.size + x ) * 4 ];
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

static void
TestPrefilterRoughness( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "CubemapPrefilter: roughness per mip of the conventions" )
    try
    {
        ASSERT_TRUE( 0 == TPrefilter::GetMipCount( 0 ) && 1 == TPrefilter::GetMipCount( 1 ) && 4 == TPrefilter::GetMipCount( 8 ) );
        ASSERT_TRUE( 8 == TPrefilter::GetMipCount( 128 ) && 4 == TPrefilter::GetMipCount( 12 ) && 9 == TPrefilter::GetMipCount( 256 ) );

        const TPrefilter::TConvention conventions[ 3 ] = { TPrefilter::CONVENTION_UNREAL, TPrefilter::CONVENTION_UNITY, TPrefilter::CONVENTION_FILAMENT };
        for ( UInt32 c=0; c<3; ++c )
        {
            for ( UInt32 mipCount=1; mipCount<=11; ++mipCount )
            {
                ASSERT_TRUE( 0.0f == TPrefilter::GetRoughnessOfMip( conventions[ c ], 0, mipCount ) );
                Float32 previous = 0.0f;
                for ( UInt32 mip=1; mip<mipCount; ++mip )
                {
                    const Float32 r = TPrefilter::GetRoughnessOfMip( conventions[ c ], mip, mipCount );
                    ASSERT_TRUE( r >= previous && r > 0.0f && r <= 1.0f );
                    previous = r;
                }
            }
        }

        // Unreal: the mip before the last is roughness 1 and mip = mipCount - 2 + 1.2 log2( roughness )
        ASSERT_TRUE( 1.0f == TPrefilter::GetRoughnessOfMip( TPrefilter::CONVENTION_UNREAL, 6, 8 ) );
        ASSERT_TRUE( 1.0f == TPrefilter::GetRoughnessOfMip( TPrefilter::CONVENTION_UNREAL, 7, 8 ) );
        for ( UInt32 mip=1; mip<6; ++mip )
        {
            const Float32 r = TPrefilter::GetRoughnessOfMip( TPrefilter::CONVENTION_UNREAL, mip, 8 );
            ASSERT_TRUE( fabsf( ( 6.0f + 1.2f * log2f( r ) ) - (Float32) mip ) < 1e-3f );
        }
        // Unity: mip = r ( 1.7 - 0.7 r ) 6
        ASSERT_TRUE( 1.0f == TPrefilter::GetRoughnessOfMip( TPrefilter::CONVENTION_UNITY, 6, 8 ) && 1.0f == TPrefilter::GetRoughnessOfMip( TPrefilter::CONVENTION_UNITY, 7, 8 ) );
        for ( UInt32 mip=1; mip<6; ++mip )
        {
            const Float32 r = TPrefilter::GetRoughnessOfMip( TPrefilter::CONVENTION_UNITY, mip, 8 );
            ASSERT_TRUE( fabsf( r * ( 1.7f - 0.7f * r ) * 6.0f - (Float32) mip ) < 1e-3f );
        }
        // Filament: mip = ( mipCount - 1 ) r ( 2 - r ), the last mip is 1
        ASSERT_TRUE( 1.0f == TPrefilter::GetRoughnessOfMip( TPrefilter::CONVENTION_FILAMENT, 7, 8 ) );
        for ( UInt32 mip=1; mip<7; ++mip )
        {
            const Float32 r = TPrefilter::GetRoughnessOfMip( TPrefilter::CONVENTION_FILAMENT, mip, 8 );
            ASSERT_TRUE( fabsf( r * ( 2.0f - r ) * 7.0f - (Float32) mip ) < 1e-3f );
        }

        // the face directions of a cube of one texel are the axes
        const Float32 axes[ 6 ][ 3 ] = { { 1, 0, 0 }, { -1, 0, 0 }, { 0, 1, 0 }, { 0, -1, 0 }, { 0, 0, 1 }, { 0, 0, -1 } };
        for ( UInt32 f=0; f<6; ++f )
        {
            Float32 d[ 3 ];
            TPrefilter::GetTexelDirection( f, 0, 0, 1, d );
            ASSERT_TRUE( d[ 0 ] == axes[ f ][ 0 ] && d[ 1 ] == axes[ f ][ 1 ] && d[ 2 ] == axes[ f ][ 2 ] );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestPrefilterOutput( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "CubemapPrefilter: mip 0 is the input, the chain runs to 1x1" )
    try
    {
        const TPrefilter::TConvention conventions[ 3 ] = { TPrefilter::CONVENTION_UNREAL, TPrefilter::CONVENTION_UNITY, TPrefilter::CONVENTION_FILAMENT };
        SCube cube( 8 );
        UInt32 state = 99;
        for ( UInt32 f=0; f<6; ++f )
            for ( size_t i=0; i<cube.faces[ f ].size(); ++i )
            {
                state = state * 1664525u + 1013904223u;
                cube.faces[ f ][ i ] = (Float32) ( state >> 8 ) / 1048576.0f;
            }
        for ( UInt32 c=0; c<3; ++c )
        {
            TPrefilter filter( conventions[ c ], 32 );
            TPrefilter::TLevelVector levels;
            ASSERT_TRUE( filter.Prefilter( cube.pointers, cube.size, levels ) );
            ASSERT_TRUE( 4 == levels.size() );
            ASSERT_TRUE( 8 == levels[ 0 ].size && 4 == levels[ 1 ].size && 2 == levels[ 2 ].size && 1 == levels[ 3 ].size );
            for ( UInt32 f=0; f<6; ++f )
            {
                ASSERT_TRUE( levels[ 0 ].faces[ f ].size() == cube.faces[ f ].size() );
                ASSERT_TRUE( 0 == memcmp( &levels[ 0 ].faces[ f ][ 0 ], &cube.faces[ f ][ 0 ], cube.faces[ f ].size() * sizeof( Float32 ) ) );
                for ( UInt32 mip=1; mip<4; ++mip )
                    ASSERT_TRUE( levels[ mip ].faces[ f ].size() == (size_t) levels[ mip ].size * levels[ mip ].size * 4 );
            }
        }

        // a size that is not a power of two
        SCube odd( 12 );
        FillUniform( odd, 1.0f, 1.0f, 1.0f, 1.0f );
        TPrefilter filter;
        TPrefilter::TLevelVector levels;
        ASSERT_TRUE( filter.Prefilter( odd.pointers, odd.size, levels ) );
        ASSERT_TRUE( 4 == levels.size() && 12 == levels[ 0 ].size && 6 == levels[ 1 ].size && 3 == levels[ 2 ].size && 1 == levels[ 3 ].size );

        // refused input leaves the output alone
        TPrefilter::TLevelVector untouched;
        untouched.resize( 2 );
        const Float32* withNull[ 6 ] = { odd.pointers[ 0 ], odd.pointers[ 1 ], GUCEF_NULL, odd.pointers[ 3 ], odd.pointers[ 4 ], odd.pointers[ 5 ] };
        ASSERT_FALSE( filter.Prefilter( withNull, odd.size, untouched ) );
        ASSERT_FALSE( filter.Prefilter( odd.pointers, 0, untouched ) );
        ASSERT_TRUE( 2 == untouched.size() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "CubemapPrefilter: a uniform cube stays uniform in every mip and convention" )
    try
    {
        const TPrefilter::TConvention conventions[ 3 ] = { TPrefilter::CONVENTION_UNREAL, TPrefilter::CONVENTION_UNITY, TPrefilter::CONVENTION_FILAMENT };
        SCube cube( 16 );
        FillUniform( cube, 0.5f, 3.0f, 20.0f, 0.25f );
        for ( UInt32 c=0; c<3; ++c )
        {
            TPrefilter filter( conventions[ c ], 128 );
            TPrefilter::TLevelVector levels;
            ASSERT_TRUE( filter.Prefilter( cube.pointers, cube.size, levels ) );
            ASSERT_TRUE( 5 == levels.size() );
            bool uniform = true;
            const Float32 expected[ 4 ] = { 0.5f, 3.0f, 20.0f, 0.25f };
            for ( size_t mip=0; mip<levels.size(); ++mip )
                for ( UInt32 f=0; f<6; ++f )
                    for ( size_t i=0; i<levels[ mip ].faces[ f ].size(); ++i )
                        if ( fabsf( levels[ mip ].faces[ f ][ i ] - expected[ i % 4 ] ) > 1e-4f * expected[ i % 4 ] )
                            uniform = false;
            ASSERT_TRUE( uniform );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "CubemapPrefilter: the lobe is centred on the texel direction and widens with the mip" )
    try
    {
        // the value is the direction: the filtered value of a texel points along its own direction, shorter with the roughness
        SCube cube( 16 );
        FillDirectionEncoded( cube );
        TPrefilter filter( TPrefilter::CONVENTION_UNITY, 128 );
        TPrefilter::TLevelVector levels;
        ASSERT_TRUE( filter.Prefilter( cube.pointers, cube.size, levels ) );

        Float32 previousLength = 1.1f;
        for ( UInt32 mip=1; mip<4; ++mip )
        {
            const TPrefilter::TLevel& level = levels[ mip ];
            Float32 lengthSum = 0.0f;
            UInt32 count = 0;
            for ( UInt32 f=0; f<6; ++f )
            {
                for ( UInt32 y=0; y<level.size; ++y )
                {
                    for ( UInt32 x=0; x<level.size; ++x )
                    {
                        Float32 d[ 3 ];
                        TPrefilter::GetTexelDirection( f, x, y, level.size, d );
                        const Float32 dl = sqrtf( d[ 0 ] * d[ 0 ] + d[ 1 ] * d[ 1 ] + d[ 2 ] * d[ 2 ] );
                        const Float32* p = Texel( level, f, x, y );
                        const Float32 length = sqrtf( p[ 0 ] * p[ 0 ] + p[ 1 ] * p[ 1 ] + p[ 2 ] * p[ 2 ] );
                        const Float32 cosine = ( p[ 0 ] * d[ 0 ] + p[ 1 ] * d[ 1 ] + p[ 2 ] * d[ 2 ] ) / ( length * dl );
                        ASSERT_TRUE( cosine > 0.98f );
                        lengthSum += length;
                        ++count;
                    }
                }
            }
            const Float32 meanLength = lengthSum / (Float32) count;
            ASSERT_TRUE( meanLength < previousLength && meanLength > 0.0f );
            previousLength = meanLength;
        }

        // light on the +Z face reaches the texels of the +X face next to it with the roughness, and leaves the lit face
        SCube lit( 16 );
        for ( size_t i=0; i<lit.faces[ 4 ].size(); i+=4 )
            lit.faces[ 4 ][ i ] = lit.faces[ 4 ][ i + 1 ] = lit.faces[ 4 ][ i + 2 ] = lit.faces[ 4 ][ i + 3 ] = 10.0f;
        TPrefilter::TLevelVector spread;
        ASSERT_TRUE( filter.Prefilter( lit.pointers, lit.size, spread ) );
        const Float32 front0 = Texel( spread[ 0 ], 4, 8, 8 )[ 0 ];
        const Float32 frontSmooth = Texel( spread[ 1 ], 4, 4, 4 )[ 0 ];
        const Float32 frontRough = Texel( spread[ 3 ], 4, 1, 1 )[ 0 ];
        ASSERT_TRUE( 10.0f == front0 && frontRough < frontSmooth && frontSmooth <= 10.0f && frontRough > 0.0f );
        Float32 sideSmooth = 0.0f, sideRough = 0.0f;
        for ( UInt32 y=0; y<spread[ 1 ].size; ++y )
            for ( UInt32 x=0; x<spread[ 1 ].size; ++x )
                sideSmooth += Texel( spread[ 1 ], 0, x, y )[ 0 ];
        for ( UInt32 y=0; y<spread[ 3 ].size; ++y )
            for ( UInt32 x=0; x<spread[ 3 ].size; ++x )
                sideRough += Texel( spread[ 3 ], 0, x, y )[ 0 ];
        sideSmooth /= (Float32) ( spread[ 1 ].size * spread[ 1 ].size );
        sideRough /= (Float32) ( spread[ 3 ].size * spread[ 3 ].size );
        ASSERT_TRUE( sideSmooth > 0.0f && sideRough > sideSmooth );
        // the opposite face is never lit: the lobe only covers the hemisphere of the texel direction
        ASSERT_TRUE( 0.0f == Texel( spread[ 1 ], 5, 4, 4 )[ 0 ] && 0.0f == Texel( spread[ 3 ], 5, 1, 1 )[ 0 ] );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "CubemapPrefilter: the output is deterministic and the sample count is a setting" )
    try
    {
        SCube cube( 8 );
        UInt32 state = 7;
        for ( UInt32 f=0; f<6; ++f )
            for ( size_t i=0; i<cube.faces[ f ].size(); ++i )
            {
                state = state * 1664525u + 1013904223u;
                cube.faces[ f ][ i ] = (Float32) ( state >> 8 ) / 1048576.0f;
            }
        TPrefilter filter( TPrefilter::CONVENTION_FILAMENT, 64 );
        ASSERT_TRUE( 64 == filter.GetSampleCount() && TPrefilter::CONVENTION_FILAMENT == filter.GetConvention() );
        TPrefilter::TLevelVector first, second;
        ASSERT_TRUE( filter.Prefilter( cube.pointers, cube.size, first ) && filter.Prefilter( cube.pointers, cube.size, second ) );
        for ( size_t mip=0; mip<first.size(); ++mip )
            for ( UInt32 f=0; f<6; ++f )
                ASSERT_TRUE( 0 == memcmp( &first[ mip ].faces[ f ][ 0 ], &second[ mip ].faces[ f ][ 0 ], first[ mip ].faces[ f ].size() * sizeof( Float32 ) ) );

        filter.SetSampleCount( 0 );
        ASSERT_TRUE( 1 == filter.GetSampleCount() );
        TPrefilter::TLevelVector single;
        ASSERT_TRUE( filter.Prefilter( cube.pointers, cube.size, single ) && 4 == single.size() );
        filter.SetConvention( TPrefilter::CONVENTION_UNREAL );
        ASSERT_TRUE( TPrefilter::CONVENTION_UNREAL == filter.GetConvention() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformCubemapPrefilterTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefIMAGE.CubemapPrefilter" );

    TestPrefilterRoughness();
    TestPrefilterOutput();
}

/*-------------------------------------------------------------------------*/
