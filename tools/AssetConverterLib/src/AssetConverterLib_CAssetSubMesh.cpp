/*
 *  AssetConverterLib: a submesh of the intermediate model: vertex streams, indices and morph targets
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

#include "AssetConverterLib_CAssetSubMesh.h"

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

CAssetSubMesh::CAssetSubMesh( void )
    : m_positions()
    , m_normals()
    , m_tangents()
    , m_colours()
    , m_masks()
    , m_joints()
    , m_weights()
    , m_influencesPerVertex( 0 )
    , m_indices()
    , m_materialIndex( -1 )
    , m_morphTargets()
    , m_coloursAreBaseColour( false )
    , m_hiddenBy( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt32
CAssetSubMesh::GetVertexCount( void ) const
{GUCEF_TRACE;

    return (UInt32) ( m_positions.size() / 3 );
}

/*-------------------------------------------------------------------------*/

UInt32
CAssetSubMesh::GetTriangleCount( void ) const
{GUCEF_TRACE;

    return (UInt32) ( m_indices.size() / 3 );
}

/*-------------------------------------------------------------------------*/

UInt32
CAssetSubMesh::GetUvSetCount( void ) const
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( UInt32 i=0; i<MaxUvSets; ++i )
        if ( !m_uvSets[ i ].empty() )
            count = i+1;
    return count;
}

/*-------------------------------------------------------------------------*/

bool
CAssetSubMesh::HasNormals( void ) const
{GUCEF_TRACE;

    return !m_normals.empty() && m_normals.size() == m_positions.size();
}

/*-------------------------------------------------------------------------*/

bool
CAssetSubMesh::HasTangents( void ) const
{GUCEF_TRACE;

    return !m_tangents.empty() && m_tangents.size() / 4 == m_positions.size() / 3;
}

/*-------------------------------------------------------------------------*/

bool
CAssetSubMesh::HasBaseColourTint( void ) const
{GUCEF_TRACE;

    if ( !m_coloursAreBaseColour )
        return false;
    for ( size_t c=0; c<m_colours.size(); ++c )
        if ( m_colours[ c ] < 1.0f )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CAssetSubMesh::IsSkinned( void ) const
{GUCEF_TRACE;

    return m_influencesPerVertex > 0 && !m_joints.empty();
}

/*-------------------------------------------------------------------------*/

UInt32
CAssetSubMesh::GetUsedJointCount( void ) const
{GUCEF_TRACE;

    GUCEF::set< UInt32 > used;
    for ( size_t i=0; i<m_joints.size() && i<m_weights.size(); ++i )
        if ( m_weights[ i ] > 0.0f )
            used.insert( m_joints[ i ] );
    return (UInt32) used.size();
}

/*-------------------------------------------------------------------------*/

void
CAssetSubMesh::ReverseWinding( void )
{GUCEF_TRACE;

    for ( size_t i=0; i+2<m_indices.size(); i+=3 )
    {
        const UInt32 swap = m_indices[ i+1 ];
        m_indices[ i+1 ] = m_indices[ i+2 ];
        m_indices[ i+2 ] = swap;
    }
}

/*-------------------------------------------------------------------------*/

/** Multiplies the vectors of a stream of 'stride' values each with the upper three rows of a matrix (its translation when 'isPoint'); at unit length when 'isUnit' */
static void
TransformStream( const MATH::TFloat32Matrix4D& matrix, GUCEF::vector< Float32 >& stream, UInt32 stride, bool isPoint, bool isUnit )
{GUCEF_TRACE;

    for ( size_t v=0; v+2<stream.size(); v+=stride )
    {
        const Float32 x = stream[ v ], y = stream[ v + 1 ], z = stream[ v + 2 ];
        Float32 moved[ 3 ];
        for ( UInt32 r=0; r<3; ++r )
            moved[ r ] = ( ( matrix( r, 0 ) * x + matrix( r, 1 ) * y ) + matrix( r, 2 ) * z ) + ( isPoint ? matrix( r, 3 ) : 0.0f );
        const Float32 length = isUnit ? sqrtf( ( moved[ 0 ] * moved[ 0 ] + moved[ 1 ] * moved[ 1 ] ) + moved[ 2 ] * moved[ 2 ] ) : 1.0f;
        for ( UInt32 r=0; r<3; ++r )
            stream[ v + r ] = length > 0.0f ? moved[ r ] / length : moved[ r ];
    }
}

/*-------------------------------------------------------------------------*/

void
CAssetSubMesh::Transform( const MATH::TFloat32Matrix4D& matrix )
{GUCEF_TRACE;

    // the normals go with the transposed inverse: the cofactors with the sign of the determinant
    MATH::TFloat32Matrix4D normalMatrix = matrix;
    Float32 determinant = 0.0f;
    for ( UInt32 r=0; r<3; ++r )
        for ( UInt32 c=0; c<3; ++c )
        {
            const UInt32 r1 = ( r + 1 ) % 3, r2 = ( r + 2 ) % 3, c1 = ( c + 1 ) % 3, c2 = ( c + 2 ) % 3;
            normalMatrix( r, c ) = matrix( r1, c1 ) * matrix( r2, c2 ) - matrix( r1, c2 ) * matrix( r2, c1 );
            if ( 0 == r )
                determinant += matrix( r, c ) * normalMatrix( r, c );
        }
    const bool isMirrored = determinant < 0.0f;
    // the deltas of the normals keep their size next to a normal of unit length: the scale of the matrix goes out
    const Float32 scale = 0.0f != determinant ? powf( fabsf( determinant ), -2.0f / 3.0f ) * ( isMirrored ? -1.0f : 1.0f ) : 1.0f;
    for ( UInt32 r=0; r<3; ++r )
        for ( UInt32 c=0; c<3; ++c )
            normalMatrix( r, c ) *= scale;

    TransformStream( matrix, m_positions, 3, true, false );
    TransformStream( normalMatrix, m_normals, 3, false, true );
    TransformStream( matrix, m_tangents, 4, false, true );
    for ( size_t m=0; m<m_morphTargets.size(); ++m )
    {
        TransformStream( matrix, m_morphTargets[ m ].positionDeltas, 3, false, false );
        TransformStream( normalMatrix, m_morphTargets[ m ].normalDeltas, 3, false, false );
        TransformStream( matrix, m_morphTargets[ m ].tangentDeltas, 3, false, false );
    }
    if ( isMirrored )
    {
        for ( size_t v=3; v<m_tangents.size(); v+=4 )
            m_tangents[ v ] = -m_tangents[ v ];
        ReverseWinding();
    }
}

/*-------------------------------------------------------------------------*/

/** Whether two streams of a vertex have the same number of values, or are both not there */
static bool
IsSameWidth( const CAssetSubMesh::TFloatVector& a, UInt32 verticesOfA, const CAssetSubMesh::TFloatVector& b, UInt32 verticesOfB )
{GUCEF_TRACE;

    return a.size() % verticesOfA == 0 && b.size() % verticesOfB == 0 && a.size() / verticesOfA == b.size() / verticesOfB;
}

/*-------------------------------------------------------------------------*/

bool
CAssetSubMesh::Append( const CAssetSubMesh& other )
{GUCEF_TRACE;

    const UInt32 vertices = GetVertexCount();
    const UInt32 added = other.GetVertexCount();
    if ( this == &other || m_materialIndex != other.m_materialIndex || m_coloursAreBaseColour != other.m_coloursAreBaseColour || m_hiddenBy != other.m_hiddenBy ||
         m_influencesPerVertex != other.m_influencesPerVertex || !m_morphTargets.empty() || !other.m_morphTargets.empty() || 0 == vertices || 0 == added )
        return false;
    bool isSame = IsSameWidth( m_normals, vertices, other.m_normals, added ) && IsSameWidth( m_tangents, vertices, other.m_tangents, added ) &&
                  IsSameWidth( m_colours, vertices, other.m_colours, added ) && IsSameWidth( m_masks, vertices, other.m_masks, added ) &&
                  m_joints.size() == (size_t) vertices * m_influencesPerVertex && other.m_joints.size() == (size_t) added * m_influencesPerVertex &&
                  m_weights.size() == m_joints.size() && other.m_weights.size() == other.m_joints.size();
    for ( UInt32 u=0; u<MaxUvSets; ++u )
        isSame = isSame && IsSameWidth( m_uvSets[ u ], vertices, other.m_uvSets[ u ], added );
    if ( !isSame )
        return false;

    m_positions.insert( m_positions.end(), other.m_positions.begin(), other.m_positions.end() );
    m_normals.insert( m_normals.end(), other.m_normals.begin(), other.m_normals.end() );
    m_tangents.insert( m_tangents.end(), other.m_tangents.begin(), other.m_tangents.end() );
    for ( UInt32 u=0; u<MaxUvSets; ++u )
        m_uvSets[ u ].insert( m_uvSets[ u ].end(), other.m_uvSets[ u ].begin(), other.m_uvSets[ u ].end() );
    m_colours.insert( m_colours.end(), other.m_colours.begin(), other.m_colours.end() );
    m_masks.insert( m_masks.end(), other.m_masks.begin(), other.m_masks.end() );
    m_joints.insert( m_joints.end(), other.m_joints.begin(), other.m_joints.end() );
    m_weights.insert( m_weights.end(), other.m_weights.begin(), other.m_weights.end() );
    m_indices.reserve( m_indices.size() + other.m_indices.size() );
    for ( size_t i=0; i<other.m_indices.size(); ++i )
        m_indices.push_back( vertices + other.m_indices[ i ] );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAssetSubMesh::Clip( const Float32 low[ 3 ], const Float32 high[ 3 ] )
{GUCEF_TRACE;

    m_joints.clear();
    m_weights.clear();
    m_influencesPerVertex = 0;
    m_morphTargets.clear();
    const UInt32 vertices = GetVertexCount();
    if ( 0 == vertices )
        return;

    // the streams of the vertices, with what one vertex has of each
    TFloatVector* streams[ 5 + MaxUvSets ] = { &m_positions, &m_normals, &m_tangents, &m_colours, &m_masks };
    size_t widths[ 5 + MaxUvSets ];
    size_t width = 0;
    for ( UInt32 s=0; s<5+MaxUvSets; ++s )
    {
        if ( s >= 5 )
            streams[ s ] = &m_uvSets[ s-5 ];
        widths[ s ] = streams[ s ]->size() / vertices;
        width += widths[ s ];
    }

    TFloatVector corners( vertices * width );
    for ( UInt32 v=0; v<vertices; ++v )
    {
        size_t at = v * width;
        for ( UInt32 s=0; s<5+MaxUvSets; ++s )
            for ( size_t c=0; c<widths[ s ]; ++c )
                corners[ at++ ] = ( *streams[ s ] )[ v * widths[ s ] + c ];
    }

    // a corner that a cut makes is known by the plane and the ends of the edge: both triangles of the edge get the same
    TUInt32Vector newIndices;
    TUInt32Vector polygon;
    TUInt32Vector rest;
    typedef GUCEF::map< UInt32, UInt32 > TCornerMap;
    typedef GUCEF::map< UInt32, TCornerMap > TEdgeMap;
    TEdgeMap cuts[ 6 ];
    for ( size_t t=0; t+2<m_indices.size(); t+=3 )
    {
        if ( m_indices[ t ] >= vertices || m_indices[ t+1 ] >= vertices || m_indices[ t+2 ] >= vertices )
            continue;
        polygon.assign( m_indices.begin() + t, m_indices.begin() + t + 3 );
        for ( UInt32 p=0; p<6 && !polygon.empty(); ++p )
        {
            const UInt32 axis = p / 2;
            const Float32 side = 0 == p % 2 ? 1.0f : -1.0f;
            const Float32 border = 0 == p % 2 ? low[ axis ] : high[ axis ];
            rest.clear();
            for ( size_t i=0; i<polygon.size(); ++i )
            {
                const UInt32 a = polygon[ i ];
                const UInt32 b = polygon[ ( i + 1 ) % polygon.size() ];
                const Float32 before = side * ( corners[ a * width + axis ] - border );
                const Float32 after = side * ( corners[ b * width + axis ] - border );
                if ( before >= 0.0f )
                    rest.push_back( a );
                if ( !( before > 0.0f && after < 0.0f ) && !( before < 0.0f && after > 0.0f ) )
                    continue;
                TCornerMap& ofEdge = cuts[ p ][ a < b ? a : b ];
                const UInt32 otherEnd = a < b ? b : a;
                TCornerMap::const_iterator made = ofEdge.find( otherEnd );
                if ( made == ofEdge.end() )
                {
                    const UInt32 corner = (UInt32) ( corners.size() / width );
                    const Float32 share = before / ( before - after );
                    corners.resize( corners.size() + width );
                    for ( size_t c=0; c<width; ++c )
                        corners[ corner * width + c ] = corners[ a * width + c ] + share * ( corners[ b * width + c ] - corners[ a * width + c ] );
                    corners[ corner * width + axis ] = border;
                    made = ofEdge.insert( TCornerMap::value_type( otherEnd, corner ) ).first;
                }
                rest.push_back( (*made).second );
            }
            polygon.swap( rest );
        }
        for ( size_t i=2; i<polygon.size(); ++i )
        {
            newIndices.push_back( polygon[ 0 ] );
            newIndices.push_back( polygon[ i-1 ] );
            newIndices.push_back( polygon[ i ] );
        }
    }

    for ( UInt32 s=0; s<5+MaxUvSets; ++s )
        streams[ s ]->clear();
    m_indices.clear();
    const UInt32 unused = (UInt32) -1;
    TUInt32Vector numbers( corners.size() / width, unused );
    UInt32 count = 0;
    for ( size_t i=0; i<newIndices.size(); ++i )
    {
        const UInt32 corner = newIndices[ i ];
        if ( unused == numbers[ corner ] )
        {
            numbers[ corner ] = count++;
            size_t at = corner * width;
            for ( UInt32 s=0; s<5+MaxUvSets; ++s )
                for ( size_t c=0; c<widths[ s ]; ++c )
                    streams[ s ]->push_back( corners[ at++ ] );
        }
        m_indices.push_back( numbers[ corner ] );
    }

    // the blend of two directions is shorter than they are
    for ( size_t n=0; n+2<m_normals.size(); n+=3 )
    {
        const Float32 length = sqrtf( m_normals[ n ] * m_normals[ n ] + m_normals[ n+1 ] * m_normals[ n+1 ] + m_normals[ n+2 ] * m_normals[ n+2 ] );
        for ( UInt32 c=0; c<3 && length > 0.0f; ++c )
            m_normals[ n+c ] /= length;
    }
    for ( size_t n=0; n+3<m_tangents.size(); n+=4 )
    {
        const Float32 length = sqrtf( m_tangents[ n ] * m_tangents[ n ] + m_tangents[ n+1 ] * m_tangents[ n+1 ] + m_tangents[ n+2 ] * m_tangents[ n+2 ] );
        for ( UInt32 c=0; c<3 && length > 0.0f; ++c )
            m_tangents[ n+c ] /= length;
        m_tangents[ n+3 ] = m_tangents[ n+3 ] < 0.0f ? -1.0f : 1.0f;
    }
}

/*-------------------------------------------------------------------------*/

/** Appends the values of one vertex of a stream with 'width' values per vertex, when the stream is there */
static void
CopyVertex( const CAssetSubMesh::TFloatVector& source, CAssetSubMesh::TFloatVector& target, UInt32 vertex, UInt32 width, UInt32 vertexCount )
{GUCEF_TRACE;

    if ( 0 == width || source.size() != (size_t) vertexCount * width )
        return;
    for ( UInt32 c=0; c<width; ++c )
        target.push_back( source[ (size_t) vertex * width + c ] );
}

/*-------------------------------------------------------------------------*/

void
CAssetSubMesh::ExtractTriangles( const TUInt32Vector& triangles, CAssetSubMesh& out ) const
{GUCEF_TRACE;

    out = CAssetSubMesh();
    out.m_materialIndex = m_materialIndex;
    out.m_coloursAreBaseColour = m_coloursAreBaseColour;
    out.m_hiddenBy = m_hiddenBy;
    out.m_influencesPerVertex = m_influencesPerVertex;
    const UInt32 vertexCount = GetVertexCount();
    const UInt32 colourWidth = 0 == vertexCount ? 0 : (UInt32) ( m_colours.size() / vertexCount );
    const UInt32 influences = m_influencesPerVertex;
    for ( size_t t=0; t<m_morphTargets.size(); ++t )
    {
        CAssetMorphTarget target;
        target.name = m_morphTargets[ t ].name;
        target.defaultWeight = m_morphTargets[ t ].defaultWeight;
        out.m_morphTargets.push_back( target );
    }

    GUCEF::map< UInt32, UInt32 > newIndex;
    for ( size_t i=0; i<triangles.size(); ++i )
    {
        const size_t first = (size_t) triangles[ i ] * 3;
        if ( first + 2 >= m_indices.size() )
            continue;
        for ( UInt32 c=0; c<3; ++c )
        {
            const UInt32 vertex = m_indices[ first + c ];
            GUCEF::map< UInt32, UInt32 >::iterator found = newIndex.find( vertex );
            if ( found != newIndex.end() )
            {
                out.m_indices.push_back( (*found).second );
                continue;
            }
            const UInt32 index = out.GetVertexCount();
            newIndex[ vertex ] = index;
            out.m_indices.push_back( index );
            CopyVertex( m_positions, out.m_positions, vertex, 3, vertexCount );
            CopyVertex( m_normals, out.m_normals, vertex, 3, vertexCount );
            CopyVertex( m_tangents, out.m_tangents, vertex, 4, vertexCount );
            for ( UInt32 u=0; u<MaxUvSets; ++u )
                CopyVertex( m_uvSets[ u ], out.m_uvSets[ u ], vertex, 2, vertexCount );
            CopyVertex( m_colours, out.m_colours, vertex, colourWidth, vertexCount );
            CopyVertex( m_masks, out.m_masks, vertex, 4, vertexCount );
            if ( influences > 0 && m_joints.size() == (size_t) vertexCount * influences && m_weights.size() == (size_t) vertexCount * influences )
            {
                for ( UInt32 k=0; k<influences; ++k )
                {
                    out.m_joints.push_back( m_joints[ (size_t) vertex * influences + k ] );
                    out.m_weights.push_back( m_weights[ (size_t) vertex * influences + k ] );
                }
            }
            for ( size_t t=0; t<m_morphTargets.size(); ++t )
            {
                CopyVertex( m_morphTargets[ t ].positionDeltas, out.m_morphTargets[ t ].positionDeltas, vertex, 3, vertexCount );
                CopyVertex( m_morphTargets[ t ].normalDeltas, out.m_morphTargets[ t ].normalDeltas, vertex, 3, vertexCount );
                CopyVertex( m_morphTargets[ t ].tangentDeltas, out.m_morphTargets[ t ].tangentDeltas, vertex, 3, vertexCount );
            }
        }
    }
    if ( out.m_joints.empty() )
        out.m_influencesPerVertex = 0;
}

/*-------------------------------------------------------------------------*/

void
CAssetSubMesh::GenerateFlatNormals( void )
{GUCEF_TRACE;

    const UInt32 vertexCount = GetVertexCount();
    if ( 0 == vertexCount || m_indices.size() < 3 )
        return;
    for ( size_t i=0; i<m_indices.size(); ++i )
        if ( m_indices[ i ] >= vertexCount )
            return;

    const CAssetSubMesh source( *this );
    const UInt32 colourWidth = (UInt32) ( source.m_colours.size() / vertexCount );
    const UInt32 influences = source.m_influencesPerVertex;
    const bool skinned = influences > 0 && source.m_joints.size() == (size_t) vertexCount * influences &&
                         source.m_weights.size() == (size_t) vertexCount * influences;
    m_positions.clear();
    m_normals.clear();
    m_tangents.clear();
    for ( UInt32 u=0; u<MaxUvSets; ++u )
        m_uvSets[ u ].clear();
    m_colours.clear();
    m_masks.clear();
    m_joints.clear();
    m_weights.clear();
    m_indices.clear();
    for ( size_t t=0; t<m_morphTargets.size(); ++t )
    {
        m_morphTargets[ t ].positionDeltas.clear();
        m_morphTargets[ t ].normalDeltas.clear();
        m_morphTargets[ t ].tangentDeltas.clear();
    }

    // the vertices made of a vertex of the source, one per normal
    GUCEF::map< UInt32, TUInt32Vector > made;
    const size_t cornerCount = ( source.m_indices.size() / 3 ) * 3;
    for ( size_t i=0; i<cornerCount; i+=3 )
    {
        const Float32* a = &source.m_positions[ (size_t) source.m_indices[ i ] * 3 ];
        const Float32* b = &source.m_positions[ (size_t) source.m_indices[ i+1 ] * 3 ];
        const Float32* c = &source.m_positions[ (size_t) source.m_indices[ i+2 ] * 3 ];
        const Float64 ab[ 3 ] = { b[ 0 ] - a[ 0 ], b[ 1 ] - a[ 1 ], b[ 2 ] - a[ 2 ] };
        const Float64 ac[ 3 ] = { c[ 0 ] - a[ 0 ], c[ 1 ] - a[ 1 ], c[ 2 ] - a[ 2 ] };
        const Float64 n[ 3 ] = { ab[ 1 ] * ac[ 2 ] - ab[ 2 ] * ac[ 1 ], ab[ 2 ] * ac[ 0 ] - ab[ 0 ] * ac[ 2 ], ab[ 0 ] * ac[ 1 ] - ab[ 1 ] * ac[ 0 ] };
        const Float64 length = sqrt( n[ 0 ] * n[ 0 ] + n[ 1 ] * n[ 1 ] + n[ 2 ] * n[ 2 ] );
        // a triangle without an area has no face to take a normal from
        const Float32 normal[ 3 ] = { length > 0.0 ? (Float32) ( n[ 0 ] / length ) : 0.0f ,
                                      length > 0.0 ? (Float32) ( n[ 1 ] / length ) : 0.0f ,
                                      length > 0.0 ? (Float32) ( n[ 2 ] / length ) : 1.0f };
        for ( UInt32 corner=0; corner<3; ++corner )
        {
            const UInt32 vertex = source.m_indices[ i + corner ];
            TUInt32Vector& candidates = made[ vertex ];
            UInt32 index = GetVertexCount();
            for ( size_t k=0; k<candidates.size(); ++k )
            {
                const Float32* other = &m_normals[ (size_t) candidates[ k ] * 3 ];
                if ( other[ 0 ] * normal[ 0 ] + other[ 1 ] * normal[ 1 ] + other[ 2 ] * normal[ 2 ] > 0.99999f )
                {
                    index = candidates[ k ];
                    break;
                }
            }
            m_indices.push_back( index );
            if ( index < GetVertexCount() )
                continue;
            candidates.push_back( index );
            CopyVertex( source.m_positions, m_positions, vertex, 3, vertexCount );
            m_normals.push_back( normal[ 0 ] );
            m_normals.push_back( normal[ 1 ] );
            m_normals.push_back( normal[ 2 ] );
            for ( UInt32 u=0; u<MaxUvSets; ++u )
                CopyVertex( source.m_uvSets[ u ], m_uvSets[ u ], vertex, 2, vertexCount );
            CopyVertex( source.m_colours, m_colours, vertex, colourWidth, vertexCount );
            CopyVertex( source.m_masks, m_masks, vertex, 4, vertexCount );
            if ( skinned )
            {
                for ( UInt32 k=0; k<influences; ++k )
                {
                    m_joints.push_back( source.m_joints[ (size_t) vertex * influences + k ] );
                    m_weights.push_back( source.m_weights[ (size_t) vertex * influences + k ] );
                }
            }
            for ( size_t t=0; t<m_morphTargets.size(); ++t )
                CopyVertex( source.m_morphTargets[ t ].positionDeltas, m_morphTargets[ t ].positionDeltas, vertex, 3, vertexCount );
        }
    }
    if ( m_joints.empty() )
        m_influencesPerVertex = 0;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
