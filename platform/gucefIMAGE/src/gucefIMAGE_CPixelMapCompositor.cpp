/*
 *  gucefIMAGE: GUCEF module providing image utilities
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

#include "gucefIMAGE_CPixelMapCompositor.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace IMAGE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** x / 255 rounded to the nearest integer, exact for 0 <= x <= 65025 */
inline UInt32
Div255( UInt32 x )
{
    x += 128;
    return ( x + ( x >> 8 ) ) >> 8;
}

/** The tables of the linear policy: sRGB decode to 16 bit linear, and encode from 12 bit linear */
struct STransferTables
{
    UInt16 decode[ 256 ];
    UInt8 encode[ 4096 ];

    STransferTables( void )
    {
        for ( UInt32 i=0; i<256; ++i )
        {
            const double s = (double) i / 255.0;
            const double lin = s <= 0.04045 ? s / 12.92 : pow( ( s + 0.055 ) / 1.055, 2.4 );
            decode[ i ] = (UInt16) ( lin * 65535.0 + 0.5 );
        }
        for ( UInt32 i=0; i<4096; ++i )
        {
            const double lin = (double) i / 4095.0;
            const double s = lin <= 0.0031308 ? lin * 12.92 : 1.055 * pow( lin, 1.0 / 2.4 ) - 0.055;
            encode[ i ] = (UInt8) ( s * 255.0 + 0.5 );
        }
    }
};

const STransferTables&
GetTransferTables( void )
{
    static const STransferTables tables;
    return tables;
}

bool
IsColourMap( const CPixelMap& map )
{
    return GUCEF::DATATYPE_UINT8 == map.GetPixelComponentDataType() &&
           ( PSF_RGBA == map.GetPixelStorageFormat() || PSF_BGRA == map.GetPixelStorageFormat() ) &&
           0 != map.GetWidthInPixels() && 0 != map.GetHeightInPixels();
}

bool
IsMaskMap( const CPixelMap& map )
{
    return GUCEF::DATATYPE_UINT8 == map.GetPixelComponentDataType() && 1 == map.GetNumberOfChannelsPerPixel() &&
           PSF_PALETTE_INDICES != map.GetPixelStorageFormat() && 0 != map.GetWidthInPixels() && 0 != map.GetHeightInPixels();
}

/** The part of a rectangle that lies inside both maps; false when nothing is left */
bool
Clip( UInt32 sourceWidth, UInt32 sourceHeight, Int32& sx, Int32& sy,
      UInt32 targetWidth, UInt32 targetHeight, Int32& tx, Int32& ty, UInt32& width, UInt32& height, bool hasSource )
{
    Int64 w = width, h = height;
    Int64 x0 = tx, y0 = ty;
    Int64 dx = 0, dy = 0;
    if ( x0 < 0 ) { dx = -x0; }
    if ( y0 < 0 ) { dy = -y0; }
    if ( hasSource )
    {
        if ( (Int64) sx + dx < 0 ) dx = -(Int64) sx;
        if ( (Int64) sy + dy < 0 ) dy = -(Int64) sy;
    }
    x0 += dx; y0 += dy; w -= dx; h -= dy;
    if ( w <= 0 || h <= 0 )
        return false;
    if ( x0 + w > (Int64) targetWidth ) w = (Int64) targetWidth - x0;
    if ( y0 + h > (Int64) targetHeight ) h = (Int64) targetHeight - y0;
    if ( hasSource )
    {
        const Int64 s0x = (Int64) sx + dx, s0y = (Int64) sy + dy;
        if ( s0x + w > (Int64) sourceWidth ) w = (Int64) sourceWidth - s0x;
        if ( s0y + h > (Int64) sourceHeight ) h = (Int64) sourceHeight - s0y;
        sx = (Int32) s0x; sy = (Int32) s0y;
    }
    if ( w <= 0 || h <= 0 || x0 < 0 || y0 < 0 )
        return false;
    tx = (Int32) x0; ty = (Int32) y0; width = (UInt32) w; height = (UInt32) h;
    return true;
}

/** The premultiplied colour source over the premultiplied destination texel, in the order of the map; 'src' and 'dst' hold 4 channels */
inline void
OverNaive( const UInt8* src, UInt8* dst )
{
    const UInt32 sa = src[ 3 ];
    if ( 0 == sa )
        return;
    if ( 255 == sa )
    {
        dst[ 0 ] = src[ 0 ]; dst[ 1 ] = src[ 1 ]; dst[ 2 ] = src[ 2 ]; dst[ 3 ] = 255;
        return;
    }
    const UInt32 inverse = 255 - sa;
    for ( UInt32 c=0; c<4; ++c )
    {
        const UInt32 v = src[ c ] + Div255( dst[ c ] * inverse );
        dst[ c ] = (UInt8) ( v > 255 ? 255 : v );
    }
}

inline void
OverLinear( const UInt8* src, UInt8* dst, const STransferTables& tables )
{
    const UInt32 sa = src[ 3 ];
    if ( 0 == sa )
        return;
    const UInt32 da = dst[ 3 ];
    if ( 255 == sa || 0 == da )
    {
        dst[ 0 ] = src[ 0 ]; dst[ 1 ] = src[ 1 ]; dst[ 2 ] = src[ 2 ]; dst[ 3 ] = (UInt8) sa;
        return;
    }
    const UInt32 inverse = 255 - sa;
    const UInt32 resultAlpha = sa + Div255( da * inverse );
    for ( UInt32 c=0; c<3; ++c )
    {
        // straight colours, decoded to linear light, weighted by their share of the result, encoded and premultiplied again
        UInt32 s = ( src[ c ] * 255 + sa / 2 ) / sa;
        UInt32 d = ( dst[ c ] * 255 + da / 2 ) / da;
        if ( s > 255 ) s = 255;
        if ( d > 255 ) d = 255;
        const UInt64 numerator = (UInt64) tables.decode[ s ] * sa * 255 + (UInt64) tables.decode[ d ] * da * inverse;
        UInt32 linear = (UInt32) ( ( numerator + (UInt64) resultAlpha * 255 / 2 ) / ( (UInt64) resultAlpha * 255 ) );
        if ( linear > 65535 ) linear = 65535;
        dst[ c ] = (UInt8) Div255( (UInt32) tables.encode[ linear >> 4 ] * resultAlpha );
    }
    dst[ 3 ] = (UInt8) resultAlpha;
}

inline void
Over( const UInt8* src, UInt8* dst, TBlendPolicy policy )
{
    if ( BLENDPOLICY_LINEAR == policy )
        OverLinear( src, dst, GetTransferTables() );
    else
        OverNaive( src, dst );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CPixelMapCompositor::Fill( CPixelMap& target, Int32 x, Int32 y, UInt32 width, UInt32 height, UInt8 red, UInt8 green, UInt8 blue, UInt8 alpha )
{GUCEF_TRACE;

    if ( !IsColourMap( target ) )
        return false;
    Int32 sx = 0, sy = 0;
    if ( !Clip( 0, 0, sx, sy, target.GetWidthInPixels(), target.GetHeightInPixels(), x, y, width, height, false ) )
        return true;
    UInt8 texel[ 4 ];
    const bool bgra = PSF_BGRA == target.GetPixelStorageFormat();
    texel[ 0 ] = bgra ? blue : red; texel[ 1 ] = green; texel[ 2 ] = bgra ? red : blue; texel[ 3 ] = alpha;
    for ( UInt32 row=0; row<height; ++row )
    {
        UInt8* line = static_cast< UInt8* >( target.GetDataAtScanLine( (UInt32) y + row ) ) + (size_t) x * 4;
        for ( UInt32 column=0; column<width; ++column )
            memcpy( line + (size_t) column * 4, texel, 4 );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPixelMapCompositor::CopyRect( const CPixelMap& source, Int32 sourceX, Int32 sourceY, UInt32 width, UInt32 height, CPixelMap& target, Int32 targetX, Int32 targetY )
{GUCEF_TRACE;

    if ( source.GetPixelStorageFormat() != target.GetPixelStorageFormat() || source.GetPixelComponentDataType() != target.GetPixelComponentDataType() ||
         PSF_PALETTE_INDICES == source.GetPixelStorageFormat() || PSF_UNKNOWN == source.GetPixelStorageFormat() ||
         0 == source.GetSizeOfPixelInBytes() || 0 == source.GetWidthInPixels() || 0 == target.GetWidthInPixels() )
        return false;
    if ( !Clip( source.GetWidthInPixels(), source.GetHeightInPixels(), sourceX, sourceY, target.GetWidthInPixels(), target.GetHeightInPixels(), targetX, targetY, width, height, true ) )
        return true;
    const size_t pixel = source.GetSizeOfPixelInBytes();
    const bool sameMap = &source == &target;
    // inside one map the rows are copied in the order that does not overwrite rows still to be read
    const bool upwards = sameMap && targetY > sourceY;
    for ( UInt32 i=0; i<height; ++i )
    {
        const UInt32 row = upwards ? height - 1 - i : i;
        const UInt8* from = static_cast< const UInt8* >( source.GetDataAtScanLine( (UInt32) sourceY + row ) ) + (size_t) sourceX * pixel;
        UInt8* to = static_cast< UInt8* >( target.GetDataAtScanLine( (UInt32) targetY + row ) ) + (size_t) targetX * pixel;
        memmove( to, from, (size_t) width * pixel );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPixelMapCompositor::Blit( const CPixelMap& source, Int32 sourceX, Int32 sourceY, UInt32 width, UInt32 height, CPixelMap& target, Int32 targetX, Int32 targetY, UInt8 opacity, TBlendPolicy policy )
{GUCEF_TRACE;

    if ( &source == &target || !IsColourMap( source ) || !IsColourMap( target ) )
        return false;
    if ( !Clip( source.GetWidthInPixels(), source.GetHeightInPixels(), sourceX, sourceY, target.GetWidthInPixels(), target.GetHeightInPixels(), targetX, targetY, width, height, true ) )
        return true;
    // the channel order of both maps is made the same by swapping red and blue of the source texel when they differ
    const bool swap = source.GetPixelStorageFormat() != target.GetPixelStorageFormat();
    for ( UInt32 row=0; row<height; ++row )
    {
        const UInt8* from = static_cast< const UInt8* >( source.GetDataAtScanLine( (UInt32) sourceY + row ) ) + (size_t) sourceX * 4;
        UInt8* to = static_cast< UInt8* >( target.GetDataAtScanLine( (UInt32) targetY + row ) ) + (size_t) targetX * 4;
        for ( UInt32 column=0; column<width; ++column, from += 4, to += 4 )
        {
            UInt8 texel[ 4 ] = { from[ 0 ], from[ 1 ], from[ 2 ], from[ 3 ] };
            if ( swap )
            {
                texel[ 0 ] = from[ 2 ]; texel[ 2 ] = from[ 0 ];
            }
            if ( 255 != opacity )
            {
                for ( UInt32 c=0; c<4; ++c )
                    texel[ c ] = (UInt8) Div255( (UInt32) texel[ c ] * opacity );
            }
            Over( texel, to, policy );
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPixelMapCompositor::BlitMasked( const CPixelMap& source, Int32 sourceX, Int32 sourceY, UInt32 width, UInt32 height, CPixelMap& target, Int32 targetX, Int32 targetY, const CPixelMap& mask, Int32 maskX, Int32 maskY, UInt8 opacity, TBlendPolicy policy )
{GUCEF_TRACE;

    if ( &source == &target || !IsColourMap( source ) || !IsColourMap( target ) || !IsMaskMap( mask ) )
        return false;
    // the rectangle is clipped to the source and the target, then to the mask, each time keeping the three origins in step
    if ( !Clip( source.GetWidthInPixels(), source.GetHeightInPixels(), sourceX, sourceY, target.GetWidthInPixels(), target.GetHeightInPixels(), targetX, targetY, width, height, true ) )
        return true;
    // mask origin shifted as the target origin was
    Int32 shiftedMaskX = maskX, shiftedMaskY = maskY;
    {
        Int32 tx = targetX, ty = targetY;
        UInt32 w = width, h = height;
        if ( !Clip( mask.GetWidthInPixels(), mask.GetHeightInPixels(), shiftedMaskX, shiftedMaskY, target.GetWidthInPixels(), target.GetHeightInPixels(), tx, ty, w, h, true ) )
            return true;
        sourceX += tx - targetX;
        sourceY += ty - targetY;
        targetX = tx; targetY = ty; width = w; height = h;
    }
    const bool swap = source.GetPixelStorageFormat() != target.GetPixelStorageFormat();
    for ( UInt32 row=0; row<height; ++row )
    {
        const UInt8* from = static_cast< const UInt8* >( source.GetDataAtScanLine( (UInt32) sourceY + row ) ) + (size_t) sourceX * 4;
        const UInt8* coverage = static_cast< const UInt8* >( mask.GetDataAtScanLine( (UInt32) shiftedMaskY + row ) ) + shiftedMaskX;
        UInt8* to = static_cast< UInt8* >( target.GetDataAtScanLine( (UInt32) targetY + row ) ) + (size_t) targetX * 4;
        for ( UInt32 column=0; column<width; ++column, from += 4, to += 4 )
        {
            UInt32 weight = coverage[ column ];
            if ( 0 == weight )
                continue;
            if ( 255 != opacity )
                weight = Div255( weight * opacity );
            UInt8 texel[ 4 ] = { from[ 0 ], from[ 1 ], from[ 2 ], from[ 3 ] };
            if ( swap )
            {
                texel[ 0 ] = from[ 2 ]; texel[ 2 ] = from[ 0 ];
            }
            if ( 255 != weight )
            {
                for ( UInt32 c=0; c<4; ++c )
                    texel[ c ] = (UInt8) Div255( (UInt32) texel[ c ] * weight );
            }
            Over( texel, to, policy );
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPixelMapCompositor::FillMasked( CPixelMap& target, Int32 targetX, Int32 targetY, const CPixelMap& mask, Int32 maskX, Int32 maskY, UInt32 width, UInt32 height, UInt8 red, UInt8 green, UInt8 blue, UInt8 alpha, TBlendPolicy policy )
{GUCEF_TRACE;

    if ( !IsColourMap( target ) || !IsMaskMap( mask ) )
        return false;
    if ( !Clip( mask.GetWidthInPixels(), mask.GetHeightInPixels(), maskX, maskY, target.GetWidthInPixels(), target.GetHeightInPixels(), targetX, targetY, width, height, true ) )
        return true;
    UInt8 colour[ 4 ];
    const bool bgra = PSF_BGRA == target.GetPixelStorageFormat();
    colour[ 0 ] = bgra ? blue : red; colour[ 1 ] = green; colour[ 2 ] = bgra ? red : blue; colour[ 3 ] = alpha;
    for ( UInt32 row=0; row<height; ++row )
    {
        const UInt8* coverage = static_cast< const UInt8* >( mask.GetDataAtScanLine( (UInt32) maskY + row ) ) + maskX;
        UInt8* to = static_cast< UInt8* >( target.GetDataAtScanLine( (UInt32) targetY + row ) ) + (size_t) targetX * 4;
        for ( UInt32 column=0; column<width; ++column, to += 4 )
        {
            const UInt32 cover = coverage[ column ];
            if ( 0 == cover )
                continue;
            if ( 255 == cover )
            {
                Over( colour, to, policy );
                continue;
            }
            UInt8 texel[ 4 ];
            for ( UInt32 c=0; c<4; ++c )
                texel[ c ] = (UInt8) Div255( (UInt32) colour[ c ] * cover );
            Over( texel, to, policy );
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPixelMapCompositor::MultiplyMask( CPixelMap& target, Int32 targetX, Int32 targetY, const CPixelMap& mask, Int32 maskX, Int32 maskY, UInt32 width, UInt32 height )
{GUCEF_TRACE;

    if ( &target == &mask || !IsMaskMap( target ) || !IsMaskMap( mask ) )
        return false;
    if ( !Clip( mask.GetWidthInPixels(), mask.GetHeightInPixels(), maskX, maskY, target.GetWidthInPixels(), target.GetHeightInPixels(), targetX, targetY, width, height, true ) )
        return true;
    for ( UInt32 row=0; row<height; ++row )
    {
        const UInt8* from = static_cast< const UInt8* >( mask.GetDataAtScanLine( (UInt32) maskY + row ) ) + maskX;
        UInt8* to = static_cast< UInt8* >( target.GetDataAtScanLine( (UInt32) targetY + row ) ) + targetX;
        for ( UInt32 column=0; column<width; ++column )
            to[ column ] = (UInt8) Div255( (UInt32) to[ column ] * from[ column ] );
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace IMAGE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
