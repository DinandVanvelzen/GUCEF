/*
 *  AssetConverterLib: makes the triangle mesh of the model from polygons with attributes of any scope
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

#include <math.h>
#include <string.h>

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

#ifndef GUCEF_MATH_POINTS_H
#include "gucefMATH_points.h"
#define GUCEF_MATH_POINTS_H
#endif /* GUCEF_MATH_POINTS_H ? */

#ifndef GUCEF_GEOMETRY_POLYGONTRIANGULATION_H
#include "gucefGEOMETRY_PolygonTriangulation.h"
#define GUCEF_GEOMETRY_POLYGONTRIANGULATION_H
#endif /* GUCEF_GEOMETRY_POLYGONTRIANGULATION_H ? */

#include "AssetConverterLib_CPolygonMeshBuilder.h"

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

namespace {

typedef MATH::TFloat32Vector3D TVector;

/** The bits of a number, to compare vertex values exactly */
inline UInt32
BitsOf( Float32 value )
{
    UInt32 bits = 0;
    memcpy( &bits, &value, sizeof( bits ) );
    return bits;
}

}

/*-------------------------------------------------------------------------*/

/** The vertices of one submesh while it is built */
class CPolygonMeshBuilder::CSubMeshState
{
    public:

    CSubMeshState( void ) : subMesh(), vertices(), points() {}

    CAssetSubMesh subMesh;
    GUCEF::map< TUInt32Vector, UInt32 > vertices;
    TUInt32Vector points;
};

/*-------------------------------------------------------------------------*/

CPolygonMeshBuilder::CAttribute::CAttribute( void )
    : m_values()
    , m_indices()
    , m_componentCount( 0 )
    , m_scope( SCOPE_CORNER )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CPolygonMeshBuilder::CAttribute::Set( const TFloatVector& values, UInt32 componentCount, const TUInt32Vector& indices, EScope scope )
{GUCEF_TRACE;

    m_values = values;
    m_indices = indices;
    m_componentCount = componentCount;
    m_scope = scope;
}

/*-------------------------------------------------------------------------*/

bool
CPolygonMeshBuilder::CAttribute::IsSet( void ) const
{GUCEF_TRACE;

    return m_componentCount > 0 && !m_values.empty();
}

/*-------------------------------------------------------------------------*/

UInt32
CPolygonMeshBuilder::CAttribute::GetComponentCount( void ) const
{GUCEF_TRACE;

    return m_componentCount;
}

/*-------------------------------------------------------------------------*/

CPolygonMeshBuilder::EScope
CPolygonMeshBuilder::CAttribute::GetScope( void ) const
{GUCEF_TRACE;

    return m_scope;
}

/*-------------------------------------------------------------------------*/

bool
CPolygonMeshBuilder::CAttribute::Get( UInt32 corner, UInt32 face, UInt32 point, Float32* out ) const
{GUCEF_TRACE;

    if ( !IsSet() )
        return false;
    UInt32 position = 0;
    switch ( m_scope )
    {
        case SCOPE_CONSTANT : position = 0; break;
        case SCOPE_FACE     : position = face; break;
        case SCOPE_POINT    : position = point; break;
        default             : position = corner; break;
    }
    UInt32 value = position;
    if ( !m_indices.empty() )
    {
        // a constant value is held by the first index, or by the value list itself
        if ( position >= m_indices.size() )
            return false;
        value = m_indices[ position ];
    }
    else if ( SCOPE_CONSTANT == m_scope )
    {
        value = 0;
    }
    if ( ( (size_t) value + 1 ) * m_componentCount > m_values.size() )
        return false;
    for ( UInt32 c=0; c<m_componentCount; ++c )
        out[ c ] = m_values[ (size_t) value * m_componentCount + c ];
    return true;
}

/*-------------------------------------------------------------------------*/

CPolygonMeshBuilder::CPolygonMeshBuilder( void )
    : m_positions()
    , m_faceCounts()
    , m_cornerPoints()
    , m_faceMaterials()
    , m_normals()
    , m_colours()
    , m_reverseWinding( false )
    , m_subMeshPoints()
    , m_problems()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPolygonMeshBuilder::~CPolygonMeshBuilder()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CPolygonMeshBuilder::SetPositions( const TFloatVector& positions )
{GUCEF_TRACE;

    m_positions = positions;
}

/*-------------------------------------------------------------------------*/

void
CPolygonMeshBuilder::SetTopology( const TUInt32Vector& faceCounts, const TUInt32Vector& cornerPoints )
{GUCEF_TRACE;

    m_faceCounts = faceCounts;
    m_cornerPoints = cornerPoints;
}

/*-------------------------------------------------------------------------*/

void
CPolygonMeshBuilder::SetFaceMaterials( const TInt32Vector& faceMaterials )
{GUCEF_TRACE;

    m_faceMaterials = faceMaterials;
}

/*-------------------------------------------------------------------------*/

void
CPolygonMeshBuilder::SetNormals( const CAttribute& normals )
{GUCEF_TRACE;

    m_normals = normals;
}

/*-------------------------------------------------------------------------*/

void
CPolygonMeshBuilder::SetUvSet( UInt32 set, const CAttribute& uvs )
{GUCEF_TRACE;

    if ( set < CAssetSubMesh::MaxUvSets )
        m_uvSets[ set ] = uvs;
}

/*-------------------------------------------------------------------------*/

void
CPolygonMeshBuilder::SetColours( const CAttribute& colours )
{GUCEF_TRACE;

    m_colours = colours;
}

/*-------------------------------------------------------------------------*/

void
CPolygonMeshBuilder::SetReverseWinding( bool reverseWinding )
{GUCEF_TRACE;

    m_reverseWinding = reverseWinding;
}

/*-------------------------------------------------------------------------*/

const GUCEF::vector< CPolygonMeshBuilder::TUInt32Vector >&
CPolygonMeshBuilder::GetSubMeshPoints( void ) const
{GUCEF_TRACE;

    return m_subMeshPoints;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CPolygonMeshBuilder::GetProblems( void ) const
{GUCEF_TRACE;

    return m_problems;
}

/*-------------------------------------------------------------------------*/

void
CPolygonMeshBuilder::Triangulate( const TUInt32Vector& corners, const TFloatVector& faceNormal, TUInt32Vector& triangles ) const
{GUCEF_TRACE;

    // 'corners' are indices into the points of the face (the positions are read through them); the triangles are
    // positions in 'corners'
    const UInt32 size = (UInt32) corners.size();
    if ( size < 3 )
        return;
    if ( 3 == size )
    {
        triangles.push_back( 0 ); triangles.push_back( 1 ); triangles.push_back( 2 );
        return;
    }

    GUCEF::vector< TVector > points;
    points.reserve( size );
    for ( UInt32 i=0; i<size; ++i )
        points.push_back( TVector( m_positions[ corners[ i ] * 3 ], m_positions[ corners[ i ] * 3 + 1 ], m_positions[ corners[ i ] * 3 + 2 ] ) );

    TVector unitNormal;
    const TVector rawNormal( faceNormal[ 0 ], faceNormal[ 1 ], faceNormal[ 2 ] );
    if ( !rawNormal.TryNormalize( unitNormal, 1.0e-20f ) )
    {
        for ( UInt32 i=1; i+1<size; ++i )
        {
            triangles.push_back( 0 ); triangles.push_back( i ); triangles.push_back( i + 1 );
        }
        return;
    }

    if ( 4 == size )
    {
        // the diagonal 0-2 unless that cuts the quad against its normal
        const TVector n012 = ( points[ 1 ] - points[ 0 ] ).Cross( points[ 2 ] - points[ 0 ] );
        const TVector n023 = ( points[ 2 ] - points[ 0 ] ).Cross( points[ 3 ] - points[ 0 ] );
        if ( n012.Dot( unitNormal ) > 0.0f && n023.Dot( unitNormal ) > 0.0f )
        {
            triangles.push_back( 0 ); triangles.push_back( 1 ); triangles.push_back( 2 );
            triangles.push_back( 0 ); triangles.push_back( 2 ); triangles.push_back( 3 );
        }
        else
        {
            triangles.push_back( 0 ); triangles.push_back( 1 ); triangles.push_back( 3 );
            triangles.push_back( 1 ); triangles.push_back( 2 ); triangles.push_back( 3 );
        }
        return;
    }

    // ear clipping in the plane of the face, in a basis in which the winding is counter-clockwise
    const TVector axis = fabsf( unitNormal.x ) < 0.9f ? TVector( 1.0f, 0.0f, 0.0f ) : TVector( 0.0f, 1.0f, 0.0f );
    TVector u;
    TVector v;
    if ( !unitNormal.Cross( axis ).TryNormalize( u, 1.0e-20f ) )
        return;
    v = unitNormal.Cross( u );
    GUCEF::vector< MATH::TFloat32Point2D > ring;
    ring.reserve( size );
    for ( UInt32 i=0; i<size; ++i )
        ring.push_back( MATH::TFloat32Point2D( points[ i ].Dot( u ), points[ i ].Dot( v ) ) );
    GEOMETRY::TFloat32PolygonTriangulator triangulator;
    GEOMETRY::TFloat32PolygonTriangulator::TIndexVector indices;
    triangulator.Triangulate( &ring[ 0 ], size, indices );
    if ( indices.empty() )
    {
        for ( UInt32 i=1; i+1<size; ++i )
        {
            triangles.push_back( 0 ); triangles.push_back( i ); triangles.push_back( i + 1 );
        }
        return;
    }
    for ( size_t i=0; i<indices.size(); ++i )
        triangles.push_back( indices[ i ] );
}

/*-------------------------------------------------------------------------*/

bool
CPolygonMeshBuilder::Build( const CORE::CString& name, CAssetMesh& mesh )
{GUCEF_TRACE;

    m_subMeshPoints.clear();
    m_problems.clear();
    mesh = CAssetMesh();
    mesh.name = name;

    const UInt32 pointCount = (UInt32) ( m_positions.size() / 3 );
    const UInt32 faceCount = (UInt32) m_faceCounts.size();

    // the first corner of every face; faces that run past the corner list are dropped
    TUInt32Vector faceStart;
    faceStart.reserve( faceCount );
    UInt32 corner = 0;
    UInt32 usableFaces = 0;
    for ( UInt32 f=0; f<faceCount; ++f )
    {
        faceStart.push_back( corner );
        if ( (UInt64) corner + m_faceCounts[ f ] > m_cornerPoints.size() )
            break;
        corner += m_faceCounts[ f ];
        ++usableFaces;
    }
    if ( usableFaces < faceCount )
        m_problems.push_back( "the face counts need more corners than the mesh has: " + CORE::UInt32ToString( faceCount - usableFaces ) + " faces are left out" );

    // pass 1: the normal of every face (Newell, in the output winding), and the normals of the points
    TFloatVector faceNormals( (size_t) usableFaces * 3, 0.0f );
    TFloatVector pointNormals;
    const bool needsPointNormals = !m_normals.IsSet();
    if ( needsPointNormals )
        pointNormals.assign( (size_t) pointCount * 3, 0.0f );
    GUCEF::vector< bool > faceIsUsable( usableFaces, false );
    UInt32 invalidFaces = 0;
    UInt32 flatFaces = 0;
    for ( UInt32 f=0; f<usableFaces; ++f )
    {
        const UInt32 size = m_faceCounts[ f ];
        bool inRange = size >= 3;
        for ( UInt32 i=0; i<size && inRange; ++i )
            inRange = m_cornerPoints[ faceStart[ f ] + i ] < pointCount;
        if ( !inRange )
        {
            ++invalidFaces;
            continue;
        }
        Float32 nx = 0.0f, ny = 0.0f, nz = 0.0f;
        for ( UInt32 i=0; i<size; ++i )
        {
            const UInt32 a = m_cornerPoints[ faceStart[ f ] + ( m_reverseWinding ? size - 1 - i : i ) ];
            const UInt32 b = m_cornerPoints[ faceStart[ f ] + ( m_reverseWinding ? size - 1 - ( ( i + 1 ) % size ) : ( i + 1 ) % size ) ];
            const Float32* pa = &m_positions[ a * 3 ];
            const Float32* pb = &m_positions[ b * 3 ];
            nx += ( pa[ 1 ] - pb[ 1 ] ) * ( pa[ 2 ] + pb[ 2 ] );
            ny += ( pa[ 2 ] - pb[ 2 ] ) * ( pa[ 0 ] + pb[ 0 ] );
            nz += ( pa[ 0 ] - pb[ 0 ] ) * ( pa[ 1 ] + pb[ 1 ] );
        }
        faceNormals[ (size_t) f * 3 ] = nx;
        faceNormals[ (size_t) f * 3 + 1 ] = ny;
        faceNormals[ (size_t) f * 3 + 2 ] = nz;
        faceIsUsable[ f ] = true;
        if ( nx * nx + ny * ny + nz * nz <= 1.0e-30f )
            ++flatFaces;
        if ( needsPointNormals )
        {
            for ( UInt32 i=0; i<size; ++i )
            {
                const UInt32 p = m_cornerPoints[ faceStart[ f ] + i ];
                pointNormals[ (size_t) p * 3 ] += nx;
                pointNormals[ (size_t) p * 3 + 1 ] += ny;
                pointNormals[ (size_t) p * 3 + 2 ] += nz;
            }
        }
    }
    if ( invalidFaces > 0 )
        m_problems.push_back( CORE::UInt32ToString( invalidFaces ) + " faces have fewer than three corners or a point that does not exist: they are left out" );
    if ( flatFaces > 0 )
        m_problems.push_back( CORE::UInt32ToString( flatFaces ) + " faces have no area: their triangles are kept and have no usable normal of their own" );

    // pass 2: the triangles, per material
    GUCEF::vector< CSubMeshState* > states;
    GUCEF::map< Int32, UInt32 > stateOfMaterial;
    UInt32 attributeMisses = 0;
    UInt32 uvSetsUsed = 0;
    for ( UInt32 s=0; s<CAssetSubMesh::MaxUvSets; ++s )
        if ( m_uvSets[ s ].IsSet() )
            uvSetsUsed = s + 1;

    for ( UInt32 f=0; f<usableFaces; ++f )
    {
        if ( !faceIsUsable[ f ] )
            continue;
        const UInt32 size = m_faceCounts[ f ];
        // the corners of the face in the output winding: positions in the corner list
        TUInt32Vector order;
        order.reserve( size );
        for ( UInt32 i=0; i<size; ++i )
            order.push_back( faceStart[ f ] + ( m_reverseWinding ? size - 1 - i : i ) );
        TUInt32Vector facePoints;
        facePoints.reserve( size );
        for ( UInt32 i=0; i<size; ++i )
            facePoints.push_back( m_cornerPoints[ order[ i ] ] );
        TUInt32Vector triangles;
        Triangulate( facePoints, TFloatVector( &faceNormals[ (size_t) f * 3 ], &faceNormals[ (size_t) f * 3 ] + 3 ), triangles );

        const Int32 material = f < m_faceMaterials.size() ? m_faceMaterials[ f ] : -1;
        GUCEF::map< Int32, UInt32 >::iterator found = stateOfMaterial.find( material );
        UInt32 stateIndex = 0;
        if ( found == stateOfMaterial.end() )
        {
            stateIndex = (UInt32) states.size();
            stateOfMaterial[ material ] = stateIndex;
            states.push_back( GUCEF_NEW CSubMeshState() );
            states.back()->subMesh.m_materialIndex = material;
        }
        else
        {
            stateIndex = (*found).second;
        }
        CSubMeshState& state = *states[ stateIndex ];

        for ( size_t t=0; t<triangles.size(); ++t )
        {
            const UInt32 position = triangles[ t ];
            const UInt32 cornerIndex = order[ position ];
            const UInt32 point = facePoints[ position ];

            // the values of the vertex: normal, texture coordinates, colour
            Float32 normal[ 3 ] = { 0.0f, 0.0f, 0.0f };
            bool hasNormal = false;
            if ( m_normals.IsSet() )
            {
                Float32 raw[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
                if ( m_normals.GetComponentCount() >= 3 && m_normals.Get( cornerIndex, f, point, raw ) )
                {
                    normal[ 0 ] = raw[ 0 ]; normal[ 1 ] = raw[ 1 ]; normal[ 2 ] = raw[ 2 ];
                    hasNormal = true;
                }
                else
                {
                    ++attributeMisses;
                }
            }
            else
            {
                normal[ 0 ] = pointNormals[ (size_t) point * 3 ]; normal[ 1 ] = pointNormals[ (size_t) point * 3 + 1 ]; normal[ 2 ] = pointNormals[ (size_t) point * 3 + 2 ];
                hasNormal = true;
            }
            if ( !hasNormal )
            {
                normal[ 0 ] = faceNormals[ (size_t) f * 3 ]; normal[ 1 ] = faceNormals[ (size_t) f * 3 + 1 ]; normal[ 2 ] = faceNormals[ (size_t) f * 3 + 2 ];
            }
            const Float32 length = sqrtf( normal[ 0 ] * normal[ 0 ] + normal[ 1 ] * normal[ 1 ] + normal[ 2 ] * normal[ 2 ] );
            if ( length > 1.0e-20f )
            {
                normal[ 0 ] /= length; normal[ 1 ] /= length; normal[ 2 ] /= length;
            }
            else
            {
                normal[ 0 ] = 0.0f; normal[ 1 ] = 1.0f; normal[ 2 ] = 0.0f;
            }

            Float32 uv[ CAssetSubMesh::MaxUvSets ][ 2 ];
            for ( UInt32 s=0; s<uvSetsUsed; ++s )
            {
                uv[ s ][ 0 ] = 0.0f; uv[ s ][ 1 ] = 0.0f;
                Float32 raw[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
                if ( m_uvSets[ s ].IsSet() )
                {
                    if ( m_uvSets[ s ].GetComponentCount() >= 2 && m_uvSets[ s ].Get( cornerIndex, f, point, raw ) )
                    {
                        uv[ s ][ 0 ] = raw[ 0 ]; uv[ s ][ 1 ] = raw[ 1 ];
                    }
                    else
                    {
                        ++attributeMisses;
                    }
                }
            }

            Float32 colour[ 4 ] = { 1.0f, 1.0f, 1.0f, 1.0f };
            if ( m_colours.IsSet() )
            {
                Float32 raw[ 4 ] = { 1.0f, 1.0f, 1.0f, 1.0f };
                if ( m_colours.GetComponentCount() >= 3 && m_colours.Get( cornerIndex, f, point, raw ) )
                {
                    colour[ 0 ] = raw[ 0 ]; colour[ 1 ] = raw[ 1 ]; colour[ 2 ] = raw[ 2 ];
                    colour[ 3 ] = m_colours.GetComponentCount() >= 4 ? raw[ 3 ] : 1.0f;
                }
                else
                {
                    ++attributeMisses;
                }
            }

            TUInt32Vector key;
            key.push_back( point );
            for ( UInt32 c=0; c<3; ++c )
                key.push_back( BitsOf( normal[ c ] ) );
            for ( UInt32 s=0; s<uvSetsUsed; ++s )
            {
                key.push_back( BitsOf( uv[ s ][ 0 ] ) );
                key.push_back( BitsOf( uv[ s ][ 1 ] ) );
            }
            if ( m_colours.IsSet() )
                for ( UInt32 c=0; c<4; ++c )
                    key.push_back( BitsOf( colour[ c ] ) );

            UInt32 vertex = 0;
            GUCEF::map< TUInt32Vector, UInt32 >::const_iterator known = state.vertices.find( key );
            if ( known != state.vertices.end() )
            {
                vertex = (*known).second;
            }
            else
            {
                CAssetSubMesh& subMesh = state.subMesh;
                vertex = (UInt32) state.points.size();
                state.vertices[ key ] = vertex;
                state.points.push_back( point );
                subMesh.m_positions.push_back( m_positions[ (size_t) point * 3 ] );
                subMesh.m_positions.push_back( m_positions[ (size_t) point * 3 + 1 ] );
                subMesh.m_positions.push_back( m_positions[ (size_t) point * 3 + 2 ] );
                subMesh.m_normals.push_back( normal[ 0 ] );
                subMesh.m_normals.push_back( normal[ 1 ] );
                subMesh.m_normals.push_back( normal[ 2 ] );
                for ( UInt32 s=0; s<uvSetsUsed; ++s )
                {
                    subMesh.m_uvSets[ s ].push_back( uv[ s ][ 0 ] );
                    subMesh.m_uvSets[ s ].push_back( uv[ s ][ 1 ] );
                }
                if ( m_colours.IsSet() )
                    for ( UInt32 c=0; c<4; ++c )
                        subMesh.m_colours.push_back( colour[ c ] );
            }
            state.subMesh.m_indices.push_back( vertex );
        }
    }
    if ( attributeMisses > 0 )
        m_problems.push_back( CORE::UInt32ToString( attributeMisses ) + " corners have no value in an attribute (normals, texture coordinates or colours): a face normal, zero or white is used for them" );

    bool hasTriangles = false;
    for ( size_t s=0; s<states.size(); ++s )
    {
        if ( !states[ s ]->subMesh.m_indices.empty() )
        {
            mesh.subMeshes.push_back( states[ s ]->subMesh );
            m_subMeshPoints.push_back( states[ s ]->points );
            hasTriangles = true;
        }
        GUCEF_DELETE states[ s ];
    }
    return hasTriangles;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
