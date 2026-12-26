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
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSteppedSurfaceMeshPart::CSteppedSurfaceMeshPart( void )
    : m_vertices()
    , m_indices()
    , m_oldHeights()
    , m_hiddenFirstIndex( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceMeshPart::Clear( void )
{GUCEF_TRACE;

    m_vertices.clear();
    m_indices.clear();
    m_oldHeights.clear();
    m_hiddenFirstIndex = 0;
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceMeshPart::Reserve( UInt32 vertexCount, UInt32 indexCount )
{GUCEF_TRACE;

    m_vertices.reserve( vertexCount );
    m_indices.reserve( indexCount );
}

/*-------------------------------------------------------------------------*/

const CSteppedSurfaceMeshPart::SVertex*
CSteppedSurfaceMeshPart::GetVertices( void ) const
{GUCEF_TRACE;

    return m_vertices.empty() ? GUCEF_NULL : &m_vertices[ 0 ];
}

/*-------------------------------------------------------------------------*/

const UInt32*
CSteppedSurfaceMeshPart::GetIndices( void ) const
{GUCEF_TRACE;

    return m_indices.empty() ? GUCEF_NULL : &m_indices[ 0 ];
}

/*-------------------------------------------------------------------------*/

const Float32*
CSteppedSurfaceMeshPart::GetOldHeights( void ) const
{GUCEF_TRACE;

    return m_oldHeights.empty() ? GUCEF_NULL : &m_oldHeights[ 0 ];
}

/*-------------------------------------------------------------------------*/

CTAxisAlignedBox3D< Float32 >
CSteppedSurfaceMeshPart::GetBounds( void ) const
{GUCEF_TRACE;

    if ( m_vertices.empty() )
        return CTAxisAlignedBox3D< Float32 >();
    Float32 low[ 3 ];
    Float32 high[ 3 ];
    for ( UInt32 a=0; a<3; ++a )
        low[ a ] = high[ a ] = m_vertices[ 0 ].position[ a ];
    for ( size_t n=0; n<m_vertices.size(); ++n )
    {
        for ( UInt32 a=0; a<3; ++a )
        {
            const Float32 value = m_vertices[ n ].position[ a ];
            if ( value < low[ a ] ) low[ a ] = value;
            if ( value > high[ a ] ) high[ a ] = value;
        }
    }
    for ( size_t n=0; n<m_oldHeights.size(); ++n )
    {
        if ( m_oldHeights[ n ] < low[ 1 ] ) low[ 1 ] = m_oldHeights[ n ];
        if ( m_oldHeights[ n ] > high[ 1 ] ) high[ 1 ] = m_oldHeights[ n ];
    }
    return CTAxisAlignedBox3D< Float32 >( MATH::CTPoint3D< Float32 >( low[ 0 ], low[ 1 ], low[ 2 ] ), MATH::CTPoint3D< Float32 >( high[ 0 ], high[ 1 ], high[ 2 ] ) );
}

/*-------------------------------------------------------------------------*/

void
CSteppedSurfaceMeshPart::BeginHidden( void )
{GUCEF_TRACE;

    m_hiddenFirstIndex = (UInt32) m_indices.size();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GEOMETRY */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
