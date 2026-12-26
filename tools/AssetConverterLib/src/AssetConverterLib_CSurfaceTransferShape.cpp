/*
 *  AssetConverterLib: the triangles of a mesh for the rays of a surface transfer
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_GEOMETRY_SGEORAYHIT_H
#include "gucefGEOMETRY_SGeoRayHit.h"
#define GUCEF_GEOMETRY_SGEORAYHIT_H
#endif /* GUCEF_GEOMETRY_SGEORAYHIT_H ? */

#ifndef ASSETCONVERTERLIB_CASSETMESH_H
#include "AssetConverterLib_CAssetMesh.h"
#define ASSETCONVERTERLIB_CASSETMESH_H
#endif /* ASSETCONVERTERLIB_CASSETMESH_H ? */

#include "AssetConverterLib_CSurfaceTransferShape.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSurfaceTransferShape::COrigin::COrigin( UInt32 theSubMesh, UInt32 theTriangle )
    : subMesh( theSubMesh )
    , triangle( theTriangle )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSurfaceTransferShape::CSurfaceTransferShape( void )
    : m_mesh()
    , m_bvh()
    , m_origins()
    , m_largestSide( 0.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSurfaceTransferShape::~CSurfaceTransferShape()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CSurfaceTransferShape::Clear( void )
{GUCEF_TRACE;

    m_bvh.Clear();
    m_mesh.Clear();
    m_origins.clear();
    m_largestSide = 0.0f;
}

/*-------------------------------------------------------------------------*/

bool
CSurfaceTransferShape::Build( const CAssetMesh& mesh, const TBoolVector& isWanted, CORE::CString& problem )
{GUCEF_TRACE;

    Clear();
    Float32 low[ 3 ] = { 0.0f, 0.0f, 0.0f };
    Float32 high[ 3 ] = { 0.0f, 0.0f, 0.0f };
    for ( UInt32 s=0; s<(UInt32) mesh.subMeshes.size(); ++s )
    {
        if ( !isWanted.empty() && ( s >= isWanted.size() || !isWanted[ s ] ) )
            continue;
        const CAssetSubMesh& subMesh = mesh.subMeshes[ s ];
        const UInt32 vertexCount = (UInt32) ( subMesh.m_positions.size() / 3 );
        const UInt32 triangleCount = (UInt32) ( subMesh.m_indices.size() / 3 );
        const UInt32 first = m_mesh.GetVertexCount();
        m_mesh.Reserve( first + vertexCount, GetTriangleCount() + triangleCount );
        for ( UInt32 v=0; v<vertexCount; ++v )
            m_mesh.AddVertex( TMesh::TPoint( subMesh.m_positions[ (size_t) v*3 ], subMesh.m_positions[ (size_t) v*3+1 ], subMesh.m_positions[ (size_t) v*3+2 ] ) );
        for ( UInt32 t=0; t<triangleCount; ++t )
        {
            const UInt32* const corners = &subMesh.m_indices[ (size_t) t * 3 ];
            if ( corners[ 0 ] >= vertexCount || corners[ 1 ] >= vertexCount || corners[ 2 ] >= vertexCount )
                continue;
            for ( UInt32 c=0; c<3; ++c )
            {
                const Float32* const p = &subMesh.m_positions[ (size_t) corners[ c ] * 3 ];
                if ( !TVector3( p[ 0 ], p[ 1 ], p[ 2 ] ).IsFinite() )
                {
                    problem = "submesh " + CORE::UInt32ToString( s ) + " has a position that is no number";
                    Clear();
                    return false;
                }
                const bool isFirst = m_origins.empty() && 0 == c;
                for ( UInt32 axis=0; axis<3; ++axis )
                {
                    if ( isFirst || p[ axis ] < low[ axis ] )
                        low[ axis ] = p[ axis ];
                    if ( isFirst || p[ axis ] > high[ axis ] )
                        high[ axis ] = p[ axis ];
                }
            }
            m_mesh.AddTriangle( first + corners[ 0 ], first + corners[ 1 ], first + corners[ 2 ] );
            m_origins.push_back( COrigin( s, t ) );
        }
    }
    if ( m_origins.empty() || !m_bvh.Build( m_mesh ) )
    {
        problem = "the mesh has no triangles";
        Clear();
        return false;
    }
    for ( UInt32 axis=0; axis<3; ++axis )
        if ( high[ axis ] - low[ axis ] > m_largestSide )
            m_largestSide = high[ axis ] - low[ axis ];
    return true;
}

/*-------------------------------------------------------------------------*/

CSurfaceTransferShape::TVector3
CSurfaceTransferShape::GetCorner( UInt32 triangle, UInt32 corner ) const
{GUCEF_TRACE;

    const TMesh::TPoint& p = m_mesh.vertices[ m_mesh.indices[ (size_t) triangle * 3 + corner ] ];
    return TVector3( p.x, p.y, p.z );
}

/*-------------------------------------------------------------------------*/

CSurfaceTransferShape::TVector3
CSurfaceTransferShape::GetPoint( UInt32 triangle, Float32 u, Float32 v ) const
{GUCEF_TRACE;

    return GetCorner( triangle, 0 ) * ( 1.0f - u - v ) + GetCorner( triangle, 1 ) * u + GetCorner( triangle, 2 ) * v;
}

/*-------------------------------------------------------------------------*/

void
CSurfaceTransferShape::GetWeights( UInt32 triangle, const TVector3& point, Float32& u, Float32& v ) const
{GUCEF_TRACE;

    const TVector3 origin = GetCorner( triangle, 0 );
    const TVector3 e1 = GetCorner( triangle, 1 ) - origin, e2 = GetCorner( triangle, 2 ) - origin, p = point - origin;
    const Float32 a = e1.Dot( e1 ), b = e1.Dot( e2 ), c = e2.Dot( e2 ), d = p.Dot( e1 ), e = p.Dot( e2 );
    const Float32 area = a * c - b * b;
    u = v = 0.0f;
    if ( !( area > 0.0f ) )
        return;
    u = ( c * d - b * e ) / area;
    v = ( a * e - b * d ) / area;
    u = u > 0.0f ? ( u < 1.0f ? u : 1.0f ) : 0.0f;
    v = v > 0.0f ? ( v < 1.0f - u ? v : 1.0f - u ) : 0.0f;
}

/*-------------------------------------------------------------------------*/

bool
CSurfaceTransferShape::RayCast( const TVector3& from, const TVector3& direction, Float32 length, TBvh::TRayHit& hit ) const
{GUCEF_TRACE;

    if ( !( length > 0.0f ) )
        return false;
    return m_bvh.RayCast( TBvh::TRay( TMesh::TPoint( from.x, from.y, from.z ), TBvh::TRay::TDirection::FromNormalized( direction ) ), length, hit ) && hit.featureIndex >= 0;
}

/*-------------------------------------------------------------------------*/

bool
CSurfaceTransferShape::RayTest( const TVector3& from, const TVector3& direction, Float32 length ) const
{GUCEF_TRACE;

    return length > 0.0f && m_bvh.RayTest( TBvh::TRay( TMesh::TPoint( from.x, from.y, from.z ), TBvh::TRay::TDirection::FromNormalized( direction ) ), length );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
