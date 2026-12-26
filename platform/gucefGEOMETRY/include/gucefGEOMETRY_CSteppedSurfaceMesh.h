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

#ifndef GUCEF_GEOMETRY_CSTEPPEDSURFACEMESH_H
#define GUCEF_GEOMETRY_CSTEPPEDSURFACEMESH_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_GEOMETRY_MACROS_H
#include "gucefGEOMETRY_macros.h"
#define GUCEF_GEOMETRY_MACROS_H
#endif /* GUCEF_GEOMETRY_MACROS_H ? */

#ifndef GUCEF_GEOMETRY_CSTEPPEDSURFACECELLRANGE_H
#include "gucefGEOMETRY_CSteppedSurfaceCellRange.h"
#define GUCEF_GEOMETRY_CSTEPPEDSURFACECELLRANGE_H
#endif /* GUCEF_GEOMETRY_CSTEPPEDSURFACECELLRANGE_H ? */

#ifndef GUCEF_GEOMETRY_CSTEPPEDSURFACELIQUIDRANGE_H
#include "gucefGEOMETRY_CSteppedSurfaceLiquidRange.h"
#define GUCEF_GEOMETRY_CSTEPPEDSURFACELIQUIDRANGE_H
#endif /* GUCEF_GEOMETRY_CSTEPPEDSURFACELIQUIDRANGE_H ? */

#ifndef GUCEF_GEOMETRY_CSTEPPEDSURFACEDECK_H
#include "gucefGEOMETRY_CSteppedSurfaceDeck.h"
#define GUCEF_GEOMETRY_CSTEPPEDSURFACEDECK_H
#endif /* GUCEF_GEOMETRY_CSTEPPEDSURFACEDECK_H ? */

#ifndef GUCEF_GEOMETRY_CSTEPPEDSURFACEMESHPART_H
#include "gucefGEOMETRY_CSteppedSurfaceMeshPart.h"
#define GUCEF_GEOMETRY_CSTEPPEDSURFACEMESHPART_H
#endif /* GUCEF_GEOMETRY_CSTEPPEDSURFACEMESHPART_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GEOMETRY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The meshes of one chunk of a stepped surface, made by CSteppedSurfaceMesher and read by a renderer and by
 *  CSteppedSurfaceQuery. Positions are relative to the lowest corner of the first cell in X and Z; heights are absolute.
 *
 *  - Ground and walls exist at LevelCount levels of detail; neighbouring squares are 1/4, 1/2 and 1 cell wide. The drawn
 *    edges are the same line at every level.
 *  - Liquids and decks have one level.
 *  - Clear keeps the memory, so a mesh that is reused stops allocating.
 */
class GUCEF_GEOMETRY_PUBLIC_CPP CSteppedSurfaceMesh
{
    public:

    enum { LevelCount = 3 };

    CSteppedSurfaceMesh( void );

    /** Empties the mesh and sets which chunk it is for */
    void Clear( Int32 firstCellX, Int32 firstCellZ, UInt32 cellCount, Float32 cellSize );

    GUCEF_GEOMETRY_FORCE_INLINE Int32 GetFirstCellX( void ) const { return m_firstCellX; }
    GUCEF_GEOMETRY_FORCE_INLINE Int32 GetFirstCellZ( void ) const { return m_firstCellZ; }
    GUCEF_GEOMETRY_FORCE_INLINE UInt32 GetCellCount( void ) const { return m_cellCount; }       /**< along one side */
    GUCEF_GEOMETRY_FORCE_INLINE Float32 GetCellSize( void ) const { return m_cellSize; }

    GUCEF_GEOMETRY_FORCE_INLINE const CSteppedSurfaceMeshPart& GetGround( UInt32 level ) const { return m_ground[ level ]; }
    GUCEF_GEOMETRY_FORCE_INLINE const CSteppedSurfaceMeshPart& GetWalls( UInt32 level ) const { return m_walls[ level ]; }
    GUCEF_GEOMETRY_FORCE_INLINE const CSteppedSurfaceMeshPart& GetLiquids( void ) const { return m_liquids; }
    GUCEF_GEOMETRY_FORCE_INLINE const CSteppedSurfaceMeshPart& GetDeckMesh( void ) const { return m_deckMesh; }

    GUCEF_GEOMETRY_FORCE_INLINE const GUCEF::vector< CSteppedSurfaceLiquidRange >& GetLiquidRanges( void ) const { return m_liquidRanges; }
    GUCEF_GEOMETRY_FORCE_INLINE const GUCEF::vector< CSteppedSurfaceDeck >& GetDecks( void ) const { return m_decks; }

    /** Cell ( i, j ) of the chunk, both below GetCellCount */
    GUCEF_GEOMETRY_FORCE_INLINE const CSteppedSurfaceCellRange& GetCellRange( UInt32 i, UInt32 j ) const { return m_cells[ (size_t) j * m_cellCount + i ]; }

    /** Members for the class that fills the mesh */

    GUCEF_GEOMETRY_FORCE_INLINE CSteppedSurfaceMeshPart& EditGround( UInt32 level ) { return m_ground[ level ]; }
    GUCEF_GEOMETRY_FORCE_INLINE CSteppedSurfaceMeshPart& EditWalls( UInt32 level ) { return m_walls[ level ]; }
    GUCEF_GEOMETRY_FORCE_INLINE CSteppedSurfaceMeshPart& EditLiquids( void ) { return m_liquids; }
    GUCEF_GEOMETRY_FORCE_INLINE CSteppedSurfaceMeshPart& EditDeckMesh( void ) { return m_deckMesh; }
    GUCEF_GEOMETRY_FORCE_INLINE CSteppedSurfaceCellRange& EditCellRange( UInt32 i, UInt32 j ) { return m_cells[ (size_t) j * m_cellCount + i ]; }

    void AddLiquidRange( const CSteppedSurfaceLiquidRange& range );

    void AddDeck( const CSteppedSurfaceDeck& deck );

    private:

    CSteppedSurfaceMeshPart m_ground[ LevelCount ];
    CSteppedSurfaceMeshPart m_walls[ LevelCount ];
    CSteppedSurfaceMeshPart m_liquids;
    CSteppedSurfaceMeshPart m_deckMesh;
    GUCEF::vector< CSteppedSurfaceCellRange > m_cells;
    GUCEF::vector< CSteppedSurfaceLiquidRange > m_liquidRanges;
    GUCEF::vector< CSteppedSurfaceDeck > m_decks;
    Int32 m_firstCellX;
    Int32 m_firstCellZ;
    UInt32 m_cellCount;
    Float32 m_cellSize;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GEOMETRY */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GEOMETRY_CSTEPPEDSURFACEMESH_H ? */
