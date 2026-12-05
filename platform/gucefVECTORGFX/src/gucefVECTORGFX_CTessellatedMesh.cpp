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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "gucefVECTORGFX_CTessellatedMesh.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CTessellatedMesh::CTessellatedMesh( void )
    : m_vertices() ,
      m_indices()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CTessellatedMesh::~CTessellatedMesh()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CTessellatedMesh::Clear( void )
{GUCEF_TRACE;

    m_vertices.clear();
    m_indices.clear();
}

/*-------------------------------------------------------------------------*/

void
CTessellatedMesh::Reserve( UInt32 vertices, UInt32 indices )
{GUCEF_TRACE;

    m_vertices.reserve( m_vertices.size() + vertices );
    m_indices.reserve( m_indices.size() + indices );
}

/*-------------------------------------------------------------------------*/

UInt32
CTessellatedMesh::AddVertex( Float32 x, Float32 y, const SRgba8& colour )
{GUCEF_TRACE;

    m_vertices.push_back( STessellatedVertex( x, y, colour ) );
    return (UInt32) ( m_vertices.size() - 1 );
}

/*-------------------------------------------------------------------------*/

void
CTessellatedMesh::AddTriangle( UInt32 a, UInt32 b, UInt32 c )
{GUCEF_TRACE;

    m_indices.push_back( a );
    m_indices.push_back( b );
    m_indices.push_back( c );
}

/*-------------------------------------------------------------------------*/

void
CTessellatedMesh::Append( const CTessellatedMesh& other, Float32 offsetX, Float32 offsetY )
{GUCEF_TRACE;

    const UInt32 base = (UInt32) m_vertices.size();
    for ( size_t i=0; i<other.m_vertices.size(); ++i )
    {
        STessellatedVertex v = other.m_vertices[ i ];
        v.x += offsetX;
        v.y += offsetY;
        m_vertices.push_back( v );
    }
    for ( size_t i=0; i<other.m_indices.size(); ++i )
        m_indices.push_back( other.m_indices[ i ] + base );
}

/*-------------------------------------------------------------------------*/

UInt32
CTessellatedMesh::GetVertexCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_vertices.size();
}

/*-------------------------------------------------------------------------*/

UInt32
CTessellatedMesh::GetTriangleCount( void ) const
{GUCEF_TRACE;

    return (UInt32) ( m_indices.size() / 3 );
}

/*-------------------------------------------------------------------------*/

const CTessellatedMesh::TVertexVector&
CTessellatedMesh::GetVertices( void ) const
{GUCEF_TRACE;

    return m_vertices;
}

/*-------------------------------------------------------------------------*/

const CTessellatedMesh::TIndexVector&
CTessellatedMesh::GetIndices( void ) const
{GUCEF_TRACE;

    return m_indices;
}

/*-------------------------------------------------------------------------*/

bool
CTessellatedMesh::GetBounds( Float32& minX, Float32& minY, Float32& maxX, Float32& maxY ) const
{GUCEF_TRACE;

    if ( m_vertices.empty() )
        return false;
    minX = maxX = m_vertices[ 0 ].x;
    minY = maxY = m_vertices[ 0 ].y;
    for ( size_t i=1; i<m_vertices.size(); ++i )
    {
        if ( m_vertices[ i ].x < minX ) minX = m_vertices[ i ].x;
        if ( m_vertices[ i ].x > maxX ) maxX = m_vertices[ i ].x;
        if ( m_vertices[ i ].y < minY ) minY = m_vertices[ i ].y;
        if ( m_vertices[ i ].y > maxY ) maxY = m_vertices[ i ].y;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CTessellatedMesh::GetByteSize( void ) const
{GUCEF_TRACE;

    return (UInt32) ( m_vertices.size() * sizeof( STessellatedVertex ) + m_indices.size() * sizeof( UInt32 ) );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace VECTORGFX */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
