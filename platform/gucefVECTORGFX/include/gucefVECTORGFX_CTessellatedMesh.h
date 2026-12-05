/*
 *  gucefVECTORGFX: GUCEF module providing vector graphics: shapes, paints, rasterizing and drawings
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

#ifndef GUCEF_VECTORGFX_CTESSELLATEDMESH_H
#define GUCEF_VECTORGFX_CTESSELLATEDMESH_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_VECTORGFX_MACROS_H
#include "gucefVECTORGFX_macros.h"
#define GUCEF_VECTORGFX_MACROS_H
#endif /* GUCEF_VECTORGFX_MACROS_H ? */

#ifndef GUCEF_VECTORGFX_ETYPES_H
#include "gucefVECTORGFX_ETypes.h"
#define GUCEF_VECTORGFX_ETYPES_H
#endif /* GUCEF_VECTORGFX_ETYPES_H ? */

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/


/** A vertex of a mesh: a position and a colour that is not multiplied by its alpha */
struct GUCEF_VECTORGFX_PUBLIC_CPP STessellatedVertex
{
    Float32 x;
    Float32 y;
    UInt8 r;
    UInt8 g;
    UInt8 b;
    UInt8 a;

    STessellatedVertex( void ) : x( 0.0f ), y( 0.0f ), r( 0 ), g( 0 ), b( 0 ), a( 0 ) {}
    STessellatedVertex( Float32 px, Float32 py, const SRgba8& colour ) : x( px ), y( py ), r( colour.r ), g( colour.g ), b( colour.b ), a( colour.a ) {}
};

/**
 *  Triangles for a GPU: vertices with a position and a colour, and indices, three to a triangle. What a drawing becomes when it is drawn by
 *  the graphics card instead of by the rasterizer. The colour of a vertex is interpolated over its triangles, which is how gradients are
 *  drawn, and the edges of shapes have a fringe of vertices that are transparent, which is how they are anti-aliased.
 *  Every triangle has the same winding. The positions are in the units the mesh was made in (device pixels).
 */
class GUCEF_VECTORGFX_PUBLIC_CPP CTessellatedMesh
{
    public:

    typedef GUCEF::vector< STessellatedVertex > TVertexVector;
    typedef GUCEF::vector< UInt32 > TIndexVector;

    CTessellatedMesh( void );

    ~CTessellatedMesh();

    /** Empties the mesh and keeps the buffers */
    void Clear( void );

    /** Room for this many more vertices and indices */
    void Reserve( UInt32 vertices, UInt32 indices );

    /** Adds a vertex and gives its index */
    UInt32 AddVertex( Float32 x, Float32 y, const SRgba8& colour );

    /** Adds a triangle of three vertices of the mesh */
    void AddTriangle( UInt32 a, UInt32 b, UInt32 c );

    /** Adds the vertices and triangles of another mesh, moved by an offset */
    void Append( const CTessellatedMesh& other, Float32 offsetX, Float32 offsetY );

    UInt32 GetVertexCount( void ) const;

    UInt32 GetTriangleCount( void ) const;

    const TVertexVector& GetVertices( void ) const;

    const TIndexVector& GetIndices( void ) const;

    /** The bounds of the vertices; false for an empty mesh */
    bool GetBounds( Float32& minX, Float32& minY, Float32& maxX, Float32& maxY ) const;

    /** The memory the mesh takes, in bytes */
    UInt32 GetByteSize( void ) const;

    private:

    TVertexVector m_vertices;
    TIndexVector m_indices;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace VECTORGFX */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CTESSELLATEDMESH_H ? */
