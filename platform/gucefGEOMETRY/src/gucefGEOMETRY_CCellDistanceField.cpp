/*
 *  gucefGEOMETRY: GUCEF module providing geometry: shapes, spaces and spatial queries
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

#ifndef GUCEF_GEOMETRY_CCELLDISTANCEFIELD_H
#include "gucefGEOMETRY_CCellDistanceField.h"
#define GUCEF_GEOMETRY_CCELLDISTANCEFIELD_H
#endif /* GUCEF_GEOMETRY_CCELLDISTANCEFIELD_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GEOMETRY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CCellDistanceField::CCellDistanceField( void )
    : m_squared()
    , m_columnDistance()
    , m_apex()
    , m_from()
    , m_width( 0 )
    , m_depth( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CCellDistanceField::Compute( const UInt8* marks, UInt32 width, UInt32 depth, UInt32 rowStride, UInt32 maxDistance )
{GUCEF_TRACE;

    m_width = 0;
    m_depth = 0;
    if ( GUCEF_NULL == marks || 0 == width || 0 == depth || width > MaxDistance || depth > MaxDistance || rowStride < width ||
         0 == maxDistance || maxDistance > MaxDistance )
        return false;

    const size_t cells = (size_t) width * depth;
    m_squared.resize( cells );
    m_columnDistance.resize( cells );
    m_apex.resize( width );
    m_from.resize( width );
    m_width = width;
    m_depth = depth;

    // the distance along the column, down and then up
    for ( UInt32 x=0; x<width; ++x )
        m_columnDistance[ x ] = 0 != marks[ x ] ? 0 : maxDistance;
    for ( UInt32 z=1; z<depth; ++z )
    {
        const UInt8* row = marks + (size_t) z * rowStride;
        const UInt32* previous = &m_columnDistance[ (size_t) ( z - 1 ) * width ];
        UInt32* current = &m_columnDistance[ (size_t) z * width ];
        for ( UInt32 x=0; x<width; ++x )
            current[ x ] = 0 != row[ x ] ? 0 : ( previous[ x ] < maxDistance ? previous[ x ] + 1 : maxDistance );
    }
    for ( UInt32 z=depth-1; z>0; --z )
    {
        const UInt32* next = &m_columnDistance[ (size_t) z * width ];
        UInt32* current = &m_columnDistance[ (size_t) ( z - 1 ) * width ];
        for ( UInt32 x=0; x<width; ++x )
        {
            if ( next[ x ] + 1 < current[ x ] )
                current[ x ] = next[ x ] + 1;
        }
    }

    // along the row: the lower envelope of one parabola per column
    const UInt32 maxSquared = maxDistance * maxDistance;
    for ( UInt32 z=0; z<depth; ++z )
    {
        const UInt32* column = &m_columnDistance[ (size_t) z * width ];
        UInt32* squared = &m_squared[ (size_t) z * width ];
        Int32 last = 0;
        m_apex[ 0 ] = 0;
        m_from[ 0 ] = 0;
        for ( Int32 x=1; x<(Int32) width; ++x )
        {
            const Int32 own = (Int32) ( column[ x ] * column[ x ] );
            while ( last >= 0 )
            {
                const Int32 a = m_apex[ last ];
                const Int32 at = m_from[ last ];
                const Int32 other = (Int32) ( column[ a ] * column[ a ] );
                if ( ( at - a ) * ( at - a ) + other <= ( at - x ) * ( at - x ) + own )
                    break;
                --last;
            }
            if ( last < 0 )
            {
                last = 0;
                m_apex[ 0 ] = x;
                m_from[ 0 ] = 0;
                continue;
            }
            // the first cell where the parabola of x is lower than the one of the last apex
            const Int32 a = m_apex[ last ];
            const Int32 other = (Int32) ( column[ a ] * column[ a ] );
            const Int32 crossing = ( x * x - a * a + own - other ) / ( 2 * ( x - a ) );
            if ( crossing + 1 < (Int32) width )
            {
                ++last;
                m_apex[ last ] = x;
                m_from[ last ] = crossing + 1;
            }
        }
        for ( Int32 x=(Int32) width-1; x>=0; --x )
        {
            const Int32 a = m_apex[ last ];
            const UInt32 value = (UInt32) ( ( x - a ) * ( x - a ) ) + column[ a ] * column[ a ];
            squared[ x ] = value < maxSquared ? value : maxSquared;
            if ( x == m_from[ last ] && last > 0 )
                --last;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CCellDistanceField::GetWidth( void ) const
{GUCEF_TRACE;

    return m_width;
}

/*-------------------------------------------------------------------------*/

UInt32
CCellDistanceField::GetDepth( void ) const
{GUCEF_TRACE;

    return m_depth;
}

/*-------------------------------------------------------------------------*/

Float32
CCellDistanceField::GetDistance( UInt32 x, UInt32 z ) const
{GUCEF_TRACE;

    return sqrtf( (Float32) GetSquaredDistance( x, z ) );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GEOMETRY */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
