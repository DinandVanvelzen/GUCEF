/*
 *  OgreNextPlugin_GucefTerrain: OgreNext plugin with the terrain renderer of GUCEF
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

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_CTERRAINLEVELGRID_H
#include "OgreNextPlugin_GucefTerrain_CTerrainLevelGrid.h"
#define GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_CTERRAINLEVELGRID_H
#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_CTERRAINLEVELGRID_H ? */

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_CTERRAINHEIGHTFIELD_H
#include "OgreNextPlugin_GucefTerrain_CTerrainHeightField.h"
#define GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_CTERRAINHEIGHTFIELD_H
#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_CTERRAINHEIGHTFIELD_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CTerrainHeightField::CTerrainHeightField( void )
    : m_columns( 0 )
    , m_rows( 0 )
    , m_heights()
    , m_bounds()
    , m_x( 0.0f )
    , m_y( 0.0f )
    , m_z( 0.0f )
    , m_range( 1.0f )
    , m_spacing( 1.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CTerrainHeightField::Set( UInt32 columns, UInt32 rows, THeightVector& heights )
{GUCEF_TRACE;

    if ( columns < 2 || rows < 2 || (size_t) columns * rows != heights.size() )
        return false;
    m_columns = columns;
    m_rows = rows;
    m_heights.swap( heights );
    MakeBounds();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CTerrainHeightField::Clear( void )
{GUCEF_TRACE;

    m_columns = 0;
    m_rows = 0;
    THeightVector().swap( m_heights );
    TLevelVector().swap( m_bounds );
}

/*-------------------------------------------------------------------------*/

void
CTerrainHeightField::SetPlace( Float32 x, Float32 y, Float32 z, Float32 range, Float32 spacing )
{GUCEF_TRACE;

    m_x = x;
    m_y = y;
    m_z = z;
    m_range = range;
    m_spacing = spacing > 0.0f ? spacing : 1.0f;
}

/*-------------------------------------------------------------------------*/

bool
CTerrainHeightField::IsEmpty( void ) const
{GUCEF_TRACE;

    return m_heights.empty();
}

/*-------------------------------------------------------------------------*/

UInt32
CTerrainHeightField::GetColumns( void ) const
{GUCEF_TRACE;

    return m_columns;
}

/*-------------------------------------------------------------------------*/

UInt32
CTerrainHeightField::GetRows( void ) const
{GUCEF_TRACE;

    return m_rows;
}

/*-------------------------------------------------------------------------*/

const UInt16*
CTerrainHeightField::GetHeights( void ) const
{GUCEF_TRACE;

    return m_heights.empty() ? GUCEF_NULL : &m_heights[ 0 ];
}

/*-------------------------------------------------------------------------*/

UInt16
CTerrainHeightField::GetSample( Int32 column, Int32 row ) const
{GUCEF_TRACE;

    if ( m_heights.empty() )
        return 0;
    const Int32 x = column < 0 ? 0 : ( column >= (Int32) m_columns ? (Int32) m_columns - 1 : column );
    const Int32 z = row < 0 ? 0 : ( row >= (Int32) m_rows ? (Int32) m_rows - 1 : row );
    return m_heights[ (size_t) z * m_columns + (size_t) x ];
}

/*-------------------------------------------------------------------------*/

Float32
CTerrainHeightField::GetX( void ) const
{GUCEF_TRACE;

    return m_x;
}

/*-------------------------------------------------------------------------*/

Float32
CTerrainHeightField::GetY( void ) const
{GUCEF_TRACE;

    return m_y;
}

/*-------------------------------------------------------------------------*/

Float32
CTerrainHeightField::GetZ( void ) const
{GUCEF_TRACE;

    return m_z;
}

/*-------------------------------------------------------------------------*/

Float32
CTerrainHeightField::GetRange( void ) const
{GUCEF_TRACE;

    return m_range;
}

/*-------------------------------------------------------------------------*/

Float32
CTerrainHeightField::GetSpacing( void ) const
{GUCEF_TRACE;

    return m_spacing;
}

/*-------------------------------------------------------------------------*/

bool
CTerrainHeightField::IsInside( Float32 worldX, Float32 worldZ ) const
{GUCEF_TRACE;

    const Float32 x = ( worldX - m_x ) / m_spacing, z = ( worldZ - m_z ) / m_spacing;
    return !m_heights.empty() && x >= 0.0f && z >= 0.0f && x <= (Float32) ( m_columns - 1 ) && z <= (Float32) ( m_rows - 1 );
}

/*-------------------------------------------------------------------------*/

Float32
CTerrainHeightField::GetHeightAt( Float32 worldX, Float32 worldZ ) const
{GUCEF_TRACE;

    if ( m_heights.empty() )
        return m_y;
    const Float32 lastX = (Float32) ( m_columns - 1 ), lastZ = (Float32) ( m_rows - 1 );
    Float32 x = ( worldX - m_x ) / m_spacing, z = ( worldZ - m_z ) / m_spacing;
    x = x > 0.0f ? ( x < lastX ? x : lastX ) : 0.0f;
    z = z > 0.0f ? ( z < lastZ ? z : lastZ ) : 0.0f;
    const Int32 column = (Int32) x, row = (Int32) z;
    const Float32 shareX = x - (Float32) column, shareZ = z - (Float32) row;
    const Float32 first = (Float32) GetSample( column, row ), last = (Float32) GetSample( column + 1, row + 1 );
    // the diagonal of a quad goes from its first to its last corner
    Float32 height;
    if ( shareX >= shareZ )
    {
        const Float32 corner = (Float32) GetSample( column + 1, row );
        height = first + ( corner - first ) * shareX + ( last - corner ) * shareZ;
    }
    else
    {
        const Float32 corner = (Float32) GetSample( column, row + 1 );
        height = first + ( corner - first ) * shareZ + ( last - corner ) * shareX;
    }
    return m_y + height * m_range / 65535.0f;
}

/*-------------------------------------------------------------------------*/

void
CTerrainHeightField::GetNormal( Int32 column, Int32 row, Float32 normal[ 3 ] ) const
{GUCEF_TRACE;

    // at the border the difference is that of one quad
    const Int32 left = column > 0 ? column - 1 : 0, right = column + 1 < (Int32) m_columns ? column + 1 : (Int32) m_columns - 1;
    const Int32 top = row > 0 ? row - 1 : 0, bottom = row + 1 < (Int32) m_rows ? row + 1 : (Int32) m_rows - 1;
    const Float32 metres = m_range / ( 65535.0f * m_spacing );
    const Float32 slopeX = ( (Float32) GetSample( right, row ) - (Float32) GetSample( left, row ) ) * metres / (Float32) ( right > left ? right - left : 1 );
    const Float32 slopeZ = ( (Float32) GetSample( column, bottom ) - (Float32) GetSample( column, top ) ) * metres / (Float32) ( bottom > top ? bottom - top : 1 );
    const Float32 scale = 1.0f / sqrtf( slopeX * slopeX + slopeZ * slopeZ + 1.0f );
    normal[ 0 ] = -slopeX * scale;
    normal[ 1 ] = scale;
    normal[ 2 ] = -slopeZ * scale;
}

/*-------------------------------------------------------------------------*/

UInt32
CTerrainHeightField::GetCellCount( UInt32 quads, UInt32 level )
{GUCEF_TRACE;

    const UInt32 cell = (UInt32) CTerrainLevelGrid::GetCellSize( level );
    return ( quads + cell - 1 ) / cell;
}

/*-------------------------------------------------------------------------*/

void
CTerrainHeightField::MakeBounds( void )
{GUCEF_TRACE;

    m_bounds.clear();
    const UInt32 quadsX = m_columns - 1, quadsZ = m_rows - 1;
    const UInt32 cellQuads = CTerrainLevelGrid::CellQuads;
    UInt32 width = GetCellCount( quadsX, 0 ), height = GetCellCount( quadsZ, 0 );
    m_bounds.push_back( THeightVector( (size_t) width * height * 2 ) );
    for ( UInt32 cz=0; cz<height; ++cz )
        for ( UInt32 cx=0; cx<width; ++cx )
        {
            UInt16 lowest = 65535, highest = 0;
            for ( UInt32 z=cz*cellQuads; z<=( cz+1 )*cellQuads && z<m_rows; ++z )
            {
                const UInt16* row = &m_heights[ (size_t) z * m_columns ];
                for ( UInt32 x=cx*cellQuads; x<=( cx+1 )*cellQuads && x<m_columns; ++x )
                {
                    lowest = row[ x ] < lowest ? row[ x ] : lowest;
                    highest = row[ x ] > highest ? row[ x ] : highest;
                }
            }
            UInt16* bounds = &m_bounds[ 0 ][ ( (size_t) cz * width + cx ) * 2 ];
            bounds[ 0 ] = lowest;
            bounds[ 1 ] = highest;
        }
    while ( width > 1 || height > 1 )
    {
        const UInt32 level = (UInt32) m_bounds.size();
        const UInt32 nextWidth = GetCellCount( quadsX, level ), nextHeight = GetCellCount( quadsZ, level );
        THeightVector next( (size_t) nextWidth * nextHeight * 2 );
        const THeightVector& finer = m_bounds.back();
        for ( UInt32 z=0; z<nextHeight; ++z )
            for ( UInt32 x=0; x<nextWidth; ++x )
            {
                UInt16* bounds = &next[ ( (size_t) z * nextWidth + x ) * 2 ];
                bounds[ 0 ] = 65535;
                bounds[ 1 ] = 0;
                for ( UInt32 c=0; c<4; ++c )
                {
                    const UInt32 fx = x * 2 + c % 2, fz = z * 2 + c / 2;
                    if ( fx >= width || fz >= height )
                        continue;
                    const UInt16* part = &finer[ ( (size_t) fz * width + fx ) * 2 ];
                    bounds[ 0 ] = part[ 0 ] < bounds[ 0 ] ? part[ 0 ] : bounds[ 0 ];
                    bounds[ 1 ] = part[ 1 ] > bounds[ 1 ] ? part[ 1 ] : bounds[ 1 ];
                }
            }
        m_bounds.push_back( THeightVector() );
        m_bounds.back().swap( next );
        width = nextWidth;
        height = nextHeight;
    }
}

/*-------------------------------------------------------------------------*/

void
CTerrainHeightField::GetBounds( Float32& lowest, Float32& highest ) const
{GUCEF_TRACE;

    lowest = highest = m_y;
    if ( m_heights.empty() )
        return;
    UInt16 low = 65535, high = 0;
    for ( size_t i=0; i<m_heights.size(); ++i )
    {
        low = m_heights[ i ] < low ? m_heights[ i ] : low;
        high = m_heights[ i ] > high ? m_heights[ i ] : high;
    }
    lowest = m_y + (Float32) low * m_range / 65535.0f;
    highest = m_y + (Float32) high * m_range / 65535.0f;
}

/*-------------------------------------------------------------------------*/

void
CTerrainHeightField::GetBounds( const CTerrainCell& cell, Float32& lowest, Float32& highest ) const
{GUCEF_TRACE;

    lowest = m_y;
    highest = m_y + m_range;
    if ( m_bounds.empty() )
        return;
    const size_t level = cell.GetLevel() < m_bounds.size() ? cell.GetLevel() : m_bounds.size() - 1;
    const Int32 size = CTerrainLevelGrid::GetCellSize( (UInt32) level );
    const size_t width = GetCellCount( m_columns - 1, (UInt32) level );
    const size_t index = ( (size_t) ( cell.GetZ() / size ) * width + (size_t) ( cell.GetX() / size ) ) * 2;
    if ( index + 1 >= m_bounds[ level ].size() )
        return;
    const Float32 metres = m_range / 65535.0f;
    lowest = m_y + (Float32) m_bounds[ level ][ index ] * metres;
    highest = m_y + (Float32) m_bounds[ level ][ index + 1 ] * metres;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
