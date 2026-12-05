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

#include <math.h>

#include "gucefIMAGE_CPixelMapBlur.h"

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

/** The texel at an index of a line, with the values beyond its ends as the policy says */
inline Int64
SampleOf( const UInt8* line, Int64 index, Int64 count, bool clamp )
{
    if ( index < 0 )
        return clamp ? line[ 0 ] : 0;
    if ( index >= count )
        return clamp ? line[ count - 1 ] : 0;
    return line[ index ];
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPixelMapBlur::CPixelMapBlur( void )
    : m_line()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPixelMapBlur::~CPixelMapBlur()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CPixelMapBlur::BlurLine( UInt8* data, UInt32 count, size_t step, UInt32 radius, TBlurEdgePolicy edge )
{GUCEF_TRACE;

    // the line is copied to a contiguous buffer, the result goes back through the stride of the map
    for ( UInt32 i=0; i<count; ++i )
        m_line[ i ] = data[ (size_t) i * step ];

    const bool clamp = BLUREDGE_CLAMP == edge;
    const Int64 n = count;
    const Int64 r = radius;
    const Int64 window = 2 * r + 1;
    const Int64 half = window / 2;
    const UInt8* in = &m_line[ 0 ];

    Int64 sum = 0;
    for ( Int64 i=-r; i<=r; ++i )
        sum += SampleOf( in, i, n, clamp );
    for ( Int64 x=0; x<n; ++x )
    {
        data[ (size_t) x * step ] = (UInt8) ( ( sum + half ) / window );
        sum += SampleOf( in, x + r + 1, n, clamp ) - SampleOf( in, x - r, n, clamp );
    }
}

/*-------------------------------------------------------------------------*/

bool
CPixelMapBlur::BoxBlur( CPixelMap& map, UInt32 radiusX, UInt32 radiusY, UInt32 passes, TBlurEdgePolicy edge )
{GUCEF_TRACE;

    return BoxBlurRect( map, 0, 0, map.GetWidthInPixels(), map.GetHeightInPixels(), radiusX, radiusY, passes, edge );
}

/*-------------------------------------------------------------------------*/

bool
CPixelMapBlur::BoxBlurRect( CPixelMap& map, UInt32 left, UInt32 top, UInt32 width, UInt32 height, UInt32 radiusX, UInt32 radiusY, UInt32 passes, TBlurEdgePolicy edge )
{GUCEF_TRACE;

    if ( GUCEF::DATATYPE_UINT8 != map.GetPixelComponentDataType() || PSF_PALETTE_INDICES == map.GetPixelStorageFormat() || PSF_UNKNOWN == map.GetPixelStorageFormat() )
        return false;
    const UInt32 mapWidth = map.GetWidthInPixels();
    const UInt32 mapHeight = map.GetHeightInPixels();
    const UInt32 channels = map.GetNumberOfChannelsPerPixel();
    if ( 0 == mapWidth || 0 == mapHeight || 0 == channels )
        return false;
    // the rectangle, cut to the map
    if ( left >= mapWidth || top >= mapHeight )
        return true;
    if ( width > mapWidth - left ) width = mapWidth - left;
    if ( height > mapHeight - top ) height = mapHeight - top;
    if ( 0 == width || 0 == height || ( 0 == radiusX && 0 == radiusY ) || 0 == passes )
        return true;

    const UInt32 longest = width > height ? width : height;
    if ( m_line.size() < longest )
        m_line.resize( longest );

    UInt8* data = static_cast< UInt8* >( map.GetDataPtr() );
    const size_t rowBytes = (size_t) mapWidth * channels;
    UInt8* origin = data + (size_t) top * rowBytes + (size_t) left * channels;
    for ( UInt32 pass=0; pass<passes; ++pass )
    {
        if ( radiusX > 0 )
        {
            for ( UInt32 y=0; y<height; ++y )
                for ( UInt32 c=0; c<channels; ++c )
                    BlurLine( origin + (size_t) y * rowBytes + c, width, channels, radiusX, edge );
        }
        if ( radiusY > 0 )
        {
            for ( UInt32 x=0; x<width; ++x )
                for ( UInt32 c=0; c<channels; ++c )
                    BlurLine( origin + (size_t) x * channels + c, height, rowBytes, radiusY, edge );
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CPixelMapBlur::GetBoxRadiusForSigma( Float32 sigma, UInt32 passes )
{GUCEF_TRACE;

    if ( sigma <= 0.0f || 0 == passes )
        return 0;
    // the window width whose repeated box blur has the variance of the gaussian
    const double ideal = sqrt( 12.0 * (double) sigma * (double) sigma / (double) passes + 1.0 );
    const double radius = ( ideal - 1.0 ) / 2.0 + 0.5;
    return radius < 0.0 ? 0 : (UInt32) radius;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace IMAGE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
