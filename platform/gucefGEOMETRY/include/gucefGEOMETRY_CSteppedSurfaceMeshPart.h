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

#ifndef GUCEF_GEOMETRY_CSTEPPEDSURFACEMESHPART_H
#define GUCEF_GEOMETRY_CSTEPPEDSURFACEMESHPART_H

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

#ifndef GUCEF_GEOMETRY_CTAXISALIGNEDBOX3D_H
#include "gucefGEOMETRY_CTAxisAlignedBox3D.h"
#define GUCEF_GEOMETRY_CTAXISALIGNEDBOX3D_H
#endif /* GUCEF_GEOMETRY_CTAXISALIGNEDBOX3D_H ? */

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
 *  Vertices and triangles of one drawable part of a stepped surface: a buffer that a mesher fills and a renderer copies.
 *
 *  - Triangles are counter-clockwise seen from the front. Indices have 32 bits; CanUse16BitIndices tells whether they fit
 *    into 16.
 *  - The triangles from GetHiddenFirstIndex on are not part of the surface: skirts and wall feet that lie behind it or
 *    below it, which cover the gap between chunks of different levels.
 *  - Clear keeps the memory.
 */
class GUCEF_GEOMETRY_PUBLIC_CPP CSteppedSurfaceMeshPart
{
    public:

    /**
     *  A vertex; a structure because it is a memory layout of 28 bytes. The four values are:
     *  ground and walls: large-scale occlusion (255 is open), distance to the nearest edge (255 is two cells or more),
     *  height within the wall (0 at the foot and on the ground, 255 at the upper edge), slow variation;
     *  liquids: occlusion, distance to the edge, depth in steps of 1/32, direction code of the cell;
     *  decks: occlusion (always 255), 0, 255 for beams, 0
     */
    struct SVertex
    {
        Float32 position[ 3 ];
        Float32 normal[ 3 ];
        UInt8 values[ 4 ];
    };

    CSteppedSurfaceMeshPart( void );

    void Clear( void );

    void Reserve( UInt32 vertexCount, UInt32 indexCount );

    GUCEF_GEOMETRY_FORCE_INLINE UInt32 GetVertexCount( void ) const { return (UInt32) m_vertices.size(); }
    GUCEF_GEOMETRY_FORCE_INLINE UInt32 GetIndexCount( void ) const { return (UInt32) m_indices.size(); }
    GUCEF_GEOMETRY_FORCE_INLINE UInt32 GetHiddenFirstIndex( void ) const { return m_hiddenFirstIndex; }
    GUCEF_GEOMETRY_FORCE_INLINE const SVertex& GetVertex( UInt32 index ) const { return m_vertices[ index ]; }
    GUCEF_GEOMETRY_FORCE_INLINE UInt32 GetIndex( UInt32 index ) const { return m_indices[ index ]; }
    GUCEF_GEOMETRY_FORCE_INLINE bool CanUse16BitIndices( void ) const { return m_vertices.size() <= 65535; }

    /** The first vertex, the first index and the first old height; null when there are none */
    const SVertex* GetVertices( void ) const;
    const UInt32* GetIndices( void ) const;

    /** For a transition: the height of every vertex on the surface before the change; null otherwise */
    const Float32* GetOldHeights( void ) const;

    /** The box around all vertices, old heights included; the empty box without vertices */
    CTAxisAlignedBox3D< Float32 > GetBounds( void ) const;

    /** Members for the class that fills the part */

    GUCEF_GEOMETRY_FORCE_INLINE UInt32 AddVertex( const SVertex& vertex )
    {
        m_vertices.push_back( vertex );
        return (UInt32) m_vertices.size() - 1;
    }

    GUCEF_GEOMETRY_FORCE_INLINE UInt32 AddVertex( const SVertex& vertex, Float32 oldHeight )
    {
        m_oldHeights.push_back( oldHeight );
        return AddVertex( vertex );
    }

    GUCEF_GEOMETRY_FORCE_INLINE void AddTriangle( UInt32 a, UInt32 b, UInt32 c )
    {
        m_indices.push_back( a );
        m_indices.push_back( b );
        m_indices.push_back( c );
    }

    GUCEF_GEOMETRY_FORCE_INLINE Float32 GetOldHeight( UInt32 vertex ) const { return m_oldHeights[ vertex ]; }

    /** The triangles added from here on are hidden ones */
    void BeginHidden( void );

    private:

    GUCEF::vector< SVertex > m_vertices;
    GUCEF::vector< UInt32 > m_indices;
    GUCEF::vector< Float32 > m_oldHeights;
    UInt32 m_hiddenFirstIndex;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GEOMETRY */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GEOMETRY_CSTEPPEDSURFACEMESHPART_H ? */
