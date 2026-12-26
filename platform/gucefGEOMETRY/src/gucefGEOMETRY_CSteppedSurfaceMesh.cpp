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

#ifndef GUCEF_GEOMETRY_CSTEPPEDSURFACEMESH_H
#include "gucefGEOMETRY_CSteppedSurfaceMesh.h"
#define GUCEF_GEOMETRY_CSTEPPEDSURFACEMESH_H
#endif /* GUCEF_GEOMETRY_CSTEPPEDSURFACEMESH_H ? */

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

CSteppedSurfaceMesh::CSteppedSurfaceMesh( void )
    : m_liquids()
    , m_deckMesh()
    , m_cells()
    , m_liquidRanges()
    , m_decks()
    , m_firstCellX( 0 )
    , m_firstCellZ( 0 )
    , m_cellCount( 0 )
    , m_cellSize( 1.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceMesh::Clear( Int32 firstCellX, Int32 firstCellZ, UInt32 cellCount, Float32 cellSize )
{GUCEF_TRACE;

    for ( UInt32 level=0; level<LevelCount; ++level )
    {
        m_ground[ level ].Clear();
        m_walls[ level ].Clear();
    }
    m_liquids.Clear();
    m_deckMesh.Clear();
    m_liquidRanges.clear();
    m_decks.clear();
    m_cells.assign( (size_t) cellCount * cellCount, CSteppedSurfaceCellRange() );
    m_firstCellX = firstCellX;
    m_firstCellZ = firstCellZ;
    m_cellCount = cellCount;
    m_cellSize = cellSize;
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceMesh::AddLiquidRange( const CSteppedSurfaceLiquidRange& range )
{GUCEF_TRACE;

    m_liquidRanges.push_back( range );
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceMesh::AddDeck( const CSteppedSurfaceDeck& deck )
{GUCEF_TRACE;

    m_decks.push_back( deck );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GEOMETRY */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
