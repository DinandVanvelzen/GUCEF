/*
 *  pluginglueOGRE: The height and normal of a terrain on the CPU, from its raw samples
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

#include <math.h>

#include "pluginglueOGRE_CTerrainHeightSampler.h"

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

CTerrainHeightSampler::CTerrainHeightSampler( void )
    : m_samples( GUCEF_NULL )
    , m_columns( 0 )
    , m_rows( 0 )
    , m_scale( 1.0f )
    , m_bias( 0.0f )
    , m_spacing( 1.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CTerrainHeightSampler::CTerrainHeightSampler( const UInt16* samples, UInt32 columns, UInt32 rows, Float32 heightScale, Float32 heightBias, Float32 spacing )
    : m_samples( samples )
    , m_columns( columns )
    , m_rows( rows )
    , m_scale( heightScale )
    , m_bias( heightBias )
    , m_spacing( spacing )
{GUCEF_TRACE;

    if ( !( spacing > 0.0f ) || columns < 2 || rows < 2 )
    {
        m_samples = GUCEF_NULL;
        m_columns = m_rows = 0;
    }
}

/*-------------------------------------------------------------------------*/

CTerrainHeightSampler::CTerrainHeightSampler( const CTerrainDefinition& definition, const GUCEF::vector< UInt16 >& samples )
    : m_samples( GUCEF_NULL )
    , m_columns( 0 )
    , m_rows( 0 )
    , m_scale( definition.heightScale )
    , m_bias( definition.heightBias )
    , m_spacing( definition.spacing )
{GUCEF_TRACE;

    if ( definition.spacing > 0.0f && definition.columns >= 2 && definition.rows >= 2 && samples.size() >= (size_t) definition.columns * definition.rows )
    {
        m_samples = &samples[ 0 ];
        m_columns = definition.columns;
        m_rows = definition.rows;
    }
}

/*-------------------------------------------------------------------------*/

bool
CTerrainHeightSampler::IsInside( Float32 x, Float32 z ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_samples && x >= 0.0f && z >= 0.0f &&
           x <= (Float32) ( m_columns - 1 ) * m_spacing && z <= (Float32) ( m_rows - 1 ) * m_spacing;
}

/*-------------------------------------------------------------------------*/

Float32
CTerrainHeightSampler::GetSampleHeight( Int32 column, Int32 row ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_samples )
        return m_bias;
    if ( column < 0 )
        column = 0;
    else if ( column >= (Int32) m_columns )
        column = (Int32) m_columns - 1;
    if ( row < 0 )
        row = 0;
    else if ( row >= (Int32) m_rows )
        row = (Int32) m_rows - 1;
    return m_bias + m_scale * (Float32) m_samples[ (size_t) row * m_columns + (size_t) column ];
}

/*-------------------------------------------------------------------------*/

bool
CTerrainHeightSampler::GetHeight( Float32 x, Float32 z, Float32& height ) const
{GUCEF_TRACE;

    Float32 normal[ 3 ];
    return GetSurface( x, z, height, normal );
}

/*-------------------------------------------------------------------------*/

bool
CTerrainHeightSampler::GetSurface( Float32 x, Float32 z, Float32& height, Float32 normal[ 3 ] ) const
{GUCEF_TRACE;

    if ( !IsInside( x, z ) )
        return false;
    const Float32 gx = x / m_spacing;
    const Float32 gz = z / m_spacing;
    Int32 column = (Int32) floorf( gx );
    Int32 row = (Int32) floorf( gz );
    if ( column > (Int32) m_columns - 2 )
        column = (Int32) m_columns - 2;
    if ( row > (Int32) m_rows - 2 )
        row = (Int32) m_rows - 2;
    const Float32 tx = gx - (Float32) column;
    const Float32 tz = gz - (Float32) row;
    const Float32 h00 = GetSampleHeight( column, row );
    const Float32 h10 = GetSampleHeight( column + 1, row );
    const Float32 h01 = GetSampleHeight( column, row + 1 );
    const Float32 h11 = GetSampleHeight( column + 1, row + 1 );
    height = ( h00 * ( 1.0f - tx ) + h10 * tx ) * ( 1.0f - tz ) + ( h01 * ( 1.0f - tx ) + h11 * tx ) * tz;

    // the slopes of the patch per metre along x and z; the normal is (-dh/dx, 1, -dh/dz) normalised
    const Float32 dx = ( ( h10 - h00 ) * ( 1.0f - tz ) + ( h11 - h01 ) * tz ) / m_spacing;
    const Float32 dz = ( ( h01 - h00 ) * ( 1.0f - tx ) + ( h11 - h10 ) * tx ) / m_spacing;
    const Float32 length = sqrtf( dx * dx + 1.0f + dz * dz );
    normal[ 0 ] = -dx / length;
    normal[ 1 ] = 1.0f / length;
    normal[ 2 ] = -dz / length;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CTerrainHeightSampler::GetColumns( void ) const
{GUCEF_TRACE;

    return m_columns;
}

/*-------------------------------------------------------------------------*/

UInt32
CTerrainHeightSampler::GetRows( void ) const
{GUCEF_TRACE;

    return m_rows;
}

/*-------------------------------------------------------------------------*/

Float32
CTerrainHeightSampler::GetSpacing( void ) const
{GUCEF_TRACE;

    return m_spacing;
}

/*-------------------------------------------------------------------------*/

bool
CTerrainHeightSampler::GetSurfaceOf( void* user, Float32 x, Float32 z, Float32& height, Float32 normal[ 3 ] )
{GUCEF_TRACE;

    return GUCEF_NULL != user && static_cast< const CTerrainHeightSampler* >( user )->GetSurface( x, z, height, normal );
}

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */
