/*
 *  AssetWorkbenchLib: the framing of a captured particle effect, robust to particles far from the rest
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

#include "AssetWorkbenchLib_CParticleFraming.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The element at 'index' of the sorted order; reorders the vector */
Float32
NthValue( GUCEF::vector< Float32 >& values, size_t index )
{GUCEF_TRACE;

    std::nth_element( values.begin(), values.begin() + index, values.end() );
    return values[ index ];
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CParticleFraming::CParticleFraming( void )
    : m_entries()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CParticleFraming::Clear( void )
{GUCEF_TRACE;

    m_entries.clear();
}

/*-------------------------------------------------------------------------*/

void
CParticleFraming::Add( Float32 x, Float32 y, Float32 z, Float32 size )
{GUCEF_TRACE;

    SEntry entry;
    entry.x = x;
    entry.y = y;
    entry.z = z;
    entry.size = size;
    m_entries.push_back( entry );
}

/*-------------------------------------------------------------------------*/

UInt32
CParticleFraming::GetParticleCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_entries.size();
}

/*-------------------------------------------------------------------------*/

bool
CParticleFraming::Compute( Float32& cx, Float32& cy, Float32& cz, Float32& radius ) const
{GUCEF_TRACE;

    const size_t count = m_entries.size();
    if ( 0 == count )
        return false;

    GUCEF::vector< Float32 > xs, ys, zs, sizes;
    xs.reserve( count );
    ys.reserve( count );
    zs.reserve( count );
    sizes.reserve( count );
    for ( size_t i=0; i<count; ++i )
    {
        xs.push_back( m_entries[ i ].x );
        ys.push_back( m_entries[ i ].y );
        zs.push_back( m_entries[ i ].z );
        sizes.push_back( m_entries[ i ].size );
    }
    cx = NthValue( xs, count / 2 );
    cy = NthValue( ys, count / 2 );
    cz = NthValue( zs, count / 2 );
    const Float32 medianSize = NthValue( sizes, count / 2 );

    GUCEF::vector< Float32 > distances;
    distances.reserve( count );
    for ( size_t i=0; i<count; ++i )
    {
        const Float32 dx = m_entries[ i ].x - cx;
        const Float32 dy = m_entries[ i ].y - cy;
        const Float32 dz = m_entries[ i ].z - cz;
        distances.push_back( sqrtf( dx*dx + dy*dy + dz*dz ) );
    }
    const size_t percentile = (size_t) ( 0.9 * (double) ( count - 1 ) );
    radius = NthValue( distances, percentile ) + medianSize * 0.5f;
    if ( radius < 0.1f )
        radius = 0.1f;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
