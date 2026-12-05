/*
 *  gucefVECTORGFX_TestApp: GUCEF test application for the VectorGfx module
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

#ifndef GUCEF_VECTORGFX_TESTAPP_TESTPIXELHELPERS_H
#define GUCEF_VECTORGFX_TESTAPP_TESTPIXELHELPERS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <math.h>
#include <string.h>

#ifndef GUCEF_IMAGE_H
#include "gucefIMAGE.h"
#define GUCEF_IMAGE_H
#endif /* GUCEF_IMAGE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace TestPixels {

/** A transparent RGBA target */
inline GUCEF::IMAGE::TPixelMapPtr
MakeTarget( GUCEF::UInt32 width, GUCEF::UInt32 height, GUCEF::IMAGE::TPixelStorageFormat format = GUCEF::IMAGE::PSF_RGBA )
{
    return GUCEF::IMAGE::TPixelMapPtr( GUCEF_NEW GUCEF::IMAGE::CPixelMap( GUCEF_NULL, width, height, format, GUCEF::DATATYPE_UINT8 ) );
}

inline const GUCEF::UInt8*
TexelAt( const GUCEF::IMAGE::CPixelMap& map, GUCEF::UInt32 x, GUCEF::UInt32 y )
{
    return static_cast< const GUCEF::UInt8* >( map.GetDataAtScanLine( y ) ) + (size_t) x * map.GetSizeOfPixelInBytes();
}

/** The sum of one channel of a map, as a part of 255 (a coverage of whole pixels) */
inline double
SumOfChannel( const GUCEF::IMAGE::CPixelMap& map, GUCEF::UInt32 channel )
{
    double sum = 0.0;
    for ( GUCEF::UInt32 y=0; y<map.GetHeightInPixels(); ++y )
        for ( GUCEF::UInt32 x=0; x<map.GetWidthInPixels(); ++x )
            sum += TexelAt( map, x, y )[ channel ];
    return sum / 255.0;
}

/** The largest difference of any channel of any texel of two maps of equal size; 255 + 1 for maps of another size */
inline GUCEF::UInt32
MaxDifference( const GUCEF::IMAGE::CPixelMap& a, const GUCEF::IMAGE::CPixelMap& b )
{
    if ( a.GetWidthInPixels() != b.GetWidthInPixels() || a.GetHeightInPixels() != b.GetHeightInPixels() || a.GetSizeOfPixelInBytes() != b.GetSizeOfPixelInBytes() )
        return 256;
    GUCEF::UInt32 largest = 0;
    const GUCEF::UInt8* pa = static_cast< const GUCEF::UInt8* >( a.GetDataPtr() );
    const GUCEF::UInt8* pb = static_cast< const GUCEF::UInt8* >( b.GetDataPtr() );
    for ( GUCEF::UInt32 i=0; i<a.GetTotalSizeInBytes(); ++i )
    {
        const GUCEF::UInt32 d = pa[ i ] > pb[ i ] ? pa[ i ] - pb[ i ] : pb[ i ] - pa[ i ];
        if ( d > largest )
            largest = d;
    }
    return largest;
}

/** A small, repeatable random source for the fuzz tests */
class CRandom
{
    public:

    explicit CRandom( GUCEF::UInt32 seed ) : m_state( seed ) {}

    GUCEF::UInt32 Next( void )
    {
        m_state = m_state * 1664525u + 1013904223u;
        return m_state >> 8;
    }

    /** A value in [ low, high ) */
    double Range( double low, double high )
    {
        return low + ( high - low ) * ( (double) Next() / 16777216.0 );
    }

    private:

    GUCEF::UInt32 m_state;
};

/** The area of a polygon by the shoelace formula, positive whatever the direction */
inline double
PolygonArea( const double* xy, GUCEF::UInt32 count )
{
    double twice = 0.0;
    for ( GUCEF::UInt32 i=0; i<count; ++i )
    {
        const GUCEF::UInt32 n = i + 1 == count ? 0 : i + 1;
        twice += xy[ i * 2 ] * xy[ n * 2 + 1 ] - xy[ n * 2 ] * xy[ i * 2 + 1 ];
    }
    return fabs( twice ) / 2.0;
}

/**
 *  The area of a convex polygon inside the rectangle [ 0, width ] x [ 0, height ] (Sutherland and Hodgman); the polygon points
 *  are x and y pairs. Used to know what a rasterizer cut to its region has to give.
 */
inline double
ClippedArea( const double* xy, GUCEF::UInt32 count, double width, double height )
{
    double current[ 64 ], next[ 64 ];
    GUCEF::UInt32 n = count;
    for ( GUCEF::UInt32 i=0; i<count * 2; ++i )
        current[ i ] = xy[ i ];
    for ( int edge=0; edge<4; ++edge )
    {
        GUCEF::UInt32 m = 0;
        for ( GUCEF::UInt32 i=0; i<n; ++i )
        {
            const double ax = current[ i * 2 ], ay = current[ i * 2 + 1 ];
            const GUCEF::UInt32 j = i + 1 == n ? 0 : i + 1;
            const double bx = current[ j * 2 ], by = current[ j * 2 + 1 ];
            double da, db;
            switch ( edge )
            {
                case 0 : da = ax; db = bx; break;                       // x >= 0
                case 1 : da = width - ax; db = width - bx; break;       // x <= width
                case 2 : da = ay; db = by; break;                       // y >= 0
                default : da = height - ay; db = height - by; break;    // y <= height
            }
            if ( da >= 0.0 )
            {
                next[ m * 2 ] = ax; next[ m * 2 + 1 ] = ay; ++m;
            }
            if ( ( da >= 0.0 ) != ( db >= 0.0 ) )
            {
                const double t = da / ( da - db );
                next[ m * 2 ] = ax + ( bx - ax ) * t; next[ m * 2 + 1 ] = ay + ( by - ay ) * t; ++m;
            }
        }
        n = m;
        for ( GUCEF::UInt32 i=0; i<n * 2; ++i )
            current[ i ] = next[ i ];
        if ( n < 3 )
            return 0.0;
    }
    return PolygonArea( current, n );
}

}

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_TESTAPP_TESTPIXELHELPERS_H ? */
