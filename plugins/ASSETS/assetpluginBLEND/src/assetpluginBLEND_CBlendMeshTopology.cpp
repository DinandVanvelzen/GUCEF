/*
 *  assetpluginBLEND: The vertices and faces of a Blender mesh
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
//      INCLUDES                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_CTNUMERICTRAITS_H
#include "gucefMATH_CTNumericTraits.h"
#define GUCEF_MATH_CTNUMERICTRAITS_H
#endif /* GUCEF_MATH_CTNUMERICTRAITS_H ? */

#ifndef GUCEF_MATH_SCALARFUNCTIONS_H
#include "gucefMATH_ScalarFunctions.h"
#define GUCEF_MATH_SCALARFUNCTIONS_H
#endif /* GUCEF_MATH_SCALARFUNCTIONS_H ? */

#include "assetpluginBLEND_CBlendMeshTopology.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace BLEND {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

CBlendMeshTopology::CBlendMeshTopology( void )
    : m_positions()
    , m_faceOffsets()
    , m_cornerVerts()
    , m_vertexNormals()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CBlendMeshTopology::Set( const TFloatVector& positions, const TUInt32Vector& faceOffsets, const TUInt32Vector& cornerVerts )
{GUCEF_TRACE;

    m_positions = positions;
    m_faceOffsets = faceOffsets;
    m_cornerVerts = cornerVerts;
    m_vertexNormals.assign( m_positions.size(), 0.0f );

    // the angle of every corner weights the normal of its face at its vertex
    const UInt32 vertexCount = GetVertexCount();
    for ( UInt32 f=0; f<GetFaceCount(); ++f )
    {
        const MATH::TFloat32Vector3D normal = GetFaceNormal( f );
        const UInt32 corners = GetCornerCount( f );
        for ( UInt32 c=0; c<corners; ++c )
        {
            const UInt32 vertex = GetCornerVertex( f, c );
            if ( vertex >= vertexCount )
                continue;
            const MATH::TFloat32Vector3D at = GetPosition( vertex );
            MATH::TFloat32Vector3D before = GetPosition( GetCornerVertex( f, ( c + corners - 1 ) % corners ) ) - at;
            MATH::TFloat32Vector3D after = GetPosition( GetCornerVertex( f, ( c + 1 ) % corners ) ) - at;
            const Float32 lengths = before.GetLength() * after.GetLength();
            if ( !( lengths > 0.0f ) )
                continue;
            const Float32 angle = MATH::CTNumericTraits< Float32 >::Acos( MATH::Clamp( before.Dot( after ) / lengths, -1.0f, 1.0f ) );
            m_vertexNormals[ (size_t) vertex * 3 ] += normal.x * angle;
            m_vertexNormals[ (size_t) vertex * 3 + 1 ] += normal.y * angle;
            m_vertexNormals[ (size_t) vertex * 3 + 2 ] += normal.z * angle;
        }
    }
    for ( UInt32 v=0; v<vertexCount; ++v )
    {
        const MATH::TFloat32Vector3D sum( m_vertexNormals[ (size_t) v * 3 ], m_vertexNormals[ (size_t) v * 3 + 1 ], m_vertexNormals[ (size_t) v * 3 + 2 ] );
        const Float32 length = sum.GetLength();
        if ( length > 0.0f )
        {
            m_vertexNormals[ (size_t) v * 3 ] = sum.x / length;
            m_vertexNormals[ (size_t) v * 3 + 1 ] = sum.y / length;
            m_vertexNormals[ (size_t) v * 3 + 2 ] = sum.z / length;
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CBlendMeshTopology::IsEmpty( void ) const
{GUCEF_TRACE;

    return m_positions.empty();
}

/*-------------------------------------------------------------------------*/

UInt32
CBlendMeshTopology::GetVertexCount( void ) const
{GUCEF_TRACE;

    return (UInt32) ( m_positions.size() / 3 );
}

/*-------------------------------------------------------------------------*/

UInt32
CBlendMeshTopology::GetFaceCount( void ) const
{GUCEF_TRACE;

    return m_faceOffsets.empty() ? 0 : (UInt32) m_faceOffsets.size() - 1;
}

/*-------------------------------------------------------------------------*/

MATH::TFloat32Vector3D
CBlendMeshTopology::GetPosition( UInt32 vertex ) const
{GUCEF_TRACE;

    if ( vertex >= GetVertexCount() )
        return MATH::TFloat32Vector3D();
    return MATH::TFloat32Vector3D( m_positions[ (size_t) vertex * 3 ], m_positions[ (size_t) vertex * 3 + 1 ], m_positions[ (size_t) vertex * 3 + 2 ] );
}

/*-------------------------------------------------------------------------*/

MATH::TFloat32Vector3D
CBlendMeshTopology::GetVertexNormal( UInt32 vertex ) const
{GUCEF_TRACE;

    if ( vertex >= GetVertexCount() )
        return MATH::TFloat32Vector3D();
    return MATH::TFloat32Vector3D( m_vertexNormals[ (size_t) vertex * 3 ], m_vertexNormals[ (size_t) vertex * 3 + 1 ], m_vertexNormals[ (size_t) vertex * 3 + 2 ] );
}

/*-------------------------------------------------------------------------*/

UInt32
CBlendMeshTopology::GetCornerCount( UInt32 face ) const
{GUCEF_TRACE;

    return face < GetFaceCount() ? m_faceOffsets[ face + 1 ] - m_faceOffsets[ face ] : 0;
}

/*-------------------------------------------------------------------------*/

UInt32
CBlendMeshTopology::GetCornerVertex( UInt32 face, UInt32 corner ) const
{GUCEF_TRACE;

    return corner < GetCornerCount( face ) ? m_cornerVerts[ m_faceOffsets[ face ] + corner ] : 0;
}

/*-------------------------------------------------------------------------*/

MATH::TFloat32Vector3D
CBlendMeshTopology::GetFaceNormal( UInt32 face ) const
{GUCEF_TRACE;

    const UInt32 corners = GetCornerCount( face );
    MATH::TFloat32Vector3D sum;
    for ( UInt32 c=0; c<corners; ++c )
    {
        const MATH::TFloat32Vector3D a = GetPosition( GetCornerVertex( face, c ) );
        const MATH::TFloat32Vector3D b = GetPosition( GetCornerVertex( face, ( c + 1 ) % corners ) );
        sum.x += ( a.y - b.y ) * ( a.z + b.z );
        sum.y += ( a.z - b.z ) * ( a.x + b.x );
        sum.z += ( a.x - b.x ) * ( a.y + b.y );
    }
    const Float32 length = sum.GetLength();
    return length > 0.0f ? MATH::TFloat32Vector3D( sum.x / length, sum.y / length, sum.z / length ) : MATH::TFloat32Vector3D();
}

/*-------------------------------------------------------------------------*/

MATH::TFloat32Vector3D
CBlendMeshTopology::GetFaceCenter( UInt32 face ) const
{GUCEF_TRACE;

    const UInt32 corners = GetCornerCount( face );
    MATH::TFloat32Vector3D sum;
    for ( UInt32 c=0; c<corners; ++c )
        sum = sum + GetPosition( GetCornerVertex( face, c ) );
    return corners > 0 ? MATH::TFloat32Vector3D( sum.x / (Float32) corners, sum.y / (Float32) corners, sum.z / (Float32) corners ) : sum;
}

/*-------------------------------------------------------------------------*/

Float32
CBlendMeshTopology::GetFaceArea( UInt32 face ) const
{GUCEF_TRACE;

    // the length of the vector area: the sum of the cross products of the corners about the first
    const UInt32 corners = GetCornerCount( face );
    if ( corners < 3 )
        return 0.0f;
    const MATH::TFloat32Vector3D origin = GetPosition( GetCornerVertex( face, 0 ) );
    MATH::TFloat32Vector3D sum;
    for ( UInt32 c=1; c+1<corners; ++c )
        sum = sum + ( GetPosition( GetCornerVertex( face, c ) ) - origin ).Cross( GetPosition( GetCornerVertex( face, c + 1 ) ) - origin );
    return 0.5f * sum.GetLength();
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace BLEND */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
