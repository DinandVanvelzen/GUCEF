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

#ifndef GUCEF_GEOMETRY_CSTEPPEDSURFACEQUERY_H
#define GUCEF_GEOMETRY_CSTEPPEDSURFACEQUERY_H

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

#ifndef GUCEF_GEOMETRY_SRAYCASTRESULT_H
#include "gucefGEOMETRY_SRayCastResult.h"
#define GUCEF_GEOMETRY_SRAYCASTRESULT_H
#endif /* GUCEF_GEOMETRY_SRAYCASTRESULT_H ? */

#ifndef GUCEF_GEOMETRY_CTRAY3D_H
#include "gucefGEOMETRY_CTRay3D.h"
#define GUCEF_GEOMETRY_CTRAY3D_H
#endif /* GUCEF_GEOMETRY_CTRAY3D_H ? */

#ifndef GUCEF_GEOMETRY_CSTEPPEDSURFACEHIT_H
#include "gucefGEOMETRY_CSteppedSurfaceHit.h"
#define GUCEF_GEOMETRY_CSTEPPEDSURFACEHIT_H
#endif /* GUCEF_GEOMETRY_CSTEPPEDSURFACEHIT_H ? */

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
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Heights and ray casts on the drawn shape of a stepped surface: the level 0 triangles of the chunk meshes, so the
 *  answers fit what is seen, displaced edges included.
 *
 *  - The meshes stay with the caller. A chunk is replaced by setting another mesh; that and any change of a mesh must not
 *    happen during a query, and a mesh that was changed has to be set again. Queries are const, do not allocate and can run on several threads at the same time.
 *  - Positions are in the space of the surface: cell ( 0, 0 ) starts at x = 0, z = 0.
 *  - Chunks lie on a regular raster whose first chunk starts at a given cell. A chunk without mesh has no surface.
 */
class GUCEF_GEOMETRY_PUBLIC_CPP CSteppedSurfaceQuery
{
    public:

    enum ESurfaceKind
    {
        SURFACEKIND_GROUND = 0 ,
        SURFACEKIND_WALL       ,
        SURFACEKIND_DECK
    };

    typedef MATH::CTPoint3D< Float32 > TPoint;
    typedef MATH::CTVector3D< Float32 > TVector;

    CSteppedSurfaceQuery( void );

    /** Sets the raster and forgets all chunks. False for no chunks, no cells or a cell size that is not positive */
    bool SetChunks( Int32 firstCellX, Int32 firstCellZ, UInt32 chunksX, UInt32 chunksZ, UInt32 cellsPerChunk, Float32 cellSize );

    /** Sets or, with null, removes a chunk. False when the index is out of range or the mesh is of another place or size.
     *  Allocates only for a mesh with more ground triangles than the chunk ever had */
    bool SetChunk( UInt32 chunkX, UInt32 chunkZ, const CSteppedSurfaceMesh* mesh );

    /**
     *  The ground above and below ( x, z ). On a drawn edge it is the side of the cell that contains the point.
     *  @param normal optional: the normal of the triangle
     *  @param hit optional: whose ground it is, which near an edge can be the neighbour of the cell that contains the point
     *  @return false where there is no ground
     */
    bool TryGetGroundHeight( Float32 x, Float32 z, Float32& height, TVector* normal = GUCEF_NULL, CSteppedSurfaceHit* hit = GUCEF_NULL ) const;

    /** The walkable top of the deck above ( x, z ), the highest if there are several; false without a deck */
    bool TryGetDeckHeight( Float32 x, Float32 z, Float32& height ) const;

    /** The nearest hit within 'maxDistance' with ground, walls and decks, seen from any side */
    bool RayCast( const CTRay3D< Float32 >& ray, Float32 maxDistance, SRayCastResult< Float32 >& result, CSteppedSurfaceHit* hit = GUCEF_NULL ) const;

    private:

    bool TryGetCellHeight( Int32 cellX, Int32 cellZ, Float32 x, Float32 z, Float32& height, TVector* normal, CSteppedSurfaceHit* hit ) const;

    const CSteppedSurfaceMesh* FindChunk( Int32 cellX, Int32 cellZ, UInt32& i, UInt32& j, UInt32* chunk = GUCEF_NULL ) const;

    void RayCastChunk( UInt32 chunk, const CTRay3D< Float32 >& ray, Float32 maxDistance, bool& found, SRayCastResult< Float32 >& result, CSteppedSurfaceHit& hit ) const;

    enum { BlockSize = 8 };     /**< cells along one side of a block that has a box of its own */

    /** A box that grows */
    class CBox
    {
        public:

        CBox( void );

        /** No ray meets it until something is added as the first */
        void SetEmpty( void );

        /** Makes the box larger so that it contains the box from 'low' to 'high', or with 'isFirst' starts with that one */
        void Extend( const Float32* low, const Float32* high, bool isFirst );

        bool IsMetByRay( const Float32* origin, const Float32* direction, Float32 maxDistance ) const;

        private:

        Float32 m_low[ 3 ];
        Float32 m_high[ 3 ];
    };

    typedef GUCEF::vector< Float32 > TFloatVector;

    enum { FloatsPerTriangle = 9 };
    enum { StartsPerSide = 4 };     /**< the parts along one side of a cell that have a triangle to start with */
    enum { StartsPerCell = StartsPerSide * StartsPerSide };

    /** What the area beside an edge may be for a place that still counts as on it */
    Float32 GetTolerance( void ) const;

    GUCEF::vector< const CSteppedSurfaceMesh* > m_chunks;
    GUCEF::vector< TFloatVector > m_groundTriangles;    /**< per chunk the corners of the triangles of the ground, in the order of its indices, so that a height does not read the whole vertices */
    GUCEF::vector< UInt8 > m_firstTriangles;            /**< per part of each cell the triangle of the cell where a search starts */
    GUCEF::vector< CBox > m_chunkBoxes;
    GUCEF::vector< CBox > m_blockBoxes;     /**< the blocks of all chunks, those without surface are inside out */
    Int32 m_firstCellX;
    Int32 m_firstCellZ;
    UInt32 m_chunksX;
    UInt32 m_chunksZ;
    UInt32 m_cellsPerChunk;
    UInt32 m_blocksPerSide;                 /**< of a chunk */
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

#endif /* GUCEF_GEOMETRY_CSTEPPEDSURFACEQUERY_H ? */
