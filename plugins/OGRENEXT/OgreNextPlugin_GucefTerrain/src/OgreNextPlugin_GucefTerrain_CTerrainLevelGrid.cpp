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

CTerrainLevelGrid::CTerrainLevelGrid( void )
    : m_columns( 0 )
    , m_rows( 0 )
    , m_ringFactor( DefaultRingFactor )
    , m_levelCount( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CTerrainLevelGrid::SetSize( UInt32 columns, UInt32 rows )
{GUCEF_TRACE;

    m_columns = (Int32) columns;
    m_rows = (Int32) rows;
    UpdateLevelCount();
}

/*-------------------------------------------------------------------------*/

void
CTerrainLevelGrid::SetRingFactor( UInt32 factor )
{GUCEF_TRACE;

    m_ringFactor = ( factor + 1 ) / 2 * 2;
    if ( m_ringFactor < MinRingFactor )
        m_ringFactor = MinRingFactor;
    UpdateLevelCount();
}

/*-------------------------------------------------------------------------*/

UInt32
CTerrainLevelGrid::GetRingFactor( void ) const
{GUCEF_TRACE;

    return m_ringFactor;
}

/*-------------------------------------------------------------------------*/

void
CTerrainLevelGrid::UpdateLevelCount( void )
{GUCEF_TRACE;

    m_levelCount = 0;
    if ( m_columns <= 0 || m_rows <= 0 )
        return;
    const Int64 size = m_columns > m_rows ? m_columns : m_rows;
    m_levelCount = 1;
    while ( (Int64) GetCellSize( m_levelCount - 1 ) * m_ringFactor < size )
        ++m_levelCount;
}

/*-------------------------------------------------------------------------*/

UInt32
CTerrainLevelGrid::GetLevelCount( void ) const
{GUCEF_TRACE;

    return m_levelCount;
}

/*-------------------------------------------------------------------------*/

Int32
CTerrainLevelGrid::GetCellSize( UInt32 level )
{GUCEF_TRACE;

    return (Int32) ( CellQuads << level );
}

/*-------------------------------------------------------------------------*/

Float32
CTerrainLevelGrid::GetMorphStart( UInt32 level ) const
{GUCEF_TRACE;

    return (Float32) GetCellSize( level ) * (Float32) ( m_ringFactor / 2 + 1 );
}

/*-------------------------------------------------------------------------*/

Float32
CTerrainLevelGrid::GetMorphEnd( UInt32 level ) const
{GUCEF_TRACE;

    if ( level + 1 >= m_levelCount )
        return GetMorphStart( level );
    return (Float32) GetCellSize( level ) * (Float32) m_ringFactor;
}

/*-------------------------------------------------------------------------*/

void
CTerrainLevelGrid::Select( Float32 eyeX, Float32 eyeZ, Float32 eyeHeight, TCellVector& cells ) const
{GUCEF_TRACE;

    cells.clear();
    // the rectangle that the finer levels have covered
    Int32 innerLeft = 0, innerTop = 0, innerRight = 0, innerBottom = 0;
    for ( UInt32 level=0; level<m_levelCount; ++level )
    {
        const bool isLast = level + 1 == m_levelCount;
        const Int32 cell = GetCellSize( level );
        const Float32 reach = (Float32) cell * (Float32) m_ringFactor;
        if ( !isLast && reach <= eyeHeight )
            continue;
        Int32 left = 0, top = 0, right = m_columns, bottom = m_rows;
        if ( !isLast )
        {
            // whole cells of the next level, so that its ring goes around without a gap
            const Float32 pair = (Float32) cell * 2.0f;
            const Float32 leftPlace = floorf( ( eyeX - reach ) / pair ), rightPlace = ceilf( ( eyeX + reach ) / pair );
            const Float32 topPlace = floorf( ( eyeZ - reach ) / pair ), bottomPlace = ceilf( ( eyeZ + reach ) / pair );
            const Float32 columnPairs = ceilf( (Float32) m_columns / pair ), rowPairs = ceilf( (Float32) m_rows / pair );
            left = (Int32) ( leftPlace < 0.0f ? 0.0f : ( leftPlace > columnPairs ? columnPairs : leftPlace ) ) * cell * 2;
            right = (Int32) ( rightPlace < 0.0f ? 0.0f : ( rightPlace > columnPairs ? columnPairs : rightPlace ) ) * cell * 2;
            top = (Int32) ( topPlace < 0.0f ? 0.0f : ( topPlace > rowPairs ? rowPairs : topPlace ) ) * cell * 2;
            bottom = (Int32) ( bottomPlace < 0.0f ? 0.0f : ( bottomPlace > rowPairs ? rowPairs : bottomPlace ) ) * cell * 2;
        }
        for ( Int32 z=top; z<bottom && z<m_rows; z+=cell )
            for ( Int32 x=left; x<right && x<m_columns; x+=cell )
                if ( x < innerLeft || x >= innerRight || z < innerTop || z >= innerBottom )
                    cells.push_back( CTerrainCell( x, z, level ) );
        innerLeft = left;
        innerTop = top;
        innerRight = right;
        innerBottom = bottom;
    }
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
