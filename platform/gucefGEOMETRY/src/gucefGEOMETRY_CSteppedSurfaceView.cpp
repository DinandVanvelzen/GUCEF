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

#ifndef GUCEF_GEOMETRY_CSTEPPEDSURFACEVIEW_H
#include "gucefGEOMETRY_CSteppedSurfaceView.h"
#define GUCEF_GEOMETRY_CSTEPPEDSURFACEVIEW_H
#endif /* GUCEF_GEOMETRY_CSTEPPEDSURFACEVIEW_H ? */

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

CSteppedSurfaceView::CSteppedSurfaceView( void )
    : m_cornerHeights()
    , m_surfaceTypes()
    , m_flags()
    , m_liquidTypes()
    , m_liquidHeights()
    , m_liquidDirections()
    , m_farHeights()
    , m_decks( GUCEF_NULL )
    , m_deckCount( 0 )
    , m_firstCellX( 0 )
    , m_firstCellZ( 0 )
    , m_width( 0 )
    , m_depth( 0 )
    , m_farFirstCellX( 0 )
    , m_farFirstCellZ( 0 )
    , m_farWidth( 0 )
    , m_farDepth( 0 )
    , m_cellSize( 1.0f )
    , m_heightStep( 1.0f )
    , m_voidMask( 0 )
{GUCEF_TRACE;

    ClearAttributes();
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceView::ClearAttributes( void )
{GUCEF_TRACE;

    m_cornerHeights.Set( GUCEF_NULL, 0, 0 );
    m_surfaceTypes.Set( GUCEF_NULL, 0, 0 );
    m_flags.Set( GUCEF_NULL, 0, 0 );
    m_liquidTypes.Set( GUCEF_NULL, 0, 0 );
    m_liquidHeights.Set( GUCEF_NULL, 0, 0 );
    m_liquidDirections.Set( GUCEF_NULL, 0, 0 );
    m_farHeights.Set( GUCEF_NULL, 0, 0 );
    m_decks = GUCEF_NULL;
    m_deckCount = 0;
    m_farWidth = 0;
    m_farDepth = 0;
    m_voidMask = 0;
}

/*-------------------------------------------------------------------------*/

bool
CSteppedSurfaceView::SetGrid( Int32 firstCellX, Int32 firstCellZ, UInt32 width, UInt32 depth, Float32 cellSize, Float32 heightStep )
{GUCEF_TRACE;

    if ( 0 == width || 0 == depth || !( cellSize > 0.0f ) || !( heightStep > 0.0f ) )
        return false;
    ClearAttributes();
    m_firstCellX = firstCellX;
    m_firstCellZ = firstCellZ;
    m_width = width;
    m_depth = depth;
    m_cellSize = cellSize;
    m_heightStep = heightStep;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceView::SetCornerHeights( const void* first, UInt32 cellStride, UInt32 rowStride )
{GUCEF_TRACE;

    m_cornerHeights.Set( first, cellStride, rowStride );
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceView::SetSurfaceTypes( const void* first, UInt32 cellStride, UInt32 rowStride )
{GUCEF_TRACE;

    m_surfaceTypes.Set( first, cellStride, rowStride );
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceView::SetFlags( const void* first, UInt32 cellStride, UInt32 rowStride, UInt8 voidMask )
{GUCEF_TRACE;

    m_flags.Set( first, cellStride, rowStride );
    m_voidMask = voidMask;
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceView::SetLiquids( const void* firstType, UInt32 typeCellStride, UInt32 typeRowStride, const void* firstHeight, UInt32 heightCellStride, UInt32 heightRowStride )
{GUCEF_TRACE;

    m_liquidTypes.Set( firstType, typeCellStride, typeRowStride );
    m_liquidHeights.Set( firstHeight, heightCellStride, heightRowStride );
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceView::SetLiquidDirections( const void* first, UInt32 cellStride, UInt32 rowStride )
{GUCEF_TRACE;

    m_liquidDirections.Set( first, cellStride, rowStride );
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceView::SetDecks( const SDeckCell* decks, UInt32 count )
{GUCEF_TRACE;

    m_decks = decks;
    m_deckCount = GUCEF_NULL == decks ? 0 : count;
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceView::SetFarHeights( const void* first, UInt32 cellStride, UInt32 rowStride, Int32 firstCellX, Int32 firstCellZ, UInt32 width, UInt32 depth )
{GUCEF_TRACE;

    m_farHeights.Set( first, cellStride, rowStride );
    m_farFirstCellX = firstCellX;
    m_farFirstCellZ = firstCellZ;
    m_farWidth = width;
    m_farDepth = depth;
}

/*-------------------------------------------------------------------------*/

bool
CSteppedSurfaceView::IsValid( void ) const
{GUCEF_TRACE;

    return 0 != m_width && m_cornerHeights.IsSet();
}

/*-------------------------------------------------------------------------*/

Float32
CSteppedSurfaceView::GetHeight( Int32 cellX, Int32 cellZ, Float32 u, Float32 v ) const
{GUCEF_TRACE;

    const Float32 low = GetCornerHeight( cellX, cellZ, 0 ) * ( 1.0f - u ) + GetCornerHeight( cellX, cellZ, 1 ) * u;
    const Float32 high = GetCornerHeight( cellX, cellZ, 2 ) * ( 1.0f - u ) + GetCornerHeight( cellX, cellZ, 3 ) * u;
    return low * ( 1.0f - v ) + high * v;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GEOMETRY */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
