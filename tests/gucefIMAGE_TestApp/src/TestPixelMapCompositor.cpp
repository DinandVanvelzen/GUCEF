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
#include <stdlib.h>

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

#include "TestPixelMapCompositor.h"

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

IMAGE::TPixelMapPtr
MakeMap( UInt32 width, UInt32 height, IMAGE::TPixelStorageFormat format = IMAGE::PSF_RGBA )
{
    return IMAGE::TPixelMapPtr( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, width, height, format, GUCEF::DATATYPE_UINT8 ) );
}

UInt8*
TexelAt( IMAGE::CPixelMap& map, UInt32 x, UInt32 y )
{
    return static_cast< UInt8* >( map.GetDataAtScanLine( y ) ) + (size_t) x * map.GetSizeOfPixelInBytes();
}

/** x / 255 rounded to the nearest integer, written the plain way */
UInt32
ReferenceDivide255( UInt32 x )
{
    return ( x + 127 ) / 255;
}

UInt32
Sum( IMAGE::CPixelMap& map )
{
    const UInt8* data = static_cast< const UInt8* >( map.GetDataPtr() );
    UInt32 sum = 0;
    for ( UInt32 i=0; i<map.GetTotalSizeInBytes(); ++i )
        sum += data[ i ];
    return sum;
}

Int32
Difference( UInt32 a, UInt32 b )
{
    return a > b ? (Int32) ( a - b ) : (Int32) ( b - a );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformPixelMapCompositorTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefIMAGE.PixelMapCompositor" );

    GUCEF_TESTFW_TESTCASE( "PixelMapCompositor: Fill sets a clipped rectangle and writes the channels in the order of the map" )
    try
    {
        IMAGE::TPixelMapPtr rgba = MakeMap( 4, 4 );
        ASSERT_TRUE( IMAGE::CPixelMapCompositor::Fill( *rgba, -2, 1, 4, 2, 10, 20, 30, 255 ) );
        for ( UInt32 y=0; y<4; ++y )
        {
            for ( UInt32 x=0; x<4; ++x )
            {
                const UInt8* texel = TexelAt( *rgba, x, y );
                const bool inside = x < 2 && ( 1 == y || 2 == y );
                ASSERT_TRUE( inside ? ( 10 == texel[ 0 ] && 20 == texel[ 1 ] && 30 == texel[ 2 ] && 255 == texel[ 3 ] ) : ( 0 == texel[ 0 ] && 0 == texel[ 3 ] ) );
            }
        }
        IMAGE::TPixelMapPtr bgra = MakeMap( 2, 1, IMAGE::PSF_BGRA );
        ASSERT_TRUE( IMAGE::CPixelMapCompositor::Fill( *bgra, 0, 0, 2, 1, 10, 20, 30, 40 ) );
        const UInt8* texel = TexelAt( *bgra, 1, 0 );
        ASSERT_TRUE( 30 == texel[ 0 ] && 20 == texel[ 1 ] && 10 == texel[ 2 ] && 40 == texel[ 3 ] );
        // nothing of the rectangle is inside: fine, nothing happens
        ASSERT_TRUE( IMAGE::CPixelMapCompositor::Fill( *rgba, 100, 100, 5, 5, 1, 1, 1, 1 ) );
        ASSERT_TRUE( IMAGE::CPixelMapCompositor::Fill( *rgba, 0, 0, 0, 5, 1, 1, 1, 1 ) );
        ASSERT_TRUE( 0 == TexelAt( *rgba, 3, 3 )[ 3 ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "PixelMapCompositor: maps of other formats are refused and left alone" )
    try
    {
        IMAGE::TPixelMapPtr rgb = MakeMap( 2, 2, IMAGE::PSF_RGB );
        IMAGE::TPixelMapPtr rgba = MakeMap( 2, 2 );
        IMAGE::TPixelMapPtr mask = MakeMap( 2, 2, IMAGE::PSF_SINGLE_CHANNEL_ALPHA );
        ASSERT_FALSE( IMAGE::CPixelMapCompositor::Fill( *rgb, 0, 0, 2, 2, 1, 2, 3, 4 ) );
        ASSERT_FALSE( IMAGE::CPixelMapCompositor::Blit( *rgb, 0, 0, 2, 2, *rgba, 0, 0 ) );
        ASSERT_FALSE( IMAGE::CPixelMapCompositor::Blit( *rgba, 0, 0, 2, 2, *rgba, 0, 0 ) );
        ASSERT_FALSE( IMAGE::CPixelMapCompositor::FillMasked( *rgba, 0, 0, *rgba, 0, 0, 2, 2, 1, 2, 3, 4 ) );
        ASSERT_FALSE( IMAGE::CPixelMapCompositor::MultiplyMask( *mask, 0, 0, *mask, 0, 0, 2, 2 ) );
        ASSERT_FALSE( IMAGE::CPixelMapCompositor::CopyRect( *rgb, 0, 0, 2, 2, *rgba, 0, 0 ) );
        ASSERT_TRUE( 0 == Sum( *rgb ) && 0 == Sum( *rgba ) && 0 == Sum( *mask ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "PixelMapCompositor: CopyRect copies clipped rectangles, also inside one map with overlap" )
    try
    {
        IMAGE::TPixelMapPtr source = MakeMap( 4, 2 );
        for ( UInt32 x=0; x<4; ++x )
            for ( UInt32 y=0; y<2; ++y )
                TexelAt( *source, x, y )[ 0 ] = (UInt8) ( 10 * ( y * 4 + x + 1 ) );
        IMAGE::TPixelMapPtr target = MakeMap( 3, 3 );
        ASSERT_TRUE( IMAGE::CPixelMapCompositor::CopyRect( *source, 1, 0, 3, 2, *target, 1, 2 ) );
        // only the row 2 of the target and the columns 1 and 2 fit; the source columns 1 and 2 of row 0 arrive
        ASSERT_TRUE( 20 == TexelAt( *target, 1, 2 )[ 0 ] && 30 == TexelAt( *target, 2, 2 )[ 0 ] && 0 == TexelAt( *target, 0, 2 )[ 0 ] && 0 == TexelAt( *target, 1, 1 )[ 0 ] );

        // a row shifted right by one inside the map, and a column block shifted down: the values must not smear
        IMAGE::TPixelMapPtr line = MakeMap( 5, 1 );
        for ( UInt32 x=0; x<5; ++x )
            TexelAt( *line, x, 0 )[ 0 ] = (UInt8) ( x + 1 );
        ASSERT_TRUE( IMAGE::CPixelMapCompositor::CopyRect( *line, 0, 0, 4, 1, *line, 1, 0 ) );
        ASSERT_TRUE( 1 == TexelAt( *line, 0, 0 )[ 0 ] && 1 == TexelAt( *line, 1, 0 )[ 0 ] && 2 == TexelAt( *line, 2, 0 )[ 0 ] && 3 == TexelAt( *line, 3, 0 )[ 0 ] && 4 == TexelAt( *line, 4, 0 )[ 0 ] );
        IMAGE::TPixelMapPtr column = MakeMap( 1, 4 );
        for ( UInt32 y=0; y<4; ++y )
            TexelAt( *column, 0, y )[ 0 ] = (UInt8) ( y + 1 );
        ASSERT_TRUE( IMAGE::CPixelMapCompositor::CopyRect( *column, 0, 0, 1, 3, *column, 0, 1 ) );
        ASSERT_TRUE( 1 == TexelAt( *column, 0, 0 )[ 0 ] && 1 == TexelAt( *column, 0, 1 )[ 0 ] && 2 == TexelAt( *column, 0, 2 )[ 0 ] && 3 == TexelAt( *column, 0, 3 )[ 0 ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "PixelMapCompositor: Blit is bit exact against the reference formula for every source alpha and destination value" )
    try
    {
        IMAGE::TPixelMapPtr source = MakeMap( 1, 1 );
        IMAGE::TPixelMapPtr target = MakeMap( 1, 1 );
        UInt32 wrong = 0;
        for ( UInt32 alpha=0; alpha<256; ++alpha )
        {
            for ( UInt32 value=0; value<256; ++value )
            {
                // a valid premultiplied source: colour channels at most alpha
                UInt8* s = TexelAt( *source, 0, 0 );
                s[ 0 ] = (UInt8) alpha; s[ 1 ] = (UInt8) ( alpha / 2 ); s[ 2 ] = 0; s[ 3 ] = (UInt8) alpha;
                UInt8* d = TexelAt( *target, 0, 0 );
                d[ 0 ] = d[ 1 ] = d[ 2 ] = (UInt8) value; d[ 3 ] = (UInt8) value;
                IMAGE::CPixelMapCompositor::Blit( *source, 0, 0, 1, 1, *target, 0, 0 );
                const UInt32 inverse = 255 - alpha;
                const UInt32 e0 = alpha + ReferenceDivide255( value * inverse );
                const UInt32 e1 = alpha / 2 + ReferenceDivide255( value * inverse );
                const UInt32 e2 = ReferenceDivide255( value * inverse );
                const UInt8* r = TexelAt( *target, 0, 0 );
                if ( 0 == alpha )
                {
                    if ( r[ 0 ] != value || r[ 3 ] != value ) ++wrong;
                }
                else
                if ( r[ 0 ] != e0 || r[ 1 ] != e1 || r[ 2 ] != e2 || r[ 3 ] != e0 )
                    ++wrong;
            }
        }
        ASSERT_TRUE( 0 == wrong );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "PixelMapCompositor: Blit with opacity, opaque sources, clipping and swapped channel orders" )
    try
    {
        IMAGE::TPixelMapPtr source = MakeMap( 2, 2 );
        ASSERT_TRUE( IMAGE::CPixelMapCompositor::Fill( *source, 0, 0, 2, 2, 255, 0, 0, 255 ) );
        IMAGE::TPixelMapPtr target = MakeMap( 3, 3, IMAGE::PSF_BGRA );
        ASSERT_TRUE( IMAGE::CPixelMapCompositor::Fill( *target, 0, 0, 3, 3, 0, 0, 255, 255 ) );
        // opaque red over opaque blue, the source rgba and the target bgra: red arrives as red
        ASSERT_TRUE( IMAGE::CPixelMapCompositor::Blit( *source, 0, 0, 2, 2, *target, 2, 2 ) );
        const UInt8* corner = TexelAt( *target, 2, 2 );
        ASSERT_TRUE( 0 == corner[ 0 ] && 0 == corner[ 1 ] && 255 == corner[ 2 ] && 255 == corner[ 3 ] );     // the only texel that fits
        ASSERT_TRUE( 255 == TexelAt( *target, 1, 1 )[ 0 ] && 0 == TexelAt( *target, 1, 1 )[ 2 ] );            // blue untouched, in the order of the target
        // half opacity: red scaled to 128, over blue
        ASSERT_TRUE( IMAGE::CPixelMapCompositor::Blit( *source, 0, 0, 1, 1, *target, 0, 0, 128 ) );
        const UInt8* mixed = TexelAt( *target, 0, 0 );
        ASSERT_TRUE( ReferenceDivide255( 255 * 128 ) == mixed[ 2 ] && ReferenceDivide255( 255 * 127 ) == mixed[ 0 ] && 255 == mixed[ 3 ] );
        // a source rectangle partly outside the source: its first texel arrives at the target texel ( 1, 1 ), the 2 x 2 source ends at ( 2, 2 )
        IMAGE::TPixelMapPtr clipTarget = MakeMap( 4, 4 );
        ASSERT_TRUE( IMAGE::CPixelMapCompositor::Blit( *source, -1, -1, 3, 3, *clipTarget, 0, 0 ) );
        ASSERT_TRUE( 255 == TexelAt( *clipTarget, 1, 1 )[ 3 ] && 255 == TexelAt( *clipTarget, 2, 2 )[ 3 ] && 0 == TexelAt( *clipTarget, 0, 0 )[ 3 ] && 0 == TexelAt( *clipTarget, 3, 3 )[ 3 ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "PixelMapCompositor: FillMasked weights a colour by the coverage of the mask" )
    try
    {
        IMAGE::TPixelMapPtr mask = MakeMap( 4, 1, IMAGE::PSF_SINGLE_CHANNEL_ALPHA );
        const UInt8 coverage[ 4 ] = { 0, 255, 128, 51 };
        memcpy( mask->GetDataPtr(), coverage, 4 );
        IMAGE::TPixelMapPtr target = MakeMap( 4, 1 );
        ASSERT_TRUE( IMAGE::CPixelMapCompositor::Fill( *target, 0, 0, 4, 1, 40, 40, 40, 255 ) );
        ASSERT_TRUE( IMAGE::CPixelMapCompositor::FillMasked( *target, 0, 0, *mask, 0, 0, 4, 1, 200, 0, 0, 200 ) );
        ASSERT_TRUE( 40 == TexelAt( *target, 0, 0 )[ 0 ] );
        ASSERT_TRUE( 200 + ReferenceDivide255( 40 * 55 ) == TexelAt( *target, 1, 0 )[ 0 ] );
        // 128 of 255: the colour and its alpha scaled, then drawn over
        const UInt32 scaledRed = ReferenceDivide255( 200 * 128 );
        const UInt32 scaledAlpha = ReferenceDivide255( 200 * 128 );
        ASSERT_TRUE( scaledRed + ReferenceDivide255( 40 * ( 255 - scaledAlpha ) ) == TexelAt( *target, 2, 0 )[ 0 ] );
        ASSERT_TRUE( ReferenceDivide255( 40 * ( 255 - scaledAlpha ) ) == TexelAt( *target, 2, 0 )[ 1 ] );
        // an offset into the mask
        IMAGE::TPixelMapPtr other = MakeMap( 2, 1 );
        ASSERT_TRUE( IMAGE::CPixelMapCompositor::FillMasked( *other, 0, 0, *mask, 1, 0, 2, 1, 10, 10, 10, 255 ) );
        ASSERT_TRUE( 10 == TexelAt( *other, 0, 0 )[ 0 ] && ReferenceDivide255( 10 * 128 ) == TexelAt( *other, 1, 0 )[ 0 ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "PixelMapCompositor: BlitMasked draws a picture through coverage and opacity, clipped to all three maps" )
    try
    {
        IMAGE::TPixelMapPtr source = MakeMap( 2, 1 );
        ASSERT_TRUE( IMAGE::CPixelMapCompositor::Fill( *source, 0, 0, 2, 1, 200, 0, 0, 200 ) );
        IMAGE::TPixelMapPtr mask = MakeMap( 3, 1, IMAGE::PSF_SINGLE_CHANNEL_ALPHA );
        const UInt8 coverage[ 3 ] = { 255, 128, 0 };
        memcpy( mask->GetDataPtr(), coverage, 3 );
        IMAGE::TPixelMapPtr target = MakeMap( 3, 1 );
        ASSERT_TRUE( IMAGE::CPixelMapCompositor::Fill( *target, 0, 0, 3, 1, 40, 40, 40, 255 ) );
        ASSERT_TRUE( IMAGE::CPixelMapCompositor::BlitMasked( *source, 0, 0, 2, 1, *target, 0, 0, *mask, 0, 0 ) );
        // full coverage: the picture over the target; 128: scaled by 128 / 255 first
        ASSERT_TRUE( 200 + ReferenceDivide255( 40 * 55 ) == TexelAt( *target, 0, 0 )[ 0 ] );
        const UInt32 scaled = ReferenceDivide255( 200 * 128 );
        const UInt32 scaledAlpha = ReferenceDivide255( 200 * 128 );
        ASSERT_TRUE( scaled + ReferenceDivide255( 40 * ( 255 - scaledAlpha ) ) == TexelAt( *target, 1, 0 )[ 0 ] );
        ASSERT_TRUE( 40 == TexelAt( *target, 2, 0 )[ 0 ] );
        // a mask that starts left of the rectangle and a source offset: the origins stay in step
        IMAGE::TPixelMapPtr other = MakeMap( 2, 1 );
        ASSERT_TRUE( IMAGE::CPixelMapCompositor::BlitMasked( *source, 0, 0, 2, 1, *other, 0, 0, *mask, 1, 0 ) );
        ASSERT_TRUE( ReferenceDivide255( 200 * 128 ) == TexelAt( *other, 0, 0 )[ 0 ] && 0 == TexelAt( *other, 1, 0 )[ 0 ] );
        ASSERT_FALSE( IMAGE::CPixelMapCompositor::BlitMasked( *source, 0, 0, 2, 1, *source, 0, 0, *mask, 0, 0 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "PixelMapCompositor: the linear policy mixes in linear light, the default as the values are" )
    try
    {
        IMAGE::TPixelMapPtr half = MakeMap( 1, 1 );
        ASSERT_TRUE( IMAGE::CPixelMapCompositor::Fill( *half, 0, 0, 1, 1, 128, 128, 128, 128 ) );
        IMAGE::TPixelMapPtr naive = MakeMap( 1, 1 );
        IMAGE::TPixelMapPtr linear = MakeMap( 1, 1 );
        ASSERT_TRUE( IMAGE::CPixelMapCompositor::Fill( *naive, 0, 0, 1, 1, 0, 0, 0, 255 ) );
        ASSERT_TRUE( IMAGE::CPixelMapCompositor::Fill( *linear, 0, 0, 1, 1, 0, 0, 0, 255 ) );
        ASSERT_TRUE( IMAGE::CPixelMapCompositor::Blit( *half, 0, 0, 1, 1, *naive, 0, 0 ) );
        ASSERT_TRUE( IMAGE::CPixelMapCompositor::Blit( *half, 0, 0, 1, 1, *linear, 0, 0, 255, IMAGE::BLENDPOLICY_LINEAR ) );
        // white at 50 percent over black: 128 as the values go, 188 in linear light
        ASSERT_TRUE( 128 == TexelAt( *naive, 0, 0 )[ 0 ] );
        ASSERT_TRUE( Difference( TexelAt( *linear, 0, 0 )[ 0 ], 188 ) <= 2 && 255 == TexelAt( *linear, 0, 0 )[ 3 ] );
        // opaque stays, transparent leaves the target, over nothing the source arrives as it is
        IMAGE::TPixelMapPtr opaque = MakeMap( 1, 1 );
        ASSERT_TRUE( IMAGE::CPixelMapCompositor::Fill( *opaque, 0, 0, 1, 1, 9, 8, 7, 255 ) );
        ASSERT_TRUE( IMAGE::CPixelMapCompositor::Blit( *opaque, 0, 0, 1, 1, *linear, 0, 0, 255, IMAGE::BLENDPOLICY_LINEAR ) );
        ASSERT_TRUE( 9 == TexelAt( *linear, 0, 0 )[ 0 ] && 8 == TexelAt( *linear, 0, 0 )[ 1 ] );
        IMAGE::TPixelMapPtr empty = MakeMap( 1, 1 );
        ASSERT_TRUE( IMAGE::CPixelMapCompositor::Blit( *half, 0, 0, 1, 1, *empty, 0, 0, 255, IMAGE::BLENDPOLICY_LINEAR ) );
        ASSERT_TRUE( 128 == TexelAt( *empty, 0, 0 )[ 0 ] && 128 == TexelAt( *empty, 0, 0 )[ 3 ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "PixelMapCompositor: MultiplyMask multiplies coverage with rounding" )
    try
    {
        IMAGE::TPixelMapPtr a = MakeMap( 3, 1, IMAGE::PSF_SINGLE_CHANNEL_GRAYSCALE );
        IMAGE::TPixelMapPtr b = MakeMap( 3, 1, IMAGE::PSF_SINGLE_CHANNEL_ALPHA );
        const UInt8 av[ 3 ] = { 255, 128, 200 };
        const UInt8 bv[ 3 ] = { 128, 128, 0 };
        memcpy( a->GetDataPtr(), av, 3 );
        memcpy( b->GetDataPtr(), bv, 3 );
        ASSERT_TRUE( IMAGE::CPixelMapCompositor::MultiplyMask( *a, 0, 0, *b, 0, 0, 3, 1 ) );
        const UInt8* r = static_cast< const UInt8* >( a->GetDataPtr() );
        ASSERT_TRUE( 128 == r[ 0 ] && ReferenceDivide255( 128 * 128 ) == r[ 1 ] && 0 == r[ 2 ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_SUITE_SCOPE( "gucefIMAGE.PixelMapBlur" );

    GUCEF_TESTFW_TESTCASE( "PixelMapBlur: one box pass spreads an impulse evenly and a radius of 0 changes nothing" )
    try
    {
        IMAGE::TPixelMapPtr map = MakeMap( 9, 9, IMAGE::PSF_SINGLE_CHANNEL_ALPHA );
        *TexelAt( *map, 4, 4 ) = 255;
        IMAGE::CPixelMapBlur blur;
        ASSERT_TRUE( blur.BoxBlur( *map, 0, 0 ) );
        ASSERT_TRUE( 255 == *TexelAt( *map, 4, 4 ) && 255 == Sum( *map ) );
        ASSERT_TRUE( blur.BoxBlur( *map, 1, 1, 1 ) );
        // 255 / 3 = 85 along the row, 85 / 3 = 28 down the columns (rounded), a 3 x 3 block
        for ( UInt32 y=0; y<9; ++y )
            for ( UInt32 x=0; x<9; ++x )
                ASSERT_TRUE( ( x >= 3 && x <= 5 && y >= 3 && y <= 5 ) ? 28 == *TexelAt( *map, x, y ) : 0 == *TexelAt( *map, x, y ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "PixelMapBlur: three passes keep the total (within rounding) and make a smooth, symmetric bump" )
    try
    {
        IMAGE::TPixelMapPtr mask = MakeMap( 64, 64, IMAGE::PSF_SINGLE_CHANNEL_ALPHA );
        for ( UInt32 y=28; y<36; ++y )
            for ( UInt32 x=28; x<36; ++x )
                *TexelAt( *mask, x, y ) = 200;
        const UInt32 before = Sum( *mask );
        IMAGE::CPixelMapBlur blur;
        ASSERT_TRUE( blur.BoxBlur( *mask, 3, 3, 3 ) );
        const UInt32 after = Sum( *mask );
        ASSERT_TRUE( Difference( before, after ) <= (Int32) ( before / 20 ) );
        // symmetric around the centre of the block and highest in the middle, zero far away
        ASSERT_TRUE( *TexelAt( *mask, 31, 31 ) == *TexelAt( *mask, 32, 32 ) && *TexelAt( *mask, 28, 31 ) == *TexelAt( *mask, 35, 32 ) );
        ASSERT_TRUE( *TexelAt( *mask, 31, 31 ) > *TexelAt( *mask, 26, 31 ) && *TexelAt( *mask, 26, 31 ) > *TexelAt( *mask, 21, 31 ) );
        ASSERT_TRUE( 0 == *TexelAt( *mask, 2, 2 ) && 0 == *TexelAt( *mask, 61, 61 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "PixelMapBlur: the edge policy decides what lies beyond the picture" )
    try
    {
        IMAGE::TPixelMapPtr clamped = MakeMap( 8, 8, IMAGE::PSF_SINGLE_CHANNEL_ALPHA );
        IMAGE::TPixelMapPtr open = MakeMap( 8, 8, IMAGE::PSF_SINGLE_CHANNEL_ALPHA );
        memset( clamped->GetDataPtr(), 100, 64 );
        memset( open->GetDataPtr(), 100, 64 );
        IMAGE::CPixelMapBlur blur;
        ASSERT_TRUE( blur.BoxBlur( *clamped, 2, 2, 2, IMAGE::BLUREDGE_CLAMP ) );
        ASSERT_TRUE( blur.BoxBlur( *open, 2, 2, 2, IMAGE::BLUREDGE_TRANSPARENT ) );
        ASSERT_TRUE( 100 * 64 == Sum( *clamped ) );
        ASSERT_TRUE( *TexelAt( *open, 0, 0 ) < 100 && *TexelAt( *open, 3, 3 ) <= 100 && *TexelAt( *open, 0, 0 ) < *TexelAt( *open, 3, 3 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "PixelMapBlur: colour maps are blurred per channel, other maps are refused, and the radius follows the sigma" )
    try
    {
        IMAGE::TPixelMapPtr map = MakeMap( 9, 1 );
        UInt8* centre = TexelAt( *map, 4, 0 );
        centre[ 0 ] = 90; centre[ 1 ] = 30; centre[ 2 ] = 0; centre[ 3 ] = 255;
        IMAGE::CPixelMapBlur blur;
        ASSERT_TRUE( blur.BoxBlur( *map, 1, 0, 1 ) );
        ASSERT_TRUE( 30 == TexelAt( *map, 3, 0 )[ 0 ] && 30 == TexelAt( *map, 5, 0 )[ 0 ] && 10 == TexelAt( *map, 4, 0 )[ 1 ] && 85 == TexelAt( *map, 4, 0 )[ 3 ] );
        IMAGE::TPixelMapPtr floats( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, 2, 2, IMAGE::PSF_RGBA, GUCEF::DATATYPE_LE_FLOAT32 ) );
        ASSERT_FALSE( blur.BoxBlur( *floats, 1, 1 ) );
        IMAGE::TPixelMapPtr indices = MakeMap( 2, 2, IMAGE::PSF_PALETTE_INDICES );
        ASSERT_FALSE( blur.BoxBlur( *indices, 1, 1 ) );
        ASSERT_TRUE( 0 == IMAGE::CPixelMapBlur::GetBoxRadiusForSigma( 0.0f ) );
        ASSERT_TRUE( 2 == IMAGE::CPixelMapBlur::GetBoxRadiusForSigma( 2.0f ) );
        ASSERT_TRUE( IMAGE::CPixelMapBlur::GetBoxRadiusForSigma( 8.0f ) > IMAGE::CPixelMapBlur::GetBoxRadiusForSigma( 4.0f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "PixelMapBlur: a rectangle of the map is blurred and what lies outside it is left alone and not read" )
    try
    {
        IMAGE::TPixelMapPtr map = MakeMap( 12, 12, IMAGE::PSF_SINGLE_CHANNEL_ALPHA );
        memset( map->GetDataPtr(), 200, 144 );              // garbage outside the rectangle that must not leak in
        for ( UInt32 y=4; y<8; ++y )
            for ( UInt32 x=4; x<8; ++x )
                *TexelAt( *map, x, y ) = 0;
        *TexelAt( *map, 5, 5 ) = 255;
        IMAGE::CPixelMapBlur blur;
        ASSERT_TRUE( blur.BoxBlurRect( *map, 4, 4, 4, 4, 1, 1, 1 ) );
        // inside: 255 / 9 = 28 around the impulse, nothing from the 200s outside (the edge policy sees nothing beyond the rectangle)
        ASSERT_TRUE( 28 == *TexelAt( *map, 5, 5 ) && 28 == *TexelAt( *map, 4, 4 ) && 0 == *TexelAt( *map, 7, 7 ) );
        // outside: untouched
        ASSERT_TRUE( 200 == *TexelAt( *map, 3, 5 ) && 200 == *TexelAt( *map, 8, 5 ) && 200 == *TexelAt( *map, 0, 0 ) && 200 == *TexelAt( *map, 11, 11 ) );
        // a rectangle partly outside the map is cut; one outside it is nothing
        ASSERT_TRUE( blur.BoxBlurRect( *map, 10, 10, 100, 100, 1, 1, 1 ) && blur.BoxBlurRect( *map, 50, 50, 4, 4, 1, 1, 1 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "PixelMapBlur: a blurred coverage mask gives a soft shadow through FillMasked" )
    try
    {
        IMAGE::TPixelMapPtr mask = MakeMap( 32, 32, IMAGE::PSF_SINGLE_CHANNEL_ALPHA );
        for ( UInt32 y=12; y<20; ++y )
            for ( UInt32 x=12; x<20; ++x )
                *TexelAt( *mask, x, y ) = 255;
        IMAGE::CPixelMapBlur blur;
        ASSERT_TRUE( blur.BoxBlur( *mask, IMAGE::CPixelMapBlur::GetBoxRadiusForSigma( 2.0f ), IMAGE::CPixelMapBlur::GetBoxRadiusForSigma( 2.0f ) ) );
        IMAGE::TPixelMapPtr target = MakeMap( 32, 32 );
        ASSERT_TRUE( IMAGE::CPixelMapCompositor::Fill( *target, 0, 0, 32, 32, 255, 255, 255, 255 ) );
        ASSERT_TRUE( IMAGE::CPixelMapCompositor::FillMasked( *target, 0, 0, *mask, 0, 0, 32, 32, 0, 0, 0, 255 ) );
        // dark in the middle (three box passes of radius 2 have a sigma of about 2.4, which covers about 80 percent of an 8 texel block at its middle), light far away, values in between at the edge of the shape
        ASSERT_TRUE( TexelAt( *target, 15, 15 )[ 0 ] < 80 && 255 == TexelAt( *target, 2, 2 )[ 0 ] );
        const UInt8 edge = TexelAt( *target, 11, 15 )[ 0 ];
        ASSERT_TRUE( edge > 20 && edge < 235 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
